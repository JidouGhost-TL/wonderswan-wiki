#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Shaman King: Asu e no Ishi, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Shaman King - Asu e no Ishi cartridge SRAM image.

Usage: python3 parse_save.py <save.sram> [more.sram] [--fix <in> <out>]
Prints one pretty JSON object per file. `--fix` rewrites slot/total checks.
See save.h for the layout, the save map page on the wiki for the algorithm.
"""
import json
import struct
import sys

SIG = b"- Shaman King !-"
SIZE = 0x8000
SLOT_BASES = (0x20, 0x9BC)
SLOT_LEN = 0x99C
RECN = 0x5C
ELEMENTS = ("wood", "fire", "earth", "metal", "water")

# Scene titles, ROM table at file 0x3ad03a (A000:D03A), 1-based; entry 45 is
# the game's out-of-range fallback ("chapter Nain't"). Only #1 observed live.
SCENES = {
    1: '第１廻 / \u3000初めてのバトル',
    2: '第２廻 / ＶＳ\u3000いそうろう',
    3: '第２廻 / \u3000\u3000\u3000北国の少年',
    4: '第３廻 / ボーン・キラーズ',
    5: '第３廻 / ふんばりファイト',
    6: '第４廻 / \u3000\u3000\u3000\u3000出雲へ…',
    7: '第４廻 / \u3000\u3000\u3000\u3000\u3000\u3000強敵',
    8: '第５廻 / \u3000\u3000\u3000\u3000\u3000\u3000激突',
    9: '第６廻 / \u3000\u3000\u3000\u3000\u3000開会式',
    10: '第７廻 / \u3000\u3000\u3000最後の日常',
    11: '第７廻 / \u3000\u3000\u3000最後の日常',
    12: '第８廻 / \u3000\u3000道（タオ）家',
    13: '第９廻 / シャーマンの旅へ',
    14: '第１０廻 / \u3000\u3000\u3000\u3000\u3000未来王',
    15: '第１１廻 / \u3000パッチ村の情報',
    16: '第１２廻 / 仲間を求める少年',
    17: '第１３廻 / \u3000\u3000リベンジャー',
    18: '第１４廻 / \u3000\u3000\u3000吸血鬼伝説',
    19: '第１４廻 / \u3000\u3000\u3000吸血鬼伝説',
    20: '第１５廻 / セミノアの伝承歌',
    21: '第１５廻 / セミノアの伝承歌',
    22: '第１６廻 / \u3000\u3000\u3000\u3000\u3000\u3000刺客',
    23: '第１７廻 / \u3000\u3000超・占事略決',
    24: '第１８廻 / \u3000\u3000\u3000\u3000刺客再び',
    25: '第１９廻 / \u3000\u3000\u3000\u3000\u3000チカラ',
    26: '第１９廻 / \u3000\u3000\u3000\u3000\u3000チカラ',
    27: '第２０廻 / \u3000\u3000\u3000\u3000\u3000\u3000洗礼',
    28: '第２１廻 / 決定！マイチーム',
    29: '第２２廻 / \u3000\u3000\u3000\u3000プライド',
    30: '第２２廻 / \u3000\u3000\u3000\u3000\u3000\u3000土組',
    31: '第２２廻 / \u3000\u3000負けられない',
    32: '第２３廻 / \u3000\u3000\u3000\u3000\u3000模擬戦',
    33: '第２４廻 / \u3000\u3000\u3000\u3000\u3000\u3000月組',
    34: '第２４廻 / \u3000\u3000\u3000\u3000\u3000\u3000正義',
    35: '第２４廻 / \u3000\u3000\u3000\u3000\u3000宇宙一',
    36: '第２５廻 / \u3000命とプライドと',
    37: '第２５廻 / \u3000\u3000何気ない岐路',
    38: '第２６廻 / \u3000それぞれの正義',
    39: '第２６廻 / \u3000\u3000\u3000復活の条件',
    40: '第２７廻 / \u3000\u3000\u3000\u3000\u3000\u3000決意',
    41: '第２８廻 / \u3000\u3000\u3000新たな刺客',
    42: '第２９廻 / \u3000\u3000\u3000\u3000\u3000\u3000ハオ',
    43: '第３０廻 / \u3000\u3000\u3000絶望と希望',
    44: '第３１廻 / \u3000\u3000未来への意志',
    45: '第ない廻 / \u3000そんなん、ない',
}

CHAR_NAMES = {1: "葉 Yoh"}  # only id 1 confirmed (status screen)


def checksum(d, off, nwords):
    s = 0
    for i in range(nwords):
        s += (d[off + 2 * i] | (d[off + 2 * i + 1] << 8)) + i
    return s & 0xFFFF


def u16(d, o):
    return d[o] | (d[o + 1] << 8)


def s16(d, o):
    v = u16(d, o)
    return v - 0x10000 if v >= 0x8000 else v


def decode_record(d, o):
    el = d[o + 3]
    rec = {
        "number": d[o],
        "id": d[o + 1],
        "name": CHAR_NAMES.get(d[o + 1]),
        "in_party": bool(d[o + 2] & 0x80),
        "flags_raw": d[o + 2],
        "element": ELEMENTS[el] if el < 5 else el,
        "element_raw": el,
        "smp": u16(d, o + 4),
        "unk_06": u16(d, o + 6),
        "waza": u16(d, o + 8),
        "tai": u16(d, o + 10),
        "kokoro": u16(d, o + 12),
        "gp": u16(d, o + 14),
        "class": u16(d, o + 16),
        "element_levels": [s16(d, o + 18 + 2 * k) for k in range(5)],
        "base": {
            "smp": u16(d, o + 28),
            "unk_06": u16(d, o + 30),
            "waza": u16(d, o + 32),
            "tai": u16(d, o + 34),
            "kokoro": u16(d, o + 36),
            "gp": u16(d, o + 38),
            "class": u16(d, o + 40),
            "element_levels": [s16(d, o + 42 + 2 * k) for k in range(5)],
        },
        "collect_id": d[o + 0x34],
        "skill_count": d[o + 0x35],
        "skills": [u16(d, o + 0x36 + 2 * k) for k in range(16)],
        "unk_56": d[o + 0x56],
        "unk_57_59": list(d[o + 0x57:o + 0x5A]),
        "coord": [d[o + 0x5A], d[o + 0x5B]],
    }
    rec["empty"] = rec["id"] == 0xFF
    return rec


def decode_slot(d, base, idx):
    ids = [d[base + 0x45], d[base + 0xA1], d[base + 0xFD]]
    used = any(b not in (0x00, 0xFF) for b in ids)  # 4000:0512 rule
    scene = d[base + 1]
    world = bytes(d[base + 0x438:base + 0x438 + 0x70])
    flags_area = bytes(d[base + 0x4D0:base + 0x4D0 + 0x4C8])
    stored = u16(d, base + 0x99A)
    calc = checksum(d, base, 0x4CD)
    return {
        "slot": idx + 1,
        "offset": f"0x{base:04x}",
        "used": used,
        "party_ids": ids,
        "save_no": d[base],
        "scene": scene,
        "scene_title": SCENES.get(scene),
        "hdr_02_flags": u16(d, base + 2),
        "hdr_04_script": u16(d, base + 4),
        "carryover": f"0x{u16(d, base + 6):04x}",
        "carryover_newgameplus": u16(d, base + 6) == 0xFFFF,
        "members": list(d[base + 8:base + 14]),
        "members_pad": list(d[base + 14:base + 18]),
        "unk_12": list(d[base + 0x12:base + 0x16]),
        "event_counter": u16(d, base + 0x16),
        "collection": [u16(d, base + 0x18 + 2 * k) for k in range(22)],
        "collection_nonempty": [
            (k, f"0x{u16(d, base + 0x18 + 2 * k):04x}")
            for k in range(22) if u16(d, base + 0x18 + 2 * k) != 0x00FF
        ],
        "party": [decode_record(d, base + 0x44 + p * RECN) for p in range(4)],
        "roster": [decode_record(d, base + 0x1B4 + r * RECN) for r in range(7)],
        "world_nonzero": [(f"+0x{i:02x}", f"0x{v:02x}")
                          for i, v in enumerate(world) if v],
        "world_e88_script": u16(d, base + 0x438 + 8),
        "world_e99_script": u16(d, base + 0x438 + 0x19),
        "world_eda_cleared_flags": u16(d, base + 0x438 + 0x5A),
        "hdr_copy_ok": bytes(d[base:base + 0x18]) == bytes(
            d[base + 0x4A8:base + 0x4A8 + 0x18]),
        "map": u16(d, base + 0x4C0),
        "leader_id": d[base + 0x4C2],
        "pos": [u16(d, base + 0x4C4), u16(d, base + 0x4C6)],
        "unk_4c8": list(d[base + 0x4C8:base + 0x4CA]),
        "obj_id": d[base + 0x4CA],
        "obj_slot": d[base + 0x4CB],
        "place_flags": f"0x{u16(d, base + 0x4CC):04x}",
        "map_event_flags": f"0x{u16(d, base + 0x4CE):04x}",
        "flags_area_zero": all(v == 0 for v in flags_area),
        "flags_area_nonzero": [(f"+0x{i:03x}", f"0x{v:02x}")
                               for i, v in enumerate(flags_area) if v][:20],
        "pad": f"0x{u16(d, base + 0x998):04x}",
        "check_stored": f"0x{stored:04x}",
        "check_calc": f"0x{calc:04x}",
        "checksum_ok": stored == calc,
    }


def decode(path):
    d = open(path, "rb").read()
    if len(d) != SIZE:
        return {"file": path, "error": f"size {len(d)}, want {SIZE}",
                "valid": False}
    sig_ok = bytes(d[0x10:0x20]) == SIG
    slots = [decode_slot(d, b, i) for i, b in enumerate(SLOT_BASES)]
    total_stored = u16(d, 0x1358)
    total_calc = checksum(d, 0x20, 0x99C)
    total_ok = total_stored == total_calc
    counters = bytes(d[0x135A:0x1422])
    return {
        "file": path,
        "signature": d[0x10:0x20].decode("ascii", "replace"),
        "signature_ok": sig_ok,
        "slots": slots,
        "total_check_stored": f"0x{total_stored:04x}",
        "total_check_calc": f"0x{total_calc:04x}",
        "total_checksum_ok": total_ok,
        "save_counter": u16(d, 0x1422),
        "counters_nonzero": [(i, v) for i, v in enumerate(counters) if v],
        "head_zero_ok": all(v == 0 for v in d[0:0x10]),
        "ff_area_ok": all(v == 0xFF for v in d[0x1424:0x1CF4]),
        "tail_zero_ok": all(v == 0 for v in d[0x1CF4:]),
        "valid": bool(sig_ok and all(s["checksum_ok"] for s in slots)
                      and total_ok),
    }


def fix(src, dst):
    d = bytearray(open(src, "rb").read())
    if len(d) != SIZE:
        sys.exit(f"size {len(d)}, want {SIZE}")
    for base, at in ((0x20, 0x9BA), (0x9BC, 0x1356)):
        struct.pack_into("<H", d, at, checksum(d, base, 0x4CD))
    struct.pack_into("<H", d, 0x1358, checksum(d, 0x20, 0x99C))
    open(dst, "wb").write(bytes(d))
    print(f"fixed checks -> {dst}")


def main(args):
    if len(args) == 4 and args[1] == "--fix":
        fix(args[2], args[3])
        return
    files = [a for a in args[1:] if not a.startswith("-")]
    if not files:
        sys.exit(__doc__)
    for i, path in enumerate(files):
        if i:
            print()
        print(json.dumps(decode(path), indent=2, ensure_ascii=False))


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
