#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of One Piece: Treasure Wars, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode One Piece Treasure Wars (Rev 1, WonderSwan) save images to JSON.

Usage:
  python3 parse_save.py <save file> [more files]   # raw .sram (32 KiB) or .ieep (2 KiB)
  python3 parse_save.py --fix <in> <out>            # rewrite checksum(s)

A cartridge SRAM image holds: magic, a shared header and 3 game slots.
An internal-EEPROM image holds the console shared-record area (this game's
12-byte record mirrors the shared header flags). Standard library only.
"""
import json
import struct
import sys

MAGIC = b"ONE-PIECE T_Wars"
SRAM_SIZE = 0x8000
IEEP_SIZE = 0x800

HDR_OFF, HDR_LEN = 0x20, 0x76          # check word + 0x74 bytes
SLOT_OFFS = (0x96, 0x5A4, 0xAB2)
SLOT_LEN = 0x50E


def checksum(body: bytes) -> int:
    """NOT of the 16-bit sum of all body bytes (code 4000:030c/033a)."""
    return (~sum(body)) & 0xFFFF


def slot_name(i: int) -> str:
    return ("slot0_island_start", "slot1_in_progress", "slot2_mode1")[i]


def parse_session(sess: bytes) -> dict:
    """0x89-byte session block (slot+0x2, RAM 06B0-0736)."""
    def u16(i):
        return struct.unpack_from("<H", sess, i)[0]

    return {
        "game_mode": sess[0x00],          # RAM 06B0
        "island_index": sess[0x01],       # RAM 06B1
        "sub_state": sess[0x02],          # RAM 06B2
        "flags_06b4": sess[0x04],         # RAM 06B4 bit flags
        "nibble_state_06b6": sess[0x06],  # RAM 06B6 low nibble tested
        "byte_06b7": sess[0x07],
        "index_06b8": sess[0x08],
        "byte_06c2": sess[0x12],
        "word_06ca": u16(0x1A),           # init FFFF; copied to acting_rec_ofs
        "byte_06cc": sess[0x1C],
        "byte_06ce": sess[0x1E],
        "anim_06cf": sess[0x1F],
        "byte_06d3": sess[0x23],
        "byte_06d4": sess[0x24],
        "byte_06d5": sess[0x25],
        "byte_06d6": sess[0x26],
        "pair_a_06da": sess[0x2A],        # always equals pair_b
        "pair_b_06de": sess[0x2E],        # always equals pair_a
        "rng_06e5": u16(0x35),
        "script_answer": u16(0x39),       # RAM 06E9: FFFF none, 1 yes
        "byte_06eb": sess[0x3B],
        "byte_06ec": sess[0x3C],
        "shuffle16_06fd": list(sess[0x4D:0x5D]),   # permutation of 0..15
        "mask4_070f": [list(sess[i:i + 4]) for i in (0x5F, 0x63, 0x67, 0x6B)],
        "byte_0721": sess[0x71],
        "byte_0723": sess[0x73],
        "byte_0725": sess[0x75],
        "turn_count": u16(0x7F),          # RAM 072F: 0 = first turn
        "acting_rec_ofs": u16(0x83),      # RAM 0733: record offset from 0739
        "byte_0734": sess[0x84],
        "setting_copy_0735": sess[0x85],  # copy of RAM 0112
        "byte_0736": sess[0x86],
    }


def parse_record(rec: bytes) -> dict:
    """One 0x70-byte character record (5 per slot, RAM 0739...)."""
    def u16(i):
        return struct.unpack_from("<H", rec, i)[0]

    return {
        "turn_order": rec[0x00],   # mirrors turn_order table
        "char_id": rec[0x01],      # mirrors char_ids table
        "hp": rec[0x02],           # guessed: HP-like, 0x38 player / 0x24 others
        "ap": rec[0x04],           # guessed: matches AP:N display
        "lp": rec[0x06],           # guessed: matches LP:N display
        "rp": rec[0x08],           # guessed: matches RP:N display
        "word_0a": u16(0x0A),
        "pos_x": u16(0x32),        # pixel coords (writer 5000:1dca..)
        "pos_y": u16(0x34),
        "pos_x2": u16(0x36),
        "pos_y2": u16(0x38),
        "square": u16(0x3A),       # board square index (guessed)
        "byte_3c": rec[0x3C],
        "byte_43": rec[0x43],
        "steps_left": rec[0x4A],   # matches あとNN歩 display
        "byte_4c": rec[0x4C],
        "move_total_52": rec[0x52],
        "byte_53": rec[0x53],
        "byte_56": rec[0x56],
        "byte_5a": rec[0x5A],
        "byte_5b": rec[0x5B],
        "counter_5d": rec[0x5D],
        "flags_5e": rec[0x5E],
        "byte_62": rec[0x62],
        "byte_63": rec[0x63],
        "raw": rec.hex(),
    }


def parse_slot(body: bytes, idx: int) -> dict:
    stored = struct.unpack_from("<H", body, 0)[0]
    calc = checksum(body[2:])
    empty_marker = (calc + 1) & 0xFFFF == stored
    ok = stored == calc
    out = {
        "name": slot_name(idx),
        "offset": f"0x{SLOT_OFFS[idx]:04x}",
        "check_stored": f"{stored:04x}",
        "check_calc": f"{calc:04x}",
        "checksum_ok": ok,
        "empty": (not ok) and empty_marker and all(b == 0 for b in body[2:]),
    }
    if out["empty"]:
        return out
    out["session"] = parse_session(body[2:2 + 0x89])
    base = 0x8B
    out["characters"] = [parse_record(body[base + r * 0x70:base + (r + 1) * 0x70])
                         for r in range(5)]
    out["area_0a97_zero"] = all(b == 0 for b in body[0x2C1:0x2C1 + 0x5A])
    out["map_table"] = body[0x31B:0x31B + 0x100].hex()
    out["board_marks"] = [body[i:i + 16].hex()
                          for i in range(0x41B, 0x41B + 0x40, 16)]
    out["turn_order"] = list(body[0x45B:0x45B + 5])
    out["char_ids"] = list(body[0x460:0x460 + 5])
    out["sysword_lo_0680"] = body[0x465]
    out["sysword_hi_0681"] = body[0x466]
    out["area_0bba_zero"] = all(b == 0 for b in body[0x467:0x467 + 0xA7])
    return out


def parse_sram(d: bytes) -> dict:
    magic_ok = d[0x10:0x20] == MAGIC
    hdr = d[HDR_OFF:HDR_OFF + HDR_LEN]
    stored = struct.unpack_from("<H", hdr, 0)[0]
    calc = checksum(hdr[2:])
    header_ok = stored == calc
    flags = list(d[0x32:0x38])
    return {
        "medium": "cart SRAM",
        "size": len(d),
        "magic": d[0x10:0x20].decode("ascii", "replace"),
        "magic_ok": magic_ok,
        "header": {
            "check_stored": f"{stored:04x}",
            "check_calc": f"{calc:04x}",
            "checksum_ok": header_ok,
            "flags_0a91": [f"{b:02x}" for b in flags],
            "flag_island_started": bool(flags[1] & 0x80),
            "unlocks_0d7c": [f"{b:02x}" for b in d[0x92:0x96]],
        },
        "slots": [parse_slot(d[o:o + SLOT_LEN], i)
                  for i, o in enumerate(SLOT_OFFS)],
    }


def parse_ieep(d: bytes) -> dict:
    order = list(d[0x00:0x07])
    try:
        pos = order.index(0)
    except ValueError:
        pos = None
    rec = {
        "id": f"{d[0x0C]:02x}{d[0x0D]:02x}",
        "game": f"{d[0x0E]:02x}",
        "flags_0a91": [f"{b:02x}" for b in d[0x0F:0x18]],
    }
    present = d[0x0C] == 0x01 and d[0x0D] == 0x01 and d[0x0E] == 0x1E
    return {
        "medium": "internal EEPROM",
        "size": len(d),
        "shared_order": order,
        "this_game_slot": pos,
        "record": rec,
        "record_present": present,
    }


def parse_file(path: str) -> dict:
    d = open(path, "rb").read()
    if len(d) == SRAM_SIZE or len(d) > 0xFC0:
        out = parse_sram(d)
        out["valid"] = bool(out["magic_ok"] and
                            out["header"]["checksum_ok"])
    elif len(d) == IEEP_SIZE:
        out = parse_ieep(d)
        out["valid"] = out["record_present"]
    else:
        out = {"error": f"unexpected size {len(d)}", "valid": False}
    out["file"] = path
    print(json.dumps(out, indent=1))
    return out


def fix_file(src: str, dst: str) -> None:
    d = bytearray(open(src, "rb").read())
    if len(d) < 0xFC0:
        raise SystemExit("fix expects a 32 KiB SRAM image")
    hdr = d[HDR_OFF:HDR_OFF + HDR_LEN]
    struct.pack_into("<H", d, HDR_OFF, checksum(hdr[2:]))
    for o in SLOT_OFFS:
        body = bytes(d[o:o + SLOT_LEN])
        if all(b == 0 for b in body[2:]):
            struct.pack_into("<H", d, o, 0x0000)  # empty marker = ~0+1
        else:
            struct.pack_into("<H", d, o, checksum(body[2:]))
    open(dst, "wb").write(bytes(d))
    print(f"fixed checksums: {src} -> {dst}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_file(argv[2], argv[3])
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        raise SystemExit(__doc__.strip().splitlines()[2:5])
    for path in argv[1:]:
        if path == "--fix":
            raise SystemExit("usage: parse_save.py --fix <in> <out>")
        parse_file(path)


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
