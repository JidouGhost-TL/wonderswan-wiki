#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digimon Adventure Campaign, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Digimon Adventure Campaign SRAM image.

Usage:
    python3 parse_save.py <save file> [more files]
    python3 parse_save.py --fix <in> <out>

Decodes the raw 32 KiB cartridge SRAM image into pretty-printed JSON.
Every field from save.h is included with decoded values; the 16-byte ROM
tag is decoded from Shift-JIS to Unicode. Each framed copy reports
"checksum_ok", and the image reports "valid" (at least one copy with good
framing, length, tag and checksum, i.e. what the title screen accepts).

--fix rewrites the CRC bytes of each framed copy in place (for edited
images) and writes the result to <out>.

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

COPY1 = 0x6000
COPY2 = 0x6B29
STRIDE = 0x0B29
DATA_LEN = 0x0B1F
GIFT = 0x7800
TAG = bytes([0xD3, 0xDD, 0xD3, 0xDD, 0xC3, 0xDE, 0xBC, 0xDE,
             0xD3, 0xDD, 0x20, 0x56, 0x30, 0x30, 0x32, 0x00])


def crc16_kermit(data: bytes) -> int:
    """CRC-16/KERMIT: reflected poly 0x1021, init 0. Matches d000:0580."""
    c = 0
    for x in data:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return c & 0xFFFF


def decode_record(b: bytes) -> dict:
    return {
        "in_use": b[0],
        "species": b[1],
        "base_data_hex": b[2:18].hex(),
        "stats_a_hex": b[18:36].hex(),
        "walk_counters": [b[36], b[37]],
        "stats_b_hex": b[38:72].hex(),
    }


def decode_data(d: bytes) -> dict:
    o = 0

    def take(n):
        nonlocal o
        v = d[o:o + n]
        o += n
        return v

    tag = take(16)
    out = {
        "tag_hex": tag.hex(),
        "tag_text": tag.decode("shift_jis", errors="replace"),
        "tag_ok": bytes(tag) == TAG,
        "resume_mode": take(1)[0],
        "resume_mode_meaning": {0: "field map", 1: "card battle",
                                2: "second save path"}.get(d[16], "unknown"),
        "unk_0a4c_hex": take(4).hex(),
        "battle_counter": struct.unpack("<I", take(4))[0],
    }
    recs = [decode_record(take(72)) for _ in range(30)]
    out["digimon"] = recs
    out["digimon_used"] = [r for r in recs if r["in_use"] == 1]
    out.update({
        "unk_list_2a68_hex": take(32).hex(),
        "unk_count_2a90": take(1)[0],
        "digimon_count": take(1)[0],
        "unk_0a30_hex": take(3).hex(),
        "unk_0a34": take(1)[0],
        "unk_0a2e": take(1)[0],
        "event_triggers": list(take(18)),
        "digimon_capacity": take(1)[0],
        "species_table": list(take(113)),
        "unk_table_13b2": list(take(73)),
        "species_counters": list(take(113)),
        "unk_records_0950_hex": [take(72).hex() for _ in range(3)],
        "unk_0a36_hex": take(11).hex(),
        "map_number": take(1)[0],
        "player_x": take(1)[0],
        "player_y": take(1)[0],
        "order_table": list(take(18)),
        "flag_2858": take(1)[0],
        "event_done": list(take(12)),
        "flag_2958": take(1)[0],
        "unk_437c_hex": take(20).hex(),
        "unk_2a10": take(1)[0],
        "story_29f4": take(1)[0],
        "chapter_number": take(1)[0],
        "stage_number": take(1)[0],
        "unk_0946": list(struct.unpack("<3H", take(6))),
        "unk_133a": list(struct.unpack("<3H", take(6))),
        "unk_42f2_hex": take(3).hex(),
        "unk_287e": struct.unpack("<I", take(4))[0],
    })
    assert o == DATA_LEN, f"layout drift: {o:#x}"
    return out


def decode_copy(img: bytes, base: int, name: str) -> dict:
    res = {"slot": name, "offset": f"{base:#06x}"}
    if base + 6 > len(img):
        return res | {"framing_ok": False, "error": "image too short"}
    start = img[base]
    ln = img[base + 1] | (img[base + 2] << 8)
    res["start_marker"] = f"{start:#04x}"
    res["length"] = ln
    if start != 0x02 or base + 3 + ln + 3 > len(img):
        return res | {"framing_ok": False, "checksum_ok": False,
                      "copy_valid": False}
    end = img[base + 3 + ln]
    stored = img[base + 4 + ln] | (img[base + 5 + ln] << 8)
    calc = crc16_kermit(img[base + 1:base + 4 + ln])
    res["end_marker"] = f"{end:#04x}"
    res["stored_crc"] = f"{stored:#06x}"
    res["computed_crc"] = f"{calc:#06x}"
    res["framing_ok"] = end == 0x03 and ln == DATA_LEN
    res["checksum_ok"] = stored == calc
    if ln == DATA_LEN:
        res["data"] = decode_data(img[base + 3:base + 3 + ln])
        res["tag_ok"] = res["data"]["tag_ok"]
    else:
        res["tag_ok"] = False
    res["copy_valid"] = bool(res["framing_ok"] and res["checksum_ok"]
                             and res["tag_ok"])
    return res


def decode_image(path: str) -> dict:
    with open(path, "rb") as f:
        img = f.read()
    res = {"file": path, "size": len(img)}
    if len(img) < COPY1 + 6:
        return res | {"valid": False, "error": "not a 32 KiB SRAM image"}
    c1 = decode_copy(img, COPY1, "copy1")
    copies = [c1]
    if len(img) >= COPY2 + 6:
        copies.append(decode_copy(img, COPY2, "copy2"))
    res["copies"] = copies
    res["copies_identical"] = (
        len(img) >= COPY2 + STRIDE
        and img[COPY1:COPY1 + STRIDE] == img[COPY2:COPY2 + STRIDE])
    if len(img) >= GIFT + 16 + 72:
        gtag = img[GIFT:GIFT + 16]
        res["gift_tag_hex"] = gtag.hex()
        res["gift_tag_text"] = gtag.decode("shift_jis", errors="replace")
        res["gift_pending"] = bytes(gtag) == TAG
        res["gift_record"] = decode_record(img[GIFT + 16:GIFT + 16 + 72])
    else:
        res["gift_pending"] = False
    res["valid"] = any(c.get("copy_valid") for c in copies)
    return res


def fix_image(src: str, dst: str) -> dict:
    with open(src, "rb") as f:
        img = bytearray(f.read())
    fixed = []
    for base in (COPY1, COPY2):
        if base + 6 > len(img) or img[base] != 0x02:
            continue
        ln = img[base + 1] | (img[base + 2] << 8)
        if base + 3 + ln + 3 > len(img) or img[base + 3 + ln] != 0x03:
            continue
        crc = crc16_kermit(bytes(img[base + 1:base + 4 + ln]))
        img[base + 4 + ln] = crc & 0xFF
        img[base + 5 + ln] = crc >> 8
        fixed.append(f"{base:#06x}")
    with open(dst, "wb") as f:
        f.write(img)
    return {"in": src, "out": dst, "fixed_slots": fixed}


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        print(json.dumps(fix_image(argv[2], argv[3]), indent=2))
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        sys.stderr.write(__doc__ + "\n")
        return 2
    results = [decode_image(p) for p in argv[1:]]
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
