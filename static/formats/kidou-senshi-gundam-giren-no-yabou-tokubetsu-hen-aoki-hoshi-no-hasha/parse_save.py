#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kidou Senshi Gundam - Giren no Yabou - Tokubetsu Hen - Aoki Hoshi no Hasha, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Giren no Yabou - Aoki Hoshi no Hasha (WS) cartridge SRAM image.

Usage: python3 parse_save.py <save file> [more files]
       python3 parse_save.py --fix <in> <out>   (rewrite checksums)
Stdlib only, Python 3.11+.
"""
import json
import struct
import sys

SLOT_SIZE = 0x1BF4
CRC_LEN = 0x1BF2
BASES = [0x1000 + n * SLOT_SIZE for n in range(4)]
NAMES = ["file1", "file2", "file3", "suspend"]
COMMANDERS = {1: "Garma Zabi", 2: "M'Quve"}


def crc16_x25(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0x8408 if crc & 1 else crc >> 1
    return (~crc) & 0xFFFF


def frames_to_hhmm(frames: int) -> str:
    total_s = frames // 75
    return "%02d:%02d" % (min(total_s // 3600, 99), (total_s % 3600) // 60)


def parse_slot(img: bytes, base: int) -> dict:
    s = img[base:base + SLOT_SIZE]
    sign = s[0:2]
    version = struct.unpack_from("<H", s, 2)[0]
    stored = struct.unpack_from("<H", s, CRC_LEN)[0]
    calc = crc16_x25(s[:CRC_LEN])
    crc_ok = stored == calc
    has_sign = sign == b"WV"
    ver_ok = version == 0
    valid = has_sign and ver_ok and crc_ok
    (play, ap, ap_low, ap_mil, turn, bturn) = struct.unpack_from("<I I I I H H", s, 4)
    out = {
        "offset": "0x%04x" % base,
        "sign": sign.decode("ascii", "replace"),
        "version": version,
        "valid": valid,
        "checksum_ok": crc_ok,
        "checksum_stored": "0x%04x" % stored,
        "checksum_computed": "0x%04x" % calc,
    }
    if not valid:
        return out
    cmd = s[0x18]
    out.update({
        "play_time_frames": play,
        "play_time": frames_to_hhmm(play),
        "ap": ap,
        "ap_total_low": ap_low,
        "ap_total_millions": ap_mil,
        "ap_lifetime": ap_mil * 1000000 + ap_low,
        "turn": turn,
        "battle_turn": bturn,
        "commander": cmd,
        "commander_name": COMMANDERS.get(cmd, "unknown(%d)" % cmd),
        "state_flag_a": s[0x19],
        "player_force": s[0x1A],
        "phase_step": s[0x1B],
        "turn_start": s[0x1C],
        "development_level": s[0x1D],
        "scenario": list(s[0x1E:0x22]),
        "misc_22_24": list(s[0x22:0x25]),
        "save_icon": s[0x25],
        "turn_counter": s[0x26],
        "battle_flag": s[0x27],
        "area_owner": list(s[0x28:0x28 + 0x37]),
        "area_value": list(s[0x5F:0x5F + 0x30]),
        "personnel_nonzero": sum(1 for i in range(256)
                                 if any(s[0x8F + i * 8:0x8F + i * 8 + 8])),
        "commander_rank": s[0x8F + cmd * 8 + 3] if 0 <= cmd < 256 else None,
        "development": list(struct.unpack("<241H", s[0x88F:0x88F + 0x1E2])),
        "items": ["0x%04x" % v for v in
                  struct.unpack("<211H", s[0xA71:0xA71 + 0x1A6])],
        "live_copy_crc16": "0x%04x" % crc16_x25(s[0xC17:0xC17 + 0xB2C]),
        "events_set": [i for i in range(0x80) if s[0x1743 + i]],
        "projects": list(s[0x17C3:0x17C3 + 0x10]),
        "battle_pending": s[0x17D3],
        "work_16da": s[0x17D4:0x17D4 + 0x28].hex(),
        "flags_a_set": [i for i in range(1024)
                        if s[0x17FC + i // 8] & (1 << (i % 8))],
        "gap1_zero": all(b == 0 for b in s[0x187C:0x1888]),
        "flags_b_set": [i + 1024 for i in range(512)
                        if s[0x1888 + i // 8] & (1 << (i % 8))],
        "work_2a0c": s[0x18C8:0x18CC].hex(),
        "work_2a49": s[0x18CC:0x18D8].hex(),
        "work_1702_crc16": "0x%04x" % crc16_x25(s[0x18D8:0x18D8 + 0x9C]),
        "battle_bytes": list(s[0x1974:0x197A]),
        "force_copy": s[0x197A],
        "battle_resume": s[0x197B],
        "gap2_zero": all(b == 0 for b in s[0x197C:CRC_LEN]),
    })
    return out


def parse_image(path: str) -> dict:
    with open(path, "rb") as f:
        img = f.read()
    if len(img) != 0x8000:
        return {"file": path, "size": len(img),
                "error": "expected 32768-byte SRAM image",
                "valid": False, "checksum_ok": False}
    slots = [parse_slot(img, b) for b in BASES]
    live = img[0x0000:0x0B2C]
    for sl, name, base in zip(slots, NAMES, BASES):
        sl["name"] = name
        if sl["valid"]:
            sl["live_copy_matches_sram"] = (
                img[base + 0xC17:base + 0xC17 + 0xB2C] == live)
    return {
        "file": path,
        "settings_sign": img[0x0B2C:0x0B2E].decode("ascii", "replace"),
        "settings": list(img[0x0B2E:0x0B31]),
        "slots": slots,
        "valid": any(s["valid"] for s in slots),
        "checksum_ok": (any(s["valid"] for s in slots) and
                        all(s["checksum_ok"] for s in slots if s["valid"])),
    }


def fix_image(src: str, dst: str) -> None:
    with open(src, "rb") as f:
        img = bytearray(f.read())
    if len(img) != 0x8000:
        sys.exit("fix: expected 32768-byte SRAM image")
    for b in BASES:
        if img[b:b + 2] == b"WV":
            img[b + CRC_LEN:b + CRC_LEN + 2] = struct.pack(
                "<H", crc16_x25(bytes(img[b:b + CRC_LEN])))
    with open(dst, "wb") as f:
        f.write(img)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_image(argv[2], argv[3])
        print("wrote %s" % argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.exit("usage: parse_save.py <save file> [more files] | "
                 "parse_save.py --fix <in> <out>")
    for i, path in enumerate(files):
        if i:
            print()
        print(json.dumps(parse_image(path), indent=2))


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
