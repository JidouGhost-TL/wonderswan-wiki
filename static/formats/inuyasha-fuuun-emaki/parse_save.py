#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Inuyasha - Fuuun Emaki, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Inuyasha - Fuuun Emaki SRAM save images to JSON.

Usage:
  python3 parse_save.py <save.sram> [more files...]
  python3 parse_save.py --fix <in.sram> <out.sram>   # rewrite checksum(s)

A file may be a 32 KiB cartridge SRAM image (decoded fully) or a 2 KiB
console-EEPROM image (reported as-is; the game never writes it).
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SAVE_ADDR = 0x5000
CHECK_SEED = 0x17EF
NCHARS, NENTRIES, NPOINTS = 5, 20, 40
TECH_MASK = [0x1FF, 0x1F, 0x03, 0x07, 0x0F]
PT_FLAGS = {0x01: "present", 0x10: "done", 0x20: "special", 0x40: "noevent"}


def u16(d, a):
    return struct.unpack_from("<H", d, a)[0]


def checksum_of(d):
    """Recompute the 0x503A check word exactly as writer 4000:834d does."""
    s = u16(d, 0x5000) & 0x30
    for a in range(0x502E, 0x5038, 2):
        s += u16(d, a)
    for a in range(0x5002, 0x502E, 2):
        s += u16(d, a)
    for r in range(NCHARS):
        b = 0x5100 + r * 0x24
        for o in [4] + list(range(0x0E, 0x24, 2)):
            s += u16(d, b + o)
    for r in range(NPOINTS):
        b = 0x5280 + r * 12
        for o in (0, 2, 4, 6, 0x0A):
            s += u16(d, b + o)
    return (s + CHECK_SEED) & 0xFFFF


def flag_names(word, table):
    return sorted(n for bit, n in table.items() if word & bit)


def decode_sram(d, name):
    if len(d) < 0x5460:
        return {"file": name, "error": f"too short ({len(d)} bytes)",
                "valid": False, "checksum_ok": False}
    blk = d[SAVE_ADDR:0x5460]
    blank = all(b == 0 for b in blk)
    stored = u16(d, 0x503A)
    computed = checksum_of(d)
    checksum_ok = (stored == computed) and not blank
    flags = u16(d, 0x5000)
    has_save = bool(flags & 0x30)

    ef_lo, ef_hi = u16(d, 0x5002), u16(d, 0x5004)
    ef32 = ef_lo | (ef_hi << 16)
    chars = []
    for r in range(NCHARS):
        b = 0x5100 + r * 0x24
        eq = [u16(d, b + o) for o in (0x12, 0x14, 0x16, 0x18)]
        chars.append({
            "level": u16(d, b + 4),
            "xp_to_next": u16(d, b + 0x0E),
            "unk_10": u16(d, b + 0x10),
            "equip": [None if v == 0xFFFF else v for v in eq],
            "techniques": u16(d, b + 0x1A),
            "technique_mask": TECH_MASK[r],
            "stat_bonus": [u16(d, b + o) for o in (0x1C, 0x1E, 0x20, 0x22)],
        })
    points = []
    for r in range(NPOINTS):
        b = 0x5280 + r * 12
        f = u16(d, b)
        points.append({
            "flags": f,
            "flag_names": flag_names(f, PT_FLAGS),
            "x": u16(d, b + 2), "y": u16(d, b + 4),
            "event": u16(d, b + 6),
            "sprite": u16(d, b + 8),
            "id": u16(d, b + 0x0A),
        })
    return {
        "file": name,
        "medium": "cart SRAM",
        "valid": checksum_ok,          # structurally valid save block?
        "checksum_ok": checksum_ok,
        "checksum_stored": stored,
        "checksum_computed": computed,
        "blank": blank,
        "has_save": has_save,          # title unlocks 3rd item + Continue?
        "save_flags": flags,
        "save_flag_names": flag_names(flags, {0x10: "story", 0x20: "clear"}),
        "entry_flags": [ef_lo, ef_hi],
        "entries_obtained": [i for i in range(32) if ef32 >> i & 1],
        "entry_count": [u16(d, a) for a in range(0x5006, 0x502E, 2)],
        "return_mode": u16(d, 0x502E),
        "map_layout": u16(d, 0x5030),
        "event_no": u16(d, 0x5032),
        "area_no": u16(d, 0x5034),
        "map_location": u16(d, 0x5036),
        "console_byte": u16(d, 0x5038),
        "chars": chars,
        "map_points": points,
    }


def decode_ieep(d, name):
    return {
        "file": name,
        "medium": "internal EEPROM",
        "valid": True,                 # no checksum; game never writes it
        "checksum_ok": True,
        "size": len(d),
        "nonzero_bytes": sum(1 for x in d if x),
        "note": "untouched by the game (identical in every state); "
                "only a 10-byte block is read at new game / Continue",
    }


def decode_file(path):
    d = open(path, "rb").read()
    if len(d) == 2048:
        return decode_ieep(d, path)
    return decode_sram(d, path)


def fix_file(src, dst):
    d = bytearray(open(src, "rb").read())
    if len(d) < 0x5460:
        sys.exit(f"{src}: too short ({len(d)} bytes), not an SRAM image")
    struct.pack_into("<H", d, 0x503A, checksum_of(d))
    open(dst, "wb").write(bytes(d))
    print(f"wrote {dst} with checksum {u16(d, 0x503A):#06x}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_file(argv[2], argv[3])
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        sys.exit(__doc__.strip().splitlines()[0]
                 + "\nuse: parse_save.py <save file> [more files] | --fix <in> <out>")
    out = [decode_file(p) for p in argv[1:]]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2))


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
