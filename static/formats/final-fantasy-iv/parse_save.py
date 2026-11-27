#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Final Fantasy IV, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Final Fantasy IV cartridge SRAM image.

Usage:
  python3 parse_save.py <save file> [more files]     decode to pretty JSON
  python3 parse_save.py --fix <in> <out>              rewrite checksums, save copy

Each input is a raw 32768-byte SRAM image (.sram). Field layout mirrors
save.h. The game font-page text encoding is not decoded to Unicode (the
code->glyph mapping is unknown), so names are reported as raw code bytes.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SRAM_SIZE = 0x8000
RECORD = 0x807
SIG1 = b"FINAL FANTASY IV"
SIG2 = b"2001SQUARE/STING"

FILE_BASES = [0x2250 + n * RECORD for n in range(4)]
SUSP_BASE = 0x426C
SUSP_END = 0x797C  # exclusive end of checksummed suspend area
FILE_SUMS = 0x797C
SUSP_SUM = 0x798C


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def byte_sum(d, lo, hi):
    return sum(d[lo:hi]) & 0xFFFFFFFF


def decode_name(raw):
    """8 raw bytes -> list of code ints up to the 0xff terminator."""
    codes = []
    for b in raw:
        if b == 0xFF:
            break
        codes.append(b)
    return codes


def decode_char(r, o):
    c = {}
    c["hp"] = u16(r, o + 0x00)
    c["max_hp"] = u16(r, o + 0x02)
    c["mp"] = u16(r, o + 0x04)
    c["max_mp"] = u16(r, o + 0x06)
    c["unknown_08"] = list(r[o + 0x08:o + 0x0A])
    c["char_id"] = r[o + 0x0A]
    c["level"] = r[o + 0x0B]
    c["stats"] = list(r[o + 0x0C:o + 0x11])
    c["unknown_11"] = list(r[o + 0x11:o + 0x22])
    c["weapon_sel"] = r[o + 0x22]
    c["equip"] = [u16(r, o + 0x23 + 2 * i) for i in range(5)]
    c["unknown_2d"] = list(r[o + 0x2D:o + 0x36])
    c["unknown_36"] = [u16(r, o + 0x36 + 2 * i) for i in range(4)]
    c["battle_pos"] = r[o + 0x3E]
    c["exp"] = u32(r, o + 0x3F)
    c["flags"] = u16(r, o + 0x43)
    return c


def decode_record(r):
    assert len(r) == RECORD
    rec = {}
    rec["play_time"] = {"minutes": r[0], "hours": r[1]}
    rec["formation"] = list(r[2:7])
    rec["newgame_bytes"] = list(r[7:18])
    rec["characters"] = [decode_char(r, 0x12 + n * 0x45) for n in range(12)]
    rec["names_raw"] = [decode_name(r[0x34E + n * 8:0x34E + n * 8 + 8])
                        for n in range(13)]
    rec["leader_pos"] = r[0x3B6]
    rec["leader_char"] = r[0x3B7]
    rec["spells_raw"] = list(r[0x3B8:0x3B8 + 382])
    rec["inventory"] = [{"item": r[0x536 + 2 * i], "count": r[0x536 + 2 * i + 1]}
                        for i in range(128)]
    rec["map"] = u16(r, 0x636)
    rec["travel_mode"] = u16(r, 0x638)
    rec["pos_x"] = r[0x63A]
    rec["pos_y"] = r[0x63B]
    rec["map_return_raw"] = list(r[0x63C:0x63C + 18])
    rec["facing"] = r[0x64E]
    rec["progress_raw"] = list(r[0x64F:0x64F + 163])
    rec["rng_index"] = r[0x6F2]
    rec["gil"] = u32(r, 0x6F3)
    ev = r[0x6F7:0x6F7 + 272]
    rec["event_flags_set"] = [i for i in range(272 * 8)
                              if ev[i // 8] & (1 << (i % 8))]
    rec["event_flags_raw"] = list(ev)
    return rec


def decode_image(data):
    if len(data) != SRAM_SIZE:
        raise ValueError(f"expected {SRAM_SIZE} bytes, got {len(data)}")
    out = {}
    out["signatures_ok"] = (data[0x2000:0x2010] == SIG1 and
                            data[0x7FE0:0x7FF0] == SIG2)
    out["version_tag"] = bytes(data[0x7FD0:0x7FD5]).decode("ascii",
                                                           errors="replace")
    files = []
    any_file = False
    for n in range(4):
        base = FILE_BASES[n]
        stored = u32(data, FILE_SUMS + 4 * n)
        calc = byte_sum(data, base, base + RECORD)
        if stored == 0:
            present, ok = False, True  # empty slot (checksum 0 = empty)
        elif stored == 0xFFFFFFFF:
            present, ok = True, False  # invalidated at power-on
        else:
            present, ok = True, (calc == stored)
        any_file = any_file or present
        files.append({"slot": n, "present": present, "checksum_ok": ok,
                      "checksum_stored": f"0x{stored:08x}",
                      "checksum_calc": f"0x{calc:08x}",
                      "record": decode_record(data[base:base + RECORD])})
    out["files"] = files

    s_stored = u32(data, SUSP_SUM)
    s_calc = byte_sum(data, SUSP_BASE, SUSP_END)
    if s_stored == 0:
        s_present, s_ok = False, True
    elif s_stored == 0xFFFFFFFF:
        s_present, s_ok = True, False
    else:
        s_present, s_ok = True, (s_calc == s_stored)
    out["suspend"] = {
        "present": s_present, "checksum_ok": s_ok,
        "checksum_stored": f"0x{s_stored:08x}",
        "checksum_calc": f"0x{s_calc:08x}",
        "record": decode_record(data[SUSP_BASE:SUSP_BASE + RECORD]),
        "sys_flags_1": f"0x{u16(data, 0x6A17):04x}",
        "sys_flags_2": f"0x{u16(data, 0x6A19):04x}",
        "fx_counters_raw": list(data[0x6A1B:0x6A23]),
        "map_tiles_nonzero": sum(1 for b in data[0x4A73:0x6A17] if b),
        "field_obj_nonzero": sum(1 for b in data[0x6A23:0x75B6] if b),
        "field_state_nonzero": sum(1 for b in data[0x75B6:0x797C] if b),
    }
    out["last_file"] = data[0x7990]
    out["tempcopy_flag"] = data[0x79A2]
    out["palette_nonzero"] = sum(1 for b in data[0x2010:0x2210] if b)
    out["valid"] = bool(out["signatures_ok"] and
                        all(f["checksum_ok"] for f in files) and s_ok and
                        (any_file or s_present))
    out["checksum_ok"] = bool(all(f["checksum_ok"] for f in files) and s_ok)
    return out


def fix_image(data):
    """Return a copy of data with all checksums recomputed (empty stays 0)."""
    if len(data) != SRAM_SIZE:
        raise ValueError(f"expected {SRAM_SIZE} bytes, got {len(data)}")
    d = bytearray(data)
    for n in range(4):
        base = FILE_BASES[n]
        stored = u32(d, FILE_SUMS + 4 * n)
        if stored != 0:  # keep empty slots empty
            struct.pack_into("<I", d, FILE_SUMS + 4 * n,
                             byte_sum(d, base, base + RECORD))
    if u32(d, SUSP_SUM) != 0:
        struct.pack_into("<I", d, SUSP_SUM, byte_sum(d, SUSP_BASE, SUSP_END))
    return bytes(d)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = open(argv[2], "rb").read()
        open(argv[3], "wb").write(fix_image(data))
        print(f"checksums fixed: {argv[2]} -> {argv[3]}")
        return 0
    if len(argv) < 2 or argv[1].startswith("--"):
        print(__doc__.strip().splitlines()[0])
        print("Usage: python3 parse_save.py <save file> [more files]")
        print("       python3 parse_save.py --fix <in> <out>")
        return 2
    results = {}
    for path in argv[1:]:
        try:
            results[path] = decode_image(open(path, "rb").read())
        except (OSError, ValueError) as e:
            results[path] = {"error": str(e)}
    print(json.dumps(results, indent=2))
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
