#!/usr/bin/env python3
"""Suivi d'avancement de la décompilation (Magical Starsign EU).

Calcule automatiquement, à partir de `config/**/delinks.txt`, `config/**/symbols.txt`
et du rapport `objdiff-cli`, les chiffres d'avancement par module :
fonctions/octets en C, unités `complete`, % de matching, plages restantes.

Sous-commandes :
  summary [MODULE...]        Tableau d'avancement par module (+ estimation des lots restants).
  gaps MODULE [--limit N]    Plages `.text` pas encore couvertes par une unité `src/`.
  plan MODULE [OPTIONS]      Découpe un lot en grappes contiguës pour les sous-agents.
  wip MODULE [--below PCT]   Fonctions en C sous le seuil de matching (défaut 95 %).
  status [MODULE...]         Bloc Markdown prêt à coller dans PLAN.md / JOURNAL.md.

Modules : main, main:game, main:middleware, main:sdk, itcm, dtcm, ov000..ov012.
Le rapport objdiff est régénéré depuis `build/objdiff.json` (lancer d'abord
`python scripts/build.py`) ; `--cached` réutilise `build/report.json`.
"""

import argparse
import json
import math
import re
import subprocess
import sys
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config" / "arm9"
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
SECTION_RE = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)")


@dataclass
class Function:
    name: str
    addr: int
    size: int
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
        fns.append(Function(m.group(1), addr, int(m.group(3), 16)))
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
    pl.add_argument("--json", action="store_true", help="Sortie structurée JSON.")
    pl.set_defaults(func=cmd_plan)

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
