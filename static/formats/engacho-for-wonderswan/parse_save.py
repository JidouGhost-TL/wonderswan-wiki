#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Engacho! for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode an Engacho! for WonderSwan cartridge-EEPROM save image.

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)

The game save is a 128-byte cart-EEPROM record (see save.h). Standard
library only, Python 3.11+.
"""
import json
import struct
import sys

SIZE = 128
MAGIC = b"NAC0YK"
# Sound-test tune names confirmed on screen; others are numbers only.
TUNES = {0: "タイトル", 3: "がくもん"}
COM_NAMES = {0: "ようちえん (weakest)", 4: "ちゅうがくせい (strongest, default)"}


def checksum(img: bytes) -> int:
    lo, hi = 0, 0
    for i in range(3, 63):
        lo = (lo + img[2 * i]) & 0xFF
        hi ^= img[2 * i + 1]
    return lo | (hi << 8)


def decode(path: str) -> dict:
    with open(path, "rb") as f:
        img = f.read()
    out = {"file": path, "size": len(img)}
    if len(img) != SIZE:
        out.update(valid=False, error=f"expected {SIZE} bytes, got {len(img)}")
        return out
    magic_ok = img[0:6] == MAGIC
    stored = struct.unpack_from("<H", img, 0x7E)[0]
    calc = checksum(img)
    checksum_ok = stored == calc
    ctrl = img[0x75]
    match = img[0x76]
    com = img[0x78]
    tune = img[0x79]
    records = list(img[0x0A:0x6E])
    cleared_stages = [i + 1 for i, v in enumerate(records) if v != 0xFF]
    out.update({
        "magic": img[0:6].decode("ascii", "replace"),
        "magic_ok": magic_ok,
        "puzzle_cleared": img[0x06],
        "hidden_mode_cleared": img[0x07],
        "vscom_cleared": img[0x08],
        "unknown_0x09": img[0x09],
        "puzzle_best_moves": records,
        "puzzle_stages_cleared": cleared_stages,
        "unknown_0x6E_7bytes": list(img[0x6E:0x75]),
        "control_style": {
            "value": ctrl,
            "meaning": "Xでいどう" if ctrl == 1 else (
                "Aでいどう" if ctrl == 0 else f"unknown({ctrl})"),
        },
        "match_length": {
            "value": match,
            "rounds": 2 * match + 1 if 0 <= match <= 9 else None,
            "meaning": f"best of {2 * match + 1}" if 0 <= match <= 9
            else f"unknown({match})",
        },
        "unknown_0x77": img[0x77],
        "com_level": {"value": com,
                      "meaning": COM_NAMES.get(com, f"unknown({com})")},
        "sound_test": {"value": tune,
                       "tune": TUNES.get(tune, f"tune {tune}")},
        "unknown_0x7A_4bytes": list(img[0x7A:0x7E]),
        "checksum_stored": f"0x{stored:04X}",
        "checksum_computed": f"0x{calc:04X}",
        "checksum_ok": checksum_ok,
        "valid": bool(magic_ok and checksum_ok),
    })
    return out


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            img = bytearray(f.read())
        if len(img) != SIZE:
            print(f"error: expected {SIZE} bytes, got {len(img)}",
                  file=sys.stderr)
            return 1
        struct.pack_into("<H", img, 0x7E, checksum(bytes(img)))
        with open(argv[3], "wb") as f:
            f.write(img)
        print(json.dumps({"fixed": argv[3],
                          "checksum": f"0x{img[0x7E] | (img[0x7F] << 8):04X}"},
                         indent=2, ensure_ascii=False))
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().splitlines()[1], file=sys.stderr)
        print(__doc__.strip().splitlines()[2], file=sys.stderr)
        return 2
    results = [decode(p) for p in argv[1:]]
    print(json.dumps(results[0] if len(results) == 1 else results,
                     indent=2, ensure_ascii=False))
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
