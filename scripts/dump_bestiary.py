#!/usr/bin/env python3
"""Export and verify all 305 Magical Starsign (EU) enemies, Bestiary entries, and encounter tables."""

from __future__ import annotations

from datetime import datetime
import argparse
import json
import pathlib
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
NDS_DIR = ROOT / "nds"
EXTRACT_DIR = ROOT / "extract"
FS_HIRAISHI = NDS_DIR / "filesystem" / "hiraishi"

ENEMY_TABLE_OFFSET = 0x36FD0  # 0x02036FD0 in ARM9 RAM
ENEMY_ENTRY_SIZE = 0x78
ENEMY_COUNT = 305

ENCOUNTER_GROUP_OFFSET = 0x41B60  # 0x02041B60 in ARM9 RAM
ENCOUNTER_GROUP_SIZE = 0x98
ENCOUNTER_GROUP_COUNT = 86

MAP_ENCOUNTER_OFFSET = 0x54E6C  # 0x02054E6C in ARM9 RAM
MAP_ENCOUNTER_SIZE = 0x12
MAP_ENCOUNTER_COUNT = 800

OV001_BASE_ADDR = 0x021964C0
BESTIARY_ORDER_ADDR = 0x021C5DA0  # 255 u16 IDs terminated by 0xFFFF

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

ELEM_SHORT = ["Fi", "Wo", "Wi", "Ea", "Wa", "Li", "Da"]


def build_glyph_table() -> dict[int, str]:
    """Build glyph ID -> Unicode mapping verified across mv2name_*.dat and menu_mes_*.dat."""
    table: dict[int, str] = {
        0x0000: " ",
        0x003A: "&",
        0x0049: "-",
        0x004C: ".",
        0x004D: ",",
        0x004E: ":",
        0x0050: "'",
        0x0051: '"',
        0x0061: "Ç",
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
        0x00A5: "ë",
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


def decompress_lz77(src: bytes) -> bytes:
    """Decompress Nintendo DS BIOS type-0x10 LZ77 stream if prefixed by 0x10."""
    if len(src) < 4 or src[0] != 0x10:
        return src
    size = src[1] | (src[2] << 8) | (src[3] << 16)
    out = bytearray()
    pos = 4
    while len(out) < size and pos < len(src):
        flags = src[pos]
        pos += 1
        for bit in range(8):
            if len(out) >= size or pos >= len(src):
                break
            if flags & (0x80 >> bit):
                b1 = src[pos]
                b2 = src[pos + 1]
                pos += 2
                length = (b1 >> 4) + 3
                disp = ((b1 & 0x0F) << 8) | b2
                for _ in range(length):
                    out.append(out[-disp - 1])
            else:
                out.append(src[pos])
                pos += 1
    return bytes(out)


def load_arm9() -> bytes:
    """Load uncompressed arm9.bin from nds/ or extract/."""
    for candidate in (NDS_DIR / "arm9.bin", EXTRACT_DIR / "arm9" / "arm9.bin"):
        if candidate.exists():
            return candidate.read_bytes()
    raise FileNotFoundError("Missing arm9.bin under nds/ or extract/arm9/")


def load_ov001() -> bytes:
    """Load uncompressed ov001.bin from extract/ or decompress nds/overlays/overlay_0001.bin."""
    ext = EXTRACT_DIR / "arm9_overlays" / "ov001.bin"
    if ext.exists():
        return ext.read_bytes()
    nds_ov1 = NDS_DIR / "overlays" / "overlay_0001.bin"
    if nds_ov1.exists():
        return decompress_lz77(nds_ov1.read_bytes())
    raise FileNotFoundError("Missing ov001.bin under extract/arm9_overlays/ or nds/overlays/")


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
    return [
        decode_glyph_string(strs_raw[offs[i] : offs[i + 1]], strict=strict)
        for i in range(len(offs) - 1)
    ]


def load_menu_desc_table(lang: str, strict: bool = True) -> list[str]:
    """Load and decode enemy/item encyclopedia descriptions from menu_mes_<lang>.dat [2,3]."""
    path = FS_HIRAISHI / f"menu_mes_{lang}.dat"
    data = path.read_bytes()
    offs_raw = get_pack_entry(data, 2)
    strs_raw = get_pack_entry(data, 3)
    offs = struct.unpack(f"<{len(offs_raw) // 4}I", offs_raw)
    return [
        decode_glyph_string(strs_raw[offs[i] : offs[i + 1]], strict=strict)
        for i in range(len(offs) - 1)
    ]


def parse_bestiary_order(ov001: bytes) -> dict[int, int]:
    """Return enemyId -> 1-based Bestiary order from g_BestiaryOrderTable."""
    off = BESTIARY_ORDER_ADDR - OV001_BASE_ADDR
    order_map: dict[int, int] = {}
    idx = 0
    while True:
        enemy_id = struct.unpack_from("<H", ov001, off + idx * 2)[0]
        if enemy_id == 0xFFFF:
            break
        if enemy_id in order_map:
            raise ValueError(f"Duplicate enemyId {enemy_id} in g_BestiaryOrderTable")
        order_map[enemy_id] = idx + 1
        idx += 1
    if len(order_map) != 255:
        raise ValueError(f"Expected 255 Bestiary entries, got {len(order_map)}")
    return order_map


def q4_display(val: int) -> int | float:
    """Format Q4 fixed-point stat cleanly as int when whole, else float."""
    if val % 16 == 0:
        return val // 16
    return round(val / 16.0, 2)


def parse_encounter_groups(arm9: bytes) -> list[dict]:
    """Parse all 86 EncounterGroup entries (0x98 B) from arm9.bin."""
    groups: list[dict] = []
    for gid in range(ENCOUNTER_GROUP_COUNT):
        base = ENCOUNTER_GROUP_OFFSET + gid * ENCOUNTER_GROUP_SIZE
        subgroups: list[dict] = []
        enemy_ids: set[int] = set()
        for sub_idx in range(5):
            sb = base + 0x0C + sub_idx * 0x1C
            weight, unk_01 = struct.unpack_from("<BB", arm9, sb)
            entries = []
            for slot in range(6):
                eid, unk_02 = struct.unpack_from("<HH", arm9, sb + 2 + slot * 4)
                if eid != 0:
                    entries.append({"enemy_id": eid, "slot_param": unk_02})
                    enemy_ids.add(eid)
            if weight or entries:
                subgroups.append({"weight": weight, "unk_01": unk_01, "entries": entries})
        groups.append(
            {
                "group_id": gid,
                "subgroups": subgroups,
                "enemy_ids": sorted(enemy_ids),
            }
        )
    return groups


def parse_map_encounters(arm9: bytes, map_names_uk: list[str], map_names_fr: list[str]) -> list[dict]:
    """Parse MapEncounterRow[800] (0x12 B) + active flag from hiraishi/map_btlID.dat."""
    btl_path = FS_HIRAISHI / "map_btlID.dat"
    btl_data = btl_path.read_bytes()
    rows: list[dict] = []
    for idx in range(MAP_ENCOUNTER_COUNT):
        base = MAP_ENCOUNTER_OFFSET + idx * MAP_ENCOUNTER_SIZE
        fields = struct.unpack_from("<H4H4H", arm9, base)
        map_id = fields[0]
        day_groups = list(fields[1:5])
        night_groups = list(fields[5:9])
        raw_grid = get_pack_entry(btl_data, map_id) if map_id < 800 else b""
        has_grid = len(raw_grid) > 4
        name_uk = map_names_uk[map_id] if map_id < len(map_names_uk) else ""
        name_fr = map_names_fr[map_id] if map_id < len(map_names_fr) else ""
        if any(day_groups) or any(night_groups):
            rows.append(
                {
                    "row_index": idx,
                    "map_id": map_id,
                    "name_uk": name_uk.replace("\n", " "),
                    "name_fr": name_fr.replace("\n", " "),
                    "has_btl_grid": has_grid,
                    "day_groups": day_groups,
                    "night_groups": night_groups,
                }
            )
    return rows


def parse_all(strict: bool = True) -> dict:
    """Load, verify, and assemble enemies, encounter groups, and map encounters."""
    arm9 = load_arm9()
    ov001 = load_ov001()

    bestiary_order = parse_bestiary_order(ov001)
    map_names_uk = load_name_table("uk", 0, strict=strict)
    map_names_fr = load_name_table("fr", 0, strict=strict)
    enemy_names_uk = load_name_table("uk", 3, strict=strict)
    enemy_names_fr = load_name_table("fr", 3, strict=strict)
    spells_uk = load_name_table("uk", 5, strict=strict)
    skills_uk = load_name_table("uk", 6, strict=strict)
    items_uk = load_name_table("uk", 8, strict=strict)
    items_fr = load_name_table("fr", 8, strict=strict)
    habitats_uk = load_name_table("uk", 12, strict=strict)
    habitats_fr = load_name_table("fr", 12, strict=strict)
    descs_uk = load_menu_desc_table("uk", strict=strict)
    descs_fr = load_menu_desc_table("fr", strict=strict)

    groups = parse_encounter_groups(arm9)
    map_rows = parse_map_encounters(arm9, map_names_uk, map_names_fr)

    enemy_to_groups: dict[int, list[int]] = {}
    for g in groups:
        for eid in g["enemy_ids"]:
            enemy_to_groups.setdefault(eid, []).append(g["group_id"])

    enemies: list[dict] = []
    for idx in range(ENEMY_COUNT):
        base = ENEMY_TABLE_OFFSET + idx * ENEMY_ENTRY_SIZE
        eid, element, level, unk_0a = struct.unpack_from("<IIHH", arm9, base)
        if eid != idx:
            raise ValueError(f"EnemyDataEntry[{idx}] has id={eid} != {idx}")
        if element not in ELEMENTS:
            raise ValueError(f"Enemy {idx} has unexpected element={element}")

        hp_q4, mp_q4, pwr_q4, def_q4, spr_q4, mdf_q4, agi_q4 = struct.unpack_from("<7i", arm9, base + 0x0C)
        unk_28, init_status, init_chance, unk_2b = struct.unpack_from("<4B", arm9, base + 0x28)
        elem_res = list(struct.unpack_from("<7h", arm9, base + 0x2C))
        day_skills = list(struct.unpack_from("<3H", arm9, base + 0x44))
        night_skills = list(struct.unpack_from("<3H", arm9, base + 0x4A))
        day_spells = list(struct.unpack_from("<3H", arm9, base + 0x50))
        night_spells = list(struct.unpack_from("<3H", arm9, base + 0x56))
        exp, biras, drop_id, drop_rate = struct.unpack_from("<IIHH", arm9, base + 0x5C)
        habitat_id = arm9[base + 0x76]

        def resolve_moves(ids: list[int], table: list[str]) -> list[str]:
            return [table[m] if m < len(table) else f"#{m}" for m in ids if m != 0]

        enemies.append(
            {
                "id": idx,
                "bestiary_num": bestiary_order.get(idx),
                "name_uk": enemy_names_uk[idx].replace("\n", " "),
                "name_fr": enemy_names_fr[idx].replace("\n", " "),
                "element_id": element,
                "element": ELEMENTS[element],
                "level": level,
                "stats": {
                    "hp": q4_display(hp_q4),
                    "mp": q4_display(mp_q4),
                    "power": q4_display(pwr_q4),
                    "defense": q4_display(def_q4),
                    "spirit": q4_display(spr_q4),
                    "magic_def": q4_display(mdf_q4),
                    "agility": q4_display(agi_q4),
                },
                "initial_status": {"id": init_status, "chance": init_chance},
                "elem_res": dict(zip(ELEM_SHORT, elem_res)),
                "day_skills": resolve_moves(day_skills, skills_uk),
                "night_skills": resolve_moves(night_skills, skills_uk),
                "day_spells": resolve_moves(day_spells, spells_uk),
                "night_spells": resolve_moves(night_spells, spells_uk),
                "exp": exp,
                "biras": biras,
                "drop": {
                    "item_id": drop_id,
                    "name_uk": items_uk[drop_id] if drop_id else "",
                    "name_fr": items_fr[drop_id] if drop_id else "",
                    "rate": drop_rate,
                },
                "habitat": {
                    "id": habitat_id,
                    "name_uk": habitats_uk[habitat_id].replace("\n", " "),
                    "name_fr": habitats_fr[habitat_id].replace("\n", " "),
                },
                "encounter_groups": enemy_to_groups.get(idx, []),
                "desc_uk": descs_uk[idx].replace("\n", " ").strip(),
                "desc_fr": descs_fr[idx].replace("\n", " ").strip(),
            }
        )

    return {
        "enemies": enemies,
        "encounter_groups": groups,
        "map_encounters": map_rows,
        "enemy_names_uk": enemy_names_uk,
    }


def write_markdown(data: dict, out_path: pathlib.Path) -> None:
    """Write complete 305-enemy bestiary and encounter group reference to Markdown."""
    enemies = data["enemies"]
    groups = data["encounter_groups"]
    map_rows = data["map_encounters"]
    names_uk = data["enemy_names_uk"]

    listed_cnt = sum(1 for e in enemies if e["bestiary_num"] is not None)
    elem_counts: dict[str, int] = {}
    for e in enemies:
        elem_counts[e["element"]] = elem_counts.get(e["element"], 0) + 1

    def esc(s: str) -> str:
        return s.replace("|", "\\|")

    lines = [
        "# Bestiaire complet & Rencontres — Magical Starsign (EU)",
        "",
        "Extrait et vérifié automatiquement depuis `arm9.bin` (`g_EnemyDataTable` `0x02036fd0`–`0x0203fec8`, 305 × `0x78` o ; `EncounterGroup` `0x02041b60`, 86 × `0x98` o ; `MapEncounterRow` `0x02054e6c`, 800 × `0x12` o), `ov001.bin` (`g_BestiaryOrderTable` `0x021c5da0`, 255 entrées) et `nds/filesystem/hiraishi/{mv2name,menu_mes}_{uk,fr}.dat` via `scripts/dump_bestiary.py`.",
        "",
        "## Vue d'ensemble",
        "",
        f"- **Ennemis (`g_EnemyDataTable`)** : **{len(enemies)}** IDs (`0..304`), dont **{listed_cnt}** répertoriés dans l'ordre du Bestiaire (`#1..#255`) et **{len(enemies) - listed_cnt}** non listés (emplacement réservé `0` + boss/variantes).",
        f"- **Groupes de rencontre aléatoire (`EncounterGroup`)** : **{len(groups)}** groupes (`0..85`).",
        f"- **Cartes avec table de rencontre (`MapEncounterRow`)** : **{len(map_rows)}** entrées actives sur 800 cartes.",
        "",
        "### Répartition par élément",
        "",
        "| Élément | Nombre |",
        "| :--- | ---: |",
    ]
    for elem_name, cnt in elem_counts.items():
        lines.append(f"| {elem_name} | {cnt} |")

    lines.extend(
        [
            "",
            "## Catalogue complet des ennemis (305 IDs)",
            "",
            "| ID | # Best. | Nom UK | Nom FR | Élém. | Niv. | PV | PM | ATK/DEF/SPR/MDF/AGI | Rés. (Fi/Wo/Wi/Ea/Wa/Li/Da) | EXP | Biras | Drop | Habitat UK / FR | Capacités (Jour / Nuit) | Groupes | Description UK | Description FR |",
            "| ---: | ---: | :--- | :--- | :--- | ---: | ---: | ---: | :--- | :--- | ---: | ---: | :--- | :--- | :--- | :--- | :--- | :--- |",
        ]
    )

    for e in enemies:
        bnum = str(e["bestiary_num"]) if e["bestiary_num"] is not None else "—"
        s = e["stats"]
        stats_str = f"{s['power']}/{s['defense']}/{s['spirit']}/{s['magic_def']}/{s['agility']}"
        res_str = "/".join(str(e["elem_res"][k]) for k in ELEM_SHORT)
        drop = e["drop"]
        if drop["item_id"] != 0:
            drop_str = f"{esc(drop['name_uk'])} / {esc(drop['name_fr'])} ({drop['rate']}%)"
        else:
            drop_str = "—"
        hab = e["habitat"]
        hab_str = f"{esc(hab['name_uk'])} / {esc(hab['name_fr'])}" if hab["id"] != 0 else "—"

        day_moves = e["day_skills"] + e["day_spells"]
        night_moves = e["night_skills"] + e["night_spells"]
        if day_moves == night_moves:
            moves_str = ", ".join(day_moves) if day_moves else "—"
        else:
            d_txt = ", ".join(day_moves) if day_moves else "—"
            n_txt = ", ".join(night_moves) if night_moves else "—"
            moves_str = f"Jour: {d_txt} ; Nuit: {n_txt}"

        grp_str = ", ".join(str(g) for g in e["encounter_groups"]) if e["encounter_groups"] else "—"

        lines.append(
            f"| {e['id']} | {bnum} | {esc(e['name_uk'])} | {esc(e['name_fr'])} | {e['element']} | "
            f"{e['level']} | {s['hp']} | {s['mp']} | {stats_str} | {res_str} | "
            f"{e['exp']} | {e['biras']} | {drop_str} | {hab_str} | {esc(moves_str)} | "
            f"{grp_str} | {esc(e['desc_uk'])} | {esc(e['desc_fr'])} |"
        )

    lines.extend(
        [
            "",
            "## Groupes de rencontre aléatoire (`data_02041b60`, 86 groupes)",
            "",
            "| Groupe | Formations (poids % : ennemis) |",
            "| ---: | :--- |",
        ]
    )
    for g in groups:
        parts = []
        for sub in g["subgroups"]:
            counts: dict[int, int] = {}
            for ent in sub["entries"]:
                counts[ent["enemy_id"]] = counts.get(ent["enemy_id"], 0) + 1
            comp = " + ".join(
                f"{cnt}× {esc(names_uk[eid])} (#{eid})" if cnt > 1 else f"{esc(names_uk[eid])} (#{eid})"
                for eid, cnt in counts.items()
            )
            parts.append(f"{sub['weight']}%: {comp}")
        lines.append(f"| {g['group_id']} | {' ; '.join(parts)} |")

    lines.extend(
        [
            "",
            f"## Rencontres par carte (`data_02054e6c`, {len(map_rows)} cartes actives)",
            "",
            "| Map ID | Nom UK | Nom FR | Grille `map_btlID` | Groupes Jour `[0..3]` | Groupes Nuit `[0..3]` |",
            "| ---: | :--- | :--- | :---: | :--- | :--- |",
        ]
    )
    for r in map_rows:
        grid_mark = "Oui" if r["has_btl_grid"] else "Non"
        lines.append(
            f"| {r['map_id']} | {esc(r['name_uk'])} | {esc(r['name_fr'])} | {grid_mark} | "
            f"{', '.join(str(x) for x in r['day_groups'])} | {', '.join(str(x) for x in r['night_groups'])} |"
        )

    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description="Dump and verify all 305 Magical Starsign enemies and encounter tables.")
    parser.add_argument(
        "--output",
        type=pathlib.Path,
        default=ROOT / "build" / "assets",
        help="Base output folder (timestamped subfolder created by default)",
    )
    parser.add_argument(
        "--no-timestamp",
        action="store_true",
        help="Write directly to --output/bestiary without a date-time subfolder",
    )
    parser.add_argument("--md", type=pathlib.Path, default=None, help="Explicit Markdown output path (overrides --output)")
    parser.add_argument(
        "--json",
        nargs="?",
        const="AUTO",
        default=None,
        help="Write JSON output (optional explicit path, otherwise <output>/bestiary.json)",
    )
    parser.add_argument("--check-only", action="store_true", help="Verify tables without writing files")
    args = parser.parse_args()

    data = parse_all(strict=True)
    listed = sum(1 for e in data["enemies"] if e["bestiary_num"] is not None)
    print(
        f"Verified {len(data['enemies'])} enemies ({listed} in Bestiary order), "
        f"{len(data['encounter_groups'])} encounter groups, "
        f"{len(data['map_encounters'])} active map encounter rows "
        f"(0 unmapped glyphs in UK & FR, 0 struct mismatches)."
    )

    if not args.check_only:
        if args.no_timestamp:
            out_dir = args.output / "bestiary"
        else:
            stamp = datetime.now().strftime("%Y-%m-%d_%H-%M-%S")
            out_dir = args.output / stamp / "bestiary"

        md_path = args.md if args.md is not None else out_dir / "bestiary.md"
        write_markdown(data, md_path)
        print(f"Wrote Markdown bestiary to {md_path}")

        if args.json is not None:
            json_path = out_dir / "bestiary.json" if args.json == "AUTO" else pathlib.Path(args.json)
            json_path.parent.mkdir(parents=True, exist_ok=True)
            payload = {k: v for k, v in data.items() if k != "enemy_names_uk"}
            json_path.write_text(json.dumps(payload, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
            print(f"Wrote JSON bestiary to {json_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
