#!/usr/bin/env python3
"""Minimal build & verification script for Magical Starsign (EU) matching decompilation."""

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DSD = ROOT / "tools" / "dsd.exe"
MWLD = ROOT / "tools" / "mwccarm" / "mwccarm" / "2.0" / "sp1p5" / "mwldarm.exe"
CONFIG_YAML = ROOT / "config" / "arm9" / "config.yaml"
BUILD_DIR = ROOT / "build"
BUILD_OUT = BUILD_DIR / "build"


def run(cmd: list[str]) -> None:
    print(">", " ".join(str(c) for c in cmd))
    subprocess.run(cmd, cwd=ROOT, check=True)


def main() -> int:
    BUILD_OUT.mkdir(parents=True, exist_ok=True)

    run([str(DSD), "delink", "--config-path", str(CONFIG_YAML)])
    run([str(DSD), "lcf", "--config-path", str(CONFIG_YAML)])
    run([
        str(MWLD),
        "-proc", "arm946e",
        "-nostdlib",
        "-interworking",
        "-nodead",
        "-m", "Entry",
        f"@{BUILD_DIR / 'objects.txt'}",
        str(BUILD_DIR / "arm9.lcf"),
        "-o", str(BUILD_DIR / "arm9.nef"),
    ])
    run([str(DSD), "check", "modules", "--config-path", str(CONFIG_YAML), "--fail"])
    run([str(DSD), "objdiff", "--config-path", str(CONFIG_YAML), "--output-path", str(BUILD_DIR)])
    print("\nBuild & matching checks: ALL OK!")
    return 0


if __name__ == "__main__":
    sys.exit(main())
