#!/usr/bin/env python3
"""Suivi d'avancement de la décompilation (Magical Starsign EU).

Calcule automatiquement, à partir de `config/**/delinks.txt`, `config/**/symbols.txt`
et du rapport `objdiff-cli`, les chiffres d'avancement par module :
fonctions/octets en C, unités `complete`, % de matching, plages restantes.

Sous-commandes :
  summary [MODULE...]        Tableau d'avancement par module (+ estimation des lots restants).
  gaps MODULE [--limit N]    Plages `.text` pas encore couvertes par une unité `src/`.
  plan MODULE [OPTIONS]      Découpe un lot en grappes contiguës pour les sous-agents.
  context MODULE START [END] Pré-résout literal pools, appels, prototypes et globales d'une grappe.
  wip MODULE [--below PCT]   Fonctions en C sous le seuil de matching (défaut 95 %).
  status [MODULE...]         Bloc Markdown prêt à coller dans PLAN.md / JOURNAL.md.

Modules : main, main:game, main:middleware, main:sdk, itcm, dtcm, ov000..ov012.
Le rapport objdiff est régénéré depuis `build/objdiff.json` (lancer d'abord
`python scripts/build.py`) ; `--cached` réutilise `build/report.json`.
"""

import argparse
import bisect
import json
import math
import re
import struct
import subprocess
import sys
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config" / "arm9"
EXTRACT_DIR = ROOT / "extract"
BUILD_DIR = ROOT / "build"
REPORT_JSON = BUILD_DIR / "report.json"
OBJDIFF_CLI = ROOT / "tools" / "objdiff-cli.exe"

FNS_PER_LOT = 50  # rythme moyen observé en Phase 5.1 (~40–60 fns par lot)
DEFAULT_THRESHOLD = 95.0
BIG_FN_SIZE = 1024
BIG_FN_THRESHOLD = 90.0
DEFAULT_CLUSTER_MIN = 5
DEFAULT_CLUSTER_MAX = 8
DEFAULT_CLUSTER_BYTES = 2400

# Sous-découpage de `main` (arm9) par plages d'adresses.
MAIN_SPLITS = {
    "main:game": (0x02000B9C, 0x0200E398),
    "main:middleware": (0x0200E398, 0x02013B24),
    "main:sdk": (0x02013B24, 0x0202CE58),
}

SYM_RE = re.compile(
    r"^(\S+)\s+kind:function\((arm|thumb),size=0x([0-9a-fA-F]+)[^)]*\)\s+addr:0x([0-9a-fA-F]+)"
)
ALL_SYM_RE = re.compile(r"^(\S+)\s+kind:(\S+)\s+addr:0x([0-9a-fA-F]+)")
SIZE_IN_KIND_RE = re.compile(r"size=0x([0-9a-fA-F]+)")
RELOC_RE = re.compile(r"^from:0x([0-9a-fA-F]+)\s+kind:(\S+)\s+to:0x([0-9a-fA-F]+)\s+module:(\S+)")
OV_MOD_RE = re.compile(r"^overlays?\(([0-9,]+)\)$")
SECTION_RE = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)")


@dataclass
class Symbol:
    name: str
    kind: str
    addr: int
    size: int = 0
    module: str = ""


@dataclass
class Reloc:
    from_addr: int
    kind: str
    to_addr: int
    target_modules: list[str]


@dataclass
class Function:
    name: str
    addr: int
    size: int
    mode: str = "arm"
    unit: str | None = None
    pct: float | None = None  # fuzzy match % (None = absent du rapport)

    @property
    def named(self) -> bool:
        return not self.name.startswith("func_")

    @property
    def threshold(self) -> float:
        return BIG_FN_THRESHOLD if self.size > BIG_FN_SIZE else DEFAULT_THRESHOLD


@dataclass
class Unit:
    name: str  # ex. "src/ov001/menu_fade.c"
    text: list[tuple[int, int]] = field(default_factory=list)
    complete: bool = False

    @property
    def report_name(self) -> str:
        return self.name.rsplit(".", 1)[0]


@dataclass
class Module:
    name: str
    text_range: tuple[int, int]
    functions: list[Function]
    units: list[Unit]


def module_dirs() -> dict[str, Path]:
    dirs = {"main": CONFIG, "itcm": CONFIG / "itcm", "dtcm": CONFIG / "dtcm"}
    for d in sorted((CONFIG / "overlays").glob("ov*")):
        if d.is_dir():
            dirs[d.name] = d
    return dirs


def resolve_module_dir(mod_name: str) -> tuple[str, Path]:
    base = "main" if mod_name.startswith("main:") else mod_name
    dirs = module_dirs()
    if base not in dirs:
        choices = ", ".join([*dirs.keys(), *MAIN_SPLITS.keys()])
        sys.exit(f"Module inconnu : {mod_name} (choix : {choices})")
    return base, dirs[base]


def parse_reloc_modules(raw: str) -> list[str]:
    m = OV_MOD_RE.match(raw)
    if m:
        return [f"ov{int(idx):03d}" for idx in m.group(1).split(",")]
    return [raw]


def load_all_symbols() -> tuple[dict[str, dict[int, Symbol]], dict[str, tuple[list[int], list[Symbol]]]]:
    by_addr: dict[str, dict[int, Symbol]] = {}
    sized_index: dict[str, tuple[list[int], list[Symbol]]] = {}
    for mod_name, d in module_dirs().items():
        sym_path = d / "symbols.txt"
        if not sym_path.exists():
            continue
        mod_map: dict[int, Symbol] = {}
        sized: list[Symbol] = []
        for line in sym_path.read_text(encoding="utf-8").splitlines():
            m = ALL_SYM_RE.match(line)
            if not m:
                continue
            name, kind_raw, addr = m.group(1), m.group(2), int(m.group(3), 16)
            kind = kind_raw.split("(", 1)[0]
            sm = SIZE_IN_KIND_RE.search(kind_raw)
            size = int(sm.group(1), 16) if sm else 0
            sym = Symbol(name=name, kind=kind, addr=addr, size=size, module=mod_name)
            if addr not in mod_map or mod_map[addr].kind == "label":
                mod_map[addr] = sym
            if size > 0 and kind != "label":
                sized.append(sym)
        sized.sort(key=lambda s: s.addr)
        by_addr[mod_name] = mod_map
        sized_index[mod_name] = ([s.addr for s in sized], sized)
    return by_addr, sized_index


def load_relocs(mod_dir: Path) -> list[Reloc]:
    reloc_path = mod_dir / "relocs.txt"
    if not reloc_path.exists():
        return []
    relocs: list[Reloc] = []
    for line in reloc_path.read_text(encoding="utf-8").splitlines():
        m = RELOC_RE.match(line.strip())
        if not m:
            continue
        relocs.append(Reloc(
            from_addr=int(m.group(1), 16),
            kind=m.group(2),
            to_addr=int(m.group(3), 16),
            target_modules=parse_reloc_modules(m.group(4)),
        ))
    relocs.sort(key=lambda r: r.from_addr)
    return relocs


def resolve_reloc_symbol(
    reloc: Reloc,
    current_mod: str,
    by_addr: dict[str, dict[int, Symbol]],
    sized_index: dict[str, tuple[list[int], list[Symbol]]],
) -> tuple[str, str]:
    candidates = list(reloc.target_modules)
    if current_mod in candidates:
        candidates.remove(current_mod)
        candidates.insert(0, current_mod)
    if "main" not in candidates:
        candidates.append("main")

    for mod in candidates:
        sym = by_addr.get(mod, {}).get(reloc.to_addr)
        if sym is not None:
            return sym.name, sym.kind

    for mod in candidates:
        addrs, syms = sized_index.get(mod, ([], []))
        idx = bisect.bisect_right(addrs, reloc.to_addr) - 1
        if idx >= 0:
            sym = syms[idx]
            if sym.addr <= reloc.to_addr < sym.addr + sym.size:
                off = reloc.to_addr - sym.addr
                label = sym.name if off == 0 else f"{sym.name}+0x{off:x}"
                return label, sym.kind

    return f"0x{reloc.to_addr:08x}", "unknown"


def _clean_c_text(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return text


def load_c_sources_cache() -> tuple[list[tuple[str, str]], list[tuple[str, str]]]:
    """Précharge (chemin_relatif, texte_nettoyé) pour include/*.h et src/**/*.{c,cpp}."""
    inc_cache = [
        (p.relative_to(ROOT).as_posix(), _clean_c_text(p.read_text(encoding="utf-8", errors="ignore")))
        for p in sorted((ROOT / "include").glob("*.h"))
    ]
    src_files = sorted([
        *(ROOT / "src").rglob("*.c"),
        *(ROOT / "src").rglob("*.cpp"),
    ])
    src_cache = [
        (p.relative_to(ROOT).as_posix(), _clean_c_text(p.read_text(encoding="utf-8", errors="ignore")))
        for p in src_files
    ]
    return inc_cache, src_cache


def extract_prototypes(
    needed_fns: set[str],
    cache: tuple[list[tuple[str, str]], list[tuple[str, str]]] | None = None,
) -> dict[str, tuple[str, str]]:
    """Retourne {nom_fn: (signature, chemin_relatif)} par priorité include/ -> def src/ -> extern src/."""
    if not needed_fns:
        return {}
    found: dict[str, tuple[str, str]] = {}
    remaining = set(needed_fns)

    inc_entries, src_entries = cache if cache is not None else load_c_sources_cache()

    def scan_entries(entries: list[tuple[str, str]], mode: str) -> None:
        nonlocal remaining
        if not remaining:
            return
        for rel, cleaned in entries:
            hits = [n for n in remaining if n in cleaned]
            if not hits:
                continue
            names_alt = "|".join(re.escape(n) for n in hits)
            if mode == "header":
                pat = re.compile(
                    rf"^[ \t]*((?:extern\s+)?(?:inline\s+|static\s+)?[A-Za-z_][\w\s\*]*?\b({names_alt})\s*\([^;{{]*\))\s*;",
                    re.M,
                )
            elif mode == "def":
                pat = re.compile(
                    rf"^((?:[A-Za-z_][\w\s\*]*?\s+\*?|\*?)\b({names_alt})\s*\([^;{{]*\))\s*\{{",
                    re.M,
                )
            else:
                pat = re.compile(
                    rf"^[ \t]*((?:extern\s+)?[A-Za-z_][\w\s\*]*?\b({names_alt})\s*\([^;{{]*\))\s*;",
                    re.M,
                )
            for m in pat.finditer(cleaned):
                sig = re.sub(r"\s+", " ", m.group(1)).strip()
                fn_name = m.group(2)
                if fn_name in found:
                    continue
                if sig.startswith(("typedef ", "#", "return ", "if ", "while ", "for ", "switch ", "else ")):
                    continue
                if sig.startswith("extern "):
                    sig = sig[len("extern "):].strip()
                if "(*" in sig.split("(", 1)[0]:
                    continue
                found[fn_name] = (sig, rel)
                remaining.discard(fn_name)
            if not remaining:
                return

    scan_entries(inc_entries, "header")
    scan_entries(src_entries, "def")
    scan_entries(src_entries, "extern")
    return found


def extract_global_decls(
    needed_globals: set[str],
    cache: tuple[list[tuple[str, str]], list[tuple[str, str]]] | None = None,
) -> tuple[dict[str, tuple[str, str]], dict[str, dict[str, int]]]:
    """Retourne ({nom: (decl, chemin_include)}, {nom: {type: count_dans_src}})."""
    if not needed_globals:
        return {}, {}
    in_headers: dict[str, tuple[str, str]] = {}
    remaining = set(needed_globals)
    inc_entries, src_entries = cache if cache is not None else load_c_sources_cache()

    for rel, cleaned in inc_entries:
        hits = [n for n in remaining if n in cleaned]
        if not hits:
            continue
        names_alt = "|".join(re.escape(n) for n in hits)
        pat = re.compile(
            rf"^[ \t]*(extern\s+[^;{{=]*?\b({names_alt})\b[^;{{=]*)\s*;",
            re.M,
        )
        for m in pat.finditer(cleaned):
            decl = re.sub(r"\s+", " ", m.group(1)).strip()
            gname = m.group(2)
            if re.search(rf"\b{re.escape(gname)}\s*\(", decl):
                continue
            if gname not in in_headers:
                in_headers[gname] = (decl, rel)
                remaining.discard(gname)

    in_src: dict[str, Counter] = {n: Counter() for n in remaining}
    if remaining:
        for _, cleaned in src_entries:
            hits = [n for n in remaining if n in cleaned]
            if not hits:
                continue
            names_alt = "|".join(re.escape(n) for n in hits)
            pat = re.compile(
                rf"^[ \t]*extern\s+([^;{{=\n]+?)\s*\b({names_alt})\b\s*(\[[^\]]*\])?\s*;",
                re.M,
            )
            for m in pat.finditer(cleaned):
                ty = re.sub(r"\s+", " ", m.group(1)).strip()
                gname = m.group(2)
                arr = "[]" if m.group(3) else ""
                if "(" in ty:
                    continue
                in_src[gname][f"{ty}{arr}"] += 1

    src_summary = {n: dict(c.most_common()) for n, c in in_src.items() if c}
    return in_headers, src_summary


def _read_yaml_base_addr(yaml_path: Path, default: int) -> int:
    if not yaml_path.exists():
        return default
    m = re.search(r"^\s*base_address:\s*(0x[0-9a-fA-F]+|\d+)\b", yaml_path.read_text(encoding="utf-8"), re.M)
    return int(m.group(1), 0) if m else default


def load_module_binary(mod_name: str) -> tuple[int, bytes] | None:
    """Charge (base_address, octets) depuis extract/ pour le module donné, ou None si absent."""
    base = "main" if mod_name.startswith("main:") else mod_name
    if base == "main":
        bin_path = EXTRACT_DIR / "arm9" / "arm9.bin"
        if not bin_path.exists():
            return None
        return _read_yaml_base_addr(EXTRACT_DIR / "arm9" / "arm9.yaml", 0x02000000), bin_path.read_bytes()
    if base in ("itcm", "dtcm"):
        bin_path = EXTRACT_DIR / "arm9" / f"{base}.bin"
        if not bin_path.exists():
            return None
        default = 0x01FF8000 if base == "itcm" else 0x027E0000
        return _read_yaml_base_addr(EXTRACT_DIR / "arm9" / f"{base}.yaml", default), bin_path.read_bytes()
    if base.startswith("ov") and base[2:].isdigit():
        ov_id = int(base[2:])
        ov_yaml = EXTRACT_DIR / "arm9_overlays" / "overlays.yaml"
        if not ov_yaml.exists():
            return None
        in_entry = False
        base_addr: int | None = None
        file_name: str | None = None
        for line in ov_yaml.read_text(encoding="utf-8").splitlines():
            m_id = re.match(r"^\s*-\s*id:\s*(\d+)\s*$", line)
            if m_id:
                if in_entry:
                    break
                in_entry = int(m_id.group(1)) == ov_id
                continue
            if not in_entry:
                continue
            m_base = re.match(r"^\s*base_address:\s*(0x[0-9a-fA-F]+|\d+)\s*$", line)
            if m_base:
                base_addr = int(m_base.group(1), 0)
            m_file = re.match(r"^\s*file_name:\s*(\S+)\s*$", line)
            if m_file:
                file_name = m_file.group(1)
        if base_addr is None or not file_name:
            return None
        bin_path = EXTRACT_DIR / "arm9_overlays" / file_name
        if not bin_path.exists():
            return None
        return base_addr, bin_path.read_bytes()
    return None


def extract_pool_constants(
    fn: Function,
    base_addr: int,
    binary: bytes,
    reloc_load_addrs: set[int],
) -> list[tuple[int, int]]:
    """Extrait les constantes u32 non relogées des literal pools (LDR PC-relative) de fn."""
    if fn.addr < base_addr or fn.addr + fn.size > base_addr + len(binary):
        return []
    fn_relocs = {a for a in reloc_load_addrs if fn.addr <= a < fn.addr + fn.size}
    pool_data = set(fn_relocs)
    consts: dict[int, int] = {}

    if fn.mode == "thumb":
        for a in fn_relocs:
            pool_data.add(a + 2)
        for addr in range(fn.addr, fn.addr + fn.size - 1, 2):
            if addr in pool_data:
                continue
            insn = struct.unpack_from("<H", binary, addr - base_addr)[0]
            if (insn & 0xF800) == 0x4800:
                target = ((addr + 4) & ~3) + ((insn & 0xFF) << 2)
                if fn.addr <= target <= fn.addr + fn.size - 4:
                    pool_data.add(target)
                    pool_data.add(target + 2)
                    if target not in reloc_load_addrs:
                        consts[target] = struct.unpack_from("<I", binary, target - base_addr)[0]
    else:
        for addr in range(fn.addr, fn.addr + fn.size - 3, 4):
            if addr in pool_data:
                continue
            insn = struct.unpack_from("<I", binary, addr - base_addr)[0]
            if (insn >> 28) == 0xF:
                continue
            if (insn & 0x0F7F0000) == 0x051F0000:
                imm = insn & 0xFFF
                target = (addr + 8 + imm) if (insn & 0x00800000) else (addr + 8 - imm)
                if fn.addr <= target <= fn.addr + fn.size - 4 and (target % 4) == 0:
                    pool_data.add(target)
                    if target not in reloc_load_addrs:
                        consts[target] = struct.unpack_from("<I", binary, target - base_addr)[0]

    return sorted(consts.items())


def _format_pool_const(val: int) -> str:
    return f"0x{val:08x}" if val >= 0x01000000 else f"0x{val:x}"


def build_cluster_context(
    mod_name: str,
    fns: list[Function],
    relocs: list[Reloc],
    by_addr: dict[str, dict[int, Symbol]],
    sized_index: dict[str, tuple[list[int], list[Symbol]]],
    include_protos: bool = True,
    include_globals: bool = True,
    source_cache: tuple[list[tuple[str, str]], list[tuple[str, str]]] | None = None,
    module_binary: tuple[int, bytes] | None = None,
) -> dict:
    base_mod = "main" if mod_name.startswith("main:") else mod_name
    reloc_addrs = [r.from_addr for r in relocs]
    cluster_fn_names = {f.name for f in fns}
    called_fns: list[str] = []
    seen_called: set[str] = set()
    ref_globals: list[str] = []
    seen_globals: set[str] = set()
    fn_entries: list[dict] = []

    for f in reversed(fns):
        lo = bisect.bisect_left(reloc_addrs, f.addr)
        hi = bisect.bisect_left(reloc_addrs, f.addr + f.size)
        calls: list[str] = []
        seen_f_calls: set[str] = set()
        pool: list[dict[str, str]] = []
        reloc_load_addrs: set[int] = set()

        for r in relocs[lo:hi]:
            if r.kind in ("arm_call", "arm_call_thumb", "arm_branch"):
                if r.kind == "arm_branch" and f.addr <= r.to_addr < f.addr + f.size:
                    continue
                tname, _ = resolve_reloc_symbol(r, base_mod, by_addr, sized_index)
                if tname not in seen_f_calls:
                    seen_f_calls.add(tname)
                    calls.append(tname)
                if tname not in cluster_fn_names and tname not in seen_called and not tname.startswith("0x"):
                    seen_called.add(tname)
                    called_fns.append(tname)
            elif r.kind == "load":
                reloc_load_addrs.add(r.from_addr)
                tname, tkind = resolve_reloc_symbol(r, base_mod, by_addr, sized_index)
                pool.append({
                    "from": f"0x{r.from_addr:08x}",
                    "target": tname,
                    "kind": tkind,
                })
                base_sym = tname.split("+", 1)[0]
                if tkind == "function":
                    if base_sym not in cluster_fn_names and base_sym not in seen_called:
                        seen_called.add(base_sym)
                        called_fns.append(base_sym)
                elif tkind in ("data", "bss") and base_sym not in seen_globals:
                    seen_globals.add(base_sym)
                    ref_globals.append(base_sym)

        if module_binary is not None:
            for caddr, cval in extract_pool_constants(f, module_binary[0], module_binary[1], reloc_load_addrs):
                pool.append({
                    "from": f"0x{caddr:08x}",
                    "target": _format_pool_const(cval),
                    "kind": "const",
                })
            pool.sort(key=lambda p: int(p["from"], 16))

        fn_entries.append({
            "addr": f"0x{f.addr:08x}",
            "size": f.size,
            "name": f.name,
            "calls": calls,
            "pool": pool,
        })

    if source_cache is None and (include_protos or include_globals):
        source_cache = load_c_sources_cache()
    protos = extract_prototypes(set(called_fns), source_cache) if include_protos else {}
    missing_protos = [n for n in called_fns if n not in protos] if include_protos else []
    hdr_globals, src_globals = extract_global_decls(set(ref_globals), source_cache) if include_globals else ({}, {})

    start_addr = min(f.addr for f in fns)
    end_addr = max(f.addr + f.size for f in fns)
    return {
        "module": mod_name,
        "start": f"0x{start_addr:08x}",
        "end": f"0x{end_addr:08x}",
        "fns": len(fns),
        "bytes": sum(f.size for f in fns),
        "functions_rev": fn_entries,
        "prototypes": {k: {"sig": v[0], "file": v[1]} for k, v in sorted(protos.items())},
        "missing_prototypes": missing_protos,
        "header_globals": {k: {"decl": v[0], "file": v[1]} for k, v in sorted(hdr_globals.items())},
        "src_globals": {k: src_globals[k] for k in ref_globals if k in src_globals},
    }


def format_cluster_context(ctx: dict) -> str:
    lines = [
        f"# Contexte {ctx['module']} {ctx['start']}–{ctx['end']} ({ctx['fns']} fns, {ctx['bytes']} o, ordre inverse)"
    ]
    for fn in ctx["functions_rev"]:
        lines.append(f"{fn['addr']} (0x{fn['size']:x}) {fn['name']}")
        if fn["calls"]:
            lines.append(f"  calls: {', '.join(fn['calls'])}")
        if fn["pool"]:
            items = [
                f"{p['from'][2:]}={p['target']}"
                if p["kind"] == "const"
                else f"{p['from'][2:]}->{p['target']}" + (" (fn)" if p["kind"] == "function" else "")
                for p in fn["pool"]
            ]
            lines.append(f"  pool: {', '.join(items)}")
    if ctx["prototypes"]:
        lines.append("Prototypes connus :")
        for _, info in sorted(ctx["prototypes"].items(), key=lambda kv: (kv[1]["file"], kv[0])):
            lines.append(f"  {info['sig']};  /* {info['file']} */")
    if ctx["missing_prototypes"]:
        lines.append(f"Sans prototype connu : {', '.join(ctx['missing_prototypes'])}")
    if ctx["header_globals"]:
        lines.append("Globales dans include/ :")
        for _, info in sorted(ctx["header_globals"].items(), key=lambda kv: (kv[1]["file"], kv[0])):
            lines.append(f"  {info['decl']};  /* {info['file']} */")
    if ctx["src_globals"]:
        lines.append("Globales hors include/ (vues dans src/) :")
        for name, counts in ctx["src_globals"].items():
            summary = ", ".join(f"{ty}:{cnt}" for ty, cnt in counts.items())
            multi = " [types multiples]" if len(counts) > 1 else ""
            lines.append(f"  {name}: {summary}{multi}")
    return "\n".join(lines)


def parse_delinks(path: Path) -> tuple[tuple[int, int] | None, list[Unit]]:
    text_range = None
    units: list[Unit] = []
    current: Unit | None = None
    for raw in path.read_text(encoding="utf-8").splitlines():
        line = raw.rstrip()
        if not line.strip():
            continue
        if not line[0].isspace() and line.endswith(":"):
            current = Unit(line[:-1].strip())
            units.append(current)
            continue
        m = SECTION_RE.match(line)
        if m:
            sec, start, end = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
            if sec == ".text":
                if current is None:
                    text_range = (start, end)
                else:
                    current.text.append((start, end))
            continue
        if current is not None and line.strip() == "complete":
            current.complete = True
    return text_range, units


def parse_symbols(path: Path, text_range: tuple[int, int] | None) -> list[Function]:
    fns = []
    for line in path.read_text(encoding="utf-8").splitlines():
        m = SYM_RE.match(line)
        if not m:
            continue
        addr = int(m.group(4), 16)
        if text_range and not (text_range[0] <= addr < text_range[1]):
            continue
        fns.append(Function(m.group(1), addr, int(m.group(3), 16), mode=m.group(2)))
    fns.sort(key=lambda f: f.addr)
    return fns


def load_report(cached: bool) -> dict[str, dict[str, float]]:
    """Retourne {report_unit_name: {function_name: fuzzy_pct}}."""
    if not cached:
        if not (BUILD_DIR / "objdiff.json").exists():
            print("[!] build/objdiff.json absent : lancer `python scripts/build.py` d'abord.", file=sys.stderr)
        elif OBJDIFF_CLI.exists():
            subprocess.run(
                [str(OBJDIFF_CLI), "-C", str(BUILD_DIR), "report", "generate", "-o", str(REPORT_JSON)],
                check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
            )
    if not REPORT_JSON.exists():
        print("[!] Aucun rapport objdiff : les % de matching seront absents.", file=sys.stderr)
        return {}
    data = json.loads(REPORT_JSON.read_text(encoding="utf-8"))
    out: dict[str, dict[str, float]] = {}
    for u in data.get("units", []):
        if not u["name"].startswith("src/"):
            continue
        out[u["name"]] = {
            fn["name"]: float(fn.get("fuzzy_match_percent", 0.0)) for fn in u.get("functions", [])
        }
    return out


def load_modules(cached: bool = False, need_report: bool = True) -> dict[str, Module]:
    report = load_report(cached) if need_report else {}
    modules: dict[str, Module] = {}
    for name, d in module_dirs().items():
        delinks, symbols = d / "delinks.txt", d / "symbols.txt"
        if not (delinks.exists() and symbols.exists()):
            continue
        text_range, units = parse_delinks(delinks)
        fns = parse_symbols(symbols, text_range)
        ranges = sorted((s, e, u) for u in units for (s, e) in u.text)
        i = 0
        for fn in fns:
            while i < len(ranges) and ranges[i][1] <= fn.addr:
                i += 1
            if i < len(ranges) and ranges[i][0] <= fn.addr < ranges[i][1]:
                unit = ranges[i][2]
                fn.unit = unit.name
                fn.pct = report.get(unit.report_name, {}).get(fn.name)
        modules[name] = Module(name, text_range or (0, 0), fns, units)
    if "main" in modules:
        base = modules["main"]
        for sub, (lo, hi) in MAIN_SPLITS.items():
            modules[sub] = Module(sub, (lo, hi), [f for f in base.functions if lo <= f.addr < hi], base.units)
    return modules


def stats(mod: Module) -> dict:
    complete_units = {u.name for u in mod.units if u.complete}
    fns = mod.functions
    in_c = [f for f in fns if f.unit]
    measured = [f for f in in_c if f.pct is not None]
    total_b = sum(f.size for f in fns)
    in_c_b = sum(f.size for f in in_c)
    w = sum(f.size for f in measured)
    remaining = [f for f in fns if not f.unit]
    return {
        "fns": len(fns),
        "bytes": total_b,
        "named": sum(f.named for f in fns),
        "in_c": len(in_c),
        "in_c_bytes": in_c_b,
        "complete_units": sum(1 for u in mod.units if u.complete and any(f.unit == u.name for f in fns)),
        "wip_units": sum(1 for u in mod.units if not u.complete and any(f.unit == u.name for f in fns)),
        "complete_fns": sum(1 for f in in_c if f.unit in complete_units),
        "complete_bytes": sum(f.size for f in in_c if f.unit in complete_units),
        "exact": sum(1 for f in measured if f.pct >= 100.0),
        "ok": sum(1 for f in measured if f.pct >= f.threshold),
        "below": sum(1 for f in measured if f.pct < f.threshold),
        "unmeasured": len(in_c) - len(measured),
        "weighted": (sum(f.size * f.pct for f in measured) / w) if w else None,
        "rem_fns": len(remaining),
        "rem_bytes": sum(f.size for f in remaining),
        "lots": math.ceil(len(remaining) / FNS_PER_LOT),
    }


def pct(a: int, b: int) -> str:
    return f"{100.0 * a / b:5.1f} %" if b else "    – "


def resolve(mods: dict[str, Module], names: list[str]) -> list[Module]:
    if not names:
        names = [n for n in mods if n != "main"]
    out = []
    for n in names:
        if n not in mods:
            sys.exit(f"Module inconnu : {n} (choix : {', '.join(mods)})")
        out.append(mods[n])
    return out


def cmd_summary(args) -> None:
    mods = load_modules(args.cached)
    rows = resolve(mods, args.modules)
    hdr = f"{'module':<16}{'fns':>6}{'en C':>7}{'%':>9}{'exact':>7}{'>=seuil':>8}{'<seuil':>7}{'match':>9}{'compl.':>7}{'WIP':>5}{'reste fns':>10}{'reste o':>10}{'lots':>6}"
    print(hdr)
    print("-" * len(hdr))
    for m in rows:
        s = stats(m)
        wm = f"{s['weighted']:6.2f} %" if s["weighted"] is not None else "     – "
        print(
            f"{m.name:<16}{s['fns']:>6}{s['in_c']:>7}{pct(s['in_c'], s['fns']):>9}{s['exact']:>7}{s['ok']:>8}"
            f"{s['below']:>7}{wm:>9}{s['complete_units']:>7}{s['wip_units']:>5}{s['rem_fns']:>10}{s['rem_bytes']:>10}{s['lots']:>6}"
        )
    print(f"\n(lots = reste fns / {FNS_PER_LOT} ; seuil = {DEFAULT_THRESHOLD:.0f} %, {BIG_FN_THRESHOLD:.0f} % si > {BIG_FN_SIZE} o ;"
          " match = moyenne pondérée par la taille des fns en C ; main:sdk n'est pas une cible Phase 5)")


def find_gaps(mod: Module) -> list[list[Function]]:
    """Regroupe les fonctions non couvertes en plages d'adresses contiguës."""
    gaps: list[list[Function]] = []
    for f in mod.functions:
        if f.unit:
            continue
        if gaps and gaps[-1][-1].addr + gaps[-1][-1].size == f.addr:
            gaps[-1].append(f)
        else:
            gaps.append([f])
    return gaps


def cmd_gaps(args) -> None:
    mod = resolve(load_modules(need_report=False), [args.module])[0]
    gaps = find_gaps(mod)
    if args.sort == "size":
        gaps.sort(key=lambda g: -sum(f.size for f in g))
    print(f"{mod.name} : {len(gaps)} plage(s) restante(s), {sum(len(g) for g in gaps)} fns, "
          f"{sum(f.size for g in gaps for f in g)} o")
    for g in gaps[: args.limit]:
        start, end = g[0].addr, g[-1].addr + g[-1].size
        named = [f.name for f in g if f.named]
        print(f"  0x{start:08x}–0x{end:08x}  {len(g):4d} fns  {end - start:7d} o"
              + (f"  nommées: {', '.join(named[:4])}{'…' if len(named) > 4 else ''}" if named else ""))
        if args.verbose:
            for f in g:
                print(f"      0x{f.addr:08x} {f.size:6d} o  {f.name}")
    if len(gaps) > args.limit:
        print(f"  … {len(gaps) - args.limit} plage(s) de plus (--limit)")


def slice_clusters(fns: list[Function], min_c: int, max_c: int, max_bytes: int) -> list[list[Function]]:
    """Découpe une plage contiguë de fonctions en grappes équilibrées pour sous-agents."""
    clusters: list[list[Function]] = []
    cur: list[Function] = []
    cur_bytes = 0
    for f in fns:
        if cur and (
            len(cur) >= max_c
            or (
                cur_bytes + f.size > max_bytes
                and (len(cur) >= 2 or cur_bytes >= max_bytes // 2 or f.size >= max_bytes)
            )
        ):
            clusters.append(cur)
            cur = []
            cur_bytes = 0
        cur.append(f)
        cur_bytes += f.size
    if cur:
        clusters.append(cur)

    # Évite une dernière grappe orpheline trop petite.
    if len(clusters) >= 2 and len(clusters[-1]) < min_c:
        max_soft_bytes = int(max_bytes * 1.25)
        prev_bytes = sum(f.size for f in clusters[-2])
        last_bytes = sum(f.size for f in clusters[-1])
        if len(clusters[-2]) + len(clusters[-1]) <= max_c + 1 and prev_bytes + last_bytes <= max_soft_bytes:
            clusters[-2].extend(clusters[-1])
            clusters.pop()
        else:
            while len(clusters[-1]) < min_c and len(clusters[-2]) > min_c:
                cand = clusters[-2][-1]
                if last_bytes + cand.size > max_soft_bytes:
                    break
                clusters[-1].insert(0, clusters[-2].pop())
                last_bytes += cand.size
    return clusters


def cluster_suffix(index: int, total: int) -> str:
    """Retourne '' si unique, sinon '_a'..' _z', '_aa'... (base 26)."""
    if total == 1:
        return ""
    out = []
    n = index
    while True:
        out.append(chr(ord("a") + (n % 26)))
        n = n // 26 - 1
        if n < 0:
            break
    return "_" + "".join(reversed(out))


def cmd_plan(args) -> None:
    mod = resolve(load_modules(need_report=False), [args.module])[0]
    gaps = find_gaps(mod)
    if not gaps:
        if args.json:
            print(json.dumps({"module": mod.name, "total_fns": 0, "total_bytes": 0, "clusters": []}, indent=2))
        else:
            print(f"{mod.name} : aucune fonction restante.")
        return

    if args.from_addr is not None:
        try:
            from_addr = int(args.from_addr, 0)
        except ValueError:
            sys.exit(f"Adresse invalide pour --from : {args.from_addr}")
        filtered: list[list[Function]] = []
        for g in gaps:
            sub = [f for f in g if f.addr >= from_addr]
            if sub:
                filtered.append(sub)
        if not filtered:
            avail = ", ".join(f"0x{g[0].addr:08x}–0x{g[-1].addr + g[-1].size:08x}" for g in gaps[:5])
            sys.exit(f"Aucune fonction restante >= 0x{from_addr:08x} dans {mod.name} (plages : {avail}).")
        spans = filtered
    else:
        spans = gaps

    selected: list[list[Function]] = []
    selected_fns = 0
    target_fns = args.fns
    soft_min_fns = max(1, int(target_fns * 0.8))

    for g in spans:
        for cl in slice_clusters(g, args.min_cluster, args.max_cluster, args.max_bytes):
            if selected_fns >= target_fns:
                break
            if selected_fns >= soft_min_fns and (selected_fns + len(cl) - target_fns) > (target_fns - selected_fns):
                break
            selected.append(cl)
            selected_fns += len(cl)
        if selected_fns >= target_fns:
            break

    tot_bytes = sum(f.size for cl in selected for f in cl)

    contexts: list[dict] | None = None
    want_briefs = bool(getattr(args, "briefs", None))
    if getattr(args, "context", False) or want_briefs:
        _, mod_dir = resolve_module_dir(mod.name)
        relocs = load_relocs(mod_dir)
        by_addr, sized_index = load_all_symbols()
        source_cache = load_c_sources_cache()
        module_binary = load_module_binary(mod.name)
        contexts = [
            build_cluster_context(
                mod.name,
                cl,
                relocs,
                by_addr,
                sized_index,
                source_cache=source_cache,
                module_binary=module_binary,
            )
            for cl in selected
        ]

    if args.json:
        payload = {
            "module": mod.name,
            "total_fns": selected_fns,
            "total_bytes": tot_bytes,
            "clusters": [
                {
                    "index": idx,
                    "start": f"0x{cl[0].addr:08x}",
                    "end": f"0x{cl[-1].addr + cl[-1].size:08x}",
                    "fns": len(cl),
                    "bytes": cl[-1].addr + cl[-1].size - cl[0].addr,
                    "functions_rev": [
                        {
                            "name": f.name,
                            "addr": f"0x{f.addr:08x}",
                            "size": f.size,
                            "named": f.named,
                        }
                        for f in reversed(cl)
                    ],
                    **({"context": contexts[idx - 1]} if contexts is not None else {}),
                }
                for idx, cl in enumerate(selected, 1)
            ],
        }
        print(json.dumps(payload, indent=2, ensure_ascii=False))
        return

    first_start = selected[0][0].addr
    last_end = selected[-1][-1].addr + selected[-1][-1].size
    print(f"{mod.name} : lot proposé = {selected_fns} fns, {tot_bytes} o, {len(selected)} grappe(s) "
          f"(0x{first_start:08x}–0x{last_end:08x})")
    for idx, cl in enumerate(selected, 1):
        start, end = cl[0].addr, cl[-1].addr + cl[-1].size
        big_cnt = sum(1 for f in cl if f.size > BIG_FN_SIZE)
        big_note = f" [>1K: {big_cnt}]" if big_cnt else ""
        print(f"Grappe {idx} : 0x{start:08x}–0x{end:08x}  ({len(cl)} fns, {end - start} o){big_note}")
        rev_items = ", ".join(
            f"{f.name} ({f.size}{'*' if f.size > BIG_FN_SIZE else ''})"
            for f in reversed(cl)
        )
        print(f"  fns (ordre inverse) : {rev_items}")

    if args.delinks:
        prefix = args.delinks[:-2] if args.delinks.endswith(".c") else args.delinks
        print("\n# delinks.txt")
        for idx, cl in enumerate(selected):
            start, end = cl[0].addr, cl[-1].addr + cl[-1].size
            suffix = cluster_suffix(idx, len(selected))
            print(f"{prefix}{suffix}.c:")
            print(f"    .text       start:0x{start:08x} end:0x{end:08x}")

    if want_briefs and contexts is not None:
        brief_dir = Path(args.briefs)
        brief_dir.mkdir(parents=True, exist_ok=True)
        sys.path.insert(0, str(Path(__file__).resolve().parent))
        import ghidra_query as gq  # local sibling script

        gq_mods = gq.get_module_map()
        base_mod = "main" if mod.name.startswith("main:") else mod.name
        space = gq_mods[base_mod][2] if base_mod in gq_mods else "ram"
        prefix_clean = (
            (args.delinks[:-2] if args.delinks.endswith(".c") else args.delinks)
            if args.delinks
            else None
        )
        print(f"\n# Briefs générés dans {brief_dir.as_posix()}/")
        ghidra_ok = True
        for idx, (cl, ctx) in enumerate(zip(selected, contexts), 1):
            suffix = cluster_suffix(idx - 1, len(selected))
            if prefix_clean:
                unit_path = f"{prefix_clean}{suffix}.c"
                fname = Path(unit_path).stem + ".txt"
            else:
                unit_path = f"grappe_{idx}"
                fname = f"grappe_{idx}.txt"
            parts = [
                f"# Brief {unit_path} ({ctx['module']} {ctx['start']}–{ctx['end']}, {ctx['fns']} fns, {ctx['bytes']} o)",
                format_cluster_context(ctx),
            ]
            if ghidra_ok:
                refs = [gq.format_ghidra_addr(space, f.addr) for f in reversed(cl)]
                try:
                    ordered = gq.decompile_refs(gq.DEFAULT_URL, refs)
                    parts.append("## Pseudo-C Ghidra (ordre inverse)\n" + gq.format_decompiled_blocks(ordered))
                except Exception as exc:
                    ghidra_ok = False
                    parts.append(f"## Pseudo-C Ghidra indisponible ({exc})")
            out_file = brief_dir / fname
            out_file.write_text("\n\n".join(parts) + "\n", encoding="utf-8")
            print(f"  {out_file.as_posix()}  ({ctx['fns']} fns, {ctx['bytes']} o)")

    if contexts is not None and getattr(args, "context", False):
        for idx, ctx in enumerate(contexts, 1):
            print(f"\n--- Grappe {idx} ---")
            print(format_cluster_context(ctx))


def cmd_context(args) -> None:
    mod = resolve(load_modules(need_report=False), [args.module])[0]
    target = args.start
    selected: list[Function] = []

    if args.end is None and ("/" in target or "\\" in target or target.endswith(".c") or target.endswith(".cpp")):
        norm = target.replace("\\", "/")
        unit = next((u for u in mod.units if u.name == norm or u.report_name == norm), None)
        if unit is None:
            sys.exit(f"Unité introuvable dans {mod.name} : {target}")
        selected = [f for f in mod.functions if f.unit == unit.name]
    else:
        try:
            start_addr = int(target, 0)
        except ValueError:
            sys.exit(f"Adresse ou unité invalide : {target}")
        if args.end is not None:
            try:
                end_addr = int(args.end, 0)
            except ValueError:
                sys.exit(f"Adresse de fin invalide : {args.end}")
            selected = [f for f in mod.functions if start_addr <= f.addr < end_addr]
        else:
            selected = [f for f in mod.functions if f.addr <= start_addr < f.addr + f.size]

    if not selected:
        sys.exit(f"Aucune fonction trouvée pour {args.module} ({target}" + (f"..{args.end}" if args.end else "") + ").")

    _, mod_dir = resolve_module_dir(mod.name)
    relocs = load_relocs(mod_dir)
    by_addr, sized_index = load_all_symbols()
    module_binary = load_module_binary(mod.name)
    ctx = build_cluster_context(
        mod.name,
        selected,
        relocs,
        by_addr,
        sized_index,
        include_protos=not args.no_prototypes,
        include_globals=not args.no_globals,
        module_binary=module_binary,
    )
    if args.json:
        print(json.dumps(ctx, indent=2, ensure_ascii=False))
    else:
        print(format_cluster_context(ctx))


def cmd_wip(args) -> None:
    mod = resolve(load_modules(args.cached), [args.module])[0]
    below = args.below
    items = [
        f for f in mod.functions
        if f.unit and (f.pct is None or f.pct < (below if below is not None else f.threshold))
    ]
    items.sort(key=lambda f: (f.unit, f.addr))
    print(f"{mod.name} : {len(items)} fonction(s) sous le seuil")
    cur = None
    for f in items:
        if f.unit != cur:
            cur = f.unit
            print(f"  {cur}")
        p = f"{f.pct:6.2f} %" if f.pct is not None else "  absent"
        print(f"    0x{f.addr:08x} {f.size:6d} o  {p}  {f.name}")


def cmd_status(args) -> None:
    mods = load_modules(args.cached)
    rows = resolve(mods, args.modules) if args.modules else [
        mods[n] for n in mods if n not in ("main", "main:sdk")
    ]
    print("| Module | Fns en C | Octets en C | `complete` (unités / fns) | Exactes | ≥ seuil | Match pondéré | Reste (fns / o) | Lots estimés |")
    print("| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |")
    tot = {"fns": 0, "in_c": 0, "bytes": 0, "in_c_bytes": 0, "rem_fns": 0, "rem_bytes": 0, "lots": 0}
    for m in rows:
        s = stats(m)
        for k in tot:
            tot[k] += s[k]
        wm = f"{s['weighted']:.2f} %" if s["weighted"] is not None else "–"
        print(f"| `{m.name}` | {s['in_c']} / {s['fns']} | {s['in_c_bytes']} / {s['bytes']} | "
              f"{s['complete_units']} / {s['complete_fns']} | {s['exact']} | {s['ok']} | {wm} | "
              f"{s['rem_fns']} / {s['rem_bytes']} | {s['lots']} |")
    print(f"| **Total** | **{tot['in_c']} / {tot['fns']}** | **{tot['in_c_bytes']} / {tot['bytes']}** | | | | | "
          f"**{tot['rem_fns']} / {tot['rem_bytes']}** | **{tot['lots']}** |")


def main() -> int:
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8")
    p = argparse.ArgumentParser(description="Suivi d'avancement de la décompilation.")
    p.add_argument("--cached", action="store_true", help="Réutiliser build/report.json sans le régénérer.")
    sub = p.add_subparsers(dest="cmd", required=True)

    s = sub.add_parser("summary", help="Tableau d'avancement par module.")
    s.add_argument("modules", nargs="*")
    s.set_defaults(func=cmd_summary)

    g = sub.add_parser("gaps", help="Plages .text non couvertes par une unité src/.")
    g.add_argument("module")
    g.add_argument("--limit", type=int, default=30)
    g.add_argument("--sort", choices=("addr", "size"), default="addr")
    g.add_argument("-v", "--verbose", action="store_true", help="Lister chaque fonction.")
    g.set_defaults(func=cmd_gaps)

    pl = sub.add_parser("plan", help="Découpe un lot en grappes contiguës prêtes pour sous-agents.")
    pl.add_argument("module")
    pl.add_argument("--from", dest="from_addr", default=None, help="Adresse hex de début (ex. 0x021cc210).")
    pl.add_argument("--fns", type=int, default=FNS_PER_LOT, help=f"Nombre cible de fonctions (défaut : {FNS_PER_LOT}).")
    pl.add_argument("--min-cluster", type=int, default=DEFAULT_CLUSTER_MIN,
                    help=f"Taille min d'une grappe (défaut : {DEFAULT_CLUSTER_MIN}).")
    pl.add_argument("--max-cluster", type=int, default=DEFAULT_CLUSTER_MAX,
                    help=f"Taille max d'une grappe (défaut : {DEFAULT_CLUSTER_MAX}).")
    pl.add_argument("--max-bytes", type=int, default=DEFAULT_CLUSTER_BYTES,
                    help=f"Taille max en octets d'une grappe (défaut : {DEFAULT_CLUSTER_BYTES}).")
    pl.add_argument("--delinks", default=None, help="Préfixe d'unité pour générer le bloc delinks.txt (ex. src/ov000/lot9).")
    pl.add_argument("--context", action="store_true", help="Afficher le contexte pré-résolu (pools, appels, prototypes) de chaque grappe.")
    pl.add_argument("--briefs", default=None, metavar="DIR",
                    help="Écrire 1 fichier brief autonome (context + pseudo-C Ghidra nettoyé) par grappe dans DIR (ex. build/lot_briefs).")
    pl.add_argument("--json", action="store_true", help="Sortie structurée JSON.")
    pl.set_defaults(func=cmd_plan)

    cx = sub.add_parser("context", help="Pré-résout pools littéraux, appels, prototypes et globales d'une plage ou unité.")
    cx.add_argument("module")
    cx.add_argument("start", help="Adresse hex de début (ex. 0x021cc210) ou nom d'unité (ex. src/ov000/field_pal_copy.c).")
    cx.add_argument("end", nargs="?", default=None, help="Adresse hex de fin (exclue). Omise : fonction unique à START ou unité.")
    cx.add_argument("--no-prototypes", action="store_true", help="Ne pas extraire les prototypes C depuis include/ et src/.")
    cx.add_argument("--no-globals", action="store_true", help="Ne pas lister les déclarations de globales depuis include/ et src/.")
    cx.add_argument("--json", action="store_true", help="Sortie structurée JSON.")
    cx.set_defaults(func=cmd_context)

    w = sub.add_parser("wip", help="Fonctions en C sous le seuil de matching.")
    w.add_argument("module")
    w.add_argument("--below", type=float, default=None,
                   help="Seuil explicite (défaut : 95 %%, ou 90 %% pour les fns > 1 Ko).")
    w.set_defaults(func=cmd_wip)

    st = sub.add_parser("status", help="Bloc Markdown pour PLAN.md / JOURNAL.md.")
    st.add_argument("modules", nargs="*")
    st.set_defaults(func=cmd_status)

    args = p.parse_args()
    args.func(args)
    return 0


if __name__ == "__main__":
    sys.exit(main())
