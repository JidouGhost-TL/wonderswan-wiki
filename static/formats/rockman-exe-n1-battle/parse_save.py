#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Rockman EXE N1 Battle (WonderSwan, Japan Rev 1), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for Rockman EXE N1 Battle (WonderSwan) cartridge SRAM saves.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

Decodes the 32KB SRAM image: two save blocks (game save, system data),
each stored as two copies (A/B) with a 12-byte header ("INTI", 16-bit
payload-byte sum, length, flags). Prints pretty JSON per input file.

Standard library only, Python 3.11+.
"""

import json
import struct
import sys

SRAM_SIZE = 0x8000
HEADER_LEN = 12
SIGNATURE = b"INTI"

# (name, copy A offset, copy B offset, expected block number, expected length)
BLOCKS = (
    ("game_save", 0x2000, 0x1000, 0, 0x0466),
    ("system_data", 0x5800, 0x4800, 1, 0x0EF0),
)

# Chip ids seen on the folder screen of the verified natural save.
CHIP_NAMES = {
    0x01: "Cannon",
    0x04: "Shotgun",
    0x10: "Mini bomb",
    0x17: "Sword",
    0x77: "Recovery-50",
}


def u16le(b, off):
    return struct.unpack_from("<H", b, off)[0]


def parse_header(img, off):
    hdr = img[off:off + HEADER_LEN]
    return {
        "signature": hdr[0:4].decode("ascii", "replace"),
        "checksum_stored": u16le(hdr, 4),
        "length": u16le(hdr, 6),
        "format1": hdr[8],
        "format2": hdr[9],
        "block_number": hdr[10],
        "valid_flag": hdr[11],
    }


def check_copy(img, off, block_no, exp_len):
    """Validate one copy the way the game's check routine does."""
    h = parse_header(img, off)
    ok_sig = img[off:off + 4] == SIGNATURE
    ok_len = h["length"] == exp_len
    ok_f1 = h["format1"] == 1
    ok_vf = h["valid_flag"] == 1
    ok_blk = h["block_number"] == block_no
    payload = img[off + HEADER_LEN:off + HEADER_LEN + h["length"]]
    computed = sum(payload) & 0xFFFF if ok_sig else None
    ok_sum = ok_sig and computed == h["checksum_stored"]
    return h, payload, bool(ok_sig and ok_len and ok_f1 and ok_vf and ok_blk and ok_sum), computed


def parse_game_payload(p):
    assert len(p) == 0x466
    folder = [
        {"chip_id": p[0x0E + i * 2],
         "chip_name": CHIP_NAMES.get(p[0x0E + i * 2]),
         "deck_slot": None if p[0x0E + i * 2 + 1] == 0xFF else p[0x0E + i * 2 + 1]}
        for i in range(30)
    ]
    collection = [
        {"chip_id": i, "seen": bool(p[0x4E + i] & 0x80), "count": p[0x4E + i] & 0x7F}
        for i in range(249)
    ]
    return {
        "navi_value": p[0x00],
        "navi_id": p[0x01],
        "deck_slots": [None if b == 0xFF else b for b in p[0x02:0x0E]],
        "folder": folder,
        "folder_chips": [e for e in folder if e["deck_slot"] is not None or e["chip_id"] != 0],
        "folder_bytes": list(p[0x4A:0x4C]),
        "unk_2058": p[0x4C],
        "unk_2059": p[0x4D],
        "collection": collection,
        "collection_seen": [c["chip_id"] for c in collection if c["seen"]],
        "pack_list": list(p[0x147:0x147 + 249]),
        "pack_counts": list(p[0x240:0x240 + 249]),
        "unk_2345": list(p[0x339:0x347]),
        "navi_record_a": [u16le(p, 0x347 + i * 2) for i in range(4)],
        "record_a_end": u16le(p, 0x34F),
        "unk_235d": p[0x351],
        "unk_235e": p[0x352],
        "unk_235f": list(p[0x353:0x3A1]),
        "list1": list(p[0x3A1:0x3A7]),
        "list2": list(p[0x3A7:0x3AD]),
        "navi_record_b": [u16le(p, 0x3AD + i * 2) for i in range(5)],
        "unk_23c3": list(p[0x3B7:0x426]),
        "maxmin_pair": list(p[0x426:0x428]),
        "counter_99": p[0x428],
        "unk_2435": p[0x429],
        "counters_999": [u16le(p, 0x42A + i * 2) for i in range(2)],
        "unk_243a": list(p[0x42E:0x432]),
        "counters_99a": list(p[0x432:0x436]),
        "counters_99b": list(p[0x436:0x43A]),
        "counters_999x8": [u16le(p, 0x43A + i * 2) for i in range(8)],
        "totals_9999": [u16le(p, 0x44A + i * 2) for i in range(4)],
        "money_raw": u16le(p, 0x452),
        "money_zenny": u16le(p, 0x452) * 100,
        "unk_2460": u16le(p, 0x454),
        "unk_2462": list(p[0x456:0x45E]),
        "playtime_ticks": u16le(p, 0x45E),
        "playtime_minutes": u16le(p, 0x460),
        "message_seen": p[0x462],
        "unk_246f": list(p[0x463:0x466]),
    }


def parse_system_payload(p):
    assert len(p) == 0xEF0
    used = p[0x100]
    return {
        "records_in_use": list(p[0x000:0x080]),
        "records_in_use_active": list(p[0x000:0x000 + used]),
        "record_pool": list(p[0x080:0x100]),
        "records_used": used,
        "pool_size": p[0x101],
        "records": [list(p[0x102 + i * 26:0x102 + (i + 1) * 26]) for i in range(128)],
        "tail": list(p[0xD02:0xEF0]),
    }


def parse_image(img, name):
    if len(img) < SRAM_SIZE:
        return {"file": name, "valid": False, "error": f"short image: {len(img)} bytes"}
    out = {"file": name, "blocks": {}, "valid": False}
    for bname, off_a, off_b, block_no, exp_len in BLOCKS:
        ha, pa, oka, ca = check_copy(img, off_a, block_no, exp_len)
        hb, pb, okb, cb = check_copy(img, off_b, block_no, exp_len)
        copies_equal = img[off_a:off_a + HEADER_LEN + exp_len] == img[off_b:off_b + HEADER_LEN + exp_len]
        b = {
            "copy_a": {"offset": f"{off_a:04x}", "header": ha, "checksum_computed": ca,
                       "checksum_ok": bool(oka)},
            "copy_b": {"offset": f"{off_b:04x}", "header": hb, "checksum_computed": cb,
                       "checksum_ok": bool(okb)},
            "checksum_ok": bool(oka or okb),
            "copies_equal": copies_equal,
            "present": bool(oka or okb),
        }
        good = pa if oka else (pb if okb else None)
        if good is not None and len(good) == exp_len:
            try:
                b["data"] = parse_game_payload(good) if bname == "game_save" else parse_system_payload(good)
            except AssertionError:
                b["data"] = None
        else:
            b["data"] = None
        out["blocks"][bname] = b
    out["valid"] = out["blocks"]["game_save"]["present"]
    return out


def fix_image(img):
    """Rewrite checksums of every INTI-signed block copy in place."""
    img = bytearray(img)
    fixed = []
    for _, off_a, off_b, _, _ in BLOCKS:
        for off in (off_a, off_b):
            if img[off:off + 4] != SIGNATURE:
                continue
            ln = u16le(img, off + 6)
            s = sum(img[off + HEADER_LEN:off + HEADER_LEN + ln]) & 0xFFFF
            struct.pack_into("<H", img, off + 4, s)
            fixed.append(f"{off:04x}")
    return bytes(img), fixed


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        img = open(argv[2], "rb").read()
        out, fixed = fix_image(img)
        open(argv[3], "wb").write(out)
        print(json.dumps({"input": argv[2], "output": argv[3], "fixed_copies": fixed}, indent=2))
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return 0 if files else 1
    results = [parse_image(open(f, "rb").read(), f) for f in files]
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
