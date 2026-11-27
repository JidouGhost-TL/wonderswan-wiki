#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Super Robot Taisen Compact, from the
# JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Super Robot Taisen Compact cartridge SRAM saves.

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)

Field layout mirrors save.h. Confidence notes live in save.h comments.
"""
import json
import struct
import sys

SIZE = 0x8000
MARK_OK, MARK_EMPTY = 0x7B, 0xFFFF
START = [0x3CCD, 0x596B, 0x663F, 0x7313]
CKPOS = [0x5969, 0x663D, 0x7311, 0x7FE5]
MARKPOS = [0x5967, 0x663B, 0x730F, 0x7FE3]


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def checksum(d, slot):
    """d000:a0ce: 16-bit LE-word sum over whole 16-byte blocks.

    slot 0-3 cover [START, CKPOS-2); slot 4 (global) covers [0x3CCD, 0x7FE7).
    The loop adds 16-byte blocks until offset >= length-16, so the tail
    (last 10 bytes of slot 0 / global, last 16 of slots 1-3) is skipped.
    """
    if slot < 4:
        base, total = START[slot], CKPOS[slot] - 2 - START[slot]
    else:
        base, total = 0x3CCD, 0x7FE7 - 0x3CCD
    # Faithful to the asm do/while: add 16-byte blocks until offset >= len-16.
    n, limit = 0, total - 0x10
    while True:
        n += 16
        if n >= limit:
            break
    s = 0
    for o in range(base, base + n, 2):
        s += d[o] | (d[o + 1] << 8)
    return s & 0xFFFF, base, base + n


def decode_unit(r):
    side = r[0] & ~0x20
    return {
        "side": {0x00: "player", 0x09: "enemy"}.get(side, "unknown(0x%02x)" % side),
        "acted": bool(r[0] & 0x20),
        "active": bool(r[1] & 0x80),
        "status": r[1],
        "ref_a": r[6], "ref_b": r[7],
        "group": r[8], "robot_index": None if r[9] == 0xFF else r[9],
        "level": r[0x0D],
        "x": r[0x12], "y": r[0x13],
        "hp": r[0x14] | (r[0x15] << 8), "en": r[0x16] | (r[0x17] << 8),
        "max_hp": r[0x18] | (r[0x19] << 8), "max_en": r[0x1A] | (r[0x1B] << 8),
        "upgrades": list(r[0x1C:0x20]),
        "ammo": list(r[0x20:0x28]),
        "exp_lo": r[0x2B],
        "slot_no": r[0x30], "protagonist": r[0x34] == 0x01,
        "unit_index": r[0x35], "wave": [r[0x37], r[0x38]],
        "raw": r.hex(),
    }


def decode_mpilot(r):
    return {
        "side": "player" if r[0] == 0 else ("enemy" if r[0] == 1 else "unknown(%d)" % r[0]),
        "pilot_no": r[2],
        "roster_index": None if r[3] == 0xFF else r[3],
        "rank": r[4], "exp": r[5] | (r[6] << 8),
        "morale": r[9], "spirit": list(r[0x0A:0x0E]),
        "raw": r.hex(),
    }


def decode_robot(r):
    return {
        "owned": r[0] == 0x01, "flags": r[0],
        "robot_no": r[1], "form": r[2],
        "upgrades": list(r[3:7]),
        "links": [None if b == 0xFF else b for b in r[0x0A:0x0F]],
        "raw": r.hex(),
    }


def decode_pilot(r):
    exp = r[3] | (r[4] << 8)
    return {
        "flags": r[0], "trait": bool(r[0] & 0x08),
        "robot_no": None if r[1] == 0xFF else r[1],
        "pilot_no": None if r[2] == 0xFF else r[2],
        "exp": exp, "exp_base": exp // 25 if exp % 25 == 0 else None,
        "raw": r.hex(),
    }


def decode_common(d, base):
    o = base
    out = {
        "funds": u32(d, o), "total_turns": u16(d, o + 4),
        "story_flags": d[o + 6:o + 0x26].hex(),
        "owner": {
            "birth_year": u16(d, o + 0x26), "birth_month": d[o + 0x28],
            "birth_day": d[o + 0x29], "sex": d[o + 0x2A], "blood": d[o + 0x2B],
        },
        "robots": [decode_robot(d[o + 0x2C + i * 15:o + 0x2C + (i + 1) * 15]) for i in range(96)],
        "pilots": [decode_pilot(d[o + 0x5CC + i * 8:o + 0x5CC + (i + 1) * 8]) for i in range(96)],
        "t38c5": [{"level": d[o + 0x8CC + i * 3 + 1], "value": d[o + 0x8CC + i * 3 + 2]}
                  for i in range(336)],
        "t3cb5": d[o + 0xCBC:o + 0xCD0].hex(),
    }
    return out


def decode_slot0(d):
    o = 0x3CCD
    out = {
        "funds": u32(d, o), "var_248": u16(d, o + 4),
        "map_state": u16(d, o + 6), "map_turn": u16(d, o + 8),
        "map_flags": d[o + 0x0A:o + 0x2A].hex(),
        "cursor_y": d[o + 0x2A], "cursor_x": d[o + 0x2B],
        "map_vars": [u16(d, o + 0x2C), u16(d, o + 0x2E), u16(d, o + 0x30)],
        "total_turns": u16(d, o + 0x32),
        "story_flags": d[o + 0x34:o + 0x54].hex(),
        "owner": {
            "birth_year": u16(d, o + 0x54), "birth_month": d[o + 0x56],
            "birth_day": d[o + 0x57], "sex": d[o + 0x58], "blood": d[o + 0x59],
        },
        "units": [decode_unit(d[o + 0x5A + i * 59:o + 0x5A + (i + 1) * 59]) for i in range(54)],
        "map_pilots": [decode_mpilot(d[o + 0xCCC + i * 15:o + 0xCCC + (i + 1) * 15]) for i in range(54)],
        "robots": [decode_robot(d[o + 0xFF6 + i * 15:o + 0xFF6 + (i + 1) * 15]) for i in range(96)],
        "pilots": [decode_pilot(d[o + 0x1596 + i * 8:o + 0x1596 + (i + 1) * 8]) for i in range(96)],
        "t38c5": [{"level": d[o + 0x1896 + i * 3 + 1], "value": d[o + 0x1896 + i * 3 + 2]}
                  for i in range(336)],
        "t3cb5": d[o + 0x1C86:o + 0x1C9A].hex(),
    }
    return out


def decode(path):
    d = open(path, "rb").read()
    res = {"file": path, "size": len(d), "valid": False, "checksum_ok": {}}
    if len(d) != SIZE:
        res["error"] = "expected %d bytes, got %d" % (SIZE, len(d))
        return res
    fmt, fmt_copy = u16(d, 0x3CC9), u16(d, 0x7FE7)
    gck, gck_copy = u16(d, 0x3CCB), u16(d, 0x7FE9)
    gcalc, _, _ = checksum(d, 4)
    g_ok = fmt == fmt_copy == MARK_OK and gck == gck_copy == gcalc
    res["format_mark"] = fmt
    res["global_checksum"] = {"stored": gck, "copy": gck_copy, "computed": gcalc}
    res["checksum_ok"]["global"] = g_ok
    res["slot0"] = decode_slot0(d)
    slots = [res["slot0"], decode_common(d, 0x596B), decode_common(d, 0x663F), decode_common(d, 0x7313)]
    res["slots"] = []
    for s in range(4):
        mark, stored = u16(d, MARKPOS[s]), u16(d, CKPOS[s])
        calc, _, _ = checksum(d, s)
        ok = mark == MARK_OK == fmt and stored == calc
        res["checksum_ok"]["slot%d" % s] = (stored == calc)
        res["slots"].append({"mark": mark, "stored_checksum": stored,
                             "computed_checksum": calc, "valid": ok, "data": slots[s]})
    res["unused_tail"] = d[0x7FEB:].hex()
    res["valid"] = g_ok
    return res


def fix(src, dst):
    d = bytearray(open(src, "rb").read())
    if len(d) != SIZE:
        sys.exit("fix: expected %d bytes, got %d" % (SIZE, len(d)))
    for s in range(4):
        if u16(d, MARKPOS[s]) == MARK_OK:
            struct.pack_into("<H", d, CKPOS[s], checksum(d, s)[0])
    struct.pack_into("<H", d, 0x3CCB, checksum(d, 4)[0])
    struct.pack_into("<H", d, 0x7FE9, checksum(d, 4)[0])
    open(dst, "wb").write(bytes(d))
    print("wrote %s" % dst)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix(argv[2], argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.exit(__doc__.strip())
    out = [decode(f) for f in files]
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
