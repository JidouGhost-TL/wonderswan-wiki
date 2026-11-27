#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Mobile Suit Gundam MSVS, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Mobile Suit Gundam MSVS cartridge SRAM image into JSON.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

Each input is a raw save-memory file (.sram = 32768-byte cartridge SRAM;
128-byte internal EEPROM files are accepted and reported as carrying no
save data). Standard library only, Python 3.11+.
"""
from __future__ import annotations

import json
import sys
import unicodedata

SRAM_SIZE = 32768
SLOT_BASES = (("A", 0x7000), ("B", 0x7800))
SLOT_SIZE = 0x2FA
IMAGE_LEN = 0x2F4
SIGNATURE = b"GUNDAM MSVS V12\x00"

CAREERS = {
    0: "civilian",
    1: "MS cadet",
    2: "MS soldier",
    3: "space airman",
    4: "ground armour",
    5: "navy sailor",
}
RANKS = {0: "private 2nd class", 1: "private 1st class"}
PERSONALITIES = {1: "normal", 2: "aggressive"}


def crc16_kermit(data: bytes) -> int:
    crc = 0
    for byte in data:
        crc ^= byte
        for _ in range(8):
            crc = (crc >> 1) ^ 0x8408 if crc & 1 else crc >> 1
    return crc & 0xFFFF


def decode_pilot_name(raw: bytes) -> str:
    """Decode the 43-byte pilot name field to Unicode.

    Each hiragana character is 0x26 + JIS X 0201 half-width katakana of the
    same sound, with 0xDE as a voiced mark; the rest is 0xFF fill.
    """
    end = len(raw)
    while end > 0 and raw[end - 1] in (0xFF, 0x00):
        end -= 1
    body = raw[:end]
    out: list[str] = []
    i = 0
    while i < len(body):
        if body[i] == 0x26 and i + 1 < len(body):
            code = body[i + 1]
            i += 2
            voiced = i < len(body) and body[i] == 0xDE
            if voiced:
                i += 1
            try:
                chunk = bytes([code]).decode("cp932")
            except UnicodeDecodeError:
                out.append(f"<{code:02X}>")
                continue
            if voiced:
                chunk += "\uFF9E"  # half-width voiced mark
            full = unicodedata.normalize("NFKC", chunk)
            out.append(
                "".join(
                    chr(ord(c) - 0x60) if "ァ" <= c <= "ヶ" else c
                    for c in full
                )
            )
        else:
            out.append(f"<{body[i]:02X}>")
            i += 1
    return "".join(out)


def parse_deck(rec: bytes) -> dict:
    return {
        "type": rec[0],
        "specs_a": rec[1:9].hex(),
        "specs_b": rec[9:0x1E].hex(),
        "part_count": rec[0x1E],
        "parts": list(rec[0x1F:0x25]),
        "runtime": rec[0x25:0x2F].hex(),
    }


def parse_pilot(rec: bytes) -> dict:
    career = rec[0x2E]
    rank = rec[0x2F]
    personality = rec[0x31]
    return {
        "registered": rec[0],
        "name_raw": rec[1:0x2C].hex(),
        "name": decode_pilot_name(bytes(rec[1:0x2C])) if rec[0] else "",
        "portrait": rec[0x2C],
        "age": rec[0x2D],
        "career": career,
        "career_label": CAREERS.get(career, "unknown"),
        "rank": rank,
        "rank_label": RANKS.get(rank, "unknown"),
        "mission_ability": rec[0x30],
        "personality": personality,
        "personality_label": PERSONALITIES.get(personality, "unknown"),
        "intuition": rec[0x32],
        "piloting": rec[0x33],
        "attack_short": rec[0x34],
        "attack_mid": rec[0x35],
        "attack_long": rec[0x36],
        "aptitude": list(rec[0x37:0x3B]),
        "potential": list(rec[0x3B:0x4B]),
        "unknown_4b": rec[0x4B:0x60].hex(),
        "battle_counters": rec[0x60:0x72].hex(),
    }


def parse_image(img: bytes) -> dict:
    return {
        "deck": [parse_deck(bytes(img[k * 0x2F:(k + 1) * 0x2F])) for k in range(5)],
        "deck_count": img[0xEB],
        "money": int.from_bytes(img[0xEC:0xF0], "little"),
        "unknown_b1e": img[0xF0],
        "progress": img[0xF1],
        "unlock": img[0xF2],
        "flags_a": [i for i in range(76) if img[0xF3 + i]],
        "flags_b": [i for i in range(76) if img[0x13F + i]],
        "pilots": [
            parse_pilot(bytes(img[0x18B + p * 0x72:0x18B + (p + 1) * 0x72]))
            for p in range(3)
        ],
        "boot_counter": int.from_bytes(img[0x2E1:0x2E3], "little"),
        "unknown_a4c": img[0x2E3],
        "signature": bytes(img[0x2E4:0x2F4]).decode("ascii", errors="replace"),
        "signature_ok": bytes(img[0x2E4:0x2F4]) == SIGNATURE,
    }


def parse_slot(data: bytes, base: int) -> dict:
    blk = bytes(data[base:base + SLOT_SIZE])
    present = blk != bytes(SLOT_SIZE)
    result: dict = {"offset": f"0x{base:04X}", "present": present}
    if not present:
        result["checksum_ok"] = False
        return result
    length = int.from_bytes(blk[1:3], "little")
    stored = int.from_bytes(blk[0x2F8:0x2FA], "little")
    computed = crc16_kermit(blk[1:0x2F8])
    ok = blk[0] == 0x02 and length == IMAGE_LEN and blk[0x2F7] == 0x03
    result.update(
        {
            "start": blk[0],
            "length": length,
            "end": blk[0x2F7],
            "stored_crc": f"0x{stored:04X}",
            "computed_crc": f"0x{computed:04X}",
            "checksum_ok": ok and stored == computed,
            "image": parse_image(blk[3:3 + IMAGE_LEN]),
        }
    )
    return result


def decode_file(path: str) -> dict:
    with open(path, "rb") as handle:
        data = handle.read()
    if len(data) == 128:
        return {
            "file": path,
            "medium": "console internal EEPROM",
            "valid": False,
            "note": "The internal EEPROM carries no save data for this game; "
            "the save lives in cartridge SRAM.",
        }
    if len(data) < 0x7AFA:
        return {
            "file": path,
            "medium": "unknown",
            "valid": False,
            "note": f"File too small ({len(data)} bytes) to hold the save slots.",
        }
    slots = {name: parse_slot(data, base) for name, base in SLOT_BASES}
    images = [s["image"] for s in slots.values() if "image" in s]
    return {
        "file": path,
        "medium": "cartridge SRAM",
        "slots": slots,
        "slots_identical": len(images) == 2
        and json.dumps(images[0], sort_keys=True)
        == json.dumps(images[1], sort_keys=True),
        "valid": any(s.get("checksum_ok", False) for s in slots.values()),
    }


def fix_file(src: str, dst: str) -> dict:
    with open(src, "rb") as handle:
        data = bytearray(handle.read())
    if len(data) < 0x7AFA:
        raise SystemExit(f"{src}: too small to hold the save slots")
    fixed: dict = {}
    for name, base in SLOT_BASES:
        blk = bytes(data[base:base + SLOT_SIZE])
        if blk == bytes(SLOT_SIZE):
            fixed[name] = "empty, left alone"
            continue
        stored = int.from_bytes(blk[0x2F8:0x2FA], "little")
        computed = crc16_kermit(blk[1:0x2F8])
        data[base + 0x2F8:base + 0x2FA] = computed.to_bytes(2, "little")
        fixed[name] = (
            f"already correct (0x{stored:04X})"
            if stored == computed
            else f"0x{stored:04X} -> 0x{computed:04X}"
        )
    with open(dst, "wb") as handle:
        handle.write(data)
    return {"in": src, "out": dst, "fixed": fixed}


def main(argv: list[str]) -> int:
    if len(argv) == 4 and argv[1] == "--fix":
        print(json.dumps(fix_file(argv[2], argv[3]), indent=2))
        return 0
    if len(argv) < 2 or argv[1] in ("-h", "--help"):
        print(__doc__.strip())
        return 0 if len(argv) == 2 and argv[1] in ("-h", "--help") else 1
    results = [decode_file(path) for path in argv[1:]]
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
    raise SystemExit(main(sys.argv))
