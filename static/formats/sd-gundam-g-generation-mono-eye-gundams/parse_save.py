#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of SD Gundam G Generation - Mono-Eye Gundams, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode SD Gundam G Generation - Mono-Eye Gundams (WS) cartridge SRAM.

Usage:
  python3 parse_save.py <save file> [more files]   # decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            # rewrite slot CRCs

Accepts a full 32 KiB SRAM image or a single 0x1AA4-byte slot image.
Field layout mirrors save.h. Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SLOT_SIZE = 0x1AA4
SLOT_BASE = 0x3000
SLOT_COUNT = 3
CRC_OFF = 0x1AA2
UNIT_OFF = 0x1E
UNIT_SIZE = 0x22
UNIT_COUNT = 100
T140_OFF = 0xD66
T140_SIZE = 12
T140_COUNT = 140

AREA_NAMES = {1: "space patrol area", 0x35: "cleared-game label"}
DIFFICULTY = {0: "normal"}


def crc16_x25(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0x8408 if crc & 1 else crc >> 1
    return crc ^ 0xFFFF


def u8(d, o):
    return d[o]


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def parse_unit(rec: bytes, idx: int) -> dict:
    flags = u16(rec, 3)
    return {
        "index": idx,
        "team_pos": rec[0],
        "team_key": u16(rec, 1),
        "flags": flags,
        "flags_dec": {
            "in_use": bool(flags & 0x0100),
            "state": (flags >> 12) & 7,  # 1 pre-move, 2 on map, 3 destroyed
            "side": ("player" if (flags & 0xFF) == 0x10
                     else "enemy" if (flags & 0xFF) == 0x01 else "none"
                     if flags == 0 else "unknown"),
        },
        "type": u16(rec, 5),
        "ammo": list(rec[7:11]),
        "unk_0b": rec[0x0B:0x10].hex(),
        "stored_index": rec[0x10],
        "hp": u16(rec, 0x11),
        "battle_stat": u16(rec, 0x13),
        "unk_15": rec[0x15],
        "unk_16": rec[0x16],
        "counts": list(rec[0x17:0x1D]),
        "unk_1d": rec[0x1D],
        "turn_mark": rec[0x1E],
        "tail_b": rec[0x1F],
        "tail_w": u16(rec, 0x20),
    }


def parse_t140(rec: bytes, idx: int) -> dict:
    return {
        "index": idx,
        "unk_00": rec[0],
        "active": rec[1],
        "unk_02": u16(rec, 2),
        "unit_index": rec[4],
        "unk_05": rec[5],
        "unit_type": u16(rec, 6),
        "points": u32(rec, 8),
    }


def parse_slot(slot: bytes, num: int, base: int) -> dict:
    magic = slot[0:2]
    flag = slot[2]
    stored = u16(slot, CRC_OFF)
    calc = crc16_x25(slot[:CRC_OFF])
    checksum_ok = stored == calc
    valid = magic == b"WV" and flag == 0 and checksum_ok
    frames = u32(slot, 0x0A)
    minutes, hours = frames // 4500, frames // 4500 // 60
    diff = slot[0x16BB + 0x44]
    out = {
        "slot": num,
        "offset": f"0x{base:04x}",
        "magic": magic.decode("ascii", "replace"),
        "valid_flag": flag,
        "turn": u8(slot, 3),
        "area": u8(slot, 4),
        "area_name": AREA_NAMES.get(u8(slot, 4), "unknown"),
        "option_flags": u8(slot, 5),
        "map_view": list(slot[6:10]),
        "play_time_frames": frames,
        "play_time": f"{hours}h{minutes % 60:02d}m",
        "supply_points": u32(slot, 0x0E),
        "stage_counter_a": u32(slot, 0x12),
        "stage_counter_b": u32(slot, 0x16),
        "stage_counter_c": u32(slot, 0x1A),
        "units": [parse_unit(slot[UNIT_OFF + i * UNIT_SIZE:
                                  UNIT_OFF + (i + 1) * UNIT_SIZE], i)
                  for i in range(UNIT_COUNT)],
        "t140": [parse_t140(slot[T140_OFF + i * T140_SIZE:
                                 T140_OFF + (i + 1) * T140_SIZE], i)
                 for i in range(T140_COUNT)],
        "block_13f6": slot[0x13F6:0x1408].hex(),
        "byte_1408": slot[0x1408],
        "byte_1409": slot[0x1409],
        "block_140a": slot[0x140A:0x15B9].hex(),
        "block_15b9": slot[0x15B9:0x15CD].hex(),
        "unused_15cd_zero": all(b == 0 for b in slot[0x15CD:0x15E1]),
        "block_15e1": slot[0x15E1:0x1609].hex(),
        "block_1609": slot[0x1609:0x1629].hex(),
        "unused_1629_zero": all(b == 0 for b in slot[0x1629:0x1635]),
        "block_1635": slot[0x1635:0x16B5].hex(),
        "byte_16b5": slot[0x16B5],
        "byte_16b6": slot[0x16B6],
        "word_16b7": u16(slot, 0x16B7),
        "byte_16b9": slot[0x16B9],
        "byte_16ba": slot[0x16BA],
        "block_16bb": slot[0x16BB:0x171F].hex(),
        "difficulty": diff,
        "difficulty_name": DIFFICULTY.get(diff, "unknown"),
        "flags_171f": list(slot[0x171F:0x175F]),
        "cells_5x3": [[{"id": slot[o], "unk": u16(slot, o + 1)}
                       for c in range(3)
                       for o in [0x175F + r * 9 + c * 3]] for r in range(5)],
        "block_178c": slot[0x178C:0x1795].hex(),
        "selected_unit": slot[0x1795],
        "word_1796": u16(slot, 0x1796),
        "block_1798": slot[0x1798:0x17D8].hex(),
        "clear_flag": slot[0x17D8],
        "byte_17d9": slot[0x17D9],
        "block_17da": slot[0x17DA:0x17DF].hex(),
        "byte_17df": slot[0x17DF],
        "byte_17e0": slot[0x17E0],
        "stage_counter_d": u32(slot, 0x17E1),
        "unused_17e5_zero": all(b == 0 for b in slot[0x17E5:0x1AA2]),
        "crc_stored": f"0x{stored:04x}",
        "crc_computed": f"0x{calc:04x}",
        "checksum_ok": checksum_ok,
        "valid": valid,
    }
    return out


def parse_file(path: str) -> dict:
    data = open(path, "rb").read()
    if len(data) == SLOT_SIZE:
        return {"file": path, "size": len(data),
                "slots": [parse_slot(data, 1, 0)]}
    if len(data) != 0x8000:
        return {"file": path, "size": len(data),
                "error": f"expected 32768-byte SRAM or {SLOT_SIZE}-byte slot"}
    return {
        "file": path,
        "size": len(data),
        "work_area": "0x0000-0x2FFF live state (not a save)",
        "slots": [parse_slot(data[SLOT_BASE + n * SLOT_SIZE:
                                  SLOT_BASE + (n + 1) * SLOT_SIZE], n + 1,
                             SLOT_BASE + n * SLOT_SIZE)
                  for n in range(SLOT_COUNT)],
        "tail_7fec_zero": all(b == 0 for b in data[0x7FEC:0x8000]),
    }


def fix_crcs(data: bytearray) -> list:
    fixed = []
    blobs = ([(0, data)] if len(data) == SLOT_SIZE
             else [(SLOT_BASE + n * SLOT_SIZE, data) for n in range(SLOT_COUNT)]
             if len(data) == 0x8000 else [])
    for base, buf in blobs:
        slot = bytes(buf[base:base + SLOT_SIZE])
        if slot[0:2] == b"WV":
            struct.pack_into("<H", buf, base + CRC_OFF,
                             crc16_x25(slot[:CRC_OFF]))
            fixed.append(base)
    return fixed


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = bytearray(open(argv[2], "rb").read())
        fixed = fix_crcs(data)
        if not fixed and len(data) not in (SLOT_SIZE, 0x8000):
            print("error: expected 32768-byte SRAM or "
                  f"{SLOT_SIZE}-byte slot", file=sys.stderr)
            return 1
        open(argv[3], "wb").write(data)
        print(f"fixed {len(fixed)} slot(s) -> {argv[3]}")
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().splitlines()[0])
        print("Usage: python3 parse_save.py <save file> [more files] | "
              "--fix <in> <out>")
        return 1
    results = [parse_file(p) for p in argv[1:]]
    print(json.dumps(results if len(results) > 1 else results[0], indent=2))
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
