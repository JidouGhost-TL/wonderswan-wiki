#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Alchemist Marie & Elie - Futari no Atelier, from the
# JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Alchemist Marie & Elie - Futari no Atelier SRAM images.

Usage: python3 parse_save.py <save file> [more files] [--fix <in> <out>]
Decodes a raw 32 KB cartridge SRAM image into pretty-printed JSON.
--fix recomputes and rewrites the checksum(s) of an edited image.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SLOT_LEN = 0x9A8
REC_LEN = 0x9A6          # checksummed bytes per slot record
GLOBAL_LEN = 0x406
GLOBAL_REC_LEN = 0x404   # checksummed bytes per global record
COPY_BASES = (0x100, 0x1DF8, 0x3AF0)
GLOBAL_BASES = (0x5B00, 0x5F06, 0x630C)
LAST_SLOT_OFF = 0x57E8
NEW_GAME_DAYS = 0x437    # 1079


def sum8(data):
    return sum(data) & 0xFF


def calc_date(days_left):
    """Mirror c000:4e7a: elapsed = 1079 - days_left -> 1-based Y/M/D + season."""
    elapsed = NEW_GAME_DAYS - days_left
    return {
        "year": elapsed // 360 + 1,
        "month": (elapsed // 30 + 1) % 12 + 1,
        "day": elapsed % 30 + 1,
        "season": (((elapsed // 30 + 1) % 12) + 9) % 12 // 3,
        "elapsed_days": elapsed,
    }


def decode_offer(raw):
    oid, tag, u3, days, u6 = struct.unpack("<HBBhH", raw)
    return {"id": oid, "tag": tag, "empty": tag == 0,
            "days": days, "field6": u6, "raw3": u3}


def decode_char(raw):
    hp, mhp, mp, mmp, exp = struct.unpack("<HHHHH", raw[:10])
    return {"hp": hp, "max_hp": mhp, "mp": mp, "max_mp": mmp,
            "exp": exp, "mid": raw[10:26].hex(),
            "carried": [b for b in raw[26:30]]}


def decode_item(raw):
    return {"knowledge": raw[0], "count": raw[1],
            "props": [raw[2], raw[3], raw[4], raw[5]]}


def decode_slot(rec, copy_name, slot_no, base):
    magic = rec[0:2]
    used = bytes(magic) == b"ME"
    stored = rec[0x9A6]
    computed = sum8(rec[:REC_LEN])
    out = {
        "slot": slot_no + 1, "copy": copy_name,
        "offset": "0x%04X" % base,
        "used": used,
        "checksum_stored": "0x%02X" % stored,
        "checksum_computed": "0x%02X" % computed,
        "checksum_ok": used and stored == computed,
        "end_marker": "0x%02X" % rec[0x9A7],
    }
    if not used:
        out["valid"] = False
        return out
    out["valid"] = stored == computed
    chars = [decode_char(rec[0x8E + i * 30:0x8E + (i + 1) * 30])
             for i in range(20)]
    items = [decode_item(rec[0x3F0 + i * 6:0x3F0 + (i + 1) * 6])
             for i in range(200)]
    days_left = struct.unpack("<H", rec[0x99E:0x9A0])[0]
    mode = struct.unpack("<H", rec[0x8E8:0x8EA])[0]
    ev = rec[0x8EA:0x8EA + 0x64]
    out.update({
        "money": struct.unpack("<I", rec[0x366:0x36A])[0],
        "const_710": "0x%04X" % struct.unpack("<H", rec[0x36E:0x370])[0],
        "accepted_requests": [decode_offer(rec[0x37C + i * 8:0x37C + (i + 1) * 8])
                              for i in range(4)],
        "characters": chars,
        "items": items,
        "items_held": sum(1 for it in items if it["count"]),
        "offers_a": [decode_offer(rec[0x8A0 + i * 8:0x8A0 + (i + 1) * 8])
                     for i in range(5)],
        "offers_b": [decode_offer(rec[0x8C8 + i * 8:0x8C8 + (i + 1) * 8])
                     for i in range(4)],
        "mode_flags": "0x%04X" % mode,
        "mode_save_bit": bool(mode & 0x8),
        "mode_extras_bit": bool(mode & 0x400),
        "event_flags_set": [n for n in range(800)
                            if ev[n // 8] & (1 << (n % 8))],
        "table_26a_nonzero": [[i, b] for i, b in
                              enumerate(rec[0x94E:0x94E + 0x40]) if b],
        "money_snapshot": struct.unpack("<I", rec[0x98E:0x992])[0],
        "days_left": days_left,
        "date": calc_date(days_left),
        "bitmask_35e": "0x%04X" % struct.unpack("<H", rec[0x9A0:0x9A2])[0],
        "request_count": struct.unpack("<H", rec[0x9A2:0x9A4])[0],
        "flag_32e": struct.unpack("<H", rec[0x9A4:0x9A6])[0],
    })
    return out


def decode_global(rec, copy_name, base):
    used = bytes(rec[0:2]) == b"ME"
    stored = rec[0x404]
    computed = sum8(rec[:GLOBAL_REC_LEN])
    out = {"copy": copy_name, "offset": "0x%04X" % base, "used": used,
           "checksum_stored": "0x%02X" % stored,
           "checksum_computed": "0x%02X" % computed,
           "checksum_ok": used and stored == computed,
           "end_marker": "0x%02X" % rec[0x405],
           "valid": used and stored == computed}
    if not used:
        return out
    out.update({
        "extras": [rec[0x02 + i] for i in range(10)],
        "event_seen": [rec[0x0C + i] for i in range(16)],
        "album_knowledge_nonzero":
            [[i, rec[0x1C + i]] for i in range(200) if rec[0x1C + i]],
        "album_props_known":
            [[i, [rec[0xE4 + i * 4 + j] for j in range(4)]]
             for i in range(200)
             if any(rec[0xE4 + i * 4 + j] != 0xFF for j in range(4))],
    })
    return out


def decode_image(data):
    if len(data) < 0x8000:
        raise ValueError("image too small: %d bytes, need 32768" % len(data))
    slots = []
    for ci, base in enumerate(COPY_BASES):
        for s in range(3):
            off = base + s * SLOT_LEN
            slots.append(decode_slot(data[off:off + SLOT_LEN],
                                     "ABC"[ci], s, off))
    gdata = [decode_global(data[b:b + GLOBAL_LEN], "ABC"[i], b)
             for i, b in enumerate(GLOBAL_BASES)]
    last = struct.unpack("<H", data[LAST_SLOT_OFF:LAST_SLOT_OFF + 2])[0]
    any_slot_ok = any(s["used"] and s["checksum_ok"] for s in slots)
    any_global_ok = any(g["used"] and g["checksum_ok"] for g in gdata)
    return {"slots": slots, "globals": gdata, "last_slot": last + 1,
            "last_slot_raw": last,
            "valid": any_slot_ok, "global_valid": any_global_ok,
            "checksum_ok": any_slot_ok}


def fix_image(data):
    data = bytearray(data)
    for base in COPY_BASES:
        for s in range(3):
            off = base + s * SLOT_LEN
            if bytes(data[off:off + 2]) == b"ME":
                data[off + 0x9A6] = sum8(data[off:off + REC_LEN])
                data[off + 0x9A7] = 0x63
    for b in GLOBAL_BASES:
        if bytes(data[b:b + 2]) == b"ME":
            data[b + 0x404] = sum8(data[b:b + GLOBAL_REC_LEN])
            data[b + 0x405] = 0x63
    return bytes(data)


def main(argv):
    if len(argv) >= 4 and argv[1] == "--fix":
        data = open(argv[2], "rb").read()
        open(argv[3], "wb").write(fix_image(data))
        print("fixed %s -> %s" % (argv[2], argv[3]))
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv):
        print(__doc__.strip())
        return 0 if files else 1
    for path in files:
        data = open(path, "rb").read()
        print("=== %s ===" % path)
        print(json.dumps(decode_image(data), indent=2))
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
