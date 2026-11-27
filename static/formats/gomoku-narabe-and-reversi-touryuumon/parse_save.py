#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Gomoku Narabe & Reversi - Touryuumon, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Gomoku Narabe & Reversi - Touryuumon WonderSwan save SRAM.

A "save file" is the 32 KiB cartridge SRAM image (.sram). Only 0x7D00-0x7F5D
is save data; the rest is work RAM. There is no checksum, only the 4-byte
signature "MS" 01 03 at 0x7D00 (see the save map page on the wiki). `valid` means the
signature matches (else the game wipes the save area at boot).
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
import sys

SIG = bytes([0x4D, 0x53, 0x01, 0x03])
SRAM_SIZE = 0x8000

LEVELS = {0: "beginner", 1: "intermediate", 2: "advanced"}
G_TURN = {0: "white", 1: "black"}
G_COLOUR = {0: "white", 1: "black"}
G_RULE = {1: "gomoku", 2: "renju"}
R_TURN = {0: "black", 1: "white"}     # opposite polarity to gomoku
R_COLOUR = {0: "black", 1: "white"}
CURSORS = {0: "frame", 1: "arrow", 2: "hand"}


def decode_gomoku_board(raw):
    stones = []
    for i, v in enumerate(raw):
        if v == 1:
            stones.append({"row": i // 15, "col": i % 15, "colour": "black"})
        elif v == 2:
            stones.append({"row": i // 15, "col": i % 15, "colour": "white"})
    return stones


def decode_reversi_board(raw):
    # Stored in work-board order; the on-screen board is transposed
    # (screen_row = work_col). Both views are reported.
    stones = []
    for i, v in enumerate(raw):
        if v == 2:
            stones.append({"work_row": i // 8, "work_col": i % 8,
                           "row": i % 8, "col": i // 8, "colour": "black"})
        elif v == 1:
            stones.append({"work_row": i // 8, "work_col": i % 8,
                           "row": i % 8, "col": i // 8, "colour": "white"})
    return stones


def parse(data, name=""):
    if len(data) < SRAM_SIZE:
        return {"file": name, "error": f"short file: {len(data)} bytes",
                "valid": False, "checksums_ok": True}
    sig = bytes(data[0x7D00:0x7D04])
    sig_ok = sig == SIG
    o = {}
    o["file"] = name
    o["signature"] = {"raw": sig.hex(), "ok": sig_ok}
    o["options"] = {
        "bgm": bool(data[0x7D04]),
        "sound_effects": bool(data[0x7D05]),
        "cursor": CURSORS.get(data[0x7D06], f"unknown({data[0x7D06]})"),
        "confirmed": bool(data[0x7D07]),
        "raw": bytes(data[0x7D04:0x7D08]).hex(),
    }

    def gslot(flag_off, hdr_off, board_off, n=225):
        flag = data[flag_off]
        hdr = bytes(data[hdr_off:hdr_off + 4])
        board = bytes(data[board_off:board_off + n])
        no_board = board[0] == 3
        return {
            "saved": bool(flag),
            "level": LEVELS.get(hdr[0], f"unknown({hdr[0]})"),
            "turn": G_TURN.get(hdr[1], f"unknown({hdr[1]})"),
            "player_colour": G_COLOUR.get(hdr[2], f"unknown({hdr[2]})"),
            "rule": G_RULE.get(hdr[3], f"unknown({hdr[3]})"),
            "header_raw": hdr.hex(),
            "no_board_marker": no_board,
            "stones": decode_gomoku_board(board),
        }

    def rslot(flag_off, hdr_off, board_off):
        flag = data[flag_off]
        hdr = bytes(data[hdr_off:hdr_off + 3])
        board = bytes(data[board_off:board_off + 64])
        no_board = board[0] == 3
        return {
            "saved": bool(flag),
            "level": LEVELS.get(hdr[0], f"unknown({hdr[0]})"),
            "turn": R_TURN.get(hdr[1], f"unknown({hdr[1]})"),
            "player_colour": R_COLOUR.get(hdr[2], f"unknown({hdr[2]})"),
            "header_raw": hdr.hex(),
            "no_board_marker": no_board,
            "stones": decode_reversi_board(board),
        }

    o["gomoku_free"] = gslot(0x7D08, 0x7D09, 0x7D0D)
    o["reversi_free"] = rslot(0x7DEE, 0x7DEF, 0x7DF2)
    o["gomoku_tournament"] = gslot(0x7E32, 0x7E33, 0x7E37)
    o["gomoku_tournament"]["active"] = o["gomoku_tournament"].pop("saved")
    o["gomoku_tournament"]["rounds_won"] = data[0x7F18]
    o["reversi_tournament"] = rslot(0x7F19, 0x7F1A, 0x7F1D)
    o["reversi_tournament"]["active"] = o["reversi_tournament"].pop("saved")
    o["reversi_tournament"]["rounds_won"] = data[0x7F5D]
    o["unused_7f5e_7fff_zero"] = not any(data[0x7F5E:0x8000])
    o["checksums_ok"] = True  # no checksum exists; signature only
    o["valid"] = sig_ok
    return o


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
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return 0 if files else 1
    rc = 0
    for path in files:
        try:
            with open(path, "rb") as f:
                data = f.read()
        except OSError as e:
            print(json.dumps({"file": path, "error": str(e), "valid": False,
                              "checksums_ok": True}))
            rc = 1
            continue
        print(json.dumps(parse(data, path), indent=2))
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
