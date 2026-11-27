#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Another Heaven - Memory of those Days, from the
# JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Another Heaven - Memory of those Days save images.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw EEPROM image(s) to JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s), copy image

A save image is the 2048-byte cartridge EEPROM. See save.h for the layout.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIZE = 2048
SPEEDS = {0: "fast", 1: "normal", 2: "slow"}


def words16(buf, off, n):
    return list(struct.unpack_from("<%dH" % n, buf, off))


def checksum_ok(buf, off):
    """check word (+2) == sum of the 16 words with itself counted as 0."""
    w = words16(buf, off, 16)
    return ((sum(w) - w[1]) & 0xFFFF) == w[1]


def fix_record(buf, off):
    w = words16(buf, off, 16)
    s = (sum(w) - w[1]) & 0xFFFF
    struct.pack_into("<H", buf, off + 2, s)


def cstr(raw):
    return raw.split(b"\x00")[0].decode("ascii", errors="replace")


def bit_list(raw, base=0):
    out = []
    for i, b in enumerate(raw):
        for bit in range(8):
            if b & (1 << bit):
                out.append(base + i * 8 + bit)
    return out


def decode_sys(buf):
    w = words16(buf, 0x04, 16)
    magic = bytes(buf[0x04:0x06]).decode("ascii", errors="replace")
    marks = struct.unpack_from("<I", buf, 0x08)[0]
    return {
        "magic": magic,
        "checksum_stored": "0x%04x" % w[1],
        "checksum_ok": checksum_ok(buf, 0x04),
        "story_marks": ["mark%d" % (n + 1) for n in range(32) if marks & (1 << n)],
        "story_marks_raw": "0x%08x" % marks,
        "play_minutes": w[4],
        "play_time": "%02d:%02d" % (w[4] // 60, w[4] % 60),
        "play_frames": w[5],
        "menu_choice_a": buf[0x010],
        "menu_choice_b": buf[0x011],
        "dial_code": cstr(bytes(buf[0x012:0x021])),
        "dial_code_raw": bytes(buf[0x012:0x021]).hex(),
        "reserved_0x021": bytes(buf[0x021:0x024]).hex(),
    }


def decode_slot(buf, idx):
    off = 0x200 * (idx + 1)
    magic = bytes(buf[off:off + 2])
    present = magic == b"AH" and checksum_ok(buf, off)
    w = words16(buf, off, 16)
    speed = buf[off + 0x14]
    marks = struct.unpack_from("<I", buf, off + 0x1B)[0]
    return {
        "present": present,
        "magic": magic.decode("ascii", errors="replace"),
        "checksum_stored": "0x%04x" % w[1],
        "checksum_ok": checksum_ok(buf, off),
        "minutes": w[2],
        "play_time": "%02d:%02d" % (w[2] // 60, w[2] % 60),
        "story_file": w[3],
        "scene": w[4],
        "script_pos": "0x%04x" % w[5],
        "resume_pos": "0x%04x" % w[6],
        "background": buf[off + 0x0E],
        "pad_0x0f": buf[off + 0x0F],
        "portrait": buf[off + 0x10],
        "portrait_present": buf[off + 0x10] != 0xFF,
        "picture2": buf[off + 0x11],
        "picture2_pos": [buf[off + 0x12], buf[off + 0x13]],
        "text_speed": speed,
        "text_speed_name": SPEEDS.get(speed, "unknown(%d)" % speed),
        "music": buf[off + 0x15],
        "extra_flag": buf[off + 0x16],
        "palette_toggle": buf[off + 0x17],
        "window_mode": buf[off + 0x18],
        "window_pos": [buf[off + 0x19], buf[off + 0x1A]],
        "slot_marks": ["mark%d" % (n + 1) for n in range(32) if marks & (1 << n)],
        "slot_marks_raw": "0x%08x" % marks,
        "pad_0x1f": buf[off + 0x1F],
    }


def decode(buf, name):
    if len(buf) != SIZE:
        return {"file": name, "valid": False,
                "error": "size %d, want %d" % (len(buf), SIZE)}
    init = struct.unpack_from("<H", buf, 0)[0]
    seen_files = bytes(buf[0x060:0x080])
    sys = decode_sys(buf)
    slots = [decode_slot(buf, i) for i in range(3)]
    scenes = {}
    for f in range(96):
        raw = bytes(buf[0x080 + f * 4:0x080 + f * 4 + 4])
        if raw != b"\x00\x00\x00\x00":
            lo = struct.unpack("<H", raw[0:2])[0]
            hi = struct.unpack("<H", raw[2:4])[0]
            scenes[str(f)] = [n for n in range(16) if lo & (1 << n)]
            if hi:
                scenes[str(f)].append("second_word_bits=0x%04x" % hi)
    sys_valid = bytes(buf[0x04:0x06]) == b"SY" and sys["checksum_ok"]
    return {
        "file": name,
        "valid": init == 0x1234 and sys_valid,
        "init_mark": "0x%04x" % init,
        "formatted": init == 0x1234,
        "sys": sys,
        "sys_valid": sys_valid,
        "seen_story_files": bit_list(seen_files),
        "seen_scenes": scenes,
        "slots": slots,
        "checksum_ok": sys["checksum_ok"] and all(
            s["checksum_ok"] for s in slots if s["magic"] == "AH"),
    }


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        src = open(argv[2], "rb").read()
        if len(src) != SIZE:
            sys.exit("want %d bytes, got %d" % (SIZE, len(src)))
        buf = bytearray(src)
        fix_record(buf, 0x04)
        for i in range(3):
            fix_record(buf, 0x200 * (i + 1))
        open(argv[3], "wb").write(bytes(buf))
        print("wrote %s (checksums fixed)" % argv[3])
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        sys.exit(__doc__.strip().splitlines()[0]
                 + "\nuse: parse_save.py <save> [more] | --fix <in> <out>")
    out = [decode(open(f, "rb").read(), f) for f in argv[1:]]
    print(json.dumps(out[0] if len(out) == 1 else out,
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
