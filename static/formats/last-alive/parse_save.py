#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Last Alive, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Last Alive cartridge EEPROM image (2048 bytes) as JSON.

Usage: python3 parse_save.py <save file> [more files] [--fix <in> <out>]
--fix rewrites every group checksum of an edited image.
"""
import json
import struct
import sys

MAGIC1, MAGIC2 = 0xDCA5, 0x97FC
COPY_SIZE, GROUPS, GSIZE = 512, 32, 16
SPEED = {0: "fastest", 1: "fast", 2: "normal", 3: "slow"}
HINT = {0: "ON", 1: "OFF"}


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def group_ok(d, base, g):
    off = base + g * GSIZE
    return (sum(struct.unpack_from("<7H", d, off)) & 0xFFFF) == u16(d, off + 14)


def decode_copy(d, base):
    ck = [group_ok(d, base, g) for g in range(GROUPS)]
    log_len = u16(d, base + 0x12C)
    span = [d[base + 0x60 + i] for i in range(min(log_len, 0xCC))
            if (0x60 + i) % GSIZE < 0x0E]  # length counts skipped slots too
    words = [u16(d, base + o) for o in range(0x130, 0x178, 2)
             if o % GSIZE < 0x0E]  # 32 data words, checksum slots skipped
    overlays = [{"pic": hex(words[e * 4]), "x": words[e * 4 + 1],
                 "y": words[e * 4 + 2], "flags": hex(words[e * 4 + 3])}
                for e in range(8)]
    return {
        "magic": [hex(u16(d, base)), hex(u16(d, base + 2))],
        "magic_ok": u16(d, base) == MAGIC1 and u16(d, base + 2) == MAGIC2,
        "bookmark": d[base + 0x04],
        "chapter": u16(d, base + 0x05),
        "scene": u16(d, base + 0x07),
        "text_speed": {"value": d[base + 0x09],
                       "label": SPEED.get(d[base + 0x09], "unknown")},
        "hint": {"value": d[base + 0x0A], "label": HINT.get(d[base + 0x0A], "?")},
        "bg_pic": hex(u16(d, base + 0x10)),
        "layer_pic": hex(u16(d, base + 0x12)),
        "layer_param": hex(u16(d, base + 0x14)),
        "char_pics": [{"pic": hex(u16(d, base + o)), "pos": hex(u16(d, base + o + 2))}
                      for o in (0x16, 0x1A)],
        "story_vars_0_6": [u16(d, base + 0x20 + 2 * i) for i in range(7)],
        "story_vars_7_13": [u16(d, base + 0x30 + 2 * i) for i in range(7)],
        "story_vars_14_15": [u16(d, base + 0x40 + 2 * i) for i in range(2)],
        "route_marks_16_20": [u16(d, base + 0x44 + 2 * i) for i in range(5)],
        "screen_effect": hex(u16(d, base + 0x50)),
        "display_speed": d[base + 0x52],
        "bookmark_written": d[base + 0x53],
        "overlay_count": u16(d, base + 0x54),
        "scene_log": span,
        "scene_log_len": log_len,
        "overlays": overlays,
        "checksum_ok": all(ck),
        "checksum_groups_ok": sum(ck),
        "checksum_bad_groups": [g for g, v in enumerate(ck) if not v],
    }


def decode(data):
    if len(data) < 1024:
        raise ValueError(f"image too small: {len(data)} bytes")
    main, backup = decode_copy(data, 0), decode_copy(data, 0x200)
    valid = main["magic_ok"] and main["checksum_ok"]
    return {
        "size": len(data),
        "copies_identical": data[:512] == data[512:1024],
        "unused_zero": all(b == 0 for b in data[0x400:]) if len(data) >= 0x400 else None,
        "main": main, "backup": backup,
        "checksum_ok": main["checksum_ok"] and backup["checksum_ok"],
        "valid": valid,
    }


def fix(data):
    d = bytearray(data)
    for base in (0, 0x200):
        for g in range(GROUPS):
            off = base + g * GSIZE
            struct.pack_into("<H", d, off + 14,
                             sum(struct.unpack_from("<7H", d, off)) & 0xFFFF)
    return bytes(d)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        open(argv[3], "wb").write(fix(open(argv[2], "rb").read()))
        print(f"checksums fixed: {argv[2]} -> {argv[3]}")
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files:
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    out = {f: decode(open(f, "rb").read()) for f in files}
    print(json.dumps(out if len(files) > 1 else out[files[0]], indent=2))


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
