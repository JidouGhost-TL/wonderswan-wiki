#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digital Monster D-Project, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Digital Monster D-Project (WonderSwan) save image to JSON.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>   # rewrite both checksums of an edited image

Accepts the 32 KiB cartridge SRAM image (the game's save lives here) and the
2 KiB internal-EEPROM image (reported as unused by this game).
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIG1_OFF, SIG1 = 0x3B10, b"DEGITAL MONSTER "
SIG2_OFF, SIG2 = 0x3F80, b"SRAM 0628\x00"
SIG3_OFF, SIG3 = 0x7FF0, b"2002BANDAI/STING"
MAIN_OFF, BACKUP_OFF, REC_LEN = 0x3B20, 0x7000, 0x45C
SLOT0_WORK = 0x1FCC  # work-RAM address of Digimon slot 1 (partner pointers aim here)

FACING = {0: "up", 2: "right", 4: "down", 6: "left"}
PHASE = {0: "morning (hour 05-10)", 1: "midday (hour 11-15)",
         2: "evening (hour 16-18)", 3: "night (hour 19-04)"}
AREA = {5: "player bedroom", 6: "new-game start area"}


def sjis(raw: bytes) -> str:
    return raw.split(b"\x00")[0].decode("shift_jis", errors="replace")


def u16(d: bytes, o: int) -> int:
    return struct.unpack_from("<H", d, o)[0]


def u32(d: bytes, o: int) -> int:
    return struct.unpack_from("<I", d, o)[0]


def checksum_ok(d: bytes, base: int):
    stored = u32(d, base + REC_LEN)
    return stored, sum(d[base:base + REC_LEN]) & 0xFFFFFFFF


def decode_record(d: bytes, base: int) -> dict:
    o = base
    rec = {}
    rec["clock_hour"] = d[o + 0x000]
    rec["clock_minute"] = d[o + 0x001]
    rec["clock_ticks"] = d[o + 0x002]
    rec["time_of_day_phase"] = d[o + 0x003]
    rec["time_of_day_phase_name"] = PHASE.get(d[o + 0x003], "unknown")
    rec["clock_speed"] = d[o + 0x004]
    rec["area"] = u16(d, o + 0x005)
    rec["area_name"] = AREA.get(rec["area"], "unknown area %d" % rec["area"])
    rec["return_point"] = {"x": u16(d, o + 0x007), "y": u16(d, o + 0x009),
                           "facing": d[o + 0x00B]}
    rec["player_name"] = sjis(d[o + 0x00C:o + 0x00C + 17])
    rec["player_name_raw"] = d[o + 0x00C:o + 0x00C + 17].hex()
    rec["player_x"] = u16(d, o + 0x01D)
    rec["player_y"] = u16(d, o + 0x01F)
    rec["player_facing"] = d[o + 0x021]
    rec["player_facing_name"] = FACING.get(d[o + 0x021], "unknown")
    partners = []
    for i in range(3):
        p = u16(d, o + 0x022 + 2 * i)
        slot = (p - SLOT0_WORK) // 0x5C + 1 if p and (p - SLOT0_WORK) % 0x5C == 0 \
            and 0 <= (p - SLOT0_WORK) // 0x5C < 8 else None
        partners.append({"pointer": f"0x{p:04x}" if p else None,
                         "slot": slot})
    rec["partners"] = partners
    mons = []
    for s in range(8):
        b = o + 0x028 + s * 0x5C
        kind = d[b]
        mons.append({
            "kind": kind,
            "empty": kind == 0xFF,
            "name": sjis(d[b + 1:b + 17]) if kind != 0xFF else None,
            "name_raw": d[b + 1:b + 17].hex(),
            "stats_raw": d[b + 0x12:b + 0x3B].hex(),  # +0x12..+0x3a unmapped
            "growing_value": d[b + 0x3B],
            "growth_step": d[b + 0x3C],
            "more_raw": d[b + 0x3D:b + 0x4F].hex(),  # +0x3d..+0x4e unmapped
            "object_link": f"0x{u16(d, b + 0x4F):04x}",
            "tail_raw": d[b + 0x51:b + 0x5C].hex(),
        })
    rec["digimon_slots"] = mons
    timers = []
    for t in range(24):
        b = o + 0x308 + t * 7
        timers.append({"raw": d[b:b + 7].hex(),
                       "countdown": d[b + 2],
                       "state": u16(d, b + 3),
                       "record_pointer": f"0x{u16(d, b + 5):04x}"})
    rec["timers"] = timers
    rec["items"] = [{"id": d[o + 0x3B0 + 2 * i],
                     "count": d[o + 0x3B0 + 2 * i + 1]} for i in range(36)]
    rec["streak_counter"] = d[o + 0x3F8]
    rec["grid_counter"] = u16(d, o + 0x3F9)
    fl = d[o + 0x3FB:o + 0x3FB + 0x58]
    rec["event_flags_set"] = [i for i in range(704) if (fl[i // 8] >> (i % 8)) & 1]
    rec["record_tail_raw"] = d[o + 0x453:o + 0x45C].hex()
    return rec


def decode_sram(path: str, d: bytes) -> dict:
    sig = {"sig1": {"offset": f"0x{SIG1_OFF:04x}",
                    "value": d[SIG1_OFF:SIG1_OFF + 16].decode("ascii", "replace"),
                    "ok": d[SIG1_OFF:SIG1_OFF + 16] == SIG1},
           "sig2": {"offset": f"0x{SIG2_OFF:04x}",
                    "value": sjis(d[SIG2_OFF:SIG2_OFF + 10]),
                    "ok": d[SIG2_OFF:SIG2_OFF + 10] == SIG2},
           "sig3": {"offset": f"0x{SIG3_OFF:04x}",
                    "value": d[SIG3_OFF:SIG3_OFF + 16].decode("ascii", "replace"),
                    "ok": d[SIG3_OFF:SIG3_OFF + 16] == SIG3}}
    m_stored, m_calc = checksum_ok(d, MAIN_OFF)
    b_stored, b_calc = checksum_ok(d, BACKUP_OFF)
    main_ok = (m_stored == m_calc)
    backup_ok = (b_stored == b_calc)
    # Boot code treats a zero stored sum as "no save" even if it matches.
    main_live = main_ok and m_stored != 0
    backup_live = backup_ok and b_stored != 0
    out = {"file": path, "medium": "cart SRAM", "size": len(d),
           "signatures": sig,
           "record": decode_record(d, MAIN_OFF),
           "checksum": {"main": {"offset": f"0x{MAIN_OFF + REC_LEN:04x}",
                                 "stored": f"0x{m_stored:08x}",
                                 "computed": f"0x{m_calc:08x}", "ok": main_ok},
                        "backup": {"offset": f"0x{BACKUP_OFF + REC_LEN:04x}",
                                   "stored": f"0x{b_stored:08x}",
                                   "computed": f"0x{b_calc:08x}",
                                   "ok": backup_ok}},
           "checksum_ok": {"main": main_ok, "backup": backup_ok},
           "backup_matches_main": d[MAIN_OFF:MAIN_OFF + REC_LEN] ==
           d[BACKUP_OFF:BACKUP_OFF + REC_LEN],
           "valid": all(v["ok"] for v in sig.values()) and
           (main_live or backup_live)}
    return out


def decode_file(path: str) -> dict:
    with open(path, "rb") as f:
        d = f.read()
    if len(d) == 32768:
        return decode_sram(path, d)
    if len(d) == 2048:
        return {"file": path, "medium": "internal EEPROM", "size": len(d),
                "used_by_game": False,
                "note": "identical in every observed state; the game keeps "
                        "its save in cartridge SRAM only",
                "checksum_ok": {}, "valid": False}
    return {"file": path, "size": len(d),
            "error": "unexpected size (want 32768 .sram or 2048 .ieep)",
            "valid": False}


def fix(in_path: str, out_path: str):
    with open(in_path, "rb") as f:
        d = bytearray(f.read())
    if len(d) != 32768:
        sys.exit("fix: want a 32768-byte .sram image")
    for base in (MAIN_OFF, BACKUP_OFF):
        struct.pack_into("<I", d, base + REC_LEN,
                         sum(d[base:base + REC_LEN]) & 0xFFFFFFFF)
    with open(out_path, "wb") as f:
        f.write(d)
    print(f"wrote {out_path}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix(argv[2], argv[3])
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        sys.exit(__doc__)
    results = [decode_file(p) for p in argv[1:]]
    print(json.dumps(results[0] if len(results) == 1 else results,
                     indent=2, ensure_ascii=False))
    return 1 if any("error" in r for r in results) else 0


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
