#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kyousouba Ikusei Simulation - Keiba, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for Kyousouba Ikusei Simulation - Keiba (WonderSwan) cartridge SRAM.

Save design (see save.h / the save map page on the wiki):
  - 32 KiB SRAM image. The protected save is ONE 7150-byte block stored twice:
    primary at 0x02BE-0x1EAB, backup at 0x4000-0x5BED.
  - u16 checksum at block+0 = sum of 3574 little-endian u16 words at block+2.
  - Magic u16 0xB2E6 at primary+2. Loader returns 0/1/2 = none/primary/backup.
  - Header 0x0000-0x02BD is unprotected roster/scratch (magic 0xACE6 at 0x0000).
  - The console internal EEPROM (.ieep) is unused by this game.
  - Text: JIS X 0201 katakana bytes (0xA1-0xDF), NUL-terminated, 0x20 = space.

Usage:
  python3 parse_save.py <save.sram> [more.sram ...]
  python3 parse_save.py --fix <in.sram> <out.sram>   # recompute both checksums
Stdlib only, Python 3.11+.
"""
import json
import struct
import sys

SIZE = 0x8000
LOW = 0x02BE
HIGH = 0x4000
BLEN = 7150
NWORDS = 3574
MAGIC = 0xB2E6
HDR_MAGIC = 0xACE6

# JIS X 0201 0xA1-0xDF -> fullwidth Unicode (display form)
_FULL = ("。「」、・ヲァィゥェォャュョッ"
         "ーアイウエオカキクケコサシスセソ"
         "タチツテトナニヌネノハヒフヘホマ"
         "ミムメモヤユヨラリルレロワン゛゜")
assert len(_FULL) == 0xDF - 0xA1 + 1
_JIS = {0xA1 + i: ch for i, ch in enumerate(_FULL)}


def jistext(raw: bytes) -> str:
    out = []
    for b in raw:
        if b == 0x00:
            break
        if b == 0x20:
            out.append(" ")
        elif b in _JIS:
            out.append(_JIS[b])
        else:
            out.append(f"[{b:02X}]")
    return "".join(out).rstrip(" ")


def checksum(d: bytes, start: int) -> int:
    s = 0
    for i in range(NWORDS):
        s = (s + struct.unpack_from("<H", d, start + i * 2)[0]) & 0xFFFF
    return s


def block(d: bytes, base: int) -> dict:
    stored = struct.unpack_from("<H", d, base)[0]
    calc = checksum(d, base + 2)
    magic = struct.unpack_from("<H", d, base + 2)[0]
    funds = d[base + 0x20] * 10000 + struct.unpack_from("<H", d, base + 0x21)[0]
    # base+0x20 == file 0x02DE / 0x401E etc: funds-high byte then low word
    week = struct.unpack_from("<H", d, base + 0x2E)[0]
    total_prize = d[base + 0x26] * 65536 + struct.unpack_from("<H", d, base + 0x27)[0]
    year_prize = d[base + 0x29] * 65536 + struct.unpack_from("<H", d, base + 0x2A)[0]
    name = jistext(d[base + 0x273:base + 0x27D])
    age = d[base + 0x28A]
    weight = d[base + 0x28C] + 400
    coat = d[base + 0x28D]
    career = struct.unpack_from("<H", d, base + 0x2B3)[0]
    rivals = []
    for r in range(6):
        off = base + 0x2B7 + r * 0x31
        rivals.append(jistext(d[off:off + 10]))
    retired_name = jistext(d[base + 0x3DD:base + 0x3E7])
    reg = [struct.unpack_from("<H", d, base + 0x22D + i * 2)[0] for i in range(32)]
    reg = [v for v in reg if v not in (0, 0xFFFF)]
    return {
        "stored_checksum": f"{stored:04X}",
        "calc_checksum": f"{calc:04X}",
        "checksum_ok": stored == calc,
        "magic": f"{magic:04X}",
        "funds_man": funds,
        "funds_high": d[base + 0x20],
        "gen_start_funds_man": struct.unpack_from("<H", d, base + 0x24)[0],
        "total_prize_man": total_prize,
        "year_prize_man": year_prize,
        "races_class": d[base + 0x30],
        "week_counter": week,
        "month": (week >> 2) % 12 + 1,
        "week_of_month": (week & 3) + 1,
        "horse_name": name,
        "horse_age": age,
        "horse_weight_kg": weight,
        "coat": coat,
        "coat_guess": {0x05: "bay", 0x0C: "black bay"}.get(coat, "?"),
        "sire_id": struct.unpack_from("<H", d, base + 0x286)[0],
        "dam_id": struct.unpack_from("<H", d, base + 0x288)[0],
        "fitness": d[base + 0x2B2],
        "career_weeks": career,
        "rest_weeks": d[base + 0x272],
        "race_flag": d[base + 0x216],
        "weekly_sel": d[base + 0x21B],
        "save_trigger": d[base + 0x21C],
        "ui_scratch": f"{d[base + 0x26F]:02X}{d[base + 0x270]:02X}",
        "entered_race": f"{struct.unpack_from('<H', d, base + 0xC8)[0]:04X}",
        "registry_nonzero": reg,
        "rival_names": rivals,
        "retired_name": retired_name,
    }


def header(d: bytes) -> dict:
    magic = struct.unpack_from("<H", d, 0x0000)[0]
    slots = []
    for s in range(8):
        off = 0x008E + s * 0x23
        slots.append({"slot": s, "marker": f"{d[off]:02X}",
                      "name": jistext(d[off:off + 10]) if d[off] != 0xFF else ""})
    roster = []
    for s in range(8):
        off = 0x01A6 + s * 0x23
        roster.append({"slot": s, "name": jistext(d[off:off + 10]) if d[off] != 0 else ""})
    return {"magic": f"{magic:04X}", "magic_ok": magic == HDR_MAGIC,
            "horse_slots": slots, "race_roster": roster}


def parse(path: str) -> dict:
    d = open(path, "rb").read()
    if len(d) == 128:  # internal EEPROM: unused by this game
        return {"file": path, "medium": "ieep",
                "note": "console EEPROM is not used by this game (identical on all saves)",
                "valid": None, "checksum_ok": None}
    if len(d) != SIZE:
        return {"file": path, "error": f"expected {SIZE} bytes, got {len(d)}",
                "valid": False, "checksum_ok": False}
    lo = block(d, LOW)
    hi = block(d, HIGH)
    magic_ok = lo["magic"] == "B2E6"
    valid = magic_ok and (lo["checksum_ok"] or hi["checksum_ok"])
    active = ("low" if lo["checksum_ok"] else "high") if magic_ok and (
        lo["checksum_ok"] or hi["checksum_ok"]) else "none"
    return {"file": path, "medium": "sram", "valid": valid,
            "magic_ok": magic_ok, "active_copy": active,
            "checksum_ok": lo["checksum_ok"] or hi["checksum_ok"],
            "checksum_ok_low": lo["checksum_ok"], "checksum_ok_high": hi["checksum_ok"],
            "low": lo, "high": hi, "header": header(d)}


def fix(inp: str, outp: str) -> None:
    d = bytearray(open(inp, "rb").read())
    if len(d) != SIZE:
        raise SystemExit(f"expected {SIZE} bytes, got {len(d)}")
    for base in (LOW, HIGH):
        struct.pack_into("<H", d, base, checksum(d, base + 2))
    open(outp, "wb").write(bytes(d))
    print(f"wrote {outp}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix(argv[2], argv[3])
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().splitlines()[-4:])
        raise SystemExit("usage: parse_save.py <save.sram> [...] | --fix <in> <out>")
    res = [parse(p) for p in argv[1:]]
    print(json.dumps(res[0] if len(res) == 1 else res, indent=2, ensure_ascii=False))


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
