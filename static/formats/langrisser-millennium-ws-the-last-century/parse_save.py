#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Langrisser Millennium WS: The Last Century, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Langrisser Millennium WS cart SRAM images to JSON.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>   # rewrite checksum(s) of an edited image

Standard library only. Exit status 0 unless a file cannot be read.
"""
import json
import struct
import sys

SRAM_SIZE = 0x8000
MAGIC = b"LANG"
SLOT1_OFF, SLOT1_LEN = 0x4000, 0x0CF2
SLOT2_OFF, SLOT3_OFF, SLOT23_LEN = 0x4CF8, 0x53EB, 0x06ED
MIRROR_DELTA = 0x1ADE

CHAR_NAMES = {1: "Shion", 2: "Tiana", 3: "Rukman"}
CLASS_NAMES = {0x83: "Fighter", 0x86: "Royal Guard"}
MERC_NAMES = {0: "none", 1: "soldier", 7: "pike"}


def u16(b, o):
    return b[o] | (b[o + 1] << 8)


def checksum_ok(data, off, length):
    stored_off = off + 4 + length
    calc = sum(data[off + 4:off + 4 + length]) & 0xFFFF
    stored = u16(data, stored_off)
    return calc == stored, calc, stored


def decode_char(rec):
    (cid, u1, cls, u4, u8, uc, mt, mc, up, u14, hi, u19, u1b, fl,
     st, u22, lv, eq, u26) = struct.unpack("<B2sB4s4s4sBBH4sB2sBB5s2sBB20s", rec)
    return {
        "char_id": cid,
        "char_name": CHAR_NAMES.get(cid),
        "class": cls,
        "class_name": CLASS_NAMES.get(cls),
        "merc_type": mt,
        "merc_type_name": MERC_NAMES.get(mt, f"unknown({mt})"),
        "merc_count": mc,
        "unit_ptr": f"0x{up:04x}",
        "has_item": hi,
        "status_flags": f"0x{fl:02x}",
        "level": lv,
        "equipped_item": eq,
        "unk_1b": u1b,
        "unk_stats": st.hex(),
    }


def decode_record(data, doff, length):
    r = {}
    r["scenario"] = data[doff]
    turn = u16(data, doff + 1)
    r["turn"] = None if turn == 0xFFFF else turn
    r["turn_raw"] = f"0x{turn:04x}"
    r["option1"] = data[doff + 3]
    r["option2"] = data[doff + 4]
    r["music_off"] = bool(data[doff + 5] & 1)
    money = u16(data, doff + 6)
    r["money_units"] = money
    r["money_P"] = money * 10
    r["hero_quiz"] = data[doff + 8:doff + 15].hex()
    n = data[doff + 15]
    r["item_count"] = n
    items = []
    for i in range(64):
        iid, sub = data[doff + 16 + i * 2], data[doff + 17 + i * 2]
        if iid != 0xFF or sub != 0xFF:
            items.append({"index": i, "id": iid, "sub": sub})
    r["items"] = items
    flags = data[doff + 0x90:doff + 0x110]
    r["event_flags_set"] = [i for i in range(1024)
                            if flags[(i // 16) * 2 + (1 if (i % 16) >= 8 else 0)]
                            & (1 << (i % 8))]
    tcount = data[doff + 0x1F0]
    r["tally_count"] = tcount
    tally = []
    for i in range(min(tcount, 32)):
        o = doff + 0x110 + i * 7
        t = data[o:o + 7]
        tally.append({"flags": f"0x{t[0]:02x}", "char_id": t[1],
                      "char_name": CHAR_NAMES.get(t[1]),
                      "defeats": t[2], "merc_type": t[3],
                      "merc_type_name": MERC_NAMES.get(t[3], f"unknown({t[3]})"),
                      "merc_count": t[4], "unit_b1": t[5], "unk_1b": t[6]})
    r["tally"] = tally
    r["roster"] = [decode_char(data[doff + 0x1F1 + i * 58:doff + 0x1F1 + i * 58 + 58])
                   for i in range(22)]
    if length >= 0xCF2:
        r["sortie"] = [decode_char(data[doff + 0x6ED + i * 58:doff + 0x6ED + i * 58 + 58])
                       for i in range(12)]
        r["map_units_nonempty"] = sum(
            1 for i in range(65)
            if any(data[doff + 0x9A5 + i * 13:doff + 0x9A5 + i * 13 + 13]))
    return r


def decode_slot(data, off, length):
    sig = data[off:off + 4]
    ok, calc, stored = checksum_ok(data, off, length)
    slot = {"signature": sig.decode("ascii", "replace"),
            "has_signature": sig == MAGIC,
            "checksum_ok": ok,
            "checksum_calc": f"0x{calc:04x}",
            "checksum_stored": f"0x{stored:04x}",
            "valid": sig == MAGIC and ok}
    if sig == MAGIC:
        slot["record"] = decode_record(data, off + 4, length)
    return slot


def decode_file(path):
    data = open(path, "rb").read()
    if len(data) != SRAM_SIZE:
        return {"file": path, "error": f"size {len(data)}, expected {SRAM_SIZE}",
                "valid": False}
    out = {"file": path}
    slots = [("slot1", SLOT1_OFF, SLOT1_LEN),
             ("slot2", SLOT2_OFF, SLOT23_LEN),
             ("slot3", SLOT3_OFF, SLOT23_LEN)]
    any_valid = False
    for name, off, ln in slots:
        s = decode_slot(data, off, ln)
        m = decode_slot(data, off + MIRROR_DELTA, ln)
        s["mirror_checksum_ok"] = m["checksum_ok"]
        s["mirror_matches_primary"] = (
            data[off:off + 4 + ln + 2] == data[off + MIRROR_DELTA:off + MIRROR_DELTA + 4 + ln + 2])
        out[name] = s
        any_valid = any_valid or s["valid"]
    out["unused_zero"] = not any(data[0x75BC:0x8000])
    out["valid"] = any_valid
    return out


def fix_file(src, dst):
    data = bytearray(open(src, "rb").read())
    if len(data) != SRAM_SIZE:
        sys.exit(f"error: size {len(data)}, expected {SRAM_SIZE}")
    for off, ln in ((SLOT1_OFF, SLOT1_LEN), (SLOT2_OFF, SLOT23_LEN),
                    (SLOT3_OFF, SLOT23_LEN),
                    (SLOT1_OFF + MIRROR_DELTA, SLOT1_LEN),
                    (SLOT2_OFF + MIRROR_DELTA, SLOT23_LEN),
                    (SLOT3_OFF + MIRROR_DELTA, SLOT23_LEN)):
        s = sum(data[off + 4:off + 4 + ln]) & 0xFFFF
        data[off + 4 + ln] = s & 0xFF
        data[off + 4 + ln + 1] = s >> 8
    open(dst, "wb").write(bytes(data))
    print(f"rewrote checksums: {src} -> {dst}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_file(argv[2], argv[3])
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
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
