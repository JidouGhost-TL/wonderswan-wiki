#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Lode Runner for WonderSwan, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Decode Lode Runner for WonderSwan cartridge EEPROM images.

Usage: python3 parse_save.py <save file> [more files] [--fix <in> <out>]
Decodes a raw 2048-byte save image into pretty-printed JSON.
--fix rewrites the checksum(s) of an edited image.
"""
import json
import struct
import sys
import zlib

SIZE = 0x800
W, H = 28, 18
CELLS = W * H  # 0x1F8
MARKER_VALID = 0x974C
MARKER_WRITING = 0x96B3


def parse_map_slot(data, base, name):
    tiles = data[base:base + CELLS]
    music, crc_lo, crc_hi, marker = struct.unpack_from('<HHHH', data, base + 0x1F8)
    stored = crc_lo | (crc_hi << 16)
    calc = zlib.crc32(data[base:base + 0x1FA]) & 0xFFFFFFFF
    has_marker = marker == MARKER_VALID
    return {
        "name": name,
        "offset": base,
        "marker": "0x%04X" % marker,
        "present": has_marker,
        "w": W,
        "h": H,
        "tiles": list(tiles),
        "music": music,
        "crc_stored": "0x%08X" % stored,
        "crc_computed": "0x%08X" % calc,
        "checksum_ok": has_marker and stored == calc,
    }


def parse_block(data, off, nwords):
    words = struct.unpack_from('<%dH' % nwords, data, off)
    marker = words[0]
    return words, marker == MARKER_VALID, "0x%04X" % marker


def parse_image(path):
    with open(path, 'rb') as f:
        data = f.read()
    if len(data) < SIZE:
        raise ValueError("%s: expected >= %d bytes, got %d" % (path, SIZE, len(data)))
    data = data[:SIZE]
    out = {"file": path, "size": len(data)}

    ow, o_valid, o_marker = parse_block(data, 0x000, 7)
    out["options"] = {
        "offset": 0x000, "marker": o_marker, "present": o_valid,
        "field_335": ow[1] & 0xFF, "field_307": (ow[1] >> 8) & 0xFF,
        "field_308": ow[2] & 0xFF, "field_309": (ow[2] >> 8) & 0xFF,
        "field_315": ow[3], "field_317": ow[4],
        "score_lo": ow[5], "score_hi": ow[6],
        "score32": ow[5] | (ow[6] << 16),
    }
    fw, f_valid, f_marker = parse_block(data, 0x040, 10)
    bits = []
    for i in range(9 * 2):
        bits.append((data[0x042 + i]))
    out["stage_flags"] = {
        "offset": 0x040, "marker": f_marker, "present": f_valid,
        "words": ["0x%04X" % w for w in fw[1:]],
        "set_bits": [i for i in range(144) if bits[i // 8] >> (i % 8) & 1],
    }
    rw, r_valid, r_marker = parse_block(data, 0x060, 3)
    out["best_record"] = {
        "offset": 0x060, "marker": r_marker, "present": r_valid,
        "record_lo": rw[1], "record_hi": rw[2],
        "record32": rw[1] | (rw[2] << 16),
    }
    nw, n_valid, n_marker = parse_block(data, 0x0A0, 11)
    raw = bytes(data[0x0A2:0x0B6])
    out["name_block"] = {
        "offset": 0x0A0, "marker": n_marker, "present": n_valid,
        "text_bytes": raw.hex(),
        "text": raw.split(b'\x00')[0].decode('ascii', errors='replace'),
    }
    out["map1"] = parse_map_slot(data, 0x200, "MAP 1")
    out["map2"] = parse_map_slot(data, 0x400, "MAP 2")
    out["unused_nonzero"] = {
        "0x00E-0x03F": any(data[0x00E:0x040]),
        "0x054-0x05F": any(data[0x054:0x060]),
        "0x066-0x09F": any(data[0x066:0x0A0]),
        "0x0B6-0x1FF": any(data[0x0B6:0x200]),
        "0x600-0x7FF": any(data[0x600:0x800]),
    }
    slot_ok = [s["checksum_ok"] for s in (out["map1"], out["map2"])]
    # A slot whose marker is absent is "empty" (valid state); a present slot
    # must have a good CRC.
    slot_good = [s["checksum_ok"] if s["present"] else True
                 for s in (out["map1"], out["map2"])]
    out["checksum_ok"] = all(slot_good)
    out["valid"] = out["checksum_ok"]
    out["any_map_present"] = out["map1"]["present"] or out["map2"]["present"]
    return out


def fix_image(src, dst):
    with open(src, 'rb') as f:
        data = bytearray(f.read())
    if len(data) < SIZE:
        raise ValueError("expected >= %d bytes" % SIZE)
    for base in (0x200, 0x400):
        crc = zlib.crc32(bytes(data[base:base + 0x1FA])) & 0xFFFFFFFF
        struct.pack_into('<HH', data, base + 0x1FA, crc & 0xFFFF, crc >> 16)
    with open(dst, 'wb') as f:
        f.write(data)


def main(argv):
    args = [a for a in argv[1:] if not a.startswith('-')]
    if '--fix' in argv[1:]:
        i = argv.index('--fix')
        fix_image(argv[i + 1], argv[i + 2])
        print("wrote %s" % argv[i + 2])
        return
    if not args:
        print(__doc__.strip())
        sys.exit(2)
    results = [parse_image(p) for p in args]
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


if __name__ == '__main__':
    main(sys.argv)
