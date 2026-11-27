#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Nazo Ou Pocket, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Nazo Ou Pocket cartridge-EEPROM save image to JSON.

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

SIZE = 2048
MAGIC = 0x0710
FRAMES_PER_MIN = 4528  # 60 x ~75.47 Hz vertical blanks

GENRES = ["sports", "arts", "science", "society", "literature_history"]
CATS = 15


def pct(asked, correct):
    if asked == 0:
        return 0  # routine 4000:516c returns (correct*100)>>16 == 0 here
    return min(0xFFFF, correct * 100 // asked)


def parse(data, name=""):
    if len(data) != SIZE:
        return {"file": name, "valid": False, "error": f"size {len(data)}, want {SIZE}"}
    w = struct.unpack("<1024H", data)

    def quiz(i):
        asked, correct = w[i], w[i + 1]
        return {"asked": asked, "correct": correct, "percent": pct(asked, correct)}

    frames = w[0x17] | (w[0x18] << 16)
    minutes = frames // FRAMES_PER_MIN
    cats = [{"remaining": w[0x40 + 2 * n], "last_picked": w[0x40 + 2 * n + 1]}
            for n in range(CATS)]
    magic_ok = w[0x2A] == MAGIC
    unused_ok = (w[0x29] == 0 and all(v == 0 for v in w[0x2B:0x40])
                 and all(v == 0 for v in w[0x109:0x3FF]))
    out = {
        "file": name,
        "valid": bool(magic_ok),
        # No algebraic checksum exists; the marker word is the only integrity
        # check, so checksum_ok mirrors it (see the save map page on the wiki).
        "checksum_ok": bool(magic_ok),
        "magic": f"0x{w[0x2A]:04x}",
        "hp": w[0], "hp_max": w[1],
        "map_id": w[2], "area_id": w[3],
        "map_state": w[4], "flags_12a": w[5], "flags_7c4": w[6],
        "flag_130": w[7], "flags_7b2": w[8], "state_7ac": w[9],
        "flags_132": w[10], "count_136": w[11], "value_138": w[12],
        "story_flags": w[13],
        "item_11e": w[14], "item_120": w[15], "item_122_healing": w[16],
        "item_124": w[17], "mask_126": f"0x{w[18]:04x}",
        "state_7c2": w[19], "sages_count": w[20],
        "player_x": w[0x15], "player_y": w[0x16],
        "play_time_frames": frames,
        "play_time": f"{min(frames // FRAMES_PER_MIN // 60, 99)}:{min(frames // FRAMES_PER_MIN % 60, 59) if frames // FRAMES_PER_MIN // 60 < 100 else 59:02d}",
        "value_75e": w[0x19],
        "quiz": {g: quiz(0x1A + 2 * i) for i, g in enumerate(GENRES)},
        "stored_percent": {g: w[0x24 + i] for i, g in enumerate(GENRES)},
        "quiz_categories": cats,
        "quiz_cycle_flags": f"0x{w[0x103]:04x}",
        "quiz_cycle_once": f"0x{w[0x104]:04x}",
        "quiz_cycle_twice": f"0x{w[0x105]:04x}",
        "questions_seen": w[0x106],
        "clear_flag": w[0x107],
        "value_2d0": w[0x108],
        "clear_marker_word": f"0x{w[0xC8]:04x}",
        "unused_zero": bool(unused_ok),
        "test_word": w[0x3FF],
    }
    if minutes // 60 >= 100:  # game caps the display at 99:59
        out["play_time"] = "99:59"
    return out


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
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    res = [parse(open(p, "rb").read(), p) for p in argv[1:]]
    print(json.dumps(res[0] if len(res) == 1 else res, indent=2))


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
