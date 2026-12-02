#!/usr/bin/env python3
"""Extract Nintendo DS SDAT audio (SSEQ, SBNK, SWAR, SSAR) and decode SWAR samples to WAV.

Pure Python (standard library only). Reads extract/files/sound/sound_data.sdat
and writes outputs to build/assets/sound/ (ignored by Git).
"""

import argparse
import struct
import wave
from datetime import datetime
from pathlib import Path

IMA_INDEX_TABLE = (-1, -1, -1, -1, 2, 4, 6, 8)
IMA_STEP_TABLE = (
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
    34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143,
    157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
    724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
    3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
)


def read_cstr(data: bytes, offset: int) -> str:
    end = data.find(b"\x00", offset)
    if end == -1:
        end = len(data)
    return data[offset:end].decode("ascii", errors="replace")


def parse_symb_list(data: bytes, symb_off: int, rec_rel_off: int) -> list[str]:
    if rec_rel_off == 0:
        return []
    base = symb_off + rec_rel_off
    count = struct.unpack_from("<I", data, base)[0]
    offs = struct.unpack_from(f"<{count}I", data, base + 4)
    return [read_cstr(data, symb_off + o) if o else "" for o in offs]


def parse_info_file_ids(data: bytes, info_off: int, rec_rel_off: int) -> list[int | None]:
    if rec_rel_off == 0:
        return []
    base = info_off + rec_rel_off
    count = struct.unpack_from("<I", data, base)[0]
    offs = struct.unpack_from(f"<{count}I", data, base + 4)
    file_ids: list[int | None] = []
    for o in offs:
        if o == 0:
            file_ids.append(None)
        else:
            # First u16 of every INFO entry (SSEQ/SSAR/SBNK/SWAR) is fileId
            file_ids.append(struct.unpack_from("<H", data, info_off + o)[0])
    return file_ids


def decode_ima_adpcm(data: bytes) -> bytes:
    """Decode NDS IMA-ADPCM sample (4-byte header: s16 predictor, u16 stepIndex)."""
    if len(data) < 4:
        return b""
    predictor, step_index = struct.unpack_from("<hH", data, 0)
    step_index = max(0, min(88, step_index))
    out = bytearray()
    for byte in data[4:]:
        for nibble in (byte & 0x0F, (byte >> 4) & 0x0F):
            step = IMA_STEP_TABLE[step_index]
            diff = step >> 3
            if nibble & 1:
                diff += step >> 2
            if nibble & 2:
                diff += step >> 1
            if nibble & 4:
                diff += step
            if nibble & 8:
                predictor = max(-32768, predictor - diff)
            else:
                predictor = min(32767, predictor + diff)
            step_index = max(0, min(88, step_index + IMA_INDEX_TABLE[nibble & 7]))
            out.extend(struct.pack("<h", predictor))
    return bytes(out)


def export_swar_to_wavs(swar_bytes: bytes, out_dir: Path) -> int:
    """Decode all SWAV samples inside a Nintendo DS SWAR wave archive to WAV."""
    if len(swar_bytes) < 0x3C or swar_bytes[:4] != b"SWAR":
        return 0
    if swar_bytes[0x10:0x14] != b"DATA":
        return 0
    count = struct.unpack_from("<I", swar_bytes, 0x38)[0]
    if count == 0:
        return 0
    offsets = struct.unpack_from(f"<{count}I", swar_bytes, 0x3C)
    out_dir.mkdir(parents=True, exist_ok=True)
    written = 0

    for i, start in enumerate(offsets):
        if start == 0 or start + 12 > len(swar_bytes):
            continue
        end = offsets[i + 1] if i + 1 < count and offsets[i + 1] > start else len(swar_bytes)
        wave_type, _loop, sample_rate, _time, _loop_off, _non_loop_len = struct.unpack_from("<BBHHHI", swar_bytes, start)
        payload = swar_bytes[start + 12 : end]
        if sample_rate == 0 or not payload:
            continue

        if wave_type == 0:  # PCM8 signed -> PCM16
            pcm16 = b"".join(struct.pack("<h", (b - 256 if b >= 128 else b) * 256) for b in payload)
        elif wave_type == 1:  # PCM16 signed
            pcm16 = payload[: len(payload) & ~1]
        elif wave_type == 2:  # IMA-ADPCM
            pcm16 = decode_ima_adpcm(payload)
        else:
            continue

        if not pcm16:
            continue
        wav_path = out_dir / f"sample_{i:03d}.wav"
        with wave.open(str(wav_path), "wb") as wf:
            wf.setnchannels(1)
            wf.setsampwidth(2)
            wf.setframerate(sample_rate)
            wf.writeframes(pcm16)
        written += 1
    return written


def main() -> None:
    parser = argparse.ArgumentParser(description="Extract NDS SDAT sequences, banks, and WAV samples")
    parser.add_argument("--input", type=Path, default=Path("extract/files/sound/sound_data.sdat"), help="Input SDAT file")
    parser.add_argument("--output", type=Path, default=Path("build/assets"), help="Base output folder (timestamped subfolder created by default)")
    parser.add_argument("--no-timestamp", action="store_true", help="Write directly to --output/sound without a date-time subfolder")
    parser.add_argument("--no-wav", action="store_true", help="Skip decoding SWAR samples to WAV")
    args = parser.parse_args()

    if args.no_timestamp:
        out_root = args.output / "sound"
    else:
        stamp = datetime.now().strftime("%Y-%m-%d_%H-%M-%S")
        out_root = args.output / stamp / "sound"

    data = args.input.read_bytes()
    if data[:4] != b"SDAT":
        raise ValueError(f"Not a valid SDAT file: {args.input}")

    symb_off, _symb_sz, info_off, _info_sz, fat_off, _fat_sz, _file_off, _file_sz = struct.unpack_from("<8I", data, 0x10)
    fat_count = struct.unpack_from("<I", data, fat_off + 8)[0]
    fat_entries = [struct.unpack_from("<II", data, fat_off + 12 + i * 16) for i in range(fat_count)]

    symb_recs = struct.unpack_from("<8I", data, symb_off + 8) if symb_off else (0,) * 8
    info_recs = struct.unpack_from("<8I", data, info_off + 8)

    # Record indices in SDAT: 0=SSEQ, 1=SSAR, 2=SBNK, 3=SWAR
    categories = [
        (0, "sseq", "Music sequences (SSEQ)"),
        (1, "ssar", "Sound archives (SSAR)"),
        (2, "sbnk", "Instrument banks (SBNK)"),
        (3, "swar", "Wave archives (SWAR)"),
    ]

    out_root.mkdir(parents=True, exist_ok=True)
    manifest_lines: list[str] = []
    total_wavs = 0

    for rec_idx, ext, label in categories:
        names = parse_symb_list(data, symb_off, symb_recs[rec_idx])
        file_ids = parse_info_file_ids(data, info_off, info_recs[rec_idx])
        cat_dir = out_root / ext
        cat_dir.mkdir(parents=True, exist_ok=True)
        manifest_lines.append(f"=== {label} ({len(file_ids)} entries) ===")
        count = 0

        for idx, fid in enumerate(file_ids):
            if fid is None or fid >= fat_count:
                continue
            f_off, f_sz = fat_entries[fid]
            if f_off == 0 or f_sz == 0:
                continue
            raw = data[f_off : f_off + f_sz]
            name = names[idx] if idx < len(names) and names[idx] else f"{ext}_{idx:03d}"
            safe_name = "".join(c if c.isalnum() or c in "-_." else "_" for c in name)
            out_file = cat_dir / f"{idx:03d}_{safe_name}.{ext}"
            out_file.write_bytes(raw)
            manifest_lines.append(f"  [{idx:03d}] {safe_name} (fileId={fid}, {f_sz} B)")
            count += 1

            if ext == "swar" and not args.no_wav:
                total_wavs += export_swar_to_wavs(raw, out_root / "wav" / f"{idx:03d}_{safe_name}")

        manifest_lines.append("")
        print(f"[{ext:4s}] extracted {count:3d} files -> {cat_dir}")

    manifest_path = out_root / "tracklist.txt"
    manifest_path.write_text("\n".join(manifest_lines), encoding="utf-8")
    print(f"[wav ] decoded {total_wavs} instrument/SFX samples -> {out_root / 'wav'}")
    print(f"[info] wrote manifest -> {manifest_path}")


if __name__ == "__main__":
    main()
