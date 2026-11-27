#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kinnikuman Nisei: Dream Tag Match, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for Kinnikuman II-Sei - Dream Tag Match cart EEPROM saves.

Usage: python3 parse_save.py <save file> [more files] | --fix <in> <out>
"""
import json
import struct
import sys

SIGNATURE = b"KINNIKUMAN TAG VERSION 000000001"
SIZE = 128

UNLOCK_BITS = [
    (0x80, "story_clear"),
    (0x40, "tag_clear_w0"),
    (0x20, "tag_clear_w1"),
    (0x10, "tag_clear_w2"),
    (0x08, "tag_clear_w3"),
    (0x04, "tag_clear_w4"),
    (0x02, "tag_clear_w5"),
    (0x01, "tag_clear_w6_or_10_link_wins"),
]


def decode(data: bytes, name: str) -> dict:
    if len(data) != SIZE:
        return {"file": name, "valid": False, "error": f"size {len(data)} != {SIZE}"}
    sig = data[0x04:0x24]
    words = struct.unpack("<19H", data[0x24:0x24 + 38])
    stored = struct.unpack("<H", data[0x4A:0x4C])[0]
    csum = sum(words) & 0xFFFF
    checksum_ok = csum == stored
    sig_ok = sig == SIGNATURE
    unlocks = data[0x24]
    options = data[0x26]
    cont = data[0x44]
    return {
        "file": name,
        "valid": bool(sig_ok and checksum_ok),
        "signature_ok": bool(sig_ok),
        "signature": sig.decode("ascii", "replace"),
        "checksum_ok": bool(checksum_ok),
        "checksum": {"stored": f"{stored:04x}", "computed": f"{csum:04x}"},
        "unlocks": {
            "raw": f"{unlocks:02x}",
            "flags": [n for bit, n in UNLOCK_BITS if unlocks & bit],
            "high_byte": f"{data[0x25]:02x}",
        },
        "options": {
            "raw": f"{options:02x}",
            "auto_save": "ON" if options & 0x02 else "OFF",
            "bonus_random_mode": "ON" if options & 0x01 else "OFF",
            "high_byte": f"{data[0x27]:02x}",
        },
        "story": {
            "continue_stage": data[0x28],
            "continue_offered": bool(cont & 0x01),
        },
        "tag_match": {
            "next_match": data[0x29],
            "course_length": data[0x2A],
            "variation": data[0x2B],
            "player_team": [data[0x2C], data[0x2D]],
            "foe_team": [data[0x2E], data[0x2F]],
            "beaten_teams": [[data[0x30 + i * 2], data[0x30 + i * 2 + 1]] for i in range(10)],
            "continue_offered": bool(cont & 0x02),
        },
        "continue_flags": {"raw": f"{cont:02x}", "high_byte": f"{data[0x45]:02x}"},
        "link_record": {"wins": words[17], "losses": words[18]},
        "unused": {
            "head": data[0x00:0x04].hex(),
            "tail": data[0x4C:0x80].hex(),
        },
    }


def fix(data: bytes) -> bytes:
    if len(data) != SIZE:
        raise ValueError(f"size {len(data)} != {SIZE}")
    words = struct.unpack("<19H", data[0x24:0x24 + 38])
    out = bytearray(data)
    struct.pack_into("<H", out, 0x4A, sum(words) & 0xFFFF)
    return bytes(out)


def main(argv: list) -> int:
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = f.read()
        with open(argv[3], "wb") as f:
            f.write(fix(data))
        print(json.dumps(decode(fix(data), argv[3]), indent=2))
        return 0
    if len(argv) < 2 or argv[1] in ("-h", "--help"):
        print(__doc__.strip())
        return 0 if len(argv) == 2 and argv[1] in ("-h", "--help") else 1
    results = []
    for path in argv[1:]:
        with open(path, "rb") as f:
            results.append(decode(f.read(), path))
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
