#!/usr/bin/env python3
"""Build & matching verification script for Magical Starsign (EU)."""

import argparse
import json
import msvcrt
import os
import re
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DSD = ROOT / "tools" / "dsd.exe"
OBJDIFF_CLI = ROOT / "tools" / "objdiff-cli.exe"
MW_DIR = ROOT / "tools" / "mwccarm" / "mwccarm" / "1.2" / "sp4"
MWCC = MW_DIR / "mwccarm.exe"
MWLD = MW_DIR / "mwldarm.exe"

CONFIG_DIR = ROOT / "config"
CONFIG_YAML = CONFIG_DIR / "arm9" / "config.yaml"
SRC_DIR = ROOT / "src"
INCLUDE_DIR = ROOT / "include"
BUILD_DIR = ROOT / "build"
BUILD_OUT = BUILD_DIR / "build"
REPORT_JSON = BUILD_DIR / "report.json"
LOCK_FILE = BUILD_DIR / ".build.lock"
CONFIG_STAMP = BUILD_DIR / ".config.stamp"
FLAGS_STAMP = BUILD_DIR / ".flags.stamp"
INCLUDE_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.MULTILINE)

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

VERBOSE = False


class BuildError(Exception):
    pass


def _short(c) -> str:
    s = str(c)
    try:
        return str(Path(s).relative_to(ROOT)) if os.path.isabs(s) else s
    except ValueError:
        return s


def run(cmd: list, show_output: bool = False) -> str:
    """Run a command. Output is captured and only printed on failure,
    when show_output is set, or in --verbose mode."""
    if VERBOSE:
        print(">", " ".join(_short(c) for c in cmd), flush=True)
    proc = subprocess.run(
        [str(c) for c in cmd], cwd=ROOT,
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
        text=True, errors="replace",
    )
    out = proc.stdout or ""
    if proc.returncode != 0:
        if not VERBOSE:
            print(">", " ".join(_short(c) for c in cmd))
        print(out.rstrip())
        raise BuildError(f"{Path(str(cmd[0])).name} failed (exit {proc.returncode})")
    if (VERBOSE or show_output) and out.strip():
        print(out.rstrip(), flush=True)
    return out


# --------------------------------------------------------------------------- lock

class BuildLock:
    """Exclusive lock on build/ so that parallel agents never collide.
    Blocks (no retry needed on the caller side)."""

    def __init__(self, timeout: float = 600.0):
        self.timeout = timeout
        self.fh = None

    def __enter__(self):
        BUILD_DIR.mkdir(parents=True, exist_ok=True)
        self.fh = open(LOCK_FILE, "a+")
        start = time.monotonic()
        warned = False
        while True:
            try:
                self.fh.seek(0)
                msvcrt.locking(self.fh.fileno(), msvcrt.LK_NBLCK, 1)
                return self
            except OSError:
                if not warned:
                    print("Waiting for build lock (another build is running)...", flush=True)
                    warned = True
                if time.monotonic() - start > self.timeout:
                    raise BuildError("timed out waiting for build lock")
                time.sleep(0.5)

    def __exit__(self, *exc):
        try:
            self.fh.seek(0)
            msvcrt.locking(self.fh.fileno(), msvcrt.LK_UNLCK, 1)
        finally:
            self.fh.close()


# --------------------------------------------------------------------- compiling

def get_newest_mtime(root: Path, suffixes: set) -> float:
    if not root.exists():
        return 0.0
    return max(
        (p.stat().st_mtime for p in root.rglob("*") if p.is_file() and p.suffix in suffixes),
        default=0.0,
    )


def get_included_headers(
    file_path: Path,
    direct_cache: dict[Path, list[Path]],
    transitive_cache: dict[Path, set[Path]],
) -> set[Path]:
    resolved_root = file_path.resolve()
    cached = transitive_cache.get(resolved_root)
    if cached is not None:
        return cached

    deps: set[Path] = set()
    stack = [resolved_root]
    visited: set[Path] = {resolved_root}
    while stack:
        cur = stack.pop()
        direct = direct_cache.get(cur)
        if direct is None:
            direct = []
            try:
                text = cur.read_text(encoding="utf-8", errors="replace")
            except OSError:
                text = ""
            for inc in INCLUDE_RE.findall(text):
                cand = (cur.parent / inc).resolve()
                if not cand.is_file():
                    cand = (INCLUDE_DIR / inc).resolve()
                if cand.is_file():
                    direct.append(cand)
            direct_cache[cur] = direct
        for dep in direct:
            deps.add(dep)
            if dep not in visited:
                visited.add(dep)
                stack.append(dep)

    transitive_cache[resolved_root] = deps
    return deps


def _file_mtime(path: Path, mtime_cache: dict[Path, float]) -> float:
    mt = mtime_cache.get(path)
    if mt is None:
        mt = path.stat().st_mtime
        mtime_cache[path] = mt
    return mt


def source_max_mtime(
    src_file: Path,
    direct_cache: dict[Path, list[Path]],
    transitive_cache: dict[Path, set[Path]],
    mtime_cache: dict[Path, float],
) -> float:
    max_mt = _file_mtime(src_file.resolve(), mtime_cache)
    for hdr in get_included_headers(src_file, direct_cache, transitive_cache):
        mt = _file_mtime(hdr, mtime_cache)
        if mt > max_mt:
            max_mt = mt
    return max_mt


def _compile_one(src_file: Path, obj_file: Path, print_lock: threading.Lock) -> None:
    cmd = [MWCC, *MWCC_FLAGS, "-c", src_file, "-o", obj_file]
    proc = subprocess.run(
        [str(c) for c in cmd], cwd=ROOT,
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
        text=True, errors="replace",
    )
    out = proc.stdout or ""
    with print_lock:
        if VERBOSE:
            print(">", " ".join(_short(c) for c in cmd), flush=True)
        if proc.returncode != 0:
            if not VERBOSE:
                print(">", " ".join(_short(c) for c in cmd), flush=True)
            if out.strip():
                print(out.rstrip(), flush=True)
            raise BuildError(f"{MWCC.name} failed on {_short(src_file)} (exit {proc.returncode})")
        if out.strip():
            print(out.rstrip(), flush=True)


def compile_sources(rebuild: bool = False, only: list | None = None, jobs: int = 1) -> int:
    if not SRC_DIR.exists():
        return 0
    if only is not None:
        sources = only
    else:
        sources = sorted(
            p for p in SRC_DIR.rglob("*")
            if p.is_file() and p.suffix in {".c", ".cpp"}
        )
    if not sources:
        return 0

    direct_cache: dict[Path, list[Path]] = {}
    transitive_cache: dict[Path, set[Path]] = {}
    mtime_cache: dict[Path, float] = {}

    to_compile: list[tuple[Path, Path]] = []
    for src_file in sources:
        rel = src_file.relative_to(ROOT)
        obj_file = BUILD_DIR / rel.with_suffix(".o")
        obj_file.parent.mkdir(parents=True, exist_ok=True)
        needs_build = rebuild or not obj_file.exists()
        if not needs_build:
            max_mt = source_max_mtime(src_file, direct_cache, transitive_cache, mtime_cache)
            needs_build = max_mt > obj_file.stat().st_mtime
        if needs_build:
            to_compile.append((src_file, obj_file))

    if to_compile:
        print_lock = threading.Lock()
        workers = min(max(1, jobs), len(to_compile))
        if workers <= 1:
            for src_file, obj_file in to_compile:
                _compile_one(src_file, obj_file, print_lock)
        else:
            with ThreadPoolExecutor(max_workers=workers) as pool:
                futures = [
                    pool.submit(_compile_one, src_file, obj_file, print_lock)
                    for src_file, obj_file in to_compile
                ]
                try:
                    for fut in as_completed(futures):
                        fut.result()
                except Exception:
                    for fut in futures:
                        fut.cancel()
                    raise

    compiled = len(to_compile)
    if only is None:
        print(f"Compiled {compiled}/{len(sources)} source file(s).")
    return compiled


def resolve_unit_source(unit: str) -> Path:
    base = ROOT / unit
    for suffix in (".c", ".cpp"):
        p = base.with_suffix(suffix)
        if p.exists():
            return p
    raise BuildError(f"no source file found for unit '{unit}' (expected {unit}.c or .cpp)")


def config_is_stale() -> bool:
    """True when delink/objdiff outputs must be regenerated (config/ changed)."""
    required = (
        CONFIG_STAMP,
        BUILD_DIR / "objdiff.json",
        BUILD_DIR / "arm9.lcf",
        BUILD_DIR / "objects.txt",
    )
    if any(not p.exists() for p in required):
        return True
    newest = get_newest_mtime(CONFIG_DIR, {".txt", ".yaml", ".yml"})
    return newest > CONFIG_STAMP.stat().st_mtime


def regenerate_config() -> None:
    run([DSD, "delink", "--config-path", CONFIG_YAML])
    run([DSD, "lcf", "--config-path", CONFIG_YAML])
    run([DSD, "objdiff", "--config-path", CONFIG_YAML, "--output-path", BUILD_DIR])
    CONFIG_STAMP.touch()


# ------------------------------------------------------------------------ objdiff

def objdiff_unit(unit: str, sym: str | None = None) -> dict:
    cmd = [OBJDIFF_CLI, "-C", BUILD_DIR, "diff", "-u", unit, "-o", "-"]
    if sym:
        cmd.append(sym)
    return json.loads(run(cmd))


def _functions(side: dict) -> list:
    return [s for s in side.get("symbols", []) if s.get("kind") == "SYMBOL_FUNCTION"]


def print_unit_summary(unit: str) -> None:
    data = objdiff_unit(unit)
    fns = _functions(data["left"])
    fns.sort(key=lambda s: int(s.get("address", 0)))
    total = sum(int(s.get("size", 0)) for s in fns)
    exact = sum(1 for s in fns if s.get("match_percent", 0.0) >= 100.0)
    text = next((s for s in data["left"].get("sections", []) if s.get("name") == ".text"), {})
    print(f"=== Unit {unit}: {exact}/{len(fns)} exact, .text {text.get('match_percent', 0.0):.2f} % ({total} B) ===")
    for s in fns:
        pct = s.get("match_percent")
        pct_s = f"{pct:6.2f} %" if pct is not None else "   n/a  "
        print(f"  {s['name']:<40} {int(s.get('size', 0)):>5} B  {pct_s}")


def print_symbol_diff(unit: str, sym: str, max_lines: int) -> None:
    data = objdiff_unit(unit, sym)
    try:
        left = next(s for s in data["left"]["symbols"] if s["name"] == sym)
        right = next(s for s in data["right"]["symbols"] if s["name"] == sym)
    except StopIteration:
        raise BuildError(f"symbol '{sym}' not found in unit '{unit}' (renamed? check symbols.txt)")
    ls, rs = left.get("instructions", []), right.get("instructions", [])
    pct = left.get("match_percent", 0.0)
    n_t = sum(1 for i in ls if "instruction" in i)
    n_b = sum(1 for i in rs if "instruction" in i)
    print(f"=== Diff {unit}:{sym}  match {pct:.2f} %  (target={n_t}, base={n_b} instr) ===")
    rows = []
    for i in range(max(len(ls), len(rs))):
        li = ls[i] if i < len(ls) else {}
        ri = rs[i] if i < len(rs) else {}
        kind = li.get("diff_kind") or ri.get("diff_kind")
        if not kind:
            continue
        lf = li.get("instruction", {}).get("formatted", "")
        rf = ri.get("instruction", {}).get("formatted", "")
        tag = kind.replace("DIFF_", "").lower()
        rows.append(f"  [{i:3d}] {tag:<12} T: {lf:<32} | B: {rf}")
    if not rows:
        print("  100% EXACT MATCH!")
        return
    for r in rows[:max_lines]:
        print(r)
    if len(rows) > max_lines:
        print(f"  ... {len(rows) - max_lines} more differing rows (use --max-lines N)")


def print_diff_below(unit: str, max_lines: int, threshold: float | None = None) -> None:
    """Print unit summary + diffs for every function below matching threshold in one call."""
    data = objdiff_unit(unit)
    fns = _functions(data["left"])
    fns.sort(key=lambda s: int(s.get("address", 0)))
    total = sum(int(s.get("size", 0)) for s in fns)
    exact = sum(1 for s in fns if s.get("match_percent", 0.0) >= 100.0)
    text = next((s for s in data["left"].get("sections", []) if s.get("name") == ".text"), {})
    print(f"=== Unit {unit}: {exact}/{len(fns)} exact, .text {text.get('match_percent', 0.0):.2f} % ({total} B) ===")
    below: list[dict] = []
    for s in fns:
        size = int(s.get("size", 0))
        pct = s.get("match_percent")
        lim = threshold if threshold is not None else (90.0 if size > 1024 else 95.0)
        pct_s = f"{pct:6.2f} %" if pct is not None else "   n/a  "
        mark = "  <--" if (pct is None or pct < lim) else ""
        print(f"  {s['name']:<40} {size:>5} B  {pct_s}{mark}")
        if pct is None or pct < lim:
            below.append(s)
    if not below:
        print("  All functions meet threshold!")
        return
    for s in below:
        print()
        print_symbol_diff(unit, s["name"], max_lines)


def _normalize_report_filters(unit_filters: list[str]) -> list[str]:
    norm = []
    for raw in unit_filters:
        p = raw.replace("\\", "/").strip()
        for suffix in (".c", ".cpp"):
            if p.endswith(suffix):
                p = p[: -len(suffix)]
                break
        if p.startswith("ov") and "/" not in p and p[2:].isdigit():
            p = f"src/{p}/"
        norm.append(p)
    return norm


def print_report(unit_filters: list[str] | None = None, quiet: bool = False) -> None:
    out = run([OBJDIFF_CLI, "-C", BUILD_DIR, "report", "generate", "-o", "-"])
    start = out.find("{")
    if start < 0:
        raise BuildError("objdiff-cli report returned no JSON payload")
    payload_text = out[start:]
    REPORT_JSON.write_text(payload_text, encoding="utf-8")
    data = json.loads(payload_text)
    m = data["measures"]
    print(f"\n=== Matching Report ({m.get('matched_functions', 0)}/{m.get('total_functions', 0)} fns, "
          f"{m.get('matched_code', 0)}/{m.get('total_code', 0)} bytes) ===")
    norm_filters = _normalize_report_filters(unit_filters) if unit_filters else None
    matched = 0
    for u in data["units"]:
        name = u["name"]
        if not name.startswith("src/"):
            continue
        if norm_filters is not None and not any(name == f or name.startswith(f) for f in norm_filters):
            continue
        matched += 1
        pct = u["measures"].get("matched_code_percent", 0.0)
        print(f"  {name:<28} {pct:6.2f}%")
        if not quiet:
            for fn in u.get("functions", []):
                fpct = fn.get("fuzzy_match_percent", 0.0)
                print(f"    - {fn['name']:<24} {fpct:6.2f}% ({fn.get('size', '?')} B)")
    if norm_filters is not None and matched == 0:
        print(f"  (no src/ unit matched: {', '.join(norm_filters)})")


# --------------------------------------------------------------------------- main

def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Build and verify matching binaries for Magical Starsign (EU)."
    )
    parser.add_argument("-r", "--rebuild", action="store_true",
                        help="Force recompilation of all C/C++ source files under src/.")
    parser.add_argument("-d", "--diff", nargs=2, metavar=("UNIT", "SYMBOL"),
                        help="Print match %% and differing instructions for UNIT SYMBOL.")
    parser.add_argument("-s", "--unit-summary", metavar="UNIT",
                        help="Print size and match %% of every function of UNIT.")
    parser.add_argument("--diff-below", metavar="UNIT",
                        help="Print unit summary + diffs for every function below Phase 5 threshold (or --threshold).")
    parser.add_argument("--threshold", type=float, default=None,
                        help="Explicit match %% threshold for --diff-below (default: 95%%, or 90%% if > 1024 B).")
    parser.add_argument("--max-lines", type=int, default=40,
                        help="Maximum differing rows printed by --diff / --diff-below (default: 40).")
    parser.add_argument("--report", action="store_true",
                        help="Print an objdiff-cli progress report for every src/ unit.")
    parser.add_argument("--report-unit", action="append", metavar="PREFIX",
                        help="Print objdiff-cli report only for src/ units matching PREFIX "
                             "(repeatable, e.g. src/ov000/ or src/ov000/field_pal_copy).")
    parser.add_argument("--report-quiet", action="store_true",
                        help="Print only the global summary and 1 line per unit (no per-function list). "
                             "Combines with --report-unit.")
    parser.add_argument("--no-check", action="store_true",
                        help="Skip link + 'dsd check modules' (iteration mode). With --diff/--unit-summary, "
                             "only the given unit is compiled.")
    parser.add_argument("-j", "--jobs", type=int, default=min(os.cpu_count() or 4, 8),
                        help="Parallel C/C++ compile workers (default: min(cpu_count, 8)).")
    parser.add_argument("-v", "--verbose", action="store_true",
                        help="Echo every command and tool output.")
    return parser.parse_args()


def build(args: argparse.Namespace) -> None:
    BUILD_OUT.mkdir(parents=True, exist_ok=True)
    units = [
        u for u in (
            ([args.diff[0]] if args.diff else [])
            + ([args.unit_summary] if args.unit_summary else [])
            + ([args.diff_below] if args.diff_below else [])
        )
    ]
    want_report = args.report or bool(args.report_unit) or args.report_quiet
    fast = args.no_check and units and not want_report and not args.rebuild
    jobs = max(1, args.jobs)

    flags_text = "\n".join(MWCC_FLAGS)
    flags_stale = not FLAGS_STAMP.exists() or FLAGS_STAMP.read_text(encoding="utf-8") != flags_text
    rebuild_sources = args.rebuild or flags_stale

    # Delink/LCF/objdiff config only when config/ changed (or --rebuild is requested).
    if args.rebuild or config_is_stale():
        regenerate_config()

    if fast:
        # Iteration mode: compile only the unit(s) under study, no link.
        compile_sources(
            rebuild=rebuild_sources,
            only=[resolve_unit_source(u) for u in dict.fromkeys(units)],
            jobs=jobs,
        )
    else:
        compile_sources(rebuild=rebuild_sources, jobs=jobs)
        if flags_stale:
            FLAGS_STAMP.write_text(flags_text, encoding="utf-8")
        if not args.no_check:
            run([MWLD, *MWLD_FLAGS, f"@{BUILD_DIR / 'objects.txt'}", BUILD_DIR / "arm9.lcf",
                 "-o", BUILD_DIR / "arm9.nef"])
            out = run([DSD, "check", "modules", "--config-path", CONFIG_YAML, "--fail"])
            checks = [l for l in out.splitlines() if "Check " in l]
            ok = sum(1 for l in checks if l.rstrip().endswith(": OK"))
            print(f"Module check: {ok}/{len(checks)} OK")
            if ok != len(checks):
                print("\n".join(l for l in checks if not l.rstrip().endswith(": OK")))
                raise BuildError("module check failed")

    if args.unit_summary:
        print_unit_summary(args.unit_summary)
    if args.diff_below:
        print_diff_below(args.diff_below, args.max_lines, args.threshold)
    if args.diff:
        print_symbol_diff(args.diff[0], args.diff[1], args.max_lines)
    if want_report:
        print_report(unit_filters=args.report_unit, quiet=args.report_quiet)


def main() -> int:
    global VERBOSE
    args = parse_args()
    VERBOSE = args.verbose
    try:
        with BuildLock():
            build(args)
    except BuildError as e:
        print(f"\nBUILD FAILED: {e}")
        return 1
    print("\nBuild & matching checks: ALL OK!" if not args.no_check else "\nBuild OK (no module check).")
    return 0


if __name__ == "__main__":
    sys.exit(main())
