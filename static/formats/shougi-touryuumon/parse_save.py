#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Shougi Touryuumon, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Shougi Touryuumon (WonderSwan) cartridge-SRAM image.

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

SRAM_SIZE = 32768
MAGIC = b"\x4d\x53\x01\x03"  # 'MS' 01 03
FLAG_SET = 0x01
TOMBSTONE = 0x9D

PIECES = {
    0: "empty", 1: "king", 2: "rook", 3: "bishop", 4: "gold",
    5: "silver", 6: "knight", 7: "lance", 8: "pawn",
    9: "promoted_rook", 10: "promoted_bishop", 11: "promoted_silver",
    12: "promoted_knight", 13: "promoted_lance", 14: "promoted_pawn",
}
TIME_LIMITS = {0: "per_move_A", 1: "per_move_B", 2: "total_half",
               3: "total_full", 4: "none"}
CLOCK_START = {0: 1110, 1: 2220, 2: 66600, 3: 133200}
HANDICAPS = {0: "even", 1: "lance", 2: "bishop", 3: "rook",
             4: "rook_lance", 5: "rook_bishop", 6: "rook_bishop_lances"}
CTRL = {0: "human", 1: "computer", 2: "link"}

# (name, flag_offset, record_base); slot 2's streak counter sits at 0x7EEE
# between its flag and record.
SLOTS = [
    ("standard", 0x7E05, 0x7E06),
    ("mode1", 0x7E79, 0x7E7A),
    ("streak", 0x7EED, 0x7EEF),
    ("mode3", 0x7F62, 0x7F63),
]


def decode_cell(v):
    """Decode one signed board byte into a dict."""
    if v == TOMBSTONE:
        return {"code": -99, "piece": "tombstone", "side": None}
    code = v - 256 if v >= 0x80 else v
    if code == 0:
        return {"code": 0, "piece": "empty", "side": None}
    return {"code": code, "piece": PIECES.get(abs(code), "unknown_%d" % abs(code)),
            "side": "bottom" if code > 0 else "top"}


def decode_record(buf, base):
    level = struct.unpack_from("<H", buf, base)[0]
    sente = buf[base + 2]
    tlim = buf[base + 3]
    hcap = buf[base + 4]
    board_raw = bytes(buf[base + 5:base + 86])
    hand_b = list(buf[base + 0x56:base + 0x5F])
    hand_t = list(buf[base + 0x5F:base + 0x68])
    side = buf[base + 0x68]
    cb = buf[base + 0x69]
    ct = buf[base + 0x6A]
    turned = buf[base + 0x6B]
    r35 = buf[base + 0x6C]
    moves = struct.unpack_from("<H", buf, base + 0x6D)[0]
    clock = struct.unpack_from("<I", buf, base + 0x6F)[0]
    cells = [decode_cell(v) for v in board_raw]
    return {
        "level": level,
        "sente": {"value": sente,
                  "meaning": "player_first" if sente == 0 else
                  ("player_second" if sente == 1 else "unknown")},
        "time_limit": {"value": tlim,
                       "meaning": TIME_LIMITS.get(tlim, "unknown"),
                       "clock_start_ticks": CLOCK_START.get(tlim)},
        "handicap": {"value": hcap, "meaning": HANDICAPS.get(hcap, "unknown")},
        "board": [[cells[r * 9 + c] for c in range(9)] for r in range(9)],
        "hand_bottom": hand_b,
        "hand_top": hand_t,
        "side_to_move": {"value": side,
                         "meaning": "bottom" if side == 0 else
                         ("top" if side == 1 else "unknown")},
        "ctrl_bottom": {"value": cb, "meaning": CTRL.get(cb, "unknown")},
        "ctrl_top": {"value": ct, "meaning": CTRL.get(ct, "unknown")},
        "board_turned": bool(turned),
        "reserved_obj35": r35,
        "move_count": moves,
        "clock_ticks": clock,
        "clock_meaning": "no_limit" if clock == 0xFFFFFFFF else "ticks",
    }


def decode_image(path):
    with open(path, "rb") as f:
        buf = f.read()
    if len(buf) != SRAM_SIZE:
        raise ValueError("%s: expected %d bytes, got %d"
                         % (path, SRAM_SIZE, len(buf)))
    magic_ok = bytes(buf[0x7E00:0x7E04]) == MAGIC
    out = {
        "file": path,
        "size": len(buf),
        "signature": {"raw": bytes(buf[0x7E00:0x7E04]).hex(), "ok": magic_ok},
        "reserved_7e04": buf[0x7E04],
        "checksum_ok": True,  # no checksum algorithm exists; nothing to fail
        "checksum_note": "none: integrity is magic + slot flags + 0x9D tombstone",
        "slots": {},
        "streak_stage_7eee": {
            "raw": buf[0x7EEE],
            "flag_bit7": bool(buf[0x7EEE] & 0x80),
            "value": buf[0x7EEE] & 0x7F,
        },
        "unused_7fd6_tail_zero": all(b == 0 for b in buf[0x7FD6:]),
    }
    any_loadable = False
    for name, flag_off, base in SLOTS:
        flag = buf[flag_off]
        rec = decode_record(buf, base)
        loadable = (flag == FLAG_SET and buf[base + 5] != TOMBSTONE)
        any_loadable = any_loadable or loadable
        out["slots"][name] = {
            "flag": {"raw": flag, "set": flag == FLAG_SET,
                     "note": "slot2 uses 2=round_result" if name == "streak"
                     else None},
            "record_base": "0x%04x" % base,
            "loadable": loadable,
            "checksum_ok": True,
            "record": rec,
        }
    out["valid"] = bool(magic_ok and any_loadable)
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
        print(__doc__.strip().splitlines()[0])
        print("usage: parse_save.py <save.sram> [...] | --fix <in> <out>")
        return 2
    results = [decode_image(p) for p in argv[1:]]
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
