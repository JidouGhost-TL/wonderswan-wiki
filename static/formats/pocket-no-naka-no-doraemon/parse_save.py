#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Pocket no Naka no Doraemon, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Pocket no Naka no Doraemon - cartridge EEPROM save parser.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw 2 KB .eeprom image(s) to JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s) of an edited image

Layout: two 0x2C0-byte copies of RAM 0x0ce6-0x0fa5 (copy A at 0x000, copy B at
0x400). Each copy: magic 01 02 03 04 at +0x00, 16-bit word sum at +0x04
(computed with the checksum word counted as zero). See save.h.
Stdlib only, Python 3.11+.
"""
import json
import struct
import sys

COPY_SIZE = 0x2C0
MAGIC = bytes([1, 2, 3, 4])
BASES = (("A", 0x000), ("B", 0x400))


def checksum_of(copy: bytes) -> int:
    s = 0
    for i in range(0, COPY_SIZE, 2):
        w = copy[i] | (copy[i + 1] << 8)
        if i == 4:
            w = 0
        s = (s + w) & 0xFFFF
    return s


def u16(b: bytes, off: int) -> int:
    return struct.unpack_from("<H", b, off)[0]


def game_text(raw: bytes) -> dict:
    """Game character codes (encoding unknown): split at first 0xFF."""
    try:
        end = raw.index(0xFF)
        text = raw[:end]
        terminated = True
    except ValueError:
        text = raw
        terminated = False
    return {"codes": list(text), "hex": text.hex(),
            "terminated": terminated, "raw_hex": bytes(raw).hex()}


def decode_copy(copy: bytes) -> dict:
    magic_ok = bytes(copy[0:4]) == MAGIC
    stored = u16(copy, 4)
    computed = checksum_of(copy)
    checksum_ok = magic_ok and stored == computed
    d = {
        "magic_ok": magic_ok,
        "checksum_stored": "0x%04x" % stored,
        "checksum_computed": "0x%04x" % computed,
        "checksum_ok": checksum_ok,
        "valid": checksum_ok,
        "title_menu_flag": copy[0x06],
        "current_scene": copy[0x07],
        "current_scene_meaning": "none" if copy[0x07] == 0xFF else "scene %d" % copy[0x07],
        "unk_08": "%02x%02x" % (copy[0x08], copy[0x09]),
        "birthday_digits": list(copy[0x0A:0x0E]),
        "birthday": "%d%d/%d%d" % tuple(copy[0x0A:0x0E]),
        "date_text_codes": game_text(bytes(copy[0x0E:0x19])),
        "unk_19": copy[0x19],
        "chapter": copy[0x1A],
        "checkpoint": copy[0x1B],
        "scene_resource": copy[0x1C],
        "scene_resource_ckpt": copy[0x1D],
        "scene_resource_c2": copy[0x1E],
        "unk_1f": bytes(copy[0x1F:0x41]).hex(),
        "saved_mode": [copy[0x41], copy[0x42]],
        "scene_resource_c3": copy[0x43],
        "unk_44": bytes(copy[0x44:0x59]).hex(),
        "return_stack_chapters": list(copy[0x59:0x5C]),
        "return_stack_checkpoints": list(copy[0x5C:0x5F]),
        "script_state": copy[0x5F],
        "script_pos": "0x%04x:0x%04x" % (u16(copy, 0x60), u16(copy, 0x62)),
        "script_callstack": bytes(copy[0x64:0x81]).hex(),
        "script_depth": copy[0x81],
        "unk_82": copy[0x82],
        "unk_83": bytes(copy[0x83:0xA7]).hex(),
        "names": [game_text(bytes(copy[0xA7 + i * 8:0xA7 + i * 8 + 8]))
                 for i in range(32)],
        "unk_1a7": copy[0x1A7],
        "screen_layout": copy[0x1A8],
        "unk_1a9": copy[0x1A9],
        "action_active": copy[0x1AA],
        "action_param": u16(copy, 0x1AB),
        "action_state": u16(copy, 0x1AD),
        "action_sub": copy[0x1AF],
        "unk_1b0": bytes(copy[0x1B0:0x1BB]).hex(),
        "action_timer": copy[0x1BB],
        "unk_1bc": copy[0x1BC],
        "meter_1": u16(copy, 0x1BD),
        "meter_2": u16(copy, 0x1BF),
        "unk_1c1": bytes(copy[0x1C1:0x1C4]).hex(),
        "mood": copy[0x1C4],
        "sprite1": {"shown": copy[0x1C5], "x": u16(copy, 0x1C6),
                    "y": u16(copy, 0x1C8), "extra": copy[0x1CA]},
        "sprite2": {"shown": copy[0x1CB], "x": u16(copy, 0x1CC),
                    "y": u16(copy, 0x1CE), "extra": copy[0x1D0]},
        "chapter_save_count": copy[0x1D1],
        "resume_snap_flag": copy[0x1D2],
        "unk_1d3": bytes(copy[0x1D3:0x1ED]).hex(),
        "unk_1ed": bytes(copy[0x1ED:0x288]).hex(),
        "ckpt_script_pos": "0x%04x:0x%04x" % (u16(copy, 0x288), u16(copy, 0x28A)),
        "scene_transient": bytes(copy[0x28C:0x29A]).hex(),
        "text_buf_1": game_text(bytes(copy[0x29A:0x2A4])),
        "text_buf_2": game_text(bytes(copy[0x2A4:0x2AE])),
        "unk_2ae": bytes(copy[0x2AE:0x2B2]).hex(),
        "pend_jump_flag": copy[0x2B2],
        "pend_jump_pos": "0x%04x:0x%04x" % (u16(copy, 0x2B3), u16(copy, 0x2B5)),
        "unk_2b7": bytes(copy[0x2B7:0x2C0]).hex(),
    }
    return d


def decode_file(path: str) -> dict:
    with open(path, "rb") as f:
        data = f.read()
    out = {"file": path, "size": len(data), "copies": {}}
    if len(data) < 0x800:
        out["error"] = "expected 2048-byte cart EEPROM image, got %d bytes" % len(data)
        out["valid"] = False
        return out
    for name, base in BASES:
        out["copies"][name] = decode_copy(data[base:base + COPY_SIZE])
    out["unused_a_zero"] = not any(data[0x2C0:0x400])
    out["unused_b_zero"] = not any(data[0x6C0:0x800])
    out["valid"] = any(c["valid"] for c in out["copies"].values())
    return out


def fix_file(src: str, dst: str) -> dict:
    with open(src, "rb") as f:
        data = bytearray(f.read())
    if len(data) < 0x800:
        raise SystemExit("expected 2048-byte cart EEPROM image, got %d bytes" % len(data))
    fixed = {}
    for name, base in BASES:
        copy = bytes(data[base:base + COPY_SIZE])
        if bytes(copy[0:4]) == MAGIC:
            struct.pack_into("<H", data, base + 4, checksum_of(copy))
            fixed[name] = "0x%04x" % checksum_of(bytes(data[base:base + COPY_SIZE]))
        else:
            fixed[name] = "skipped (no magic)"
    with open(dst, "wb") as f:
        f.write(data)
    return {"in": src, "out": dst, "fixed": fixed}


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        print(json.dumps(fix_file(argv[2], argv[3]), indent=2))
        return
    if len(argv) < 2 or argv[1].startswith("--"):
        sys.stderr.write(__doc__ + "\n")
        raise SystemExit(2)
    results = [decode_file(p) for p in argv[1:]]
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
