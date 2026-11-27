#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digital Monster Ver. WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for Digital Monster Ver. WonderSwan cartridge SRAM.

Usage:
    python3 parse_save.py <save file> [more files]   decode raw image(s) to JSON
    python3 parse_save.py --fix <in> <out>            rewrite checksum(s) of an edited image

Layout (cart SRAM, 32 KiB): work memory 0000-6FFF (wiped at power-on, not
part of the save), save block 7000-735F, hourly backup 735A-76B9 (written
but never loaded), 76BA-7FFF unused. The game does not use the internal
EEPROM. Standard library only, Python 3.11+.
"""

import json
import struct
import sys

SRAM_SIZE = 0x8000
SAVE_BASE = 0x7000
SAVE_LEN = 0x35A          # data length (header 0x142 + 8 records x 0x43)
DATA_OFF = SAVE_BASE + 3  # start of data part
HDR_LEN = 0x142
REC_LEN = 0x43
NREC = 8
BACKUP_BASE = SAVE_BASE + SAVE_LEN  # 0x735A


def crc16_kermit(data, init=0):
    """CRC-16/KERMIT: reflected poly 0x8408, init 0, no xor-out."""
    c = init
    for x in data:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return c & 0xFFFF


def check_block(img, base):
    """Verify one save block. Returns dict with fields and checksum_ok."""
    if len(img) < base + 6:
        return {"present": False, "reason": "image too small"}
    stx = img[base]
    (length,) = struct.unpack_from("<H", img, base + 1)
    etx_off = base + 3 + length
    crc_off = base + 4 + length
    if len(img) < crc_off + 2:
        return {"present": False, "reason": "image too small"}
    etx = img[etx_off]
    stored = img[crc_off] | (img[crc_off + 1] << 8)  # low byte first
    calc = crc16_kermit(img[base + 1:crc_off])
    ok = stx == 0x02 and length == SAVE_LEN and etx == 0x03 and stored == calc
    return {
        "present": True,
        "start_marker": stx,
        "start_marker_ok": stx == 0x02,
        "data_length": length,
        "length_ok": length == SAVE_LEN,
        "end_marker": etx,
        "end_marker_ok": etx == 0x03,
        "stored_crc": "0x%04x" % stored,
        "computed_crc": "0x%04x" % calc,
        "checksum_ok": stored == calc,
        "valid": ok,
    }


def decode_header(data):
    """Decode the 0x142-byte header (data[0:0x142])."""
    h = {}
    h["clock_ticks"] = data[0]
    h["clock_seconds"] = data[1]
    h["clock_minutes"] = data[2]
    h["clock_hours"] = data[3]
    h["clock_display"] = "%02d:%02d:%02d" % (data[3], data[2], data[1])
    h["clock_speed"] = data[4]
    (h["battle_counter_a"],) = struct.unpack_from("<I", data, 5)
    (h["battle_counter_b"],) = struct.unpack_from("<I", data, 9)
    (h["hours_played"],) = struct.unpack_from("<I", data, 13)
    h["unknown_0ed7"] = data[17]
    h["state_flags"] = data[18]
    h["list_a"] = list(data[19:24])
    h["list_a_counts"] = list(data[24:29])
    (h["money"],) = struct.unpack_from("<H", data, 29)
    h["list_b"] = list(data[31:61])
    recs_c = []
    for i in range(10):
        r = bytes(data[61 + i * 25:61 + (i + 1) * 25])
        recs_c.append({
            "bytes_0_9": list(r[0:10]),
            "bytes_10_18": list(r[10:19]),
            "bytes_19_24": list(r[19:25]),
        })
    h["records_c"] = recs_c
    flags = list(data[311:321])
    h["flag_bytes"] = flags
    h["flags_set"] = [i for i in range(80) if flags[i // 8] >> (i % 8) & 1]
    last = data[321]
    h["flags_80_81_and_const"] = last
    h["flag_80"] = bool(last & 0x01)
    h["flag_81"] = bool(last & 0x02)
    h["const_high_6_bits"] = "0x%02x" % (last & 0xFC)
    return h


def decode_record(r):
    """Decode one 0x43-byte creature record (bytes-like of length 0x43)."""
    (state,) = struct.unpack_from("<H", r, 0x00)
    words_02 = list(struct.unpack_from("<4H", r, 0x02))
    (word_0a,) = struct.unpack_from("<H", r, 0x0A)
    (stat2,) = struct.unpack_from("<H", r, 0x2D)
    (word_40,) = struct.unpack_from("<H", r, 0x40)
    return {
        "state": state,
        "words_02_0a": words_02,
        "word_0a": word_0a,
        "byte_0c": r[0x0C],
        "species": r[0x0D],
        "name_bytes_0e_15": list(r[0x0E:0x16]),
        "marker_16": r[0x16],
        "byte_17": r[0x17],
        "table_value_18": r[0x18],
        "bytes_19_1a": list(r[0x19:0x1B]),
        "table_value_1b": r[0x1B],
        "birth_hour": r[0x1C],
        "birth_minute": r[0x1D],
        "bytes_1e_20": list(r[0x1E:0x21]),
        "table_value_21": r[0x21],
        "stat1_current_max_base": list(r[0x22:0x25]),
        "byte_25": r[0x25],
        "timer_26": r[0x26],
        "bytes_27_2b": list(r[0x27:0x2C]),
        "const_2c": r[0x2C],
        "stat2": stat2,
        "bytes_2f_31": list(r[0x2F:0x32]),
        "words_32_36": list(struct.unpack_from("<3H", r, 0x32)),
        "table_value_38": r[0x38],
        "kind_list_39_3e": list(r[0x39:0x3F]),
        "group_3f": r[0x3F],
        "word_40": word_40,
        "byte_42": r[0x42],
    }


def decode_sram(img, name):
    out = {"file": name, "medium": "cartridge SRAM", "size": len(img)}
    if len(img) != SRAM_SIZE:
        out["valid"] = False
        out["error"] = "expected %d-byte SRAM image, got %d" % (SRAM_SIZE, len(img))
        return out
    blk = check_block(img, SAVE_BASE)
    out["save_block"] = {"offset": "0x7000", **blk}
    out["checksum_ok"] = blk.get("checksum_ok", False)
    out["valid"] = blk.get("valid", False)
    if blk["present"] and blk["start_marker_ok"] and blk["length_ok"]:
        data = img[DATA_OFF:DATA_OFF + SAVE_LEN]
        out["header"] = decode_header(data[0:HDR_LEN])
        out["records"] = [
            {"index": n, "offset": "0x%04x" % (0x7145 + n * REC_LEN),
             **decode_record(data[HDR_LEN + n * REC_LEN:HDR_LEN + (n + 1) * REC_LEN])}
            for n in range(NREC)
        ]
    # Hourly backup copy (written but never loaded by the game).
    bkp = check_block(img, BACKUP_BASE)
    out["hourly_backup"] = {
        "offset": "0x735a",
        "note": "same layout as the main block; never loaded (loader only "
                "checks the main copy), and its first 6 bytes are destroyed "
                "by every main-copy save",
        **bkp,
    }
    out["internal_eeprom_used"] = False
    out["unused_76ba_7fff"] = "zero" if all(v == 0 for v in img[0x76BA:]) else "nonzero"
    return out


def decode_file(path):
    try:
        with open(path, "rb") as f:
            img = f.read()
    except OSError as e:
        return {"file": path, "valid": False, "error": str(e)}
    if len(img) == SRAM_SIZE:
        return decode_sram(img, path)
    if len(img) == 128:
        return {"file": path, "medium": "console internal EEPROM",
                "used_by_game": False, "valid": False,
                "reason": "this game keeps its save in cartridge SRAM only; "
                          "the internal EEPROM is never written"}
    return decode_sram(img, path)


def fix_file(src, dst):
    with open(src, "rb") as f:
        img = bytearray(f.read())
    if len(img) != SRAM_SIZE:
        raise SystemExit("fix expects a %d-byte SRAM image" % SRAM_SIZE)
    if img[SAVE_BASE] != 0x02:
        raise SystemExit("no save block (start marker is not 02)")
    (length,) = struct.unpack_from("<H", img, SAVE_BASE + 1)
    crc = crc16_kermit(img[SAVE_BASE + 1:SAVE_BASE + 4 + length])
    img[SAVE_BASE + 4 + length] = crc & 0xFF
    img[SAVE_BASE + 5 + length] = (crc >> 8) & 0xFF
    with open(dst, "wb") as f:
        f.write(img)
    print("wrote %s with CRC 0x%04x" % (dst, crc))


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_file(argv[2], argv[3])
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or argv[1:] and argv[1] in ("-h", "--help"):
        print(__doc__.strip())
        return
    results = [decode_file(p) for p in paths]
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2))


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
