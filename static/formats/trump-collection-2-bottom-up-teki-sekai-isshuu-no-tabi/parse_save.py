#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Trump Collection 2: Bottom-Up Teki Sekai Isshuu no Tabi, from the JidouGhost-TL ghidra-wonderswan research wiki.

"""Decode the internal-EEPROM save of Trump Collection 2 (WonderSwan).

The console's 128-byte internal EEPROM holds a shared 7-slot library:
bytes 0x00-0x06 are one age byte per slot (0 = most recently written),
bytes 0x0c-0x5f are 7 slots of 12 bytes (2-byte owner key + 10 data bytes).
This game looks for the slot whose key is 0x0017 and accepts it when the
first data byte (game marker) is 2. There is no checksum.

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

SIZE = 128
GAME_KEY = 0x0017
GAME_MARKER = 2

# EXP target per level (ROM table at 8000:1a69, 61 u16le entries, level 0-60).
NEXT_TABLE = [
    150, 200, 250, 310, 380, 460, 550, 650, 760, 880, 1030, 1180, 1350,
    1520, 1710, 1910, 2120, 2340, 2570, 2810, 3060, 3330, 3600, 3910,
    4240, 4570, 4920, 5280, 5650, 6040, 6430, 6840, 7260, 7690, 8140,
    8590, 9060, 9580, 10110, 10660, 11220, 11790, 12380, 12970, 13590,
    14210, 14850, 15500, 16160, 16830, 17510, 18200, 18900, 19610, 20330,
    21060, 21800, 22550, 23310, 24080, 50000,
]

COUNTRIES = ["Japan"]  # index 0; further names unknown (0-10, shown as +1)


def decode_rules(b):
    jokers = b & 0x03
    return {
        "raw": b,
        "jokers": jokers,                      # JOKER使用: 0/1/2
        "forced_take": "none" if b & 0x04 else "yes",   # JOKER強制どり なし/あり
        "joker_alone": False if b & 0x08 else True,     # JOKERだけで場に置ける NO/YES
        "wrap_ak": False if b & 0x10 else True,         # A~Kに続く NO/YES
        "input_style": 1 if b & 0x20 else 0,   # bit5: 4-choice input scheme
        "bit6": bool(b & 0x40),
        "bit7": bool(b & 0x80),
    }


def parse(buf, name=""):
    if len(buf) != SIZE:
        return {"file": name, "size": len(buf),
                "error": "expected %d bytes" % SIZE,
                "valid": False, "checksum_ok": None}
    ages = list(buf[0x00:0x07])
    slots = []
    mine = None
    for n in range(1, 8):
        off = 0x0c * n  # 12*n
        key = struct.unpack("<H", buf[off:off + 2])[0]
        data = bytes(buf[off + 2:off + 12])
        slot = {"slot": n, "offset": off, "key": key,
                "key_hex": "0x%04x" % key, "data_hex": data.hex()}
        slots.append(slot)
        if key == GAME_KEY and mine is None:
            mine = (n, off, data)
    out = {"file": name, "size": SIZE, "checksum": "none",
           "checksum_ok": None, "slot_ages": ages, "slots": slots}
    if mine is None:
        out["valid"] = False
        out["record"] = None
        out["note"] = "no slot with key 0x0017: loader reports no save"
        return out
    n, off, data = mine
    marker = data[0]
    rules = decode_rules(data[1])
    country = data[2]
    exp = struct.unpack("<I", data[3:7])[0]
    level = data[7]
    unused = bytes(data[8:10])
    out["record"] = {
        "slot": n,
        "offset": off,
        "marker": marker,
        "rules": rules,
        "country": country,
        "country_name": COUNTRIES[country] if country < len(COUNTRIES) else None,
        "exp": exp,
        "level": level,
        "next_exp": NEXT_TABLE[level] if level < len(NEXT_TABLE) else None,
        "unused_hex": unused.hex(),
    }
    out["valid"] = (marker == GAME_MARKER)
    if not out["valid"]:
        out["note"] = "marker is %d, want 2: loader treats this as another game's save" % marker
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
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return 0 if files else 1
    results = []
    for f in files:
        try:
            buf = open(f, "rb").read()
        except OSError as e:
            results.append({"file": f, "error": str(e), "valid": False,
                            "checksum_ok": None})
            continue
        results.append(parse(buf, f))
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2,
                     ensure_ascii=False))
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
