#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of XI Little, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for XI Little cartridge-SRAM save data.

Usage:
  python3 parse_save.py <save file> [more files]   decode each file to JSON
  python3 parse_save.py --fix <in> <out>             copy <in> to <out> with
                                                    both checksums rewritten

Accepts a full 32 KiB SRAM image (save blocks at 0x3550 and 0x3a88) or a raw
0x538-byte save block. Standard library only.
"""
import json
import struct
import sys

SIG = b"WonderSwan Xi "
BLOCK = 0x538
MAIN_OFF = 0x3550
BACK_OFF = 0x3A88


def decode_name(b):
    out = ""
    for x in b:
        if x == 0:
            out += " "
        elif 1 <= x <= 26:
            out += chr(ord("A") + x - 1)
        else:
            out += "<%d>" % x
    return out


def checksum_ok(block):
    stored, = struct.unpack_from("<H", block, 0x0E)
    calc = sum(block[0x10:0x538]) & 0xFFFF
    return stored, calc, stored == calc


def parse_block(block, base):
    stored, calc, ok = checksum_ok(block)
    sig_ok = bytes(block[0:14]) == SIG
    off = 0x10
    endless = []
    for _ in range(8):
        score, = struct.unpack_from("<I", block, off)
        name = decode_name(block[off + 4:off + 8])
        grades = list(block[off + 8:off + 11])
        endless.append({"score": score, "name": name, "grades": grades,
                        "pad": block[off + 11]})
        off += 12
    timelimit = []
    for _ in range(8):
        score, = struct.unpack_from("<I", block, off)
        name = decode_name(block[off + 4:off + 8])
        timelimit.append({"score": score, "name": name})
        off += 8
    stat1 = []
    for _ in range(3):
        val, = struct.unpack_from("<H", block, off)
        stat1.append({"stored_value": val, "game_value": (val + 1) & 0xFFFF,
                      "pad": list(block[off + 2:off + 4]),
                      "name": decode_name(block[off + 4:off + 8])})
        off += 8
    stat2 = []
    for _ in range(3):
        val, = struct.unpack_from("<I", block, off)
        stat2.append({"value": val,
                      "name": decode_name(block[off + 4:off + 8])})
        off += 8
    s3val, = struct.unpack_from("<H", block, off)
    stat3 = {"value": s3val, "pad": list(block[off + 2:off + 4]),
             "name": decode_name(block[off + 4:off + 8])}
    off += 8
    pa = bytes(block[off:off + 100])
    off += 100
    pb = bytes(block[off:off + 1000])
    off += 1000
    return {
        "base": "0x%04x" % base,
        "signature": bytes(block[0:14]).decode("ascii", "replace"),
        "signature_valid": sig_ok,
        "checksum_stored": "0x%04x" % stored,
        "checksum_computed": "0x%04x" % calc,
        "checksum_ok": ok,
        "endless_ranking": endless,
        "time_limited_ranking": timelimit,
        "stat1_top3": stat1,
        "stat2_top3": stat2,
        "stat3_best": stat3,
        "puzzle_a": {"unplayed_ff": sum(1 for x in pa if x == 0xFF),
                     "bit7_set": sum(1 for x in pa if x & 0x80),
                     "non_ff_values": sorted(set(x for x in pa if x != 0xFF))},
        "puzzle_b": {"unplayed_ff": sum(1 for x in pb if x == 0xFF),
                     "bit7_set": sum(1 for x in pb if x & 0x80),
                     "bit6_set": sum(1 for x in pb if x & 0x40),
                     "non_ff_values": sorted(set(x for x in pb if x != 0xFF))},
        "start_level": block[off],
        "unlocked_level": block[off + 1],
        "option": block[off + 2],
        "pad": block[off + 3],
    }


def parse_image(data):
    if len(data) == BLOCK:
        return {"main": parse_block(data, 0)}
    if len(data) < BACK_OFF + BLOCK:
        raise ValueError("file too small (%d bytes)" % len(data))
    main = parse_block(data[MAIN_OFF:MAIN_OFF + BLOCK], MAIN_OFF)
    back = parse_block(data[BACK_OFF:BACK_OFF + BLOCK], BACK_OFF)
    main["backup_identical"] = (data[MAIN_OFF:MAIN_OFF + BLOCK]
                                == data[BACK_OFF:BACK_OFF + BLOCK])
    return {"main": main, "backup": back}


def fix_image(data):
    data = bytearray(data)
    if len(data) == BLOCK:
        offs = [0]
    else:
        if len(data) < BACK_OFF + BLOCK:
            raise ValueError("file too small (%d bytes)" % len(data))
        offs = [MAIN_OFF, BACK_OFF]
    for base in offs:
        calc = sum(data[base + 0x10:base + 0x538]) & 0xFFFF
        struct.pack_into("<H", data, base + 0x0E, calc)
    return bytes(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = f.read()
        with open(argv[3], "wb") as f:
            f.write(fix_image(data))
        print("wrote %s with rewritten checksum(s)" % argv[3])
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().splitlines()[0])
        print("usage: parse_save.py [--fix <in> <out>] <save file> [...]")
        return 2
    out = {}
    for path in argv[1:]:
        with open(path, "rb") as f:
            data = f.read()
        try:
            out[path] = parse_image(data)
        except ValueError as e:
            out[path] = {"error": str(e)}
    print(json.dumps(out, indent=2))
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
