#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Ultraman: Hikari no Kuni no Shisha, from the JidouGhost-TL ghidra-wonderswan research wiki.

"""Parse Ultraman - Hikari no Kuni no Shisha WonderSwan save images.

Save medium: 32 KiB cart SRAM (.sram). Save area is 0x4062-0x413F; all other
SRAM bytes are working memory (the game uses SRAM as extra RAM) and the
2048-byte internal EEPROM (.ieep) is unused (all zero in every save checked).

Every save block is stored twice (copy A then copy B = A + 4 + len):
  +0  u16le check: low byte = 8-bit sum, high byte = 8-bit XOR over data
  +2  ascii 'UM' (block present only when this matches)
  +4  data bytes (len depends on block)
Code: checksum e000:0f00, check e000:0f6d, validate+repair e000:0f1b,
write-both e000:0f93/0x0fa9, load e000:0fd5, boot e000:0x1220.

Usage:
  parse_save.py <save.sram> [more.sram ...]   print pretty JSON per file
  parse_save.py --fix <in.sram> <out.sram>     repair bad copies from good ones
Exit status: 0 on success, 1 on file/usage error. Per-block and whole-image
validity is reported inside the JSON ("checksum_ok", "valid").
Requires Python 3.11+, standard library only.
"""

import json
import struct
import sys

MAGIC = b"UM"
SRAM_SIZE = 32768

# (json key, label, copy-A offset, data length, kind)
BLOCKS = [
    ("settings", "settings", 0x4062, 10, "settings"),
    ("story", "story", 0x407E, 0x21, "story"),
    ("train1", "training slot 1", 0x40C8, 0x10, "train"),
    ("train2", "training slot 2", 0x40F0, 0x10, "train"),
    ("train3", "training slot 3", 0x4118, 0x10, "train"),
]

LEVEL_NAMES = {0: "Kids", 1: "Normal", 2: "Hard"}  # shown on the option menu
STAT_NAMES = ["Punch", "Kick", "Defence", "Special", "Energy"]  # shown on the results screen


def checksum(data: bytes) -> int:
    """e000:0f00: (xor8 << 8) | sum8 over data bytes."""
    s = 0
    x = 0
    for b in data:
        s = (s + b) & 0xFF
        x ^= b
    return (x << 8) | s


def parse_copy(img: bytes, addr: int, length: int) -> dict:
    stored, magic = struct.unpack_from("<H2s", img, addr)
    data = img[addr + 4: addr + 4 + length]
    computed = checksum(data)
    present = magic == MAGIC
    return {
        "offset": f"0x{addr:04x}",
        "stored": f"0x{stored:04x}",
        "computed": f"0x{computed:04x}",
        "magic": magic.decode("ascii", "replace"),
        "present": present,
        "checksum_ok": bool(present and stored == computed),
    }


def decode_settings(data: bytes) -> dict:
    b = list(data)
    return {
        "button_map": b,
        "button_a_action": b[0],  # 0=punch 1=kick; upper-right button
        "button_b_action": b[1],  # lower-right button
        "special_group": b[2:6],  # upper-left group, default 2,3,4,5
        "move_group": b[6:10],  # lower-left group, default 6,7,8,9
        "punch_kick_swapped": b[0] == 1 and b[1] == 0,
        "special_move_swapped": b[2:6] == [6, 7, 8, 9] and b[6:10] == [2, 3, 4, 5],
    }


def decode_story(data: bytes) -> dict:
    lv, slv, stage, cleared = data[0], data[1], data[2], data[3]
    return {
        "play_level": lv,
        "play_level_name": LEVEL_NAMES.get(lv, f"unknown({lv})"),
        "saved_run_level": slv,
        "saved_run_level_name": LEVEL_NAMES.get(slv, f"unknown({slv})"),
        "continue_stage": stage,  # 0 = no story save (no Continue offered)
        "cleared": cleared,
        "stages_reached": list(data[4:19]),  # 15 flags, index = stage
        "stage_events": list(data[19:33]),  # 14 flags, 1 = scene shown
    }


def decode_train(data: bytes) -> dict:
    levels = list(data[1:6])
    exps = list(struct.unpack("<5H", data[6:16]))
    return {
        "character": data[0],  # 0 = Ultraman
        "levels": {name: levels[i] for i, name in enumerate(STAT_NAMES)},
        "exp": {name: exps[i] for i, name in enumerate(STAT_NAMES)},
    }


DECODERS = {"settings": decode_settings, "story": decode_story, "train": decode_train}


def parse_image(img: bytes, name: str) -> dict:
    if len(img) != SRAM_SIZE:
        raise ValueError(f"{name}: expected {SRAM_SIZE} bytes, got {len(img)}")
    out_blocks = {}
    for key, label, addr, length, kind in BLOCKS:
        copies = {
            "A": parse_copy(img, addr, length),
            "B": parse_copy(img, addr + 4 + length, length),
        }
        good = [c for c in ("A", "B") if copies[c]["checksum_ok"]]
        data = None
        if good:
            use = addr if good[0] == "A" else addr + 4 + length
            data = DECODERS[kind](img[use + 4: use + 4 + length])
        out_blocks[key] = {
            "label": label,
            "data_len": length,
            "copies": copies,
            "ok": bool(good),  # at least one valid copy
            "data": data,  # None when no valid copy (empty/erased slot)
        }
    # Whole image is valid when the two mandatory boot blocks are usable;
    # empty training slots (NO DATA) are normal and do not affect validity.
    valid = out_blocks["settings"]["ok"] and out_blocks["story"]["ok"]
    return {"file": name, "size": len(img), "blocks": out_blocks, "valid": valid}


def fix_image(img: bytes) -> tuple[bytes, dict]:
    """Mirror e000:0f1b: copy the good copy over the bad one, per block."""
    img = bytearray(img)
    actions = {}
    for key, _label, addr, length, _kind in BLOCKS:
        a = parse_copy(img, addr, length)
        b = parse_copy(img, addr + 4 + length, length)
        span = length + 4
        if a["checksum_ok"] and not b["checksum_ok"]:
            img[addr + span: addr + 2 * span] = img[addr: addr + span]
            actions[key] = "repaired B from A"
        elif b["checksum_ok"] and not a["checksum_ok"]:
            img[addr: addr + span] = img[addr + span: addr + 2 * span]
            actions[key] = "repaired A from B"
        elif a["checksum_ok"] and b["checksum_ok"]:
            actions[key] = "both copies already valid"
        else:
            actions[key] = "both copies invalid/empty, left alone"
    return bytes(img), actions


def main(argv: list[str]) -> int:
    if len(argv) == 4 and argv[1] == "--fix":
        try:
            img = open(argv[2], "rb").read()
            if len(img) != SRAM_SIZE:
                raise ValueError(f"expected {SRAM_SIZE} bytes, got {len(img)}")
        except (OSError, ValueError) as e:
            print(f"error: {e}", file=sys.stderr)
            return 1
        fixed, actions = fix_image(img)
        try:
            with open(argv[3], "wb") as f:
                f.write(fixed)
        except OSError as e:
            print(f"error: {e}", file=sys.stderr)
            return 1
        print(json.dumps({"in": argv[2], "out": argv[3], "actions": actions}, indent=2))
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().split("\n\n")[-1], file=sys.stderr)
        return 1
    rc = 0
    for path in argv[1:]:
        try:
            img = open(path, "rb").read()
            print(json.dumps(parse_image(img, path), indent=2))
        except (OSError, ValueError) as e:
            print(f"error: {e}", file=sys.stderr)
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
