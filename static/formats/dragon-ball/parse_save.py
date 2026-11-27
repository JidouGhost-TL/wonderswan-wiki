#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Dragon Ball, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Dragon Ball console-memory (internal EEPROM) saves.

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
      (one JSON object per file; an array when given several files)
  python3 parse_save.py --fix <in> <out>            rewrite the checksum(s)

Layout: 2 KB internal EEPROM image; the save lives in shared game-data slots
3-7 (slot 3 = header "WSDB" + password chars 40-43 + u16 checksum, slots 4-7 =
password chars 0-39 as 6-bit codes). See save.h for the field table.
Stdlib only, Python 3.11+.
"""
import json
import os
import struct
import sys

SIZE = 2048
GAME_ID = 0x0101
MAGIC = b"WSDB"
SLOT_OFF = {3: 0x24, 4: 0x30, 5: 0x3C, 6: 0x48, 7: 0x54}
CHAR_RANGES = (0x32, 0x3E, 0x4A, 0x56)  # 10 chars each -> codes 0..39
HASH_TABLE_ROM_OFF = 0x1CA773  # 256-byte table in the ROM (see below)

# The password hash reads bytes starting at ROM file offset 0x1ca773 with a
# growing index (max 122 on all real saves). The first 256 bytes are embedded
# so the parser is self-contained; for pathological inputs needing bytes past
# that, the ROM is consulted if present, else the hash is reported unknown.
HASH_TABLE = bytes([
    0x62, 0x06, 0x12, 0x41, 0x01, 0x01, 0x55, 0x00, 0x34, 0x50, 0x35, 0x62,
    0x50, 0x50, 0x15, 0x44, 0x60, 0x21, 0x35, 0x34, 0x22, 0x33, 0x51, 0x40,
    0x36, 0x03, 0x51, 0x15, 0x35, 0x40, 0x51, 0x53, 0x21, 0x01, 0x25, 0x13,
    0x30, 0x06, 0x25, 0x16, 0x30, 0x56, 0x05, 0x01, 0x56, 0x42, 0x51, 0x66,
    0x56, 0x10, 0x04, 0x03, 0x45, 0x32, 0x64, 0x52, 0x25, 0x35, 0x21, 0x64,
    0x61, 0x02, 0x24, 0x35, 0x51, 0x66, 0x34, 0x62, 0x63, 0x65, 0x01, 0x51,
    0x50, 0x41, 0x51, 0x40, 0x02, 0x31, 0x30, 0x34, 0x12, 0x05, 0x50, 0x44,
    0x04, 0x20, 0x04, 0x20, 0x55, 0x10, 0x30, 0x66, 0x50, 0x23, 0x60, 0x00,
    0x04, 0x51, 0x30, 0x04, 0x52, 0x10, 0x00, 0x63, 0x46, 0x66, 0x50, 0x55,
    0x64, 0x53, 0x33, 0x32, 0x05, 0x20, 0x56, 0x53, 0x60, 0x12, 0x16, 0x62,
    0x04, 0x01, 0x42, 0x34, 0x02, 0x12, 0x06, 0x05, 0x51, 0x66, 0x34, 0x62,
    0x63, 0x65, 0x01, 0x51, 0x50, 0x41, 0x51, 0x40, 0x02, 0x31, 0x30, 0x34,
    0x12, 0x05, 0x50, 0x44, 0x04, 0x20, 0x04, 0x20, 0x55, 0x10, 0x30, 0x66,
    0x50, 0x23, 0x60, 0x00, 0x04, 0x51, 0x30, 0x04, 0x52, 0x10, 0x00, 0x63,
    0x46, 0x66, 0x50, 0x55, 0x64, 0x53, 0x33, 0x32, 0x05, 0x20, 0x56, 0x53,
    0x60, 0x12, 0x16, 0x62, 0x04, 0x01, 0x42, 0x34, 0x02, 0x12, 0x06, 0x05,
    0x62, 0x06, 0x12, 0x41, 0x01, 0x01, 0x55, 0x00, 0x34, 0x50, 0x35, 0x62,
    0x50, 0x50, 0x15, 0x44, 0x60, 0x21, 0x35, 0x34, 0x22, 0x33, 0x51, 0x40,
    0x36, 0x03, 0x51, 0x15, 0x35, 0x40, 0x51, 0x53, 0x21, 0x01, 0x25, 0x13,
    0x30, 0x06, 0x25, 0x16, 0x30, 0x56, 0x05, 0x01, 0x56, 0x42, 0x51, 0x66,
    0x56, 0x10, 0x04, 0x03, 0x45, 0x32, 0x64, 0x52, 0x25, 0x35, 0x21, 0x64,
    0x61, 0x02, 0x24, 0x35,
])
assert len(HASH_TABLE) == 256

_ROM_CACHE = {}


def rom_byte_stream():
    """16 KB of ROM from the hash-table offset, or None if no ROM readable.

    Set DBJ_ROM_PATH to a Dragon Ball ROM image to enable
    this for the rare inputs that need it; no path is hard-coded here."""
    if "v" in _ROM_CACHE:
        return _ROM_CACHE["v"]
    _ROM_CACHE["v"] = None
    p = os.environ.get("DBJ_ROM_PATH")
    if p:
        try:
            with open(p, "rb") as f:
                f.seek(HASH_TABLE_ROM_OFF)
                t = f.read(16384)
            if len(t) == 16384 and t[:256] == HASH_TABLE:
                _ROM_CACHE["v"] = t
        except OSError:
            pass
    return _ROM_CACHE["v"]


def codes_of(img):
    out = bytearray()
    for o in CHAR_RANGES:
        out += img[o:o + 10]
    out += img[0x2A:0x2E]
    return list(out)


def checksum_calc(img):
    data = bytearray()
    for o in CHAR_RANGES:
        data += img[o:o + 10]
    return (sum(data) + sum(img[0x26:0x2E])) & 0xFFFF


def unpack(codes):
    """Inverse of d000:34d0 packing -> 35 status bytes (encoder-verified)."""
    s = [0] * 35
    for i in range(32):
        lo = codes[i] & 0xF
        hi2 = (codes[i] >> 4) & 0x3
        if i < 26:
            s[i] |= lo
        else:
            s[i - 13] |= lo << 4
        h = i if i < 26 else i + 20
        h >>= 1
        s[h] |= (hi2 << 6) if i % 2 == 0 else (hi2 << 4)
    s[19] |= (codes[32] & 0xF) << 4
    s[26] |= (codes[32] & 0x20) >> 2
    s[31] |= (codes[32] & 0x10) >> 1
    s[20] |= (codes[33] & 0xF) << 4
    s[31] |= (codes[33] & 0x30) >> 3
    s[21] |= (codes[34] & 0xF) << 4
    s[31] |= (codes[34] & 0x30) << 2
    s[22] |= (codes[35] & 0xF) << 4
    s[31] |= codes[35] & 0x30
    s[28] = codes[36]
    s[30] = codes[37]
    for k in range(4):
        v = codes[38 + k]
        s[32] |= (v & 0x3) << (2 * k)
        s[33] |= ((v >> 2) & 0x3) << (2 * k)
        s[34] |= ((v >> 4) & 0x3) << (2 * k)
    s[26] |= (codes[42] & 0x3C) << 2
    return s


def hash_of(codes):
    """Password hash (d000:382e); None when bytes past 256 are needed w/o ROM."""
    stream = HASH_TABLE
    bx = 0
    h = 0
    for i in range(42):
        if bx >= len(stream):
            stream = rom_byte_stream()
            if stream is None or bx >= len(stream):
                return None
        bx = stream[bx] + codes[i]
        h = (h + bx) & 0xFF
    return h


def decode(path):
    try:
        with open(path, "rb") as f:
            img = f.read()
    except OSError as e:
        return {"file": path, "error": str(e), "valid": False}
    if len(img) != SIZE:
        return {"file": path, "error": f"size {len(img)}, want {SIZE}",
                "valid": False}
    tags = {n: struct.unpack_from("<H", img, o)[0]
            for n, o in SLOT_OFF.items()}
    tags_ok = all(t == GAME_ID for t in tags.values())
    magic = bytes(img[0x26:0x2A])
    try:
        magic_text = magic.decode("ascii")
    except UnicodeDecodeError:
        magic_text = None
    magic_ok = magic == MAGIC
    stored = struct.unpack_from("<H", img, 0x2E)[0]
    calc = checksum_calc(img)
    checksum_ok = stored == calc
    codes = codes_of(img)
    hash_calc = hash_of(codes)
    if hash_calc is None:
        hash_ok = None
    else:
        hash_ok = ((codes[42] & 0x3) == hash_calc >> 6 and
                   codes[43] == (hash_calc & 0x3F))
    s = unpack(codes)
    training = s[7] | (s[8] << 8) | (s[9] << 16)
    pos_a, pos_b = s[28], s[30]
    inside = pos_a == 0
    if inside:
        x = y = None
    else:
        x, y = pos_a - pos_b + 64, pos_a + pos_b
    status = {
        "level": s[0] + 1,
        "level_m1": s[0],
        "speed": s[1],
        "power": s[2],
        "technique": s[3],
        "toughness": s[4],
        "hp": s[5],
        "w": s[6],
        "training": training,
        "item_counts": {"high_max9": s[10] >> 4, "mid_max3": (s[10] >> 2) & 3,
                        "low_max3": s[10] & 3},
        "item4_count": s[11] & 3,
        "flags_08ed": s[11] & 0xFC,
        "flags_08ee": s[12],
        "flags_08ef": s[13],
        "flags_08f0": s[14],
        "special_password": s[15] >> 6,
        "facing": (s[15] & 0x30) >> 4,
        "flags_08f2": s[16],
        "flags_08f3": s[17],
        "state_08ec": s[18],
        "state_08f5": s[19],
        "state_08f6": s[20],
        "state_08f7": s[21],
        "state_08f8": s[22],
        "square_kind": s[23],
        "area": s[24],
        "special_moves_1": s[25],
        "special_moves_2_saved": s[26] & 0xF8,
        "pos_a": pos_a,
        "pos_b": pos_b,
        "inside_place": inside,
        "place_index": pos_b if inside else None,
        "map_x": x,
        "map_y": y,
        "flags_08f4": s[31],
        "flags_08f9": s[32],
        "flags_08fa": s[33],
        "flags_08fb": s[34],
    }
    return {
        "file": path,
        "slot_age": list(img[0x00:0x07]),
        "slot_tags": {str(n): f"0x{t:04x}" for n, t in tags.items()},
        "tags_ok": tags_ok,
        "magic": magic_text,
        "magic_ok": magic_ok,
        "password_codes": codes,
        "checksum_stored": f"0x{stored:04x}",
        "checksum_calc": f"0x{calc:04x}",
        "checksum_ok": checksum_ok,
        "password_hash_calc": (f"0x{hash_calc:02x}" if hash_calc is not None
                               else None),
        "password_hash_ok": hash_ok,
        "status": status,
        "valid": bool(tags_ok and magic_ok and checksum_ok),
    }


def cmd_fix(in_path, out_path):
    try:
        with open(in_path, "rb") as f:
            img = bytearray(f.read())
    except OSError as e:
        print(f"error: {e}", file=sys.stderr)
        return 1
    if len(img) != SIZE:
        print(f"error: size {len(img)}, want {SIZE}", file=sys.stderr)
        return 1
    img[0x2E:0x30] = struct.pack("<H", checksum_calc(img))
    try:
        with open(out_path, "wb") as f:
            f.write(img)
    except OSError as e:
        print(f"error: {e}", file=sys.stderr)
        return 1
    r = decode(out_path)
    print(json.dumps({"fixed": out_path,
                      "checksum": r["checksum_calc"],
                      "checksum_ok": r["checksum_ok"],
                      "password_hash_ok": r["password_hash_ok"],
                      "valid": r["valid"]}, indent=2))
    return 0


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        return cmd_fix(argv[2], argv[3])
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().splitlines()[0], file=sys.stderr)
        print("usage: parse_save.py <save file> [more files] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    results = [decode(p) for p in argv[1:]]
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2))
    return 0 if all("error" not in r for r in results) else 1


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
