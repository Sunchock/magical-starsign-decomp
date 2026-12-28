#!/usr/bin/env python3
"""Symbol management & Ghidra <-> dsd synchronization helper for Magical Starsign (EU)."""

import argparse
from collections import defaultdict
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
        "main": (CONFIG_ARM9 / "symbols.txt", "ram"),
        "itcm": (CONFIG_ARM9 / "itcm" / "symbols.txt", "ram"),
        "dtcm": (CONFIG_ARM9 / "dtcm" / "symbols.txt", "ram"),
    }
    overlays_dir = CONFIG_ARM9 / "overlays"
    if overlays_dir.exists():
        for ov_dir in sorted(overlays_dir.iterdir()):
            sym_file = ov_dir / "symbols.txt"
            if ov_dir.is_dir() and sym_file.exists():
                ov_num = int(ov_dir.name.removeprefix("ov"))
                modules[ov_dir.name] = (sym_file, f"arm9_ov{ov_num:03d}")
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


def apply_renames_to_file(
    sym_path: Path, renames: dict[int, str], dry_run: bool
) -> list[tuple[str, str]]:
    lines = sym_path.read_text(encoding="utf-8").splitlines()
    existing_names = {e["name"] for e in parse_symbols(sym_path)}
    applied: list[tuple[str, str]] = []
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
                applied.append((old_name, new_name))
                continue
        new_lines.append(raw)

    if applied and not dry_run:
        sym_path.write_text("\n".join(new_lines) + "\n", encoding="utf-8")
    return applied


def iter_source_files(scope_dir: Path | None = None) -> list[Path]:
    """Collect .c/.cpp/.h files under src/ (or scope_dir) and .h files under include/."""
    files: list[Path] = []
    src_root = scope_dir if scope_dir is not None else ROOT / "src"
    if src_root.exists():
        for ext in ("*.c", "*.cpp", "*.h"):
            files.extend(src_root.rglob(ext))
    inc_root = ROOT / "include"
    if inc_root.exists():
        files.extend(inc_root.rglob("*.h"))
    return sorted(set(files))


def update_sources(
    renames_by_mod: dict[str, list[tuple[str, str]]],
    modules: dict[str, tuple[Path, str]],
    dry_run: bool,
) -> tuple[int, int]:
    """Replace whole-word renamed symbol references across src/ and include/."""
    if not any(renames_by_mod.values()):
        return 0, 0

    names_by_mod: dict[str, set[str]] = {
        mod: {e["name"] for e in parse_symbols(sym_path)}
        for mod, (sym_path, _space) in modules.items()
    }

    old_name_batches: dict[str, list[str]] = {}
    for mod, pairs in renames_by_mod.items():
        for old_name, _new_name in pairs:
            old_name_batches.setdefault(old_name, []).append(mod)

    global_map: dict[str, str] = {}
    scoped_maps: dict[str, dict[str, str]] = {}
    for mod, pairs in renames_by_mod.items():
        for old_name, new_name in pairs:
            other_mods = sorted(
                other_mod
                for other_mod, names in names_by_mod.items()
                if other_mod != mod and old_name in names
            )
            batch_conflict = len(old_name_batches.get(old_name, [])) > 1
            if other_mods or batch_conflict:
                if mod.startswith("ov"):
                    joined = ", ".join(other_mods) if other_mods else "multiple modules in batch"
                    print(
                        f"  [WARN] '{old_name}' also exists in {joined}; "
                        f"restricting source update to src/{mod}/ and include/."
                    )
                    scoped_maps.setdefault(mod, {})[old_name] = new_name
                else:
                    joined = ", ".join(other_mods) if other_mods else "multiple modules in batch"
                    print(
                        f"  [WARN] '{old_name}' also exists in {joined}; "
                        f"updating across src/ and include/."
                    )
                    global_map[old_name] = new_name
            else:
                global_map[old_name] = new_name

    passes: list[tuple[Path | None, dict[str, str]]] = []
    if global_map:
        passes.append((None, global_map))
    for mod, mapping in sorted(scoped_maps.items()):
        if mapping:
            passes.append((ROOT / "src" / mod, mapping))

    updated_files: set[Path] = set()
    total_replacements = 0

    for scope_dir, mapping in passes:
        pattern = "|".join(re.escape(k) for k in sorted(mapping, key=len, reverse=True))
        rx = re.compile(rf"\b({pattern})\b")
        for path in iter_source_files(scope_dir):
            with path.open("r", encoding="utf-8", newline="") as f:
                text = f.read()
            new_text, count = rx.subn(lambda m: mapping[m.group(1)], text)
            if count > 0:
                updated_files.add(path)
                total_replacements += count
                rel_path = path.relative_to(ROOT).as_posix()
                print(f"  [src] {rel_path}: {count} replacement(s)")
                if not dry_run:
                    with path.open("w", encoding="utf-8", newline="") as f:
                        f.write(new_text)

    suffix = " (dry-run)" if dry_run else ""
    print(
        f"Sources updated: {total_replacements} replacement(s) "
        f"in {len(updated_files)} file(s){suffix}"
    )
    return len(updated_files), total_replacements


def cmd_rename(args: argparse.Namespace) -> int:
    modules = get_module_map()
    if args.module not in modules:
        print(f"Unknown module '{args.module}'. Valid: {', '.join(modules)}", file=sys.stderr)
        return 1
    sym_path, _ = modules[args.module]
    addr = int(args.addr, 16)
    applied = apply_renames_to_file(sym_path, {addr: args.name}, dry_run=args.dry_run)
    if not applied:
        print(f"No symbol updated at 0x{addr:08x} in {args.module}.")
    elif args.update_sources:
        update_sources({args.module: applied}, modules, dry_run=args.dry_run)
    return 0


def ghidra_space_for_entry(space: str, kind: str = "") -> str:
    """Resolve exact Ghidra address space (overlay .bss symbols live in arm9_ovNNN.bss)."""
    if space != "ram" and kind.startswith("bss"):
        return f"{space}.bss"
    return space


def format_ghidra_addr(space: str, addr: int, kind: str = "") -> str:
    """Format an address for Ghidra MCP (bare 8-hex for ram, space::hex for overlays)."""
    eff_space = ghidra_space_for_entry(space, kind)
    return f"{addr:08x}" if eff_space == "ram" else f"{eff_space}::{addr:08x}"


def build_ghidra_batch_payload(
    payload: dict, modules: dict[str, tuple[Path, str]]
) -> dict:
    """Build GhidraMCP 7.3+ atomic batch arguments for rename_function and rename_symbol."""
    fn_renames: list[dict] = []
    sym_renames: list[dict] = []

    for mod, mapping in payload.items():
        if mod not in modules:
            print(f"[WARN] Unknown module '{mod}', skipping.", file=sys.stderr)
            continue
        sym_path, space = modules[mod]
        by_addr = {e["addr"]: e for e in parse_symbols(sym_path)}
        for raw_addr, new_name in mapping.items():
            addr = int(raw_addr, 16)
            entry = by_addr.get(addr)
            kind = entry["kind"] if entry is not None else ""
            gaddr = format_ghidra_addr(space, addr, kind)
            if entry is None:
                print(
                    f"[WARN] {mod}: 0x{addr:08x} not found in {sym_path.name}; routing to rename_symbol.",
                    file=sys.stderr,
                )
                sym_renames.append({"address": gaddr, "new_name": new_name})
            elif kind.startswith("function"):
                fn_renames.append({"address": gaddr, "new_name": new_name})
            else:
                sym_renames.append({"address": gaddr, "new_name": new_name})

    batch: dict = {}
    if fn_renames:
        batch["rename_function"] = {
            "renames": fn_renames,
            "strict_mode": "off",
        }
    if sym_renames:
        batch["rename_symbol"] = {
            "renames": sym_renames,
            "strict_mode": "off",
        }
    return batch


def write_ghidra_batch(batch: dict, out_path: Path) -> None:
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(batch, indent=2) + "\n", encoding="utf-8")
    n_fns = len(batch.get("rename_function", {}).get("renames", []))
    n_syms = len(batch.get("rename_symbol", {}).get("renames", []))
    print(
        f"Ghidra atomic batch payload: {n_fns} function(s) for rename_function, "
        f"{n_syms} symbol(s) for rename_symbol -> {out_path}"
    )


def cmd_apply_json(args: argparse.Namespace) -> int:
    modules = get_module_map()
    payload = json.loads(Path(args.json_file).read_text(encoding="utf-8-sig"))
    total = 0
    applied_by_mod: dict[str, list[tuple[str, str]]] = {}
    for mod, mapping in payload.items():
        if mod not in modules:
            print(f"[WARN] Unknown module '{mod}', skipping.")
            continue
        sym_path, _ = modules[mod]
        renames = {int(k, 16): v for k, v in mapping.items()}
        print(f"[{mod}]")
        applied = apply_renames_to_file(sym_path, renames, dry_run=args.dry_run)
        applied_by_mod[mod] = applied
        total += len(applied)
    print(f"Total renamed: {total}" + (" (dry-run)" if args.dry_run else ""))
    if args.update_sources and total > 0:
        update_sources(applied_by_mod, modules, dry_run=args.dry_run)
    if args.ghidra_out:
        batch = build_ghidra_batch_payload(payload, modules)
        if args.dry_run:
            n_fns = len(batch.get("rename_function", {}).get("renames", []))
            n_syms = len(batch.get("rename_symbol", {}).get("renames", []))
            print(
                f"Ghidra atomic batch payload (dry-run): {n_fns} function(s), "
                f"{n_syms} symbol(s) -> {args.ghidra_out}"
            )
        else:
            write_ghidra_batch(batch, Path(args.ghidra_out))
    return 0


def cmd_ghidra_batch(args: argparse.Namespace) -> int:
    modules = get_module_map()
    payload = json.loads(Path(args.json_file).read_text(encoding="utf-8-sig"))
    batch = build_ghidra_batch_payload(payload, modules)
    if args.output:
        write_ghidra_batch(batch, Path(args.output))
    else:
        print(json.dumps(batch, indent=2))
    return 0


def get_module_source_files(mod: str) -> list[Path]:
    """Return .c/.cpp source files belonging to a module."""
    src_root = ROOT / "src"
    if not src_root.exists():
        return []
    if mod == "main":
        files = [
            p
            for p in src_root.iterdir()
            if p.is_file() and p.suffix in (".c", ".cpp")
        ]
        return sorted(files)
    mod_dir = src_root / mod
    if not mod_dir.is_dir():
        return []
    return sorted([*mod_dir.rglob("*.c"), *mod_dir.rglob("*.cpp")])


def count_decompiled_fn_naming(mod: str, sym_path: Path) -> tuple[int, int]:
    """Count (unnamed, total) functions inside src/ units declared in delinks.txt."""
    delinks_path = sym_path.parent / "delinks.txt"
    if not delinks_path.exists():
        return 0, 0

    src_ranges: list[tuple[int, int]] = []
    in_src_unit = False
    text_rx = re.compile(r"\.text\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)")
    for raw in delinks_path.read_text(encoding="utf-8").splitlines():
        stripped = raw.strip()
        if not stripped or stripped.startswith("#"):
            continue
        if not raw[0].isspace() and stripped.endswith(":"):
            in_src_unit = stripped.startswith("src/")
            continue
        if in_src_unit:
            m = text_rx.search(stripped)
            if m:
                src_ranges.append((int(m.group(1), 16), int(m.group(2), 16)))

    if not src_ranges:
        return 0, 0

    total = 0
    unnamed = 0
    for e in parse_symbols(sym_path):
        if not e["kind"].startswith("function"):
            continue
        addr = e["addr"]
        if any(start <= addr < end for start, end in src_ranges):
            total += 1
            if e["is_auto"]:
                unnamed += 1
    return unnamed, total


def cmd_audit(args: argparse.Namespace) -> int:
    """Fast static audit of duplicated local structs, hot anon globals, and fn naming."""
    modules = get_module_map()
    if args.module:
        if args.module not in modules:
            print(f"Unknown module '{args.module}'. Valid: {', '.join(modules)}", file=sys.stderr)
            return 1
        target_mods = [args.module]
    else:
        target_mods = [mod for mod in modules if get_module_source_files(mod)]

    struct_rx = re.compile(r"typedef\s+struct\s+(\w+)\s*\{")
    anon_rx = re.compile(r"\b((?:data|bss|rodata)_(?:ov\d+_)?[0-9a-fA-F]{8})\b")
    extern_rx = re.compile(
        r"extern\s+(?:const\s+)?(\w+(?:\s+\*)?)\s+((?:data|bss|rodata)_(?:ov\d+_)?[0-9a-fA-F]{8})\b"
    )
    c_prim_types = {"u8", "s8", "u16", "s16", "u32", "s32", "vu8", "vu16", "vu32", "void", "void *"}

    strict_fail = False
    for mod in target_mods:
        files = get_module_source_files(mod)
        if not files:
            print(f"[{mod}] No source files under src/.")
            continue

        struct_files: dict[str, set[str]] = defaultdict(set)
        anon_files: dict[str, set[str]] = defaultdict(set)
        extern_types: dict[str, dict[str, set[str]]] = defaultdict(lambda: defaultdict(set))

        for path in files:
            txt = path.read_text(encoding="utf-8")
            fname = path.name
            for m in struct_rx.finditer(txt):
                struct_files[m.group(1)].add(fname)
            for m in anon_rx.finditer(txt):
                anon_files[m.group(1)].add(fname)
            for m in extern_rx.finditer(txt):
                tname = " ".join(m.group(1).split())
                gname = m.group(2)
                extern_types[gname][tname].add(fname)

        dup_structs = sorted(
            ((name, fset) for name, fset in struct_files.items() if len(fset) >= args.min_struct_files),
            key=lambda kv: (-len(kv[1]), kv[0]),
        )

        hot_globals = []
        for gname, fset in anon_files.items():
            tmap = extern_types.get(gname, {})
            local_struct_types = [t for t in tmap if t not in c_prim_types]
            if len(fset) >= args.min_global_files or len(local_struct_types) >= 2:
                hot_globals.append((gname, fset, tmap))
        hot_globals.sort(key=lambda item: (-len(item[1]), -len(item[2]), item[0]))

        sym_path, _ = modules[mod]
        unnamed_fns, total_fns = count_decompiled_fn_naming(mod, sym_path)
        named_pct = ((total_fns - unnamed_fns) / total_fns * 100.0) if total_fns else 100.0

        print(f"[{mod}] ({len(files)} source file(s))")
        if dup_structs:
            print(f"  Duplicated local structs (>= {args.min_struct_files} files):")
            for name, fset in dup_structs[:15]:
                print(f"    {len(fset):2d}  {name}")
            if len(dup_structs) > 15:
                print(f"    ... {len(dup_structs) - 15} more")
        if hot_globals:
            print(f"  Hot anonymous globals (>= {args.min_global_files} files or >= 2 local types):")
            for gname, fset, tmap in hot_globals[:15]:
                type_summary = ", ".join(
                    f"{t}:{len(fs)}" for t, fs in sorted(tmap.items(), key=lambda kv: -len(kv[1]))[:4]
                )
                extra = f" (+{len(tmap) - 4} types)" if len(tmap) > 4 else ""
                tinfo = f" [{type_summary}{extra}]" if type_summary else ""
                print(f"    {len(fset):2d}  {gname}{tinfo}")
            if len(hot_globals) > 15:
                print(f"    ... {len(hot_globals) - 15} more")

        print(
            f"  Summary [{mod}]: {len(dup_structs)} duplicated struct(s), "
            f"{len(hot_globals)} hot anon global(s), "
            f"{unnamed_fns}/{total_fns} decompiled fn(s) unnamed ({named_pct:.1f}% named)"
        )
        if len(dup_structs) >= 5 or len(hot_globals) >= 5:
            print("  -> Consolidation recommended (>= 5 duplicated structs or hot globals).")
            if args.strict:
                strict_fail = True

    return 1 if strict_fail else 0


def cmd_export_ghidra(args: argparse.Namespace) -> int:
    modules = get_module_map()
    export: dict[str, list[dict]] = {}
    total = 0
    for mod, (sym_path, space) in modules.items():
        named = [
            {
                "name": e["name"],
                "addr": f"0x{e['addr']:08x}",
                "ghidra_addr": format_ghidra_addr(space, e["addr"], e["kind"]),
                "kind": e["kind"],
                "space": ghidra_space_for_entry(space, e["kind"]),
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
    p_ren.add_argument(
        "--update-sources",
        action="store_true",
        help="Also replace renamed symbol references across src/ and include/.",
    )

    p_app = sub.add_parser("apply-json", help="Batch-rename symbols from a JSON file.")
    p_app.add_argument("json_file", help="Path to JSON mapping {module: {0xaddr: name}}.")
    p_app.add_argument("--dry-run", action="store_true")
    p_app.add_argument(
        "--update-sources",
        action="store_true",
        help="Also replace renamed symbol references across src/ and include/.",
    )
    p_app.add_argument(
        "--ghidra-out",
        metavar="FILE",
        help="Also write a GhidraMCP 7.3+ atomic batch payload JSON (rename_function + rename_symbol) to FILE.",
    )

    p_gb = sub.add_parser(
        "ghidra-batch",
        help="Build a GhidraMCP 7.3+ atomic batch payload JSON from {module: {0xaddr: name}}.",
    )
    p_gb.add_argument("json_file", help="Path to JSON mapping {module: {0xaddr: name}}.")
    p_gb.add_argument("-o", "--output", help="Output JSON file path (default: stdout).")

    p_exp = sub.add_parser("export-ghidra", help="Export all named symbols to JSON for Ghidra.")
    p_exp.add_argument("output", help="Output JSON file path.")

    p_aud = sub.add_parser(
        "audit",
        help="Audit duplicated local structs, hot anonymous globals, and decompiled fn naming.",
    )
    p_aud.add_argument("module", nargs="?", help="Optional module name (default: all modules with src/).")
    p_aud.add_argument("--min-struct-files", type=int, default=2)
    p_aud.add_argument("--min-global-files", type=int, default=3)
    p_aud.add_argument(
        "--strict",
        action="store_true",
        help="Exit non-zero if any module has >= 5 duplicated structs or hot anon globals.",
    )

    args = parser.parse_args()
    handlers = {
        "stats": cmd_stats,
        "check": cmd_check,
        "find": cmd_find,
        "rename": cmd_rename,
        "apply-json": cmd_apply_json,
        "ghidra-batch": cmd_ghidra_batch,
        "export-ghidra": cmd_export_ghidra,
        "audit": cmd_audit,
    }
    return handlers[args.command](args)


if __name__ == "__main__":
    sys.exit(main())
