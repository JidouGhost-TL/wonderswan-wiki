#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Fishing Freaks: Bass Rise for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Fishing Freaks: Bass Rise (WonderSwan, Japan) raw SRAM image.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

Decodes the 32 KiB cartridge SRAM image into JSON. The game's save lives at
0x4E5C-0x52AD: one 8-byte "BASSSAVE" signature plus two identical copies
(A at 0x4E64, B at 0x5089) of status + 0x223 data bytes + xor8 check byte.

Standard library only, Python 3.11+.
"""

import json
import struct
import sys

MAGIC_OFF = 0x4E5C
MAGIC = b"BASSSAVE"
COPY_LEN = 0x225          # status(1) + data(0x223) + xor(1)
DATA_LEN = 0x223
COPY_A = 0x4E64
COPY_B = 0x5089
MIN_SIZE = 0x52AE

# Lure names in item-id order (ROM string table at file offset 0xCE375).
LURES = [
    "ポッパー", "スウィッシャー", "ペンシルベイト", "サスペンドミノー",
    "フローティングミノー", "ディープクランク", "シャロークランク",
    "バイブレーションＳ", "バイブレーションＬ", "スピナーベイト",
    "バズベイト", "パドルテイル", "クロー", "グラブ",
    "ストレートワーム", "スティックベイト",
]

# Lure color names in color-id order (ROM string table at file offset 0xA47CF).
COLORS = [
    "キンクロ", "ホットタイガー", "アユカラー", "オイカワ",
    "ウォーターメロン", "スモーク", "ライムチャート", "モーターオイル",
]


def xor_of(buf):
    x = 0
    for b in buf:
        x ^= b
    return x


def decode_name(raw11):
    """Decode the 11-byte name field: up to 5 SJIS chars, 0x0E end mark,
    unused pairs are the blank 81 51, last byte 0x00."""
    chars = []
    i = 0
    while i + 1 < len(raw11):
        pair = raw11[i:i + 2]
        if pair[0] == 0x0E or pair == b"\x81\x51":
            break
        try:
            chars.append(pair.decode("cp932"))
        except UnicodeDecodeError:
            chars.append("�")
        i += 2
    return "".join(chars)


def decode_record(raw12):
    kind, mode, size1, size2, lure, color, map_, day, period, weather = struct.unpack(
        "<BBHHBBBBBB", raw12)
    empty = all(b == 0 for b in raw12)
    return {
        "kind": kind,
        "mode_flags": f"0x{mode:02x}",
        "size1": size1,
        "size2": size2,
        "lure": None if empty and lure == 0 else lure,
        "lure_name": None if lure >= len(LURES) else LURES[lure],
        "color": color,
        "color_name": None if color >= len(COLORS) else COLORS[color],
        "map": map_,
        "day": day,
        "time_period": period,
        "weather": weather,
        "empty": empty,
    }


def decode_copy(data, base):
    status = data[base]
    body = data[base + 1:base + 1 + DATA_LEN]
    stored = data[base + 1 + DATA_LEN]
    checksum_ok = xor_of(data[base:base + 1 + DATA_LEN]) == stored

    name_raw = body[0x00:0x0B]
    slots_item = list(body[0x0C:0x0C + 48])
    slots_color = list(body[0x3C:0x3C + 48])
    owned = list(body[0x6C:0x6C + 16])

    def u16(at):
        return body[at] | (body[at + 1] << 8)

    mode = body[0x8C]
    records = [decode_record(bytes(body[0xF7 + i * 12:0xF7 + i * 12 + 12]))
               for i in range(20)]
    best = [decode_record(bytes(body[0x1E7 + i * 12:0x1E7 + i * 12 + 12]))
            for i in range(5)]

    return {
        "status": status,
        "status_meaning": {0: "erased", 1: "valid", 2: "not loadable"}.get(
            status, "unknown"),
        "checksum_stored": f"0x{stored:02x}",
        "checksum_ok": checksum_ok,
        "loadable": bool(checksum_ok and status == 1),
        "name": decode_name(bytes(name_raw)),
        "name_raw": name_raw.hex(" "),
        "box_setting": body[0x0B],
        "box_slots": [
            {"slot": i, "lure": it,
             "lure_name": None if it == 0xFF or it >= len(LURES) else LURES[it],
             "color": co,
             "color_name": None if co == 0xFF or co >= len(COLORS) else COLORS[co],
             "empty": it == 0xFF}
            for i, (it, co) in enumerate(zip(slots_item, slots_color))],
        "owned_colors": [
            {"lure": i, "lure_name": LURES[i], "mask": f"0x{m:02x}",
             "colors": [c for c in range(8) if m & (1 << c)]}
            for i, m in enumerate(owned)],
        "rod_flags": list(body[0x7C:0x7C + 4]),
        "flag_49cb": body[0x80],
        "equipped_rod": body[0x81],
        "equipped_lure": body[0x82],
        "equipped_lure_name": LURES[body[0x82]] if body[0x82] < len(LURES) else None,
        "equipped_color": body[0x83],
        "equipped_color_name": COLORS[body[0x83]] if body[0x83] < len(COLORS) else None,
        "equipped_rig": body[0x84],
        "box_cursor_mode": body[0x85],
        "box_cursor_slot": body[0x86],
        "box_count": body[0x87],
        "padding_4eed": list(body[0x88:0x8C]),
        "mode_flags": f"0x{mode:02x}",
        "mode": {"tournament": bool(mode & 0x80), "lecture": bool(mode & 0x40),
                 "contest": bool(mode & 0x20), "division": mode & 0x03},
        "contest_day": body[0x8D],
        "contest_wins": body[0x8E],
        "contest_in_progress": body[0x8F],
        "flag_49db": body[0x90],
        "day_value": body[0x91],
        "start_hour": body[0x92],
        "unused_49de": body[0x93],
        "weather": body[0x94],
        "map_point": body[0x95],
        "map_index": body[0x96],
        "time_slot": body[0x97],
        "best5_total": u16(0x98),
        "contest_total": u16(0x9A),
        "catches_this_outing": body[0x9C],
        "tournament_total": u16(0x9D),
        "byte_49ea": body[0x9F],
        "byte_49eb": body[0xA0],
        "unused_49ec_49f4": list(body[0xA1:0xAA]),
        "score_baseline": u16(0xAA),
        "tournament_cumulative": u16(0xAC),
        "unused_49f9": body[0xAE],
        "standings_10": [u16(0xAF + i * 2) for i in range(10)],
        "table_20": [u16(0xC3 + i * 2) for i in range(20)],
        "unused_4a36": u16(0xEB),
        "tournament_phase": u16(0xED),
        "won_flag": body[0xEF],
        "unlocked_lure": body[0xF0],
        "unused_4a3c": list(body[0xF1:0xF3]),
        "anim_state": list(body[0xF3:0xF7]),
        "catch_records": records,
        "best_catches": best,
    }


def parse_image(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) < MIN_SIZE:
        return {"file": path, "error": f"too small ({len(data)} bytes)",
                "valid": False}
    magic_ok = data[MAGIC_OFF:MAGIC_OFF + 8] == MAGIC
    copy_a = decode_copy(data, COPY_A)
    copy_b = decode_copy(data, COPY_B)
    present = bool(magic_ok and data[COPY_A] != 0 and data[COPY_B] != 0)
    # Loader (4000:ee08): needs presence, then a passing check; prefers A.
    # NOTE: the unpack routine always reads copy B (AX clobbered at 4000:ef52).
    chosen = ("A" if copy_a["loadable"]
              else ("B" if copy_b["loadable"] else None))
    return {
        "file": path,
        "magic_ok": magic_ok,
        "magic": data[MAGIC_OFF:MAGIC_OFF + 8].decode("ascii", "replace"),
        "present": present,
        "copy_a": copy_a,
        "copy_b": copy_b,
        "copies_identical": data[COPY_A:COPY_A + COPY_LEN] == data[COPY_B:COPY_B + COPY_LEN],
        "chosen_copy": chosen,
        "valid": bool(present and chosen is not None),
    }


def fix_image(src, dst):
    with open(src, "rb") as f:
        data = bytearray(f.read())
    if len(data) < MIN_SIZE:
        sys.exit(f"too small ({len(data)} bytes)")
    for base in (COPY_A, COPY_B):
        data[base + 1 + DATA_LEN] = xor_of(data[base:base + 1 + DATA_LEN])
    with open(dst, "wb") as f:
        f.write(data)
    print(f"wrote {dst}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_image(argv[2], argv[3])
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.exit("usage: parse_save.py <save file> [more files] | "
                 "parse_save.py --fix <in> <out>")
    results = [parse_image(p) for p in paths]
    print(json.dumps(results[0] if len(results) == 1 else results,
                     indent=2, ensure_ascii=False))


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
