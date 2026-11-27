#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digital Monster Card Game, Ver. WonderSwan Color, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parse Digital Monster Card Game (WonderSwan Color) cart EEPROM saves.

The game keeps one 2KB file in the cartridge 93C86 EEPROM (16-bit words,
little-endian). There is no checksum: validity = magic word 0x1452 at word 0
and end marker 0x0710 at word 0x1a0 (byte 0x340). Internal (console) EEPROM
is never touched by the game.

Std library only, Python 3.11+.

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
MAGIC = 0x1452
ENDMARK = 0x0710

# Deck-name character codes with confirmed readings (from the profile screen
# showing the starter deck as Guilmon Deck; game-internal table otherwise).
KNOWN_KANA = {0x89: "\u30ae", 0x79: "\u30eb", 0x73: "\u30e2", 0x7e: "\u30f3"}


def u16(d, off):
    return struct.unpack_from("<H", d, off)[0]


def decode_name(codes):
    out = ""
    for c in codes:
        if c == 0:
            break
        out += KNOWN_KANA.get(c, "<U+%04X>" % c)
    return out


def parse(path):
    with open(path, "rb") as f:
        d = f.read()
    res = {"file": path, "size": len(d)}
    if len(d) != SIZE:
        res.update({"valid": False, "checksum_ok": True, "checksum": "none",
                    "error": "expected %d bytes, got %d" % (SIZE, len(d))})
        return res
    magic = u16(d, 0x000)
    endmark = u16(d, 0x340)
    markers_ok = (magic == MAGIC and endmark == ENDMARK)

    flags = d[0x006:0x026]
    counts = d[0x026:0x126]
    found = [i for i in range(256) if (flags[i // 8] >> (i % 8)) & 1]
    # bit 0 is never set (set_card_found returns early for card 0); card 0
    # count is always 0 in practice, so flags must equal nonzero counts.
    flag_consistent = all(((flags[i // 8] >> (i % 8)) & 1) == (1 if counts[i] else 0)
                          for i in range(256))
    nonzero_counts = {i: counts[i] for i in range(256) if counts[i]}

    decks = []
    for s in range(8):
        base = 0x126 + 0x34 * s
        codes = [u16(d, base + 2 + 2 * i) for i in range(10)]
        decks.append({
            "slot": s + 1,
            "pad0": d[base],
            "state": d[base + 1],
            "state_meaning": {0: "empty", 2: "story battle deck"}.get(
                d[base + 1], "unknown(%d)" % d[base + 1]),
            "name_codes": ["0x%04x" % c for c in codes],
            "name": decode_name(codes),
            "cards": list(d[base + 0x16:base + 0x34]),
        })

    wins = list(d[0x2D8:0x2F2])
    losses = list(d[0x2F2:0x30C])
    story = {
        "story_started": d[0x2D4],
        "unk_0x2d5": d[0x2D5],
        "story_resume_point": "0x%04x" % u16(d, 0x2D6),
        "wins_per_opponent": wins,
        "losses_per_opponent": losses,
        "total_wins": sum(wins),
        "total_losses": sum(losses),
        "total_battles": sum(wins) + sum(losses),
        "opponent_unlocked": list(d[0x30C:0x324]),
        "story_event_pending": d[0x324],
        "story_gate_flags": list(d[0x325:0x329]),
        "story_position": "0x%04x" % u16(d, 0x329),
        "story_chapter": d[0x32B],
        "link_words_0x32c": ["0x%04x" % u16(d, 0x32C + 2 * i) for i in range(4)],
        "story_selector": d[0x334],
        "unk_0x335": list(d[0x335:0x338]),
        "story_mode_step": d[0x338],
        "battle_outcome_saved": d[0x339],
        "battle_setup_a": d[0x33A],
        "battle_flag_0x33b": d[0x33B],
        "battle_setup_b": d[0x33C],
        "unk_0x33d": list(d[0x33D:0x340]),
    }

    res.update({
        "magic": "0x%04x" % magic,
        "magic_ok": magic == MAGIC,
        "header_stamp_lo": "0x%04x" % u16(d, 0x002),
        "header_change_counter": d[0x004],
        "header_stamp_hi": d[0x005],
        "card_found_flags": {
            "count": len(found),
            "cards": found,
            "consistent_with_counts": flag_consistent,
        },
        "card_counts": {
            "total_copies": sum(counts),
            "distinct": len(nonzero_counts),
            "max_copies": max(counts),
            "nonzero": nonzero_counts,
        },
        "decks": decks,
        "option_toggle_0x2c6": d[0x2C6],
        "unused_0x2c7": d[0x2C7],
        "menu_work_list": ["0x%04x" % u16(d, 0x2C8 + 2 * i) for i in range(6)],
        "story": story,
        "end_marker": "0x%04x" % endmark,
        "end_marker_ok": endmark == ENDMARK,
        "unused_zero_0x342_0x7f7": all(b == 0 for b in d[0x342:0x7F8]),
        "extra_words_0x7f8": ["0x%04x" % u16(d, 0x7F8 + 2 * i) for i in range(4)],
        # No checksum algorithm exists; integrity = the two marker words.
        "checksum": "none",
        "checksum_ok": True,
        "markers_ok": markers_ok,
        "valid": markers_ok and len(d) == SIZE,
    })
    return res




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
    args = [a for a in argv[1:] if not a.startswith("-")]
    if not args or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return 0 if args else 1
    for i, path in enumerate(args):
        if i:
            print()
        try:
            print(json.dumps(parse(path), indent=2))
        except OSError as e:
            print(json.dumps({"file": path, "valid": False,
                              "error": str(e)}, indent=2))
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
