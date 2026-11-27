#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Armored Unit, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Decode an Armored Unit cartridge-SRAM save image to JSON.

The game keeps one save block at SRAM 0x1e00-0x1f5d (0x15e bytes): a 0x3c-byte
header (signature, sound switches, mode, stage, active file, 42 unit-unlock
flags) plus 10 records of 0x1d bytes (record 0 = current opponent, 1-8 =
SAVE FILE1-8, 9 = duel guest). There is no checksum; the only integrity check
is the 4-byte signature "MS" 01 03 at 0x1e00 (code 9000:17b6).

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

SIG = bytes([0x4D, 0x53, 0x01, 0x03])  # "MS" 01 03
BLOCK_OFF = 0x1E00
BLOCK_LEN = 0x15E
REC_LEN = 0x1D

# ROM name tables (ASCII, NUL-terminated, space-padded).
# Pilots: 42 entries of 8 bytes at ROM 0xa779a + type*8.
PILOTS = ["SHUNER", "WELG", "ORNET", "BEETZ", "ROID", "MONO", "BLINK",
          "CANAVIS", "ORG", "M-DOWN", "GAZE", "HYUMN", "SOLID", "MOLTH",
          "DINGO", "HOUND", "GLID", "APHEX", "HOPER", "CICADE", "ROGUE",
          "MUSHA", "RENS", "PSY-O", "SILVER", "ELVEN", "ZERO", "DEPT",
          "CONFU", "FLEA", "TICK", "RIKET", "DIVA", "GRIM", "GOA", "DIRIS",
          "KEPTER", "RENGS", "VENOM", "CASCADE", "HYPNO", "SIFER"]
# Unit classes: 6 inline names at ROM 0xa7992 + class*8, indexed by unit-table
# byte 0 (ROM 0xa7514 + type*15).
CLASSES = ["KNIGHT", "INSECT", "ROOK", "SEEKER", "RANGER", "PROTO"]
# Equipment: 25 entries of 8 bytes at ROM 0xa73e8 + id*8.
EQUIPS = ["MOVE", "SONOR", "SENSOR", "RADAR", "VULCAN", "A-RIFLE", "LASER",
          "RAILGUN", "H-GUN", "BLAST", "STUN-G", "MISSILE", "SPREAD",
          "HEAVY-G", "SPIRAL", "WARP", "BOOSTER", "E-FIELD", "JAMMER",
          "FLASH", "DECOY", "PAINT", "HUMMER", "PHOTON", "PHITHER"]
# Unit table class byte (ROM 0xa7514 + type*15 + 0) for class-name lookup.
UNIT_CLASS = [0, 0, 1, 1, 2, 3, 3, 4, 2, 2, 3, 4, 5, 1, 4, 0, 0, 0, 1, 1,
              2, 2, 3, 3, 4, 4, 5, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4,
              4, 5]

MODES = {0: "story", 1: "trial", 2: "duel", 3: "options", 4: "extra-options"}


def stage_name(v):
    if v <= 0x0F:
        return f"stage-{v + 1}"
    return {0x10: "all-clear", 0x11: "end-result-11", 0x12: "end-result-12",
            0x13: "game-over"}.get(v, f"reserved-{v:#04x}")


def decode_record(raw, idx):
    t = raw[0]
    empty = (t == 0xFF)
    if idx == 0:
        label = "opponent"
    elif 1 <= idx <= 8:
        label = f"file-{idx}"
    else:
        label = "duel-guest"
    rec = {"slot": label, "offset": f"{0x1E3C + idx * REC_LEN:#06x}",
           "empty": empty, "type": None if empty else t,
           "unit_class": None, "pilot": None}
    if not empty and t < len(PILOTS):
        rec["unit_class"] = CLASSES[UNIT_CLASS[t]]
        rec["pilot"] = PILOTS[t]
    elif not empty:
        rec["unit_class"] = f"unknown-class-for-type-{t}"
        rec["pilot"] = f"unknown-pilot-for-type-{t}"
    rec["second_round"] = None if empty else raw[1]
    rec["hp"] = None if empty else raw[2]
    rec["eng"] = None if empty else raw[3]
    rec["tp"] = None if empty else raw[4]
    eq = []
    for b in raw[5:13]:
        if b == 0xFF:
            eq.append(None)
        elif b < len(EQUIPS):
            eq.append(EQUIPS[b])
        else:
            eq.append(f"unknown-equip-{b:#04x}")
    rec["equipment"] = eq
    rec["equipment_raw"] = list(raw[5:13])
    rec["stage_marks"] = list(raw[13:29])
    rec["raw"] = list(raw[0:29])
    return rec


def decode(data):
    if len(data) < BLOCK_OFF + BLOCK_LEN:
        raise ValueError(f"file too short ({len(data)} bytes, need "
                         f"{BLOCK_OFF + BLOCK_LEN})")
    blk = data[BLOCK_OFF:BLOCK_OFF + BLOCK_LEN]
    sig_ok = bytes(blk[0:4]) == SIG
    mode = blk[7]
    stage = blk[9]
    out = {
        "signature": {"raw": list(blk[0:4]),
                      "ascii": bytes(blk[0:2]).decode("ascii", "replace"),
                      "version": list(blk[2:4]), "ok": sig_ok},
        "bgm_on": bool(blk[4]),
        "se_on": bool(blk[5]),
        "ending_seen": bool(blk[6]),
        "mode": mode,
        "mode_name": MODES.get(mode, f"unknown-{mode}"),
        "last_battle_won": bool(blk[8]),
        "stage": stage,
        "stage_name": stage_name(stage),
        "active_file": blk[10],
        "unlock_flags": [
            {"type": i, "open": bool(b & 0x80), "raw": b,
             "unit_class": CLASSES[UNIT_CLASS[i]], "pilot": PILOTS[i]}
            for i, b in enumerate(blk[11:53])],
        "unknown_1e35": list(blk[53:60]),
        "records": [decode_record(blk[60 + i * REC_LEN:60 + (i + 1) * REC_LEN], i)
                    for i in range(10)],
        "checksum_ok": sig_ok,
        "valid": sig_ok,
        "protection": "no checksum; 4-byte signature only",
    }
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
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        print(__doc__.strip().splitlines()[-1], file=sys.stderr)
        return 2
    rc = 0
    for p in paths:
        try:
            with open(p, "rb") as f:
                data = f.read()
            print(json.dumps({"file": p, **decode(data)}, indent=2,
                             ensure_ascii=False))
        except (OSError, ValueError) as e:
            print(f"{p}: error: {e}", file=sys.stderr)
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
