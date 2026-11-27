#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Chaos Gear - Michibikareshi Mono (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Chaos Gear - Michibikareshi Mono (WonderSwan): cartridge-SRAM save parser.

Usage:
  python3 parse_save.py <save.sram> [more.sram ...]
  python3 parse_save.py --fix <in.sram> <out.sram>

Decodes the 32 KiB SRAM image into JSON. The save occupies 0x0000-0x2FFF
(one slot); 0x3000+ is the live work area and is not decoded.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

MAGIC = b"CHAOS GEAR V1.00"
SIZE = 32768
CKSUM_OFF = 0x2FFE
CKSUM_END = 0x2FFC  # words summed over [0x0000, 0x2FFC)


def compute_checksum(data: bytes) -> int:
    """16-bit LE word sum over 0x0000-0x2FFB, then ROR by (sum & 0xFF) bits."""
    s = 0
    for off in range(0, CKSUM_END, 2):
        s = (s + struct.unpack_from("<H", data, off)[0]) & 0xFFFF
    r = (s & 0xFF) % 16
    if r:
        s = ((s >> r) | (s << (16 - r))) & 0xFFFF
    return s


def u8(data: bytes, off: int) -> int:
    return data[off]


def u16(data: bytes, off: int) -> int:
    return struct.unpack_from("<H", data, off)[0]


def pos_slot(data: bytes, off: int) -> dict:
    return {
        "present": u8(data, off),
        "x": u16(data, off + 1),
        "y": u16(data, off + 3),
    }


def member(data: bytes, off: int) -> dict:
    return {
        "present": u8(data, off),
        "unit_id": u16(data, off + 1),
        "hp_max": u16(data, off + 3),
        "hp_cur": u16(data, off + 5),
        "tail": list(data[off + 7:off + 13]),
    }


def army(data: bytes, off: int) -> dict:
    flags = u8(data, off)
    return {
        "flags": flags,
        "flags_side": flags & 0x03,
        "flags_skip_turn": bool(flags & 0x08),
        "x": u16(data, off + 1),
        "y": u16(data, off + 3),
        "byte_05": u8(data, off + 5),
        "word_06": u16(data, off + 6),
        "bytes_08": list(data[off + 8:off + 10]),
        "byte_0a": u8(data, off + 0x0A),
        "byte_0b": u8(data, off + 0x0B),
        "reserved_0c": list(data[off + 0x0C:off + 0x12]),
        "pos0": pos_slot(data, off + 0x12),
        "unknown_17": list(data[off + 0x17:off + 0x1D]),
        "hp0": [u16(data, off + 0x1D), u16(data, off + 0x1F)],
        "unknown_21": list(data[off + 0x21:off + 0x27]),
        "member0": member(data, off + 0x27),
        "pos1": pos_slot(data, off + 0x34),
        "unknown_39": list(data[off + 0x39:off + 0x3F]),
        "hp1": [u16(data, off + 0x3F), u16(data, off + 0x41)],
        "unknown_43": list(data[off + 0x43:off + 0x49]),
        "members1_4": [member(data, off + 0x49 + k * 13) for k in range(4)],
        "pos2": pos_slot(data, off + 0x7D),
        "unknown_82": list(data[off + 0x82:off + 0x88]),
        "hp2": [u16(data, off + 0x88), u16(data, off + 0x8A)],
        "unknown_8c": list(data[off + 0x8C:off + 0x92]),
        "members5_8": [member(data, off + 0x92 + k * 13) for k in range(4)],
        "link_id": u8(data, off + 0xC6),
    }


def entity(data: bytes, off: int) -> dict:
    return {
        "flags": u8(data, off),
        "x": u16(data, off + 1),
        "y": u16(data, off + 3),
        "flags2": u8(data, off + 5),
        "byte_06": u8(data, off + 6),
        "member_count": u8(data, off + 7),
        "byte_08": u8(data, off + 8),
        "byte_09": u8(data, off + 9),
        "counter_0a": u8(data, off + 0x0A),
        "words_0b": [u16(data, off + 0x0B), u16(data, off + 0x0D)],
        "unknown_0f": list(data[off + 0x0F:off + 0x11]),
        "status_11": u16(data, off + 0x11),
        "unknown_13": list(data[off + 0x13:off + 0x15]),
        "members": [member(data, off + 0x15 + k * 13) for k in range(5)],
    }


def side_block(data: bytes, off: int) -> dict:
    return {
        "money": u16(data, off),
        "counter_02": u8(data, off + 2),
        "counter_03": u8(data, off + 3),
        "byte_04": u8(data, off + 4),
        "tech_3byte": [list(data[off + 5 + k * 3:off + 8 + k * 3])
                        for k in range((0x27F - 5) // 3)],
        "tech_last": u8(data, off + 0x27E),
        "rest_nonzero": [[hex(off + i), data[off + i]]
                         for i in range(2, 0x27F) if data[off + i]],
    }


def parse(data: bytes) -> dict:
    if len(data) < 0x3000:
        raise ValueError(f"image too small: {len(data)} bytes")
    magic_ok = bytes(data[0x0000:0x0010]) == MAGIC
    stored = u16(data, CKSUM_OFF)
    calc = compute_checksum(bytes(data[:CKSUM_END]))
    checksum_ok = stored == calc
    save_present = u8(data, 0x10) == 1
    width = u16(data, 0x27AD)
    height = u16(data, 0x27AF)
    tiles_len = width * height
    tiles_off = 0x23F4
    tiles = list(data[tiles_off:tiles_off + tiles_len]) if tiles_len else []
    return {
        "magic": bytes(data[0x0000:0x0010]).decode("ascii", "replace"),
        "magic_ok": magic_ok,
        "save_present": save_present,
        "checksum_stored": f"0x{stored:04x}",
        "checksum_computed": f"0x{calc:04x}",
        "checksum_ok": checksum_ok,
        "valid": bool(magic_ok and checksum_ok),
        "army_count": u16(data, 0x11),
        "armies": [army(data, 0x13 + n * 0xC7) for n in range(12)],
        "table_a": [entity(data, 0x967 + n * 0x56) for n in range(32)],
        "table_b": [entity(data, 0x1427 + n * 0x56) for n in range(32)],
        "flags_4ed7": list(data[0x1EE7:0x1EEF]),
        "player": side_block(data, 0x1EEF),
        "word_512c": f"0x{u16(data, 0x213C):04x}",
        "opponent": side_block(data, 0x216E),
        "chapter_state": {
            "word_53dd": u16(data, 0x23ED),
            "word_53df": u16(data, 0x23EF),
            "byte_53e1": u8(data, 0x23F1),
        },
        "map_size_minus1": list(data[0x23F2:0x23F4]),
        "map_width": width,
        "map_height": height,
        "map_tiles": tiles,
        "reserved_24cc_nonzero": [[hex(i), data[i]]
                                  for i in range(0x23F4 + tiles_len, 0x27A5)
                                  if data[i]],
        "byte_56c7": data[0x26D7],
        "chapter": u8(data, 0x27A5),
        "flag_445": u8(data, 0x27A6),
        "phase": u8(data, 0x27A7),
        "param_447": u8(data, 0x27A8),
        "income_effect": f"0x{u16(data, 0x27A9):04x}",
        "mode_44a": f"0x{u16(data, 0x27AB):04x}",
        "scroll": [u16(data, 0x27B1), u16(data, 0x27B3)],
        "cell": [u16(data, 0x27B5), u16(data, 0x27B7)],
        "bound": [u16(data, 0x27B9), u16(data, 0x27BB)],
        "render_cell": [u16(data, 0x27BD), u16(data, 0x27BF)],
        "remain": [u16(data, 0x27C1), u16(data, 0x27C3)],
        "cursor": [u16(data, 0x27C5), u16(data, 0x27C7)],
        "speed": [u16(data, 0x27C9), u16(data, 0x27CB)],
        "tail_zero": all(b == 0 for b in data[0x27CD:0x2FFE]),
    }


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = bytearray(open(argv[2], "rb").read())
        if len(data) < 0x3000:
            raise SystemExit("image too small")
        struct.pack_into("<H", data, CKSUM_OFF, compute_checksum(bytes(data)))
        open(argv[3], "wb").write(bytes(data))
        print(f"wrote {argv[3]} checksum=0x{compute_checksum(bytes(data)):04x}")
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.exit(__doc__.strip().splitlines()[0] + "\n" + "\n".join(
            l for l in __doc__.splitlines()[2:8]))
    out = {}
    for path in files:
        try:
            out[path] = parse(open(path, "rb").read())
        except (OSError, ValueError) as e:
            out[path] = {"error": str(e)}
    try:
        print(json.dumps(out if len(files) > 1 else out[files[0]], indent=2))
    except BrokenPipeError:
        pass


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
