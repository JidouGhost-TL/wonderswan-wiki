#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digimon Adventure 02 - Tag Tamers, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Digimon Adventure 02 - Tag Tamers cart SRAM into JSON.
Usage: python3 parse_save.py <save file> [more files] | --fix <in> <out>
Stdlib only. Offsets/struct: see save.h.
"""
import json, sys

COPY0, COPY1, STRIDE = 0x6000, 0x6FE7, 0xFE7
SAVE_LEN = 0x0FA7

KANA = [c for c in "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワヲン"]
VOICED = [c for c in "ガギグゲゴザジズゼゾダヂヅデドバビブベボパピプペポ"]
SMALL = {0xA1: "ァ", 0xA2: "ィ", 0xA3: "ゥ", 0xA4: "ェ", 0xA5: "ォ",
         0xA6: "ャ", 0xA7: "ュ", 0xA8: "ョ", 0xA9: "ッ", 0xAB: "ー"}
CHARSET = {0x5A + i: k for i, k in enumerate(KANA)}
CHARSET.update({0x88 + i: k for i, k in enumerate(VOICED)})
CHARSET.update(SMALL)


def gettext(bs):
    out = ""
    for b in bs:
        if b == 0xFF:
            break
        out += CHARSET.get(b, "<%02X>" % b)
    return out


def kermit(data):
    c = 0
    for x in data:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return c


def crc_of(copy_bytes):
    """copy_bytes starts at 02 marker; returns (stored, computed_byteswapped)."""
    L = copy_bytes[1] | (copy_bytes[2] << 8)
    stored = (copy_bytes[4 + L] << 8) | copy_bytes[5 + L]
    kk = kermit(copy_bytes[1:4 + L])
    return stored, ((kk & 0xFF) << 8) | (kk >> 8)


def parse_mon(r):
    return {
        "in_use": r[0], "species": r[1], "unk02": r[2],
        "name": gettext(r[3:9]), "name_raw": r[3:9].hex(),
        "stat_cur0": r[9] | r[10] << 8, "stat_max0": r[11] | r[12] << 8,
        "stat_cur1": r[13] | r[14] << 8, "stat_max1": r[15] | r[16] << 8,
        "stat2a": [r[17] | r[18] << 8, r[19] | r[20] << 8],
        "stat2b": [r[21], r[22]], "stat2c": [r[23], r[24]],
        "stat2d": [r[25] | r[26] << 8, r[27] | r[28] << 8],
        "fill_ff": r[0x1D], "flags": r[0x1E] | r[0x1F] << 8,
        "unk20": r[0x20], "species_prev": r[0x21] | r[0x22] << 8,
        "species_dup": r[0x23] | r[0x24] << 8,
        "growth_raw": r[0x25:0x67].hex(),
        "steps": r[0x67] | r[0x68] << 8,
    }


def parse_tamer(t):
    bag = [{"item": t[8 + i * 3] | t[9 + i * 3] << 8, "count": t[10 + i * 3]} for i in range(33)]
    order = [{"filler": t[0x6B + i * 2], "slot": t[0x6C + i * 2]} for i in range(3)]
    return {
        "word0": t[0] | t[1] << 8, "word2": t[2] | t[3] << 8,
        "unk04_raw": t[4:8].hex(), "bag": bag, "order": order,
        "unk71_raw": t[0x71:0x73].hex(),
        "area": t[0x73], "map": t[0x74], "submap": t[0x75], "unk76": t[0x76],
        "x": t[0x77], "y": t[0x78], "unk79": t[0x79],
        "facing": t[0x7A], "facing_name": ["north", "east", "south", "west"][t[0x7A]] if t[0x7A] < 4 else "?",
        "moving": t[0x7B], "unk7c_raw": t[0x7C:0x85].hex(),
        "name": gettext(t[0x85:0x8B]), "name_raw": t[0x85:0x8B].hex(),
    }


def parse_copy(img, base):
    c = img[base:base + STRIDE]
    L = c[1] | (c[2] << 8)
    if c[0] != 2 or L != SAVE_LEN or 3 + L + 2 > len(c):
        return {"base": "0x%04x" % base, "start_marker": c[0], "length": L,
                "end_marker": None, "stored_crc": None, "computed_crc": None,
                "checksum_ok": False, "empty": c[0] != 2}
    d = c[3:3 + L]
    stored, calc = crc_of(c)
    tag_raw = d[0:16]
    try:
        tag = tag_raw.split(b"\x00")[0].decode("shift_jis")
    except Exception:
        tag = tag_raw.hex()
    exch = d[0x456:0x456 + 0x207]
    res = {
        "base": "0x%04x" % base, "start_marker": c[0], "length": L,
        "end_marker": c[3 + L] if 3 + L < len(c) else None,
        "stored_crc": "0x%04x" % stored, "computed_crc": "0x%04x" % calc,
        "checksum_ok": stored == calc and c[0] == 2 and c[3 + L] == 3 and L == SAVE_LEN,
        "tag": tag, "tag_raw": tag_raw.hex(),
        "active_tamer": d[0x10],
        "party0": [parse_mon(d[0x11 + i * 0x69:0x11 + (i + 1) * 0x69]) for i in range(3)],
        "party1": [parse_mon(d[0x14C + i * 0x69:0x14C + (i + 1) * 0x69]) for i in range(3)],
        "party0_count": d[0x287], "party1_count": d[0x288],
        "species0_nonzero": sum(1 for b in d[0x289:0x289 + 0xE5] if b),
        "species1_nonzero": sum(1 for b in d[0x36E:0x36E + 0xE5] if b),
        "unk09ba": d[0x453], "unk09bb": d[0x454], "started": d[0x455],
        "exchange": {
            "count": exch[0], "unk01_raw": exch[1:10].hex(),
            "slots": [{"id": exch[10 + i * 3] | exch[11 + i * 3] << 8, "unk": exch[12 + i * 3]} for i in range(3)],
            "unk13_raw": exch[0x13:0x16].hex(),
            "mons": [parse_mon(exch[0x16 + i * 0x69:0x16 + (i + 1) * 0x69]) for i in range(3)],
            "flag_4677": exch[0x1F1], "tail_raw": exch[0x16 + 3 * 0x69:].hex(),
        },
        "tamer0": parse_tamer(d[0x65D:0x65D + 0x8B]),
        "tamer1": parse_tamer(d[0x6E8:0x6E8 + 0x8B]),
        "storage0": [parse_mon(d[0x773 + i * 0x69:0x773 + (i + 1) * 0x69]) for i in range(9)],
        "gap_raw": d[0xB24:0xB24 + 0x69].hex(),
        "storage1": [parse_mon(d[0xB8D + i * 0x69:0xB8D + (i + 1) * 0x69]) for i in range(9)],
        "tail_raw": d[0xF3E:0xF3E + 0x69].hex(),
    }
    return res


def parse_image(path):
    img = open(path, "rb").read()
    if len(img) < 0x8000:
        return {"file": path, "error": "short image (%d bytes)" % len(img), "valid": False}
    c0 = parse_copy(img, COPY0)
    c1 = parse_copy(img, COPY1)
    copies_identical = img[COPY0:COPY0 + 0xFAD] == img[COPY1:COPY1 + 0xFAD]
    return {"file": path, "copy0": c0, "copy1": c1,
            "copies_identical": copies_identical,
            "valid": c0["checksum_ok"] or c1["checksum_ok"]}


def fix_image(inp, outp):
    img = bytearray(open(inp, "rb").read())
    for base in (COPY0, COPY1):
        if img[base] != 2:
            continue
        L = img[base + 1] | (img[base + 2] << 8)
        kk = kermit(img[base + 1:base + 4 + L])
        img[base + 4 + L] = kk & 0xFF
        img[base + 5 + L] = (kk >> 8) & 0xFF
    open(outp, "wb").write(img)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_image(argv[2], argv[3])
        print(json.dumps(parse_image(argv[3]), indent=1, ensure_ascii=False))
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files:
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    out = [parse_image(f) for f in files]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=1, ensure_ascii=False))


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
