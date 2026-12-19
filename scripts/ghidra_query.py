#!/usr/bin/env python3
"""Compact Ghidra REST query wrapper without MCP variant_notice/metadata noise."""

import argparse
import json
import os
import re
import struct
import sys
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG_ARM9 = ROOT / "config" / "arm9"
DEFAULT_URL = os.environ.get("GHIDRA_URL", "http://127.0.0.1:8089")
DEFAULT_VARIANT = "v5t"
BULK_LIMIT = 20
_WARNED_PS_DECIMAL = False

SYM_LINE_RE = re.compile(
    r"^(?P<name>\S+)\s+kind:(?P<kind>\S+)\s+addr:0x(?P<addr>[0-9a-fA-F]+)(?P<rest>.*)$"
)
SIZE_RE = re.compile(r"\bsize=0x(?P<size>[0-9a-fA-F]+)\b")
TEXT_RANGE_RE = re.compile(r"\.text\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)")
HEX_RE = re.compile(r"^(?:0x)?([0-9a-fA-F]+)$")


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
                modules[ov_dir.name] = (sym_file, delink_file, f"overlay_{ov_num:02d}")
    return modules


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
    search_mods = [module] if module else ["main", "itcm", "dtcm"] + [
        k for k in modules if k.startswith("ov")
    ]
    for mod in search_mods:
        sym_path, _, space = modules[mod]
        if not sym_path.exists():
            continue
        for raw in sym_path.read_text(encoding="utf-8").splitlines():
            m = SYM_LINE_RE.match(raw.strip())
            if m and m.group("name") == name:
                return space, int(m.group("addr"), 16)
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
                return format_ghidra_addr(modules[module][2], dec_val)
            return f"{dec_val:08x}"

    hm = HEX_RE.match(tok)
    if hm and (tok.lower().startswith("0x") or len(tok) >= 6):
        addr = int(hm.group(1), 16)
        if module:
            space = modules[module][2]
            return format_ghidra_addr(space, addr)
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


def http_get_json(base_url: str, path: str, params: dict[str, str]) -> dict:
    clean_params = {k: v for k, v in params.items() if v != ""}
    url = base_url.rstrip("/") + path + "?" + urllib.parse.urlencode(clean_params)
    try:
        with urllib.request.urlopen(url, timeout=30) as resp:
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


def clean_code(code: str | None) -> str:
    if not code:
        return ""
    return code.replace("\r\n", "\n").strip("\n")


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

    ordered: list[tuple[str, dict]] = []
    if args.force:
        for ref in refs:
            data = http_get_json(
                args.url,
                "/force_decompile",
                {"address": ref, "variant": args.variant},
            )
            if "error" in data:
                raise RuntimeError(f"{ref}: {data['error']}")
            ordered.append(
                (
                    ref,
                    {
                        "name": data.get("name", ""),
                        "address": data.get("address", ref).split("::")[-1],
                        "size": data.get("size"),
                        "decompiled_code": clean_code(
                            data.get("decompiled_code") or data.get("decompiled")
                        ),
                    },
                )
            )
    else:
        for i in range(0, len(refs), BULK_LIMIT):
            chunk = refs[i : i + BULK_LIMIT]
            data = http_get_json(
                args.url,
                "/get_functions",
                {
                    "functions": ",".join(chunk),
                    "fields": "decompiled_code",
                    "variant": args.variant,
                },
            )
            if "error" in data:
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
                            "decompiled_code": clean_code(entry.get("decompiled_code")),
                        },
                    )
                )

    if args.json:
        out_obj = {ref: info for ref, info in ordered}
        print(json.dumps(out_obj, ensure_ascii=False))
        return 0

    blocks: list[str] = []
    for ref, info in ordered:
        if "error" in info:
            blocks.append(f"/* {ref}: ERROR {info['error']} */")
            continue
        addr_hex = info["address"] or ref.split("::")[-1]
        size_str = f" ({info['size']} B)" if info.get("size") is not None else ""
        header = f"/* 0x{addr_hex}{size_str} {info['name']} */"
        blocks.append(f"{header}\n{info['decompiled_code']}")
    print("\n\n".join(blocks))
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
        if "error" in data:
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
    if "error" in data:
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


def build_parser(modules: dict[str, tuple[Path, Path, str]]) -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Compact Ghidra REST query helper (strips MCP variant_notice/metadata)."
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
    p_dec.add_argument(
        "-m", "--module", choices=mod_choices, help="Module for address/symbol resolution."
    )
    p_dec.add_argument(
        "--range",
        nargs=2,
        metavar=("START", "END"),
        help="Decompile all functions in [START, END) (requires -m).",
    )
    p_dec.add_argument(
        "--unit",
        help="Decompile all functions of a delinks.txt unit (e.g. src/ov000/field_eff_actor).",
    )
    p_dec.add_argument(
        "--asc",
        action="store_true",
        help="With --range/--unit, sort ascending instead of reverse emission order.",
    )
    p_dec.add_argument(
        "--force",
        action="store_true",
        help="Call /force_decompile per function instead of /get_functions.",
    )
    p_dec.add_argument(
        "--variant",
        default=DEFAULT_VARIANT,
        help=f"SLEIGH variant assertion (default: {DEFAULT_VARIANT}; '' to omit).",
    )
    p_dec.add_argument("--json", action="store_true", help="Compact JSON output.")
    p_dec.add_argument(
        "targets",
        nargs="*",
        help="Addresses (0x...) or symbol names (space-separated, or quoted comma-separated).",
    )

    p_dis = sub.add_parser(
        "disasm", aliases=["dis"], help="Disassemble one or more functions cleanly."
    )
    p_dis.add_argument(
        "-m", "--module", choices=mod_choices, help="Module for address/symbol resolution."
    )
    p_dis.add_argument(
        "--range",
        nargs=2,
        metavar=("START", "END"),
        help="Disassemble all functions in [START, END) (requires -m).",
    )
    p_dis.add_argument(
        "--unit",
        help="Disassemble all functions of a delinks.txt unit (e.g. src/ov000/field_eff_actor).",
    )
    p_dis.add_argument(
        "--asc",
        action="store_true",
        help="With --range/--unit, sort ascending instead of reverse emission order.",
    )
    p_dis.add_argument("--json", action="store_true", help="Compact JSON output.")
    p_dis.add_argument(
        "targets",
        nargs="*",
        help="Addresses (0x...) or symbol names (space-separated, or quoted comma-separated).",
    )

    p_mem = sub.add_parser("mem", help="Read memory bytes and LE u32/u16 words.")
    p_mem.add_argument(
        "-m", "--module", choices=mod_choices, help="Module for address/symbol resolution."
    )
    p_mem.add_argument("--json", action="store_true", help="Compact JSON output.")
    p_mem.add_argument("target", help="Address or symbol name.")
    p_mem.add_argument("length", nargs="?", type=int, default=16, help="Byte count (default: 16).")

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
    except (RuntimeError, ValueError) as e:
        print(f"Error: {e}", file=sys.stderr)
        return 1
    return 1


if __name__ == "__main__":
    sys.exit(main())
