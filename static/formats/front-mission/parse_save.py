#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Front Mission (WonderSwan Color), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Front Mission (WonderSwan Color) save parser.

Decodes a raw 32 KiB cartridge-SRAM image into JSON.
The console internal EEPROM (2 KiB) is never used by this game.

Layout (see save.h): work scratch 0x0000-0x4121, battle occupancy scratch
0x4122-0x4ce9, suspend battle block 0x4cea-0x58f1, five 0x740-byte records
(LOAD slots 1-4 + suspend), header 0x7d32-0x7e8d.

Usage:
  python3 parse_save.py <save.sram> [more ...]
  python3 parse_save.py --fix <in.sram> <out.sram>   # rewrite checksums
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

REC_SIZE = 0x740
REC_WORDS = 0x39F
REC_BASES = (0x58F2, 0x6032, 0x6772, 0x6EB2, 0x75F2)
USED_OFF = 0x7D3A
SIG = bytes((0x22, 0x22, 0x55, 0x55, 0x88, 0x88, 0xAA, 0xAA))
INV_SAVED = 486
INV_TOTAL = 0x35E  # 862 work slots at SRAM 0x3283
# ROM item filter (f000:9db0 table + b02b rule), bit i (LSB first) = item i saved.
INVMASK_HEX = ("00000000efbdf7de7befbdf7de7befbdf7de7befbdf7defbbdf7de7befbdf7de7befbdf7de7b"
               "efbdf7de7f80f7de7bef3d0000000018000000e0ff9f2a55555555555555555555555545555555"
               "555555555555555555fdffffffffffff1f00000000000000000000c0ffdf3e")
INVMASK = bytes.fromhex(INVMASK_HEX)


def inv_saved(i):
    return bool(INVMASK[i // 8] & (1 << (i % 8)))


def u16(d, o):
    return d[o] | (d[o + 1] << 8)


def u32(d, o):
    return d[o] | (d[o + 1] << 8) | (d[o + 2] << 16) | (d[o + 3] << 24)


def text(b):
    """ASCII up to '@' (mech names) or NUL (hero name)."""
    s = b.split(b"@")[0].split(b"\x00")[0]
    try:
        return s.decode("ascii")
    except UnicodeDecodeError:
        return s.decode("ascii", "replace")


def checksum_of(rec):
    return sum(struct.unpack("<%dH" % REC_WORDS, rec[2:2 + REC_WORDS * 2])) & 0xFFFF


def parse_record(d, base):
    rec = d[base:base + REC_SIZE]
    stored = u16(rec, 0)
    computed = checksum_of(rec)
    empty = all(b == 0 for b in rec)
    # fixed header
    mechs = []
    for i in range(19):
        m = rec[0x53 + i * 24:0x53 + (i + 1) * 24]
        mechs.append({
            "id_word": u16(m, 0),
            "slot_no": m[2],
            "w1": u16(m, 3),
            "body": m[5:16].hex(),     # work +0x0f..+0x19
            "equip": m[16:24].hex(),   # work +0x05..+0x0c
        })
    names = []
    for i in range(19):
        raw = rec[0x21B + i * 9:0x21B + (i + 1) * 9]
        names.append({"raw": raw.hex(), "text": text(raw)})
    pilots = []
    for i in range(18):
        p = rec[0x2C6 + i * 17:0x2C6 + (i + 1) * 17]
        pilots.append({
            "present_word": u16(p, 0),
            "present": u16(p, 0) != 0,
            "id2": u16(p, 2),
            "attr": list(p[4:9]),
            "exp": [u16(p, 9), u16(p, 11), u16(p, 13), u16(p, 15)],
        })
    inv_raw = list(rec[0x3F8:0x3F8 + INV_SAVED])
    # expand to per-item counts (None = item not stored for this ROM)
    inv_items, k = [], 0
    for i in range(INV_TOTAL):
        if inv_saved(i):
            inv_items.append(inv_raw[k])
            k += 1
        else:
            inv_items.append(None)
    assert k == INV_SAVED
    tab = []
    for i in range(14):
        o = 0x5DF + i * 6
        tab.append([u16(rec, o), u16(rec, o + 2), u16(rec, o + 4)])
    return {
        "base": "0x%04x" % base,
        "empty": empty,
        "stored_checksum": "0x%04x" % stored,
        "computed_checksum": "0x%04x" % computed,
        "checksum_ok": stored == computed,
        "money": u32(rec, 2),
        "hero_name": text(rec[6:22]),
        "hero_raw": rec[6:22].hex(),
        "progress_flags": ["0x%04x" % u16(rec, 0x16 + i * 2) for i in range(6)],
        "turns_per_mission": list(rec[0x22:0x22 + 30]),
        "mission": rec[0x40],
        "mission_part": rec[0x41],
        "block_1602": rec[0x42:0x42 + 17].hex(),
        "mechs": mechs,
        "mech_names": names,
        "pilots": pilots,
        "inventory_stored": inv_raw,
        "inventory_by_item": inv_items,
        "area": rec[0x5DE],
        "table14x3": tab,
        "padding_zero": all(b == 0 for b in rec[0x633:]),
    }


def parse_sram(path, d):
    assert len(d) == 0x8000, "expected 32768-byte SRAM image, got %d" % len(d)
    sig_ok = d[0x7D32:0x7D3A] == SIG
    used = [u16(d, USED_OFF + i * 2) for i in range(5)]
    records = []
    for k, base in enumerate(REC_BASES):
        r = parse_record(d, base)
        r["used_word"] = "0x%04x" % used[k]
        r["used"] = used[k] != 0
        if used[k]:
            r["used_mission"] = (used[k] >> 8) - 1
            r["used_area"] = used[k] & 0xFF
        records.append(r)
    units = []
    for i in range(32):
        u = d[0x4CEA + i * 0x5E:0x4CEA + (i + 1) * 0x5E]
        units.append({
            "present": u[0] != 0xFF,
            "status0": "0x%02x" % u[0],
            "map_x": u[1], "map_y": u[2],
            "b03": u[3], "b05": u[5],
            "link20": "0x%02x" % u[0x20],
            "act23": u[0x23],
            "status34": "0x%04x" % u16(u, 0x34),
            "raw": u.hex(),
        })
    mode = d[0x7E4C]
    used_ok = [r["used"] and r["checksum_ok"] for r in records]
    valid = sig_ok and any(used_ok)
    return {
        "file": path,
        "medium": "cartridge SRAM",
        "size": len(d),
        "signature": d[0x7D32:0x7D3A].hex(),
        "signature_ok": sig_ok,
        "menu_mode": mode,
        "menu_mode_meaning": {0: "no save", 1: "LOAD GAME slots",
                              2: "suspend (CONTINUE)"}.get(mode, "unknown"),
        "last_slot": d[0x7E4D],
        "slot_levels": list(d[0x7D44:0x7D48]),
        "last_computed_level": d[0x7D48],
        "records": records,
        "suspend_battle": {
            "turn": u16(d, 0x58AA),
            "view_state": d[0x58AC:0x58B0].hex(),
            "map_width": d[0x58B0],
            "map_height": d[0x58B1],
            "extra_copy": d[0x58B2:0x58F2].hex(),
            "units": units,
        },
        "extra_table_7e4e": d[0x7E4E:0x7E8E].hex(),
        "extra_copy_matches": d[0x58B2:0x58F2] == d[0x7E4E:0x7E8E],
        "work_nonzero_bytes": sum(1 for b in d[0x0000:0x4122] if b),
        "gap_7d49_zero": all(b == 0 for b in d[0x7D49:0x7E4C]),
        "tail_7e8e_zero": all(b == 0 for b in d[0x7E8E:0x8000]),
        "checksum_ok": all(r["checksum_ok"] for r in records if r["used"]),
        "valid": valid,
    }


def parse_file(path):
    d = open(path, "rb").read()
    if len(d) == 2048:  # console internal EEPROM: never used by this game
        return {"file": path, "medium": "console internal EEPROM", "size": len(d),
                "used_by_game": False,
                "all_zero": all(b == 0 for b in d),
                "valid": False,
                "note": "game never reads/writes the console EEPROM (diff-proven)"}
    return parse_sram(path, d)


def fix_checksums(d):
    d = bytearray(d)
    for base in REC_BASES:
        rec = bytes(d[base:base + REC_SIZE])
        s = checksum_of(rec)
        d[base] = s & 0xFF
        d[base + 1] = s >> 8
    return bytes(d)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        d = open(argv[2], "rb").read()
        assert len(d) == 0x8000, "need 32768-byte SRAM image"
        open(argv[3], "wb").write(fix_checksums(d))
        print("wrote %s with recomputed checksums" % argv[3])
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        sys.exit("usage: parse_save.py <save.sram> [...] | --fix <in> <out>")
    out = [parse_file(p) for p in argv[1:]]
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
