#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Flash Koibito-kun, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Flash Koibito-kun WonderSwan cart-EEPROM save images to JSON.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>   # rewrite checksum(s) of an image

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIZE = 2048
NWORDS = SIZE // 2
CHAR_NAMES = {0: "none (new game)", 1: "boy", 2: "girl"}


def bcd_to_int(raw: bytes):
    """Packed BCD (little-endian bytes) -> int, or None if any nibble > 9."""
    digits = []
    for b in raw:
        lo, hi = b & 0x0F, (b >> 4) & 0x0F
        if lo > 9 or hi > 9:
            return None
        digits.append(f"{hi}{lo}")
    return int("".join(reversed(digits)))


def decode_record(buf: bytes, off: int):
    time_lo, time_hi, score_lo, score_hi = struct.unpack_from("<HHHH", buf, off)
    frames = (time_hi << 16) | time_lo
    score_bytes = bytes((score_lo & 0xFF, score_lo >> 8, score_hi & 0xFF,
                         score_hi >> 8))
    score = bcd_to_int(score_bytes)
    return {
        "offset": f"{off:04x}",
        "time_frames": frames,
        "time_seconds": round(frames / 75.0, 2),  # WS ~75 Hz frame tick
        "score_raw": f"{score_hi:04x}{score_lo:04x}",
        "score": score,
        "score_bcd_valid": score is not None,
    }


def decode_best(buf: bytes, off: int):
    out = []
    for i in range(16):
        v = buf[off + i]
        out.append({"stage": i, "rank": v, "cleared": v != 0,
                    "perfect": v == 3})
    return out


def decode_mask(v: int):
    return {"raw": f"{v:04x}", "value": v,
            "stages_reached": [i for i in range(16) if v & (1 << i)]}


def parse_image(data: bytes, name: str):
    if len(data) < 0x202:
        raise ValueError(f"{name}: too short ({len(data)} bytes)")
    data = bytes(data[:SIZE]) if len(data) >= SIZE else data
    words = struct.unpack("<%dH" % (len(data) // 2), data)
    calc = sum(words[0:256]) & 0xFFFF
    stored = words[256]
    checksum_ok = (calc == stored)
    char = words[0x34 // 2]

    best_boy = decode_best(data, 0x0000)
    best_girl = decode_best(data, 0x0010)
    return {
        "file": name,
        "size": len(data),
        "character": {"raw": char,
                      "name": CHAR_NAMES.get(char, "unknown (%d)" % char)},
        "reached_boy": decode_mask(words[0x30 // 2]),
        "reached_girl": decode_mask(words[0x32 // 2]),
        "best_boy": best_boy,
        "best_girl": best_girl,
        "extra_boy": {"raw": f"{words[0x36 // 2]:04x}",
                      "value": words[0x36 // 2],
                      "all_perfect_flag_bit1": bool(words[0x36 // 2] & 2)},
        "extra_girl": {"raw": f"{words[0x38 // 2]:04x}",
                       "value": words[0x38 // 2],
                       "all_perfect_flag_bit1": bool(words[0x38 // 2] & 2)},
        "demo_no": {"raw": f"{words[0x3A // 2]:04x}",
                    "value": words[0x3A // 2]},
        "records_boy": [decode_record(data, 0x40 + i * 8) for i in range(27)],
        "records_girl": [decode_record(data, 0x118 + i * 8) for i in range(27)],
        "rng_seed_word_0074": {
            "raw": f"{words[0x74 // 2]:04x}",
            "seed_byte_used": f"{data[0x74]:02x}",
            "note": ("low byte of boy stage-6 score word, doubled into "
                     "both seed bytes at boot")},
        "checksum_stored": f"{stored:04x}",
        "checksum_computed": f"{calc:04x}",
        "checksum_ok": checksum_ok,
        "valid": checksum_ok,
    }


def fix_image(data: bytes) -> bytes:
    if len(data) < 0x202:
        raise ValueError(f"too short ({len(data)} bytes)")
    buf = bytearray(data[:SIZE] if len(data) >= SIZE else data)
    words = struct.unpack("<%dH" % (len(buf) // 2), bytes(buf))
    calc = sum(words[0:256]) & 0xFFFF
    struct.pack_into("<H", buf, 0x200, calc)
    return bytes(buf)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            out = fix_image(f.read())
        with open(argv[3], "wb") as f:
            f.write(out)
        print(f"wrote {argv[3]} ({len(out)} bytes, checksum fixed)")
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        print(__doc__.strip())
        return 2
    results = []
    for path in files:
        with open(path, "rb") as f:
            results.append(parse_image(f.read(), path))
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2,
                     ensure_ascii=False))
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
