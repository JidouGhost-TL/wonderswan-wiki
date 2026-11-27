#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Sennou Millennium, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for Sennou Millennium WonderSwan cart-EEPROM save image.

The save is the 128-byte cartridge EEPROM (64 little-endian 16-bit words).
Every word n is stored scrambled: value XOR 0x55AA, then n rounds of
"rotate-left-1, flip bit 0 if bit 6 was clear" (ROM c000:1460; inverse c000:1475).
Word 0x3f holds the checksum: NOT(XOR of unscrambled words 0x00-0x3e).

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

CHARSET = " 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ[]+-?."
DIGITS = "0123456789*#"


def enc_word(value, n):
    v = value ^ 0x55AA
    for _ in range(n):
        t = v & 0x40
        v = ((v << 1) | (v >> 15)) & 0xFFFF
        if not t:
            v ^= 1
    return v


def dec_word(raw, n):
    v = raw
    for _ in range(n):
        v = ((v >> 1) | (v << 15)) & 0xFFFF
        if not (v & 0x40):
            v ^= 0x8000
    return v ^ 0x55AA


def fmt_time(sec):
    return f"{sec // 3600:02d}:{(sec % 3600) // 60:02d}:{sec % 60:02d}"


def unpack_name(blob12):
    """12 bytes -> 16 charset indices, 6-bit little-endian bit packing."""
    stream = int.from_bytes(blob12, "little")
    idx = [(stream >> (6 * i)) & 0x3F for i in range(16)]
    text = "".join(
        CHARSET[c] if c < len(CHARSET) else (" " if c < 48 else "?") for c in idx
    )
    return {"indices": idx, "text": text}


def unpack_netid(blob8):
    count = blob8[0] & 0x0F
    nibbles = [blob8[0] >> 4]
    for b in blob8[1:]:
        nibbles.append(b & 0x0F)
        nibbles.append(b >> 4)
    digits = nibbles[:15]
    chars = [(DIGITS[d] if d < 12 else "?") for d in digits[:count]]
    return {"count": count, "digits": digits, "string": "".join(chars)}


def decode_image(data):
    if len(data) != 128:
        return {
            "valid": False,
            "checksum_ok": False,
            "error": f"expected 128-byte cart EEPROM image, got {len(data)} bytes",
        }
    raw = [struct.unpack_from("<H", data, 2 * i)[0] for i in range(64)]
    w = [dec_word(raw[i], i) for i in range(64)]
    x = 0
    for v in w[:63]:
        x ^= v
    stored = w[63]
    expect = (~x) & 0xFFFF
    checksum_ok = stored == expect
    b = struct.pack("<" + "H" * 63, *w[:63])  # unscrambled data bytes

    endless_score = w[0x0A] | (w[0x0B] << 16)
    endless_time = w[0x0C]
    mode2_score = w[0x0E] | (w[0x0F] << 16)
    mode2_time = w[0x10]
    played, won = w[0x14], w[0x15]
    history = []
    for s in range(5):
        entry = b[0x2E + 12 * s: 0x2E + 12 * s + 12]
        history.append(
            {"slot": s, "result_bit": (b[0x2D] >> s) & 1, "name": unpack_name(entry)}
        )
    return {
        "valid": bool(checksum_ok),
        "checksum_ok": bool(checksum_ok),
        "checksum": {"stored": stored, "computed": expect},
        "ranking_value_a": w[0x00] | (w[0x01] << 16),
        "ranking_value_b": w[0x02] | (w[0x03] << 16),
        "ranking_date": {
            "month": b[0x08],
            "day": b[0x09],
            "hour": b[0x0A],
            "minute": b[0x0B],
        },
        "network_id": unpack_netid(b[0x0C:0x14]),
        "endless": {
            "best_score": endless_score,
            "time_s": endless_time,
            "time": fmt_time(endless_time),
            "level": b[0x1A],
            "portrait": {"scale_0_9": b[0x1B] >> 4, "scale_0_4": b[0x1B] & 0x0F},
        },
        "second_mode": {
            "best_score": mode2_score,
            "time_s": mode2_time,
            "time": fmt_time(mode2_time),
            "max_level": b[0x22],
            "record_level": b[0x23],
        },
        "course_progress": [b[0x24], b[0x25], b[0x26], b[0x27]],
        "versus": {
            "played": played,
            "won": won,
            "lost": played - won,
            "win_rate_x10000": (won * 10000 // played) if played else None,
            "history_next_slot": b[0x2C],
            "history_result_bits": b[0x2D],
            "history": history,
        },
        "unused_0x6a_0x73_zero": b[0x6A:0x74] == bytes(10),
        "unused_0x6a_0x73": b[0x6A:0x74].hex(),
        "hidden_option": b[0x74],
        "option_high_byte": b[0x75],
        "unused_0x76_0x7d_zero": b[0x76:0x7E] == bytes(8),
        "unused_0x76_0x7d": b[0x76:0x7E].hex(),
    }


def fix_image(data):
    if len(data) != 128:
        raise ValueError(f"expected 128 bytes, got {len(data)}")
    raw = [struct.unpack_from("<H", data, 2 * i)[0] for i in range(64)]
    w = [dec_word(raw[i], i) for i in range(64)]
    x = 0
    for v in w[:63]:
        x ^= v
    out = bytearray(data)
    struct.pack_into("<H", out, 2 * 63, enc_word((~x) & 0xFFFF, 63))
    return bytes(out)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = f.read()
        with open(argv[3], "wb") as f:
            f.write(fix_image(data))
        print(f"wrote {argv[3]} with recomputed checksum")
        return 0
    paths = [a for a in argv[1:] if a != "--fix"]
    if not paths or "--fix" in argv:
        print(__doc__.strip().splitlines()[-4:])
        print("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
        return 2
    results = {}
    for p in paths:
        with open(p, "rb") as f:
            results[p] = decode_image(f.read())
    if len(results) == 1:
        print(json.dumps(next(iter(results.values())), indent=2, ensure_ascii=False))
    else:
        print(json.dumps(results, indent=2, ensure_ascii=False))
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
