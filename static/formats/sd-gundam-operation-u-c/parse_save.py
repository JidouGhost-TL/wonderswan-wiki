#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of SD Gundam - Operation U.C., from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode SD Gundam - Operation U.C. save images.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw image(s) to JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s), copy in->out

A 32768-byte file is cartridge SRAM (the game's only save medium); a
2048-byte file is the console internal EEPROM, which this game never uses.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

RES_BASES = (0x1010, 0x1031, 0x1052)
RES_LEN = 0x21
RES_MAGIC = b"SD_GUNDAM_UC G0 "
SYS_BASES = (0x1400, 0x1436, 0x146C)
SYS_LEN = 0x36
SYS_MAGIC = b"SD_GUNDAM_UC SYS"

# Story ids written by the menu (3000:126e-19ea) paired with their suits.
SCENARIO_NAMES = {0: "Mobile Suit Gundam", 1: "Zeta Gundam"}
SUIT_NAMES = {0: "Gundam", 9: "Zeta Gundam"}


def sum16_words(buf):
    """Record checksum: sum mod 0x10000 of u16le words at +0x02..end (2000:1cb6)."""
    total = 0
    for off in range(2, len(buf) - 1, 2):
        total = (total + struct.unpack_from("<H", buf, off)[0]) & 0xFFFF
    return total


def decode_copy(data, base, length, magic):
    rec = bytes(data[base:base + length])
    stored = struct.unpack_from("<H", rec, 0)[0]
    magic_ok = rec[2:18] == magic
    computed = sum16_words(rec)
    return {
        "offset": base,
        "stored_checksum": stored,
        "computed_checksum": computed,
        "checksum_ok": stored == computed,
        "magic": rec[2:18].decode("ascii", "replace"),
        "magic_ok": magic_ok,
        "payload": rec[18:length - (1 if length & 1 else 0)],
    }


def decode_resume_payload(payload):
    scen = payload[0]
    suit = struct.unpack_from("<H", payload, 7)[0]
    return {
        "scenario": scen,
        "scenario_name": SCENARIO_NAMES.get(scen, "story %d" % scen),
        "chapter": payload[1],
        "step": payload[2],
        "lives": payload[3],
        "unused1": list(payload[4:7]),
        "suit": suit,
        "suit_name": SUIT_NAMES.get(suit, "suit %d" % suit),
        "unused2": list(payload[9:14]),
    }


def decode_system_payload(payload):
    completion = list(struct.unpack("<8H", payload[0:16]))
    return {
        "completion_flags": completion,
        "completion_set_bits": [i for i, w in enumerate(completion)
                                for b in range(16) if w & (1 << b)
                                for i in [i * 16 + b]],
        "unlocks": list(payload[16:20]),
        "block_b": list(payload[20:36]),
    }


def vote_record(copies, decode_payload):
    """2-of-3 vote like the loader (2000:1ac7): copies that pass magic and
    checksum; valid when >=2 pass and agree on payload. Returns (valid, best)."""
    ok = [c for c in copies if c["checksum_ok"] and c["magic_ok"]]
    if len(ok) < 2:
        return False, None
    if ok[0]["payload"] == ok[1]["payload"]:
        return True, ok[0]
    if len(ok) > 2 and ok[1]["payload"] == ok[2]["payload"]:
        return True, ok[1]  # copy 1 repaired from 2/3, as the game does in RAM
    return False, None


def decode_sram(data, name):
    res = [decode_copy(data, b, RES_LEN, RES_MAGIC) for b in RES_BASES]
    sy = [decode_copy(data, b, SYS_LEN, SYS_MAGIC) for b in SYS_BASES]
    for c in res:
        c["fields"] = decode_resume_payload(c["payload"])
        del c["payload"]
    for c in sy:
        c["fields"] = decode_system_payload(c["payload"])
        del c["payload"]
    res_valid, res_best = vote_record(
        [decode_copy(data, b, RES_LEN, RES_MAGIC) for b in RES_BASES],
        decode_resume_payload)
    sys_valid, sys_best = vote_record(
        [decode_copy(data, b, SYS_LEN, SYS_MAGIC) for b in SYS_BASES],
        decode_system_payload)
    return {
        "file": name,
        "medium": "cartridge SRAM",
        "size": len(data),
        "resume": {
            "copies": res,
            "valid": res_valid,
            "fields": decode_resume_payload(res_best["payload"]) if res_best else None,
        },
        "system": {
            "copies": sy,
            "valid": sys_valid,
            "fields": decode_system_payload(sys_best["payload"]) if sys_best else None,
        },
        "g1_reserved_zero": all(b == 0 for b in data[0x1200:0x1263]),
        "valid": res_valid or sys_valid,
    }


def decode_file(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) == 2048:
        return {"file": path, "medium": "internal EEPROM", "size": 2048,
                "used_by_game": False, "valid": False,
                "note": "this game never reads or writes internal EEPROM"}
    if len(data) != 32768:
        return {"file": path, "error": "unexpected size %d" % len(data),
                "valid": False}
    return decode_sram(data, path)


def fix_checksums(data):
    out = bytearray(data)
    for base, length in [(b, RES_LEN) for b in RES_BASES] + \
                        [(b, SYS_LEN) for b in SYS_BASES]:
        s = sum16_words(bytes(out[base:base + length]))
        struct.pack_into("<H", out, base, s)
    return bytes(out)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = f.read()
        if len(data) != 32768:
            print("error: --fix needs a 32768-byte SRAM image", file=sys.stderr)
            return 2
        with open(argv[3], "wb") as f:
            f.write(fix_checksums(data))
        print(json.dumps(decode_sram(fix_checksums(data), argv[3]), indent=2))
        return 0
    if len(argv) < 2 or argv[1].startswith("--"):
        print(__doc__.strip().splitlines()[0], file=sys.stderr)
        print("usage: parse_save.py <save file> [more files] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    results = [decode_file(p) for p in argv[1:]]
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2))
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
