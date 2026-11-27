#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Gunpey EX, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""GunPey EX save parser: decode a raw 2048-byte cartridge EEPROM image.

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

MAGIC = b"HENO_EX_VER_00.3"
MARKER = b"EXIST_CONTINUE_D"
SIZE = 2048
MODES = ["ENDLESS", "STAGE", "PUZZLE", "TIME ATTACK", "FREE"]


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def u64(b, o):
    return struct.unpack_from("<Q", b, o)[0]


def score_rec(b, o):
    return {
        "score_x100": u32(b, o),
        "score_shown": u32(b, o) * 100,
        "sub": u16(b, o + 4),
        "rank": u16(b, o + 6),
    }


def parse(buf, name="<input>"):
    if len(buf) < SIZE:
        raise ValueError(f"{name}: need {SIZE} bytes, got {len(buf)}")
    b = bytes(buf[:SIZE])
    magic_ok = b[0:16] == MAGIC
    marker = b[0x260:0x270] == MARKER
    hist = []
    for i in range(10):
        o = 0x0D8 + i * 0x20
        hist.append({"value": u16(b, o), "data": b[o + 8:o + 24].hex()})
    cont = {
        "rng_a": u16(b, 0x270),
        "rng_b": u16(b, 0x272),
        "game_state": u16(b, 0x274),
        "mode_raw": u16(b, 0x276),
        "mode": MODES[u16(b, 0x276) - 6] if 6 <= u16(b, 0x276) <= 10 else None,
        "sub_state": u16(b, 0x278),
        "state_aux": u16(b, 0x27A),
        "scene": u16(b, 0x27C),
        "unk_27e": u16(b, 0x27E),
        "score_x100": u32(b, 0x280),
        "score_shown": u32(b, 0x280) * 100,
        "score_gain": u16(b, 0x284),
        "panels": u16(b, 0x286),
        "unk_288": u16(b, 0x288),
        "unk_28a": u16(b, 0x28A),
        "counter_copy": u64(b, 0x28C),
        "panel_no": u16(b, 0x294),
        "minutes": u16(b, 0x296),
        "seconds": u16(b, 0x298),
        "frames": u16(b, 0x29A),
        "countdown": u16(b, 0x29C),
        "rank": u16(b, 0x29E),
        "stage_no": u16(b, 0x2A0),
        "level": u16(b, 0x2A2),
        "panel_thresh": u16(b, 0x2A4),
        "panel_prog": u16(b, 0x2A6),
        "vars_2a8": [u16(b, o) for o in range(0x2A8, 0x2B4, 2)],
        "unk_2b4": u16(b, 0x2B4),
        "unk_2b6": u16(b, 0x2B6),
        "vars_2b8": [u16(b, o) for o in range(0x2B8, 0x2BC, 2)],
        "vars_2bc": [u16(b, o) for o in range(0x2BC, 0x2C0, 2)],
        "unk_2c0": u16(b, 0x2C0),
        "unk_2c2": u16(b, 0x2C2),
        "vars_2c4": [u16(b, o) for o in range(0x2C4, 0x2E4, 2)],
        "unk_2e4": u16(b, 0x2E4),
        "unk_2e6": u16(b, 0x2E6),
        "unk_2e8": u16(b, 0x2E8),
        "unk_2ea": u16(b, 0x2EA),
        "board_a": [u16(b, o) for o in range(0x2EC, 0x34C, 2)],
        "board_b": [u16(b, o) for o in range(0x34C, 0x3AC, 2)],
        "board_c": [u16(b, o) for o in range(0x3AC, 0x40C, 2)],
        "vars_40c": [u16(b, o) for o in range(0x40C, 0x414, 2)],
        "vars_414": [u16(b, o) for o in range(0x414, 0x41C, 2)],
        "unk_41c": u16(b, 0x41C),
        "unk_41e": u16(b, 0x41E),
        "unk_420": u16(b, 0x420),
        "unk_422": u16(b, 0x422),
        "vars_424": [u16(b, o) for o in range(0x424, 0x434, 2)],
        "vars_434": [u16(b, o) for o in range(0x434, 0x43C, 2)],
        "vars_43c": [u16(b, o) for o in range(0x43C, 0x440, 2)],
        "unk_440": u16(b, 0x440),
        "panel_dec": u16(b, 0x442),
        "panels_clear": u16(b, 0x444),
        "vars_446": [u16(b, o) for o in range(0x446, 0x44C, 2)],
        "clear_aux": u16(b, 0x44C),
        "vars_44e": [u16(b, o) for o in range(0x44E, 0x45E, 2)],
        "unk_45e": u16(b, 0x45E),
        "unk_460": u16(b, 0x460),
        "unk_462": u16(b, 0x462),
        "unk_464": u16(b, 0x464),
        "vars_466": [u16(b, o) for o in range(0x466, 0x46E, 2)],
    }
    return {
        "file": name,
        "magic": b[0:16].decode("ascii", "replace"),
        "magic_ok": magic_ok,
        "checksum_ok": None,  # no checksum in this format
        "valid": magic_ok,
        "has_continue": marker,
        "records": {
            "endless": score_rec(b, 0x010),
            "stage": score_rec(b, 0x030),
            "puzzle": {
                "puzzle_no": u16(b, 0x050),
                "sec": b[0x052],
                "min": b[0x053],
                "rank": u16(b, 0x054),
            },
            "time_attack": score_rec(b, 0x070),
            "free": score_rec(b, 0x090),
        },
        "play_counter": u64(b, 0x0B0),
        "history_index": u16(b, 0x0D0),
        "history": hist,
        "scene_unlocked": list(b[0x210:0x230]),
        "mode_scene": list(b[0x230:0x235]),
        "continue": cont if marker else None,
        "wondergate": {
            "id": u16(b, 0x480),
            "data": [u16(b, o) for o in range(0x482, 0x492, 2)],
        },
    }


def fresh():
    """Freshly-initialized image (what the game writes on magic mismatch)."""
    b = bytearray(SIZE)
    b[0:16] = MAGIC
    for s in (0, 5, 10, 15, 20):
        b[0x210 + s] = 1
    b[0x230:0x235] = bytes((0, 5, 10, 15, 20))
    return bytes(b)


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
    results = []
    for path in files:
        with open(path, "rb") as f:
            results.append(parse(f.read(), path))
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
