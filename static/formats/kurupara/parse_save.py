#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kurupara!, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Kurupara! cartridge-EEPROM image.

The game uses a 16Kbit (2048 byte / 1024 word) serial EEPROM, accessed one
16-bit little-endian word at a time. Only words 0x00-0x20 carry save data;
words 0x21-0x3FF are never used (the erase loops zero words 0x00-0x22).

Layout (word address -> byte offset = word*2), from boot loader/init
at ROM 5000:0000 and the runtime accessors (see the save map page on the wiki):

word 0x00  magic 0x1911 (byte 0x00=0x11, 0x01=0x19)
  words 0x01-0x05  five option-derived constants (defaults 16/32/64/128/2)
  word 0x06  lo=[opt_cycle 0-5], hi=[opt_toggle 0/1]
  word 0x07  problem-collection progress: current problem number 1-80
  words 0x08-0x0C  five high scores (200/150/100/50/30)
  words 0x0D-0x11  attribute byte pairs for the five scores
  word 0x12  rank-exam certificate: rank index 0-17 (18 plates)
  words 0x13-0x19  rank-exam stats (unknown semantics, all zero in saves seen)
  words 0x1A-0x1E  rank-exam holder name: 5 x Shift-JIS characters
  word 0x1F  rank-exam field (unknown semantics; boot requires <= 18)
  word 0x20  exam/chapter progress: highest tier cleared 0-3

Protection: NO checksum. Boot accepts the save iff magic==0x1911,
progress<=80, word0x12<=18 and word0x1F<=18 (all SIGNED comparisons, JLE).
Any failure re-initializes every word to defaults (5000:001B).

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

SIZE = 2048  # 16Kbit EEPROM
MAGIC = 0x1911
N_PROBLEMS = 80
N_RANKS = 18
N_SCORES = 5

DEFAULTS = {
    0x00: 0x1911, 0x01: 0x10, 0x02: 0x20, 0x03: 0x40, 0x04: 0x80, 0x05: 0x02,
    0x06: 0x0100, 0x07: 0x0001,
    0x08: 0xC8, 0x09: 0x96, 0x0A: 0x64, 0x0B: 0x32, 0x0C: 0x1E,
    0x0D: 0x0205, 0x0E: 0x0006, 0x0F: 0x0202, 0x10: 0x0100, 0x11: 0x0003,
    0x12: 0x0000, 0x13: 0x0000, 0x14: 0x0000, 0x15: 0x0000,
    0x16: 0x0000, 0x17: 0x0000, 0x18: 0x0000, 0x19: 0x0000,
    0x1A: 0x0000, 0x1B: 0x0000, 0x1C: 0x0000, 0x1D: 0x0000,
    0x1E: 0x0000, 0x1F: 0x0000, 0x20: 0x0000,
}


def as_i16(u):
    return u - 0x10000 if u >= 0x8000 else u


def decode_name(raw10: bytes):
    """5 x 2-byte Shift-JIS chars (bytes 0x34-0x3D)."""
    try:
        text = raw10.decode("cp932")
    except Exception:
        text = raw10.decode("cp932", errors="replace")
    return {"raw_hex": raw10.hex(" "), "text": text.replace("\x00", "")}


def parse_image(data: bytes, name="<input>"):
    if len(data) != SIZE:
        raise ValueError(f"{name}: expected {SIZE} bytes, got {len(data)}")
    words = list(struct.unpack("<1024H", data))

    def w(a):
        return words[a]

    magic_ok = w(0x00) == MAGIC
    # Boot uses SIGNED word compares (CMP + JLE): mirror that exactly.
    progress_ok = as_i16(w(0x07)) <= N_PROBLEMS
    rankidx_ok = as_i16(w(0x12)) <= 0x12
    rankf_ok = as_i16(w(0x1F)) <= 0x12
    valid = magic_ok and progress_ok and rankidx_ok and rankf_ok

    scores = []
    for i in range(N_SCORES):
        attr = w(0x0D + i)
        scores.append({
            "score": w(0x08 + i),
            "attr0": attr & 0xFF,
            "attr1": (attr >> 8) & 0xFF,
        })

    nondefault = sorted(a for a, v in DEFAULTS.items() if w(a) != v)
    used_tail = [(0x12 + i, w(0x12 + i)) for i in range(14)]
    stray = [(a, v) for a, v in enumerate(words)
             if a > 0x20 and v != 0]

    return {
        "file": name,
        "size": len(data),
        "valid": valid,
        "checksum_ok": None,  # no checksum in this format; see validity below
        "validity": {
            "magic": {"addr": 0, "value": f"{w(0x00):#06x}", "ok": magic_ok},
            "progress_le_80": {"addr": 7, "value": w(0x07),
                               "signed_value": as_i16(w(0x07)), "ok": progress_ok},
            "rank_index_le_18": {"addr": 0x12, "value": w(0x12),
                                 "signed_value": as_i16(w(0x12)), "ok": rankidx_ok},
            "rank_field_1f_le_18": {"addr": 0x1F, "value": w(0x1F),
                                    "signed_value": as_i16(w(0x1F)), "ok": rankf_ok},
        },
        "magic": f"{w(0x00):#06x}",
        "options": {"words_1_5": [w(1), w(2), w(3), w(4), w(5)]},
        "option_cycle_0_5": w(0x06) & 0xFF,
        "option_toggle": (w(0x06) >> 8) & 0xFF,
        "progress_problem_1_80": w(0x07),
        "high_scores": scores,
        "rank_index_0_17": w(0x12),
        "rank_stats_0x13_0x19": [w(a) for a in range(0x13, 0x1A)],
        "rank_name": decode_name(data[0x34:0x3E]),
        "rank_field_0x1f": w(0x1F),
        "stage_progress_0_3": w(0x20),
        "nondefault_words": [f"{a:#04x}" for a in nondefault],
        "rank_block_words_0x12_0x1f": [
            {"addr": f"{a:#04x}", "value": f"{v:#06x}"} for a, v in used_tail],
        "nonzero_beyond_word_0x20": [
            {"addr": f"{a:#06x}", "value": f"{v:#06x}"} for a, v in stray],
    }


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
        print(__doc__.strip().splitlines()[-4:])
        print("usage: parse_save.py <save.eeprom> [more ...] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    rc = 0
    for path in argv[1:]:
        try:
            with open(path, "rb") as f:
                data = f.read()
            print(json.dumps(parse_image(data, path), indent=2,
                             ensure_ascii=False))
        except Exception as e:
            print(f"{path}: ERROR {e}", file=sys.stderr)
            rc = 1
    return rc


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
