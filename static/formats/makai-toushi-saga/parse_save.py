#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Makai Toushi Sa-Ga (WonderSwan, Japan), from the
# JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Makai Toushi Sa-Ga (WonderSwan, Japan) SRAM save images to JSON.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw SRAM images
  python3 parse_save.py --fix <in> <out>            rewrite all checksums

Layout (see save.h): last-file byte at 0x3300, 3 files of 0x43B bytes at
0x3301 + n*0x43B (0x439-byte RAM image + u16 byte-sum checksum), backup
copies 0xCB1 later. A copy is valid when its marker is 1B E4 and its
checksum matches. Standard library only.
"""
import json
import struct
import sys

LAST_FILE = 0x3300
FILES_BASE = 0x3301
STRIDE = 0x43B
BODY = 0x439
BACKUP = 0xCB1
NFILES = 3
MAGIC = b"\x1b\xe4"

# Verified text codes; anything else is emitted as \xNN.
TEXT = {0x00: "\u3042", 0xD9: " "}


def decode_name(raw):
    return "".join(TEXT.get(b, "\\x%02x" % b) for b in raw)


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def decode_member(d, o):
    status = d[o]
    return {
        "status": status,
        "status_meaning": ("empty" if status == 0xFF else
                           "fallen" if status & 1 else
                           "inactive" if status & 2 else
                           "ailment-variant" if status & 0x0C else "normal"),
        "name_raw": [d[o + 1 + i] for i in range(4)],
        "name": decode_name(d[o + 1:o + 5]),
        "type": d[o + 5],
        "hp": u16(d, o + 6),
        "max_hp": u16(d, o + 8),
        "hearts_raw": d[o + 0x0A],
        "hearts": d[o + 0x0A] & 0x0F,
        "race_flags": "0x%02x" % (d[o + 0x0A] & 0xF0),
        "ability": [d[o + 0x0B + i] for i in range(4)],
        "items": [{"id": d[o + 0x0F + 2 * i], "uses": d[o + 0x10 + 2 * i]}
                  for i in range(8)],
    }


def decode_items(d, o, n):
    return [{"id": d[o + 2 * i], "uses": d[o + 2 * i + 1]} for i in range(n)]


def decode_history(d, o):
    return {
        "count": u16(d, o),
        "next": u16(d, o + 2),
        "types": list(d[o + 4:o + 104]),
        "extra": list(d[o + 104:o + 204]),
    }


def decode_body(d, o):
    frames = u32(d, o + 0xDF)
    total_min = frames // 4500
    return {
        "members": [decode_member(d, o + 0x1F * i) for i in range(4)],
        "bag": decode_items(d, o + 0x7C, 8),
        "key_items": decode_items(d, o + 0x8C, 9),
        "unknown_9e": list(d[o + 0x9E:o + 0xA2]),
        "money": u32(d, o + 0xA2),
        "progress": list(d[o + 0xA6:o + 0xAE]),
        "progress_nibbles": [(b >> 4, b & 0xF) for b in d[o + 0xA6:o + 0xAE]],
        "event_bits": d[o + 0xAE],
        "spots": [{"map": d[o + 0xAF + 4 * i], "x": d[o + 0xB0 + 4 * i],
                   "y": d[o + 0xB1 + 4 * i], "reserved": d[o + 0xB2 + 4 * i]}
                  for i in range(3)],
        "event_flags": list(d[o + 0xBB:o + 0xD6]),
        "riding": d[o + 0xD6],
        "return_point": {"map": d[o + 0xD7], "x": d[o + 0xD8],
                        "y": d[o + 0xD9]},
        "max_floor": d[o + 0xDA],
        "cur_floor": d[o + 0xDB],
        "position": {"map": d[o + 0xDC], "x": d[o + 0xDD], "y": d[o + 0xDE]},
        "play_frames": frames,
        "play_hmm": "%d:%02d" % (min(total_min // 60, 99),
                                 total_min % 60 if total_min < 6000 else 59),
        "leader": d[o + 0xE3],
        "carry_over": d[o + 0xE4],
        "clear_mark": d[o + 0xE5],
        "msg_speed": d[o + 0xE6],
        "msg_speed_shown": d[o + 0xE6] + 1,
        "options": d[o + 0xE7],
        "y_buttons": list(d[o + 0xE8:o + 0xEC]),
        "monster_book": list(d[o + 0xEC:o + 0xFF]),
        "monster_book_bits_set": sum(bin(b).count("1")
                                     for b in d[o + 0xEC:o + 0xFF]),
        "unknown_ff": list(d[o + 0xFF:o + 0x105]),
        "history": [decode_history(d, o + 0x105 + 0xCC * i) for i in range(4)],
        "magic": "%02x%02x" % (d[o + 0x435], d[o + 0x436]),
        "pad_437": list(d[o + 0x437:o + 0x439]),
    }


def decode_copy(d, off):
    body = d[off:off + BODY]
    stored = u16(d, off + BODY)
    computed = sum(body) & 0xFFFF
    checksum_ok = stored == computed
    magic_ok = bytes(body[0x435:0x437]) == MAGIC
    return {
        "offset": "0x%04x" % off,
        "checksum_stored": "0x%04x" % stored,
        "checksum_computed": "0x%04x" % computed,
        "checksum_ok": checksum_ok,
        "magic_ok": magic_ok,
        "valid": checksum_ok and magic_ok,
        "body": decode_body(d, off),
    }


def decode_image(path):
    d = open(path, "rb").read()
    if len(d) != 0x8000:
        return {"file": path, "size": len(d),
                "error": "not a 32 KiB SRAM image (internal EEPROM saves "
                         "hold no save data for this game)",
                "valid": False, "checksum_ok": False}
    last = d[LAST_FILE]
    files = []
    any_valid = False
    for n in range(NFILES):
        copies = [decode_copy(d, FILES_BASE + n * STRIDE),
                  decode_copy(d, FILES_BASE + n * STRIDE + BACKUP)]
        copies[0]["copy"] = "primary"
        copies[1]["copy"] = "backup"
        any_valid |= copies[0]["valid"] or copies[1]["valid"]
        files.append({"slot": n + 1, "copies": copies})
    return {"file": path, "size": len(d), "last_file": last,
            "last_file_valid": last <= 2, "files": files,
            "valid": bool(any_valid) and last <= 2}


def fix_image(src, dst):
    d = bytearray(open(src, "rb").read())
    if len(d) != 0x8000:
        sys.exit("fix: not a 32 KiB SRAM image: %s" % src)
    for n in range(NFILES):
        for base in (FILES_BASE + n * STRIDE,
                     FILES_BASE + n * STRIDE + BACKUP):
            s = sum(d[base:base + BODY]) & 0xFFFF
            struct.pack_into("<H", d, base + BODY, s)
    open(dst, "wb").write(d)
    print("fixed checksums: %s -> %s" % (src, dst))


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_image(argv[2], argv[3])
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        sys.exit("usage: parse_save.py <save file> [more files]\n"
                 "       parse_save.py --fix <in> <out>")
    out = [decode_image(p) for p in argv[1:]]
    json.dump(out[0] if len(out) == 1 else out, sys.stdout,
              indent=2, ensure_ascii=False)
    sys.stdout.write("\n")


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