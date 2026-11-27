#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kidou Senshi Gundam SEED, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Kidou Senshi Gundam SEED SRAM image.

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

SRAM_SIZE = 0x8000
USED_END = 0x48B6
SIGNATURE = b"SEED"
VERSION = 0x0870

MISSION_NAMES = {0: "first mission (Heliopolis)"}


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def decode(path):
    raw = open(path, "rb").read()
    if len(raw) < USED_END:
        return {"file": path, "valid": False, "checksum_ok": True,
                "error": f"too short: {len(raw)} bytes, need {USED_END}"}
    d = raw
    sig_ok = d[0:4] == SIGNATURE
    ver = u16(d, 4)
    ver_ok = ver == VERSION
    valid = sig_ok and ver_ok
    mission = d[0x0B]
    settings = list(d[0x0C:0x10])
    score = u32(d, 0x11)
    s_set = list(d[0x48AB:0x48AF])
    out = {
        "file": path,
        "valid": valid,
        "checksum_ok": True,  # no checksum in this format
        "checksum": "none",
        "header": {
            "signature": d[0:4].decode("ascii", "replace"),
            "signature_ok": sig_ok,
            "version": f"0x{ver:04x}",
            "version_ok": ver_ok,
            "story_present": bool(d[0x06]),
            "suspend_present": bool(d[0x07]),
            "game_cleared": bool(d[0x08]),
            "bonus_rank": d[0x09],
            "bonus_counter": d[0x0A],
        },
        "story": {
            "present": bool(d[0x06]),
            "mission": mission,
            "mission_name": MISSION_NAMES.get(mission, f"mission {mission}"),
            "settings": settings,
            "milestones": d[0x10],
            "total_score": score,
        },
        "unused_0015_0018_zero": all(b == 0 for b in d[0x15:0x19]),
        "suspend": {
            "present": bool(d[0x07]),
            "scene": u16(d, 0x19),
            "scene_name": "mission in progress" if u16(d, 0x19) == 7 else "unknown",
            "work1_nonzero": sum(1 for b in d[0x1B:0x43E] if b),
            "work2_nonzero": sum(1 for b in d[0x43E:0x4F3] if b),
            "palettes_nonzero": sum(1 for b in d[0x4F3:0x6F3] if b),
            "tiles_nonzero": sum(1 for b in d[0x6F3:0x36F3] if b),
            "maps_nonzero": sum(1 for b in d[0x36F3:0x46F3] if b),
            "objects_nonzero": sum(1 for b in d[0x46F3:0x48AB] if b),
            "settings": s_set,
            "milestones": d[0x48AF],
            "flag_a": d[0x48B0],
            "flag_b": d[0x48B1],
            "total_score": u32(d, 0x48B2),
        },
        "unused_tail_zero": all(b == 0 for b in d[USED_END:SRAM_SIZE]),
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
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().splitlines()[0], file=sys.stderr)
        print("usage: parse_save.py <save file> [more files] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    results = [decode(p) for p in argv[1:]]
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
