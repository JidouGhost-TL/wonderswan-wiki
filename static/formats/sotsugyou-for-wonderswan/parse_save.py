#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Sotsugyou for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Sotsugyou for WonderSwan cartridge SRAM image.

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)

Standard library only. Reads the 32 KiB raw SRAM image (.sram).
"""
import json
import struct
import sys

SIZE = 0x8000
SLOT_BASE = 0x0573
SLOT_STRIDE = 0x800
SLOT_LEN = 0x56E
CKSUM_LEN = 0x56D

WEEKDAYS = ["Sunday", "Monday", "Tuesday", "Wednesday", "Thursday",
            "Friday", "Saturday"]
TEACHER_TYPES = {1: "rich type"}


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def checksum_of(d, base):
    return (1 + sum(d[base + 2:base + 2 + CKSUM_LEN])) & 0xFFFF


def person(d, b):
    p = {
        "flags": u16(d, b + 0x00),
        "basic": u16(d, b + 0x02),
        "basic_shown": u16(d, b + 0x02) / 10,
        "applied": u16(d, b + 0x04),
        "applied_shown": u16(d, b + 0x04) / 10,
        "memory": u16(d, b + 0x06),
        "memory_shown": u16(d, b + 0x06) / 10,
        "languages": u16(d, b + 0x08),
        "languages_shown": u16(d, b + 0x08) / 10,
        "popularity": u16(d, b + 0x0A),
        "refinement": u16(d, b + 0x0C),
        "refinement_shown": u16(d, b + 0x0C) / 10,
        "stamina": u16(d, b + 0x0E),
        "hp": u16(d, b + 0x10),
        "charm": u16(d, b + 0x12),
        "hidden_a": u16(d, b + 0x14),
        "hidden_b": u16(d, b + 0x16),
        "partner_a": u16(d, b + 0x18),
        "partner_b": u16(d, b + 0x1A),
        "cycle_strength": u16(d, b + 0x1C),
        "student_no": u16(d, b + 0x1E),
        "cycle_day": u16(d, b + 0x20),
        "rating": u16(d, b + 0x22),
        "rest_timer": u16(d, b + 0x24),
        "condition": u16(d, b + 0x26),
        "event_id": u16(d, b + 0x28),
        "event_timer": u16(d, b + 0x2A),
        "activity_count": u16(d, b + 0x2C),
        "activity_result": u16(d, b + 0x2E),
        "activity": u16(d, b + 0x30),
        "reserved_32": u16(d, b + 0x32),
        "contest_points": u16(d, b + 0x34),
        "round_score": u16(d, b + 0x36),
        "teacher_money": u16(d, b + 0x38),
        "teacher_intellect": u16(d, b + 0x3A),
        "teacher_wealth": u16(d, b + 0x3C),
        "teacher_persuasion": u16(d, b + 0x3E),
    }
    return p


def block(d, base):
    wd = u16(d, base + 0x31A)
    ttype = u16(d, base + 0x34D)
    return {
        "checksum_stored": u16(d, base + 0x000),
        "checksum_computed": checksum_of(d, base),
        "checksum_ok": u16(d, base + 0x000) == checksum_of(d, base),
        "signature": bytes(d[base + 0x002:base + 0x00C]).decode("ascii", "replace"),
        "people": [person(d, base + 0x00C + r * 0x40) for r in range(6)],
        "people_before": [person(d, base + 0x18C + r * 0x40) for r in range(6)],
        "record_table": [u16(d, base + 0x30C + i * 2) for i in range(6)],
        "day": d[base + 0x318],
        "month": d[base + 0x319],
        "weekday": wd,
        "weekday_name": WEEKDAYS[wd] if wd < 7 else None,
        "event_today": d[base + 0x31C],
        "event_tomorrow": d[base + 0x31D],
        "event_day_after": d[base + 0x31E],
        "cursor_index": d[base + 0x31F],
        "selected_student": d[base + 0x320],
        "unused_321": list(d[base + 0x321:base + 0x328]),
        "day_step": u16(d, base + 0x328),
        "schedule": list(d[base + 0x32A:base + 0x339]),
        "schedule_ptr": u16(d, base + 0x339),
        "schedule_confirmed": list(d[base + 0x33B:base + 0x34A]),
        "music": u16(d, base + 0x34A),
        "rng_index": d[base + 0x34C],
        "teacher_type": ttype,
        "teacher_type_name": TEACHER_TYPES.get(ttype),
        "const_5": u16(d, base + 0x34F),
        "const_4": u16(d, base + 0x351),
        "student_marks": list(d[base + 0x353:base + 0x358]),
        "flag_358": d[base + 0x358],
        "scene": u16(d, base + 0x359),
        "play_number": u16(d, base + 0x35B),
        "tail_nonzero": sum(1 for x in d[base + 0x35D:base + SLOT_LEN] if x),
    }


def decode(path):
    d = open(path, "rb").read()
    if len(d) != SIZE:
        raise SystemExit(f"{path}: expected {SIZE} bytes, got {len(d)}")
    slots = []
    for n in range(4):
        base = SLOT_BASE + n * SLOT_STRIDE
        s = block(d, base)
        s["slot"] = n + 1
        s["offset"] = base
        # A real save always carries the copied "Graduation" signature;
        # checksum_ok alone is not enough (an all-zero slot "fixes" to 1).
        s["used"] = s["checksum_ok"] and s["signature"] == "Graduation"
        slots.append(s)
    gallery = bytes(d[0x2574:0x2593])
    out = {
        "file": path,
        "signature": bytes(d[0x0002:0x000C]).decode("ascii", "replace"),
        "live": block(d, 0x0000),
        "slots": slots,
        "boot_flags": d[0x2573],
        "gallery_flags": gallery.hex(),
        "gallery_bits": [i for i in range(0x1F * 8)
                         if gallery[i // 8] >> (i % 8) & 1],
        "newgame_count": u16(d, 0x2593),
        "sound_scratch": bytes(d[0x2595:0x25A1]).hex(),
        "valid": any(s["used"] for s in slots),
    }
    out["checksum_ok"] = out["valid"]
    return out


def fix(inp, outp):
    d = bytearray(open(inp, "rb").read())
    if len(d) != SIZE:
        raise SystemExit(f"{inp}: expected {SIZE} bytes, got {len(d)}")
    for base in [0x0000] + [SLOT_BASE + n * SLOT_STRIDE for n in range(4)]:
        if not any(d[base:base + SLOT_LEN]):
            continue  # leave genuinely empty blocks empty
        struct.pack_into("<H", d, base, checksum_of(d, base))
    open(outp, "wb").write(bytes(d))
    print(f"wrote {outp}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix(argv[2], argv[3])
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.exit(__doc__.strip())
    res = [decode(p) for p in paths]
    print(json.dumps(res[0] if len(res) == 1 else res,
                     indent=2, ensure_ascii=False))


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
