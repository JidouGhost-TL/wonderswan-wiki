#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Uzumaki: Denshi Kaiki Hen, from the JidouGhost-TL ghidra-wonderswan research wiki.

"""Decode an Uzumaki - Denshi Kaiki Hen (WonderSwan) cartridge EEPROM image.

Usage:
    python3 parse_save.py <save file> [more files]
    python3 parse_save.py --fix <in> <out>

Decodes the 128-byte raw image into JSON (pretty-printed). Every field from
save.h is included with decoded values. `checksum_ok` reports whether the
story record's 16-bit word sum verifies; `valid` reports whether the image
carries the game's format mark. --fix copies <in> to <out> with a recomputed
checksum. Standard library only.
"""

import json
import struct
import sys

SIZE = 128
FORMAT_MARK = 0xF32D
MAGIC = b"UZ"

TEXT_SPEEDS = {0: "fast", 1: "normal", 2: "slow"}
BRIGHTNESS = {0: "light", 1: "dark"}


def checksum_of(data: bytes) -> int:
    words = struct.unpack_from("<10H", data, 0x02)
    return sum(words) & 0xFFFF


def decode(data: bytes) -> dict:
    if len(data) != SIZE:
        raise ValueError(f"expected {SIZE} bytes, got {len(data)}")
    (format_mark,) = struct.unpack_from("<H", data, 0x00)
    magic = bytes(data[0x02:0x04])
    (page, read_pos, resume_pos) = struct.unpack_from("<HHH", data, 0x04)
    music, text_speed = data[0x0A], data[0x0B]
    text_col, text_row = data[0x0C], data[0x0D]
    ambient, brightness = data[0x0E], data[0x0F]
    marks = list(data[0x10:0x16])
    (stored,) = struct.unpack_from("<H", data, 0x16)
    computed = checksum_of(data)
    unused = bytes(data[0x18:0x5E])
    (bonus_record,) = struct.unpack_from("<H", data, 0x5E)
    page_bytes = bytes(data[0x60:0x80])

    pages_read = [n for n in range(256) if page_bytes[n // 8] >> (n % 8) & 1]
    # Flag 0x8F (bit 7 of byte 0x71) doubles as the "ending reached" flag.
    story_pages = [n for n in pages_read if n != 0x8F]
    ending_reached = 0x8F in pages_read

    magic_ok = magic == MAGIC
    checksum_ok = bool(magic_ok and stored == computed)

    return {
        "format_mark": f"0x{format_mark:04x}",
        "format_mark_ok": format_mark == FORMAT_MARK,
        "has_save": magic_ok,
        "story": {
            "magic": magic.decode("ascii", "replace"),
            "page": page,
            "read_pos": f"0x{read_pos:04x}",
            "read_pos_dec": read_pos,
            "resume_pos": f"0x{resume_pos:04x}",
            "resume_pos_dec": resume_pos,
            "music": f"0x{music:02x}",
            "music_none": music == 0xFF,
            "text_speed": text_speed,
            "text_speed_label": TEXT_SPEEDS.get(text_speed, "unknown"),
            "text_col": f"0x{text_col:02x}",
            "text_col_dec": text_col,
            "text_row": f"0x{text_row:02x}",
            "text_row_dec": text_row,
            "ambient": f"0x{ambient:02x}",
            "ambient_none": ambient == 0,
            "brightness": brightness,
            "brightness_label": BRIGHTNESS.get(brightness, "unknown"),
            "story_marks": marks,
        },
        "checksum_stored": f"0x{stored:04x}",
        "checksum_computed": f"0x{computed:04x}",
        "checksum_ok": checksum_ok,
        "unused_all_zero": all(b == 0 for b in unused),
        "bonus_record": bonus_record,
        "pages_read": story_pages,
        "pages_read_count": len(story_pages),
        "ending_reached": ending_reached,
        "valid": format_mark == FORMAT_MARK,
    }


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        src, dst = argv[2], argv[3]
        with open(src, "rb") as f:
            data = bytearray(f.read())
        if len(data) != SIZE:
            raise SystemExit(f"error: expected {SIZE} bytes, got {len(data)}")
        old = struct.unpack_from("<H", data, 0x16)[0]
        new = checksum_of(bytes(data))
        struct.pack_into("<H", data, 0x16, new)
        with open(dst, "wb") as f:
            f.write(data)
        print(f"checksum: 0x{old:04x} -> 0x{new:04x} written to {dst}")
        return

    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        raise SystemExit(__doc__.strip().splitlines()[0]
                         + "\nUsage: python3 parse_save.py <save file> [more files]\n"
                         + "       python3 parse_save.py --fix <in> <out>")
    results = {}
    for path in paths:
        with open(path, "rb") as f:
            try:
                results[path] = decode(f.read())
            except ValueError as e:
                raise SystemExit(f"error: {path}: {e}")
    if len(results) == 1:
        print(json.dumps(next(iter(results.values())), indent=2))
    else:
        print(json.dumps(results, indent=2))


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
    main(sys.argv)
