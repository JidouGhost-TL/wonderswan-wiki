#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Sangokushi for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Sangokushi for WonderSwan cart-SRAM save images to JSON.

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

SLOT_SIZE = 0xD22
SLOT_BASES = (0x2120, 0x2E42, 0x3B64)
N_PROV, N_OFF, N_FORCE = 19, 198, 19
SCENARIO_YEARS = {0: 190, 1: 200}  # ROM start years (file offsets 0x51850/0x52132)


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def decode_header(s):
    return {
        "magic": s[0:4].decode("ascii", "replace"),
        "maker_code": u16(s, 4),
        "game_code": s[6],
        "format_code": s[7],
    }


def header_ok(s):
    return (len(s) >= SLOT_SIZE and s[0:4] == b"KOEI"
            and u16(s, 4) == 4 and s[6] == 2 and s[7] == 0x10)


def decode_province(s, o):
    return {
        "officer_list": s[o] if s[o] != 0xFF else None,
        "free_list": s[o + 1] if s[o + 1] != 0xFF else None,
        "gold": u32(s, o + 2),
        "food": u32(s, o + 6),
        "soldiers": u16(s, o + 10),
        "land": s[o + 12],
        "flood_control": s[o + 13],
        "people_loyalty": s[o + 14],
        "population": u32(s, o + 15),
        "army": s[o + 19],
        "owner_force": s[o + 20] if s[o + 20] != 0xFF else None,
        "governor": s[o + 21] if s[o + 21] != 0xFF else None,
        "changed_flags": u16(s, o + 22),
    }


def decode_officer(s, o):
    return {
        "next_officer": s[o] if s[o] != 0xFF else None,
        "health": s[o + 1],
        "force": s[o + 2] if s[o + 2] != 0xFF else None,
        "illness": s[o + 3],
        "experience": s[o + 4],
        "rank": s[o + 5] if s[o + 5] != 0xFF else None,
        "status": s[o + 6],
        "misc_counter": s[o + 7],
        "province": s[o + 8],
        "transient_ref": s[o + 9] if s[o + 9] != 0xFF else None,
        "changed_flags": u16(s, o + 10),
    }


def decode_force(s, o):
    return {
        "ruler": s[o] if s[o] != 0xFF else None,
        "relations": [None if v == 0xFF else v for v in s[o + 1:o + 20]],
        "ally": s[o + 20] if s[o + 20] != 0xFF else None,
        "ally_months": s[o + 21],
        "order_sheets": s[o + 22],
        "force_number": s[o + 23],
        "changed_flags": s[o + 24],
    }


def decode_state(s, o):
    scen = s[o + 9]
    year_off = s[o + 5]
    return {
        "screen_id": u16(s, o),
        "prev_screen_id": u16(s, o + 2),
        "flags": s[o + 4],
        "year_offset": year_off,
        "display_year": SCENARIO_YEARS.get(scen, "?")
        if isinstance(SCENARIO_YEARS.get(scen), int) else None,
        "month": s[o + 6],
        "game_speed": s[o + 7],
        "game_speed_shown": s[o + 7] + 1,
        "unk_08": s[o + 8],
        "scenario": scen,
        "unk_0a": s[o + 10],
        "player1_force": s[o + 11] if s[o + 11] != 0xFF else None,
        "player2_force": s[o + 12] if s[o + 12] != 0xFF else None,
        "players": 1 if s[o + 12] == 0xFF else 2,
        "turn_force": s[o + 13],
        "menu_result": s[o + 14],
        "flags_0f": s[o + 15],
        "tick_counter": s[o + 16],
        "unk_11": list(s[o + 17:o + 21]),
        "unk_15": s[o + 21],
        "unk_16": s[o + 22],
        "words": [u16(s, o + 23 + 2 * i) for i in range(6)],
    }


def decode_slot(s):
    ok = header_ok(s)
    out = {"valid": ok, "checksum_ok": ok, "header": decode_header(s[:8])}
    if not ok:
        return out
    base = 0x008
    out["provinces"] = [decode_province(s, base + 24 * i) for i in range(N_PROV)]
    base = 0x1D0
    out["officers"] = [decode_officer(s, base + 12 * i) for i in range(N_OFF)]
    base = 0xB18
    out["forces"] = [decode_force(s, base + 25 * i) for i in range(N_FORCE)]
    out["game_state"] = decode_state(s, 0xCF3)
    out["game_state"]["display_year"] = (
        SCENARIO_YEARS.get(out["game_state"]["scenario"],
                           out["game_state"]["scenario"])
        + out["game_state"]["year_offset"]
        if out["game_state"]["scenario"] in SCENARIO_YEARS else None)
    base = 0xD16
    out["pairs"] = [{
        "officer": None if s[base + 2 * i] == 0xFF else s[base + 2 * i],
        "province": None if s[base + 2 * i + 1] == 0xFF else s[base + 2 * i + 1],
    } for i in range(6)]
    return out


def decode_image(data):
    data = bytes(data)
    slots = []
    for i, base in enumerate(SLOT_BASES):
        chunk = data[base:base + SLOT_SIZE] if base < len(data) else b""
        sl = decode_slot(chunk)
        sl["slot"] = i + 1
        sl["offset"] = f"0x{base:04x}"
        slots.append(sl)
    return {
        "image_size": len(data),
        "slots": slots,
        "valid": any(s["valid"] for s in slots),
        "checksum_ok": True,  # no checksum in this format; per-slot validity above
    }


def main(argv):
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
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip().splitlines()[0])
        print("Usage: python3 parse_save.py <save file> [more files] | --fix <in> <out>")
        return 0 if files else 1
    out = {}
    for f in files:
        try:
            out[f] = decode_image(open(f, "rb").read())
        except OSError as e:
            out[f] = {"error": str(e)}
    print(json.dumps(out if len(files) > 1 else out[files[0]], indent=2))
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
