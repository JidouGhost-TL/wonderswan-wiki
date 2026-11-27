#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Ou-chan no Oekaki Logic, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode an Ou-chan no Oekaki Logic (WonderSwan) cartridge-EEPROM save image.

The save is a 2048-byte raw image of a 16Kbit serial EEPROM. The game only
ever addresses even 16-bit words, so live data sits at chip bytes 4k..4k+1
and bytes 4k+2..4k+3 are always zero. There is no checksum; integrity is an
"OEKAKI" text marker written last on every save (see the save map page on the wiki).
Standard library only, Python 3.11+.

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
MAGIC = b"OEKAKI"

CATS = [
    {"name": "\u521d\u7d1a", "base": 0, "count": 89},
    {"name": None, "base": 89, "count": 90},
    {"name": None, "base": 179, "count": 70},
    {"name": None, "base": 249, "count": 51},
]
STORY = {"base": 300, "count": 72}

MARK_LABEL = {0: "empty", 1: "cross", 2: "dot", 3: "filled"}


def w(data, game_word):
    """Read game word number `game_word` (chip byte offset = 2 * word)."""
    off = 2 * game_word
    return struct.unpack_from("<H", data, off)[0]


def bcd_mmss(word):
    """Decode a BCD mm:ss word; return (text, seconds) or (None, None) for blank."""
    if word == 0xFFFF:
        return None, None
    digits = [(word >> s) & 0xF for s in (12, 8, 4, 0)]
    if any(d > 9 for d in digits):
        return "invalid#%04x" % word, None
    mm = digits[0] * 10 + digits[1]
    ss = digits[2] * 10 + digits[3]
    return "%02d:%02d" % (mm, ss), mm * 60 + ss


def decode_grid(data, first_word):
    """Unpack 53 game words (4-byte stride) into 15 rows x 25 cells of 0-3."""
    words = [w(data, first_word + 2 * k) for k in range(53)]
    cells = []
    for word in words:
        for s in range(8):
            cells.append((word >> (2 * s)) & 3)
    rows = [cells[r * 25:(r + 1) * 25] for r in range(15)]
    return rows, words


def parse(data):
    if len(data) != SIZE:
        raise ValueError("expected %d bytes, got %d" % (SIZE, len(data)))
    out = {}

    magic = bytes(data[0:2]) + bytes(data[4:6]) + bytes(data[8:10])
    out["magic"] = magic.decode("ascii", "replace")
    magic_ok = magic == MAGIC

    flags = w(data, 6)
    out["save_exists"] = {
        "raw": "0x%04x" % flags,
        "logic": bool(flags & 0x0001),
        "story": bool(flags & 0x0100),
    }

    s = w(data, 8)
    out["settings"] = {
        "raw": "0x%04x" % s,
        "bgm": (s >> 0) & 7,            # 0-5 tune, 6 = off
        "sound_effects": (s >> 3) & 3,  # 2 = off
        "clue_assist": (s >> 5) & 1,    # 0 = auto-mark on, 1 = off
        "resume_logic": bool(s & 0x0040),
        "resume_story": bool(s & 0x0080),
        "story_chapter": (s >> 8) & 0xF,  # 1-8
        "unused_high": (s >> 12) & 0xF,
    }

    bits = []
    for k in range(24):
        word = w(data, 10 + 2 * k)
        for b in range(16):
            bits.append((word >> b) & 1)
    cleared = [i for i, v in enumerate(bits) if v]
    cats = []
    for ci, c in enumerate(CATS):
        idx = [i - c["base"] for i in cleared
               if c["base"] <= i < c["base"] + c["count"]]
        cats.append({"category": ci, "name": c["name"], "count": c["count"],
                     "cleared": len(idx), "cleared_index": idx})
    sidx = [i - STORY["base"] for i in cleared
            if STORY["base"] <= i < STORY["base"] + STORY["count"]]
    cats.append({"category": 4, "name": "story", "count": STORY["count"],
                 "cleared": len(sidx), "cleared_index": sidx})
    out["cleared_puzzles"] = {"total_cleared": len(cleared), "categories": cats}

    def resume(puz_word, time_word, grid_word):
        p = w(data, puz_word)
        t, secs = bcd_mmss(w(data, time_word))
        rows, _ = decode_grid(data, grid_word)
        marks = [{"x": x, "y": y, "value": v, "mark": MARK_LABEL[v]}
                 for y in range(15) for x in range(25)
                 for v in (rows[y][x],) if v]
        return {
            "puzzle": {"category": p & 0xFF, "index": (p >> 8) & 0xFF},
            "clock": t, "clock_seconds": secs,
            "grid_rows": rows, "marks": marks,
        }

    out["resume_logic"] = resume(0x44, 0x46, 0x48)
    out["resume_story"] = resume(0xB2, 0xB4, 0xB6)

    best = []
    for k in range(300):
        t, secs = bcd_mmss(w(data, 0x120 + 2 * k))
        if t is not None:
            best.append({"puzzle": k, "time": t, "seconds": secs})
    out["best_times"] = {"with_time": len(best), "entries": best}

    v1, v2, v3, mins = (w(data, n) for n in (0x378, 0x37A, 0x37C, 0x37E))
    out["story_progress"] = {
        "map_cursor_column": v1,
        "map_cursor_row": v2,
        "chapter_seq": "0x%04x" % v3,
        "play_minutes": mins,
    }

    out["checksum_ok"] = magic_ok  # marker is the only protection; no checksum
    out["valid"] = magic_ok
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
        raise SystemExit("usage: parse_save.py <save file> [more files] | "
                         "--fix <in> <out>")
    results = {}
    for path in argv[1:]:
        try:
            results[path] = parse(open(path, "rb").read())
        except (OSError, ValueError) as e:
            results[path] = {"error": str(e), "valid": False,
                             "checksum_ok": False}
    if len(results) == 1:
        print(json.dumps(next(iter(results.values())), indent=2,
                         ensure_ascii=False))
    else:
        print(json.dumps(results, indent=2, ensure_ascii=False))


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
