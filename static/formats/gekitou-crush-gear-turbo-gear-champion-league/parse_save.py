#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Gekitou! Crush Gear Turbo: Gear Champion League, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Gekitou Crash Gear Turbo save images to JSON.

Usage: python3 parse_save.py <save file> [more files]
       python3 parse_save.py --fix <in> <out>
Stdlib only, Python 3.11+.
"""
import json
import struct
import sys

SIG = b"CRASHGEARTURBO_0"
REC_LEN = 0x8EA
COPY_LEN = 0xA9C
MAIN_OFF = 0x20
BACKUP_OFF = 0xABC
CHECK_OFF = 0xA9A  # relative to copy start

PART_LIST_OFFS = [0x162, 0x22A, 0x2F2, 0x3BA, 0x482, 0x54A]
PART_RANGES = [(0x01, 0x0F), (0x10, 0x1F), (0x40, 0x4F), (0x20, 0x3F),
               (0x50, 0x8F), (0x90, 0xCF)]


def checksum(data: bytes, off: int) -> int:
    return (-sum(data[off:off + REC_LEN]) & 0xFFFF)


def flag_set(data: bytes, base: int, n: int) -> bool:
    return bool(data[base + (n >> 3)] & (0x80 >> (n & 7)))


def set_flags(data: bytes, base: int, count: int = 0xFE * 8):
    out = []
    for n in range(count):
        if flag_set(data, base, n):
            out.append(n)
    return out


def decode_record(data: bytes, off: int):
    rec = {}
    rec["event_flags_set"] = set_flags(data, off)
    fl = rec["event_flags_set"]
    rec["game_started_flag1"] = 1 in fl
    # monthly progression flags observed: 0x313 Jan, +0x314 Feb, +0x315 Mar
    rec["monthly_flags_0x313_0x31e"] = [f for f in fl if 0x313 <= f <= 0x31E]
    rec["save_kind"] = data[off + 0x100]  # 0x120 - 0x20
    rec["title_mode"] = struct.unpack_from("<H", data, off + 0x101)[0]
    rec["counters_0123"] = list(data[off + 0x103:off + 0x10A])
    rec["part_display_012a"] = [
        list(data[off + 0x10A + i * 6:off + 0x10A + i * 6 + 6]) for i in range(6)
    ]
    rec["battle_vars_014e"] = list(data[off + 0x12E:off + 0x142])
    # parts (offsets relative to copy start so backup decodes too)
    parts = []
    for li, lo_abs in enumerate(PART_LIST_OFFS):
        lo = off + (lo_abs - MAIN_OFF)
        entries = []
        for e in range(50):
            a = lo + e * 4
            g, p, u2, u3 = data[a:a + 4]
            if g or p or u2 or u3:
                entries.append({"index": e, "gear": g, "part": p,
                                "part_hex": f"0x{p:02x}", "unk2": u2, "unk3": u3})
        parts.append({"list": li, "offset": f"0x{lo:03x}",
                      "range": f"0x{PART_RANGES[li][0]:02x}-0x{PART_RANGES[li][1]:02x}",
                      "count_nonzero": len(entries), "entries": entries})
    rec["parts_owned"] = parts
    # gears
    gears = []
    for g in range(5):
        a = off + (0x612 - MAIN_OFF) + g * 0x27
        words = list(struct.unpack_from("<7H", data, a))
        gears.append({
            "gear": g + 1,
            "name_words": [f"0x{w:04x}" for w in words],
            "in_use": data[a + 0x20],
            "links_1based": list(data[a + 0x21:a + 0x27]),
        })
    rec["gear_builds"] = gears
    # gear status: keep raw hex (working data)
    rec["gear_status_3x8b_hex"] = [
        data[off + (o - MAIN_OFF):off + (o - MAIN_OFF) + 0x8B].hex()
        for o in (0x6D5, 0x760, 0x7EB)
    ]
    rec["tournament_0876_hex"] = data[off + 0x856:off + 0x8AA].hex()  # 0x876-0x8C9 rel
    rec["tourn_mask_a_08ca"] = struct.unpack_from("<H", data, off + 0x8AA)[0]
    rec["tourn_mask_b_08cc"] = struct.unpack_from("<H", data, off + 0x8AC)[0]
    rec["money"] = struct.unpack_from("<I", data, off + 0x8AE)[0]
    rec["month_ctr_a_08d2"] = struct.unpack_from("<H", data, off + 0x8B2)[0]
    rec["month_ctr_b_08d4"] = struct.unpack_from("<H", data, off + 0x8B4)[0]
    rec["month"] = data[off + 0x8B6]
    rec["stage"] = data[off + 0x8B7]
    rec["unk_08d8_hex"] = data[off + 0x8B8:off + 0x8EA].hex()
    return rec


def decode_sram(path: str, data: bytes):
    sig = bytes(data[0x10:0x20])
    main_calc = checksum(data, MAIN_OFF)
    main_stored = struct.unpack_from("<H", data, MAIN_OFF + CHECK_OFF)[0]
    back_calc = checksum(data, BACKUP_OFF)
    back_stored = struct.unpack_from("<H", data, BACKUP_OFF + CHECK_OFF)[0]
    main_ok = main_calc == main_stored
    back_ok = back_calc == back_stored
    sig_ok = sig == SIG
    flag1 = bool(data[0x20] & 0x40)
    out = {
        "file": path,
        "medium": "cart SRAM",
        "size": len(data),
        "signature": sig.decode("ascii", "replace"),
        "signature_ok": sig_ok,
        "main": {
            "offset": f"0x{MAIN_OFF:03x}",
            "checksum_stored": f"0x{main_stored:04x}",
            "checksum_calc": f"0x{main_calc:04x}",
            "checksum_ok": main_ok,
        },
        "backup": {
            "offset": f"0x{BACKUP_OFF:03x}",
            "checksum_stored": f"0x{back_stored:04x}",
            "checksum_calc": f"0x{back_calc:04x}",
            "checksum_ok": back_ok,
        },
    }
    out["main"]["record"] = decode_record(data, MAIN_OFF)
    out["backup"]["record"] = decode_record(data, BACKUP_OFF)
    out["backup_is_previous_save"] = None  # filled by caller when comparing
    out["checksum_ok"] = main_ok  # primary copy
    out["valid"] = bool(sig_ok and main_ok and flag1)
    out["valid_reason"] = (
        "signature ok, main checksum ok, flag1 set" if out["valid"]
        else f"sig_ok={sig_ok} main_ok={main_ok} flag1={flag1}"
    )
    return out


def decode_file(path: str):
    data = open(path, "rb").read()
    if len(data) == 0x8000:
        return decode_sram(path, data)
    if len(data) == 0x800:
        nz = sum(1 for b in data if b != 0)
        return {
            "file": path, "medium": "internal EEPROM", "size": len(data),
            "used": False, "nonzero_bytes": nz,
            "note": "this game does not use the console internal EEPROM",
            "checksum_ok": True, "valid": True,
        }
    return {"file": path, "size": len(data), "error": "unknown image size",
            "checksum_ok": False, "valid": False}


def fix_file(inp: str, outp: str):
    data = bytearray(open(inp, "rb").read())
    if len(data) != 0x8000:
        raise SystemExit("fix only supports 32 KiB SRAM images")
    for off in (MAIN_OFF, BACKUP_OFF):
        struct.pack_into("<H", data, off + CHECK_OFF, checksum(data, off))
    open(outp, "wb").write(bytes(data))
    print(f"wrote {outp} with recomputed checksums")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_file(argv[2], argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return
    results = [decode_file(f) for f in files]
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2))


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
