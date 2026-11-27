#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Super Robot Taisen Compact 2 Dai-1-bu: Chijou Gekidou Hen, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Super Robot Taisen Compact 2 Dai-1-bu cart-SRAM image to JSON.

Usage: python3 parse_save.py <save file> [more files] | --fix <in> <out>
"""
import json
import struct
import sys

SIG = 0x7B
AREA_START, AREA_LEN = 0x404E, 0x3D26  # bytes 404E-7D7D
SLOT_START = (0x404E, 0x5F24, 0x6E06)
SLOT_LEN = (0x1ED0, 0x0ED0, 0x0ED0)    # bytes covered by each slot checksum
SLOT_MARK = (0x5F20, 0x6E02, 0x7CE4)
SLOT_SUM = (0x5F22, 0x6E04, 0x7CE6)
SLOT_NAMES = ("battle", "data1", "data2")
CARRY_BASE = (0x7CE8, 0x7D0F, 0x7D36, 0x7D5D)


def w(d, a):
    return struct.unpack_from("<H", d, a)[0]


def dw(d, a):
    return struct.unpack_from("<I", d, a)[0]


def sum16(d, start, nbytes):
    s = 0
    for o in range(start, start + nbytes, 2):
        s += w(d, o)
    return s & 0xFFFF


def owner_name_str(raw):
    # console name codes: A=0x0B ... Z=0x24, zero-padded
    out = ""
    for b in raw:
        if b == 0:
            break
        out += chr(ord("A") + b - 0x0B) if 0x0B <= b <= 0x24 else "?"
    return out


def name_strings(raw):
    # game text codes, FF-terminated strings; return hex + split points
    strs, cur = [], ""
    for b in raw:
        if b == 0xFF:
            strs.append(cur)
            cur = ""
        elif b == 0:
            cur += "\x00"
        else:
            cur += "%02X " % b
    strs.append(cur)
    return [s.strip() for s in strs]


def map_unit(d, b):
    r = d[b:b + 58]
    return {
        "side": r[0], "flags": r[1], "unit_type": r[6], "index": r[9],
        "pilot": r[10], "moves_left": r[12], "col": r[17], "row": r[18],
        "hp": w(d, b + 0x13), "en": w(d, b + 0x15),
        "max_hp": w(d, b + 0x17), "max_en": w(d, b + 0x19),
        "present": bool(r[1] & 0x80),
    }


def map_pilot(d, b):
    r = d[b:b + 14]
    return {"raw": r.hex(), "flag0": r[0], "flag1": r[1], "pilot_id": r[2],
            "w04": w(d, b + 4), "sp_a": r[8], "sp_b": r[11]}


def unit(d, b):
    r = d[b:b + 17]
    return {"flags": r[0], "in_army": bool(r[0] & 1), "index": r[1],
            "unit_type": r[2], "pilot": r[10], "parts": list(r[11:16]),
            "group": r[16]}


def pilot(d, b):
    r = d[b:b + 9]
    return {"flag": r[0], "unit": w(d, b + 1), "pilot_id": r[3],
            "points": w(d, b + 4), "avail": r[8]}


def slot_body(d, base):
    o = base
    nb = d[o + 0x2A:o + 0x3A]
    return {
        "money": dw(d, o), "counter2": dw(d, o + 4), "turns": w(d, o + 8),
        "turns_shown": w(d, o + 8) + 1,
        "story": d[o + 0x0A:o + 0x2A].hex(),
        "scene_index": d[o + 0x0A],
        "cleared_maps_mask": w(d, o + 0x0C),
        "owner_name_raw": nb.hex(), "owner_name": owner_name_str(nb),
        "birth_year": w(d, o + 0x3A), "birth_month": d[o + 0x3C],
        "birth_day": d[o + 0x3D], "sex": d[o + 0x3E], "blood": d[o + 0x3F],
        "units": [unit(d, o + 0x40 + i * 17) for i in range(110)],
        "pilots": [pilot(d, o + 0x78E + i * 9) for i in range(91)],
        "words": [w(d, o + 0xAC1 + i * 2) for i in range(448)],
        "items": list(d[o + 0xE41:o + 0xE55]),
        "names_raw": d[o + 0xE55:o + 0xEDD].hex(),
        "names": name_strings(d[o + 0xE55:o + 0xEDD]),
        "story_flags": d[o + 0xEDD],
    }


def battle_head(d):
    nb = d[0x40B0:0x40C0]
    return {
        "money": dw(d, 0x404E), "counter2": dw(d, 0x4052),
        "turns": w(d, 0x408E), "turns_shown": w(d, 0x408E) + 1,
        "story": d[0x4090:0x40B0].hex(),
        "scene_index": d[0x4090], "cleared_maps_mask": w(d, 0x4092),
        "owner_name_raw": nb.hex(), "owner_name": owner_name_str(nb),
        "birth_year": w(d, 0x40C0), "birth_month": d[0x40C2],
        "birth_day": d[0x40C3], "sex": d[0x40C4], "blood": d[0x40C5],
        "battle_w0": w(d, 0x4056), "battle_w1": w(d, 0x4058),
        "battle_w2": w(d, 0x405A), "battle_mode": w(d, 0x405C),
        "battle_w3": w(d, 0x405E),
        "battle_work": d[0x4060:0x4080].hex(),
        "cursor_row": d[0x4080], "cursor_col": d[0x4081],
        "battle_w4": [w(d, 0x4082 + i * 2) for i in range(6)],
        "map_units": [map_unit(d, 0x40C6 + i * 58) for i in range(54)],
        "map_pilots": [map_pilot(d, 0x4D02 + i * 14) for i in range(64)],
    }


def decode(path):
    d = open(path, "rb").read()
    if len(d) < 0x8000:
        return {"file": path, "valid": False, "error": "short file"}
    area_calc = sum16(d, AREA_START, AREA_LEN)
    area_ok = area_calc == w(d, 0x404C) == w(d, 0x7D86)
    sig_ok = w(d, 0x404A) == SIG and w(d, 0x7D84) == SIG
    out = {
        "file": path,
        "signature": w(d, 0x404A), "signature_copy": w(d, 0x7D84),
        "area_checksum": w(d, 0x404C), "area_checksum_copy": w(d, 0x7D86),
        "area_checksum_calc": area_calc, "area_checksum_ok": area_ok,
        "valid": bool(sig_ok and area_ok),
        "slots": {},
    }
    for i, nm in enumerate(SLOT_NAMES):
        mark, stored, calc = w(d, SLOT_MARK[i]), w(d, SLOT_SUM[i]), \
            sum16(d, SLOT_START[i], SLOT_LEN[i])
        slot = {"marker": mark, "checksum": stored, "checksum_calc": calc,
                "checksum_ok": bool(calc == stored),
                "present": bool(mark == SIG and calc == stored)}
        if mark == SIG:
            if i == 0:
                # battle save: header fields at battle offsets (d000:a36e/a5e8)
                body = battle_head(d)
                # battle save: roster tables live at 5082+, not at base+offsets
                rb = 0x5082
                body["units"] = [unit(d, rb + j * 17) for j in range(110)]
                body["pilots"] = [pilot(d, 0x57D0 + j * 9) for j in range(91)]
                body["words"] = [w(d, 0x5B03 + j * 2) for j in range(448)]
                body["items"] = list(d[0x5E83:0x5E97])
                body["names_raw"] = d[0x5E97:0x5F1F].hex()
                body["names"] = name_strings(d[0x5E97:0x5F1F])
                body["story_flags"] = d[0x5F1F]
            slot.update(body)
        out["slots"][nm] = slot
    out["carryover"] = []
    for b in CARRY_BASE:
        mark, stored = w(d, b + 0x23), w(d, b + 0x25)
        calc = sum16(d, b, 0x22)
        out["carryover"].append({
            "name_area": d[b:b + 26].hex(), "packed": d[b + 26:b + 35].hex(),
            "marker": mark, "checksum": stored, "checksum_calc": calc,
            "checksum_ok": bool(calc == stored),
            "present": bool(mark == SIG and calc == stored)})
    out["unused_zero"] = all(c == 0 for c in d[0x7D88:0x8000])
    return out


def fix(ind, outp):
    d = bytearray(open(ind, "rb").read())
    for i in range(3):
        struct.pack_into("<H", d, SLOT_SUM[i],
                         sum16(d, SLOT_START[i], SLOT_LEN[i]))
    for b in CARRY_BASE:
        if w(d, b + 0x23) == SIG:
            struct.pack_into("<H", d, b + 0x25, sum16(d, b, 0x22))
    a = sum16(d, AREA_START, AREA_LEN)
    struct.pack_into("<H", d, 0x404C, a)
    struct.pack_into("<H", d, 0x7D86, a)
    open(outp, "wb").write(bytes(d))


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix(argv[2], argv[3])
        print(json.dumps(decode(argv[3]), indent=1))
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files:
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    res = [decode(f) for f in files]
    print(json.dumps(res[0] if len(res) == 1 else res, indent=1))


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
