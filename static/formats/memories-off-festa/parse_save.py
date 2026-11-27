#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Memories Off Festa, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Decode a Memories Off Festa raw save image (cart SRAM, 32 KiB).

Usage: python3 parse_save.py <save file> [more files] [--fix <in> <out>]

Decodes every field from save.h into pretty-printed JSON, with
"checksum_ok" per protected block and "valid" for the whole image.
--fix rewrites the four checksum headers of an edited image.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SRAM_SIZE = 32768
BLOCKS = [
    # (key, header offset, payload offset, payload length)
    ("story", 0x20, 0x22, 5),
    ("story_backup", 0x80, 0x82, 5),
    ("collection", 0x100, 0x102, 68),
    ("collection_backup", 0x200, 0x202, 68),
]

HEROINE_NAMES = {2: "Ayaka"}  # only heroine identified on-screen so far


def checksums(payload):
    s = sum(payload) & 0xFF
    x = 0
    for b in payload:
        x ^= b
    return s, x


def decode_story(payload):
    chapter, adjust, heroine, flag, result = payload
    return {
        "chapter": chapter,
        "match_adjust": adjust,
        "heroine": heroine,
        "heroine_name": HEROINE_NAMES.get(heroine),
        "story_flag": flag,
        "last_match_result": result,
    }


def decode_collection(payload):
    return {
        "heroine_clear": list(payload[0:8]),
        "yaku_record": list(payload[8:35]),
        "last_heroine": payload[35],
        "last_heroine_name": HEROINE_NAMES.get(payload[35]),
        "album_flags": list(payload[36:68]),
    }


def decode_block(data, hdr, pay, n, decoder):
    payload = bytes(data[pay:pay + n])
    s, x = checksums(payload)
    ok = data[hdr] == s and data[hdr + 1] == x
    out = decoder(payload)
    out["checksum_ok"] = ok
    out["blank"] = all(b == 0 for b in payload)
    out["stored_header"] = [data[hdr], data[hdr + 1]]
    out["computed_header"] = [s, x]
    return out


def parse_sram(data, name):
    if len(data) < SRAM_SIZE:
        raise ValueError(f"{name}: expected {SRAM_SIZE} bytes, got {len(data)}")
    data = bytes(data[:SRAM_SIZE])
    story = decode_block(data, 0x20, 0x22, 5, decode_story)
    story_bak = decode_block(data, 0x80, 0x82, 5, decode_story)
    coll = decode_block(data, 0x100, 0x102, 68, decode_collection)
    coll_bak = decode_block(data, 0x200, 0x202, 68, decode_collection)
    # Consistency: backups should equal mains when both valid.
    warnings = []
    if data[0x22:0x27] != data[0x82:0x87]:
        warnings.append("story main and backup payloads differ")
    if data[0x102:0x146] != data[0x202:0x246]:
        warnings.append("collection main and backup payloads differ")
    # Value-range checks mirror the loader's validity scan (ROM 0x1c827f).
    for i, v in enumerate(coll["heroine_clear"] + coll["yaku_record"]):
        if v > 3:
            warnings.append(f"collection byte {i} value {v} rejected by loader (must be <= 3)")
    for i, v in enumerate(coll["album_flags"]):
        if v > 1:
            warnings.append(f"album flag {i} value {v} rejected by loader (must be 0/1)")
    # Nonzero bytes outside all known areas (headers/payloads/scratch).
    known = set()
    for _, hdr, pay, n in BLOCKS:
        known.update(range(hdr, hdr + 2 + n))
    known.update((0x1102, 0x1103))
    stray = [a for a in range(SRAM_SIZE) if a not in known and data[a] != 0]
    if stray:
        warnings.append(f"{len(stray)} nonzero byte(s) outside known areas, e.g. {[hex(a) for a in stray[:8]]}")
    valid = story["checksum_ok"] and story_bak["checksum_ok"] and coll["checksum_ok"] and coll_bak["checksum_ok"]
    return {
        "file": name,
        "size": len(data),
        "medium": "cart SRAM",
        "story": story,
        "story_backup": story_bak,
        "collection": coll,
        "collection_backup": coll_bak,
        "scratch_hand_check": struct.unpack_from("<H", data, 0x1102)[0],
        "valid": valid,
        "warnings": warnings,
    }


def parse_file(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) == 2048:
        # Internal EEPROM: the game never changes it (owner/console data).
        return {"file": path, "size": 2048, "medium": "internal EEPROM",
                "not_used": True, "valid": True, "warnings": []}
    return parse_sram(data, path)


def fix_checksums(data):
    data = bytearray(data[:SRAM_SIZE])
    for _, hdr, pay, n in BLOCKS:
        s, x = checksums(data[pay:pay + n])
        data[hdr] = s
        data[hdr + 1] = x
    return bytes(data)


def main(argv):
    if len(argv) >= 2 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in> <out>", file=sys.stderr)
            return 2
        with open(argv[2], "rb") as f:
            data = f.read()
        if len(data) < SRAM_SIZE:
            print(f"{argv[2]}: expected {SRAM_SIZE} bytes, got {len(data)}", file=sys.stderr)
            return 1
        with open(argv[3], "wb") as f:
            f.write(fix_checksums(data))
        print(f"checksums rewritten: {argv[2]} -> {argv[3]}")
        return 0
    if len(argv) < 2:
        print(__doc__.strip().splitlines()[0], file=sys.stderr)
        print("usage: parse_save.py <save file> [more files] | --fix <in> <out>", file=sys.stderr)
        return 2
    results = [parse_file(p) for p in argv[1:]]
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
