#!/usr/bin/env python3
"""Symbol management & Ghidra <-> dsd synchronization helper for Magical Starsign (EU)."""

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG_ARM9 = ROOT / "config" / "arm9"

SYM_LINE_RE = re.compile(
    r"^(?P<name>\S+)\s+(?P<rest>kind:(?P<kind>\S+)\s+addr:0x(?P<addr>[0-9a-fA-F]+).*)$"
)
AUTO_NAME_RE = re.compile(
    r"^(?:func_|data_|bss_|rodata_|jtbl_|sinit_|_dsd_|FUN_|DAT_|LAB_)"
)


def get_module_map() -> dict[str, tuple[Path, str]]:
    """Map module name -> (symbols.txt path, Ghidra address space)."""
    modules: dict[str, tuple[Path, str]] = {
        "main": (CONFIG_ARM9 / "symbols.txt", "ARM9_Main_Memory"),
        "itcm": (CONFIG_ARM9 / "itcm" / "symbols.txt", "ITCM"),
        "dtcm": (CONFIG_ARM9 / "dtcm" / "symbols.txt", "DTCM"),
    }
    overlays_dir = CONFIG_ARM9 / "overlays"
    if overlays_dir.exists():
        for ov_dir in sorted(overlays_dir.iterdir()):
            sym_file = ov_dir / "symbols.txt"
            if ov_dir.is_dir() and sym_file.exists():
                ov_num = int(ov_dir.name.removeprefix("ov"))
                modules[ov_dir.name] = (sym_file, f"overlay_{ov_num:02d}")
    return modules


def parse_symbols(path: Path) -> list[dict]:
    entries = []
    for lineno, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        m = SYM_LINE_RE.match(raw.strip())
        if not m:
            continue
        entries.append({
            "line": lineno,
            "name": m.group("name"),
            "kind": m.group("kind"),
            "addr": int(m.group("addr"), 16),
            "rest": m.group("rest"),
            "is_auto": bool(AUTO_NAME_RE.match(m.group("name"))),
        })
    return entries


def cmd_stats(_args: argparse.Namespace) -> int:
    modules = get_module_map()
    total_named = 0
    total_all = 0
    print(f"{'Module':<8} {'Named':>7} {'Total':>7} {'Named %':>8}  {'Fns named':>10}")
    print("-" * 48)
    for mod, (sym_path, _space) in modules.items():
        entries = parse_symbols(sym_path)
        named = sum(1 for e in entries if not e["is_auto"])
        fns = [e for e in entries if e["kind"].startswith("function")]
        fns_named = sum(1 for e in fns if not e["is_auto"])
        pct = (named / len(entries) * 100.0) if entries else 0.0
        total_named += named
        total_all += len(entries)
        print(f"{mod:<8} {named:>7} {len(entries):>7} {pct:7.2f}%  {fns_named:>4}/{len(fns):<5}")
    print("-" * 48)
    tot_pct = (total_named / total_all * 100.0) if total_all else 0.0
    print(f"{'TOTAL':<8} {total_named:>7} {total_all:>7} {tot_pct:7.2f}%")
    return 0


def cmd_check(_args: argparse.Namespace) -> int:
    modules = get_module_map()
    errors = 0
    for mod, (sym_path, _space) in modules.items():
        entries = parse_symbols(sym_path)
        seen_names: dict[str, int] = {}
        for e in entries:
            name = e["name"]
            if name in seen_names:
                print(
                    f"[ERROR] {mod}: duplicate symbol '{name}' at 0x{seen_names[name]:08x} "
                    f"and 0x{e['addr']:08x}"
                )
                errors += 1
            seen_names[name] = e["addr"]
    if errors:
        print(f"Found {errors} error(s).")
        return 1
    print(f"All {len(modules)} symbol files valid (0 duplicates).")
    return 0


def cmd_find(args: argparse.Namespace) -> int:
    """Compact symbol lookup by address (0x...) or name substring/regex."""
    modules = get_module_map()
    if args.module:
        modules = {k: v for k, v in modules.items() if k == args.module}
    q = args.query
    addr = int(q, 16) if re.fullmatch(r"0x[0-9a-fA-F]+", q) else None
    rx = None if addr is not None else re.compile(q, re.IGNORECASE)
    hits = 0
    for mod, (sym_path, _space) in modules.items():
        for e in parse_symbols(sym_path):
            size_m = re.search(r"size=0x([0-9a-fA-F]+)", e["rest"])
            size = int(size_m.group(1), 16) if size_m else 0
            if addr is not None:
                ok = e["addr"] == addr or (size and e["addr"] <= addr < e["addr"] + size)
            else:
                ok = bool(rx.search(e["name"]))
            if not ok:
                continue
            hits += 1
            if hits <= args.limit:
                kind = e["kind"].split("(")[0]
                print(f"{mod:<6} 0x{e['addr']:08x} {size:#7x} {kind:<9} {e['name']}")
    if hits > args.limit:
        print(f"... {hits - args.limit} more (--limit N)")
    if hits == 0:
        print("No symbol found.")
    return 0 if hits else 1


def apply_renames_to_file(sym_path: Path, renames: dict[int, str], dry_run: bool) -> int:
    lines = sym_path.read_text(encoding="utf-8").splitlines()
    existing_names = {e["name"] for e in parse_symbols(sym_path)}
    changed = 0
    new_lines = []

    for raw in lines:
        m = SYM_LINE_RE.match(raw.strip())
        if m:
            addr = int(m.group("addr"), 16)
            old_name = m.group("name")
            if addr in renames and renames[addr] != old_name:
                new_name = renames[addr]
                if new_name in existing_names:
                    print(f"  [SKIP] 0x{addr:08x}: '{new_name}' already exists in {sym_path.name}")
                    new_lines.append(raw)
                    continue
                print(f"  0x{addr:08x}: {old_name} -> {new_name}")
                existing_names.discard(old_name)
                existing_names.add(new_name)
                new_lines.append(f"{new_name} {m.group('rest')}")
                changed += 1
                continue
        new_lines.append(raw)

    if changed and not dry_run:
        sym_path.write_text("\n".join(new_lines) + "\n", encoding="utf-8")
    return changed


def cmd_rename(args: argparse.Namespace) -> int:
    modules = get_module_map()
    if args.module not in modules:
        print(f"Unknown module '{args.module}'. Valid: {', '.join(modules)}", file=sys.stderr)
        return 1
    sym_path, _ = modules[args.module]
    addr = int(args.addr, 16)
    changed = apply_renames_to_file(sym_path, {addr: args.name}, dry_run=args.dry_run)
    if changed == 0:
        print(f"No symbol updated at 0x{addr:08x} in {args.module}.")
    return 0


def cmd_apply_json(args: argparse.Namespace) -> int:
    modules = get_module_map()
    payload = json.loads(Path(args.json_file).read_text(encoding="utf-8"))
    total = 0
    for mod, mapping in payload.items():
        if mod not in modules:
            print(f"[WARN] Unknown module '{mod}', skipping.")
            continue
        sym_path, _ = modules[mod]
        renames = {int(k, 16): v for k, v in mapping.items()}
        print(f"[{mod}]")
        total += apply_renames_to_file(sym_path, renames, dry_run=args.dry_run)
    print(f"Total renamed: {total}" + (" (dry-run)" if args.dry_run else ""))
    return 0


def cmd_export_ghidra(args: argparse.Namespace) -> int:
    modules = get_module_map()
    export: dict[str, list[dict]] = {}
    total = 0
    for mod, (sym_path, space) in modules.items():
        named = [
            {
                "name": e["name"],
                "addr": f"0x{e['addr']:08x}",
                "kind": e["kind"],
                "space": space,
            }
            for e in parse_symbols(sym_path)
            if not e["is_auto"]
        ]
        if named:
            export[mod] = named
            total += len(named)
    out_path = Path(args.output)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(export, indent=2) + "\n", encoding="utf-8")
    print(f"Exported {total} named symbols across {len(export)} module(s) to {out_path}.")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Synchronize and audit symbols between Ghidra and config/*/symbols.txt."
    )
    sub = parser.add_subparsers(dest="command", required=True)

    sub.add_parser("stats", help="Show named symbol counts across all 16 modules.")
    sub.add_parser("check", help="Check all symbol files for duplicates.")

    p_find = sub.add_parser("find", help="Find symbols by address (0x...) or name regex.")
    p_find.add_argument("query", help="Hex address (inside a symbol is OK) or name regex.")
    p_find.add_argument("-m", "--module", help="Restrict to one module (main, itcm, dtcm, ov000..ov012).")
    p_find.add_argument("--limit", type=int, default=20)

    p_ren = sub.add_parser("rename", help="Rename a single symbol by module and address.")
    p_ren.add_argument("module", help="Module name (main, itcm, dtcm, ov000..ov012).")
    p_ren.add_argument("addr", help="Hex address (e.g. 0x02003798).")
    p_ren.add_argument("name", help="New symbol name.")
    p_ren.add_argument("--dry-run", action="store_true")

    p_app = sub.add_parser("apply-json", help="Batch-rename symbols from a JSON file.")
    p_app.add_argument("json_file", help="Path to JSON mapping {module: {0xaddr: name}}.")
    p_app.add_argument("--dry-run", action="store_true")

    p_exp = sub.add_parser("export-ghidra", help="Export all named symbols to JSON for Ghidra.")
    p_exp.add_argument("output", help="Output JSON file path.")

    args = parser.parse_args()
    handlers = {
        "stats": cmd_stats,
        "check": cmd_check,
        "find": cmd_find,
        "rename": cmd_rename,
        "apply-json": cmd_apply_json,
        "export-ghidra": cmd_export_ghidra,
    }
    return handlers[args.command](args)


if __name__ == "__main__":
    sys.exit(main())
