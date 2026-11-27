#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Hanjuku Hero: Aa, Sekai yo Hanjuku Nare...!!, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Hanjuku Hero cart-SRAM save parser. See save.h for the layout.

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksums, save copy
Stdlib only, Python 3.11+.
"""
import json
import struct
import sys

SIG = b"01-11-27 V1.50   BANDAI / STING "
FILE_LEN = 0xA80
NFILES = 5
FILE_BASE = 0x102B
BACKUP_OFF = 0x3480


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def file_sum(blk):
    return sum(blk) & 0xFFFF


def decode_name(raw):
    try:
        s = bytes(raw).decode("cp932")
    except Exception:
        s = bytes(raw).decode("cp932", errors="replace")
    return s.replace("\x00", "")


def parse_unit(rec):
    return {
        "type": rec[0],
        "used": rec[0] != 0xFF,
        "flag01": rec[1],
        "x": u16(rec, 8),
        "y": u16(rec, 10),
        "flag0e": rec[0x0E],
        "flag12": rec[0x12],
        "castle": rec[0x16],
        "raw": bytes(rec).hex(),
    }


def parse_general(rec):
    return {
        "id": rec[0],
        "used": rec[0] != 0xFF,
        "field01": rec[1],
        "field06": u16(rec, 6),
        "x": u16(rec, 8),
        "y": u16(rec, 10),
        "field0c": rec[0x0C],
        "field0d": rec[0x0D],
        "field10": rec[0x10],
        "field13": rec[0x13],
        "slot": rec[0x16],
        "raw": bytes(rec).hex(),
    }


def parse_castle(rec):
    return {
        "owner": rec[0],
        "flag01": rec[1],
        "best_unit": rec[4],
        "best_rating": rec[5],
        "field0c": rec[0x0C],
        "months_left": rec[0x0D],
        "raw": bytes(rec).hex(),
    }


def parse_file(blk, stored_ck):
    st = blk[0]
    used = (st & 0x0F) != 0
    computed = file_sum(blk)
    f = {"status": st, "used": used, "damaged": bool(st & 0x10),
         "stored_checksum": stored_ck, "computed_checksum": computed,
         "checksum_ok": computed == stored_ck}
    if not used:
        return f
    c = blk[1:1 + 0x2F]          # CC4E block
    n = blk[0x30:0x30 + 0x110]   # CC88 block
    f["scenario"] = c[0]
    f["chapter"] = c[0] + 1
    f["cc4f"] = c[1]
    f["year"] = c[2]
    f["month0"] = c[3]
    f["month"] = c[3] + 1
    f["cc52"] = c[4]
    f["cc53"] = c[5]
    f["cc54"] = c[6]
    f["cc55_57"] = list(c[7:10])
    f["cc58_59"] = list(c[10:12])
    f["cc5a_5b"] = list(c[12:14])
    f["cc5c"] = c[14]
    f["cc5d_5e"] = list(c[15:17])
    f["cc5f"] = c[17]
    f["cc60"] = u16(c, 18)
    f["cc62"] = u16(c, 20)
    f["cc64_67"] = list(c[22:26])
    f["cc68"] = u16(c, 26)
    f["cc6a"] = u16(c, 28)
    f["cc6c"] = u16(c, 30)
    f["cc6e"] = u16(c, 32)
    f["cc70_71"] = list(c[34:36])
    f["cc72"] = u16(c, 36)
    f["cc74"] = u16(c, 38)
    f["cc76"] = c[40]
    f["ckpt_year"] = c[41]
    f["ckpt_month0"] = c[42]
    f["ckpt_cc54"] = c[43]
    f["cc7a_7c"] = list(c[44:47])
    f["name_raw"] = bytes(n[0:16]).hex()
    f["name"] = decode_name(n[0:16])
    f["gold"] = u16(n, 16)
    f["cc9a"] = u16(n, 18)
    f["cc9c"] = u16(n, 20)
    f["cc9e_castle_income"] = u16(n, 22)
    f["cca0_unit_cost"] = u16(n, 24)
    f["cca2_castles"] = n[26]
    f["cca3_units"] = n[27]
    f["cca4_flagged"] = n[28]
    f["cca5"] = n[29]
    f["cca6"] = n[30]
    f["cca7"] = u16(n, 31)
    f["cca9"] = u16(n, 33)
    f["ccab"] = list(n[35:67])
    f["cccb"] = bytes(n[67:100]).hex()
    f["ccec"] = bytes(n[100:116]).hex()
    f["ccfc"] = u16(n, 116)
    f["ccfe"] = u16(n, 118)
    f["cd00"] = u16(n, 120)
    f["cd02"] = u16(n, 122)
    f["cd04"] = bytes(n[124:134]).hex()
    f["cd0e"] = list(n[134:166])
    f["cd2e"] = list(n[166:198])
    f["cd4e"] = bytes(n[198:220]).hex()
    f["ckpt_gold"] = u16(n, 220)
    f["ckpt_cc9a"] = u16(n, 222)
    f["ckpt_cc9c"] = u16(n, 224)
    f["ckpt_cca5"] = n[226]
    f["cd6b"] = list(n[227:259])
    f["cd8b"] = bytes(n[259:264]).hex()
    f["cd90"] = bytes(n[264:272]).hex()
    d0 = blk[0x140:0x140 + 0x840]
    f["units"] = [parse_unit(d0[i * 32:(i + 1) * 32]) for i in range(32)]
    f["units_used"] = sum(1 for u in f["units"] if u["used"])
    d4 = blk[0x540:0x540 + 0x440]
    f["generals"] = [parse_general(d4[i * 32:(i + 1) * 32]) for i in range(34)]
    f["generals_used"] = sum(1 for g in f["generals"] if g["used"])
    d8 = blk[0x980:0x980 + 0x100]
    f["castles"] = [parse_castle(d8[i * 16:(i + 1) * 16]) for i in range(16)]
    return f


def parse_image(data, name=""):
    if len(data) != 32768:
        raise ValueError(f"{name}: expected 32768 bytes, got {len(data)}")
    sig1 = data[0x1000:0x1020]
    sig2 = data[0x7FD0:0x7FF0]
    out = {"file": name,
           "signature1": sig1.decode("ascii", errors="replace"),
           "signature2": sig2.decode("ascii", errors="replace"),
           "signatures_ok": sig1 == SIG and sig2 == SIG,
           "last_slot": data[0x1020]}
    files = []
    for i in range(NFILES):
        base = FILE_BASE + i * FILE_LEN
        blk = data[base:base + FILE_LEN]
        files.append(parse_file(blk, u16(data, 0x1021 + 2 * i)))
        bak = data[base + BACKUP_OFF:base + BACKUP_OFF + FILE_LEN]
        files[i]["backup_matches"] = bytes(bak) == bytes(blk)
    out["files"] = files
    out["resume_flag_792b"] = data[0x792B]
    out["unknown_792c"] = data[0x792C]
    out["live_flags_792d"] = u16(data, 0x792D)
    out["live_counter_792f"] = data[0x792F]
    out["live_counter_7930"] = data[0x7930]
    out["carried_7931"] = u16(data, 0x7931)
    used = [f for f in files if f["used"]]
    out["valid"] = (out["signatures_ok"] and data[0x1020] < 5
                    and all(f["checksum_ok"] for f in used))
    return out


def fix_image(data):
    data = bytearray(data)
    if len(data) != 32768:
        raise ValueError(f"expected 32768 bytes, got {len(data)}")
    data[0x1000:0x1020] = SIG
    data[0x7FD0:0x7FF0] = SIG
    for i in range(NFILES):
        base = FILE_BASE + i * FILE_LEN
        blk = bytes(data[base:base + FILE_LEN])
        struct.pack_into("<H", data, 0x1021 + 2 * i, file_sum(blk))
        data[base + BACKUP_OFF:base + BACKUP_OFF + FILE_LEN] = blk
    return bytes(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as fh:
            data = fh.read()
        with open(argv[3], "wb") as fh:
            fh.write(fix_image(data))
        print(f"fixed checksums: {argv[2]} -> {argv[3]}")
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        print("Usage: python3 parse_save.py <save file> [more files] | --fix <in> <out>")
        return 2
    results = []
    for path in argv[1:]:
        with open(path, "rb") as fh:
            data = fh.read()
        results.append(parse_image(data, path))
    print(json.dumps(results[0] if len(results) == 1 else results,
                     indent=2, ensure_ascii=False))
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
