#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Keiba Yosou Shien Soft - Yosou Shinkaron, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Keiba Yosou Shien Soft (WonderSwan) cartridge-SRAM image.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

A raw save image is the 32 KiB cartridge SRAM; the save occupies 0x0000-0x5FFE
(16-bit byte sum of 0x0000-0x5FFD stored little-endian at 0x5FFE).
0x6000-0x7FFF is scratch work RAM, not save data.

Standard library only, Python 3.11+.
"""

import json
import struct
import sys

SIZE = 0x8000
SAVE_END = 0x5FFE  # checksum covers [0, SAVE_END), stored at [SAVE_END, SAVE_END+2)
MAGIC = b"YS91"

LOGIC_BASE = 0x0040
LOGIC_STRIDE = 0xDC8
LOGIC_LINES = 21
LOGIC_WORDS_PER_LINE = 84
HDR_BASE = 0x0010
HDR_STRIDE = 0x10
RACE_BASE = 0x2998
RACE_STRIDE = 0x369
RACE_COUNT = 14
RUNNERS = 18
RUNNER_STRIDE = 0x30

VENUES = {1: "東京", 2: "中山", 3: "京都", 4: "阪神", 5: "福島(?)",
          6: "新潟(?)", 7: "中京", 8: "小倉(?)"}
GRADES = {1: "GI", 2: "GII", 3: "GIII", 4: "OPEN", 5: "1600万",
          6: "900万S", 7: "900万", 8: "500万S", 9: "500万",
          10: "新馬", 11: "未勝利"}
SEX = {1: "牡", 2: "牝", 3: "セ"}


def _kana_table():
    t = {}
    base = ("アイウエオカキクケコサシスセソタチツテトナニヌネノ"
            "ハヒフヘホマミムメモヤユヨラリルレロワヲン")
    for i, ch in enumerate(base):
        t[0x60 + i] = ch
    small = "ァィゥェォャュョッー"
    for i, ch in enumerate(small):
        t[0x8E + i] = ch
    for i, ch in enumerate("ガギグゲゴザジズゼゾダヂヅデド"):
        t[0xA5 + i] = ch
    for i, ch in enumerate("バビブベボ"):
        t[0xB9 + i] = ch
    for i, ch in enumerate("パピプペポ"):
        t[0xD9 + i] = ch
    t[0xA2] = "ヴ"
    t[0x9E] = "万"
    for b in range(0x20, 0x60):
        t.setdefault(b, chr(b))
    return t


KANA = _kana_table()


def decode_text(raw: bytes) -> str:
    """Decode game character codes; stop at first NUL like the game printer."""
    out = []
    for b in raw:
        if b == 0:
            break
        out.append(KANA.get(b, f"<{b:02X}>"))
    return "".join(out)


def checksum_ok(img: bytes) -> bool:
    return sum(img[:SAVE_END]) & 0xFFFF == struct.unpack_from("<H", img, SAVE_END)[0]


def fix_checksum(img: bytearray) -> None:
    struct.pack_into("<H", img, SAVE_END, sum(img[:SAVE_END]) & 0xFFFF)


def parse_logic_slot(img: bytes, s: int) -> dict:
    hdr = HDR_BASE + s * HDR_STRIDE
    name_raw = img[hdr:hdr + 12]
    used = struct.unpack_from("<H", img, hdr + 12)[0]
    reserved = struct.unpack_from("<H", img, hdr + 14)[0]
    base = LOGIC_BASE + s * LOGIC_STRIDE
    lines = []
    for ln in range(LOGIC_LINES):
        words = list(struct.unpack_from(f"<{LOGIC_WORDS_PER_LINE}H", img,
                                        base + ln * LOGIC_WORDS_PER_LINE * 2))
        nz = sum(1 for w in words if w)
        lines.append({"words": words, "nonzero": nz,
                      "has_end": 0x0014 in words})
    return {
        "name_raw": name_raw.hex(),
        "name": decode_text(name_raw),
        "used_words": used,
        "used_recomputed": sum(l["nonzero"] for l in lines),
        "reserved": reserved,
        "empty": name_raw[:2] == b"\0\0" and used == 0,
        "lines": lines,
    }


def parse_past(block: bytes) -> dict:
    w = struct.unpack("<6H", block)
    empty = all(b == 0 for b in block)
    return {
        "raw": block.hex(),
        "empty": empty,
        "grade": None if empty else w[0] & 0xF,
        "grade_name": None if empty else GRADES.get(w[0] & 0xF),
        "finish": None if empty else (w[2] >> 6) & 0x1F,
        "words": list(w),
    }


def parse_runner(entry: bytes) -> dict:
    name_raw = entry[0:9]
    d0, d1, d2 = entry[9], entry[10], entry[11]
    wb = d1 & 0x3F
    return {
        "name_raw": name_raw.hex(),
        "name": decode_text(name_raw),
        "sex": d0 >> 6,
        "sex_name": SEX.get(d0 >> 6),
        "age": ((d0 >> 3) & 7) + 2,
        "mark": d0 & 7,
        "weight_half_kg": wb + 95,          # burden weight = (this)/2 kg
        "weight_kg": (wb + 95) / 2,
        "weight_flag_bits": (d1 >> 6) & 3,  # unknown flag (0; 2 in two runners)
        "body_weight_kg": d2 + 349,
        "past": [parse_past(entry[12 + i * 12:24 + i * 12]) for i in range(3)],
    }


def parse_race(img: bytes, n: int) -> dict:
    base = RACE_BASE + n * RACE_STRIDE
    rec = img[base:base + RACE_STRIDE]
    w0, w2 = struct.unpack_from("<HH", rec, 0)
    b4 = rec[4]
    w56 = struct.unpack_from("<H", rec, 5)[0]
    payout = struct.unpack_from("<H", rec, 7)[0]
    mc = w0 >> 9
    empty = (w0 >> 4) == 0
    runners = []
    if not empty:
        for k in range(b4 & 0x1F):
            runners.append(parse_runner(rec[9 + k * RUNNER_STRIDE:
                                            9 + (k + 1) * RUNNER_STRIDE]))
    return {
        "empty": empty,
        "race_number": w0 & 0xF,
        "day": (w0 >> 4) & 0x1F,
        "month_count": mc,
        "year_heisei": mc // 12 + 10,
        "month": mc % 12 + 1,
        "distance_m": (((w2 >> 1) & 0x1F) + 9) * 100,
        "surface": (w2 >> 6) & 3,
        "venue": (w2 >> 8) & 0xF,
        "venue_name": VENUES.get((w2 >> 8) & 0xF),
        "venue_bits_raw": {"bit0": w2 & 1, "high_nibble": (w2 >> 12) & 0xF},
        "runners": b4 & 0x1F,
        "byte4_high_bits": (b4 >> 5) & 7,
        "first_place": (w56 >> 11) & 0x1F,
        "second_place": (w56 >> 6) & 0x1F,
        "result_spare_bits": (w56 >> 4) & 3,
        "payout_high_nibble": w56 & 0xF,
        "payout_yen": payout,
        "runners_detail": runners,
    }


def parse_image(path: str) -> dict:
    with open(path, "rb") as f:
        img = f.read()
    if len(img) < SIZE:
        return {"file": path, "error": f"short image: {len(img)} bytes",
                "valid": False, "checksum_ok": False}
    img = img[:SIZE]
    magic = img[0:4]
    csum_stored = struct.unpack_from("<H", img, SAVE_END)[0]
    csum_calc = sum(img[:SAVE_END]) & 0xFFFF
    ok = csum_stored == csum_calc
    valid = magic == MAGIC and ok
    return {
        "file": path,
        "magic": magic.decode("ascii", "replace"),
        "magic_ok": magic == MAGIC,
        "active_logic_slot": img[4],
        "gap_0005": img[5:16].hex(),
        "checksum_stored": f"{csum_stored:#06x}",
        "checksum_computed": f"{csum_calc:#06x}",
        "checksum_ok": ok,
        "valid": valid,
        "logic_slots": [parse_logic_slot(img, s) for s in range(3)],
        "races": [parse_race(img, n) for n in range(RACE_COUNT)],
        "unused_5956": img[0x5956:0x5FFE].hex()[:32] + "...",
        "unused_5956_all_zero": all(b == 0 for b in img[0x5956:0x5FFE]),
    }


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            img = bytearray(f.read())
        if len(img) < SIZE:
            print(f"short image: {len(img)} bytes", file=sys.stderr)
            return 1
        fix_checksum(img)
        with open(argv[3], "wb") as f:
            f.write(img)
        print(f"wrote {argv[3]} checksum={struct.unpack_from('<H', img, SAVE_END)[0]:#06x}")
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return 0 if files else 1
    out = [parse_image(p) for p in files]
    print(json.dumps(out[0] if len(out) == 1 else out, ensure_ascii=False, indent=2))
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
