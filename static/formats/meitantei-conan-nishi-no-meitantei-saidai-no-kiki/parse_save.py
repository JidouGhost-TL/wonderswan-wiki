#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Meitantei Conan - Nishi no Meitantei Saidai no Kiki,
# from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Meitantei Conan (WonderSwan) SRAM saves to JSON.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

There is no checksum. --fix does nothing to the save data: it copies all
bytes unchanged, including invalid markers or inconsistent backup records.
Decode the file without --fix to inspect its validity. No repair is performed.

Standard library only, Python 3.11+.
"""
import json, struct, sys

MAGIC = b"WONDERSWANCONAN2"
SIZE = 0x8000
BLOOD = {0x00AD: "A", 0x00AE: "B", 0x00BB: "O", 0x00E0: "AB"}
GENDER = {0x00DD: "male", 0x00DE: "female"}
RANK_LETTER = {4: "A", 3: "B", 2: "C", 1: "D", 0: "E", 0xFF: None}

def words(buf, off, n):
    return list(struct.unpack_from("<%dH" % n, buf, off))

def chars(vals):
    return [("U+%04X" % v) if v != 0xFFFF else None for v in vals]

def two_digit(pair):
    a, b = pair
    if a == 0xFFFF and b == 0xFFFF: return None
    if b == 0xFFFF: return a
    return a * 10 + b

def record(buf, off):
    w = words(buf, off, 70)
    g = w[16]
    return {
        "header": "0x%04X" % w[0],
        "family_name": chars(w[1:6]),
        "given_name": chars(w[6:11]),
        "birth_day": two_digit(w[11:13]),
        "birth_month": two_digit(w[13:15]),
        "blood_type": BLOOD.get(w[15], "U+%04X" % w[15]),
        "gender": GENDER.get(g & 0x7FFF, "U+%04X" % (g & 0x7FFF)),
        "registered_flag": bool(g & 0x8000) if g != 0xFFFF else False,
        "phone": chars(w[17:30]),
        "memo": [chars(w[30 + i * 8:38 + i * 8]) for i in range(5)],
    }

def parse(path):
    with open(path, "rb") as f: buf = f.read()
    if len(buf) < SIZE:
        return {"file": path, "error": "short file (%d bytes)" % len(buf)}
    magic_ok = buf[0x63E0:0x63F0] == MAGIC
    prof_hdr = struct.unpack_from("<H", buf, 0x2AF0)[0]
    boot_ok = prof_hdr != 0xFFFF   # boot check 2000:032a tests != FFFF only
    susp = buf[0x63F0:0x6400] == MAGIC
    return {
        "file": path,
        "checksum_ok": True,   # no checksum in this format; nothing to fail
        "valid": bool(magic_ok and boot_ok),
        "magic_ok": bool(magic_ok),
        "profile_registered": bool(prof_hdr == 0xFFFE),
        "suspended": bool(susp),
        "profile": record(buf, 0x2AF0),
        "friends": [record(buf, 0x2000 + i * 0x8C) for i in range(20)],
        "cast": [{"slot": i, "header": "0x%04X" % struct.unpack_from("<H", buf, 0x0E00 + i * 0x8C)[0],
                  "record": record(buf, 0x0E00 + i * 0x8C)} for i in range(32)],
        "chapter_rank": [RANK_LETTER.get(b, "?%02X" % b) for b in buf[0x6389:0x638E]],
        "progress": struct.unpack_from("<H", buf, 0x638E)[0],
        "case_rank": [{"case": i, "rank": RANK_LETTER.get(b, "?%02X" % b)} for i, b in enumerate(buf[0x6390:0x63AD])],
        "pictures_unlocked": [i for i, b in enumerate(buf[0x63B0:0x63D5]) if b],
        "board": [None if b == 0xFF else b for b in buf[0x6400:0x642A]],
    }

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
    if not files:
        sys.exit("usage: parse_save.py <save file> [more files] [--fix <in> <out>]")
    print(json.dumps([parse(p) for p in files], indent=1))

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
