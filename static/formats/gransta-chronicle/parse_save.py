#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Gransta Chronicle, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Gransta Chronicle save parser.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw SRAM image(s) to JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s) of an image

A raw save image is the 32 KiB cartridge SRAM. Decoding follows save.h.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIZE = 0x8000
MARKER = 0x0100
BLOCKS = (
    ("field", 0x4E22, 0x1E14, 0x6C36),
    ("event", 0x6C38, 0x04B0, 0x70E8),
    ("party", 0x70EA, 0x0E10, 0x7EFA),
)

# Game text: ASCII for 0x00-0x7F; 0xAAxx = 2-byte kana (table mostly unknown).
KANA = {0xA2: "\u3042",  # confirmed: name entry screen showed these glyphs
        0xBF: "\u3066"}  # stored as AA A2 / AA BF


def checksum(data: bytes) -> int:
    return (sum(data) + 0xFF) & 0xFFFF


def u16(d: bytes, off: int) -> int:
    return struct.unpack_from("<H", d, off)[0]


def u32(d: bytes, off: int) -> int:
    return struct.unpack_from("<I", d, off)[0]


def decode_name(raw: bytes) -> str:
    out = []
    i = 0
    raw = bytes(raw).rstrip(b"\x00")
    while i < len(raw):
        b = raw[i]
        if b == 0xAA and i + 1 < len(raw):
            out.append(KANA.get(raw[i + 1], "<AA%02X>" % raw[i + 1]))
            i += 2
        elif b < 0x80:
            out.append(chr(b))
            i += 1
        else:
            out.append("<%02X>" % b)
            i += 1
    return "".join(out)


def parse_char(d: bytes, off: int) -> dict:
    w = lambda o: u16(d, off + o)  # noqa: E731
    return {
        "offset": "0x%04x" % off,
        "char_no": w(0x00),
        "name_text": decode_name(d[off + 0x02:off + 0x22]),
        "name_raw": d[off + 0x02:off + 0x22].hex(),
        "hero_flag": w(0x22),
        "unk_24": w(0x24),
        "level": w(0x26),
        "exp": u32(d, off + 0x28),
        "exp_next": u32(d, off + 0x2C),
        "unk_30": w(0x30),
        "unk_32": w(0x32),
        "base_stats": [w(0x34), w(0x36), w(0x38), w(0x3A)],
        "hp": w(0x3C), "max_hp": w(0x3E),
        "mp": w(0x40), "max_mp": w(0x42),
        "derived": [w(0x44), w(0x46), w(0x48), w(0x4A), w(0x4C)],
        "resist": [w(0x4E), w(0x50), w(0x52), w(0x54)],
        "weapon_attr": w(0x56),
        "prof_mask": "0x%04x" % w(0x58),
        "equip": [w(0x5A + 2 * i) for i in range(8)],
        "magic_stat": [w(0x6A + 2 * i) for i in range(10)],
        "magic_id": [w(0x7E + 2 * i) for i in range(16)],
        "magic_lv": [w(0x9E + 2 * i) for i in range(16)],
        "bonus_magic": w(0xBE),
        "bonus_stat": w(0xC0),
        "gfx": bytes(d[off + 0xC2:off + 0xE2]).rstrip(b"\x00").decode("ascii", "replace"),
    }


def parse_save(d: bytes, name: str) -> dict:
    if len(d) < SIZE:
        return {"file": name, "valid": False, "error": "short image (%d bytes)" % len(d)}
    marker = u16(d, 0x4E20)
    out = {"file": name, "marker": "0x%04x" % marker, "blocks": {}}
    ok_all = True
    for bname, lo, n, cloc in BLOCKS:
        stored = u16(d, cloc)
        calc = checksum(d[lo:lo + n])
        ok = stored == calc
        out["blocks"][bname] = {
            "range": "0x%04x-0x%04x" % (lo, lo + n - 1),
            "stored": "0x%04x" % stored,
            "computed": "0x%04x" % calc,
            "checksum_ok": ok,
        }
        ok_all = ok_all and ok
    out["checksum_ok"] = ok_all
    out["valid"] = (marker == MARKER) and ok_all
    if not out["valid"] and marker != MARKER:
        out["note"] = "no save (marker %04x, expected 0100)" % marker
        return out
    # field block
    f = 0x4E22
    fig0 = [u16(d, f + 0xBE + 2 * i) for i in range(6)]
    out["field"] = {
        "header": u16(d, f), "map_seg": "0x%04x" % u16(d, f + 2),
        "handler": "%04x:%04x" % (u16(d, f + 6), u16(d, f + 4)),
        "frame_counter": u16(d, f + 0x1A), "field_mode": u16(d, f + 0x20),
        "player_box": {"left": fig0[1], "top": fig0[2], "right": fig0[3], "bottom": fig0[4]},
    }
    # event block
    e = 0x6C38
    ev = [u16(d, e + 8 + 2 * i) for i in range(512)]
    out["event"] = {
        "script_seg": "0x%04x" % u16(d, e), "script_entry": u16(d, e + 2),
        "script_pos": "0x%04x" % u16(d, e + 4), "script_tmp": u16(d, e + 6),
        "locals": [u16(d, e + 0x408 + 2 * i) for i in range(10)],
        "nonzero_event_vars": {i: v for i, v in enumerate(ev) if v},
    }
    # party block
    p = 0x70EA
    out["party"] = {
        "restart_count": u16(d, p),
        "party_count": u16(d, p + 2),
        "members": [parse_char(d, p + 4 + 0xE2 * i) for i in range(u16(d, p + 2))],
        "stock_count": u16(d, p + 0x46E),
        "stock": [parse_char(d, p + 0x470 + 0xE2 * i) for i in range(u16(d, p + 0x46E))],
        "money": u16(d, p + 0xD44),
        "item_count": u16(d, p + 0xD46),
        "items": [u16(d, p + 0xD48 + 2 * i) for i in range(u16(d, p + 0xD46))],
    }
    return out


def fix_image(d: bytes) -> bytes:
    d = bytearray(d)
    if len(d) < SIZE:
        raise SystemExit("short image (%d bytes)" % len(d))
    for _, lo, n, cloc in BLOCKS:
        struct.pack_into("<H", d, cloc, checksum(bytes(d[lo:lo + n])))
    return bytes(d)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            fixed = fix_image(f.read())
        with open(argv[3], "wb") as f:
            f.write(fixed)
        print("wrote %s (checksums fixed)" % argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.stderr.write(__doc__ + "\n")
        raise SystemExit(2)
    for path in files:
        with open(path, "rb") as f:
            print(json.dumps(parse_save(f.read(), path), indent=2, ensure_ascii=False))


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
