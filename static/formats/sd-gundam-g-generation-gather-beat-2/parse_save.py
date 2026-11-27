#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of SD Gundam G Generation - Gather Beat 2, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode SD Gundam G Generation - Gather Beat 2 SRAM images.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw 32 KiB SRAM (or a
                                                    single 0x1600 file image)
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)
JSON: one object per input file, pretty-printed. Every file entry carries
"checksum_ok" and "valid" (magic MT + version 4 + CRC ok on >=1 slot).
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

FILE_SIZE = 0x1600
SLOTS = (("DATA1", 0x3000), ("DATA2", 0x4600), ("DATA3", 0x5C00))


def _crc_table():
    tab = []
    for i in range(256):
        c = i
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
        tab.append(c)
    return tab


_CRC_TAB = _crc_table()


def crc16_x25(data: bytes) -> int:
    r = 0xFFFF
    for b in data:
        r = (r >> 8) ^ _CRC_TAB[(r ^ b) & 0xFF]
    return (~r) & 0xFFFF


def _u16(b: bytes) -> int:
    return struct.unpack("<H", b)[0]


def _u32(b: bytes) -> int:
    return struct.unpack("<I", b)[0]


def decode_file(blk: bytes, base: int) -> dict:
    magic = blk[0:2]
    version = blk[2]
    stored = _u16(blk[0x15FE:0x1600])
    calc = crc16_x25(blk[:0x15FE])
    checksum_ok = stored == calc
    has_magic = magic == b"MT"
    valid = has_magic and version == 4 and checksum_ok
    turn = blk[3]
    settings = blk[4]
    stage = blk[5]
    playtime = _u32(blk[6:10])
    out = {
        "slot_base": "0x%04x" % base,
        "magic": magic.decode("ascii", "replace"),
        "version": version,
        "turn": turn,
        "turn_meaning": "between stages" if turn == 0 else "battle turn %d" % turn,
        "settings": {
            "raw": settings,
            "attack_confirm": "skip" if settings & 1 else "show",
            "battle_msg": "manual" if settings & 2 else "auto",
        },
        "stage": stage,
        "playtime_frames": playtime,
        "playtime": "%dh %02dm" % (playtime // (75 * 3600), playtime // (75 * 60) % 60),
        "supply_points": _u32(blk[0x132A:0x132E]),
        "unit_count": blk[0x15CF],
        "difficulty": blk[0x15D0],
        "difficulty_label": "Normal" if blk[0x15D0] == 0 else "other(%d)" % blk[0x15D0],
        "event_pick": blk[0x15D1],
        "tally0": _u32(blk[0x1401:0x1405]),
        "tally1": _u32(blk[0x1405:0x1409]),
        "block_f_stage_params": list(blk[0x1409:0x1412]),
        "music_track_g": _u16(blk[0x1512:0x1514]),
        "wave_counter_h": blk[0x1514],
        "score_total_i": _u32(blk[0x1515:0x1519]),
        "level_base_j": _u16(blk[0x1519:0x151B]),
        "block_e": list(blk[0x1394:0x139D]),
        "flags_cleared_mark": bool(blk[0x139D + 0x1A] & 0x80),
        "flags_bit_0x10_5": bool(blk[0x139D + 0x10] & 0x20),
        "roster_used": sum(1 for i in range(80)
                           if any(blk[0x0A + i * 10:0x0A + i * 10 + 10])),
        "map_units_used": sum(1 for i in range(80)
                              if any(blk[0x32A + i * 32:0x32A + i * 32 + 32])),
        "pool_used": sum(1 for i in range(120) if blk[0x113A + i * 3] != 0xFF),
        "blockd_used": sum(1 for i in range(51) if blk[0x132E + i * 2] != 0),
        "battle_units": [list(blk[0x151B + i * 3:0x151B + i * 3 + 3])
                         for i in range(blk[0x15CF])],
        "roster": [list(blk[0x0A + i * 10:0x0A + i * 10 + 10]) for i in range(80)
                   if any(blk[0x0A + i * 10:0x0A + i * 10 + 10])],
        "unused_zero": all(b == 0 for b in blk[0x15D2:0x15FE]),
        "crc_stored": "0x%04x" % stored,
        "crc_computed": "0x%04x" % calc,
        "checksum_ok": checksum_ok,
        "valid": valid,
    }
    return out


def decode_image(path: str) -> dict:
    with open(path, "rb") as f:
        data = f.read()
    files = []
    if len(data) == FILE_SIZE:
        files.append(decode_file(data, 0))
    else:
        for _name, base in SLOTS:
            if base + FILE_SIZE <= len(data):
                files.append(decode_file(data[base:base + FILE_SIZE], base))
            else:
                files.append({"slot_base": "0x%04x" % base, "error": "image too short",
                              "checksum_ok": False, "valid": False})
    names = [n for n, _b in SLOTS[:len(files)]]
    for entry, name in zip(files, names):
        entry["slot"] = name
    return {"file": path, "size": len(data),
            "valid": any(f.get("valid") for f in files), "slots": files}


def fix_image(src: str, dst: str) -> None:
    with open(src, "rb") as f:
        data = bytearray(f.read())
    if len(data) == FILE_SIZE:
        data[0x15FE:0x1600] = struct.pack("<H", crc16_x25(bytes(data[:0x15FE])))
    else:
        for _name, base in SLOTS:
            if base + FILE_SIZE <= len(data):
                blk = bytes(data[base:base + 0x15FE])
                data[base + 0x15FE:base + 0x1600] = struct.pack("<H", crc16_x25(blk))
    with open(dst, "wb") as f:
        f.write(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_image(argv[2], argv[3])
        print(json.dumps(decode_image(argv[3]), indent=2))
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().splitlines()[0])
        print("usage: python3 parse_save.py <save file> [more files] | --fix <in> <out>")
        return 2
    print(json.dumps([decode_image(p) for p in argv[1:]], indent=2))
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
