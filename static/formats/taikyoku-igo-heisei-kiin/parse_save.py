#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Taikyoku Igo - Heisei Kiin (WonderSwan, Japan), from the
# JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Taikyoku Igo - Heisei Kiin (WonderSwan) cartridge-SRAM image.

The game has no checksum; the 32-byte resume key at 0x1E4 is the only
protection, so "checksum_ok" reports the key match.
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

SRAM_SIZE = 0x20000
IEEP_SIZE = 0x80

KEY = bytes.fromhex(
    "838f8393835f815b8358838f839394c5"
    "88cd8ce982cc834c815b838f815b8368"
)  # SJIS: ワンダースワン版囲碁のキーワード
KEY_TEXT = KEY.decode("shift_jis")

MENU_ITEMS = ["待った", "パス", "ヒント", "地合分析",
              "各種設定", "保存終了", "終了", "タイトルに戻る"]
MENU_STATES = {0x0BC2: "board_cursor", 0x07D0: "menu_open",
               0x0A28: "confirm_dialog", 0x1B58: "saved_halted"}
HANDICAP_NAMES = ["互先", "定先", "2子", "3子", "4子",
                  "5子", "6子", "7子", "8子", "9子"]


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def board_cells(d, off, stone_vals=(1, 2)):
    out = []
    for y in range(19):
        for x in range(19):
            v = d[off + 19 * y + x]
            if v in stone_vals:
                out.append({"x": x, "y": y,
                            "color": "black" if v == 1 else "white"})
    return out


def board_off_values(d, off, lines):
    """Distinct byte values outside the lines x lines play area."""
    vals = set()
    for y in range(19):
        for x in range(19):
            if x >= lines or y >= lines:
                vals.add(d[off + 19 * y + x])
    return sorted(f"0x{v:02x}" for v in vals)


def decode_sram(d, name):
    key = bytes(d[0x1E4:0x204])
    key_ok = key == KEY
    try:
        key_text = key.decode("shift_jis")
    except UnicodeDecodeError:
        key_text = None
    lines = u16(d, 0x18DE)
    stones = board_cells(d, 0x0AE9)
    marker = [{"x": i % 19, "y": i // 19, "value": v,
               "move": v - 100 if v > 100 else None}
              for i in range(361)
              for v in (d[0x1733 + i],) if v != 0]
    moves = u16(d, 0x158A)
    handicap_opening = (moves == 0 and marker and
                        all(m["value"] in (1, 2) for m in marker))
    size_idx = u16(d, 0x155E)
    hcap_idx = u16(d, 0x1560)
    clk_side = u16(d, 0x156E)
    menu_state = u16(d, 0x0A14)
    cursor = u16(d, 0x0A14 + 0x16)
    return {
        "file": name,
        "medium": "cartridge SRAM",
        "size": len(d),
        "resume_key": {"raw_hex": key.hex(), "text": key_text,
                       "expected_text": KEY_TEXT, "key_ok": key_ok},
        "protection": "resume-key compare at boot (no checksum)",
        "checksum_ok": key_ok,
        "valid": key_ok,
        "halted_after_save": u16(d, 0x214),
        "resumed_flag": u16(d, 0x216),
        "rng_seed": f"0x{u32(d, 0x12):08x}",
        "display_layers": [u16(d, 0x18), u16(d, 0x1A), u16(d, 0x1C)],
        "frame_counter": u32(d, 0x32A),
        "tick_counter": u16(d, 0x32E),
        "menu_task": {
            "state": f"0x{menu_state:04x}",
            "state_name": MENU_STATES.get(menu_state, "unknown"),
            "active": u16(d, 0x0A14 + 6),
            "menu_flag": f"0x{u16(d, 0x0A14 + 0x12):04x}",
            "menu_tag": u16(d, 0x0A14 + 0x14),
            "cursor": cursor,
            "cursor_item": MENU_ITEMS[cursor] if cursor < 8 else None,
        },
        "board": {"lines": lines, "stones": stones,
                  "off_board_values": board_off_values(d, 0x0AE9, lines or 19)},
        "board_guard_0c52": d[0x0C52:0x0C8E].hex(),
        "board_copy_0c8e": {"stones": board_cells(d, 0x0C8E),
                            "off_board_values":
                                board_off_values(d, 0x0C8E, lines or 19)},
        "setup": {
            "size_record_ptr": f"{u16(d, 0x1550):04x}:{u16(d, 0x154E):04x}",
            "play_mode": u16(d, 0x1552),
            "music_on": u16(d, 0x1556),
            "sound_effects_on": u16(d, 0x1558),
            "black": "COM" if u16(d, 0x155A) else "1P",
            "black_is_computer": u16(d, 0x155A),
            "com_level": u16(d, 0x155C),
            "com_level_shown": u16(d, 0x155C) + 1,
            "board_size_index": size_idx,
            "handicap_index": hcap_idx,
            "handicap_name": HANDICAP_NAMES[hcap_idx]
            if hcap_idx < 10 else None,
            "setting_5": u16(d, 0x1562),
        },
        "music_state": {"tune": u16(d, 0x1564), "length": u16(d, 0x1566),
                        "switch_copy": u16(d, 0x1568),
                        "restart_timer": u16(d, 0x156A)},
        "clocks": {
            "running": u16(d, 0x156C),
            "side": ({0: "black", 1: "white"}.get(clk_side)
                     if clk_side != 0xFFFF else "stopped"),
            "side_raw": f"0x{clk_side:04x}",
            "black_frames": u32(d, 0x1570),
            "white_frames": u32(d, 0x1574),
            "black_seconds": round(u32(d, 0x1570) / 75, 2),
            "white_seconds": round(u32(d, 0x1574) / 75, 2),
        },
        "anim_channel_a": {
            "enable": u16(d, 0x1578), "param1": u16(d, 0x157A),
            "param2": u16(d, 0x157C), "toggle": u16(d, 0x157E),
            "timer": u16(d, 0x1580), "flag": u16(d, 0x1582)},
        "anim_channel_b": {"enable": u16(d, 0x1584),
                           "param": u16(d, 0x1586),
                           "timer": u16(d, 0x1588)},
        "move_count": moves,
        "record1_board_copy": board_cells(d, 0x158D),
        "last_move_marker": (marker[0] if len(marker) == 1 else marker) or None,
        "last_move_ok": (len(marker) == 0 and moves == 0) or
        handicap_opening or (
            len(marker) == 1 and marker[0]["value"] == 100 + moves),
        "game": {
            "side_to_move": u16(d, 0x18D8),
            "side_to_move_color": {1: "black", 2: "white"}.get(
                u16(d, 0x18D8)),
            "lines": lines,
            "handicap_stones": u16(d, 0x18E0),
            "komi": u16(d, 0x18E2),
            "counters_18e4": [u16(d, 0x18E4 + i * 2) for i in range(10)],
        },
        "com_rng": f"0x{u16(d, 0x1914):04x}",
        "com_rng_calls": u16(d, 0x1916),
        "zero_checks": {
            "unused_cad4_f000": not any(d[0xCAD4:0xF000]),
            "unused_high_fae0": not any(d[0xFAE0:]),
            "gap_0204": not any(d[0x204:0x214]),
            "gap_18f8": not any(d[0x18F8:0x1914]),
        },
    }


def decode_file(path):
    d = open(path, "rb").read()
    if len(d) == IEEP_SIZE:
        return {"file": path, "medium": "internal EEPROM", "size": len(d),
                "note": "not written by this game (console owner data only)",
                "checksum_ok": True, "valid": True}
    if len(d) != SRAM_SIZE:
        return {"file": path, "error": f"unexpected size {len(d)}",
                "checksum_ok": False, "valid": False}
    return decode_sram(d, path)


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
    if len(argv) < 2 or argv[1].startswith("--"):
        sys.exit(__doc__)
    out = [decode_file(p) for p in argv[1:]]
    print(json.dumps(out[0] if len(out) == 1 else out,
                     ensure_ascii=False, indent=2))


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
