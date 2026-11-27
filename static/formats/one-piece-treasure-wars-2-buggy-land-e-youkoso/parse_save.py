#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of One Piece: Treasure Wars 2: Buggy Land e Youkoso, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parse One Piece Treasure Wars 2 (Buggy Land) cart-SRAM saves.

Usage:
  python3 parse_save.py save.sram            # pretty JSON to stdout
  python3 parse_save.py save.sram --fix      # refused: --fix needs -o <new file>
  python3 parse_save.py save.sram --fix -o out.sram  # write fixed copy

Stdlib only, Python 3.11. Exit 0 when the image is valid, 1 otherwise
(--fix re-parses after repair, so it exits 0 when the repair succeeds).
"""
import argparse
import json
import struct
import sys

MAGIC = b"- OnePiece TW2 -"
BLOCKS = {  # name -> (offset, length)
    "header": (0x20, 0x9C),
    "A0": (0xBC, 0xABF),
    "A1": (0xB7B, 0xABF),
    "B0": (0x163A, 0xA89),
    "B1": (0x20C3, 0xA89),
}
SRAM_SIZE = 0x8000


def checksum(data: bytes) -> int:
    """NOT16(sum of bytes), 16-bit wrap -- matches 4000:00bc/008e."""
    return (~sum(data)) & 0xFFFF


def u16(d: bytes, o: int) -> int:
    return struct.unpack_from("<H", d, o)[0]


def hx(d: bytes) -> str:
    return d.hex()


def nonzero(d: bytes) -> int:
    return sum(1 for b in d if b)


def parse_session(d: bytes, o: int) -> dict:
    return {
        "mode": d[o],
        "resume_a": d[o + 1],
        "resume_b": d[o + 2],
        "misc": d[o + 3],
        "unk06": d[o + 6],
        "counter": d[o + 7],
        "db8": u16(d, o + 8),
        "cnt_a": d[o + 0x0A],
        "cnt_b": d[o + 0x0B],
        "unk0e": d[o + 0x0E],
        "phase": d[o + 0x0F],
        "flags": u16(d, o + 0x10),
        "dc2": d[o + 0x12],
        "dc3": d[o + 0x13],
        "const14_17": hx(d[o + 0x14:o + 0x18]),
        "unk1b": d[o + 0x1B],
        "step_cur": u16(d, o + 0x1C),
        "step_prev": u16(d, o + 0x1E),
        "tail": hx(d[o + 0x24:o + 0x26]),
    }


def parse_char(d: bytes, o: int) -> dict:
    return {
        "char_id": d[o],
        "roster": hx(d[o + 1:o + 4]),
        "hp_base": d[o + 4], "tp_base": d[o + 5],
        "hp_cur": d[o + 6], "tp_cur": d[o + 7],
        "hp_max": d[o + 8], "tp_max": d[o + 9],
        "pair_ab": hx(d[o + 0x0A:o + 0x0C]),
        "active": d[o + 0x0C],
        "board_pos": d[o + 0x0E],
        "unk0f": d[o + 0x0F],
        "controller": d[o + 0x10],  # 1 human, 0xFF CPU, 0 unused
        "slot_num": d[o + 0x11],
        "ram_ptr": u16(d, o + 0x19),
        "body_nonzero": nonzero(d[o + 0x1B:o + 0xF3]),
        "body": hx(d[o + 0x1B:o + 0xF3]),
    }


def parse_slot_a(d: bytes, base: int) -> dict:
    in_use = u16(d, base + 2)
    chars = [parse_char(d, base + 0x2A + i * 0xF3) for i in range(7)]
    log = d[base + 0xA1F:base + 0xA1F + 0xA0]
    recs = [hx(log[i:i + 4]) for i in range(0, 0xA0, 4) if any(log[i:i + 4])]
    return {
        "in_use": in_use,
        "session": parse_session(d, base + 4),
        "chars": chars,
        "board_step": d[base + 0x6CF],
        "board": hx(d[base + 0x6CF:base + 0x6CF + 0x98]),
        "prog_copy_nonzero": nonzero(d[base + 0x767:base + 0x767 + 0x60]),
        "ext1": hx(d[base + 0x7C7:base + 0x7C7 + 0x10]),
        "ext2": hx(d[base + 0x7D7:base + 0x7D7 + 0x28]),
        "map1_nonzero": nonzero(d[base + 0x7FF:base + 0x8FF]),
        "map2_nonzero": nonzero(d[base + 0x8FF:base + 0x9FF]),
        "map2": hx(d[base + 0x8FF:base + 0x9FF]),
        "ev_flags": hx(d[base + 0x9FF:base + 0x9FF + 0x20]),
        "ev_log_records": recs,
    }


def parse_slot_b(d: bytes, base: int) -> dict:
    in_use = u16(d, base + 2)
    chars = [parse_char(d, base + 0x2C + i * 0xF3) for i in range(7)]
    log = d[base + 0x9E9:base + 0x9E9 + 0xA0]
    recs = [hx(log[i:i + 4]) for i in range(0, 0xA0, 4) if any(log[i:i + 4])]
    return {
        "in_use": in_use,
        "sys_word": u16(d, base + 4),
        "session": parse_session(d, base + 6),
        "chars": chars,
        "board": hx(d[base + 0x6D1:base + 0x6D1 + 0x98]),
        "prog_copy_nonzero": nonzero(d[base + 0x769:base + 0x769 + 0x60]),
        "map1_nonzero": nonzero(d[base + 0x7C9:base + 0x7C9 + 0x100]),
        "map2_nonzero": nonzero(d[base + 0x8C9:base + 0x8C9 + 0x100]),
        "ev_flags": hx(d[base + 0x9C9:base + 0x9C9 + 0x20]),
        "ev_log_records": recs,
    }


def parse_image(raw: bytes, name: str) -> dict:
    if len(raw) < SRAM_SIZE:
        raw = raw + b"\x00" * (SRAM_SIZE - len(raw))
    d = bytes(raw[:SRAM_SIZE])
    magic = d[0x10:0x20]
    checks = {}
    for bname, (off, ln) in BLOCKS.items():
        stored = u16(d, off)
        calc = checksum(d[off + 2:off + ln])
        checks[bname] = {"stored": f"{stored:04X}", "computed": f"{calc:04X}",
                         "checksum_ok": stored == calc}
    magic_ok = magic == MAGIC
    all_ok = all(c["checksum_ok"] for c in checks.values())
    a1_in_use = u16(d, 0xB7B + 2) != 0
    return {
        "file": name,
        "size": len(raw),
        "magic_text": magic.decode("ascii", "replace"),
        "magic_ok": magic_ok,
        "checks": checks,
        "valid": bool(magic_ok and all_ok),
        "has_continue": bool(magic_ok and all_ok and a1_in_use),
        "header": {
            "shuffle": hx(d[0x32:0x50]),
            "progress": hx(d[0x50:0xB0]),
            "sys": hx(d[0xB0:0xBC]),
        },
        "A0": parse_slot_a(d, 0xBC),
        "A1": parse_slot_a(d, 0xB7B),
        "B0": parse_slot_b(d, 0x163A),
        "B1": parse_slot_b(d, 0x20C3),
    }


def fix_image(raw: bytes) -> bytes:
    """Return image with all five block checksums recomputed."""
    buf = bytearray(raw[:SRAM_SIZE])
    if len(buf) < SRAM_SIZE:
        buf += b"\x00" * (SRAM_SIZE - len(buf))
    for off, ln in BLOCKS.values():
        struct.pack_into("<H", buf, off, checksum(bytes(buf[off + 2:off + ln])))
    return bytes(buf)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Parse TW2 Buggy Land SRAM saves.")
    ap.add_argument("sram", help="input .sram image (32 KiB)")
    ap.add_argument("--fix", action="store_true",
                    help="rewrite block checksums (written to the -o file)")
    ap.add_argument("-o", "--output", help="output path for --fix (required; must not be the input file)")
    args = ap.parse_args(argv)
    with open(args.sram, "rb") as f:
        raw = f.read()
    rep = parse_image(raw, args.sram)
    if args.fix:
        fixed = fix_image(raw)
        with open(args.output or args.sram, "wb") as f:
            f.write(fixed)
        rep = parse_image(fixed, args.output or args.sram)
        rep["repaired"] = True
    print(json.dumps(rep, indent=2))
    return 0 if rep["valid"] else 1


def _refuse_same_file_fix(args):
    """--fix never overwrites the input save: refuse when the output is the input file."""
    import os
    if "--fix" not in args:
        return
    dst, rest, i = None, [], 0
    while i < len(args):
        a = args[i]
        if a in ("-o", "--output") and i + 1 < len(args):
            dst, i = args[i + 1], i + 2
            continue
        if a.startswith("--output="):
            dst = a[len("--output="):]
        elif not a.startswith("-"):
            rest.append(a)
        i += 1
    if not rest:
        return
    src = rest[0]
    if dst is None:
        raise SystemExit("parse_save.py: refusing --fix without -o: name a new output file and keep "
                         "the original save")
    same = os.path.realpath(src) == os.path.realpath(dst)
    if not same and os.path.exists(src) and os.path.exists(dst):
        same = os.path.samefile(src, dst)
    if same:
        raise SystemExit(f"parse_save.py: refusing --fix: the output {dst!r} is the input file; "
                         "write to a new file and keep the original save")


if __name__ == "__main__":
    _refuse_same_file_fix(__import__("sys").argv[1:])


if __name__ == "__main__":
    sys.exit(main())
