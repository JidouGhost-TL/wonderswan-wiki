#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Neon Genesis Evangelion - Shito Ikusei (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Neon Genesis Evangelion - Shito Ikusei (WonderSwan) save images.

Usage:
  python3 parse_save.py <save file> [more files]   # full 32 KiB SRAM image,
                                                   # or a bare 0x461-byte block
  python3 parse_save.py --fix <in> <out>            # rewrite check bytes

Output is pretty-printed JSON. See save.h for the field layout.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

COPY_A = 0x6000
COPY_B = 0x6800
BLEN = 0x461
CHECK_OFF = 0x460

CLOCK_FLAG_BITS = {0: "running", 1: "minute_elapsed", 2: "hour_elapsed",
                   3: "is_0900", 4: "is_2100", 5: "alarm_hour"}
CONDITION_BITS = {0: "count_180_filled", 2: "timed_random", 3: "cond3",
                  4: "midday_window", 6: "cond6"}
MODIFIER_BITS = {0: "half_meter_d_decay", 1: "freeze_meter_c",
                 4: "freeze_meter_a", 5: "freeze_meter_b",
                 6: "boost_meter_a", 7: "boost_meter_b"}
SAVE_KINDS = {1: "normal", 4: "scene", 5: "run_end"}


def checksum(block: bytes) -> int:
    x = 0
    for b in block[:CHECK_OFF]:
        x ^= b
    return (x ^ 0x04) & 0xFF


def bits(v: int, names: dict) -> list:
    return [names[i] for i in range(16) if (v >> i) & 1 and i in names]


def decode_block(block: bytes) -> dict:
    u16 = lambda o: struct.unpack_from("<H", block, o)[0]
    hrs, mins, secs = u16(0x10), u16(0x0E), u16(0x0C)
    kind = u16(0x00)
    d = {
        "save_kind": kind,
        "save_kind_name": SAVE_KINDS.get(kind, "unknown"),
        "resume_scene": u16(0x02),
        "clock_flags": u16(0x04),
        "clock_flags_set": bits(u16(0x04), CLOCK_FLAG_BITS),
        "clock_speed": u16(0x06),
        "clock_subtick": u16(0x08),
        "clock_ticks": u16(0x0A),
        "clock_seconds": secs,
        "clock_minutes": mins,
        "clock_hours": hrs,
        "clock": f"{hrs:02d}:{mins:02d}:{secs:02d}",
        "clock_day": u16(0x12),
        "attr_words": [u16(0x14 + 2 * i) for i in range(6)],
        "event_select": u16(0x20),
        "growth_stage": u16(0x22),
        "condition_flags": u16(0x24),
        "condition_flags_set": bits(u16(0x24), CONDITION_BITS),
        "selected_item": u16(0x26),
        "modifier_flags": u16(0x28),
        "modifier_flags_set": bits(u16(0x28), MODIFIER_BITS),
        "meter_d": u16(0x2A),
        "counter_2c": u16(0x2C),
        "random_2e": u16(0x2E),
        "action_count": u16(0x30),
        "minute_count_180": u16(0x32),
        "minutes_meter_d_empty": u16(0x34),
        "stat_1": u16(0x36),
        "stat_2": u16(0x38),
        "stat_3": u16(0x3A),
        "meter_a": u16(0x3C),
        "meter_b": u16(0x3E),
        "meter_c": u16(0x40),
        "mode_a": u16(0x42),
        "mode_b": u16(0x44),
        "hourly_totals": [u16(0x46), u16(0x48), u16(0x4A)],
        "eval_kind": u16(0x4C),
        "eval_result": u16(0x4E),
        "flags_50": list(block[0x50:0x58]),
        "entry_states": list(block[0x58:0x90]),
        "item_table": list(block[0x90:0xC0]),
        "entry_rolls": list(block[0xC0:0xCC]),
        "event_flags_cc": u16(0xCC),
        "growth_type": u16(0xCE),
        "script_select": [u16(0xD0), u16(0xD2)],
        "seen_flags": list(block[0xD4:0xD8]),
        "script_counter": u16(0xD8),
        "ending_counter": u16(0xDA),
        "run_count": u16(0xDC),
        "records": [list(struct.unpack_from("<14H", block, 0xDE + 28 * i))
                    for i in range(32)],
        "save_counter": u16(0x45E),
        "check_stored": block[CHECK_OFF],
        "check_computed": checksum(block),
    }
    d["checksum_ok"] = d["check_stored"] == d["check_computed"]
    return d


def decode_image(data: bytes, name: str) -> dict:
    if len(data) == BLEN:
        b = decode_block(data)
        return {"file": name, "blocks": {"block": b},
                "valid": b["checksum_ok"]}
    if len(data) < COPY_B + BLEN:
        return {"file": name, "error": f"size {len(data)}: need 32768-byte "
                "SRAM or 0x461-byte block", "valid": False}
    a = decode_block(data[COPY_A:COPY_A + BLEN])
    b = decode_block(data[COPY_B:COPY_B + BLEN])
    return {"file": name,
            "copy_a": a, "copy_b": b,
            "copies_identical": data[COPY_A:COPY_A + BLEN] ==
            data[COPY_B:COPY_B + BLEN],
            "valid": a["checksum_ok"] or b["checksum_ok"]}


def fix_image(data: bytes) -> bytes:
    data = bytearray(data)
    if len(data) == BLEN:
        data[CHECK_OFF] = checksum(data)
        return bytes(data)
    for base in (COPY_A, COPY_B):
        blk = bytes(data[base:base + BLEN])
        data[base + CHECK_OFF] = checksum(blk)
    return bytes(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        out = fix_image(open(argv[2], "rb").read())
        open(argv[3], "wb").write(out)
        print(f"wrote {argv[3]} ({len(out)} bytes, checksums fixed)")
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip())
        return 2
    results = [decode_image(open(p, "rb").read(), p) for p in argv[1:]]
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
