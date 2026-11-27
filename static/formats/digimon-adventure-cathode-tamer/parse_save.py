#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digimon Adventure - Cathode Tamer (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Digimon Adventure - Cathode Tamer (WonderSwan) SRAM image.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>   # rewrite checksum(s), copy input otherwise

A raw save image is the 32 KiB cartridge SRAM. The save itself is two framed
copies at 0x6000 and 0x6B29 plus a gift mailbox at 0x7800; everything below
0x6000 is live work RAM, not the save. See save.h for the full layout.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

COPY_BASES = (0x6000, 0x6B29)
COPY_STRIDE = 0xB29
DATA_LEN = 0x0B1F
GIFT_OFF = 0x7800
TAG = bytes([
    0xD3, 0xDD, 0xD3, 0xDD, 0xC3, 0xDE, 0xBC, 0xDE,
    0xD3, 0xDD, 0x20, 0x56, 0x30, 0x30, 0x32, 0x00,
])[:16]
TAG_TEXT = "ﾓﾝﾓﾝﾃﾞｼﾞﾓﾝ V002"


def crc_kermit(data: bytes) -> int:
    """CRC-16/KERMIT (poly 0x1021 reflected, init 0), as d000:0580 computes."""
    crc = 0
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0x8408 if crc & 1 else crc >> 1
    return crc & 0xFFFF


def decode_tag(raw: bytes) -> str:
    try:
        return raw.decode("shift_jis")
    except Exception:
        return raw.hex()


def parse_record(buf: bytes) -> dict:
    return {
        "in_use": buf[0],
        "species": buf[1],
        "rom_data_hex": buf[2:18].hex(),
        "unk_12_23_hex": buf[18:36].hex(),
        "steps_a": buf[36],
        "steps_b": buf[37],
        "unk_26_47_hex": buf[38:72].hex(),
    }


def parse_data(data: bytes) -> dict:
    d = {}
    d["tag_raw_hex"] = data[0x00:0x10].hex()
    d["tag"] = decode_tag(data[0x00:0x10])
    d["tag_ok"] = bytes(data[0x00:0x10]) == TAG
    d["resume_mode"] = data[0x10]
    d["resume_mode_meaning"] = {
        0: "normal (terminal save)",
        1: "resume_setup path",
        2: "special save",
    }.get(data[0x10], "unknown")
    d["money"] = struct.unpack_from("<I", data, 0x11)[0]
    d["battle_points"] = struct.unpack_from("<I", data, 0x15)[0]
    recs = [parse_record(data[0x19 + i * 72:0x19 + (i + 1) * 72])
            for i in range(30)]
    d["digimon"] = recs
    d["digimon_used"] = sum(1 for r in recs if r["in_use"] == 1)
    id_list = list(data[0x889:0x889 + 32])
    d["id_list"] = id_list
    d["id_count"] = data[0x8A9]
    d["id_list_active"] = id_list[:data[0x8A9]] if data[0x8A9] <= 32 else id_list
    d["digimon_count"] = data[0x8AA]
    d["party_pick"] = list(data[0x8AB:0x8AB + 3])
    d["picks_made"] = data[0x8AE]
    d["unk_0a2e"] = data[0x8AF]
    trig = list(data[0x8B0:0x8B0 + 18])
    d["triggers"] = trig
    d["triggers_set"] = [i for i, v in enumerate(trig) if v == 1]
    d["capacity"] = data[0x8C2]
    spec = list(data[0x8C3:0x8C3 + 113])
    d["species_table"] = spec
    d["species_owned"] = [i for i, v in enumerate(spec) if v == 2]
    d["species_seen"] = [i for i, v in enumerate(spec) if v == 1]
    d["unk_13b2_hex"] = data[0x934:0x934 + 73].hex()
    d["species_x_hex"] = data[0x97D:0x97D + 113].hex()
    d["battle_slots_hex"] = data[0x9EE:0x9EE + 216].hex()
    d["battle_slots_zero"] = not any(data[0x9EE:0x9EE + 216])
    d["unk_0a36_hex"] = data[0xAC6:0xAC6 + 11].hex()
    d["map"] = data[0xAD1]
    d["x"] = data[0xAD2]
    d["y"] = data[0xAD3]
    d["event_ids"] = list(data[0xAD4:0xAD4 + 18])
    d["flag_2858"] = data[0xAE6]
    done = list(data[0xAE7:0xAE7 + 12])
    d["events_done"] = done
    d["events_done_set"] = [i for i, v in enumerate(done) if v == 1]
    d["flag_2958"] = data[0xAF3]
    d["unk_437c_hex"] = data[0xAF4:0xAF4 + 20].hex()
    d["shop_level"] = data[0xB08]
    d["story_id"] = data[0xB09]
    d["stage_cursor"] = data[0xB0A]
    d["sub_cursor"] = data[0xB0B]
    d["unk_0946"] = list(struct.unpack_from("<HHH", data, 0xB0C))
    d["unk_133a"] = list(struct.unpack_from("<HHH", data, 0xB12))
    d["party_lock"] = list(data[0xB18:0xB18 + 3])
    d["play_counter"] = struct.unpack_from("<I", data, 0xB1B)[0]
    return d


def parse_copy(img: bytes, index: int, base: int) -> dict:
    c = {"index": index, "offset": hex(base)}
    if len(img) < base + 0xB25:
        c["present"] = False
        c["checksum_ok"] = False
        return c
    c["present"] = True
    c["start"] = img[base]
    c["length"] = struct.unpack_from("<H", img, base + 1)[0]
    c["end"] = img[base + 3 + DATA_LEN]
    c["stored_crc"] = hex(struct.unpack_from("<H", img, base + 3 + DATA_LEN + 1)[0])
    framed = (img[base] == 0x02 and c["length"] == DATA_LEN
              and img[base + 3 + DATA_LEN] == 0x03)
    c["framed_ok"] = framed
    block = bytes(img[base + 1:base + 1 + 2 + DATA_LEN + 1])
    c["computed_crc"] = hex(crc_kermit(block))
    c["checksum_ok"] = framed and (crc_kermit(block) ==
                                   struct.unpack_from("<H", img, base + 3 + DATA_LEN + 1)[0])
    if framed:
        data = bytes(img[base + 3:base + 3 + DATA_LEN])
        c["data"] = parse_data(data)
        c["tag_ok"] = c["data"]["tag_ok"]
    else:
        c["tag_ok"] = False
    return c


def parse_image(path: str) -> dict:
    img = open(path, "rb").read()
    out = {"file": path, "size": len(img)}
    copies = [parse_copy(img, i, b) for i, b in enumerate(COPY_BASES)]
    out["copies"] = copies
    if len(img) >= GIFT_OFF + 16:
        gift = bytes(img[GIFT_OFF:GIFT_OFF + 16])
        out["gift_mailbox"] = {
            "offset": hex(GIFT_OFF),
            "raw_hex": gift.hex(),
            "tag_match": gift == TAG,
            "all_zero": not any(gift),
        }
    else:
        out["gift_mailbox"] = None
    out["checksum_ok"] = all(c.get("checksum_ok", False) for c in copies
                             if c.get("present"))
    out["valid"] = any(c.get("checksum_ok", False) and c.get("tag_ok", False)
                       for c in copies)
    return out


def fix_image(src: str, dst: str) -> dict:
    img = bytearray(open(src, "rb").read())
    fixed = []
    for base in COPY_BASES:
        if len(img) < base + 0xB25:
            continue
        ln = struct.unpack_from("<H", img, base + 1)[0]
        if img[base] != 0x02 or ln != DATA_LEN:
            continue
        if img[base + 3 + DATA_LEN] != 0x03:
            continue
        crc = crc_kermit(bytes(img[base + 1:base + 1 + 2 + DATA_LEN + 1]))
        struct.pack_into("<H", img, base + 3 + DATA_LEN + 1, crc)
        fixed.append(hex(base))
    open(dst, "wb").write(bytes(img))
    return {"in": src, "out": dst, "copies_fixed": fixed}


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        print(json.dumps(fix_image(argv[2], argv[3]), indent=2))
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        sys.stderr.write(__doc__ + "\n")
        return 2 if not files else 0
    results = [parse_image(f) for f in files]
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2,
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
