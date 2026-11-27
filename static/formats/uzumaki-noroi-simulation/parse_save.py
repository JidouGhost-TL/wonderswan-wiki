#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Uzumaki: Noroi Simulation, from the JidouGhost-TL ghidra-wonderswan research wiki.

"""Parse Uzumaki - Noroi Simulation save images.

Usage:
  python3 parse_save.py <save> [more ...]   pretty JSON per file
  python3 parse_save.py --fix <in> <out>     recompute checksums, write image

Accepts 2048-byte cart EEPROM images and 128-byte internal EEPROM images.
Stdlib only, Python 3.11+.
"""
import json
import struct
import sys

SIZE_CART = 2048
SIZE_IEEP = 128
FORMAT_MARK = 0x52F6
SLOT_LEN = 0xDA
SLOT_WORDS = SLOT_LEN // 2
SNAIL_LEN = 0x2E
SNAIL_WORDS = SNAIL_LEN // 2

LOCATIONS = {0: "Tonbo Pond", 8: "Kurouzu Hospital", 13: "Kurouzu Station"}


def sum16(block: bytes) -> int:
    words = struct.unpack("<%dH" % (len(block) // 2), block)
    return (sum(words) - words[1]) & 0xFFFF


def parse_slot(raw: bytes, index: int) -> dict:
    off = (index + 1) * 0x200
    blk = raw[off:off + SLOT_LEN]
    mark = blk[0:2]
    stored = struct.unpack_from("<H", blk, 2)[0]
    computed = sum16(blk)
    has_mark = mark == b"UZ"
    checksum_ok = has_mark and stored == computed
    scenario = blk[4]
    location = blk[5]
    loc_name = LOCATIONS.get(location, "unknown id %d" % location)
    items = [i for i in range(64) if blk[0x17 + i] != 0]
    look = {i: struct.unpack_from("<H", blk, 0x99 + i * 2)[0]
            for i in range(16)
            if struct.unpack_from("<H", blk, 0x99 + i * 2)[0] != 0}
    if has_mark and checksum_ok:
        label = "%d.Scenario %d" % (index + 1, scenario + 1)
    elif has_mark:
        label = "%d.corrupt save (bad checksum)" % (index + 1,)
    else:
        label = "%d.no data" % (index + 1,)
    return {
        "slot": index + 1,
        "offset": "0x%04X" % off,
        "mark": mark.decode("ascii", "replace"),
        "stored_checksum": "0x%04X" % stored,
        "computed_checksum": "0x%04X" % computed,
        "checksum_ok": checksum_ok,
        "valid": checksum_ok,
        "label": label,
        "scenario": scenario,
        "scenario_text": "Scenario %d" % (scenario + 1),
        "location": location,
        "location_text": loc_name,
        "lives": blk[8],
        "items_nonzero": items,
        "look_progress_nonzero": look,
    }


def parse_snail(raw: bytes) -> dict:
    blk = raw[4:4 + SNAIL_LEN]
    mark = blk[0:2]
    stored = struct.unpack_from("<H", blk, 2)[0]
    computed = sum16(blk)
    has_mark = mark == b"MY"
    return {
        "mark": mark.decode("ascii", "replace"),
        "stored_checksum": "0x%04X" % stored,
        "computed_checksum": "0x%04X" % computed,
        "checksum_ok": bool(has_mark and stored == computed),
        "present": bool(has_mark),
    }


def parse_cart(path: str, raw: bytes) -> dict:
    mark = struct.unpack_from("<H", raw, 0)[0]
    slots = [parse_slot(raw, i) for i in range(3)]
    return {
        "file": path,
        "medium": "cart EEPROM",
        "size": len(raw),
        "format_mark": "0x%04X" % mark,
        "format_mark_ok": mark == FORMAT_MARK,
        "snail_record": parse_snail(raw),
        "slots": slots,
        "valid": any(s["valid"] for s in slots),
    }


def parse_ieep(path: str, raw: bytes) -> dict:
    return {
        "file": path,
        "medium": "internal EEPROM",
        "size": len(raw),
        "used_by_game": False,
        "note": "the game never writes internal memory; any content is console data",
        "all_zero_game_area": True,
        "valid": True,
    }


def parse_file(path: str) -> dict:
    with open(path, "rb") as f:
        raw = f.read()
    if len(raw) == SIZE_CART:
        return parse_cart(path, raw)
    if len(raw) == SIZE_IEEP:
        return parse_ieep(path, raw)
    return {"file": path, "size": len(raw), "error": "unexpected size",
            "valid": False}


def fix_image(raw: bytes) -> bytes:
    if len(raw) != SIZE_CART:
        raise ValueError("fix only supports 2048-byte cart images")
    data = bytearray(raw)
    struct.pack_into("<H", data, 0, FORMAT_MARK)
    for i in range(3):
        off = (i + 1) * 0x200
        if bytes(data[off:off + 2]) == b"UZ":
            blk = bytes(data[off:off + SLOT_LEN])
            struct.pack_into("<H", data, off + 2, sum16(blk))
    if bytes(data[4:6]) == b"MY":
        blk = bytes(data[4:4 + SNAIL_LEN])
        struct.pack_into("<H", data, 6, sum16(blk))
    return bytes(data)


def main(argv: list) -> int:
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            raw = f.read()
        with open(argv[3], "wb") as f:
            f.write(fix_image(raw))
        print(json.dumps({"fixed": argv[3]}, indent=2, ensure_ascii=False))
        return 0
    if len(argv) < 2 or argv[1].startswith("--"):
        print(__doc__.strip())
        return 2
    results = [parse_file(p) for p in argv[1:]]
    print(json.dumps(results if len(results) > 1 else results[0],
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
