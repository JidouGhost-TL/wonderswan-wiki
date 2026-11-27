#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Tekken Card Challenge, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Tekken Card Challenge save parser.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw SRAM image(s) to JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s), save copy

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

CHAR_NAMES = ["JIN", "XIAOYU", "HWOARANG"] + [f"ch{i}" for i in range(3, 16)] + \
    ["secret16"] + ["ch17", "ch18", "ch19"] + ["secret20"]
# name confidence: index 0 confirmed, 1-2 likely, rest unknown/bit-position only
START_AREAS = [0x05, 0x00, 0x0a, 0x14, 0x0a, 0x0f, 0x0a, 0x14, 0x0f, 0x05,
               0x0a, 0x0a, 0x14, 0x0f, 0x0f, 0x05, 0x14, 0x05, 0x0f, 0x0f, 0x00]


def checksum(data: bytes) -> int:
    return (sum(data) + 0x32) & 0xFF


def bits_to_list(raw: bytes, count=21):
    return [i for i in range(count) if raw[i // 8] >> (i % 8) & 1]


def parse_image(data: bytes, name: str) -> dict:
    if len(data) < 0x4CA:
        raise ValueError(f"{name}: file too short ({len(data)} bytes, need >= 0x4ca)")
    out = {"file": name, "size": len(data), "blocks": {}}

    # options block 0x100
    opt = data[0x100:0x104]
    opt_ok = checksum(opt[:3]) == opt[3]
    out["blocks"]["options"] = {"offset": "0x100", "checksum_ok": opt_ok}
    out["options"] = {
        "rank": opt[0],
        "rank_valid_range": opt[0] <= 8,
        "reserved": list(opt[1:3]),
        "check": f"0x{opt[3]:02x}",
        "check_expected": f"0x{checksum(opt[:3]):02x}",
    }

    # adventure block 0x180
    adv = data[0x180:0x19E]
    adv_ok = checksum(adv[:0x1D]) == adv[0x1D]
    out["blocks"]["adventure"] = {"offset": "0x180", "checksum_ok": adv_ok}
    cur = adv[0]
    out["adventure"] = {
        "current_char_number": cur if cur != 0xFF else None,
        "current_char_index": (cur // 2) if cur != 0xFF else None,
        "current_char_name": (CHAR_NAMES[cur // 2] if cur != 0xFF and cur // 2 < 21 else None),
        "adventure_started": cur != 0xFF,
        "cleared": bits_to_list(adv[1:4]),
        "unused_0x184": adv[4],
        "available": bits_to_list(adv[5:8]),
        "join_progress": {str(i): adv[8 + i] for i in range(21)},
        "check": f"0x{adv[0x1D]:02x}",
        "check_expected": f"0x{checksum(adv[:0x1D]):02x}",
    }

    # character records
    out["records"] = []
    all_rec_ok = True
    for n in range(21):
        o = 0x200 + n * 0x22
        rec = data[o:o + 0x22]
        ok = checksum(rec[:0x21]) == rec[0x21]
        all_rec_ok &= ok
        flags = rec[0x1E]
        area = rec[0x1F]
        out["records"].append({
            "index": n,
            "char_number": n * 2,
            "name": CHAR_NAMES[n],
            "checksum_ok": ok,
            "stage": rec[0x00] + 1,
            "stars": rec[0x01],
            "deck": list(rec[0x02:0x06]),
            "counts": list(rec[0x06:0x15]),
            "combo2": list(rec[0x15:0x17]),
            "combo3": list(rec[0x17:0x1A]),
            "combo4": list(rec[0x1A:0x1E]),
            "flags": {"finished": bool(flags & 1), "extra_route": bool(flags & 2),
                      "extra_earned": bool(flags & 4), "reserved_bits": flags & 0xF8},
            "area_raw": area,
            "area": None if area == 0xFF else area,
            "map_set": None if area == 0xFF else area // 5,
            "level": rec[0x20] + 1,
            "check": f"0x{rec[0x21]:02x}",
            "check_expected": f"0x{checksum(rec[:0x21]):02x}",
        })
    out["blocks"]["records_all_ok"] = all_rec_ok

    # stray nonzero bytes outside the defined blocks?
    used = set(range(0x100, 0x104)) | set(range(0x180, 0x19E))
    for n in range(21):
        used.update(range(0x200 + n * 0x22, 0x200 + (n + 1) * 0x22))
    stray = [i for i in range(min(len(data), 0x2000)) if data[i] and i not in used]
    out["stray_nonzero_bytes"] = [f"0x{i:x}" for i in stray[:16]]
    out["stray_count"] = len(stray)

    out["checksum_ok"] = bool(opt_ok and adv_ok and all_rec_ok)
    out["valid"] = bool(out["checksum_ok"] and not stray)
    return out


def fix_image(data: bytes) -> bytes:
    if len(data) < 0x4CA:
        raise ValueError(f"file too short ({len(data)} bytes)")
    d = bytearray(data)
    d[0x103] = checksum(d[0x100:0x103])
    d[0x19D] = checksum(d[0x180:0x19D])
    for n in range(21):
        o = 0x200 + n * 0x22
        d[o + 0x21] = checksum(d[o:o + 0x21])
    return bytes(d)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = open(argv[2], "rb").read()
        open(argv[3], "wb").write(fix_image(data))
        print(f"checksums fixed: {argv[2]} -> {argv[3]}")
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return 0 if files else 1
    results = []
    for f in files:
        try:
            results.append(parse_image(open(f, "rb").read(), f))
        except (OSError, ValueError) as e:
            results.append({"file": f, "error": str(e), "valid": False,
                            "checksum_ok": False})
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
