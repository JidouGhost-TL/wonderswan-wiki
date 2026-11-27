#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Tenori-on, from the
# JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Tenori-on cartridge SRAM image into JSON.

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

SLOT_COUNT = 50
SLOT_SIZE = 0x110
FILE_SIZE = 0x3520
DIR_OFFSET = 0x306F2
DIR_SIZE = 0x40
SRAM_SIZE = 0x40000  # 2 Mbit


def parse_slot(raw: bytes, index: int) -> dict:
    grid = raw[:0x100]
    octave_raw = raw[0x100]
    pad = raw[0x101:0x110]
    notes = []
    bad_cells = []
    for col in range(16):
        for row in range(16):
            v = grid[col * 16 + row]
            if v == 0x02:
                notes.append({"step": col, "row": row})
            elif v != 0x01:
                bad_cells.append({"step": col, "row": row, "value": v})
    octave = octave_raw - 2 if 0 <= octave_raw <= 4 else None
    return {
        "file_no": index + 1,
        "offset": index * SLOT_SIZE,
        "notes": notes,
        "note_count": len(notes),
        "octave": octave,
        "octave_raw": octave_raw,
        "octave_valid": octave is not None,
        "empty": len(notes) == 0 and octave_raw == 0x02,
        "padding_ok": all(b == 0 for b in pad),
        "bad_cells": bad_cells,
        "checksum_ok": True,  # no checksum in this format (vacuous)
    }


def parse_image(path: str) -> dict:
    with open(path, "rb") as f:
        data = f.read()
    errors = []
    if len(data) < FILE_SIZE:
        return {"file": path, "valid": False,
                "errors": [f"image too small: {len(data)} bytes"], }
    slots = [parse_slot(data[i * SLOT_SIZE:(i + 1) * SLOT_SIZE], i)
             for i in range(SLOT_COUNT)]
    for s in slots:
        if s["bad_cells"]:
            errors.append(f"slot {s['file_no']:02d}: "
                          f"{len(s['bad_cells'])} bad grid byte(s)")
        if not s["octave_valid"]:
            errors.append(f"slot {s['file_no']:02d}: octave byte "
                          f"0x{s['octave_raw']:02x} out of range")
        if not s["padding_ok"]:
            errors.append(f"slot {s['file_no']:02d}: nonzero padding")
    dentry = None
    if len(data) >= DIR_OFFSET + DIR_SIZE:
        d = data[DIR_OFFSET:DIR_OFFSET + DIR_SIZE]
        name = d[0:16].split(b"\x00")[0].decode("ascii", "replace")
        desc_raw = d[16:40].split(b"\x00")[0]
        try:
            desc = desc_raw.decode("shift_jis")
        except UnicodeDecodeError:
            desc = desc_raw.hex()
        data_offset, data_length = struct.unpack_from("<II", d, 40)
        block_count, mode = struct.unpack_from("<HH", d, 48)
        timestamp, unknown0, unknown1 = struct.unpack_from("<III", d, 52)
        dentry = {"name": name, "description": desc,
                  "description_hex": desc_raw.hex(),
                  "data_offset": data_offset, "data_length": data_length,
                  "block_count": block_count, "mode": mode,
                  "timestamp": timestamp,
                  "timestamp_hex": f"0x{timestamp:08x}",
                  "unknown0": unknown0, "unknown1": unknown1}
        if name != "tenoridata":
            errors.append(f"directory name is {name!r}, not 'tenoridata'")
        if data_length != FILE_SIZE:
            errors.append(f"directory length 0x{data_length:x} != 0x3520")
    else:
        errors.append("image too small for directory entry at 0x306F2")
    used = [s["file_no"] for s in slots if not s["empty"]]
    return {"file": path, "valid": not errors, "errors": errors,
            "checksum": "none",
            "image_size": len(data),
            "directory": dentry,
            "slots_used": used,
            "slots": slots}


def main(argv: list) -> int:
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
        print(__doc__.strip().splitlines()[0], file=sys.stderr)
        print("usage: parse_save.py <save file> [more files] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    out = [parse_image(p) for p in argv[1:]]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2,
                     ensure_ascii=False))
    return 0 if all(o["valid"] for o in out) else 1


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
