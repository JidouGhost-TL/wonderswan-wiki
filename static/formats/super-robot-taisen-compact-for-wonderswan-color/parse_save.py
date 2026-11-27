#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Super Robot Taisen Compact (WonderSwan Color, Japan), from
# the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Super Robot Taisen Compact (WonderSwan Color) cartridge-SRAM image.

Usage:
  python3 parse_save.py <save.sram> [more.sram ...]
  python3 parse_save.py --fix <in.sram> <out.sram>   # refresh checksum(s)

Layout: see save.h. Checksums (code d000:b3c2 / c000:7230): 16-bit sum of
little-endian words; slot/global loop sums ceil((end-start-0x10)/16) 16-byte
chunks, record loop sums 17 words at the record start.
"""
import json
import struct
import sys

SIZE = 0x8000
MAGIC = 0x7B
EMPTY = 0xFFFF

GLOBAL_START, GLOBAL_MARK_END = 0x33EB, 0x742A
SLOTS = [  # (data_start, mark_addr)
    (0x33EB, 0x53C0),
    (0x53C4, 0x63A5),
    (0x63A9, 0x738A),
]
RECORDS = [0x738E, 0x73B5, 0x73DC, 0x7403]  # data starts; mark=+35, cksum=+37


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def blocksum(d, start, end_excl):
    """Exact d000:b3c2 loop: do {sum 8 words; bx+=16} while bx < end-start-0x10."""
    bound = end_excl - start - 0x10
    s, bx = 0, 0
    while True:
        for k in range(0, 16, 2):
            s = (s + u16(d, start + bx + k)) & 0xFFFF
        bx += 16
        if bx >= bound:
            break
    return s


def recordsum(d, start):
    """Exact c000:7230 loop for records: 17 words at record start."""
    return sum(u16(d, start + 2 * i) for i in range(17)) & 0xFFFF


def letter_text(raw):
    """Letter code: 0x00 terminator, 0x0B..0x24 = A..Z. Returns (str, raw_hex)."""
    out = []
    for b in raw:
        if b == 0:
            break
        if 0x0B <= b <= 0x24:
            out.append(chr(ord("A") + b - 0x0B))
        else:
            out.append("\\x%02x" % b)
    return "".join(out)


def decode_robot(r):
    return {
        "active": r[0],
        "robot_no": r[1],
        "form": r[2],
        "unk03": r[3:10].hex(),
        "pilot_no": r[10],
        "partners": [b for b in r[11:16]],
        "one": r[16],
    }


def decode_pilot(r):
    return {
        "flags": r[0],
        "robot_id": struct.unpack("<H", r[1:3])[0],
        "pilot_no": r[3],
        "exp": r[4] | (r[5] << 8) | (r[6] << 16),
        "unk07": r[7],
        "group": r[8],
    }


def decode_campaign(d, base):
    g = lambda o: base + o  # noqa: E731
    robots = [decode_robot(d[g(0x40) + 17 * i: g(0x40) + 17 * i + 17])
              for i in range(96)]
    pilots = [decode_pilot(d[g(0x86B) + 9 * i: g(0x86B) + 9 * i + 9])
              for i in range(80)]
    t3053 = list(struct.unpack_from("<448H", d, g(0xBC2)))
    return {
        "funds": u32(d, g(0x00)),
        "funds_total": u32(d, g(0x04)),
        "counter_240": u16(d, g(0x08)),
        "story": d[g(0x0A): g(0x0A) + 32].hex(),
        "tag": letter_text(d[g(0x2A): g(0x2A) + 16]),
        "tag_raw": d[g(0x2A): g(0x2A) + 16].hex(),
        "var_94b": u16(d, g(0x3A)),
        "vars_94d": [d[g(0x3C) + i] for i in range(4)],
        "robots": robots,
        "pilots": pilots,
        "table_3053": t3053,
        "table_33d3": d[g(0xF42): g(0xF42) + 20].hex(),
        "table_0ec9": d[g(0xF56): g(0xF56) + 136].hex(),
        "team_mask": d[g(0xFDE)],
        "var_1e1": u16(d, g(0xFDF)),
    }


def decode_slot0(d):
    units = []
    for i in range(54):
        r = d[0x3463 + 58 * i: 0x3463 + 58 * i + 58]
        units.append({"raw": r.hex()})
    mpilots = []
    for i in range(64):
        r = d[0x409F + 14 * i: 0x409F + 14 * i + 14]
        mpilots.append({
            "side": r[0], "unk01": r[1], "pilot_no": r[2], "unk03": r[3],
            "exp": r[4] | (r[5] << 8) | (r[6] << 16),
            "sp": r[7], "unk08": r[8:14].hex(),
        })
    # campaign part of slot 0 lives at scattered offsets; reuse slot-N layout
    # by decoding fields individually.
    robots = [decode_robot(d[0x441F + 17 * i: 0x441F + 17 * i + 17])
              for i in range(96)]
    pilots = [decode_pilot(d[0x4C4A + 9 * i: 0x4C4A + 9 * i + 9])
              for i in range(80)]
    return {
        "funds": u32(d, 0x33EB),
        "funds_total": u32(d, 0x33EF),
        "funds_at_map_start": u32(d, 0x33F3),
        "turn": u16(d, 0x33F7),
        "turn_displayed": u16(d, 0x33F7) + 1,
        "map_state": u16(d, 0x33F9),
        "var_242": u16(d, 0x33FB),
        "map_event_flags": d[0x33FD:0x341D].hex(),
        "cursor_row": d[0x341D],
        "cursor_col": d[0x341E],
        "map_vars_17b": list(struct.unpack_from("<6H", d, 0x341F)),
        "counter_240": u16(d, 0x342B),
        "story": d[0x342D:0x344D].hex(),
        "tag": letter_text(d[0x344D:0x345D]),
        "tag_raw": d[0x344D:0x345D].hex(),
        "var_94b": u16(d, 0x345D),
        "vars_94d": [d[0x345F + i] for i in range(4)],
        "map_units": units,
        "map_pilots": mpilots,
        "robots": robots,
        "pilots": pilots,
        "table_3053": list(struct.unpack_from("<448H", d, 0x4FA1)),
        "table_33d3": d[0x5321:0x5335].hex(),
        "table_0ec9": d[0x5335:0x53BD].hex(),
        "team_mask": d[0x53BD],
        "var_1e1": u16(d, 0x53BE),
    }


def parse_image(d, name):
    if len(d) != SIZE:
        return {"file": name, "error": "expected %d bytes, got %d"
                % (SIZE, len(d))}
    magic, magic_copy = u16(d, 0x33E7), u16(d, 0x742A)
    g_stored, g_copy = u16(d, 0x33E9), u16(d, 0x742C)
    g_calc = blocksum(d, GLOBAL_START, GLOBAL_MARK_END)
    global_ok = (g_stored == g_calc and g_copy == g_calc)
    out = {
        "file": name,
        "magic": magic,
        "magic_copy": magic_copy,
        "global_checksum_stored": g_stored,
        "global_checksum_copy": g_copy,
        "global_checksum_calc": g_calc,
        "global_checksum_ok": global_ok,
        "slots": [],
        "records": [],
    }
    for n, (start, mark) in enumerate(SLOTS):
        m = u16(d, mark)
        stored = u16(d, mark + 2)
        calc = blocksum(d, start, mark)
        used = (m == MAGIC)
        body = decode_slot0(d) if n == 0 else decode_campaign(d, start)
        body.update({
            "slot": n,
            "used": used,
            "mark": m,
            "checksum_stored": stored,
            "checksum_calc": calc,
            "checksum_ok": (stored == calc),
        })
        out["slots"].append(body)
    for n, rs in enumerate(RECORDS):
        m = u16(d, rs + 35)
        stored = u16(d, rs + 37)
        calc = recordsum(d, rs)
        out["records"].append({
            "record": n,
            "used": (m == MAGIC),
            "mark": m,
            "data_a": d[rs:rs + 26].hex(),
            "data_b": d[rs + 26:rs + 35].hex(),
            "checksum_stored": stored,
            "checksum_calc": calc,
            "checksum_ok": (stored == calc),
        })
    out["valid"] = (magic == MAGIC and magic_copy == MAGIC and global_ok)
    return out


def fix_image(d):
    """Refresh checksums: used slots/records + global pair. Returns new bytes."""
    if len(d) != SIZE:
        raise ValueError("expected %d bytes, got %d" % (SIZE, len(d)))
    d = bytearray(d)
    for start, mark in SLOTS:
        if u16(d, mark) == MAGIC:
            struct.pack_into("<H", d, mark + 2, blocksum(d, start, mark))
    for rs in RECORDS:
        if u16(d, rs + 35) == MAGIC:
            struct.pack_into("<H", d, rs + 37, recordsum(d, rs))
    g = blocksum(d, GLOBAL_START, GLOBAL_MARK_END)
    struct.pack_into("<H", d, 0x33E9, g)
    struct.pack_into("<H", d, 0x742C, g)
    return bytes(d)


def main(args):
    if len(args) == 4 and args[1] == "--fix":
        data = open(args[2], "rb").read()
        open(args[3], "wb").write(fix_image(data))
        print(json.dumps({"fixed": args[3]}, indent=2))
        return 0
    files = [a for a in args[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in args[1:]):
        sys.stderr.write(__doc__ + "\n")
        return 2 if files else 0
    results = []
    for f in files:
        try:
            results.append(parse_image(open(f, "rb").read(), f))
        except OSError as e:
            results.append({"file": f, "error": str(e)})
    try:
        print(json.dumps(results[0] if len(results) == 1 else results, indent=2))
    except BrokenPipeError:
        pass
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
