#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Hanafuda Shiyouyo, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Hanafuda Shiyouyo save images (cart SRAM 32 KiB).

Usage: python3 parse_save.py <save file> [more files] [--fix <in> <out>]
Decodes raw saves to pretty JSON. Every field from save.h with decoded values,
plus "checksum_ok" per protected block and overall "valid".
"""
import json
import struct
import sys

SRAM_SIZE = 0x8000
A_OFF, A_LEN = 0x4150, 0x139
B_OFF, B_LEN = 0x4289, 0x160
CHK_A, CHK_B = 0x43EA, 0x43EB
SIG = b"ALREADYSAVED\x00"

LEN_NAMES = {0: "半どん (6 months)", 1: "12回戦 (12 months)", 2: "無制限 (endless)"}
MOON_NAMES = {0: "3文", 1: "5文", 2: "なし"}
OYA_NAMES = {0: "あり", 1: "なし"}


def checksum(block: bytes) -> int:
    return sum(b ^ (i & 0xFF) for i, b in enumerate(block)) & 0xFF


def cards(raw: bytes):
    """Card-id list: None for empty (0xff) slots."""
    return [b if b != 0xFF else None for b in raw]


def decode_a(blk: bytes) -> dict:
    (y,) = struct.unpack_from("<H", blk, 0x104)
    return {
        "signature": blk[0:13].decode("ascii", "replace"),
        "match_length": {"raw": blk[0x0D], "meaning": LEN_NAMES.get(blk[0x0D], "unknown")},
        "moon_viewing_rule": {"raw": blk[0x0E], "meaning": MOON_NAMES.get(blk[0x0E], "unknown")},
        "dealer_draw_rule": {"raw": blk[0x0F], "meaning": OYA_NAMES.get(blk[0x0F], "unknown")},
        "player_order": list(blk[0x10:0x12]),
        "unused_4162": blk[0x12],
        "character_ids": {"p1": blk[0x13], "cpu": blk[0x14]},
        "unused_4165": blk[0x15],
        "rng_seed": struct.unpack_from("<I", blk, 0x16)[0],
        "hands": {"p1": cards(blk[0x1A:0x22]), "cpu": cards(blk[0x22:0x2A])},
        "unused_417a": blk[0x2A],
        "round_flag": blk[0x2B],
        "captured": {"p1": cards(blk[0x2C:0x5C]), "cpu": cards(blk[0x5C:0x8C])},
        "month_scores_p1": list(struct.unpack_from("<12h", blk, 0x8C)),
        "month_scores_cpu": list(struct.unpack_from("<12h", blk, 0xA4)),
        "total_p1": struct.unpack_from("<H", blk, 0xBC)[0],
        "total_cpu": struct.unpack_from("<H", blk, 0xBE)[0],
        "draw_index": blk[0xC0],
        "table": cards(blk[0xC1:0xD1]),
        "draw_pile": cards(blk[0xD1:0x101]),
        "dealer": {"raw": blk[0x101], "meaning": "player" if blk[0x101] == 0 else "cpu" if blk[0x101] == 1 else "unknown"},
        "last_winner": {"raw": blk[0x102], "meaning": "player" if blk[0x102] == 0 else "cpu" if blk[0x102] == 1 else "unknown"},
        "months_finished": blk[0x103],
        "year": y,
        "card_marks": list(blk[0x106:0x136]),
        "round_pair": list(blk[0x136:0x138]),
        "end_flag": blk[0x138],
    }


def decode_b(blk: bytes) -> dict:
    return {
        "signature": blk[0:13].decode("ascii", "replace"),
        "match_length": {"raw": blk[0x0D], "meaning": LEN_NAMES.get(blk[0x0D], "unknown")},
        "rule1": blk[0x0E],
        "rule2": blk[0x0F],
        "player_order": list(blk[0x10:0x13]),
        "character_ids": list(blk[0x13:0x16]),
        "rng_seed": struct.unpack_from("<I", blk, 0x16)[0],
        "table": cards(blk[0x1A:0x28]),
        "draw_pile": cards(blk[0x28:0x58]),
        "round_flags": list(blk[0x58:0x5B]),
        "hands": [cards(blk[0x5B + i * 7:0x5B + (i + 1) * 7]) for i in range(3)],
        "captured": [cards(blk[0x70 + i * 48:0x70 + (i + 1) * 48]) for i in range(3)],
        "reserved_scores": list(blk[0x100:0x148]),
        "totals": list(struct.unpack_from("<3h", blk, 0x148)),
        "dealer": blk[0x14E],
        "turn": blk[0x14F],
        "winner_copy": blk[0x150],
        "months_finished": blk[0x151],
        "draw_index": blk[0x152],
        "round_flag": blk[0x153],
        "yaku_flags": list(struct.unpack_from("<3H", blk, 0x154)),
        "pending_flags": list(struct.unpack_from("<3H", blk, 0x15A)),
    }


def decode_sram(data: bytes, name: str) -> dict:
    a = data[A_OFF:A_OFF + A_LEN]
    b = data[B_OFF:B_OFF + B_LEN]
    a_sig = a[:13] == SIG
    b_sig = b[:13] == SIG
    a_chk = checksum(a) == data[CHK_A]
    b_chk = checksum(b) == data[CHK_B]
    a_valid = a_sig and a_chk
    b_valid = b_sig and b_chk
    return {
        "file": name,
        "medium": "cart SRAM",
        "size": len(data),
        "koikoi": {"present": a_sig, "checksum_ok": a_chk, "valid": a_valid,
                   "stored_checksum": data[CHK_A], "computed_checksum": checksum(a),
                   **decode_a(a)},
        "hanaawase": {"present": b_sig, "checksum_ok": b_chk, "valid": b_valid,
                      "stored_checksum": data[CHK_B], "computed_checksum": checksum(b),
                      **decode_b(b)},
        "unused_43e9": data[0x43E9],
        "valid": bool(a_valid or b_valid),
    }


def decode_file(path: str) -> dict:
    with open(path, "rb") as f:
        data = f.read()
    if len(data) == SRAM_SIZE:
        return decode_sram(data, path)
    if len(data) == 128:
        return {"file": path, "medium": "internal EEPROM", "size": 128,
                "note": "not used by this game", "valid": False}
    return {"file": path, "error": f"unexpected size {len(data)} (want 32768 or 128)",
            "valid": False}


def fix_checksums(data: bytearray) -> bytearray:
    data[CHK_A] = checksum(bytes(data[A_OFF:A_OFF + A_LEN]))
    data[CHK_B] = checksum(bytes(data[B_OFF:B_OFF + B_LEN]))
    return data


def main(argv):
    if len(argv) >= 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = bytearray(f.read())
        if len(data) != SRAM_SIZE:
            sys.exit(f"--fix needs a 32768-byte SRAM image, got {len(data)}")
        fix_checksums(data)
        with open(argv[3], "wb") as f:
            f.write(data)
        print(f"fixed checksums: {argv[2]} -> {argv[3]}")
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a in ("-h", "--help") for a in argv):
        sys.exit("usage: python3 parse_save.py <save file> [more files]  |  --fix <in> <out>")
    out = [decode_file(p) for p in paths]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2, ensure_ascii=False))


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
