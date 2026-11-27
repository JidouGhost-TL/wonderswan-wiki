#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Cardcaptor Sakura - Sakura to Fushigi na Clow Card,
# from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Cardcaptor Sakura (WonderSwan) raw save image into JSON.

Usage:
  python3 parse_save.py <save file> [more files]   decode .sram (and .ieep) images
  python3 parse_save.py --fix <in> <out>             rewrite checksums of occupied records

Save layout (cartridge SRAM, 32 KiB): three diary slots at 0x7000/0x7070/0x70E0
(stride 0x70) plus an options record at 0x7150 (slot index 3 of the same
record format). Each record: [02][u16le len][payload][03][u16le CRC-16/KERMIT
over len..end-tag]. The console internal EEPROM (.ieep) is not used by this game.
"""
import json
import sys

WEEKDAYS = ["Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"]
WEEKDAYS_JP = ["\u65e5", "\u6708", "\u706b", "\u6c34", "\u6728", "\u91d1", "\u571f"]


def crc16_kermit(data):
    """CRC-16/KERMIT: reflected poly 0x8408, init 0. Matches d000:0530."""
    c = 0
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return c


def card_bits(table):
    """2-bit card fields -> (held_count, [card indices with low bit set])."""
    held = []
    for i in range(52):
        if table[i // 4] & (1 << (2 * (i % 4))):
            held.append(i)
    return len(held), held


def decode_diary(payload):
    assert len(payload) == 0x66
    money = payload[0x2E] | payload[0x2F] << 8
    der_a = payload[0x30] | payload[0x31] << 8
    der_b = payload[0x32] | payload[0x33] << 8
    stats = list(payload[0x59:0x5D])
    stat5 = payload[0x5D]
    exp_a = max((stats[0] + stats[1]) * 2 - stat5 // 10, 4)
    exp_b = max((stats[2] + stats[3]) * 2 - stat5 // 10, 4)
    month, day, wd = payload[0x5F], payload[0x60], payload[0x61]
    n_held, held = card_bits(payload[0x4A:0x57])
    bought = payload[0x48] | payload[0x49] << 8
    return {
        "event_flags": payload[0x00:0x2E].hex(),
        "money": money,
        "derived_a": der_a,
        "derived_b": der_b,
        "derived_ok": (der_a == exp_a and der_b == exp_b),
        "unknown_0b10": list(payload[0x34:0x38]),
        "affinity": list(payload[0x38:0x48]),
        "bought_items": bought,
        "bought_item_bits": [i for i in range(16) if bought & (1 << i)],
        "cards_held": n_held,
        "cards_held_list": held,
        "cards_raw": payload[0x4A:0x57].hex(),
        "unknown_0b33": list(payload[0x57:0x59]),
        "ability_stats": stats,
        "stat5": stat5,
        "unknown_0b3a": payload[0x5E],
        "month": month,
        "day": day,
        "weekday": wd,
        "date": "%d/%d (%s)" % (month, day, WEEKDAYS[wd] if wd < 7 else "?"),
        "unknown_0b3e": payload[0x62],
        "week": payload[0x63],
        "daily_choices": list(payload[0x64:0x66]),
    }


def decode_options(payload):
    assert len(payload) == 0x14
    n_album, album = card_bits(payload[0x00:0x0D])
    return {
        "album_raw": payload[0x00:0x0D].hex(),
        "album_cards": n_album,
        "album_cards_list": album,
        "unknown_0b57": payload[0x0D],
        "title_menu_level": payload[0x0E],
        "button_layout": payload[0x0F],
        "text_speed": payload[0x10],
        "cards_per_diary": list(payload[0x11:0x14]),
    }


def decode_record(img, off, payload_len, decode_fn):
    rec = {"offset": "0x%04x" % off}
    tag = img[off]
    rec["tag"] = tag
    rec["occupied"] = (tag == 0x02)
    if not rec["occupied"]:
        rec["checksum_ok"] = False
        return rec
    ln = img[off + 1] | img[off + 2] << 8
    rec["length"] = ln
    if ln != payload_len:
        rec["checksum_ok"] = False
        rec["error"] = "bad length %d, want %d" % (ln, payload_len)
        return rec
    body = img[off + 1:off + 4 + ln]  # len + payload + end tag
    stored = img[off + 4 + ln] | img[off + 5 + ln] << 8
    rec["end_tag"] = img[off + 3 + ln]
    rec["stored_crc"] = "0x%04x" % stored
    calc = crc16_kermit(body)
    rec["computed_crc"] = "0x%04x" % calc
    rec["checksum_ok"] = (stored == calc and rec["end_tag"] == 0x03)
    rec.update(decode_fn(img[off + 3:off + 3 + ln]))
    return rec


def decode_sram(img, name):
    diaries = [decode_record(img, 0x7000 + i * 0x70, 0x66, decode_diary)
               for i in range(3)]
    options = decode_record(img, 0x7150, 0x14, decode_options)
    return {
        "file": name,
        "medium": "SRAM",
        "size": len(img),
        "valid": options["checksum_ok"],
        "options": options,
        "diaries": diaries,
    }


def decode_ieep(img, name):
    return {
        "file": name,
        "medium": "internal EEPROM",
        "size": len(img),
        "valid": True,
        "note": "not used by this game (identical across all saves examined)",
        "nonzero_bytes": sum(1 for b in img if b),
    }


def decode_file(path):
    img = open(path, "rb").read()
    if len(img) == 128:
        return decode_ieep(img, path)
    if len(img) < 0x716A:
        return {"file": path, "valid": False,
                "error": "too small (%d bytes)" % len(img)}
    return decode_sram(img, path)


def fix_file(src, dst):
    img = bytearray(open(src, "rb").read())
    fixed = []
    for off, ln in ((0x7000, 0x66), (0x7070, 0x66), (0x70E0, 0x66),
                    (0x7150, 0x14)):
        if img[off] != 0x02:
            continue
        if img[off + 1] | img[off + 2] << 8 != ln:
            continue
        c = crc16_kermit(img[off + 1:off + 4 + ln])
        img[off + 4 + ln] = c & 0xFF
        img[off + 5 + ln] = c >> 8
        fixed.append("0x%04x=0x%04x" % (off, c))
    open(dst, "wb").write(img)
    return fixed


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fixed = fix_file(argv[2], argv[3])
        print(json.dumps({"in": argv[2], "out": argv[3], "fixed": fixed},
                         indent=2))
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.stderr.write(__doc__ + "\n")
        return 2
    results = [decode_file(p) for p in paths]
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2,
                     ensure_ascii=False))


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
