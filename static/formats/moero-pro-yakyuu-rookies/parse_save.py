#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Moero!! Pro Yakyuu Rookies (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Moero!! Pro Yakyuu Rookies (WonderSwan) pennant-race saves.

Usage:
  python3 parse_save.py <save.sram> [more files]   decode raw SRAM image(s) to JSON
  python3 parse_save.py --fix <in.sram> <out.sram>  rewrite slot checksum(s)

A slot is valid iff its stored checksum equals the 16-bit sum of the
following 0x281 bytes AND is nonzero. See save.h for the full layout.
Standard library only.
"""

import json
import struct
import sys

SLOT_BASES = (0x0233, 0x0633, 0x0A33)
SLOT_USED = 0x283
CKSUM_LEN = 0x281

# Team letters read from the team-select screen (row 1: D G YB YS C T,
# row 2: H L BW M F BU); index order confirmed for 0 (default cursor + save)
# and 3 (opponent + linescore label), positional for the rest. Full names are
# the standard NPB clubs matching those abbreviations.
TEAMS = [
    (0, "D", "Chunichi Dragons"),
    (1, "G", "Yomiuri Giants"),
    (2, "YB", "Yokohama BayStars"),
    (3, "YS", "Yakult Swallows"),
    (4, "C", "Hiroshima Carp"),
    (5, "T", "Hanshin Tigers"),
    (6, "H", "Fukuoka Daiei Hawks"),
    (7, "L", "Seibu Lions"),
    (8, "BW", "Orix BlueWave"),
    (9, "M", "Chiba Lotte Marines"),
    (10, "F", "Nippon-Ham Fighters"),
    (11, "BU", "Kintetsu Buffaloes"),
]

POSITIONS = {1: "P", 2: "C", 3: "1B", 4: "2B", 5: "3B", 6: "SS", 7: "LF", 8: "CF", 9: "RF"}


def checksum_ok(data, base):
    stored = struct.unpack_from("<H", data, base)[0]
    computed = sum(data[base + 2:base + 2 + CKSUM_LEN]) & 0xFFFF
    return stored, computed, (stored == computed and stored != 0)


def expected_avg(ab, h):
    if ab == 0:
        return 0
    return min(h * 1000 // ab, 1000)


def expected_era(outs, er):
    if outs == 0:
        return None  # 9999 if the pitcher appeared, else 0; both seen
    return min(er * 2700 // outs, 9999)


def parse_table(data, base):
    """Parse a 35-record stats table at base. Returns (records, formulas_ok)."""
    records = []
    formulas_ok = True
    for i in range(35):
        w0, w1, w2, w3 = struct.unpack_from("<HHHH", data, base + i * 8)
        if i < 25:
            ok = w0 == expected_avg(w1, w2)
            records.append({"record": i, "kind": "batter", "avg": w0,
                            "ab": w1, "h": w2, "hr": w3, "avg_ok": ok})
        else:
            exp = expected_era(w1, w2)
            ok = (exp is None and w0 in (0, 9999)) or (exp is not None and w0 == exp)
            ok = ok and w3 == 0
            records.append({"record": i, "kind": "pitcher", "era": w0,
                            "outs": w1, "er": w2, "zero": w3, "era_ok": ok})
        formulas_ok = formulas_ok and ok
    return records, formulas_ok


def parse_slot(data, index):
    base = SLOT_BASES[index]
    stored, computed, ok = checksum_ok(data, base)
    team_idx = data[base + 2]
    team = {"index": team_idx, "letter": None, "name": None}
    for idx, letter, name in TEAMS:
        if idx == team_idx:
            team.update(letter=letter, name=name)
    own, own_ok = parse_table(data, base + 0x2B)
    opp, opp_ok = parse_table(data, base + 0x143)
    return {
        "index": index + 1,
        "base": f"0x{base:04x}",
        "checksum": {"stored": f"0x{stored:04x}", "computed": f"0x{computed:04x}",
                     "checksum_ok": stored == computed},
        "valid": ok,
        "team": team,
        "games_played": data[base + 3],
        "wins": data[base + 4],
        "reserved_05": data[base + 5],
        "day": data[base + 6],
        "same_opponent": data[base + 7],
        "batting_order": list(data[base + 0x08:base + 0x11]),
        "rest_of_roster": list(data[base + 0x11:base + 0x22]),
        "positions": [POSITIONS.get(p, f"#{p}") for p in data[base + 0x22:base + 0x2B]],
        "stats_own": own,
        "stats_own_formulas_ok": own_ok,
        "stats_opp": opp,
        "stats_opp_formulas_ok": opp_ok,
        "stamina_own": list(struct.unpack_from("<10H", data, base + 0x25B)),
        "stamina_opp": list(struct.unpack_from("<10H", data, base + 0x26F)),
    }


def parse_image(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) < 0x0E56:
        return {"file": path, "size": len(data), "valid": False,
                "note": "not a 32 KiB SRAM image (internal EEPROM is unused by this game)"}
    slots = [parse_slot(data, i) for i in range(3)]
    live_own, live_own_ok = parse_table(data, 0x0003)
    live_opp, live_opp_ok = parse_table(data, 0x011B)
    return {
        "file": path,
        "size": len(data),
        "slots": slots,
        "live_own": live_own,
        "live_own_formulas_ok": live_own_ok,
        "live_opp": live_opp,
        "live_opp_formulas_ok": live_opp_ok,
        "live_lineup": list(data[0x0E33:0x0E56]),
        "work": {"sram_0000_0002": list(data[0x0000:0x0003]),
                 "sram_0fde": data[0x0FDE],
                 "sram_10c1_10f6": list(data[0x10C1:0x10F7])},
        "valid": any(s["valid"] for s in slots),
    }


def fix_image(inp, outp):
    with open(inp, "rb") as f:
        data = bytearray(f.read())
    for base in SLOT_BASES:
        if len(data) >= base + 2 + CKSUM_LEN:
            s = sum(data[base + 2:base + 2 + CKSUM_LEN]) & 0xFFFF
            struct.pack_into("<H", data, base, s)
    with open(outp, "wb") as f:
        f.write(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_image(argv[2], argv[3])
        print(json.dumps({"fixed": argv[3]}, indent=2))
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.stderr.write(__doc__ + "\n")
        return 2
    results = [parse_image(p) for p in files]
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2))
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
