#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Blue Wing Blitz, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Blue Wing Blitz save parser: decode a raw 32 KiB cart-SRAM image.

Usage: python3 parse_save.py <save file> [more files] [--fix <in> <out>]
Decodes every field from save.h into pretty-printed JSON, with
"checksum_ok" per protected block and "valid".
"""
import json
import struct
import sys

SIZE = 0x8000
MARKER = 0x49

# Partial name-code -> kana map (screenshot reads, likely; see save.h).
# Codes not listed here are emitted as <xx>.
KANA = {
    0x97: "\u30ad",  # ki (ro-kisu screen + pilot name)
    0x77: "\u30a4",  # i
    0xd6: "\u30a2",  # a
    0xb7: "\u30e9",  # ra (ramuna screen)
    0xb1: "\u30e0",  # mu
    0xa5: "\u30ca",  # na
    0xbb: "\u30ed",  # ro (rokisu screen)
    0x9d: "\u30b9",  # su
    0xdc: "\u3042",  # a (hiragana, second pilot name)
    0x40: " ",       # space/padding appended on confirm
}


def sum8(data):
    return sum(data) & 0xFF


def decode_name(raw):
    """16-byte slot -> (text, codes). Strips 0x20 confirm-prefix, stops at 0x01."""
    codes = []
    i = 0
    text = []
    n = len(raw)
    while i < n:
        b = raw[i]
        if b == 0x01:
            break
        if b == 0x20 and i + 1 < n and raw[i + 1] != 0x00:
            i += 1
            b = raw[i]
        codes.append(b)
        text.append(KANA.get(b, "<%02x>" % b))
        i += 1
    return "".join(text), codes


def parse_unit(rec):
    f = dict(zip(
        ("flags", "side", "u2", "u3", "u4", "u5", "u6", "fuel",
         "p0", "p1", "p2", "p3", "hp", "max_a", "max_b", "index"),
        rec))
    f["empty"] = all(b == 0xFF for b in rec[:15])
    return f


def parse_roster(rec):
    return {
        "index": rec[0], "u01": rec[1], "u02": rec[2], "u03": rec[3],
        "reserved_ff": all(b == 0xFF for b in rec[4:16]),
        "index32": struct.unpack_from("<I", rec, 16)[0],
        "stat_a": struct.unpack_from("<H", rec, 20)[0],
        "stat_b": struct.unpack_from("<H", rec, 22)[0],
        "u18": list(rec[24:32]),
    }


def parse_image(data, name=""):
    if len(data) < SIZE:
        raise ValueError(f"{name}: short image ({len(data)} bytes, need {SIZE})")
    d = bytes(data[:SIZE])
    kind = struct.unpack_from("<H", d, 0x5FF0)[0]

    full_marker_ok = d[0x6C00] == MARKER
    full_sum = sum8(d[0x6000:0x6C01])
    full_ok = full_marker_ok and d[0x6C01] == full_sum
    short_marker_ok = d[0x7A00] == MARKER
    short_sum = sum8(d[0x7600:0x7A01])
    short_ok = short_marker_ok and d[0x7A01] == short_sum

    def nm(off):
        text, codes = decode_name(d[off:off + 16])
        return {"text": text, "codes": codes,
                "raw": d[off:off + 16].hex()}

    out = {
        "file": name,
        "save_kind": kind,
        "save_kind_meaning": {0: "none", 1: "short", 2: "full"}.get(kind, "reserved"),
        "full": {
            "marker": d[0x6C00], "checksum_stored": d[0x6C01],
            "checksum_computed": full_sum, "checksum_ok": full_ok,
            "turn": d[0x65F6],
            "units": [parse_unit(d[0x6000 + 16 * i:0x6000 + 16 * i + 16])
                      for i in range(64)],
            "terrain": list(d[0x6400:0x6440]),
            "counter_6482": d[0x6482], "progress8": d[0x64B4],
            "ev_count": d[0x6532], "ev_flag1": d[0x6533],
            "ev_flag2": d[0x6534],
            "battle_vals": list(d[0x6670:0x6678]),
            "roster": [parse_roster(d[0x6700 + 32 * i:0x6700 + 32 * i + 32])
                       for i in range(8)],
            "roster_pad_pattern": "zeros+FF" if (
                d[0x6800:0x6820] == bytes(32) and
                d[0x6820:0x6900] == bytes([0xFF]) * 224) else
                ("all-zero" if d[0x6800:0x6900] == bytes(256) else "other"),
            "pilot_first": nm(0x6900), "pilot_last": nm(0x6910),
            "pilot_presets": [nm(0x6920 + 16 * i) for i in range(6)],
            "plane1_name": nm(0x6980), "plane2_name": nm(0x6990),
            "plane_presets": [nm(0x69A0 + 16 * i) for i in range(6)],
            "event_flags": list(d[0x6A00:0x6B00]),
            "bit_masks": list(d[0x6B00:0x6C00]),
        },
        "short": {
            "marker": d[0x7A00], "checksum_stored": d[0x7A01],
            "checksum_computed": short_sum, "checksum_ok": short_ok,
            "data_all_zero": d[0x7600:0x7A00] == bytes(0x400),
        },
        "checksum_ok": full_ok,
        "valid": (full_ok and kind == 2) or (short_ok and kind == 1),
    }
    return out


def fix_image(data):
    """Recompute marker+checksums in place (full block; short only if touched)."""
    d = bytearray(data[:SIZE]) if len(data) >= SIZE else bytearray(data)
    if len(d) < SIZE:
        d += bytes(SIZE - len(d))
    # Full block: only meaningful if it looks like a save (marker set or kind==2)
    if d[0x6C00] == MARKER or struct.unpack_from("<H", d, 0x5FF0)[0] == 2:
        d[0x6C00] = MARKER
        d[0x6C01] = sum8(d[0x6000:0x6C01])
    if d[0x7A00] == MARKER or struct.unpack_from("<H", d, 0x5FF0)[0] == 1:
        d[0x7A00] = MARKER
        d[0x7A01] = sum8(d[0x7600:0x7A01])
    return bytes(d)


def main(argv):
    if len(argv) >= 4 and argv[1] == "--fix":
        src, dst = argv[2], argv[3]
        with open(src, "rb") as f:
            fixed = fix_image(f.read())
        with open(dst, "wb") as f:
            f.write(fixed)
        print(json.dumps(parse_image(fixed, dst), indent=2, ensure_ascii=False))
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv):
        sys.stderr.write(__doc__ + "\n")
        return 1 if not files else 0
    results = []
    for path in files:
        with open(path, "rb") as f:
            results.append(parse_image(f.read(), path))
    print(json.dumps(results[0] if len(results) == 1 else results,
                     indent=2, ensure_ascii=False))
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
