#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of SD Gundam Eiyuu Den: Kishi Densetsu (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode SD Gundam Eiyuu Den: Kishi Densetsu (WonderSwan) SRAM saves to JSON.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw save image(s)
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)

Layout: cart SRAM 32 KiB; two identical 0xA81-byte save copies at 0x0CF8 and
0x1779. Per copy: 'B' | 0x424 field/script bytes | 'E' | 0x658 party bytes |
'C' | u16le 16-bit sum of the data bytes. No text fields exist in this
format (nothing to decode to Unicode). Standard library only.
"""
import json
import struct
import sys

COPY0 = 0x0CF8
N = 0xA81
B1 = 0x424
B2 = 0x658


def u16(b, o):
    return b[o] | (b[o + 1] << 8)


def u32(b, o):
    return b[o] | (b[o + 1] << 8) | (b[o + 2] << 16) | (b[o + 3] << 24)


def checksum_of(copy_bytes):
    data = copy_bytes[1:1 + B1] + copy_bytes[0x426:0x426 + B2]
    return sum(data) & 0xFFFF


def decode_part(e):
    return {
        "number": e[0],
        "kind": e[1],
        "table_bytes": list(e[2:5]),
        "kind_value": u16(e, 5),
        "kind_param": u16(e, 7),
    }


def decode_char(r):
    return {
        "form": u16(r, 0x00),
        "hp": u16(r, 0x02),
        "max_hp": u16(r, 0x04),
        "en": u16(r, 0x06),
        "max_en": u16(r, 0x08),
        "level": u16(r, 0x0A),
        "stats": [u16(r, 0x0C + 2 * i) for i in range(4)],
        "unknown_0x14": u16(r, 0x14),
        "exp": u16(r, 0x16),
        "stat_bonus": u16(r, 0x18),
        "equip": [decode_part(r[0x1A + 9 * i:0x1A + 9 * i + 9]) for i in range(4)],
        "unknown_0x3e": u16(r, 0x3E),
        "joined": u16(r, 0x40),
    }


def decode_block1(b):
    u16s = lambda o, n: [u16(b, o + 2 * i) for i in range(n)]
    return {
        "obj_x_px": u16s(0x001, 16),
        "obj_y_px": u16s(0x021, 16),
        "obj_x_px_copy": u16s(0x041, 16),
        "obj_y_px_copy": u16s(0x061, 16),
        "unknown_obj_a": list(b[0x081:0x0C1]),
        "obj_tile_x": u16s(0x0C1, 16),
        "obj_tile_y": u16s(0x0E1, 16),
        "unknown_obj_b": list(b[0x101:0x201]),
        "obj_facing": u16s(0x201, 16),
        "unknown_obj_c": list(b[0x221:0x241]),
        "map_request": b[0x241],
        "unknown_c2": list(b[0x243:0x253]),
        "shake": u16s(0x253, 3),
        "unknown_d8": list(b[0x259:0x261]),
        "camera_mode": b[0x261],
        "unknown_e1": list(b[0x262:0x27E]),
        "camera_moved": b[0x27E],
        "unknown_fe": b[0x27F],
        "camera_follow": u16(b, 0x280),
        "camera_y": u16(b, 0x282),
        "camera_x": u16(b, 0x284),
        "unknown_105": list(b[0x286:0x351]),
        "script_result": b[0x351],
        "unknown_351": list(b[0x352:0x357]),
        "facing_mask": u16(b, 0x357),
        "script_pc": u32(b, 0x359),
        "script_stash": u32(b, 0x35D),
        "script_stack": [u32(b, 0x361 + 4 * i) for i in range(8)],
        "stack_index": u16(b, 0x381),
        "unknown_382": u16(b, 0x383),
        "encounter_flags": u16(b, 0x385),
        "current_map": b[0x387],
        "battle_counters": u16s(0x389, 2),
        "battle_index": u16(b, 0x38D),
        "unknown_38e": list(b[0x38F:0x412]),
        "menu_sel": b[0x412],
        "shop_id": u16(b, 0x413),
        "shop_index": u16(b, 0x415),
        "shop_flag_a": u16(b, 0x417),
        "shop_flag_b": u16(b, 0x419),
        "shop_price": u16(b, 0x41B),
        "unknown_41c": list(b[0x41D:0x425]),
    }


def decode_block2(b):
    o = 0x426
    chars = [decode_char(b[o + 0x28 + 0x42 * i:o + 0x28 + 0x42 * i + 0x42])
             for i in range(11)]
    n_items = b[o + 0x2FE]
    items = [{"id": b[o + 0x2FF + 2 * i], "qty": b[o + 0x300 + 2 * i]}
             for i in range(200)]
    n_parts = b[o + 0x48F]
    parts = [decode_part(b[o + 0x490 + 9 * i:o + 0x490 + 9 * i + 9])
             for i in range(40)]
    return {
        "team_count": b[o],
        "team_list": list(b[o + 1:o + 12]),
        "unknown_6ac": list(b[o + 12:o + 23]),
        "money": u16(b, o + 23),
        "unknown_6b9": list(b[o + 25:o + 32]),
        "enemy_level_a": struct.unpack_from("<h", b, o + 32)[0],
        "enemy_level_b": struct.unpack_from("<h", b, o + 34)[0],
        "unknown_6c4": list(b[o + 36:o + 40]),
        "chars": chars,
        "item_count": n_items,
        "items": items,
        "items_used": items[:n_items] if n_items <= 200 else items,
        "parts_count": n_parts,
        "parts": parts,
        "parts_used": parts[:n_parts] if n_parts <= 40 else parts,
        "catalogue_owned_bits": [i for i in range(384)
                                 if b[o + 0x5F8 + i // 8] >> (i % 8) & 1],
        "catalogue_ever_bits": [i for i in range(384)
                                if b[o + 0x628 + i // 8] >> (i % 8) & 1],
    }


def decode_copy(data, base):
    c = data[base:base + N]
    markers_ok = c[0] == 0x42 and c[0x425] == 0x45 and c[0xA7E] == 0x43
    stored = u16(c, 0xA7F)
    computed = checksum_of(c)
    ok = markers_ok and stored == computed
    return {
        "base": base,
        "markers": {"B": c[0], "E": c[0x425], "C": c[0xA7E],
                    "ok": markers_ok},
        "checksum_stored": stored,
        "checksum_computed": computed,
        "checksum_ok": ok,
        "field_state": decode_block1(c),
        "party": decode_block2(c),
    }


def decode_image(data):
    if len(data) < COPY0 + 2 * N:
        return {"error": "image too small: %d bytes" % len(data),
                "valid": False}
    copies = [decode_copy(data, COPY0), decode_copy(data, COPY0 + N)]
    # The game checks copy 0 at boot; valid = copy 0 fully verifies.
    valid = copies[0]["checksum_ok"]
    return {"copies": copies,
            "copies_identical": data[COPY0:COPY0 + N] ==
            data[COPY0 + N:COPY0 + 2 * N],
            "valid": valid}


def fix_image(data):
    data = bytearray(data)
    for base in (COPY0, COPY0 + N):
        c = bytes(data[base:base + N])
        s = checksum_of(c)
        data[base + 0xA7F] = s & 0xFF
        data[base + 0xA80] = (s >> 8) & 0xFF
    return bytes(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = f.read()
        with open(argv[3], "wb") as f:
            f.write(fix_image(data))
        print("checksums rewritten: %s -> %s" % (argv[2], argv[3]))
        return 0
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.stderr.write(__doc__ + "\n")
        return 2
    out = {}
    for p in paths:
        with open(p, "rb") as f:
            out[p] = decode_image(f.read())
    print(json.dumps(out if len(out) > 1 else out[paths[0]], indent=2))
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
