#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of SD Gundam - Emotional Jam, WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode SD Gundam - Emotional Jam WonderSwan cart-SRAM saves.

Standard library only, Python 3.11+.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

There is no checksum. --fix does nothing to the save data: it copies all
bytes unchanged, including invalid markers or inconsistent backup records.
Decode the file without --fix to inspect its validity. No repair is performed.

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SRAM_SIZE = 0x8000
RESUME_MAGIC = bytes([0xBA, 0xDD, 0xC3, 0xA8, 0xC6, 0xAD, 0xB0, 0xA5, 0x4F, 0x4B])
FORMAT_SIG = bytes([0x53, 0x44, 0xB6, 0xDE, 0xDD, 0xC0, 0xDE, 0xD1, 0xA5, 0xB4,
                    0xD3, 0xB0, 0xBC, 0xAE, 0xC5, 0xD9, 0xBC, 0xDE, 0xAC, 0xD1])
# 17 entry-record byte offsets (ROM e000:c9ff) plus end marker.
ENTRY_OFFS = [0x00, 0x2E, 0x60, 0x90, 0xB8, 0xDC, 0xF4, 0x106, 0x116, 0x13C,
              0x152, 0x166, 0x172, 0x182, 0x194, 0x1A8, 0x1B8, 0x1C8]


def j0201(raw: bytes) -> str:
    """Decode JIS X 0201 bytes (ASCII + half-width katakana) to Unicode."""
    out = []
    for b in raw:
        if b < 0x80:
            out.append(chr(b))
        elif 0xA1 <= b <= 0xDF:
            out.append(chr(0xFF61 + (b - 0xA1)))
        else:
            out.append(f"\\x{b:02x}")
    return "".join(out)


def u16(d: bytes, off: int) -> int:
    return struct.unpack_from("<H", d, off)[0]


def parse_sram(d: bytes) -> dict:
    assert len(d) == SRAM_SIZE, f"need {SRAM_SIZE} bytes, got {len(d)}"
    magic = d[0x5E60:0x5E6A]
    sig = d[0x7FEC:0x8000]
    resume_valid = magic == RESUME_MAGIC
    format_valid = sig == FORMAT_SIG
    live1 = d[0x0000:0x1000]
    copy1 = d[0x6200:0x7200]
    live2 = d[0x1800:0x2100]
    copy2 = d[0x7200:0x7B00]

    side_count = d[0x63FC]
    bounds = list(d[0x6415:0x6415 + side_count + 1]) if side_count <= 8 else []

    units = []
    for r in range(160):
        o = 0x6800 + r * 16
        rec = d[o:o + 16]
        units.append({
            "active": rec[0],
            "status_flags": rec[2],
            "hp_word": struct.unpack_from("<H", rec, 5)[0],
            "byte08": rec[8],
            "raw": rec.hex(),
        })

    income = []
    for r in range(7):
        o = 0x6184 + r * 16
        rec = d[o:o + 16]
        income.append({"type": rec[0], "type_meaning":
                       "+" if rec[0] == 0x2B else ("-" if rec[0] == 0x2D else
                       ("unused" if rec[0] == 0 else "unknown")),
                       "owner_side": rec[5], "sram_idx": list(rec[8:12]),
                       "raw": rec.hex()})
    rec7 = d[0x61F4:0x6200]  # only 12 bytes saved (RAM 0x0E00-0x0E03 lost)
    income.append({"type": rec7[0], "type_meaning":
                   "+" if rec7[0] == 0x2B else ("-" if rec7[0] == 0x2D else
                   ("unused" if rec7[0] == 0 else "unknown")),
                   "owner_side": rec7[5], "sram_idx": list(rec7[8:12]),
                   "truncated": True, "raw": rec7.hex()})

    sprites = []
    for r in range(24):
        o = 0x6000 + r * 16
        sprites.append({"raw": d[o:o + 16].hex()})

    deploy = []
    for r in range(128):
        o = 0x6600 + r * 4
        deploy.append({"unit_type": u16(d, o), "pos": list(d[o + 2:o + 4])})

    entries = []
    for i in range(17):
        lo, hi = ENTRY_OFFS[i], ENTRY_OFFS[i + 1]
        entries.append({"record": i, "offset": lo, "size": hi - lo,
                        "nonzero": any(d[0x7DB8 + lo:0x7DB8 + hi]),
                        "raw": d[0x7DB8 + lo:0x7DB8 + hi].hex()})

    return {
        "medium": "cart SRAM",
        "size": len(d),
        "checksum_algorithm": "none",
        "resume_save": {
            "valid": resume_valid,
            "checksum_ok": True,
            "resume_magic_raw": magic.hex(),
            "resume_magic_text": j0201(magic),
            "resume_screen": u16(d, 0x5E70),
            "pad_5e6a_zero": magic is not None and d[0x5E6A:0x5E70] == b"\0" * 6,
            "pad_5e72_zero": d[0x5E72:0x5E80] == b"\0" * 14,
            "campaign_vars": {
                "unk_06c2": u16(d, 0x5E80),
                "game_mode": d[0x5E82],
                "game_submode": d[0x5E83],
                "scenario_number": d[0x5E84],
                "scenario_phase": d[0x5E85],
                "camp_06c8": d[0x5E86:0x5E8E].hex(),
                "side_enable_06d0": d[0x5E8E:0x5E90].hex(),
                "funds_side0_div100": u16(d, 0x5E90),
                "funds_side0": u16(d, 0x5E90) * 100,
                "funds_side1_div100": u16(d, 0x5E92),
                "funds_side1": u16(d, 0x5E92) * 100,
                "funds_side2_div100": u16(d, 0x5E94),
                "pos_06d8": [u16(d, o) for o in (0x5E96, 0x5E98, 0x5E9A, 0x5E9C)],
                "unk_06e0": d[0x5E9E:0x5EAE].hex(),
            },
            "table_700_zero": d[0x5F00:0x5F7E] == b"\0" * 0x7E,
            "table_700_raw": d[0x5F00:0x5F7E].hex(),
            "sprites": sprites,
            "map_cursor_6022": u16(d, 0x6022),
            "income_structures": income,
            "battle_copy1_live_equal": live1 == copy1,
            "current_side": d[0x63FB],
            "side_count": side_count,
            "turns_left": d[0x6401],
            "side_unit_bounds": bounds,
            "deploy_list": deploy,
            "unit_records": units,
            "battle_copy2_live_equal": live2 == copy2,
            "battle_copy2_zero": copy2 == b"\0" * 0x900,
        },
        "between_scenarios": {
            "valid": True,
            "checksum_ok": True,
            "best_scenario": d[0x7BFF],
            "campaign_table_zero": d[0x7C00:0x7D00] == b"\0" * 0x100,
            "load_scenario": d[0x7D00],
            "has_scenario_save": d[0x7D00] != 0,
            "campaign_words": [u16(d, o) for o in range(0x7D01, 0x7DB5, 2)],
            "unlock_flags": d[0x7DB5:0x7DB8].hex(),
            "unlocked_entries": [n for n in range(17)
                                 if d[0x7DB5 + n // 8] & (1 << (n % 8))],
            "entry_records": entries,
        },
        "format": {
            "valid": format_valid,
            "checksum_ok": True,
            "signature_raw": sig.hex(),
            "signature_text": j0201(sig),
        },
        "live_state_notes": {
            "sram_0000_head_zero": d[0x0000:0x01FB] == b"\0" * 0x1FB,
            "live_turns": d[0x0201],
            "live_side": f"{d[0x01FB]}/{d[0x01FC]}",
        },
    }


def parse_file(path: str) -> dict:
    with open(path, "rb") as f:
        d = f.read()
    if len(d) == SRAM_SIZE:
        out = parse_sram(d)
    elif len(d) == 128:
        out = {"medium": "internal EEPROM", "size": 128,
               "used_by_game": False,
               "note": "byte-identical in blank and saved states; game writes nothing here",
               "raw": d.hex()}
    else:
        raise SystemExit(f"{path}: unsupported size {len(d)} "
                         f"(want {SRAM_SIZE} .sram or 128 .ieep)")
    out["file"] = path
    return out


def main(argv: list) -> int:
    if len(argv) > 1 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in> <out>", file=sys.stderr)
            return 2
        # No checksum exists: preserve markers, backups and all other bytes.
        with open(argv[2], "rb") as source:
            data = source.read()
        with open(argv[3], "wb") as target:
            target.write(data)
        print("No checksum; save data copied unchanged.")
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        raise SystemExit(__doc__.strip().splitlines()[0] +
                         "\nUsage: python3 parse_save.py <save> [more...] | --fix <in> <out>")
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
