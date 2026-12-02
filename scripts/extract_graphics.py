#!/usr/bin/env python3
"""Extract and convert Magical Starsign (EU) 2D graphics assets (.dat) to PNG.

Reads from extract/files/hiraishi/ and writes PNGs to build/assets/graphics/
(which is ignored by Git). Requires Pillow (pip install pillow).
"""

import argparse
import struct
from datetime import datetime
from pathlib import Path

from PIL import Image


def unpack_dat(path: Path) -> list[bytes]:
    """Unpack a Brownie Brown .dat archive (u32 count + u32 offsets[count])."""
    data = path.read_bytes()
    if len(data) < 4:
        return []
    count = struct.unpack_from("<I", data, 0)[0]
    if count == 0 or 4 + count * 4 > len(data):
        return []
    offsets = struct.unpack_from(f"<{count}I", data, 4)
    entries: list[bytes] = []
    for i, start in enumerate(offsets):
        if start == 0 or start >= len(data):
            entries.append(b"")
            continue
        end = len(data)
        for nxt in offsets[i + 1 :]:
            if nxt != 0 and nxt > start:
                end = nxt
                break
        entries.append(data[start:end])
    return entries


def decompress_lz77(data: bytes) -> bytes:
    """Decompress Nintendo NDS LZ77 (type 0x10, matches MI_UncompressLZ8)."""
    if len(data) < 4 or data[0] != 0x10:
        return data
    out_size = data[1] | (data[2] << 8) | (data[3] << 16)
    if out_size == 0 or out_size > 4 * 1024 * 1024:
        return data
    out = bytearray()
    pos = 4
    n = len(data)
    while len(out) < out_size and pos < n:
        flags = data[pos]
        pos += 1
        for bit in range(8):
            if len(out) >= out_size or pos >= n:
                break
            if (flags & (0x80 >> bit)) == 0:
                out.append(data[pos])
                pos += 1
            else:
                if pos + 1 >= n:
                    break
                b1 = data[pos]
                b2 = data[pos + 1]
                pos += 2
                length = (b1 >> 4) + 3
                disp = (((b1 & 0x0F) << 8) | b2) + 1
                for _ in range(length):
                    if len(out) >= out_size:
                        break
                    out.append(out[-disp] if disp <= len(out) else 0)
    return bytes(out)


def bgr555_to_rgba(pal_bytes: bytes, transparent_zero: bool = True) -> list[tuple[int, int, int, int]]:
    """Convert NDS 15-bit BGR555 palette bytes into RGBA tuples."""
    count = len(pal_bytes) // 2
    colors: list[tuple[int, int, int, int]] = []
    for i in range(count):
        val = struct.unpack_from("<H", pal_bytes, i * 2)[0]
        r = ((val >> 0) & 0x1F) * 255 // 31
        g = ((val >> 5) & 0x1F) * 255 // 31
        b = ((val >> 10) & 0x1F) * 255 // 31
        a = 0 if (transparent_zero and (i % 16 == 0)) else 255
        colors.append((r, g, b, a))
    if not colors:
        colors = [(i * 17, i * 17, i * 17, 0 if (transparent_zero and i == 0) else 255) for i in range(16)]
    return colors


def render_4bpp_tiles(
    tile_bytes: bytes,
    palette: list[tuple[int, int, int, int]],
    tiles_per_row: int,
    pal_bank: int = 0,
) -> Image.Image | None:
    """Render raw 4bpp 8x8 NDS tiles into an RGBA Pillow Image."""
    num_tiles = len(tile_bytes) // 32
    if num_tiles == 0:
        return None
    cols = min(tiles_per_row, num_tiles)
    rows = (num_tiles + cols - 1) // cols
    img = Image.new("RGBA", (cols * 8, rows * 8), (0, 0, 0, 0))
    px = img.load()
    base = pal_bank * 16
    pal_len = len(palette)

    for t in range(num_tiles):
        tx = (t % cols) * 8
        ty = (t // cols) * 8
        off = t * 32
        for y in range(8):
            row_off = off + y * 4
            for x_pair in range(4):
                byte = tile_bytes[row_off + x_pair]
                c0 = base + (byte & 0x0F)
                c1 = base + (byte >> 4)
                px[tx + x_pair * 2, ty + y] = palette[c0] if c0 < pal_len else (255, 0, 255, 255)
                px[tx + x_pair * 2 + 1, ty + y] = palette[c1] if c1 < pal_len else (255, 0, 255, 255)
    return img


def render_8bpp_tiles(
    tile_bytes: bytes,
    palette: list[tuple[int, int, int, int]],
    tiles_per_row: int,
) -> Image.Image | None:
    """Render raw 8bpp 8x8 NDS tiles into an RGBA Pillow Image."""
    num_tiles = len(tile_bytes) // 64
    if num_tiles == 0:
        return None
    cols = min(tiles_per_row, num_tiles)
    rows = (num_tiles + cols - 1) // cols
    img = Image.new("RGBA", (cols * 8, rows * 8), (0, 0, 0, 0))
    px = img.load()
    pal_len = len(palette)

    for t in range(num_tiles):
        tx = (t % cols) * 8
        ty = (t // cols) * 8
        off = t * 64
        for y in range(8):
            row_off = off + y * 8
            for x in range(8):
                c = tile_bytes[row_off + x]
                px[tx + x, ty + y] = palette[c] if c < pal_len else (255, 0, 255, 255)
    return img


def export_paired_faces(dat_path: Path, out_dir: Path, tiles_per_row: int, limit: int) -> int:
    """Export paired (tiles, palette) archives such as mesFace.dat (64x64) and iconFace.dat (32x32)."""
    if not dat_path.exists():
        return 0
    out_dir.mkdir(parents=True, exist_ok=True)
    entries = unpack_dat(dat_path)
    exported = 0
    for i in range(0, len(entries) - 1, 2):
        if limit and exported >= limit:
            break
        tiles = decompress_lz77(entries[i])
        pal_raw = decompress_lz77(entries[i + 1])
        if not tiles or not pal_raw:
            continue
        if all(b == 0 for b in tiles):
            continue
        pal = bgr555_to_rgba(pal_raw, transparent_zero=True)
        img = render_4bpp_tiles(tiles, pal, tiles_per_row=tiles_per_row)
        if img is not None:
            img.save(out_dir / f"{i // 2:03d}.png")
            exported += 1
    return exported


def export_sprites(ncg_path: Path, ncl_path: Path, out_dir: Path, tiles_per_row: int, limit: int) -> int:
    """Export 4bpp sprite sheets from paired *_ncg.dat + *_ncl.dat archives."""
    if not ncg_path.exists() or not ncl_path.exists():
        return 0
    out_dir.mkdir(parents=True, exist_ok=True)
    ncgs = unpack_dat(ncg_path)
    ncls = unpack_dat(ncl_path)
    exported = 0
    for i, raw_tiles in enumerate(ncgs):
        if limit and exported >= limit:
            break
        if not raw_tiles:
            continue
        tiles = decompress_lz77(raw_tiles)
        if not tiles or all(b == 0 for b in tiles):
            continue
        pal_raw = decompress_lz77(ncls[i]) if i < len(ncls) and ncls[i] else b""
        pal = bgr555_to_rgba(pal_raw, transparent_zero=True)
        img = render_4bpp_tiles(tiles, pal, tiles_per_row=tiles_per_row)
        if img is not None:
            img.save(out_dir / f"sprite_{i:03d}.png")
            exported += 1
    return exported


def export_tilesets(ncg_path: Path, ncl_path: Path, out_dir: Path, limit: int) -> int:
    """Export map tilesets from map_ncg.dat (2 layers per map, LZ77) + map_ncl.dat (256-color palettes)."""
    if not ncg_path.exists() or not ncl_path.exists():
        return 0
    out_dir.mkdir(parents=True, exist_ok=True)
    ncgs = unpack_dat(ncg_path)
    ncls = unpack_dat(ncl_path)
    exported = 0
    for map_idx in range(len(ncls)):
        if limit and exported >= limit:
            break
        pal_raw = decompress_lz77(ncls[map_idx]) if ncls[map_idx] else b""
        if not pal_raw:
            continue
        pal = bgr555_to_rgba(pal_raw, transparent_zero=False)
        for layer in range(2):
            ncg_idx = map_idx * 2 + layer
            if ncg_idx >= len(ncgs) or not ncgs[ncg_idx]:
                continue
            tiles = decompress_lz77(ncgs[ncg_idx])
            if not tiles or all(b == 0 for b in tiles):
                continue
            # Maps use 4bpp tilesets with 16x16-color sub-palettes (512 bytes)
            img = render_4bpp_tiles(tiles, pal, tiles_per_row=16, pal_bank=0)
            if img is not None:
                img.save(out_dir / f"map_{map_idx:03d}_layer{layer}.png")
                exported += 1
    return exported


def main() -> None:
    parser = argparse.ArgumentParser(description="Extract Magical Starsign 2D graphics to PNG")
    parser.add_argument("--input", type=Path, default=Path("extract/files/hiraishi"), help="Input hiraishi/ folder")
    parser.add_argument("--output", type=Path, default=Path("build/assets"), help="Base output folder (timestamped subfolder created by default)")
    parser.add_argument("--no-timestamp", action="store_true", help="Write directly to --output/graphics without a date-time subfolder")
    parser.add_argument(
        "--only",
        default="portraits,icons,sprites,tilesets,effects",
        help="Comma-separated categories to export (portraits,icons,sprites,tilesets,effects)",
    )
    parser.add_argument("--limit", type=int, default=0, help="Max images per category (0 = all)")
    args = parser.parse_args()

    cats = {c.strip().lower() for c in args.only.split(",") if c.strip()}
    in_dir: Path = args.input
    if args.no_timestamp:
        out_dir: Path = args.output / "graphics"
    else:
        stamp = datetime.now().strftime("%Y-%m-%d_%H-%M-%S")
        out_dir = args.output / stamp / "graphics"

    if "portraits" in cats:
        n = export_paired_faces(in_dir / "mesFace.dat", out_dir / "portraits", tiles_per_row=8, limit=args.limit)
        print(f"[portraits] exported {n} PNGs -> {out_dir / 'portraits'}")

    if "icons" in cats:
        n = export_paired_faces(in_dir / "iconFace.dat", out_dir / "icons", tiles_per_row=4, limit=args.limit)
        print(f"[icons]     exported {n} PNGs -> {out_dir / 'icons'}")

    if "sprites" in cats:
        n = export_sprites(in_dir / "obj_ncg1.dat", in_dir / "obj_ncl1.dat", out_dir / "sprites", tiles_per_row=16, limit=args.limit)
        print(f"[sprites]   exported {n} PNGs -> {out_dir / 'sprites'}")

    if "tilesets" in cats:
        n = export_tilesets(in_dir / "map_ncg.dat", in_dir / "map_ncl.dat", out_dir / "tilesets", limit=args.limit)
        print(f"[tilesets]  exported {n} PNGs -> {out_dir / 'tilesets'}")

    if "effects" in cats:
        n1 = export_sprites(in_dir / "fldeff_ncg.dat", in_dir / "fldeff_ncl.dat", out_dir / "effects/fldeff", tiles_per_row=16, limit=args.limit)
        n2 = export_sprites(in_dir / "fldvfx_ncg.dat", in_dir / "fldvfx_ncl.dat", out_dir / "effects/fldvfx", tiles_per_row=16, limit=args.limit)
        print(f"[effects]   exported {n1 + n2} PNGs -> {out_dir / 'effects'}")


if __name__ == "__main__":
    main()
