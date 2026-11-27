#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Pro Mahjong Kiwame for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parse Pro Mahjong Kiwame (WonderSwan) cartridge SRAM saves.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

There is no checksum. --fix does nothing to the save data: it copies all
bytes unchanged, including invalid markers or inconsistent backup records.
Decode the file without --fix to inspect its validity. No repair is performed.

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIZE = 0x2000  # 8 KB cartridge SRAM (files may be padded to 32 KB)

# Game character codes (u16le) -> Unicode. Only 0x0030 is confirmed (screenshot
# shows the name as four identical kana; that kana is na).
CHARS = {0x0000: "", 0x0030: "\u306a"}  # 0x0030 = na

# Wall tile codes: 01-09 manzu 1-9, 11-19 pinzu, 21-29 souzu, 31-37 honours.
HONOURS = {0x31: "E", 0x32: "S", 0x33: "W", 0x34: "N",
            0x35: "Wh", 0x36: "G", 0x37: "R"}


def bcd_be(b):
    """Big-endian BCD bytes -> int, or None if any nibble > 9."""
    v = 0
    for x in b:
        hi, lo = x >> 4, x & 15
        if hi > 9 or lo > 9:
            return None
        v = v * 100 + hi * 10 + lo
    return v


def bcd1(x):
    return None if (x >> 4) > 9 or (x & 15) > 9 else (x >> 4) * 10 + (x & 15)


def tile(code):
    if 0x01 <= code <= 0x09:
        return f"m{code}"
    if 0x11 <= code <= 0x19:
        return f"p{code - 0x10}"
    if 0x21 <= code <= 0x29:
        return f"s{code - 0x20}"
    return HONOURS.get(code, f"?{code:02x}")


def name4(raw):
    codes = struct.unpack(f"<{len(raw) // 2}H", raw)
    text = "".join(CHARS.get(c, f"[U+{c:04X}]") for c in codes)
    return {"codes": [f"{c:04x}" for c in codes], "text": text}


def scores4(raw):
    out = []
    for i in range(4):
        v = bcd_be(raw[i * 3:i * 3 + 3])
        out.append(v * 100 if v is not None else None)
    return out


def slot(d, base, label):
    """Decode one 0x300 suspend slot (snapshot + turn log)."""
    flag = d[base]
    snap = {
        "game_step": d[base + 1],
        "opponents": list(d[base + 2:base + 5]),
        "random_1": d[base + 5],
        "random_2": d[base + 6],
        "seat_order": list(d[base + 7:base + 11]),
        "match_setting_012e": d[base + 11],
        "match_type": d[base + 12],
        "scores_at_hand_start": scores4(d[base + 13:base + 25]),
        "round_bytes_0127_0129": list(d[base + 25:base + 28]),
        "hand_0484": d[base + 28],
        "hand_048a_048b": list(d[base + 29:base + 31]),
        "hand_04a6": d[base + 31],
        "hand_04ea": d[base + 32],
        "hand_012f_0132": list(d[base + 33:base + 37]),
        "hand_04e9": d[base + 37],
    }
    wall = d[base + 0x26:base + 0x26 + 136]
    end_mark = d[base + 0x26 + 136]
    # Turn log: 8-byte records from slot+0xAF until FFFF terminator.
    recs = []
    off = base + 0xAF
    log_end = min(base + 0x300, len(d))  # replay slot (1E00) ends at the chip end
    ok = True
    while True:
        if off + 1 >= log_end:
            ok = False
            break
        if d[off] == 0xFF and d[off + 1] == 0xFF:
            term = off
            break
        recs.append(list(d[off:off + 8]))
        off += 8
    else:
        term = off
    return {
        "label": label,
        "offset": f"{base:04x}",
        "suspend_valid": flag,
        "snapshot": snap,
        "wall": [tile(c) for c in wall],
        "wall_end_mark": f"{end_mark:02x}",
        "wall_end_ok": end_mark == 0xFF,
        "turn_log": recs,
        "turn_log_count": len(recs),
        "turn_log_terminator": f"{term:04x}" if ok else None,
        "turn_log_ok": ok,
    }


def tip_pages(d):
    return [i + 1 for i in range(100) if d[0x15 + i] == 1]


def parse(path):
    with open(path, "rb") as f:
        raw = f.read()
    if len(raw) < SIZE:
        raise ValueError(f"{path}: only {len(raw)} bytes, need {SIZE}")
    d = raw[:SIZE]
    magic = d[0:2]
    valid = magic == b"KW"
    tip_raw = list(d[0x15:0x15 + 100])
    kept_titles = []
    for s in range(4):
        kept_titles.append(name4(d[0x7D + 16 * s:0x7D + 16 * s + 16]))
    best = {}
    for i, off in enumerate((0x0C, 0x0E)):
        v = bcd_be(d[off:off + 2])
        best["AB"[i]] = v * 100 if v is not None else None
    pend = {}
    for i, off in enumerate((0x139, 0x13C)):
        pend["AB"[i]] = {"flag": f"{d[off]:02x}",
                         "score": (lambda v: v * 100 if v is not None else None)(
                             bcd_be(d[off + 1:off + 3]))}
    doc = {
        "file": path,
        "valid": valid,
        "checksum_ok": True,  # no checksum on this cartridge; validity is the magic
        "checksum_note": "none: save is protected by the magic 'KW' only",
        "magic": magic.decode("ascii", "replace"),
        "player_name": name4(d[0x02:0x0A]),
        "player_level_raw": d[0x0A],
        "player_level": d[0x0A] + 1,
        "level_progress": d[0x0B],
        "best_scores": best,
        "record2_AB": list(d[0x10:0x12]),
        "record3_AB": list(d[0x12:0x14]),
        "option_0014": d[0x14],
        "tip_pages_seen": tip_pages(d),
        "tip_pages_raw_non01": [[f"{0x15 + i:04x}", b] for i, b in enumerate(tip_raw)
                                if b not in (0, 1)],
        "kept_slot_status": list(d[0x79:0x7D]),
        "kept_slot_titles": kept_titles,
        "table_A_00bd": [f"{v:04x}" for v in struct.unpack("<6H", d[0xBD:0xC9])],
        "table_B_00c9": [f"{v:04x}" for v in struct.unpack("<6H", d[0xC9:0xD5])],
        "unknown_00d5_nonzero": [[f"{i:04x}", d[i]] for i in range(0xD5, 0x119)
                                 if d[i] != 0],
        "last_menu_choice_AB": list(d[0x119:0x11B]),
        "setting_011b": d[0x11B],
        "setting_011c": d[0x11C],
        "unknown_011d": d[0x11D],
        "progress_011e": list(d[0x11E:0x120]),
        "progress_0120": list(d[0x120:0x122]),
        "progress_0122": list(d[0x122:0x124]),
        "progress_0124": d[0x124],
        "turn_counter_A": {"raw": f"{d[0x125]:02x}", "turn": bcd1(d[0x125])},
        "turn_counter_B": {"raw": f"{d[0x126]:02x}", "turn": bcd1(d[0x126])},
        "match_block_A1": [f"{v:04x}" for v in struct.unpack("<4H", d[0x127:0x12F])],
        "match_block_B1": [f"{v:04x}" for v in struct.unpack("<4H", d[0x12F:0x137])],
        "match_byte_AB_0137": list(d[0x137:0x139]),
        "pending_best": pend,
        "record2_pending": list(d[0x13F:0x143]),
        "record3_pending": list(d[0x143:0x147]),
        "match_scores_A": scores4(d[0x147:0x153]),
        "match_state_A": list(d[0x153:0x157]),
        "match_byte_A_0157": d[0x157],
        "unknown_0158": d[0x158],
        "match_scores_B": scores4(d[0x159:0x165]),
        "match_state_B": list(d[0x165:0x169]),
        "match_bytes_B_0169": list(d[0x169:0x16B]),
        "match_byte_AB_016b": list(d[0x16B:0x16D]),
        "value_pair_016d": list(d[0x16D:0x16F]),
        "flag_016f": d[0x16F],
        "seat_value_0170": d[0x170],
        "opponent_data_A": list(d[0x171:0x177]),
        "opponent_data_B": list(d[0x177:0x17D]),
        "unknown_017d_nonzero": [[f"{i:04x}", d[i]] for i in range(0x17D, 0x200)
                                 if d[i] != 0],
        "suspend_A": slot(d, 0xC00, "type A match"),
        "suspend_B": slot(d, 0xF00, "type B match"),
        "kept_hands": [slot(d, b, f"kept hand {n + 1}")
                       for n, b in enumerate((0x1200, 0x1500, 0x1800, 0x1B00))],
        "replay_slot": slot(d, 0x1E00, "kept-hand replay"),
    }
    return doc


def main(argv):
    if len(argv) > 1 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in> <out>", file=sys.stderr)
            return 2
        # No checksum exists: preserve markers, backups and all other bytes.
        with open(argv[2], "rb") as source:
            data = source.read()
        with open(argv[3], "wb") as target:
            target.write(data)
        print("No checksum; save data copied unchanged.")
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        sys.stderr.write(__doc__ + "\n")
        return 2
    docs = [parse(p) for p in argv[1:]]
    json.dump(docs[0] if len(docs) == 1 else docs, sys.stdout, indent=2,
              ensure_ascii=False)
    sys.stdout.write("\n")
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
