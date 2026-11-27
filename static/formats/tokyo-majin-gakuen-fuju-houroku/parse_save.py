#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Tokyo Majin Gakuen - Fuju Houroku, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for Tokyo Majin Gakuen: Fuju Houroku (WonderSwan) cartridge SRAM.

Layout (32 KiB SRAM image):
  0x0000-0x0FFF  live workspace (SRAM used as extra RAM; persists, mostly
                  unchecksummed): RNG seeds, character data, name-entry work
  0x1000-0x1027  global save header (40 bytes)
  0x1028-0x1EA3  save record A (3708 bytes, body + header copy)
  0x1EA4-0x2D1F  save record B (same, redundant copy)
  0x2D9A/0x4000/0x42F0/0x45E0 + 0x5FC0-0x761B  second (late-game) save system
  0x7FC0-0x7FDF  boot/format tag block
The console internal EEPROM (.ieep) is unused by this title.

Usage:
  python3 parse_save.py <save.sram> [more.sram ...]
  python3 parse_save.py --fix <in.sram> <out.sram>
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIZE = 0x8000
HDR_OFF = 0x1000
HDR_LEN = 0x28
REC_LEN = 0xE7C
REC_A = 0x1028
REC_B = 0x1EA4

# (workspace src, record-A dst, record-B dst, word count) from ROM table @4000:35D0
COPY_TABLE = [
    (0x0140, 0x1028, 0x1EA4, 0x0600),
    (0x0DC0, 0x1C3C, 0x2AB8, 0x0010),
    (0x0DE0, 0x1C5C, 0x2AD8, 0x0050),
    (0x0DAC, 0x1C28, 0x2AA4, 0x000A),
    (0x0E80, 0x1CFC, 0x2B78, 0x0040),
    (0x0F00, 0x1D7C, 0x2BF8, 0x0040),
    (0x0F80, 0x1DFC, 0x2C78, 0x0040),
    (0x1000, 0x1E7C, 0x2CF8, 0x0014),
]

# (primary, backup, word count) from ROM table @4000:36BF (second save system)
SYS2_TABLE = [
    (0x1000, 0x6E80, 0x0014),
    (0x2D9A, 0x6EA8, 0x0016),
    (0x0140, 0x5FC0, 0x0600),
    (0x45E0, 0x74B4, 0x00B4),
    (0x0DC0, 0x6C40, 0x0010),
    (0x0DE0, 0x6C60, 0x0050),
    (0x0DAC, 0x6C2C, 0x000A),
    (0x0E80, 0x6D00, 0x0040),
    (0x0F00, 0x6D80, 0x0040),
    (0x0F80, 0x6E00, 0x0040),
    (0x4000, 0x6ED4, 0x0178),
    (0x42F0, 0x71C4, 0x0178),
]


def u16(b, off):
    return struct.unpack_from("<H", b, off)[0]


def sum16(b, off, nwords):
    return sum(struct.unpack_from("<%dH" % nwords, b, off)) & 0xFFFF


def decode_header(b, off):
    raw = bytes(b[off:off + HDR_LEN])
    name_raw = raw[0x10:0x1C]
    try:
        name = name_raw.decode("shift_jis").rstrip("\x00")
    except Exception:
        name = None
    flag = u16(b, off)
    return {
        "offset": "0x%04x" % off,
        "flag": flag,
        "flag_valid_bit": bool(flag & 1),
        "flag_bit1": bool(flag & 2),
        "progress": u16(b, off + 0x02),
        "field_0x04_0x0b": raw[0x04:0x0C].hex(),
        "field_0x0c": raw[0x0C],
        "field_0x0d": raw[0x0D],
        "field_0x0e": raw[0x0E],
        "field_0x0f": raw[0x0F],
        "name_sjis": name_raw.hex(),
        "name": name,
        "birthday_month": raw[0x1E],
        "birthday_day": raw[0x1F],
        "field_0x20_0x23": raw[0x20:0x24].hex(),
        "table_slots": u16(b, off + 0x24),
        "checksum_stored": "0x%04x" % u16(b, off + 0x26),
    }


def decode_record(b, off, tag):
    nwords = REC_LEN // 2
    total = sum16(b, off, nwords)
    cksum_off = off + REC_LEN - 2
    body = {
        "char_stats": {"offset": "0x%04x" % (off + 0x0000), "size": 0x75,
                       "sha_hint": "%04x" % (sum(bytes(b[off:off + 0x75])) & 0xFFFF)},
        "card_records": {"offset": "0x%04x" % (off + 0x0075), "size": 0x3F,
                         "note": "21 x 3-byte records"},
        "unused_ff": {"offset": "0x%04x" % (off + 0x00B4), "size": 0xB4C},
        "flags_dac": {"offset": "0x%04x" % (off + 0x0C00), "size": 0x14,
                      "hex": bytes(b[off + 0x0C00:off + 0x0C14]).hex()},
        "flags_dc0": {"offset": "0x%04x" % (off + 0x0C14), "size": 0x20,
                      "hex": bytes(b[off + 0x0C14:off + 0x0C34]).hex()},
        "param_table": {"offset": "0x%04x" % (off + 0x0C34), "size": 0xA0},
        "slot_table_0": {"offset": "0x%04x" % (off + 0x0CD4), "size": 0x80},
        "slot_table_1": {"offset": "0x%04x" % (off + 0x0D54), "size": 0x80},
        "slot_table_2": {"offset": "0x%04x" % (off + 0x0DD4), "size": 0x80},
    }
    hdr = decode_header(b, off + REC_LEN - HDR_LEN)
    return {
        "offset": "0x%04x" % off,
        "size": REC_LEN,
        "checksum_ok": total == 0,
        "checksum_sum": "0x%04x" % total,
        "checksum_offset": "0x%04x" % cksum_off,
        "body": body,
        "header_copy": hdr,
    }


def decode(path):
    with open(path, "rb") as f:
        b = f.read()
    if len(b) < 0x2D20:
        return {"file": path, "error": "too short (%d bytes)" % len(b),
                "valid": False}
    if len(b) < SIZE:
        b = b + b"\x00" * (SIZE - len(b))
    rec_a = decode_record(b, REC_A, "A")
    rec_b = decode_record(b, REC_B, "B")
    hdr = decode_header(b, HDR_OFF)
    sys2_sum = 0
    for (p, _q, c) in SYS2_TABLE:
        sys2_sum = (sys2_sum + sum16(b, p, c)) & 0xFFFF
    sys2_backup_zero = all(x == 0 for x in b[0x5FC0:0x761C])
    title = bytes(b[0x7FC4:0x7FE0])
    try:
        title_s = title.decode("ascii")
    except Exception:
        title_s = None
    out = {
        "file": path,
        "size": len(b),
        "flag": hdr["flag"],
        "global_header": hdr,
        "record_a": rec_a,
        "record_b": rec_b,
        "checksum_ok": rec_a["checksum_ok"] and rec_b["checksum_ok"],
        "records_identical": bytes(b[REC_A:REC_A + REC_LEN]) == bytes(b[REC_B:REC_B + REC_LEN]),
        "valid": bool(hdr["flag"] & 1) and rec_a["checksum_ok"] and rec_b["checksum_ok"],
        "system2": {
            "primary_sum": "0x%04x" % sys2_sum,
            "primary_ok": sys2_sum == 0,
            "backup_all_zero": sys2_backup_zero,
        },
        "workspace": {
            "rng_seeds": ["0x%04x" % u16(b, o) for o in (0x138, 0x13A, 0x13C, 0x13E)],
            "title_state_0x125": b[0x125],
            "progress_flag_0xddf": b[0xDDF],
            "story_flag_0xdb2": b[0xDB2],
        },
        "boot_tags": {
            "tag_0x7fc0": "0x%08x" % struct.unpack_from("<I", b, 0x7FC0)[0],
            "title_string": title_s,
            "field_0x7ffe": "0x%04x" % u16(b, 0x7FFE),
        },
        "internal_eeprom": "unused by this title (constant across all states)",
    }
    return out


def fix(in_path, out_path):
    with open(in_path, "rb") as f:
        b = bytearray(f.read())
    if len(b) < 0x2D20:
        raise SystemExit("input too short (%d bytes)" % len(b))
    for rec in (REC_A, REC_B):
        ck = rec + REC_LEN - 2
        b[ck] = 0
        b[ck + 1] = 0
        s = sum(struct.unpack_from("<1854H", b, rec)) & 0xFFFF
        struct.pack_into("<H", b, ck, (-s) & 0xFFFF)
    with open(out_path, "wb") as f:
        f.write(b)
    print("wrote %s (record checksums recomputed)" % out_path)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix(argv[2], argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        raise SystemExit(0 if files else 1)
    results = [decode(p) for p in files]
    print(json.dumps(results[0] if len(results) == 1 else results,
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
