#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Arc the Lad - Kishin Fukkatsu, from the
# JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Arc the Lad: Kishin Fukkatsu WonderSwan cartridge SRAM.

Usage: python3 parse_save.py <save file> [more files]
       python3 parse_save.py --fix <in> <out>   # rewrite checksums
Stdlib only, Python 3.11+.
"""
import json
import struct
import sys

SIG = b" sweet-and-sour "
FILES = [
    (0x0020, 0x0578, b"CHONGARA"),
    (0x0598, 0x0578, b"DIECBECK"),
    (0x0B10, 0x0578, b"TEO(^o^)"),
]
SUSP = (0x1088, 0x068D, b".SHANTE.")


def u16(d, o):
    return d[o] | (d[o + 1] << 8)


def s16(v):
    return v - 0x10000 if v & 0x8000 else v


def s8(v):
    return v - 0x100 if v & 0x80 else v


def checksum_ok(d, base, size):
    end = base + size - 2
    return (sum(d[base:end]) & 0xFFFF) == u16(d, end)


def place_index(loc):
    """Mirror of ROM 8000:bed2: area byte -> place-name number."""
    area, room = (loc >> 8) & 0xFF, loc & 0xFF
    if area == 0x01:
        return room
    if area == 0x02:
        return room + 7
    if area == 0x0E:
        return room + 0x1B
    if area == 0x29:
        return 0x31
    if area in (0x24, 0x28):
        return 0x30
    if area == 0x10:
        return 0x13
    if area == 0x11:
        return 0x14
    if area == 0x13:
        return 0x15
    if area == 0x15:
        return 0x16
    if area == 0x16:
        return 0x17
    if area == 0x17:
        return 0x18
    if area == 0x18:
        return 0x19
    if area == 0x1B:
        return 0x1A
    if area == 0x1C:
        return room + 0x24
    if area == 0x23:
        return 0x29
    if area == 0x20:
        return (room + 0x2A) & 0xFF
    if area == 0x1F:
        return 0x2D
    if area in (0x03, 0x05, 0x06, 0x07, 0x08, 0x09):
        return area + 4
    if area in (0x0A, 0x0B, 0x0C):
        return area + 5
    if area == 0x2A:
        return 0x2E
    if area == 0x26:
        return 0x2F
    return 0


def decode_char(d, o):
    g = lambda i, n=1: d[o + i:o + i + n]
    return {
        "level": d[o + 1],
        "exp": u16(d, o + 4),
        "max_hp": u16(d, o + 6),
        "max_mp": u16(d, o + 8),
        "stat_a": u16(d, o + 0x0A),
        "stat_b": u16(d, o + 0x0C),
        "stat_c": d[o + 0x0E],
        "stat_d": u16(d, o + 0x0F),
        "hp": u16(d, o + 0x17),
        "mp": u16(d, o + 0x19),
        "equip": [d[o + 0x1B], d[o + 0x1C], d[o + 0x1D]],
        "bonus_a": s16(u16(d, o + 0x1E)),
        "bonus_b": s16(u16(d, o + 0x20)),
        "bonus_c": s8(d[o + 0x22]),
        "bonus_d": s16(u16(d, o + 0x23)),
        "char_no": d[o + 0x2C],
        "char_no_copy": d[o + 0x3A],
        "unk02": u16(d, o + 2),
        "unk11_16": g(0x11, 6).hex(),
        "unk25": g(0x25, 7).hex(),
        "unk2d": g(0x2D, 13).hex(),
        "unk3b": g(0x3B, 6).hex(),
        "unk41": g(0x41, 6).hex(),
        "unk47": g(0x47, 15).hex(),
    }


def decode_payload(d, p):
    items = {str(i): v for i, v in enumerate(d[p + 0x8A:p + 0x8A + 256]) if v}
    loc = u16(d, p)
    mhi, mlo = u16(d, p + 0x278), u16(d, p + 0x27A)
    return {
        "location": loc,
        "location_hex": f"{loc:04x}",
        "place_index": place_index(loc),
        "music_id": u16(d, p + 4),
        "party": [u16(d, p + 0x84 + 2 * i) if u16(d, p + 0x84 + 2 * i) != 0xFFFF else None
                  for i in range(3)],
        "window_colour": f"{u16(d, p + 0x80):03x}",
        "flags": d[p + 0x82],
        "disp_sel": d[p + 0x83],
        "end_block_flag": d[p + 0x7D],
        "timer_step": u16(d, p + 0x7E),
        "items": items,
        "item_count": len(items),
        "money": mhi * 1000 + mlo,
        "money_hi": mhi,
        "money_lo": mlo,
        "playtime": f"{d[p + 0x27C]:02d}:{d[p + 0x27D]:02d}:{d[p + 0x27E]:02d}.{d[p + 0x27F]:02d}",
        "tile": [d[p + 0x280], d[p + 0x281]],
        "entry_no": d[p + 0x283],
        "characters": [decode_char(d, p + 0x284 + 0x56 * i) for i in range(8)],
        "story_nonzero": {f"{p + 6 + i:04x}": v for i, v in
                          enumerate(d[p + 6:p + 6 + 96]) if v},
        "table3x3": d[p + 0x66:p + 0x66 + 9].hex(),
        "end_block_nonzero": {f"{p + 0x536 + i:04x}": v for i, v in
                              enumerate(d[p + 0x536:p + 0x536 + 56]) if v},
        "unk0802": u16(d, p + 2),
        "unk086f": d[p + 0x6F:p + 0x73].hex(),
        "unk0873": u16(d, p + 0x73),
        "unk0875": d[p + 0x75],
        "unk0876": d[p + 0x76:p + 0x7D].hex(),
        "unk098a_nonzero": {f"{p + 0x18A + i:04x}": v for i, v in
                            enumerate(d[p + 0x18A:p + 0x18A + 238]) if v},
        "unk0a82": d[p + 0x282],
        "unk0d34": u16(d, p + 0x534),
    }


def decode_slot(d, base, size, magic):
    marker = bytes(d[base:base + 8])
    ok = checksum_ok(d, base, size)
    valid = marker == magic and ok
    slot = {
        "marker": marker.decode("ascii", "replace"),
        "marker_ok": marker == magic,
        "checksum_ok": ok,
        "valid": valid,
        "stored_sum": f"{u16(d, base + size - 2):04x}",
        "computed_sum": f"{sum(d[base:base + size - 2]) & 0xFFFF:04x}",
    }
    if valid:
        slot["data"] = decode_payload(d, base + 8)
    return slot


def decode_image(buf, name):
    d = bytes(buf)
    if len(d) != 0x8000:
        return {"file": name, "error": f"size {len(d)}, want 32768",
                "valid": False}
    sig_ok = bytes(d[0x10:0x20]) == SIG
    sig2_ok = bytes(d[0x7FE0:0x7FF0]) == SIG
    files = [decode_slot(d, b, s, m) for b, s, m in FILES]
    sb, ss, sm = SUSP
    susp = decode_slot(d, sb, ss, sm)
    if susp["valid"]:
        susp["data"] = decode_payload(d, sb + 8)
        susp["extra"] = bytes(d[sb + 8 + 0x56E:sb + ss - 2]).hex()
    return {
        "file": name,
        "signature_ok": sig_ok,
        "signature_copy_ok": sig2_ok,
        "files": files,
        "suspend": susp,
        "valid": sig_ok and any(f["valid"] for f in files),
    }


def fix(buf):
    d = bytearray(buf)
    d[0x10:0x20] = SIG
    d[0x7FE0:0x7FF0] = SIG
    for base, size, _ in FILES + [SUSP]:
        s = sum(d[base:base + size - 2]) & 0xFFFF
        struct.pack_into("<H", d, base + size - 2, s)
    return bytes(d)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            raw = f.read()
        if len(raw) != 0x8000:
            sys.exit(f"size {len(raw)}, want 32768")
        with open(argv[3], "wb") as f:
            f.write(fix(raw))
        print(f"fixed {argv[2]} -> {argv[3]}")
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    out = [decode_image(open(p, "rb").read(), p) for p in argv[1:]]
    print(json.dumps(out if len(out) > 1 else out[0], indent=2,
                     ensure_ascii=False))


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
