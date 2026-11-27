#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digimon Adventure - Anode Tamer, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Digimon Adventure - Anode Tamer cartridge SRAM.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw save image(s) to JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s) of an edited image

A "save file" is the raw 32 KB cartridge SRAM image. Standard library only.
"""
import json
import struct
import sys

SLOT_OFFS = (0x6000, 0x6B29)
DATA_LEN = 0x0B1F
STRIDE = 0x0B29
TAG = bytes([0xD3, 0xDD, 0xD3, 0xDD, 0xC3, 0xDE, 0xBC, 0xDE, 0xD3, 0xDD,
             0x20, 0x56, 0x30, 0x30, 0x32, 0x00])

RESUME_LABELS = {0: "field map (menu save)", 1: "battle/arena", 2: "special"}


def crc16_kermit_swapped(data: bytes) -> int:
    """CRC-16/KERMIT of data, byte-swapped as stored by d000:0580."""
    c = 0
    for x in data:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return ((c & 0xFF) << 8) | (c >> 8)


def decode_tag(raw: bytes) -> str:
    """Half-width katakana (0xA1-0xDF) + ASCII, NUL-terminated."""
    out = []
    for b in raw:
        if b == 0:
            break
        if 0xA1 <= b <= 0xDF:
            out.append(chr(0xFF61 + (b - 0xA1)))
        elif 0x20 <= b <= 0x7E:
            out.append(chr(b))
        else:
            out.append("�")
    return "".join(out)


def nonzero_map(buf: bytes):
    return {str(i): v for i, v in enumerate(buf) if v != 0}


def parse_record(rec: bytes) -> dict:
    in_use, species = rec[0], rec[1]
    d = {"in_use": in_use, "species": species}
    if not in_use:
        return d
    u16 = lambda o: struct.unpack_from("<H", rec, o)[0]
    d.update({
        "rom_block": rec[0x02:0x12].hex(),
        "stat_b0": rec[0x12], "stat_b1": rec[0x13], "stat_b2": rec[0x14],
        "dp": u16(0x15), "ap": u16(0x17),
        "stat_w2": u16(0x19), "stat_w3": u16(0x1B), "vp": u16(0x1D),
        "stat_b3": rec[0x1F], "stat_b4": rec[0x20],
        "walk": [rec[0x24], rec[0x25]],
        "rare": rec[0x2F],
        "unk30": rec[0x30:0x34].hex(),
    })
    return d


def parse_data(data: bytes) -> dict:
    u32 = lambda o: struct.unpack_from("<I", data, o)[0]
    u16 = lambda o: struct.unpack_from("<H", data, o)[0]
    recs = [parse_record(data[0x19 + i * 0x48:0x19 + (i + 1) * 0x48]) for i in range(30)]
    resume = data[0x10]
    return {
        "tag": decode_tag(data[0x00:0x10]),
        "resume_mode": resume,
        "resume_label": RESUME_LABELS.get(resume, "unknown"),
        "money": u32(0x11),
        "battle_pts": u32(0x15),
        "digimon": recs,
        "list_4082": data[0x889:0x8A9].hex(),
        "val_40aa": data[0x8A9],
        "digimon_count": data[0x8AA],
        "unk_0a30": data[0x8AB:0x8AE].hex(),
        "val_0a34": data[0x8AE],
        "val_0a2e": data[0x8AF],
        "trigger": nonzero_map(data[0x8B0:0x8C2]),
        "capacity": data[0x8C2],
        "species": nonzero_map(data[0x8C3:0x934]),
        "unk_13b2_nonzero": nonzero_map(data[0x934:0x97D]),
        "species_cnt_nonzero": nonzero_map(data[0x97D:0x9EE]),
        "stale_0950_nonzero": nonzero_map(data[0x9EE:0xAC6]),
        "unk_0a36_nonzero": nonzero_map(data[0xAC6:0xAD1]),
        "map": data[0xAD1], "px": data[0xAD2], "py": data[0xAD3],
        "order": list(data[0xAD4:0xAE6]),
        "flag_2858": data[0xAE6],
        "done": nonzero_map(data[0xAE7:0xAF3]),
        "flag_2958": data[0xAF3],
        "unk_4388": data[0xAF4:0xB08].hex(),
        "val_2a10": data[0xB08],
        "story_id": data[0xB09],
        "chapter": data[0xB0A],
        "stage": data[0xB0B],
        "tbl_0946": [u16(0xB0C), u16(0xB0E), u16(0xB10)],
        "tbl_133a": [u16(0xB12), u16(0xB14), u16(0xB16)],
        "cnt_4302": data[0xB18:0xB1B].hex(),
        "cnt_287e": [u16(0xB1B), u16(0xB1D)],
    }


def parse_slot(img: bytes, base: int) -> dict:
    blk = img[base:base + STRIDE]
    if len(blk) < STRIDE:
        return {"present": False, "error": "image too short"}
    present = blk[0] == 0x02
    length = blk[1] | (blk[2] << 8)
    length_ok = length == DATA_LEN
    tag_ok = bytes(blk[3:3 + 16]) == TAG
    end_ok = length_ok and blk[3 + DATA_LEN] == 0x03
    stored = (blk[3 + DATA_LEN + 1] << 8) | blk[3 + DATA_LEN + 2] if length_ok else None
    calc = crc16_kermit_swapped(bytes(blk[1:3 + DATA_LEN + 1])) if length_ok else None
    checksum_ok = length_ok and stored == calc
    slot = {"present": bool(present), "length": length, "length_ok": bool(length_ok),
            "tag_ok": bool(tag_ok), "end_ok": bool(end_ok),
            "stored_crc": f"{stored:04x}" if stored is not None else None,
            "calc_crc": f"{calc:04x}" if calc is not None else None,
            "checksum_ok": bool(checksum_ok)}
    if present and length_ok:
        slot["data"] = parse_data(bytes(blk[3:3 + DATA_LEN]))
    return slot


def parse_image(img: bytes) -> dict:
    gift = bytes(img[0x7800:0x7810]) if len(img) >= 0x7810 else b""
    slots = [parse_slot(img, b) for b in SLOT_OFFS]
    ok = [s.get("present") and s.get("length_ok") and s.get("tag_ok")
          and s.get("end_ok") and s.get("checksum_ok") for s in slots]
    return {"slots": slots,
            "gift_tag": gift.hex(),
            "gift_active": gift == TAG,
            "valid": bool(any(ok))}


def fix_image(img: bytearray) -> list:
    fixed = []
    for i, base in enumerate(SLOT_OFFS):
        blk = img[base:base + STRIDE]
        if len(blk) < STRIDE or blk[0] != 0x02:
            continue
        length = blk[1] | (blk[2] << 8)
        if length != DATA_LEN or base + 3 + DATA_LEN + 3 > len(img):
            continue
        c = crc16_kermit_swapped(bytes(img[base + 1:base + 3 + DATA_LEN + 1]))
        img[base + 3 + DATA_LEN + 1] = (c >> 8) & 0xFF
        img[base + 3 + DATA_LEN + 2] = c & 0xFF
        fixed.append(i)
    return fixed


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        img = bytearray(open(argv[2], "rb").read())
        fixed = fix_image(img)
        open(argv[3], "wb").write(bytes(img))
        print(json.dumps({"fixed_slots": fixed}, indent=2))
        return 0
    if len(argv) < 2:
        sys.stderr.write(__doc__ + "\n")
        return 2
    out = {}
    for path in argv[1:]:
        try:
            out[path] = parse_image(open(path, "rb").read())
        except OSError as e:
            out[path] = {"error": str(e), "valid": False}
    print(json.dumps(out if len(out) > 1 else next(iter(out.values())), indent=2,
                 ensure_ascii=False))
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
