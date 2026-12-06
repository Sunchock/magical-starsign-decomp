#!/usr/bin/env python3
"""Export and verify all 512 Magical Starsign (EU) items from ROM tables and mv2name_*.dat."""

from __future__ import annotations

from datetime import datetime
import argparse
import json
import pathlib
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
ARM9_PATH = ROOT / "nds" / "arm9.bin"
FS_HIRAISHI = ROOT / "nds" / "filesystem" / "hiraishi"

ITEM_TABLE_OFFSET = 0x4A300  # 0x0204A300 in ARM9 RAM
ITEM_ENTRY_SIZE = 0x48
ITEM_COUNT = 512

EQUIP_SET_TABLE_OFFSET = 0x53300  # 0x02053300 in ARM9 RAM
EQUIP_SET_SIZE = 0x2C
EQUIP_SET_COUNT = 12

ITEM_TYPES = {
    0: "Bomb",
    1: "HP Restore",
    2: "MP Restore",
    3: "Status Cure",
    4: "Temp Stat Boost",
    5: "Perm Stat Boost",
    6: "Headgear",
    7: "Wristgear",
    8: "Body Armor",
    9: "Footwear",
    10: "Accessory",
    11: "Key Item",
    12: "Battle Utility",
    13: "Misc / Empty",
}

ELEMENTS = {
    0: "Fire",
    1: "Wood",
    2: "Wind",
    3: "Earth",
    4: "Water",
    5: "Light",
    6: "Dark",
    7: "None",
}

EQUIP_RULES = {
    0: "Any",
    1: "Element-locked",
    2: "Set Piece",
}


def build_glyph_table() -> dict[int, str]:
    """Build glyph ID -> Unicode mapping verified against mv2name_uk.dat & mv2name_fr.dat."""
    table: dict[int, str] = {
        0x0000: " ",
        0x0049: "-",
        0x004C: ".",
        0x004D: ",",
        0x004E: ":",
        0x0050: "'",
        0x0051: '"',
        0x007C: "Œ",
        0x0084: "%",
        0x0088: "(",
        0x0089: ")",
        0x009B: "à",
        0x009D: "â",
        0x00A1: "ç",
        0x00A2: "è",
        0x00A3: "é",
        0x00A4: "ê",
        0x00A8: "î",
        0x00A9: "ï",
        0x00AE: "ô",
        0x00B3: "ù",
        0x00B5: "û",
        0x00BC: "œ",
        0x00D7: "?",
        0x00D9: "!",
        0xFF00: "\n",
        0xFF01: "\n",
    }
    for i in range(26):
        table[0x0001 + i] = chr(ord("A") + i)
        table[0x001F + i] = chr(ord("a") + i)
    for i in range(10):
        table[0x003D + i] = chr(ord("0") + i)
    return table


GLYPH_TABLE = build_glyph_table()


def get_pack_entry(data: bytes, index: int) -> bytes:
    """Read sub-entry from a Brownie Brown .dat pack archive."""
    count = struct.unpack_from("<I", data, 0)[0]
    if index >= count:
        raise IndexError(f"Pack entry {index} out of range (count={count})")
    start = struct.unpack_from("<I", data, 4 + index * 4)[0]
    end = struct.unpack_from("<I", data, 4 + (index + 1) * 4)[0] if index + 1 < count else len(data)
    return data[start:end]


def decode_glyph_string(raw: bytes, strict: bool = True) -> str:
    """Decode u16 glyph stream (terminated by 0xFFFF) into Unicode."""
    u16s = struct.unpack(f"<{len(raw) // 2}H", raw)
    out: list[str] = []
    for code in u16s:
        if code == 0xFFFF:
            break
        if code in GLYPH_TABLE:
            out.append(GLYPH_TABLE[code])
        elif strict:
            raise ValueError(f"Unmapped glyph code: 0x{code:04X}")
        else:
            out.append(f"<0x{code:04X}>")
    return "".join(out)


def load_name_table(lang: str, table_id: int, strict: bool = True) -> list[str]:
    """Load and decode all strings from mv2name_<lang>.dat for a given table ID."""
    path = FS_HIRAISHI / f"mv2name_{lang}.dat"
    data = path.read_bytes()
    offs_raw = get_pack_entry(data, table_id * 2)
    strs_raw = get_pack_entry(data, table_id * 2 + 1)
    offs = struct.unpack(f"<{len(offs_raw) // 2}H", offs_raw)
    result: list[str] = []
    for i in range(len(offs) - 1):
        chunk = strs_raw[offs[i] : offs[i + 1]]
        result.append(decode_glyph_string(chunk, strict=strict))
    return result


def parse_equip_sets(arm9: bytes) -> dict[int, int]:
    """Map itemId -> 1-based set index from data_02053300[12]."""
    item_to_set: dict[int, int] = {}
    for set_idx in range(EQUIP_SET_COUNT):
        base = EQUIP_SET_TABLE_OFFSET + set_idx * EQUIP_SET_SIZE
        item_ids = struct.unpack_from("<5H", arm9, base + 2)
        for item_id in item_ids:
            if item_id != 0:
                item_to_set[item_id] = set_idx + 1
    return item_to_set


def parse_items(arm9: bytes, strict: bool = True) -> list[dict]:
    """Parse all 512 ItemDataEntry records and join UK/FR names & descriptions."""
    uk_names = load_name_table("uk", 8, strict=strict)
    uk_descs = load_name_table("uk", 14, strict=strict)
    fr_names = load_name_table("fr", 8, strict=strict)
    fr_descs = load_name_table("fr", 14, strict=strict)
    item_to_set = parse_equip_sets(arm9)

    if min(len(uk_names), len(uk_descs), len(fr_names), len(fr_descs)) < ITEM_COUNT:
        raise ValueError(
            f"Unexpected string table counts: uk=({len(uk_names)},{len(uk_descs)}), "
            f"fr=({len(fr_names)},{len(fr_descs)})"
        )

    items: list[dict] = []
    for i in range(ITEM_COUNT):
        off = ITEM_TABLE_OFFSET + i * ITEM_ENTRY_SIZE
        vals = struct.unpack_from("<HH5I7ib3s2I2B3H", arm9, off)
        (
            entry_id,
            unk_02,
            item_type,
            element,
            power,
            unk_10,
            equip_rule,
            hp_q4,
            mp_q4,
            pow_q4,
            def_q4,
            spr_q4,
            mdf_q4,
            agi_q4,
            crit,
            pad_35,
            buy_price,
            sell_price,
            status_eff,
            status_chance,
            target_scope,
            battle_sub,
            battle_anim,
        ) = vals

        if entry_id != i:
            raise ValueError(f"Item ID mismatch at index {i}: entry.id={entry_id}")
        if unk_02 != 0 or unk_10 != 0 or pad_35 != b"\x00\x00\x00":
            raise ValueError(f"Unexpected non-zero padding at item {i}: {unk_02}, {unk_10}, {pad_35!r}")

        items.append(
            {
                "id": i,
                "name_uk": uk_names[i],
                "name_fr": fr_names[i],
                "type_id": item_type,
                "type": ITEM_TYPES.get(item_type, f"Unknown({item_type})"),
                "element_id": element,
                "element": ELEMENTS.get(element, f"Unknown({element})"),
                "power": power,
                "equip_rule_id": equip_rule,
                "equip_rule": EQUIP_RULES.get(equip_rule, f"Unknown({equip_rule})"),
                "set_id": item_to_set.get(i),
                "stats": {
                    "hp": hp_q4 >> 4,
                    "mp": mp_q4 >> 4,
                    "power": pow_q4 >> 4,
                    "defense": def_q4 >> 4,
                    "spirit": spr_q4 >> 4,
                    "magic_def": mdf_q4 >> 4,
                    "agility": agi_q4 >> 4,
                    "crit": crit,
                },
                "buy_price": buy_price,
                "sell_price": sell_price,
                "battle": {
                    "status_effect_id": status_eff,
                    "status_chance": status_chance,
                    "target_scope": target_scope,
                    "sub_param": battle_sub,
                    "anim_id": battle_anim,
                },
                "desc_uk": uk_descs[i].replace("\n", " "),
                "desc_fr": fr_descs[i].replace("\n", " "),
            }
        )
    return items


def format_stats_summary(item: dict) -> str:
    """Format compact non-zero stat bonuses / power string for Markdown table."""
    parts: list[str] = []
    if item["power"]:
        parts.append(f"Pow:{item['power']}")
    s = item["stats"]
    labels = [
        ("hp", "HP"),
        ("mp", "MP"),
        ("power", "ATK"),
        ("defense", "DEF"),
        ("spirit", "SPR"),
        ("magic_def", "MDF"),
        ("agility", "AGI"),
        ("crit", "CRT"),
    ]
    for key, label in labels:
        val = s[key]
        if val:
            parts.append(f"{label}:{val:+d}")
    return ", ".join(parts) if parts else "—"


def format_equip_cond(item: dict) -> str:
    """Format equipment / set condition."""
    rule = item["equip_rule_id"]
    if rule == 1:
        return f"Elem:{item['element']}"
    if rule == 2:
        set_str = f"Set #{item['set_id']}" if item["set_id"] else "Set"
        return set_str
    if 6 <= item["type_id"] <= 10:
        return "Any"
    return "—"


def write_markdown(items: list[dict], out_path: pathlib.Path) -> None:
    """Write full 512-item catalog to Markdown."""
    type_counts: dict[str, int] = {}
    for it in items:
        type_counts[it["type"]] = type_counts.get(it["type"], 0) + 1

    lines = [
        "# Catalogue complet des objets — Magical Starsign (EU)",
        "",
        "Extrait et vérifié automatiquement depuis `nds/arm9.bin` (`0x0204a300`–`0x02053300`, 512 × `0x48` o) et `nds/filesystem/hiraishi/mv2name_{uk,fr}.dat` (tables `8` & `14`) via `scripts/dump_items.py`.",
        "",
        "## Répartition par catégorie (`ItemType`)",
        "",
        "| Catégorie | Nombre |",
        "| :--- | ---: |",
    ]
    for tname, cnt in type_counts.items():
        lines.append(f"| {tname} | {cnt} |")

    lines.extend(
        [
            "",
            "## Liste complète (512 IDs)",
            "",
            "| ID | Nom UK | Nom FR | Catégorie | Achat | Vente | Bonus / Puissance | Cond. éq. | Description UK | Description FR |",
            "| ---: | :--- | :--- | :--- | ---: | ---: | :--- | :--- | :--- | :--- |",
        ]
    )

    def esc(s: str) -> str:
        return s.replace("|", "\\|")

    for it in items:
        lines.append(
            f"| {it['id']} | {esc(it['name_uk'])} | {esc(it['name_fr'])} | {it['type']} | "
            f"{it['buy_price']} | {it['sell_price']} | {format_stats_summary(it)} | "
            f"{format_equip_cond(it)} | {esc(it['desc_uk'])} | {esc(it['desc_fr'])} |"
        )

    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description="Dump and verify all 512 Magical Starsign items.")
    parser.add_argument(
        "--output",
        type=pathlib.Path,
        default=ROOT / "build" / "assets",
        help="Base output folder (timestamped subfolder created by default)",
    )
    parser.add_argument(
        "--no-timestamp",
        action="store_true",
        help="Write directly to --output/items without a date-time subfolder",
    )
    parser.add_argument("--md", type=pathlib.Path, default=None, help="Explicit Markdown output path (overrides --output)")
    parser.add_argument(
        "--json",
        nargs="?",
        const="AUTO",
        default=None,
        help="Write JSON output (optional explicit path, otherwise <output>/items.json)",
    )
    parser.add_argument("--check-only", action="store_true", help="Verify tables without writing files")
    args = parser.parse_args()

    if not ARM9_PATH.exists():
        print(f"Error: missing {ARM9_PATH}", file=sys.stderr)
        return 1

    arm9 = ARM9_PATH.read_bytes()
    items = parse_items(arm9, strict=True)
    print(f"Verified {len(items)} items (0 unmapped glyphs in UK & FR, 0 struct mismatches).")

    if not args.check_only:
        if args.no_timestamp:
            out_dir = args.output / "items"
        else:
            stamp = datetime.now().strftime("%Y-%m-%d_%H-%M-%S")
            out_dir = args.output / stamp / "items"

        md_path = args.md if args.md is not None else out_dir / "items.md"
        write_markdown(items, md_path)
        print(f"Wrote Markdown catalog to {md_path}")

        if args.json is not None:
            json_path = out_dir / "items.json" if args.json == "AUTO" else pathlib.Path(args.json)
            json_path.parent.mkdir(parents=True, exist_ok=True)
            json_path.write_text(json.dumps(items, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
            print(f"Wrote JSON catalog to {json_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
