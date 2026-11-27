#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Shanghai Pocket, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Shanghai Pocket save parser.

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

OFF = 0x7E00
SIZE = 0x120
SIG = b"MS\x01\x03"
MODES = ("SHANGHAI", "CHALLENGE", "KONG KONG", "GOLD RUSH")
LEVELS = {0: "Easy", 1: "Normal", 2: "Hard"}


def load_block(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) == SIZE:
        return data, 0
    if len(data) >= OFF + SIZE:
        return data[OFF:OFF + SIZE], OFF
    raise ValueError(f"{path}: size {len(data)} is neither a block nor full SRAM")


def parse(path):
    blk, base = load_block(path)
    valid = blk[0:4] == SIG
    opts = []
    for m in range(4):
        rec = struct.unpack_from("<9H", blk, 4 + m * 0x12)
        t = rec[2]
        opts.append({
            "mode": MODES[m],
            "bgm": "OFF" if rec[0] else "ON",
            "bgm_raw": rec[0],
            "reserved": rec[1],
            "time_limit": None if t == 11 else t,
            "time_raw": t,
            "time_note": "no limit" if t == 11 else f"{t}:00",
            "level": LEVELS.get(rec[3], f"?({rec[3]})"),
            "level_raw": rec[3],
            "row_art": list(rec[4:9]),
        })
    out = {
        "file": path,
        "block_offset": base,
        "valid": valid,
        "checksum_ok": True,
        "protection": "none: 4-byte signature only, no checksum",
        "signature": blk[0:4].hex(),
        "options": opts,
        "shanghai_cleared_layouts": [i for i, b in enumerate(blk[0x4C:0x58]) if b],
        "shanghai_cleared_flags": list(blk[0x4C:0x58]),
        "challenge_stage": struct.unpack_from("<H", blk, 0x58)[0],
        "challenge_times_ticks": list(struct.unpack_from("<25I", blk, 0x5A)),
        "challenge_times_s": [round(v / 36, 2)
                              for v in struct.unpack_from("<25I", blk, 0x5A)],
        "challenge_undos": list(struct.unpack_from("<25H", blk, 0xBE)),
        "kongkong_top5": list(struct.unpack_from("<5I", blk, 0xF0)),
        "kongkong_counters": list(struct.unpack_from("<2H", blk, 0x104)),
        "goldrush_top5": list(struct.unpack_from("<5I", blk, 0x108)),
        "goldrush_counters": list(struct.unpack_from("<2H", blk, 0x11C)),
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
        print(__doc__.strip().splitlines()[0])
        print("usage: parse_save.py [--fix <in> <out>] <save file> [more files]")
        return 2
    docs = [parse(p) for p in argv[1:]]
    print(json.dumps(docs if len(docs) > 1 else docs[0], indent=2))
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
