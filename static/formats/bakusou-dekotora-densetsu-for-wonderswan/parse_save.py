#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Bakusou Dekotora Densetsu for WonderSwan, from the
# JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Bakusou Dekotora Densetsu (WonderSwan) cartridge SRAM saves.

Usage: python3 parse_save.py <save file> [more files] | --fix <in> <out>
"""
import json
import struct
import sys

SIG = b"DECOTORA"
BODY_OFF, BODY_LEN = 8, 0xA0
SUM_OFF = 0xA8
SIZE = 0xAA  # bytes used; rest of SRAM must be zero

TOWNS = {0: "Tokyo", 1: "Shizuoka"}
# Game charset is only partly mapped (ROM text is compressed):
# 0x42 = hiragana A, 0xa2 = katakana A (player name bytes 42 42 42 a2
# display as such on the daily report screen).
CHARSET = {0x42: "\u3042", 0xA2: "\u30a2"}


def decode_name(raw):
    return "".join(CHARSET.get(b, "<%02x>" % b) for b in raw)


def bcd(raw):
    return int("".join("%x" % b for b in reversed(raw)).lstrip("0") or "0", 10) \
        if all(((b >> 4) < 10 and (b & 15) < 10) for b in raw) else None


def bits_set(raw):
    return [i for i in range(len(raw) * 8) if raw[i // 8] >> (i % 8) & 1]


def checksum_ok(data):
    words = struct.unpack("<80H", data[BODY_OFF:BODY_OFF + BODY_LEN])
    return sum(words) & 0xFFFF == struct.unpack("<H", data[SUM_OFF:SUM_OFF + 2])[0]


def parse(path):
    data = open(path, "rb").read()
    if len(data) < SIZE:
        return {"file": path, "valid": False, "error": "short file"}
    sig_ok = data[0:8] == SIG
    csum = checksum_ok(data)
    tail_zero = all(b == 0 for b in data[SIZE:])
    body = data[BODY_OFF:BODY_OFF + BODY_LEN]
    o = lambda x: x - BODY_OFF  # body-relative index of save offset x
    out = {
        "file": path,
        "signature": data[0:8].decode("ascii", "replace"),
        "signature_ok": sig_ok,
        "checksum_ok": csum,
        "trailing_zero": tail_zero,
        "valid": bool(sig_ok and csum),
        "cargo_param": body[o(0x08)],
        "cargo_condition": body[o(0x09)],
        "current_town": body[o(0x0A)],
        "current_town_name": TOWNS.get(body[o(0x0A)], "unknown(%d)" % body[o(0x0A)]),
        "destination_town": body[o(0x0B)],
        "destination_town_name": TOWNS.get(body[o(0x0B)], "unknown(%d)" % body[o(0x0B)]),
        "route_length": body[o(0x0C)],
        "origin_town": body[o(0x0D)],
        "origin_town_name": TOWNS.get(body[o(0x0D)], "unknown(%d)" % body[o(0x0D)]),
        "job_cargo_kind": body[o(0x0E)],
        "route_leg": body[o(0x0F)],
        "reserved_10_nonzero": [x for x in body[o(0x10):o(0x25)] if x],
        "rival_index": body[o(0x25)],
        "item_flags_set": bits_set(body[o(0x26):o(0x48)]),
        "money_bcd_raw": body[o(0x48):o(0x4C)].hex(),
        "money_bp": bcd(body[o(0x48):o(0x4C)]),
        "reserved_4c": body[o(0x4C):o(0x4E)].hex(),
        "route_value": struct.unpack("<H", body[o(0x4E):o(0x50)])[0],
        "player_name_raw": body[o(0x50):o(0x54)].hex(),
        "player_name": decode_name(body[o(0x50):o(0x54)]),
        "truck_name_raw": body[o(0x54):o(0x5C)].hex(),
        "truck_name": decode_name(body[o(0x54):o(0x5C)]),
        "race_result": body[o(0x5C)],
        "autosave_off": bool(body[o(0x5D)] & 1),
        "job_scratch_nonzero": [x for x in body[o(0x5E):o(0x6E)] if x],
        "loaded_cargo": body[o(0x6E)],
        "unknown_70": body[o(0x70)],
        "unknown_7a": body[o(0x7A)],
        "cargo_choice": body[o(0x80)],
        "cargo_kind": body[o(0x82)],
        "progress_flags_set": bits_set(body[o(0x88):o(0xA8)]),
        "checksum_stored": "0x%04x" % struct.unpack("<H", data[SUM_OFF:SUM_OFF + 2])[0],
    }
    return out


def fix(src, dst):
    data = bytearray(open(src, "rb").read())
    if len(data) < SIZE or data[0:8] != SIG:
        sys.exit("fix: not a Dekotora save image")
    words = struct.unpack("<80H", bytes(data[BODY_OFF:BODY_OFF + BODY_LEN]))
    data[SUM_OFF:SUM_OFF + 2] = struct.pack("<H", sum(words) & 0xFFFF)
    open(dst, "wb").write(bytes(data))
    print("wrote %s checksum=0x%04x" % (dst, sum(words) & 0xFFFF))


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix(argv[2], argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files:
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    print(json.dumps([parse(f) for f in files], indent=2, ensure_ascii=False))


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
