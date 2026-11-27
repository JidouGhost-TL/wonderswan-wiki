#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Sorobang, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Sorobang SRAM save parser.

Layout (32 KiB cartridge SRAM, only 0x0000-0x0149 used):
  0x0000-0x000F  unused (always zero)
  0x0010-0x0015  magic "SHIINA" (boot check at 4000:3903)
  0x0016-0x0017  pad (zero)
  0x0016-0x012D  4 ranking tables x 5 entries x 14 bytes:
                   table 0 @0x16 = time attack top 5
                   table 1 @0x5C = endless/easy top 5
                   table 2 @0xA2 = endless/normal top 5
                   table 3 @0xE8 = endless/hard top 5
                 entry: u8 new_flag (bit0 set on insert, cleared on display),
                        u8 level0 (displayed level = +1),
                        u32 score (little-endian),
                        u16 name[3] (code = ASCII + 0xB8; 0x5B renders as '.'),
                        u16 reserved (0x0000 in defaults; insert writes 0x00F9)
  0x012E  controls (0 = A type, 1 = B type)
  0x012F  block type (0-13 = A-N)
  0x0130  difficulty (0 = easy, 1 = normal, 2 = hard)
  0x0131  endless BGM select (0-14, default 8)
  0x0132  sound test (0-30)
  0x0133-0x0134  BGM routine pointer, offset (from ROM table by sound select)
  0x0135-0x0136  BGM routine pointer, segment (always 0x6000)
  0x0137-0x0138  checksum: u16 LE sum of bytes 0x0010-0x0136
  0x0139-0x0148  unused (zero)
  0x0149  last mode-select cursor (0 time attack, 1 endless, 2 ranking,
           3 versus, 4 option); cleared to 0 at boot, not checksummed
  0x014A+  unused (zero)

Evidence: boot loader/checksum at 4000:3903/39ee/3a15, option editor at
4000:3c22, mode select at 4000:0e7c, ranking insert at 4000:92f8/9345/95c3,
save diffs across many saves, and settings/ranking screenshots.
"""
import json
import struct
import sys

TABLE_NAMES = ["time_attack", "endless_easy", "endless_normal", "endless_hard"]
TABLE_BASES = [0x16, 0x5C, 0xA2, 0xE8]
DIFFICULTY = {0: "easy", 1: "normal", 2: "hard"}
LAST_MODE = {0: "time_attack", 1: "endless", 2: "ranking",
             3: "versus", 4: "option"}
MAGIC = b"SHIINA"
CKSUM_LO, CKSUM_HI = 0x0010, 0x0136  # inclusive range summed
CKSUM_AT = 0x0137


def decode_name_char(code):
    """Name code -> character. Codes observed so far are ASCII+0xB8 with
    0x5B used for the middle dot (defaults table + 0xF9='A' insert default)."""
    v = code - 0xB8
    if v == 0x5B:
        return "."
    if 0x20 <= v < 0x7F:
        return chr(v)
    return "?"


def parse_image(data, name="<mem>"):
    if len(data) < 0x14A:
        return {"file": name, "valid": False, "checksum_ok": False,
                "error": f"image too small ({len(data)} bytes)"}
    magic = bytes(data[0x10:0x16])
    stored = struct.unpack("<H", data[CKSUM_AT:CKSUM_AT + 2])[0]
    computed = sum(data[CKSUM_LO:CKSUM_HI + 1]) & 0xFFFF
    checksum_ok = stored == computed
    magic_ok = magic == MAGIC

    tables = []
    for ti, base in enumerate(TABLE_BASES):
        entries = []
        for rank in range(5):
            off = base + rank * 14
            flag = data[off]
            level0 = data[off + 1]
            score = struct.unpack("<I", data[off + 2:off + 6])[0]
            codes = [struct.unpack("<H", data[off + 6 + i * 2:off + 8 + i * 2])[0]
                     for i in range(3)]
            reserved = struct.unpack("<H", data[off + 12:off + 14])[0]
            entries.append({
                "rank": rank + 1,
                "new_flag": flag & 1,
                "flag_raw": flag,
                "level": level0 + 1,
                "level_raw": level0,
                "score": score,
                "name": "".join(decode_name_char(c) for c in codes),
                "name_codes": [f"0x{c:04x}" for c in codes],
                "reserved": f"0x{reserved:04x}",
            })
        tables.append({"mode": TABLE_NAMES[ti], "base": f"0x{base:04x}",
                       "entries": entries})

    controls = data[0x12E]
    block_type = data[0x12F]
    difficulty = data[0x130]
    settings = {
        "controls": {"raw": controls,
                     "label": "B" if controls == 1 else ("A" if controls == 0 else "?")},
        "block_type": {"raw": block_type,
                       "label": chr(ord("A") + block_type) if block_type <= 13 else "?"},
        "difficulty": {"raw": difficulty, "label": DIFFICULTY.get(difficulty, "?")},
        "sound_select": data[0x131],
        "sound_test": data[0x132],
        "bgm_ptr": f"0x{struct.unpack('<H', data[0x135:0x137])[0]:04x}:"
                   f"{struct.unpack('<H', data[0x133:0x135])[0]:04x}",
    }
    last_mode = data[0x149]
    return {
        "file": name,
        "valid": bool(magic_ok and checksum_ok),
        "checksum_ok": bool(checksum_ok),
        "magic": magic.decode("ascii", "replace"),
        "magic_ok": bool(magic_ok),
        "checksum": {"stored": f"0x{stored:04x}",
                     "computed": f"0x{computed:04x}"},
        "tables": tables,
        "settings": settings,
        "last_mode": {"raw": last_mode, "label": LAST_MODE.get(last_mode, "?")},
    }


def fix_image(data):
    """Return a copy of data with the checksum rewritten."""
    data = bytearray(data)
    data[CKSUM_AT:CKSUM_AT + 2] = struct.pack(
        "<H", sum(data[CKSUM_LO:CKSUM_HI + 1]) & 0xFFFF)
    return bytes(data)


def main(argv):
    if len(argv) >= 2 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in> <out>", file=sys.stderr)
            return 2
        with open(argv[2], "rb") as f:
            data = f.read()
        with open(argv[3], "wb") as f:
            f.write(fix_image(data))
        print(f"wrote {argv[3]}")
        return 0
    if len(argv) < 2:
        print("usage: parse_save.py <save file> [more files]", file=sys.stderr)
        return 2
    results = []
    for path in argv[1:]:
        with open(path, "rb") as f:
            results.append(parse_image(f.read(), path))
    if len(results) == 1:
        print(json.dumps(results[0], indent=2))
    else:
        print(json.dumps({"files": results}, indent=2))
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
