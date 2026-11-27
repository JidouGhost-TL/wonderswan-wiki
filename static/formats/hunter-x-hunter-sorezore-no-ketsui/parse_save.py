#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Hunter X Hunter: Sorezore no Ketsui, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Hunter X Hunter: Sorezore no Ketsui save images (cart .eeprom /
console .ieep, raw 2048-byte images) into JSON. See save.h for the layout.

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

SLOT_OFFS = (0x000, 0x0CA, 0x194, 0x25E)
SLOT_NAMES = ("AUTO SAVE", "FILE I", "FILE II", "FILE III")
SLOT_LEN = 0xCA
MAGIC = 0xAA55
ROUTES = ("Gon & Killua", "route 1", "route 2", "route 3")

STATE_NAMES = {4: "story scene", 5: "area map", 0x0C: "save menu"}


def _u16(b, o):
    return b[o] | (b[o + 1] << 8)


def _flags_set(raw):
    return [i for i in range(len(raw) * 8) if (raw[i // 8] >> (i % 8)) & 1]


def decode_slot(b, idx):
    o = SLOT_OFFS[idx]
    s = bytes(b[o:o + SLOT_LEN])
    marker = s[0x00]
    magic = _u16(s, 0xC8)
    valid = (marker == idx + 1) and (magic == MAGIC)
    route = s[0x03]
    state = s[0x01]
    return {
        "slot": idx,
        "name": SLOT_NAMES[idx],
        "offset": o,
        "valid": valid,
        "checksum_ok": True,
        "checksum": "none",
        "marker": marker,
        "state": state,
        "state_name": STATE_NAMES.get(state, "unknown(%d)" % state),
        "prev_state": s[0x02],
        "route": route,
        "route_name": ROUTES[route] if route < 4 else "unknown(%d)" % route,
        "chapter": list(s[0x04:0x08]),
        "chapter_display": [c + 1 for c in s[0x04:0x08]],
        "level": list(s[0x08:0x0C]),
        "hp": [_u16(s, 0x0C + 2 * i) for i in range(4)],
        "stat_c": [_u16(s, 0x14 + 2 * i) for i in range(4)],
        "scene_kind": s[0x1C],
        "area_index": s[0x1D],
        "area_visited": s[0x1E],
        "unk_1f": s[0x1F],
        "script_seg": _u16(s, 0x20),
        "script_node": _u16(s, 0x22),
        "node_arg": _u16(s, 0x24),
        "text_rec": _u16(s, 0x26),
        "cond_result": s[0x28],
        "cond_value": s[0x29],
        "unk_2a": _u16(s, 0x2A),
        "strip_pic": _u16(s, 0x2C),
        "bg_pic": _u16(s, 0x2E),
        "portrait_l": _u16(s, 0x30),
        "portrait_r": _u16(s, 0x32),
        "music": s[0x34],
        "sfx": s[0x35],
        "flags_b_set": _flags_set(s[0x36:0x46]),
        "flags_a_set": _flags_set(s[0x46:0xC6]),
        "cleared": s[0xC6],
        "option": s[0xC7],
        "magic": magic,
    }


def decode_eeprom(b):
    slots = [decode_slot(b, i) for i in range(4)]
    unused = bytes(b[0x328:0x800])
    return {
        "medium": "cart-eeprom-16kbit",
        "size": len(b),
        "slots": slots,
        "unused_zero": all(x == 0 for x in unused),
        "unused_nonzero_offsets": [i + 0x328 for i, x in enumerate(unused) if x != 0][:16],
        "valid": any(s["valid"] for s in slots),
        "checksum_ok": True,
        "checksum": "none (validity = marker + magic AA55 only)",
    }


def decode_ieep(b):
    key = _u16(b, 0x0C)
    gid = b[0x0E]
    valid = (key == 0x8001) and (gid == 0x0F)
    return {
        "medium": "console-internal-eeprom",
        "size": len(b),
        "record": {
            "offset": 0x0C,
            "valid": valid,
            "checksum_ok": True,
            "checksum": "none",
            "rank_table": list(b[0x00:0x07]),
            "key": key,
            "game_id": gid,
            "cleared": b[0x0F],
            "level": list(b[0x10:0x14]),
            "spare": list(b[0x14:0x18]),
        },
        "owner_data": list(b[0x60:0x70]),
        "valid": valid,
        "checksum_ok": True,
        "checksum": "none",
    }


def detect_medium(path, b):
    pl = path.lower()
    if pl.endswith(".eeprom"):
        return "eeprom"
    if pl.endswith(".ieep"):
        return "ieep"
    # Content sniff fallback: a valid cart slot, else the registry key.
    for i, o in enumerate(SLOT_OFFS):
        if len(b) >= o + SLOT_LEN and b[o] == i + 1 and _u16(b, o + 0xC8) == MAGIC:
            return "eeprom"
    if len(b) >= 0x0F and _u16(b, 0x0C) == 0x8001 and b[0x0E] == 0x0F:
        return "ieep"
    return "eeprom"  # default: decode as cart, slots will show valid=false


def decode_file(path):
    with open(path, "rb") as f:
        b = f.read()
    if len(b) != 2048:
        return {"file": path, "error": "expected 2048 bytes, got %d" % len(b),
                "valid": False, "checksum_ok": False}
    med = detect_medium(path, b)
    out = decode_eeprom(b) if med == "eeprom" else decode_ieep(b)
    out["file"] = path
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
    if len(argv) < 2 or argv[1] in ("-h", "--help"):
        print("usage: parse_save.py <save file> [more files] | --fix <in> <out>",
              file=sys.stderr)
        return 2 if len(argv) < 2 else 0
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
