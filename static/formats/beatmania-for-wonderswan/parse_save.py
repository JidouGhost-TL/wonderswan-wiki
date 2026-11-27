#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of beatmania for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""beatmania for WonderSwan save parser.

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

SRAM_SIZE = 32768
IEEP_SIZE = 128
MAGIC = b"Beat"

MODES = {0: "none", 1: "PRACTICE", 2: "NORMAL", 3: "EXPERT"}
CATEGORIES = {1: "PRACTICE/NORMAL", 2: "EXPERT odd courses",
              3: "EXPERT even courses", 4: "EXPERT course 5"}

# Owner-name descramble table prefix (ROM file offset 0xFE6FD8, used by
# e000:6fa6 to map ieep bytes to letter codes). Indices past the authentic
# prefix run into code bytes; the parser only trusts 0..42.
DESCRAMBLE_PREFIX = bytes.fromhex(
    "001e1e1e1e1e1e1e1e1e1e0102030405060708090a0b0c0d0e0f"
    "101112131415161718191a1b1d1e1e1e00")


def decode_letters(codes):
    """Letter codes (1-26 = A-Z, 27 = symbol, 0 = undocumented) to text."""
    out = []
    for c in codes:
        if 1 <= c <= 26:
            out.append(chr(64 + c))
        elif c == 27:
            out.append("*")
        else:
            out.append(f"<{c}>")
    return "".join(out)


def pct(count, notes):
    """Game's percentage formula (e000:6b46/6d83): round half up, cap 100."""
    if notes == 0 or count >= notes:
        return 100
    q, r = divmod(count * 100, notes)
    if r * 2 >= notes:
        q += 1
    return min(q, 100)


def grade_for(total, category=1, course=0):
    if category != 1 and course == 5:
        total //= 2
    return 7 - min(total // 50000, 7)


def parse_ranking(data, base):
    rows = []
    for r in range(3):
        o = base + r * 0x12
        name = bytes(data[o:o + 4])
        score = struct.unpack_from("<I", data, o + 4)[0]
        judge = list(struct.unpack_from("<4H", data, o + 8))
        rows.append({
            "name_codes": list(name),
            "name": decode_letters(name),
            "score": score,
            "judge_great_good_bad_poor": judge,
            "grade": data[o + 0x10],
            "mark_link_or_expert34": data[o + 0x11],
        })
    return rows


def parse_sram(data):
    u16 = lambda o: struct.unpack_from("<H", data, o)[0]
    u32 = lambda o: struct.unpack_from("<I", data, o)[0]
    magic = bytes(data[0x02:0x06])
    valid = magic == MAGIC

    stage_judge = [[u16(0xD4 + s * 8 + j * 2) for j in range(4)]
                   for s in range(10)]
    # consistency rechecks of the game's own formulas; only meaningful once
    # a stage result was recorded (fresh saves hold zeros, not formula output)
    has_result = u16(0xA2) != 0
    notes0 = sum(stage_judge[0])
    recomputed = {
        "stage_notes_eq_sum": (u16(0xA2) == notes0) if has_result else "n/a",
        "stage_percents_eq_formula": (
            [u16(0xC0 + j * 2) for j in range(4)] == [
                pct(stage_judge[0][j], notes0) for j in range(4)]
            if has_result else "n/a"),
        "grade_eq_formula": (data[0xAC] == grade_for(u32(0xA4),
                                                    data[0x21C] or 1,
                                                    data[0x96])
                             if has_result else "n/a"),
    }

    unused_nonzero = [i for i in range(0x21E, SRAM_SIZE) if data[i]]
    return {
        "medium": "cart SRAM",
        "size": len(data),
        "valid": valid,
        "checksum_ok": True,
        "checksum_note": "no checksum stored; validity = magic only",
        "blocks": [{"name": "sram", "range": "0x0000-0x7FFF",
                    "checksum_ok": True,
                    "note": "no checksum stored; validity = magic only"}],
        "magic": {"raw": magic.hex(), "text": magic.decode("ascii", "replace")},
        "options": {"a_0_2": data[0x80], "b_0_1": data[0x81],
                    "c_0_1": data[0x82], "d_0_2": data[0x83]},
        "songs_unlocked_bits": f"0x{u16(0x84):04x}",
        "songs_unlocked_list": [n + 1 for n in range(16)
                                if u16(0x84) >> n & 1],
        "extras_unlocked_bits": f"0x{u16(0x86):04x}",
        "extra_unlock_flag": data[0x8A],
        "practice_progress": data[0x8B],
        "link_state": data[0x8C],
        "clear_expert_c1": data[0x8E],
        "clear_expert_c2": data[0x8F],
        "clear_normal": data[0x90],
        "link_clear": data[0x91],
        "continue_chosen": data[0x92],
        "stage_in_progress": data[0x93],
        "link_session": data[0x94],
        "game_mode": {"value": data[0x95],
                      "name": MODES.get(data[0x95], "??")},
        "continue_offered": data[0x95] != 0,
        "course": data[0x96],
        "play_type": data[0x97],
        "current_song": data[0x98],
        "current_stage": data[0x99],
        "final_stage": data[0x9B],
        "songs_cleared_this_game_bits": f"0x{u16(0x9C):04x}",
        "stage_score": u32(0x9E),
        "stage_notes": u16(0xA2),
        "total_score": u32(0xA4),
        "total_before_stage": u32(0xA8),
        "grade": data[0xAC],
        "ranking_place": data[0xAD],
        "game_notes": u16(0xAE),
        "game_judge_great_good_bad_poor": list(struct.unpack_from("<4H", data, 0xB0)),
        "game_percent_great_good_bad_poor": list(struct.unpack_from("<4H", data, 0xB8)),
        "stage_percent_great_good_bad_poor": list(struct.unpack_from("<4H", data, 0xC0)),
        "stage_song": list(data[0xC8:0xD2]),
        "stage_judge_great_good_bad_poor": stage_judge,
        "ranking_normal": parse_ranking(data, 0x12C),
        "ranking_expert_odd": parse_ranking(data, 0x162),
        "ranking_expert_even": parse_ranking(data, 0x198),
        "ranking_expert_c5": parse_ranking(data, 0x1CE),
        "song_available": list(data[0x204:0x212]),
        "extra_available": list(data[0x212:0x217]),
        "entered_name_codes": list(data[0x217:0x21B]),
        "entered_name": decode_letters(data[0x217:0x21B]),
        "song_list_ready": data[0x21B],
        "ranking_category": {"value": data[0x21C],
                             "name": CATEGORIES.get(data[0x21C], "none/unknown")},
        "link_flag": data[0x21D],
        "has_stage_result": has_result,
        "recomputed_consistent": recomputed,
        "unknown_gaps": {
            "0x0000": bytes(data[0x00:0x02]).hex(),
            "0x0006_0x007F": "zero" if all(b == 0 for b in data[0x06:0x80])
            else data[0x06:0x80].hex(),
            "0x0088": f"0x{u16(0x88):04x}",
            "0x008D": data[0x8D],
            "0x009A": data[0x9A],
            "0x00D2": f"0x{u16(0xD2):04x}",
            "0x0124": bytes(data[0x124:0x12C]).hex(),
        },
        "unused_nonzero_offsets": [hex(i) for i in unused_nonzero],
    }


def parse_ieep(data):
    words = list(struct.unpack("<64H", data))
    raw = bytes(data[60:64])
    codes = [DESCRAMBLE_PREFIX[b] if b < len(DESCRAMBLE_PREFIX) else None
             for b in raw]
    return {
        "medium": "internal EEPROM (console owner profile; game never writes it)",
        "size": len(data),
        "valid": len(data) == IEEP_SIZE,
        "checksum_ok": True,
        "checksum_note": "game stores no checksum here (read-only for this title)",
        "blocks": [{"name": "ieep", "range": "0x00-0x7F",
                    "checksum_ok": True,
                    "note": "game never writes ieep; nothing to verify"}],
        "name_words_30_37": [f"0x{w:04x}" for w in words[30:38]],
        "name_raw_bytes_60_63": raw.hex(),
        "name_descrambled_codes": codes,
        "owner_name_guess": decode_letters([c for c in codes
                                            if c is not None]),
    }


def decode_image(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) == SRAM_SIZE:
        result = parse_sram(data)
    elif len(data) == IEEP_SIZE:
        result = parse_ieep(data)
    else:
        result = {"medium": "unknown",
                  "size": len(data),
                  "valid": False,
                  "checksum_ok": False,
                  "error": f"expected {SRAM_SIZE} (sram) or {IEEP_SIZE} (ieep) bytes"}
    result["file"] = path
    return result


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
    if len(argv) < 2 or argv[1].startswith("--"):
        print(__doc__.strip())
        return 2
    results = [decode_image(p) for p in argv[1:]]
    if len(results) == 1:
        print(json.dumps(results[0], indent=2))
    else:
        print(json.dumps({r["file"]: r for r in results}, indent=2))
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
