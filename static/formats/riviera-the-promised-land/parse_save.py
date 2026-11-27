#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Riviera - Yakusoku no Chi Riviera, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Riviera (WSC, Japan Rev 1) raw save images (.sram 32 KiB, .ieep 2 KiB).

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)

Single file -> one decode object; several files -> {path: decode} object.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SRAM_SIZE = 32768
IEEP_SIZE = 2048
MAGIC = b"WANDER SWAN RIVI"
STAMP = b"2002BANDAI/STING"
MAGIC_OFF = 0x20D0
FLAGS_OFF = 0x20E0
SLOT_BASES = (0x20E2, 0x2D0A, 0x3932)
SLOT_LEN = 0x0C24
REGION3_OFF = 0x455A
REGION3_LEN = 0x1220
WORK_OFF = 0x577E
SYS_OFF = 0x75CA
SYS_LEN = 0x018C
STAMP_OFF = 0x7FF0


def u32le(b, o):
    return struct.unpack_from("<I", b, o)[0]


def checksum32(data):
    return sum(data) & 0xFFFFFFFF


def decode_sram(path, img):
    magic = img[MAGIC_OFF:MAGIC_OFF + 16]
    stamp = img[STAMP_OFF:STAMP_OFF + 16]
    magic_ok = magic == MAGIC
    stamp_ok = stamp == STAMP
    flags = img[FLAGS_OFF]
    slots_valid = [bool(flags & (1 << i)) for i in range(3)]
    last_saved = (flags >> 4) - 1  # high nibble = last slot + 1
    if not 0 <= last_saved <= 2:
        last_saved = None
    slots = []
    for i, base in enumerate(SLOT_BASES):
        data = img[base:base + SLOT_LEN]
        stored = u32le(img, base + SLOT_LEN)
        computed = checksum32(data)
        cksum_ok = stored == computed
        has_data = any(data)
        valid = slots_valid[i] and cksum_ok
        hh, mm, ss, ff = data[0], data[1], data[2], data[3]
        slots.append({
            "index": i,
            "base": f"0x{base:04x}",
            "flagged_valid": slots_valid[i],
            "has_data": has_data,
            "stored_checksum": f"0x{stored:08x}",
            "computed_checksum": f"0x{computed:08x}",
            "checksum_ok": cksum_ok,
            "valid": valid,
            "time": {"hh": hh, "mm": mm, "ss": ss, "ff": ff,
                     "text": f"{hh:02d}:{mm:02d}:{ss:02d}.{ff:02d}"},
            "location_id_guess": data[4],
            "score_hi_guess": data[8],
            "nonzero_bytes": sum(1 for b in data if b),
        })
    # Region 3 (never observed non-empty).
    r3 = img[REGION3_OFF:REGION3_OFF + REGION3_LEN]
    r3_stored = u32le(img, REGION3_OFF + REGION3_LEN)
    r3_computed = checksum32(r3)
    # Work mirror: should equal last-saved slot data+checksum.
    work = img[WORK_OFF:WORK_OFF + SLOT_LEN + 4]
    mirror_of = None
    for i, base in enumerate(SLOT_BASES):
        if work == img[base:base + SLOT_LEN + 4] and any(img[base:base + SLOT_LEN]):
            mirror_of = i
    # System block (checksum routines dead; stored value stale).
    sysb = img[SYS_OFF:SYS_OFF + SYS_LEN]
    sys_stored = u32le(img, SYS_OFF + SYS_LEN)
    all_ok = all(s["checksum_ok"] for s, v in zip(slots, slots_valid) if v)
    valid = bool(magic_ok and stamp_ok and any(s["valid"] for s in slots))
    return {
        "file": path,
        "medium": "sram",
        "size": len(img),
        "magic": {"raw": magic.decode("ascii", "replace"), "ok": magic_ok},
        "stamp": {"raw": stamp.decode("ascii", "replace"), "ok": stamp_ok},
        "flags": {"raw": f"0x{flags:02x}",
                  "slots_valid": slots_valid, "last_saved": last_saved},
        "slots": slots,
        "region3": {"base": f"0x{REGION3_OFF:04x}", "nonzero_bytes": sum(1 for b in r3 if b),
                    "stored_checksum": f"0x{r3_stored:08x}",
                    "computed_checksum": f"0x{r3_computed:08x}",
                    "checksum_ok": r3_stored == r3_computed},
        "work_mirror": {"base": f"0x{WORK_OFF:04x}", "mirrors_slot": mirror_of},
        "system_block": {"base": f"0x{SYS_OFF:04x}",
                         "nonzero_bytes": sum(1 for b in sysb if b),
                         "stored_checksum": f"0x{sys_stored:08x}",
                         "computed_checksum": f"0x{checksum32(sysb):08x}",
                         "note": "checksum never maintained (store/verify have no callers)"},
        "checksum_ok": all_ok,
        "valid": valid,
    }


def decode_ieep(path, img):
    nz = sum(1 for b in img if b)
    return {"file": path, "medium": "ieep", "size": len(img),
            "nonzero_bytes": nz,
            "note": "console internal EEPROM: 22 constant factory bytes, never "
                    "modified by the game (identical in all 269 captures)",
            "checksum_ok": True, "valid": False}


def decode(path):
    with open(path, "rb") as f:
        img = f.read()
    if len(img) == SRAM_SIZE:
        return decode_sram(path, img)
    if len(img) == IEEP_SIZE:
        return decode_ieep(path, img)
    return {"file": path, "size": len(img),
            "error": f"unexpected size (want {SRAM_SIZE} or {IEEP_SIZE})",
            "checksum_ok": False, "valid": False}


def fix(in_path, out_path):
    with open(in_path, "rb") as f:
        img = bytearray(f.read())
    if len(img) != SRAM_SIZE:
        return {"out": out_path, "error": "not a 32 KiB sram image", "fixed": []}
    flags = img[FLAGS_OFF]
    fixed = []
    for i, base in enumerate(SLOT_BASES):
        data = bytes(img[base:base + SLOT_LEN])
        if (flags & (1 << i)) or any(data):
            struct.pack_into("<I", img, base + SLOT_LEN, checksum32(data))
            fixed.append(f"slot{i}")
    r3 = bytes(img[REGION3_OFF:REGION3_OFF + REGION3_LEN])
    if any(r3):
        struct.pack_into("<I", img, REGION3_OFF + REGION3_LEN, checksum32(r3))
        fixed.append("region3")
    with open(out_path, "wb") as f:
        f.write(img)
    return {"out": out_path, "fixed": fixed}


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        print(json.dumps(fix(argv[2], argv[3]), indent=2))
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.stderr.write(__doc__ + "\n")
        return 2
    if len(files) == 1:
        print(json.dumps(decode(files[0]), indent=2))
    else:
        print(json.dumps({p: decode(p) for p in files}, indent=2))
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
