#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Macross - True Love Song, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Decode Macross - True Love Song cartridge SRAM images.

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
SLOT_STRIDE = 0x400
SIGNATURE = bytes([0x17, 0x0B, 0x0D, 0x1D, 0x19, 0x1D, 0x03, 0x01])
EMPTY = 0x63
MONTHS = ["January", "February", "March", "April", "May", "June", "July",
          "August", "September", "October", "November", "December"]
ACTIVITIES = {0x01: "F1 training", 0x07: "patrol", 0x0E: "rest"}


def u16(data, off):
    return struct.unpack_from("<H", data, off)[0]


def decode_slot(data, n):
    base = n * SLOT_STRIDE
    hdr_off = 0x1410 + n * 0x10
    header = data[hdr_off]
    used = header != EMPTY
    g = lambda o: u16(data, base + o)  # noqa: E731
    sched = [g(0x10 + i * 2) for i in range(7)]
    week = g(0x9C)
    slot = {
        "slot": n + 1,
        "offset": "0x%04X" % base,
        "header_offset": "0x%04X" % hdr_off,
        "header_byte": "0x%02X" % header,
        "used": used,
        "header_week": header if used else None,
        "checksum_ok": True,  # no checksum stored; nothing to fail
        "valid": used and header == (week & 0xFF),
        "fighter": g(0x08),
        "gerwalk": g(0x0A),
        "battroid": g(0x0C),
        "schedule": [ACTIVITIES.get(v, "unknown(0x%02X)" % v)
                     for v in sched],
        "schedule_raw": ["0x%02X" % v for v in sched],
        "day": g(0x1E),
        "day_display": g(0x1E) + 1,
        "month": g(0x20),
        "month_name": MONTHS[g(0x20)] if g(0x20) < 12 else None,
        "mission_rank_x3": [g(0x22), g(0x24), g(0x26)],
        "mission_list_a": [g(0x28 + i * 2) for i in range(4)],
        "mission_list_b": [g(0x36 + i * 2) for i in range(4)],
        "popularity": g(0x52),
        "wait_counter": g(0x54),
        "mission_flow_state": g(0x70),
        "week_of_month": g(0x74),
        "last_choice": g(0x76),
        "day_copy": data[base + 0x78],
        "month_copy": data[base + 0x79],
        "choice_1to4": g(0x7C),
        "hp_max": g(0x90),
        "hp": g(0x92),
        "weekday": g(0x9A),
        "week": week,
        "mission_level": g(0x9E),
        "mission_count": g(0xA4),
        "mission_count_x25": g(0xA6),
        "mission_left": g(0xA8),
        "mission_score": g(0xA2),
        "new_week_flag": g(0xAE),
        "week_start_day": g(0xB0),
        "week_start_day_display": g(0xB0) + 1,
        "week_start_month": g(0xB2),
        "unknown": {
            "unk_0200": [g(o) for o in (0x00, 0x02, 0x04, 0x06)],
            "unk_020e": g(0x0E),
            "unk_0230": [g(o) for o in (0x30, 0x32, 0x34)],
            "script_flag_0250": g(0x50),
            "unk_0272": g(0x72),
            "unk_027a": g(0x7A),
            "unk_027e": g(0x7E),
            "unk_0280": g(0x80),
            "unk_0282": g(0x82),
            "unk_0284": g(0x84),
            "unk_0286": g(0x86),
            "unk_0288": g(0x88),
            "unk_028a": g(0x8A),
            "unk_0298": g(0x98),
            "unk_02a0": g(0xA0),
            "unk_02aa": g(0xAA),
            "unk_02ac": g(0xAC),
            "unk_02b4": g(0xB4),
            "unk_03f8": g(0x1F8),
            "unk_03fa": g(0x1FA),
            "unk_03fc": "0x%04X" % g(0x1FC),
            "unk_03fe": "0x%04X" % g(0x1FE),
        },
    }
    return slot


def decode_image(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) != SRAM_SIZE:
        return {"file": path, "error": "size %d, expected %d"
                % (len(data), SRAM_SIZE), "checksum_ok": False,
                "valid": False}
    sig = bytes(data[0x1400:0x1408])
    sig_ok = sig == SIGNATURE
    slots = [decode_slot(data, n) for n in range(5)]
    used = [s for s in slots if s["used"]]
    headers_match = all(s["valid"] for s in used)
    return {
        "file": path,
        "size": len(data),
        "signature": sig.hex(),
        "signature_ok": sig_ok,
        "checksum": "none (signature only)",
        "checksum_ok": True,  # no checksum stored in this game
        "valid": bool(sig_ok and used and headers_match),
        "slots": slots,
    }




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
        sys.stderr.write("usage: python3 parse_save.py <save> [more]\n"
                         "       python3 parse_save.py --fix <in> <out>\n")
        return 2
    out = [decode_image(p) for p in argv[1:]]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2))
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
