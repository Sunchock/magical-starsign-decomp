#!/usr/bin/env python3
"""Compact Ghidra REST query wrapper (Ghidra 12.2 / GhidraMCP 7.3+ / dsd-ghidra)."""

import argparse
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG_ARM9 = ROOT / "config" / "arm9"
INCLUDE_DIR = ROOT / "include"
MWCC = ROOT / "tools" / "mwccarm" / "mwccarm" / "1.2" / "sp4" / "mwccarm.exe"
DEFAULT_TREE_ROOT = ROOT / "build" / "decompile_tree"
DEFAULT_URL = os.environ.get("GHIDRA_URL", "http://127.0.0.1:8089")
DEFAULT_VARIANT = "v5t"
BULK_LIMIT = 20
_WARNED_PS_DECIMAL = False

SYM_LINE_RE = re.compile(
    r"^(?P<name>\S+)\s+kind:(?P<kind>\S+)\s+addr:0x(?P<addr>[0-9a-fA-F]+)(?P<rest>.*)$"
)
SIZE_RE = re.compile(r"\bsize=0x(?P<size>[0-9a-fA-F]+)\b")
TEXT_RANGE_RE = re.compile(r"\.text\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)")
BSS_RANGE_RE = re.compile(r"\.bss\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)")
HEX_RE = re.compile(r"^(?:0x)?([0-9a-fA-F]+)$")
BOILERPLATE_WARN_RE = re.compile(
    r"^\s*//\s*WARNING:\s*Globals starting with '_' overlap smaller symbols at the same address\s*\n?",
    re.MULTILINE,
)

_BSS_RANGE_CACHE: dict[Path, tuple[int, int] | None] = {}


def get_module_map() -> dict[str, tuple[Path, Path, str]]:
    """Map module name -> (symbols.txt, delinks.txt, Ghidra address space)."""
    modules: dict[str, tuple[Path, Path, str]] = {
        "main": (CONFIG_ARM9 / "symbols.txt", CONFIG_ARM9 / "delinks.txt", "ram"),
        "arm9": (CONFIG_ARM9 / "symbols.txt", CONFIG_ARM9 / "delinks.txt", "ram"),
        "ram": (CONFIG_ARM9 / "symbols.txt", CONFIG_ARM9 / "delinks.txt", "ram"),
        "itcm": (
            CONFIG_ARM9 / "itcm" / "symbols.txt",
            CONFIG_ARM9 / "itcm" / "delinks.txt",
            "ram",
        ),
        "dtcm": (
            CONFIG_ARM9 / "dtcm" / "symbols.txt",
            CONFIG_ARM9 / "dtcm" / "delinks.txt",
            "ram",
        ),
    }
    overlays_dir = CONFIG_ARM9 / "overlays"
    if overlays_dir.exists():
        for ov_dir in sorted(overlays_dir.iterdir()):
            sym_file = ov_dir / "symbols.txt"
            delink_file = ov_dir / "delinks.txt"
            if ov_dir.is_dir() and sym_file.exists():
                ov_num = int(ov_dir.name.removeprefix("ov"))
                modules[ov_dir.name] = (sym_file, delink_file, f"arm9_ov{ov_num:03d}")
    return modules


def get_bss_range(delink_path: Path) -> tuple[int, int] | None:
    """Read module-level .bss [start, end) from delinks.txt (cached)."""
    if delink_path in _BSS_RANGE_CACHE:
        return _BSS_RANGE_CACHE[delink_path]
    result: tuple[int, int] | None = None
    if delink_path.exists():
        for raw in delink_path.read_text(encoding="utf-8").splitlines():
            s = raw.strip()
            if not s or s.startswith("#"):
                continue
            if not raw[0].isspace() and s.endswith(":"):
                break
            m = BSS_RANGE_RE.search(s)
            if m:
                result = (int(m.group(1), 16), int(m.group(2), 16))
                break
    _BSS_RANGE_CACHE[delink_path] = result
    return result


def ghidra_space_for(
    space: str,
    addr: int,
    delink_path: Path | None = None,
    kind: str = "",
) -> str:
    """Route overlay .bss symbols/addresses to arm9_ovNNN.bss."""
    if space == "ram":
        return "ram"
    if kind.startswith("bss"):
        return f"{space}.bss"
    if delink_path is not None:
        bss = get_bss_range(delink_path)
        if bss is not None and bss[0] <= addr < bss[1]:
            return f"{space}.bss"
    return space


def parse_functions(sym_path: Path) -> list[dict]:
    funcs = []
    for raw in sym_path.read_text(encoding="utf-8").splitlines():
        m = SYM_LINE_RE.match(raw.strip())
        if not m or not m.group("kind").startswith("function"):
            continue
        sm = SIZE_RE.search(m.group("kind")) or SIZE_RE.search(m.group("rest"))
        funcs.append(
            {
                "name": m.group("name"),
                "addr": int(m.group("addr"), 16),
                "size": int(sm.group("size"), 16) if sm else 0,
            }
        )
    return funcs


def find_symbol_by_name(
    name: str, module: str | None, modules: dict[str, tuple[Path, Path, str]]
) -> tuple[str, int] | None:
    if module:
        search_mods = [module] + [m for m in ("main", "itcm", "dtcm") if m != module]
    else:
        search_mods = ["main", "itcm", "dtcm"] + [k for k in modules if k.startswith("ov")]
    for mod in search_mods:
        sym_path, delink_path, space = modules[mod]
        if not sym_path.exists():
            continue
        for raw in sym_path.read_text(encoding="utf-8").splitlines():
            m = SYM_LINE_RE.match(raw.strip())
            if m and m.group("name") == name:
                addr = int(m.group("addr"), 16)
                eff_space = ghidra_space_for(space, addr, delink_path, m.group("kind"))
                return eff_space, addr
    return None


def parse_unit_range(
    unit: str, modules: dict[str, tuple[Path, Path, str]]
) -> tuple[str, int, int]:
    norm = unit.replace("\\", "/").strip()
    if norm.endswith(".c") or norm.endswith(".cpp"):
        norm_no_ext = norm.rsplit(".", 1)[0]
    else:
        norm_no_ext = norm

    candidates = [norm, f"{norm_no_ext}.c", f"{norm_no_ext}.cpp"]
    parts = norm_no_ext.split("/")
    mod_guess = None
    if len(parts) >= 2 and parts[0] == "src" and parts[1] in modules:
        mod_guess = parts[1]

    search_order = (
        [mod_guess]
        if mod_guess
        else ["main", "itcm", "dtcm"] + [k for k in modules if k.startswith("ov")]
    )
    for mod in search_order:
        _, delink_path, _ = modules[mod]
        if not delink_path.exists():
            continue
        lines = delink_path.read_text(encoding="utf-8").splitlines()
        for i, line in enumerate(lines):
            stripped = line.strip()
            if not stripped.endswith(":"):
                continue
            unit_name = stripped[:-1]
            if unit_name in candidates or unit_name.rsplit(".", 1)[0] == norm_no_ext:
                for sub in lines[i + 1 :]:
                    s = sub.strip()
                    if not s or (not sub.startswith((" ", "\t")) and s.endswith(":")):
                        break
                    rm = TEXT_RANGE_RE.search(s)
                    if rm:
                        return mod, int(rm.group(1), 16), int(rm.group(2), 16)
                raise ValueError(f"Unit '{unit}' found in {delink_path}, but no .text range")
    raise ValueError(f"Unit '{unit}' not found in any delinks.txt")


def format_ghidra_addr(space: str, addr: int) -> str:
    return f"{addr:08x}" if space == "ram" else f"{space}::{addr:08x}"


def resolve_ref(
    token: str, module: str | None, modules: dict[str, tuple[Path, Path, str]]
) -> str:
    global _WARNED_PS_DECIMAL
    tok = token.strip()
    if "::" in tok:
        space, hex_part = tok.split("::", 1)
        hm = HEX_RE.match(hex_part)
        return f"{space}::{int(hm.group(1), 16):08x}" if hm else tok
    if ":" in tok:
        space, hex_part = tok.split(":", 1)
        hm = HEX_RE.match(hex_part)
        return f"{space}::{int(hm.group(1), 16):08x}" if hm else f"{space}::{hex_part}"

    if tok.isdigit() and not tok.startswith("0") and len(tok) >= 8:
        dec_val = int(tok, 10)
        if 0x01FF8000 <= dec_val < 0x08000000:
            if not _WARNED_PS_DECIMAL:
                _WARNED_PS_DECIMAL = True
                print(
                    f"Warning: decimal address '{tok}' interpreted as 0x{dec_val:08x} "
                    "(PowerShell 5.1 converts unquoted 0xA,0xB to decimal; prefer "
                    "space-separated args, quotes, --unit, or --range).",
                    file=sys.stderr,
                )
            if module:
                _, delink_path, space = modules[module]
                return format_ghidra_addr(ghidra_space_for(space, dec_val, delink_path), dec_val)
            return f"{dec_val:08x}"

    hm = HEX_RE.match(tok)
    if hm and (tok.lower().startswith("0x") or len(tok) >= 6):
        addr = int(hm.group(1), 16)
        if module:
            _, delink_path, space = modules[module]
            eff_space = ghidra_space_for(space, addr, delink_path)
            return format_ghidra_addr(eff_space, addr)
        return f"{addr:08x}"

    found = find_symbol_by_name(tok, module, modules)
    if found:
        return format_ghidra_addr(found[0], found[1])
    return tok


def split_tokens(items: list[str]) -> list[str]:
    out: list[str] = []
    for item in items:
        for part in item.split(","):
            p = part.strip()
            if p:
                out.append(p)
    return out


def http_get_json(
    base_url: str, path: str, params: dict[str, str] | None = None, timeout: int = 30
) -> dict:
    clean_params = {k: v for k, v in (params or {}).items() if v != ""}
    url = base_url.rstrip("/") + path
    if clean_params:
        url += "?" + urllib.parse.urlencode(clean_params)
    try:
        with urllib.request.urlopen(url, timeout=timeout) as resp:
            raw = resp.read().decode("utf-8", "replace")
    except urllib.error.HTTPError as e:
        body = e.read().decode("utf-8", "replace").strip()
        raise RuntimeError(f"HTTP {e.code} on {path}: {body or e.reason}") from e
    except urllib.error.URLError as e:
        raise RuntimeError(
            f"Cannot reach Ghidra REST API at {base_url} ({e.reason}). Is Ghidra open?"
        ) from e
    try:
        return json.loads(raw)
    except json.JSONDecodeError as e:
        raise RuntimeError(f"Invalid JSON from {path}: {raw[:200]}") from e


def http_post_json(base_url: str, path: str, body: dict, timeout: int = 60) -> dict:
    url = base_url.rstrip("/") + path
    payload = json.dumps(body).encode("utf-8")
    req = urllib.request.Request(
        url,
        data=payload,
        headers={"Content-Type": "application/json"},
        method="POST",
    )
    try:
        with urllib.request.urlopen(req, timeout=timeout) as resp:
            raw = resp.read().decode("utf-8", "replace")
    except urllib.error.HTTPError as e:
        err_body = e.read().decode("utf-8", "replace").strip()
        raise RuntimeError(f"HTTP {e.code} on POST {path}: {err_body or e.reason}") from e
    except urllib.error.URLError as e:
        raise RuntimeError(
            f"Cannot reach Ghidra REST API at {base_url} ({e.reason}). Is Ghidra open?"
        ) from e
    try:
        return json.loads(raw)
    except json.JSONDecodeError as e:
        raise RuntimeError(f"Invalid JSON from POST {path}: {raw[:200]}") from e


def clean_code(code: str | None, raw: bool = False) -> str:
    if not code:
        return ""
    text = code.replace("\r\n", "\n")
    if not raw:
        text = BOILERPLATE_WARN_RE.sub("", text)
        text = re.sub(r"\n{3,}", "\n\n", text)
    return text.strip("\n")


def decompile_refs(
    url: str,
    refs: list[str],
    variant: str = DEFAULT_VARIANT,
    force: bool = False,
    raw: bool = False,
) -> list[tuple[str, dict]]:
    """Decompile a list of Ghidra addresses in bulk and return cleaned entries."""
    ordered: list[tuple[str, dict]] = []
    if force:
        for ref in refs:
            data = http_get_json(url, "/force_decompile", {"address": ref, "variant": variant})
            if data.get("error"):
                raise RuntimeError(f"{ref}: {data['error']}")
            ordered.append(
                (
                    ref,
                    {
                        "name": data.get("name", ""),
                        "address": data.get("address", ref).split("::")[-1],
                        "size": data.get("size"),
                        "decompiled_code": clean_code(
                            data.get("decompiled_code") or data.get("decompiled"), raw=raw
                        ),
                    },
                )
            )
    else:
        for i in range(0, len(refs), BULK_LIMIT):
            chunk = refs[i : i + BULK_LIMIT]
            data = http_get_json(
                url,
                "/get_functions",
                {
                    "functions": ",".join(chunk),
                    "fields": "decompiled_code",
                    "variant": variant,
                },
            )
            if data.get("error"):
                raise RuntimeError(str(data["error"]))
            fns = data.get("functions", {})
            for ref in chunk:
                entry = fns.get(ref)
                if entry is None:
                    ordered.append(
                        (ref, {"error": f"Function not found in Ghidra for '{ref}'"})
                    )
                    continue
                ordered.append(
                    (
                        ref,
                        {
                            "name": entry.get("name", ""),
                            "address": entry.get("address", ""),
                            "size": entry.get("size"),
                            "decompiled_code": clean_code(entry.get("decompiled_code"), raw=raw),
                        },
                    )
                )
    return ordered


def format_decompiled_blocks(ordered: list[tuple[str, dict]]) -> str:
    blocks: list[str] = []
    for ref, info in ordered:
        if "error" in info:
            blocks.append(f"/* {ref}: ERROR {info['error']} */")
            continue
        addr_hex = info["address"] or ref.split("::")[-1]
        size_str = f" ({info['size']} B)" if info.get("size") is not None else ""
        header = f"/* 0x{addr_hex}{size_str} {info['name']} */"
        blocks.append(f"{header}\n{info['decompiled_code']}")
    return "\n\n".join(blocks)


def resolve_function_refs(
    args: argparse.Namespace, modules: dict[str, tuple[Path, Path, str]]
) -> tuple[list[str], dict[str, dict]]:
    refs: list[str] = []
    meta: dict[str, dict] = {}
    module = args.module

    if args.unit:
        mod, start, end = parse_unit_range(args.unit, modules)
        sym_path, _, space = modules[mod]
        funcs = [f for f in parse_functions(sym_path) if start <= f["addr"] < end]
        funcs.sort(key=lambda f: f["addr"], reverse=not args.asc)
        for f in funcs:
            ref = format_ghidra_addr(space, f["addr"])
            refs.append(ref)
            meta[ref] = f
    elif args.range:
        if not module:
            raise ValueError("--range requires -m/--module (e.g. -m ov000)")
        start = int(args.range[0], 16)
        end = int(args.range[1], 16)
        sym_path, _, space = modules[module]
        funcs = [f for f in parse_functions(sym_path) if start <= f["addr"] < end]
        funcs.sort(key=lambda f: f["addr"], reverse=not args.asc)
        for f in funcs:
            ref = format_ghidra_addr(space, f["addr"])
            refs.append(ref)
            meta[ref] = f
    else:
        tokens = split_tokens(args.targets)
        if not tokens:
            raise ValueError("Provide function addresses/names, --range, or --unit")
        refs = [resolve_ref(t, module, modules) for t in tokens]
        if module:
            sym_path, _, space = modules[module]
            by_ref = {
                format_ghidra_addr(space, f["addr"]): f for f in parse_functions(sym_path)
            }
            for ref in refs:
                if ref in by_ref:
                    meta[ref] = by_ref[ref]

    return refs, meta


def cmd_decompile(
    args: argparse.Namespace, modules: dict[str, tuple[Path, Path, str]]
) -> int:
    refs, _ = resolve_function_refs(args, modules)
    if not refs:
        print("No matching functions in range.", file=sys.stderr)
        return 1
    ordered = decompile_refs(
        args.url, refs, variant=args.variant, force=args.force, raw=args.raw
    )
    if args.json:
        out_obj = {ref: info for ref, info in ordered}
        print(json.dumps(out_obj, ensure_ascii=False))
        return 0
    print(format_decompiled_blocks(ordered))
    return 0


def cmd_disasm(
    args: argparse.Namespace, modules: dict[str, tuple[Path, Path, str]]
) -> int:
    refs, meta = resolve_function_refs(args, modules)
    if not refs:
        print("No matching functions in range.", file=sys.stderr)
        return 1

    is_multi = bool(args.unit or args.range or len(refs) > 1)
    ordered: list[tuple[str, dict]] = []
    for ref in refs:
        data = http_get_json(args.url, "/disassemble_function", {"address": ref})
        if data.get("error"):
            if not is_multi:
                raise RuntimeError(f"{ref}: {data['error']}")
            ordered.append((ref, {"error": data["error"]}))
            continue
        instrs = [
            {"address": ins.get("address", ""), "instruction": ins.get("instruction", "")}
            for ins in data.get("instructions", [])
        ]
        m = meta.get(ref, {})
        ordered.append(
            (
                ref,
                {
                    "name": m.get("name", ""),
                    "address": ref.split("::")[-1],
                    "size": m.get("size"),
                    "instructions": instrs,
                },
            )
        )

    if args.json:
        if not is_multi:
            ref, info = ordered[0]
            print(
                json.dumps(
                    {"address": ref, "instructions": info["instructions"]},
                    ensure_ascii=False,
                )
            )
        else:
            out_obj = {ref: info for ref, info in ordered}
            print(json.dumps(out_obj, ensure_ascii=False))
        return 0

    if not is_multi:
        _, info = ordered[0]
        for ins in info["instructions"]:
            print(f"{ins['address']}  {ins['instruction']}")
        return 0

    blocks: list[str] = []
    for ref, info in ordered:
        if "error" in info:
            blocks.append(f"/* {ref}: ERROR {info['error']} */")
            continue
        addr_hex = info["address"] or ref.split("::")[-1]
        size_str = f" ({info['size']} B)" if info.get("size") is not None else ""
        name_suffix = f" {info['name']}" if info.get("name") else ""
        header = f"/* 0x{addr_hex}{size_str}{name_suffix} */"
        lines = [header] + [
            f"{ins['address']}  {ins['instruction']}" for ins in info["instructions"]
        ]
        blocks.append("\n".join(lines))
    print("\n\n".join(blocks))
    return 0


def cmd_mem(args: argparse.Namespace, modules: dict[str, tuple[Path, Path, str]]) -> int:
    ref = resolve_ref(args.target, args.module, modules)
    length = args.length
    data = http_get_json(
        args.url, "/read_memory", {"address": ref, "length": str(length)}
    )
    if data.get("error"):
        raise RuntimeError(f"{ref}: {data['error']}")
    raw_bytes = bytes(data.get("data", []))
    u32_words = [
        struct.unpack_from("<I", raw_bytes, off)[0]
        for off in range(0, len(raw_bytes) - 3, 4)
    ]
    u16_words = [
        struct.unpack_from("<H", raw_bytes, off)[0]
        for off in range(0, len(raw_bytes) - 1, 2)
    ]
    if args.json:
        print(
            json.dumps(
                {
                    "address": data.get("address_full") or ref,
                    "length": len(raw_bytes),
                    "hex": raw_bytes.hex(),
                    "u32": [f"0x{w:08x}" for w in u32_words],
                    "u16": [f"0x{w:04x}" for w in u16_words],
                },
                ensure_ascii=False,
            )
        )
        return 0

    hex_bytes = " ".join(f"{b:02x}" for b in raw_bytes)
    parts = [f"{data.get('address_full') or ref} ({len(raw_bytes)} B): {hex_bytes}"]
    if u32_words:
        parts.append("u32: " + " ".join(f"0x{w:08x}" for w in u32_words))
    if u16_words and len(u16_words) <= 8:
        parts.append("u16: " + " ".join(f"0x{w:04x}" for w in u16_words))
    print(" | ".join(parts))
    return 0


def _format_xref_item(item: dict) -> str:
    frm = item.get("from_address") or item.get("from") or item.get("address") or "?"
    fn = item.get("from_function") or item.get("function") or ""
    rtype = item.get("type") or item.get("ref_type") or ""
    fn_part = f" ({fn})" if fn else ""
    rt_part = f" [{rtype}]" if rtype else ""
    return f"  {frm}{fn_part}{rt_part}"


def cmd_xrefs(args: argparse.Namespace, modules: dict[str, tuple[Path, Path, str]]) -> int:
    tokens = split_tokens(args.targets)
    if not tokens:
        raise ValueError("Provide one or more target addresses or symbol names.")
    refs = [resolve_ref(t, args.module, modules) for t in tokens]

    if len(refs) == 1:
        data = http_get_json(
            args.url, "/get_xrefs_to", {"address": refs[0], "limit": str(args.limit)}
        )
        if data.get("error"):
            raise RuntimeError(f"{refs[0]}: {data['error']}")
        if args.json:
            print(json.dumps(data, ensure_ascii=False))
            return 0
        items = data.get("references") or data.get("xrefs") or data.get("items") or []
        total = data.get("total", len(items))
        print(f"{refs[0]} ({len(items)}/{total} xrefs):")
        for it in items:
            print(_format_xref_item(it))
        return 0

    data = http_get_json(
        args.url,
        "/get_xrefs_to",
        {"addresses": ",".join(refs), "limit": str(args.limit)},
    )
    if data.get("error"):
        raise RuntimeError(str(data["error"]))
    if args.json:
        print(json.dumps(data, ensure_ascii=False))
        return 0
    results = (
        data.get("references_by_address")
        or data.get("results")
        or data.get("xrefs")
        or data
    )
    for ref in refs:
        entry = results.get(ref, []) if isinstance(results, dict) else []
        if isinstance(entry, list):
            total = len(entry)
            items = entry[: args.limit] if args.limit > 0 else entry
        else:
            all_items = entry.get("references") or entry.get("xrefs") or entry.get("items") or []
            total = entry.get("total", len(all_items))
            items = all_items[: args.limit] if args.limit > 0 else all_items
        print(f"{ref} ({len(items)}/{total} xrefs):")
        for it in items:
            print(_format_xref_item(it))
    return 0


def _resolve_header_path(raw: str, base_dir: Path | None = None) -> Path:
    p = Path(raw)
    if p.is_file():
        return p.resolve()
    if base_dir is not None:
        cand = base_dir / raw
        if cand.is_file():
            return cand.resolve()
    cand = INCLUDE_DIR / raw
    if cand.is_file():
        return cand.resolve()
    cand = ROOT / raw
    if cand.is_file():
        return cand.resolve()
    raise FileNotFoundError(f"Header not found: {raw}")


def _strip_decls_for_cparser(text: str) -> str:
    """Strip preprocessor directives, static_asserts, externs and inline bodies for Ghidra CParser."""
    # Remove C comments first to simplify statement skipping.
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    raw_lines = text.replace("\r\n", "\n").splitlines()
    out: list[str] = []
    i = 0
    while i < len(raw_lines):
        line = raw_lines[i]
        s = line.strip()
        if not s or s.startswith("#"):
            i += 1
            continue
        if s.startswith("typedef char static_assert_"):
            while i < len(raw_lines) and ";" not in raw_lines[i]:
                i += 1
            i += 1
            continue
        if s.startswith("extern "):
            while i < len(raw_lines) and ";" not in raw_lines[i]:
                i += 1
            i += 1
            continue
        if re.match(r"^static\s+inline\b", s):
            depth = 0
            started = False
            while i < len(raw_lines):
                depth += raw_lines[i].count("{") - raw_lines[i].count("}")
                if "{" in raw_lines[i]:
                    started = True
                i += 1
                if started and depth <= 0:
                    break
            continue
        out.append(line)
        i += 1
    return re.sub(r"\n{3,}", "\n\n", "\n".join(out)).strip() + "\n"


def preprocess_headers_for_ghidra(paths: list[Path]) -> str:
    """Preprocess C headers via mwccarm -E (zero '#' left) for Ghidra CParser."""
    if not MWCC.is_file():
        raise FileNotFoundError(f"mwccarm preprocessor not found at {MWCC}")
    driver_lines = [f'#include "{p.as_posix()}"' for p in paths]
    with tempfile.NamedTemporaryFile(
        mode="w", suffix=".c", encoding="utf-8", delete=False
    ) as tf:
        tf.write("\n".join(driver_lines) + "\n")
        driver_path = Path(tf.name)
    try:
        proc = subprocess.run(
            [str(MWCC), "-E", "-nostdinc", f"-I{INCLUDE_DIR}", str(driver_path)],
            cwd=ROOT,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            errors="replace",
        )
        if proc.returncode != 0:
            raise RuntimeError(f"mwccarm -E failed: {proc.stderr.strip() or proc.stdout.strip()}")
        return _strip_decls_for_cparser(proc.stdout)
    finally:
        driver_path.unlink(missing_ok=True)


def cmd_import_types(args: argparse.Namespace, _modules: dict) -> int:
    paths = [_resolve_header_path(h) for h in args.headers]
    source = preprocess_headers_for_ghidra(paths)
    if args.dry_run:
        print(source)
        return 0
    data = http_post_json(args.url, "/import_data_types", {"source": source}, timeout=60)
    if args.json:
        print(json.dumps(data, ensure_ascii=False))
        return 0
    if data.get("error"):
        raise RuntimeError(str(data["error"]))
    added = data.get("types_added", data.get("imported_count", data.get("count", "?")))
    parsed = data.get("types_parsed")
    extra = f" parsed={parsed}" if parsed is not None else ""
    print(f"Imported types from {len(paths)} header(s): added={added}{extra} status={data.get('status', 'ok')}")
    msgs = data.get("messages") or data.get("warnings") or []
    if isinstance(msgs, str) and msgs.strip():
        print(msgs.strip())
    elif isinstance(msgs, list) and msgs:
        for m in msgs[:20]:
            print(f"  {m}")
    return 0


def cmd_type_users(args: argparse.Namespace, _modules: dict) -> int:
    params = {
        "type_name": args.type_name,
        "field": args.field or "",
        "timeout_seconds": str(args.timeout),
    }
    data = http_get_json(args.url, "/find_type_users", params, timeout=args.timeout + 10)
    if data.get("error"):
        raise RuntimeError(str(data["error"]))
    if args.json:
        print(json.dumps(data, ensure_ascii=False))
        return 0
    users = data.get("users") or data.get("functions") or data.get("items") or []
    timed = " [TIMED OUT - partial]" if data.get("timed_out") else ""
    field_s = f".{args.field}" if args.field else ""
    print(f"{args.type_name}{field_s}: {len(users)} function(s){timed}")
    for u in users:
        if isinstance(u, dict):
            print(f"  {u.get('address', '?')}  {u.get('name', '?')}")
        else:
            print(f"  {u}")
    return 0


def cmd_struct_usage(
    args: argparse.Namespace, modules: dict[str, tuple[Path, Path, str]]
) -> int:
    ref = resolve_ref(args.target, args.module, modules)
    body = {
        "address": ref,
        "struct_name": args.struct_name,
        "max_functions": args.max_functions,
    }
    data = http_post_json(args.url, "/analyze_struct_field_usage", body, timeout=60)
    if data.get("error"):
        raise RuntimeError(str(data["error"]))
    if args.json:
        print(json.dumps(data, ensure_ascii=False))
        return 0
    print(json.dumps(data, indent=2, ensure_ascii=False))
    return 0


def cmd_tree(args: argparse.Namespace, _modules: dict) -> int:
    act = args.action
    if act == "status":
        params = {"tree": args.tree} if args.tree else {}
        data = http_get_json(args.url, "/decompile_tree_status", params)
    elif act == "create":
        root = str(Path(args.root).resolve())
        body: dict = {"root": root}
        if args.include_only:
            body["include_only"] = args.include_only
        if args.exclude:
            body["exclusions"] = args.exclude
        if args.max_file_bytes:
            body["max_file_bytes"] = args.max_file_bytes
        data = http_post_json(args.url, "/decompile_tree_create", body)
    elif act in ("start", "stop"):
        tree_id = args.tree
        if not tree_id:
            st = http_get_json(args.url, "/decompile_tree_status")
            trees = st.get("trees") or []
            if not trees:
                raise RuntimeError("No decompilation tree registered. Run 'tree create' first.")
            tree_id = trees[0].get("tree_id") or trees[0].get("id") or trees[0].get("program")
        data = http_post_json(args.url, "/decompile_tree_run", {"tree": tree_id, "action": act})
    else:
        raise ValueError(f"Unknown tree action: {act}")

    if data.get("error"):
        raise RuntimeError(str(data["error"]))
    print(json.dumps(data, indent=2, ensure_ascii=False))
    return 0


def build_parser(modules: dict[str, tuple[Path, Path, str]]) -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Compact Ghidra REST query helper (Ghidra 12.2 / GhidraMCP 7.3+ / dsd-ghidra)."
    )
    parser.add_argument(
        "--url",
        default=DEFAULT_URL,
        help=f"Ghidra plugin REST base URL (default: {DEFAULT_URL} or $GHIDRA_URL).",
    )
    sub = parser.add_subparsers(dest="cmd", required=True)
    mod_choices = sorted(modules.keys())

    p_dec = sub.add_parser(
        "decompile", aliases=["dec"], help="Decompile one or more functions cleanly."
    )
    p_dec.add_argument("-m", "--module", choices=mod_choices, help="Module for address/symbol resolution.")
    p_dec.add_argument("--range", nargs=2, metavar=("START", "END"), help="Decompile all functions in [START, END) (requires -m).")
    p_dec.add_argument("--unit", help="Decompile all functions of a delinks.txt unit.")
    p_dec.add_argument("--asc", action="store_true", help="With --range/--unit, sort ascending.")
    p_dec.add_argument("--force", action="store_true", help="Call /force_decompile per function.")
    p_dec.add_argument("--raw", action="store_true", help="Keep Ghidra boilerplate warning comments.")
    p_dec.add_argument("--variant", default=DEFAULT_VARIANT, help=f"SLEIGH variant (default: {DEFAULT_VARIANT}).")
    p_dec.add_argument("--json", action="store_true", help="Compact JSON output.")
    p_dec.add_argument("targets", nargs="*", help="Addresses (0x...) or symbol names.")

    p_dis = sub.add_parser("disasm", aliases=["dis"], help="Disassemble one or more functions cleanly.")
    p_dis.add_argument("-m", "--module", choices=mod_choices, help="Module for address/symbol resolution.")
    p_dis.add_argument("--range", nargs=2, metavar=("START", "END"), help="Disassemble [START, END) (requires -m).")
    p_dis.add_argument("--unit", help="Disassemble all functions of a delinks.txt unit.")
    p_dis.add_argument("--asc", action="store_true", help="With --range/--unit, sort ascending.")
    p_dis.add_argument("--json", action="store_true", help="Compact JSON output.")
    p_dis.add_argument("targets", nargs="*", help="Addresses (0x...) or symbol names.")

    p_mem = sub.add_parser("mem", help="Read memory bytes and LE u32/u16 words.")
    p_mem.add_argument("-m", "--module", choices=mod_choices, help="Module for address/symbol resolution.")
    p_mem.add_argument("--json", action="store_true", help="Compact JSON output.")
    p_mem.add_argument("target", help="Address or symbol name.")
    p_mem.add_argument("length", nargs="?", type=int, default=16, help="Byte count (default: 16).")

    p_xr = sub.add_parser("xrefs", help="Bulk cross-references to one or more addresses/symbols (auto .bss).")
    p_xr.add_argument("-m", "--module", choices=mod_choices, help="Module for address/symbol resolution.")
    p_xr.add_argument("--limit", type=int, default=30, help="Max xrefs per address (default: 30; 0=all).")
    p_xr.add_argument("--json", action="store_true", help="Compact JSON output.")
    p_xr.add_argument("targets", nargs="+", help="Addresses (0x...) or symbol names.")

    p_imp = sub.add_parser("import-types", help="Import C struct/enum/typedef definitions from include/*.h into Ghidra.")
    p_imp.add_argument("--dry-run", action="store_true", help="Print preprocessed C source without sending to Ghidra.")
    p_imp.add_argument("--json", action="store_true", help="Raw JSON response.")
    p_imp.add_argument("headers", nargs="+", help="Header file paths (e.g. include/character.h include/field_core.h).")

    p_tu = sub.add_parser("type-users", help="Find functions whose decompilation references a type (or field).")
    p_tu.add_argument("type_name", help="Ghidra data type name (e.g. Character, FieldState).")
    p_tu.add_argument("--field", default="", help="Optional struct field name filter.")
    p_tu.add_argument("--timeout", type=int, default=15, help="Timeout in seconds (1-60, default: 15).")
    p_tu.add_argument("--json", action="store_true", help="Compact JSON output.")

    p_su = sub.add_parser("struct-usage", help="Analyze struct field access patterns at an address (auto .bss).")
    p_su.add_argument("-m", "--module", choices=mod_choices, help="Module for address/symbol resolution.")
    p_su.add_argument("target", help="Global address or symbol name.")
    p_su.add_argument("struct_name", help="Label for the analyzed struct.")
    p_su.add_argument("--max", dest="max_functions", type=int, default=20, help="Max referencing functions (1-100).")
    p_su.add_argument("--json", action="store_true", help="Compact JSON output.")

    p_tr = sub.add_parser("tree", help="Manage GhidraMCP 7.3+ on-disk decompilation tree (for fast local grep).")
    p_tr.add_argument("action", choices=("status", "create", "start", "stop"), help="Tree action.")
    p_tr.add_argument("--tree", default="", help="Tree id / program name (optional for status/start/stop).")
    p_tr.add_argument("--root", default=str(DEFAULT_TREE_ROOT), help=f"Tree directory (default: {DEFAULT_TREE_ROOT}).")
    p_tr.add_argument("--include-only", default="", help="CSV of tag:/partition:/range: include specs.")
    p_tr.add_argument("--exclude", default="", help="CSV of tag:/partition:/range: exclusion specs.")
    p_tr.add_argument("--max-file-bytes", type=int, default=0, help="Max bytes per .c file (optional).")

    return parser


def main() -> int:
    modules = get_module_map()
    parser = build_parser(modules)
    args = parser.parse_args()
    try:
        if args.cmd in ("decompile", "dec"):
            return cmd_decompile(args, modules)
        if args.cmd in ("disasm", "dis"):
            return cmd_disasm(args, modules)
        if args.cmd == "mem":
            return cmd_mem(args, modules)
        if args.cmd == "xrefs":
            return cmd_xrefs(args, modules)
        if args.cmd == "import-types":
            return cmd_import_types(args, modules)
        if args.cmd == "type-users":
            return cmd_type_users(args, modules)
        if args.cmd == "struct-usage":
            return cmd_struct_usage(args, modules)
        if args.cmd == "tree":
            return cmd_tree(args, modules)
    except (RuntimeError, ValueError, FileNotFoundError) as e:
        print(f"Error: {e}", file=sys.stderr)
        return 1
    return 1


if __name__ == "__main__":
    sys.exit(main())
