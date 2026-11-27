#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Mahjong Touryuumon, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Decode a Mahjong Touryuumon cartridge SRAM image to JSON.

The save lives at SRAM 0x7E00-0x7FFD (see save.h). Validity = magic "MS".
There is no checksum, so checksum_ok is always true.
Stdlib only, Python 3.11+.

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
import unicodedata

RULE_NAMES = ["editable", "kuitan", "sanrenkou", "tsumo_pinfu", "ippatsu",
              "south_noten", "dobon", "west_round", "two_han_min", "ura_dora",
              "kan_ura", "uma", "start_points", "pad"]
SET_NAMES = ["tournament", "free", "set2", "versus"]
REC_NAMES = ["free", "tournament", "versus", "versus_total"]
UMA = {0: "none", 1: "5-10", 2: "1-2", 3: "1-3"}
START_PTS = {0: 25000, 1: 26000, 2: 27000, 3: 30000}
# tournament t unlocks these opponents (code 4000:55ef); flag i = opponent 9+i
TOUR_UNLOCKS = {0: [13, 14, 15], 1: [16, 17, 18, 19], 2: [10, 11, 12],
                3: [20, 21, 22], 4: [23, 24], 5: [9]}


def decode_name(words):
    """6 x u16le -> (display string, raw hex list). 0xFF+halfwidth-katakana
    byte is shown by the game as hiragana; 0 words are padding."""
    raw = [f"{w:04x}" for w in words]
    out = []
    for w in words:
        if w == 0:
            continue
        hi, lo = w >> 8, w & 0xFF
        if hi == 0xFF and 0xA1 <= lo <= 0xDF:
            kata = unicodedata.normalize("NFKC", chr(lo - 0xA1 + 0xFF61))
            cp = ord(kata)
            out.append(chr(cp - 0x60) if 0x30A1 <= cp <= 0x30F6 else kata)
        else:
            out.append(f"[{w:04X}]")
    return "".join(out), raw


def parse_record(buf):
    games, hands = struct.unpack_from("<HH", buf, 0)
    p1, p2, p3, p4 = struct.unpack_from("<BBBB", buf, 4)
    total, best = struct.unpack_from("<hh", buf, 8)
    (won,) = struct.unpack_from("<H", buf, 12)
    beat, lost = struct.unpack_from("<BB", buf, 14)
    return {
        "games": games, "hands": hands,
        "place1": p1, "place2": p2, "place3": p3, "place4": p4,
        "score_total": total, "score_best": best, "hands_won": won,
        "beat_seat3": beat, "lost_seat3": lost,
        "avg_score": (total * 1000 / games) if games else None,
        "win_rate": (won * 10000 / hands / 100) if hands else None,
    }


def parse_rules(buf):
    r = dict(zip(RULE_NAMES, struct.unpack_from("<14B", buf, 0)))
    r["uma_text"] = UMA.get(r["uma"], "?")
    r["start_points_text"] = START_PTS.get(r["start_points"], "?")
    return r


def parse_file(buf):
    name_words = struct.unpack_from("<6H", buf, 0)
    name, name_raw = decode_name(name_words)
    (money,) = struct.unpack_from("<I", buf, 12)
    games_total, in_use = struct.unpack_from("<HH", buf, 16)
    rules = {n: parse_rules(buf[20 + i * 14:]) for i, n in enumerate(SET_NAMES)}
    recs = {n: parse_record(buf[76 + i * 16:]) for i, n in enumerate(REC_NAMES)}
    unlocks = list(struct.unpack_from("<16B", buf, 140))
    vwords = struct.unpack_from("<6H", buf, 152)
    vname, vname_raw = decode_name(vwords)
    return {
        "in_use": in_use, "name": name, "name_raw": name_raw,
        "money": money, "money_man": money, "games_total": games_total,
        "rules": rules, "records": recs,
        "unlocks": unlocks,
        "unlocked_opponents": [9 + i for i, f in enumerate(unlocks) if f],
        "versus_name": vname, "versus_name_raw": vname_raw,
    }


def parse_image(data, source="<input>"):
    ok_len = len(data) >= 0x7FFE
    magic = data[0x7E00:0x7E02].decode("ascii", "replace") if ok_len else ""
    magic_ok = magic == "MS"
    if not (ok_len and magic_ok):
        return {"source": source, "valid": False, "checksum_ok": True,
                "checksum_note": "no checksum in this format; validity = magic only",
                "magic": magic, "magic_ok": magic_ok}
    hdr = data[0x7E00:0x7E06]
    files = [parse_file(data[0x7E06 + i * 0xA8:]) for i in range(3)]
    return {
        "source": source, "valid": True, "checksum_ok": True,
        "checksum_note": "no checksum in this format; validity = magic only",
        "magic": magic, "magic_ok": True,
        "options": {"bgm": hdr[2], "se": hdr[3], "match_bgm": hdr[4],
                    "header_pad": hdr[5]},
        "files": files,
        "tail_unused": list(data[0x7FFE:0x8000]),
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
        sys.stderr.write(__doc__ + "\n")
        return 2
    out = [parse_image(open(p, "rb").read(), p) for p in argv[1:]]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2,
                     ensure_ascii=False))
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
