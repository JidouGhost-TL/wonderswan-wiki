#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of SD Gundam G Generation - Gather Beat (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parse SD Gundam G Generation - Gather Beat (WonderSwan) cartridge SRAM.

Usage: python3 parse_save.py <save file> [more files]
       python3 parse_save.py --fix <in> <out>   (rewrite checksums)

Decodes the 32 KiB SRAM image: three 0x1000-byte save slots at
0x5000/0x6000/0x7000. See save.h for the layout.
Standard library only, Python 3.11+.
"""

import json
import struct
import sys

SLOT_BASES = (0x5000, 0x6000, 0x7000)
SLOT_SIZE = 0x1000


def crc16_x25(data: bytes) -> int:
    """CRC-16/X-25 (reflected poly 0x8408, init 0xFFFF, xorout 0xFFFF)."""
    c = 0xFFFF
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return (~c) & 0xFFFF


def u8(d, o):
    return d[o]


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def parse_map_unit(rec: bytes) -> dict:
    fl = struct.unpack_from("<H", rec, 0x1F)[0]
    return {
        "unit_id": rec[0],
        "x": rec[1],
        "y": rec[2],
        "pilot_char_id": rec[3],
        "field_04": rec[4],
        "field_05": rec[5],
        "field_06": rec[6],
        "spawn_flags": rec[7],
        "field_08": rec[8],
        "field_09": rec[9],
        "link_0a": rec[0x0A],
        "field_0b": rec[0x0B],
        "field_0c": rec[0x0C],
        "reserved_0d_0f": rec[0x0D:0x10].hex(),
        "ammo": list(rec[0x10:0x14]),
        "reserved_14_15": rec[0x14:0x16].hex(),
        "field_16": rec[0x16],
        "reserved_17_19": rec[0x17:0x1A].hex(),
        "move_range_guess": rec[0x1A],
        "reserved_1b_1c": rec[0x1B:0x1D].hex(),
        "hp": struct.unpack_from("<H", rec, 0x1D)[0],
        "flags": fl,
        "free": bool(fl & 0x8000),
        "deployed": bool(fl & 0x4000),
        "destroyed": bool(fl & 0x0008),
        "enemy_side": bool(fl & 0x0002),
        "flags2": struct.unpack_from("<H", rec, 0x21)[0],
        "last_battle_damage": struct.unpack_from("<H", rec, 0x23)[0],
        "field_25": struct.unpack_from("<H", rec, 0x25)[0],
        "field_27": struct.unpack_from("<H", rec, 0x27)[0],
        "field_29": rec[0x29],
        "field_2a": rec[0x2A],
        "field_2b": struct.unpack_from("<H", rec, 0x2B)[0],
        "field_2d": struct.unpack_from("<H", rec, 0x2D)[0],
        "link_index": struct.unpack_from("<H", rec, 0x2F)[0],
        "link_kind": struct.unpack_from("<H", rec, 0x31)[0],
    }


def parse_battle_slot(d: bytes, base: int) -> dict:
    o = base
    magic = d[o:o + 2]
    turn = d[o + 3]
    crc_stored = u16(d, o + 0xFFE)
    crc_calc = crc16_x25(d[o + 2:o + 0xFFE])
    out = {
        "slot_offset": f"0x{base:04X}",
        "magic": magic.decode("ascii", "replace"),
        "stage": d[o + 2],
        "turn": turn,
        "layout": "battle" if turn != 0 else "between-stages",
        "owned_unit_count": u16(d, o + 4),
        "supply_points": u32(d, o + 6),
        "stage_bonus_b": u32(d, o + 0x0A),
        "checksum_stored": f"0x{crc_stored:04X}",
        "checksum_computed": f"0x{crc_calc:04X}",
        "checksum_ok": crc_stored == crc_calc,
        "valid": magic == b"GV" and crc_stored == crc_calc,
    }
    if turn == 0:
        out["note"] = "between-stages short layout (two 0x800 copies); full decode not implemented"
        copies = []
        for cbase in (o, o + 0x800):
            st = u16(d, cbase + 0x7FE)
            cc = crc16_x25(d[cbase + 2:cbase + 0x7FE])
            copies.append({"magic": d[cbase:cbase + 2].decode("ascii", "replace"),
                           "checksum_ok": st == cc})
        out["copies"] = copies
        out["valid"] = any(c["checksum_ok"] and c["magic"] == "GV" for c in copies)
        return out
    # battle layout
    units = []
    for r in range(58):
        rec = d[o + 0x0E + r * 0x33:o + 0x0E + (r + 1) * 0x33]
        u = parse_map_unit(rec)
        u["record"] = r
        units.append(u)
    out["map_units_used"] = sum(1 for u in units if not u["free"])
    out["map_units"] = [u for u in units if not u["free"]]
    n_own = out["owned_unit_count"]
    owned = []
    for i in range(min(n_own, 64)):
        e = d[o + 0xB9C + i * 8:o + 0xB9C + (i + 1) * 8]
        owned.append({"index": i, "kind": e[0], "level": e[1],
                      "pilot_index": None if e[2] == 0xFF else e[2],
                      "status": e[3], "reserved_unit": bool(e[3] & 0x80),
                      "level_scaled": bool(e[3] & 0x40),
                      "experience": struct.unpack_from("<I", e, 4)[0]})
    out["owned_units"] = owned
    n_ch = u16(d, o + 0xD9C)
    out["character_count"] = n_ch
    chars = []
    for i in range(min(n_ch, 128)):
        e = d[o + 0xD9E + i * 3:o + 0xD9E + (i + 1) * 3]
        chars.append({"index": i, "char_id": e[0],
                      "assigned_unit": None if e[1] == 0xFF else e[1],
                      "group_id": None if e[2] == 0xFF else e[2]})
    out["characters"] = chars
    n_gr = d[o + 0xFCE]
    out["group_count"] = n_gr
    groups = []
    for i in range(min(n_gr, 4)):
        e = d[o + 0xF1E + i * 9:o + 0xF1E + (i + 1) * 9]
        groups.append({"index": i, "group_id": e[0], "field_01": e[1],
                       "member_count": e[2],
                       "ship_owned_index": None if e[3] == 0xFF else e[3],
                       "members": list(e[4:9])})
    out["groups"] = groups
    out["item_stocks"] = list(d[o + 0xF42:o + 0xF42 + 0x2C])
    out["progress_flags"] = d[o + 0xF6E:o + 0xF6E + 0x60].hex()
    out["map_view_x"] = d[o + 0xFCF]
    out["map_view_y"] = d[o + 0xFD0]
    out["cursor_x"] = d[o + 0xFD1]
    out["map_cursor_y"] = d[o + 0xFD2]
    n_lc = d[o + 0xFD3]
    out["list_c_count"] = n_lc
    out["list_c"] = list(d[o + 0xFD4:o + 0xFD4 + 15][:n_lc])
    out["stage_supply_earnings"] = u32(d, o + 0xFE3)
    out["avg_level"] = u16(d, o + 0xFE7)
    out["cleared_mark"] = d[o + 0xFE9]
    out["scenario_mode"] = d[o + 0xFEA]
    name = bytes(d[o + 0xFEB:o + 0xFEB + 0x10])
    out["entry_name_raw"] = name.hex()
    out["unused"] = d[o + 0xFFB:o + 0xFFE].hex()
    return out


def parse_file(path: str) -> dict:
    with open(path, "rb") as f:
        d = f.read()
    if len(d) < 0x8000:
        return {"file": path, "error": f"too small ({len(d)} bytes, need 32768)",
                "valid": False, "checksum_ok": False}
    slots = []
    for base in SLOT_BASES:
        if d[base:base + 2] == b"\x00\x00" and d[base + 2:base + 0x1000] == bytes(0xFFE):
            slots.append({"slot_offset": f"0x{base:04X}", "magic": "",
                          "empty": True, "valid": False, "checksum_ok": False})
        else:
            s = parse_battle_slot(d, base)
            s["checksum_ok"] = s["checksum_ok"]
            slots.append(s)
    any_valid = any(s.get("valid") for s in slots)
    return {"file": path, "slots": slots, "valid": any_valid,
            "checksum_ok": all(s.get("checksum_ok", True) for s in slots
                               if not s.get("empty"))}


def fix_file(inp: str, outp: str) -> None:
    with open(inp, "rb") as f:
        d = bytearray(f.read())
    for base in SLOT_BASES:
        if d[base:base + 2] in (b"GV", b"ST"):
            turn = d[base + 3]
            if turn == 0:
                for cbase in (base, base + 0x800):
                    c = crc16_x25(bytes(d[cbase + 2:cbase + 0x7FE]))
                    struct.pack_into("<H", d, cbase + 0x7FE, c)
            else:
                c = crc16_x25(bytes(d[base + 2:base + 0xFFE]))
                struct.pack_into("<H", d, base + 0xFFE, c)
    with open(outp, "wb") as f:
        f.write(d)


def main(argv):
    if len(argv) >= 2 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in> <out>", file=sys.stderr)
            return 2
        fix_file(argv[2], argv[3])
        print(f"checksums rewritten: {argv[2]} -> {argv[3]}")
        return 0
    if len(argv) < 2:
        print(__doc__.strip().splitlines()[0], file=sys.stderr)
        print("usage: parse_save.py <save file> [more files] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    results = [parse_file(p) for p in argv[1:]]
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
