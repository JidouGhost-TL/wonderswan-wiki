#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Tetris, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Tetris save parser.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

Parses the 128-byte cart EEPROM image (.eeprom). The console internal
EEPROM (.ieep, 2048 bytes) is never used by this game; if given one it is
reported as unused. Prints one JSON object per file with all decoded fields,
checksum status and validity.
"""
import json
import struct
import sys

SIZE = 128
DATA_WORDS = 57
# XOR of the 8 u16 words of ROM text "Vanguard" (UTF-16LE) at 5000:0d62.
KEY_XOR = 0x003C


def compute_check(data: bytes) -> int:
    x = KEY_XOR
    for i in range(0, DATA_WORDS * 2, 2):
        x ^= data[i] | (data[i + 1] << 8)
    return x & 0xFFFF


def on_off(v: int) -> str:
    return "ON" if v == 0 else ("OFF" if v == 1 else f"INVALID({v})")


def parse(data: bytes, name: str) -> dict:
    if len(data) != SIZE:
        return {"file": name, "valid": False,
                "error": f"expected {SIZE}-byte cart EEPROM image, got {len(data)} bytes"}
    opt = data[0:6]
    out = {
        "file": name,
        "options": {
            "ghost_piece": {"raw": opt[0], "value": on_off(opt[0])},
            "hold": {"raw": opt[1], "value": on_off(opt[1])},
            "next_piece": {"raw": opt[2],
                           "value": "OFF" if opt[2] == 0 else
                           (str(opt[2]) if 1 <= opt[2] <= 3 else f"INVALID({opt[2]})")},
            "option_cursor": {"raw": opt[3], "value": opt[3]},
            "bgm": {"raw": opt[4], "value": on_off(opt[4])},
            "se": {"raw": opt[5], "value": on_off(opt[5])},
        },
        "rankings": {"marathon": [], "lines40": [], "min3": []},
    }
    for place in range(3):
        o = 0x06 + 14 * place
        score, = struct.unpack_from("<I", data, o + 4)
        lines, = struct.unpack_from("<H", data, o + 12)
        out["rankings"]["marathon"].append({
            "place": place + 1,
            "name": list(data[o:o + 3]),
            "score": score,
            "time": {"h": data[o + 8], "m": data[o + 9], "s": data[o + 10]},
            "lines": lines,
        })
    for place in range(3):
        o = 0x30 + 12 * place
        score, = struct.unpack_from("<I", data, o + 4)
        out["rankings"]["lines40"].append({
            "place": place + 1,
            "name": list(data[o:o + 3]),
            "score": score,
            "time": {"h": data[o + 8], "m": data[o + 9], "s": data[o + 10]},
        })
    for place in range(3):
        o = 0x54 + 10 * place
        score, = struct.unpack_from("<I", data, o + 4)
        lines, = struct.unpack_from("<H", data, o + 8)
        out["rankings"]["min3"].append({
            "place": place + 1,
            "name": list(data[o:o + 3]),
            "score": score,
            "lines": lines,
        })
    stored, = struct.unpack_from("<H", data, 0x74)
    computed = compute_check(data)
    skip, = struct.unpack_from("<H", data, 0x72)
    tail = data[0x76:0x80]
    out["checksum"] = {"stored": f"{stored:04x}", "computed": f"{computed:04x}",
                       "ok": stored == computed}
    out["skipped_word_0x39"] = f"{skip:04x}"
    out["unused_tail_zero"] = all(b == 0 for b in tail)
    out["valid"] = stored == computed
    return out


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = bytearray(open(argv[2], "rb").read())
        if len(data) != SIZE:
            sys.exit(f"error: {argv[2]} is {len(data)} bytes, need {SIZE}")
        data[0x74], data[0x75] = compute_check(bytes(data)) & 0xFF, compute_check(bytes(data)) >> 8
        open(argv[3], "wb").write(bytes(data))
        print(json.dumps({"fixed": argv[3], "checksum": f"{data[0x74] | (data[0x75] << 8):04x}"}))
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.exit("usage: python3 parse_save.py <save file> [more files]  |  --fix <in> <out>")
    for f in files:
        raw = open(f, "rb").read()
        if len(raw) == 2048:
            print(json.dumps({"file": f, "valid": True,
                              "note": "console internal EEPROM: never written by this game "
                                      "(byte-identical in every save; only the 128-byte cart "
                                      "EEPROM image holds save data)"}))
            continue
        print(json.dumps(parse(raw, f)))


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


if __name__:  # limitations: letter codes are printed raw; the code->glyph
    main(sys.argv)  # alphabet was not recovered (see the save map page on the wiki).
