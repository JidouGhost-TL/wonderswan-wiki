#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Battle Spirit: Digimon Frontier, from the
# JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Battle Spirit: Digimon Frontier cartridge-SRAM saves.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

There is no checksum. --fix does nothing to the save data: it copies all
bytes unchanged, including invalid markers or inconsistent backup records.
Decode the file without --fix to inspect its validity. No repair is performed.

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SAVE_OFF = 0x078
SAVE_LEN = 0xD0
MAGIC = b"DIMPS Ver0.72   "
MATCH_LABEL = {0: 90, 1: 120, 2: 180}
DIFF_LABEL = {0: "kantyan (easy)", 1: "futsuu (normal)", 2: "muzukashii (hard)"}


def decode(path):
    raw = open(path, "rb").read()
    if len(raw) < SAVE_OFF + SAVE_LEN:
        raise SystemExit(f"{path}: too short ({len(raw)} bytes)")
    blk = raw[SAVE_OFF:SAVE_OFF + SAVE_LEN]
    magic_ok = blk[0:8] == MAGIC[0:8]
    u16 = lambda o: struct.unpack_from("<H", blk, o)[0]
    u8 = lambda o: blk[o]

    ranks = []
    for n in range(10):
        e = blk[0x14 + n * 8:0x14 + n * 8 + 8]
        name = bytes(b for b in e[2:5] if b)
        ranks.append({
            "flag": e[0], "kind": e[1],
            "name": name.decode("ascii", "replace"),
            "score": e[6] + e[7] * 256,
        })
    mt = u16(0xCA)
    df = u8(0xCC)
    out = {
        "file": path,
        "magic": blk[0:16].decode("ascii", "replace"),
        "magic_ok": magic_ok,
        "cleared_mask": u16(0x10),
        "flags_8a": u16(0x12),
        "ranking": ranks,
        "link_dex_count": u16(0x64),
        "link_dex": [{"id_hi": u16(0x66 + n * 4), "id_lo": u16(0x68 + n * 4)}
                     for n in range(10)],
        "char_records": [{"wins": u16(0x8E + n * 4), "matches": u16(0x90 + n * 4)}
                         for n in range(6)],
        "unknown_11e": blk[0xA6:0xB4].hex(),
        "link_data": [u16(0xAE), u16(0xB0)],
        "level_counters": [u16(0xB2 + n * 2) for n in range(11)],
        "wins": u16(0xC8),
        "match_time": {"raw": mt, "seconds": MATCH_LABEL.get(mt)},
        "difficulty": {"raw": df, "label": DIFF_LABEL.get(df)},
        "unknown_145": u8(0xCD),
        "unlock_flags": u16(0xCE),
        # No arithmetic checksum exists in this game; the 8-byte magic is the
        # only protection, so checksum_ok mirrors the magic check.
        "checksum_ok": magic_ok,
        "valid": magic_ok,
    }
    return out


def main(argv):
    if len(argv) > 1 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in> <out>", file=sys.stderr)
            return 2
        # No checksum exists: preserve markers, backups and all other bytes.
        with open(argv[2], "rb") as source:
            data = source.read()
        with open(argv[3], "wb") as target:
            target.write(data)
        print("No checksum; save data copied unchanged.")
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        raise SystemExit(__doc__.strip())
    results = [decode(p) for p in argv[1:]]
    print(json.dumps(results[0] if len(results) == 1 else results,
                     indent=2, ensure_ascii=False))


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
    main(sys.argv)
