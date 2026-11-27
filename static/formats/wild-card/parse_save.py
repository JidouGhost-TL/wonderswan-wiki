#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Wild Card, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Wild Card 32 KiB cartridge-SRAM image to JSON.

Usage:
  python3 parse_save.py <save.sram> [more.sram ...]
  python3 parse_save.py --fix <edited.sram> <fixed.sram>

For each input file prints one pretty-printed JSON object:
  signature_ok, files[3] {tag, valid, checksum_ok, ...}, suspend {...},
  album {...}, valid (image holds at least one loadable game).

--fix recomputes the checksums of every USED file / suspend snapshot and
writes the corrected image. Standard library only, Python 3.11+.
"""

import json
import struct
import sys

SIG = b"WILDCARDSD927Ver"
TAG_USED = b"THISAREAISUSED!!"
TAG_EMPTY = b"THISAREAISEMPTY!"
ALBUM_TAG = b"INITIALIZEDforGC"
MAGIC = b"CS"

FILE_BASES = (0x50, 0xE50, 0x1C50)
FILE_SIZE = 0xE00
FILE_WORDS = 0x6F8          # u16le words covered by the file checksum
FILE_CK_OFF = 0xDF8         # magic + 3 checksum words, relative to file base
SUSP_BASE = 0x2A50
SUSP_WORDS = 0x2A78
SUSP_CK_OFF = 0x7F48
ALBUM_TAG_OFF = 0x7F50
ALBUM_OFF = 0x7F60
ALBUM_SIZE = 0x80


def checksum48(data, base, nwords):
    """48-bit sum of nwords little-endian u16 words (f000:0911/0a37)."""
    total = 0
    for i in range(nwords):
        total += struct.unpack_from("<H", data, base + 2 * i)[0]
    return total & 0xFFFFFFFFFFFF


def read_checksum(data, off):
    magic = bytes(data[off:off + 2])
    lo, mid, hi = struct.unpack_from("<HHH", data, off + 2)
    return magic, lo | (mid << 16) | (hi << 32)


def write_checksum(data, base, nwords, off):
    data[off:off + 2] = MAGIC
    total = checksum48(data, base, nwords)
    struct.pack_into("<HHH", data, off + 2,
                     total & 0xFFFF, (total >> 16) & 0xFFFF,
                     (total >> 32) & 0xFFFF)
    return total


def unpack_nibbles(packed):
    """One saved byte -> two RAM low-nibbles: RAM[2k], RAM[2k+1] (f000:0b48)."""
    out = []
    for b in packed:
        out.append(b & 0x0F)
        out.append((b >> 4) & 0x0F)
    return out


def flag_bits(flagbytes):
    """Bit n = byte n/8, mask 0x80>>(n%8) (f000:2c41). Returns sorted id list."""
    return [n for n in range(len(flagbytes) * 8)
            if flagbytes[n // 8] & (0x80 >> (n % 8))]


def decode_file(data, n):
    base = FILE_BASES[n]
    blk = data[base:base + FILE_SIZE]
    tag = bytes(blk[0:0x10])
    is_used = tag == TAG_USED
    magic, stored = read_checksum(data, base + FILE_CK_OFF)
    computed = checksum48(data, base, FILE_WORDS)
    checksum_ok = magic == MAGIC and stored == computed
    frames, sec, minute, hour = blk[0xDA4:0xDA8]
    return {
        "slot": n + 1,
        "offset": "0x%04X" % base,
        "tag": tag.decode("ascii", errors="replace"),
        "used": is_used,
        "checksum_ok": checksum_ok,
        "checksum_stored": "0x%012X" % stored,
        "checksum_computed": "0x%012X" % computed,
        # valid = what the boot check (f000:095a via f000:445d) accepts:
        # tag USED and checksum match.
        "valid": bool(is_used and checksum_ok),
        "progress_block_c400": bytes(blk[0x010:0x110]).hex(" "),
        "packed_ca00": bytes(blk[0x110:0x310]).hex(" "),
        "packed_ca00_unpacked": unpack_nibbles(blk[0x110:0x310]),
        "packed_records": bytes(blk[0x310:0xD10]).hex(" "),
        "packed_records_unpacked": unpack_nibbles(blk[0x310:0xD10]),
        "seen_flags": flag_bits(blk[0xD10:0xD90]),
        "seen_flags_raw": bytes(blk[0xD10:0xD90]).hex(" "),
        "party_ids": list(blk[0xD90:0xD95]),
        "second_list": list(blk[0xD95:0xD9A]),
        "start_table": list(blk[0xD9A:0xDA4]),
        "play_time": {"frames": frames, "seconds": sec,
                      "minutes": minute, "hours": hour,
                      "text": "%d:%02d:%02d+%df" % (hour, minute, sec,
                                                    frames)},
        "var_0674": "0x%04X" % struct.unpack_from("<H", blk, 0xDA8)[0],
        "var_06fc": list(blk[0xDAA:0xDAE]),
    }


# (SRAM offset, size, RAM source, packed?) for the suspend snapshot (f000:f183).
SUSP_BLOCKS = (
    (0x2A60, 0x200, "0600", False),
    (0x2C60, 0x014, "0980", False),
    (0x2C74, 0x100, "0800", False),
    (0x2D74, 0x080, "0a00", False),
    (0x2DF4, 0x400, "c000", False),
    (0x31F4, 0x100, "c400", False),
    (0x32F4, 0x100, "c500", False),
    (0x33F4, 0x200, "c600", True),
    (0x35F4, 0x200, "ca00", True),
    (0x37F4, 0x280, "ce00", True),
    (0x3A74, 0xA00, "d300", True),
    (0x4474, 0x080, "e700", False),
    (0x44F4, 0x00A, "e780", False),
    (0x44FE, 0x00A, "e78a", False),
    (0x4508, 0x3400, "4600", False),
    (0x7908, 0x400, "ea00", False),
    (0x7D08, 0x200, "fc00", False),
)


def decode_suspend(data):
    tag = bytes(data[SUSP_BASE:SUSP_BASE + 0x10])
    is_used = tag == TAG_USED
    magic, stored = read_checksum(data, SUSP_CK_OFF)
    computed = checksum48(data, SUSP_BASE, SUSP_WORDS)
    checksum_ok = magic == MAGIC and stored == computed
    blocks = []
    for off, size, ram, packed in SUSP_BLOCKS:
        raw = bytes(data[off:off + size])
        entry = {"sram_offset": "0x%04X" % off, "ram": ram,
                 "size": "0x%X" % size, "packed": packed}
        if size <= 0x400:
            entry["hex"] = raw.hex(" ")
        else:
            entry["hex_head"] = raw[:64].hex(" ")
            entry["hex_note"] = "%d bytes total" % size
        if packed and size <= 0xA00:
            entry["unpacked"] = unpack_nibbles(raw)
        blocks.append(entry)
    # play time inside the suspended 0600 block (RAM 0670 -> SRAM 0x2AD0)
    frames, sec, minute, hour = data[0x2AD0:0x2AD4]
    return {
        "tag": tag.decode("ascii", errors="replace"),
        "used": is_used,
        "checksum_ok": checksum_ok,
        "checksum_stored": "0x%012X" % stored,
        "checksum_computed": "0x%012X" % computed,
        # valid = what Continue needs (f000:0af5 via f000:4436).
        "valid": bool(is_used and checksum_ok),
        "play_time": {"frames": frames, "seconds": sec,
                      "minutes": minute, "hours": hour,
                      "text": "%d:%02d:%02d+%df" % (hour, minute, sec,
                                                    frames)},
        "blocks": blocks,
    }


def decode_image(path):
    data = bytearray(open(path, "rb").read())
    if len(data) != 0x8000:
        raise SystemExit("not a 32 KiB SRAM image: %s (%d bytes)"
                         % (path, len(data)))
    sig = bytes(data[0x10:0x20])
    signature_ok = sig == SIG
    last_file = struct.unpack_from("<H", data, 0x20)[0]
    files = [decode_file(data, n) for n in range(3)]
    suspend = decode_suspend(data)
    album_tag = bytes(data[ALBUM_TAG_OFF:ALBUM_TAG_OFF + 0x10])
    album = {
        "tag": album_tag.decode("ascii", errors="replace"),
        "tag_ok": album_tag == ALBUM_TAG,
        "flags_set": flag_bits(data[ALBUM_OFF:ALBUM_OFF + ALBUM_SIZE]),
        "flags_set_count": len(flag_bits(data[ALBUM_OFF:
                                                 ALBUM_OFF + ALBUM_SIZE])),
    }
    return {
        "file": path,
        "signature": sig.decode("ascii", errors="replace"),
        "signature_ok": signature_ok,
        "last_file": last_file,
        "build_date": bytes(data[0x30:0x40]).decode("ascii",
                                                    errors="replace"),
        "files": files,
        "suspend": suspend,
        "album": album,
        "valid": bool(signature_ok and
                      (any(f["valid"] for f in files) or suspend["valid"])),
    }


def fix_image(src, dst):
    data = bytearray(open(src, "rb").read())
    if len(data) != 0x8000:
        raise SystemExit("not a 32 KiB SRAM image: %s" % src)
    fixed = []
    for n, base in enumerate(FILE_BASES):
        if bytes(data[base:base + 0x10]) == TAG_USED:
            total = write_checksum(data, base, FILE_WORDS, base + FILE_CK_OFF)
            fixed.append("file%d=0x%012X" % (n + 1, total))
    if bytes(data[SUSP_BASE:SUSP_BASE + 0x10]) == TAG_USED:
        total = write_checksum(data, SUSP_BASE, SUSP_WORDS, SUSP_CK_OFF)
        fixed.append("suspend=0x%012X" % total)
    open(dst, "wb").write(data)
    print("fixed %s -> %s: %s" % (src, dst, ", ".join(fixed) or "nothing USED"))


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_image(argv[2], argv[3])
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        raise SystemExit(__doc__.strip().splitlines()[0] +
                         "\n" + "\n".join(__doc__.strip().splitlines()[2:6]))
    for path in argv[1:]:
        print(json.dumps(decode_image(path), indent=2))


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
