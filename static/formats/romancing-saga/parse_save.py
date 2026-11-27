#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Romancing Sa-Ga (WonderSwan Color, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Romancing Sa-Ga (WonderSwan Color, Japan) cartridge-SRAM image.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>   # rewrite checksums of used slots

Prints pretty JSON: header + 4 slots with decoded fields, per-slot
checksum_ok, and overall valid. Standard library only.
"""
import json
import struct
import sys

SIG = b"ROMASAGA-R-1.0.0"
SLOT = 0xEAC

# Game 1-byte charset: proven pairs only (save-screen name + place text).
CHARSET = {
    0x74: "ベ", 0x8A: "あ", 0xBC: "ア", 0xBD: "イ",
    0xC8: "ス", 0xCF: "ト", 0xDA: "マ", 0xE4: "ル",
}
REPLACEMENT = "�"

STAT_NAMES = ["strength", "vitality", "dexterity", "agility",
              "intelligence", "spirit", "love", "charm"]
STAT_NAMES_JP = ["腕力", "体力", "きようさ", "すばやさ",
                 "知力", "精神", "愛", "魅力"]
# Custom Y-button function numbers (settings screen order).
Y_FUNC = {1: "menu", 2: "items", 3: "save", 4: "reorder",
          5: "settings", 6: "status", 7: "map_display", 8: "map_move"}
# Verified map numbers (screenshot + ROM place table).
PLACES = {0x0A: "イスマス"}


def decode_text(raw: bytes) -> dict:
    """Decode game-charset bytes; stop at first 0xFF/0x00 pad byte."""
    out = []
    for b in raw:
        if b in (0xFF, 0x00):
            break
        out.append(CHARSET.get(b, REPLACEMENT))
    return {"hex": raw.hex(), "text": "".join(out)}


def fmt_time(frames: int) -> str:
    s = frames // 75
    return "%d:%02d:%02d" % (s // 3600, (s // 60) % 60, s % 60)


def parse_char(rec: bytes) -> dict:
    u16 = lambda o: struct.unpack_from("<H", rec, o)[0]
    empty = all(b == 0 for b in rec)
    stats_b = list(rec[0x16:0x1E])
    stats_c = list(rec[0x1E:0x26])
    return {
        "name": decode_text(rec[0x00:0x0A]),
        "char_id": rec[0x0A],
        "flags_b": rec[0x0B],
        "flags": u16(0x0C),
        "hp": u16(0x0E),
        "hp_max": u16(0x10),
        "unknown_12": rec[0x12:0x16].hex(),
        "stats_base": {n: v for n, v in zip(STAT_NAMES, stats_b)},
        "stats_base_jp": {n: v for n, v in zip(STAT_NAMES_JP, stats_b)},
        "stats_cur": {n: v for n, v in zip(STAT_NAMES, stats_c)},
        "unknown_26": rec[0x26:0x45].hex(),
        "equipment": [u16(0x45 + 2 * i) for i in range(12)],
        "unknown_5d": rec[0x5D:0x66].hex(),
        "tail_66": rec[0x66:0x6C].hex(),
        "empty": empty,
    }


def checksum(slot: bytes) -> int:
    return sum(slot) & 0xFFFF


def parse_slot(slot: bytes, stored: int, used: int) -> dict:
    u16 = lambda o: struct.unpack_from("<H", slot, o)[0]
    u32 = lambda o: struct.unpack_from("<I", slot, o)[0]
    computed = checksum(slot)
    frames = u32(0xE86)
    map_id = u16(0xCD1)
    y = list(slot[0x00:0x04])
    return {
        "used": used != 0,
        "checksum_stored": stored,
        "checksum_computed": computed,
        "checksum_ok": computed == stored,
        "y_assign": y,
        "y_assign_names": [Y_FUNC.get(v, "?") for v in y],
        "unknown_04": slot[0x04:0x0A].hex(),
        "sound": ("stereo" if slot[0x0A] == 0 else
                  "mono" if slot[0x0A] == 1 else "unknown(%d)" % slot[0x0A]),
        "b_button": ("normal" if slot[0x0B] == 0 else
                     "fast" if slot[0x0B] == 1 else "unknown(%d)" % slot[0x0B]),
        "y_layout": ("default" if slot[0x0C] == 0 else
                     "custom" if slot[0x0C] == 1 else "unknown(%d)" % slot[0x0C]),
        "unknown_0d": slot[0x0D:0x20].hex(),
        "party": [parse_char(slot[0x20 + i * 0x6C:0x20 + (i + 1) * 0x6C])
                  for i in range(6)],
        "roster": [parse_char(slot[0x2A8 + i * 0x6C:0x2A8 + (i + 1) * 0x6C])
                   for i in range(24)],
        "order": list(slot[0xCC8:0xCCE]),
        "gold": u16(0xCCE),
        "jewels": slot[0xCD0],
        "map_id": map_id,
        "place": PLACES.get(map_id),
        "pos_x": slot[0xCD3],
        "pos_y": slot[0xCD4],
        "unknown_cd5": slot[0xCD5:0xCE5].hex(),
        "bag": [{"index": i, "item": u16(0xCE5 + 2 * i)}
                for i in range(64) if u16(0xCE5 + 2 * i) != 0xFFFF],
        "event_flags": slot[0xD65:0xE05].hex(),
        "map_e05": u16(0xE05),
        "map_e07": list(slot[0xE07:0xE09]),
        "unknown_e09": slot[0xE09],
        "msg_speed": slot[0xE0A],
        "unknown_e0b": slot[0xE0B:0xE0F].hex(),
        "map_objects": [list(slot[0xE0F + 3 * i:0xE0F + 3 * i + 3])
                        for i in range(31)],
        "unknown_e6c": slot[0xE6C],
        "facing": slot[0xE6D],
        "unknown_e6e": slot[0xE6E:0xE85].hex(),
        "party_count": slot[0xE85],
        "play_time_frames": frames,
        "play_time_seconds": frames / 75,
        "play_time": fmt_time(frames),
        "unknown_e8a": slot[0xE8A],
        "map_e8b": slot[0xE8B],
        "map_object_state": list(slot[0xE8C:0xEAB]),
        "unknown_eab": slot[0xEAB],
    }


def parse_image(data: bytes, name: str) -> dict:
    if len(data) != 0x8000:
        return {"file": name, "error": "expected 32768 bytes, got %d" % len(data),
                "valid": False}
    sig_ok = data[0x10:0x20] == SIG
    slots = []
    for n in range(4):
        stored = struct.unpack_from("<H", data, 0x22 + 4 * n)[0]
        used = data[0x24 + 4 * n]
        slots.append(parse_slot(data[0x40 + n * SLOT:0x40 + (n + 1) * SLOT],
                                stored, used))
    valid = sig_ok and all(s["checksum_ok"] for s in slots if s["used"])
    return {
        "file": name,
        "signature": data[0x10:0x20].decode("ascii", "replace"),
        "signature_ok": sig_ok,
        "last_slot": data[0x20],
        "slots": slots,
        "valid": valid,
    }


def fix_image(data: bytes) -> bytes:
    """Return a copy with every used slot's checksum recomputed."""
    if len(data) != 0x8000:
        raise ValueError("expected 32768 bytes, got %d" % len(data))
    out = bytearray(data)
    for n in range(4):
        if out[0x24 + 4 * n] != 0:
            slot = bytes(out[0x40 + n * SLOT:0x40 + (n + 1) * SLOT])
            struct.pack_into("<H", out, 0x22 + 4 * n, checksum(slot))
    return bytes(out)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = open(argv[2], "rb").read()
        open(argv[3], "wb").write(fix_image(data))
        print("wrote %s" % argv[3])
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.stderr.write("usage: parse_save.py <save file> [more files]\n"
                         "       parse_save.py --fix <in> <out>\n")
        return 2
    results = [parse_image(open(f, "rb").read(), f) for f in files]
    json.dump(results[0] if len(results) == 1 else results,
              sys.stdout, indent=2, ensure_ascii=False)
    sys.stdout.write("\n")
    return 0


def _refuse_same_file_fix(args):
    """--fix never overwrites the input save: refuse when the output is the input file."""
    import os
    if "--fix" not in args:
        return
    i = args.index("--fix")
    if len(args) < i + 3:
        return
    src, dst = args[i + 1], args[i + 2]
    same = os.path.realpath(src) == os.path.realpath(dst)
    if not same and os.path.exists(src) and os.path.exists(dst):
        same = os.path.samefile(src, dst)
    if same:
        raise SystemExit(f"parse_save.py: refusing --fix: the output {dst!r} is the input file; "
                         "write to a new file and keep the original save")


if __name__ == "__main__":
    _refuse_same_file_fix(__import__("sys").argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv))
