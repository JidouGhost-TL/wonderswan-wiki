#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Hataraku Chocobo, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Hataraku Chocobo (WonderSwan, Japan) SRAM save images.

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)

A raw save image is the 32 KiB cartridge SRAM. The save itself is two
redundant 1 KiB slots at 0x7700 and 0x7B00 (see save.h). A bare 1024-byte
file is also accepted and decoded as a single slot. Standard library only.
"""
import json
import struct
import sys

SLOT_LEN = 1024
SLOT0_OFF = 0x7700
SLOT1_OFF = 0x7B00
LIVE_OFF = 0x0210
MAGIC = 0x4B


def checksum_ok(slot: bytes) -> bool:
    return sum(slot[:0x3FF]) & 0xFF == slot[0x3FF]


def fix_slot(slot: bytearray) -> None:
    slot[0x3FF] = sum(slot[:0x3FF]) & 0xFF


def decode_record(buf: bytes):
    return {
        "active": buf[3:5] == b"\x00\x00",
        "raw": buf.hex(),
    }


def decode_ident(buf: bytes):
    empty = buf == b"\xff\xff"
    return {
        "empty": empty,
        "hi": buf[0],
        "id": None if empty else buf[1],
        "raw": buf.hex(),
    }


def decode_slot(buf: bytes, base: int):
    magic_ok = buf[0x3FE] == MAGIC
    ck = checksum_ok(buf)
    t1 = [decode_record(buf[0x0C0 + i * 8:0x0C0 + i * 8 + 8]) for i in range(9)]
    t2 = [decode_record(buf[0x35C + i * 8:0x35C + i * 8 + 8]) for i in range(9)]
    return {
        "offset": "0x%04x" % base,
        "magic_ok": magic_ok,
        "checksum_ok": ck,
        "checksum_stored": "0x%02x" % buf[0x3FF],
        "checksum_computed": "0x%02x" % (sum(buf[:0x3FF]) & 0xFF),
        "format_mark": buf[0x000],
        "counter_a": None if buf[0x008] == 0xFF else buf[0x008],
        "flag_b": None if buf[0x010] == 0xFF else buf[0x010],
        "flag_ranch": None if buf[0x05C] == 0xFF else buf[0x05C],
        "counter_ranch_1": None if buf[0x062] == 0xFF else buf[0x062],
        "counter_ranch_2": None if buf[0x068] == 0xFF else buf[0x068],
        "triple_a": None if buf[0x0A8] == 0xFF else list(buf[0x0A8:0x0AB]),
        "triple_b": None if buf[0x344] == 0xFF else list(buf[0x344:0x347]),
        "campaign_started": buf[0x339],
        "table1_active": sum(1 for r in t1 if r["active"]),
        "table1": t1,
        "table2_active": sum(1 for r in t2 if r["active"]),
        "table2": t2,
        "id_list": [decode_ident(buf[0x3A4 + i * 2:0x3A4 + i * 2 + 2])
                    for i in range(6)],
        "list_trailer": None if buf[0x3B0] == 0xFF else list(buf[0x3B0:0x3B2]),
        "flag_block": buf[0x308:0x324].hex(),
        "generation": ("empty" if not magic_ok
                       else "ranch" if buf[0x05C] != 0xFF
                       else "early" if buf[0x344] != 0xFF
                       else "erased"),
    }


def decode_image(data: bytes, name: str):
    out = {"file": name, "size": len(data)}
    if len(data) == SLOT_LEN:
        slots = [(0, bytes(data))]
    elif len(data) >= SLOT1_OFF + SLOT_LEN:
        slots = [(SLOT0_OFF, data[SLOT0_OFF:SLOT0_OFF + SLOT_LEN]),
                 (SLOT1_OFF, data[SLOT1_OFF:SLOT1_OFF + SLOT_LEN])]
        live = data[LIVE_OFF:LIVE_OFF + SLOT_LEN]
        out["live"] = {
            "offset": "0x%04x" % LIVE_OFF,
            "magic": "0x%02x" % live[0x3FE],
            "checksum_byte": "0x%02x" % live[0x3FF],
            "matches_slot0_data": live[:0x3FE] == slots[0][1][:0x3FE],
        }
    else:
        out["error"] = "unsupported size %d" % len(data)
        out["valid"] = False
        return out
    out["slots"] = [decode_slot(bytes(b), base) for base, b in slots]
    if len(out["slots"]) == 2:
        out["slots_identical"] = slots[0][1] == slots[1][1]
    out["valid"] = any(s["magic_ok"] and s["checksum_ok"]
                       for s in out["slots"])
    return out


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = bytearray(open(argv[2], "rb").read())
        fixed = []
        if len(data) == SLOT_LEN:
            fix_slot(data)
            fixed = ["slot@0x0000"]
        elif len(data) >= SLOT1_OFF + SLOT_LEN:
            for base in (SLOT0_OFF, SLOT1_OFF):
                view = bytearray(data[base:base + SLOT_LEN])
                fix_slot(view)
                data[base:base + SLOT_LEN] = view
                fixed.append("slot@0x%04x" % base)
        else:
            sys.exit("unsupported size %d" % len(data))
        open(argv[3], "wb").write(bytes(data))
        print(json.dumps({"fixed": fixed, "out": argv[3]}, indent=2))
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.exit(__doc__.strip().splitlines()[0]
                 + "\nsee parse_save.py --help in source")
    results = []
    for path in files:
        with open(path, "rb") as f:
            results.append(decode_image(f.read(), path))
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2))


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
