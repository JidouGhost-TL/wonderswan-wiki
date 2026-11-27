#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Last Stand, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Last Stand raw save image (cartridge SRAM, 32768 bytes).

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksums
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SLOT_BASE = 0x2000
SLOT_SIZE = 0x1000
SLOT_COUNT = 4
CHECK_ADD = 0x579D

# Kingdom names from the ROM table (file 0x1d0a20, 12 x 16 bytes).
KINGDOMS = [
    "キャスルロワ", "ロワウェスト", "ロワイースト", "ロワマウント",
    "フェガット", "レスルール", "ケトゥ", "ウレンガー",
    "ハンメル", "ハーフォー", "カーク", "カリーヌ",
]


def sjis_name(raw14):
    """Decode a 14-byte ruler-name field (7 SJIS codes, FFFF = end/pad)."""
    out = []
    for i in range(0, 14, 2):
        pair = raw14[i:i + 2]
        if pair == b"\xff\xff":
            break
        out.append(pair)
    return b"".join(out).decode("shift-jis", errors="replace")


def rec_name(raw16, monster):
    """Decode a 16-byte record name field."""
    raw16 = raw16.rstrip(b"\x00")  # allies: NUL-terminated
    while raw16.endswith(b"\x81\x40"):  # both: space-padded
        raw16 = raw16[:-2]
    return raw16.decode("shift-jis", errors="replace")


def checksum_ok(slot):
    words = struct.unpack("<2047H", slot[:0xFFE])
    return (sum(words) + CHECK_ADD) & 0xFFFF == struct.unpack("<H", slot[0xFFE:0x1000])[0]


def parse_record(raw, monster):
    w = lambda o: struct.unpack("<H", raw[o:o + 2])[0]  # noqa: E731
    age = w(0x14)
    return {
        "used": any(raw),
        "cur_sp": w(0x00),
        "class_id": raw[0x02],
        "variant": raw[0x03],
        "name": rec_name(raw[0x04:0x14], monster),
        "age_years": age >> 4,
        "age_months": age & 0xF,
        "unk_16": w(0x16),
        "max_sp": w(0x18),
        "lifespan": w(0x1A),
        "stat_a": raw[0x1C],
        "stat_b": raw[0x1D],
        "stat_c": raw[0x1E],
        "stat_d": raw[0x1F],
        "hp": w(0x20),
        "atk": w(0x22),
        "def": w(0x24),
        "mag": w(0x26),
        "spd": w(0x28),
        "unk_2a": w(0x2A),
        "founding": w(0x2C),
        "unk_2e": raw[0x2E],
        "countdown": raw[0x2F],
        "flag_30": raw[0x30],
        "flag_31": raw[0x31],
        "unk_32": w(0x32),
        "active": raw[0x34],
        "sprite": raw[0x35],
        "unk_36": raw[0x36],
        "unk_37": raw[0x37:0x3A].hex(),
        "warn_old_age": raw[0x3A],
        "flag_3b": raw[0x3B],
        "unk_3c": raw[0x3C:0x40].hex(),
    }


def parse_country(raw):
    w = lambda o: struct.unpack("<H", raw[o:o + 2])[0]  # noqa: E731
    name = raw[0x02:0x0E].replace(b"\x81\x40", b"").decode("shift-jis", errors="replace")
    age = w(0x10)
    return {
        "used": any(raw),
        "funds": w(0x00),
        "ruler": name,
        "unk_0e": w(0x0E),
        "age_years": age >> 4,
        "age_months": age & 0xF,
        "unk_12": w(0x12),
        "unk_14": w(0x14),
        "unk_16": w(0x16),
        "unk_18": w(0x18),
        "unk_1a": w(0x1A),
        "unk_1c": w(0x1C),
        "unk_1e": w(0x1E),
        "unk_20": w(0x20),
        "unk_22": w(0x22),
        "unk_24": w(0x24),
        "unk_26": w(0x26),
        "unk_27": raw[0x27],
        "unk_28": raw[0x28],
        "countdown": raw[0x29],
        "unk_2a": raw[0x2A],
        "warn_old_age": raw[0x2B],
        "lifespan": w(0x2C),
        "unk_2e": w(0x2E),
    }


def parse_army(raw):
    w = struct.unpack("<16H", raw)
    return {"used": any(raw), "words": list(w)}


def parse_slot(slot, n):
    w = lambda o: struct.unpack("<H", slot[o:o + 2])[0]  # noqa: E731
    year = w(0x000)
    ok = checksum_ok(slot)
    k = slot[0x020]
    d = {
        "slot": n,
        "checksum_ok": ok,
        "valid": ok and year != 0,
        "year": year,
        "month": slot[0x002] + 1 if year else 0,
        "month_raw": slot[0x002],
        "flag_003": slot[0x003],
        "player": sjis_name(slot[0x004:0x012]),
        "second": sjis_name(slot[0x012:0x020]),
        "kingdom": k,
        "kingdom_name": KINGDOMS[k - 1] if 1 <= k <= 12 else None,
        "sel_index": slot[0x021],
        "victories": w(0x022),
        "story_step": w(0x024),
        "evflags_a": w(0x026),
        "evflags_b": w(0x028),
        "event_id": w(0x02A),
        "unk_02c": w(0x02C),
        "story_flags": w(0x02E),
        "evflags_c": list(struct.unpack("<8H", slot[0x030:0x040])),
        "allies": [parse_record(slot[0x040 + i * 64:0x080 + i * 64], False) for i in range(30)],
        "monsters": [parse_record(slot[0x7C0 + i * 64:0x800 + i * 64], True) for i in range(20)],
        "countries": [parse_country(slot[0xCC0 + i * 48:0xCF0 + i * 48]) for i in range(12)],
        "armies": [parse_army(slot[0xF00 + i * 32:0xF20 + i * 32]) for i in range(4)],
        "hours": w(0xF80),
        "minutes": w(0xF82),
        "frames": w(0xF84),
        "save_count": w(0xF86),
        "unused_f88_zero": not any(slot[0xF88:0xFFC]),
        "salt": w(0xFFC),
        "checksum": w(0xFFE),
    }
    return d


def parse_sram(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) == 128:  # internal EEPROM image: game never uses it
        return {"file": path, "medium": "internal EEPROM",
                "note": "game does not use console memory",
                "all_zero_or_boot": True, "valid": False}
    if len(data) != 32768:
        raise SystemExit(f"{path}: expected 32768-byte SRAM image, got {len(data)}")
    slots = [parse_slot(data[SLOT_BASE + n * SLOT_SIZE:SLOT_BASE + (n + 1) * SLOT_SIZE], n)
             for n in range(SLOT_COUNT)]
    return {"file": path, "medium": "cartridge SRAM",
            "work_area_note": "0x0000-0x1fff is live state, not a save file",
            "unused_6000_zero": not any(data[0x6000:]),
            "slots": slots}


def fix_checksums(src, dst):
    with open(src, "rb") as f:
        data = bytearray(f.read())
    if len(data) != 32768:
        raise SystemExit(f"{src}: expected 32768-byte SRAM image, got {len(data)}")
    for n in range(SLOT_COUNT):
        base = SLOT_BASE + n * SLOT_SIZE
        words = struct.unpack("<2047H", bytes(data[base:base + 0xFFE]))
        struct.pack_into("<H", data, base + 0xFFE, (sum(words) + CHECK_ADD) & 0xFFFF)
    with open(dst, "wb") as f:
        f.write(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_checksums(argv[2], argv[3])
        print(f"checksums rewritten: {argv[2]} -> {argv[3]}")
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        raise SystemExit(__doc__.strip().splitlines()[0] + "\n" + "\n".join(
            l for l in __doc__.strip().splitlines()[1:] if l.strip()))
    out = [parse_sram(p) for p in argv[1:]]
    try:
        print(json.dumps(out if len(out) > 1 else out[0], ensure_ascii=False, indent=2))
    except BrokenPipeError:
        pass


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
