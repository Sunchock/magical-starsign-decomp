#!/usr/bin/env python3
"""Build & matching verification script for Magical Starsign (EU)."""

import argparse
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DSD = ROOT / "tools" / "dsd.exe"
OBJDIFF_CLI = ROOT / "tools" / "objdiff-cli.exe"
MW_DIR = ROOT / "tools" / "mwccarm" / "mwccarm" / "1.2" / "sp4"
MWCC = MW_DIR / "mwccarm.exe"
MWLD = MW_DIR / "mwldarm.exe"

CONFIG_YAML = ROOT / "config" / "arm9" / "config.yaml"
SRC_DIR = ROOT / "src"
INCLUDE_DIR = ROOT / "include"
BUILD_DIR = ROOT / "build"
BUILD_OUT = BUILD_DIR / "build"

MWCC_FLAGS = [
    "-proc", "arm946e",
    "-O4,p",
    "-interworking",
    "-enum", "int",
    "-char", "signed",
    "-inline", "on,noauto",
    "-Cpp_exceptions", "off",
    "-RTTI", "off",
    "-nostdinc",
    f"-I{INCLUDE_DIR}",
]

MWLD_FLAGS = [
    "-proc", "arm946e",
    "-nostdlib",
    "-interworking",
    "-nodead",
    "-m", "Entry",
]


def run(cmd: list[str], cwd: Path = ROOT) -> None:
    print(">", " ".join(str(c) for c in cmd))
    subprocess.run(cmd, cwd=cwd, check=True)


def get_newest_header_mtime() -> float:
    if not INCLUDE_DIR.exists():
        return 0.0
    mtimes = [
        p.stat().st_mtime
        for p in INCLUDE_DIR.rglob("*")
        if p.is_file() and p.suffix in {".h", ".hpp"}
    ]
    return max(mtimes, default=0.0)


def compile_sources(rebuild: bool = False) -> int:
    if not SRC_DIR.exists():
        return 0

    sources = sorted(
        p for p in SRC_DIR.rglob("*")
        if p.is_file() and p.suffix in {".c", ".cpp"}
    )
    if not sources:
        return 0

    newest_header = get_newest_header_mtime()
    compiled = 0

    for src_file in sources:
        rel = src_file.relative_to(ROOT)
        obj_file = BUILD_DIR / rel.with_suffix(".o")
        obj_file.parent.mkdir(parents=True, exist_ok=True)

        needs_build = (
            rebuild
            or not obj_file.exists()
            or src_file.stat().st_mtime > obj_file.stat().st_mtime
            or newest_header > obj_file.stat().st_mtime
        )
        if not needs_build:
            continue

        run([
            str(MWCC),
            *MWCC_FLAGS,
            "-c", str(src_file),
            "-o", str(obj_file),
        ])
        compiled += 1

    print(f"Compiled {compiled}/{len(sources)} source file(s).")
    return compiled


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Build and verify matching binaries for Magical Starsign (EU)."
    )
    parser.add_argument(
        "-r", "--rebuild",
        action="store_true",
        help="Force recompilation of all C/C++ source files under src/.",
    )
    parser.add_argument(
        "-d", "--diff",
        nargs=2,
        metavar=("UNIT", "SYMBOL"),
        help="Print side-by-side objdiff-cli diff for UNIT SYMBOL after building.",
    )
    parser.add_argument(
        "--report",
        action="store_true",
        help="Print an objdiff-cli progress report after building.",
    )
    parser.add_argument(
        "--no-check",
        action="store_true",
        help="Skip 'dsd check modules --fail' (useful while iterating on WIP units).",
    )
    return parser.parse_args()


def main() -> int:
    args = parse_args()
    BUILD_OUT.mkdir(parents=True, exist_ok=True)

    run([str(DSD), "delink", "--config-path", str(CONFIG_YAML)])
    run([str(DSD), "lcf", "--config-path", str(CONFIG_YAML)])

    compile_sources(rebuild=args.rebuild)

    run([
        str(MWLD),
        *MWLD_FLAGS,
        f"@{BUILD_DIR / 'objects.txt'}",
        str(BUILD_DIR / "arm9.lcf"),
        "-o", str(BUILD_DIR / "arm9.nef"),
    ])

    if not args.no_check:
        run([str(DSD), "check", "modules", "--config-path", str(CONFIG_YAML), "--fail"])

    run([
        str(DSD), "objdiff",
        "--config-path", str(CONFIG_YAML),
        "--output-path", str(BUILD_DIR),
    ])

    if args.diff:
        unit, sym = args.diff
        out = subprocess.check_output(
            [str(OBJDIFF_CLI), "-C", str(BUILD_DIR), "diff", "-u", unit, "-o", "-", sym],
            text=True,
        )
        data = json.loads(out)
        ls = next(s for s in data["left"]["symbols"] if s["name"] == sym)["instructions"]
        rs = next(s for s in data["right"]["symbols"] if s["name"] == sym)["instructions"]
        print(f"\n=== Diff {unit}:{sym} (target={len(ls)}, base={len(rs)}) ===")
        diffs = 0
        for i in range(max(len(ls), len(rs))):
            lf = ls[i].get("instruction", {}).get("formatted", "") if i < len(ls) else ""
            rf = rs[i].get("instruction", {}).get("formatted", "") if i < len(rs) else ""
            if lf != rf:
                print(f"  [{i:2d}] T: {lf:<30} | B: {rf}")
                diffs += 1
        if diffs == 0:
            print("  100% EXACT MATCH!")

    if args.report:
        out = subprocess.check_output(
            [str(OBJDIFF_CLI), "-C", str(BUILD_DIR), "report", "generate", "-o", "-"],
            text=True,
        )
        data = json.loads(out)
        m = data["measures"]
        print(f"\n=== Matching Report ({m.get('matched_functions', 0)}/{m.get('total_functions', 0)} fns, {m.get('matched_code', 0)}/{m.get('total_code', 0)} bytes) ===")
        for u in data["units"]:
            if u["name"].startswith("src/"):
                pct = u["measures"].get("matched_code_percent", 0.0)
                print(f"  {u['name']:<24} {pct:6.2f}%")
                for fn in u.get("functions", []):
                    fpct = fn.get("fuzzy_match_percent", 0.0)
                    print(f"    - {fn['name']:<24} {fpct:6.2f}% ({fn.get('size', '?')} B)")

    print("\nBuild & matching checks: ALL OK!")
    return 0


if __name__ == "__main__":
    sys.exit(main())
