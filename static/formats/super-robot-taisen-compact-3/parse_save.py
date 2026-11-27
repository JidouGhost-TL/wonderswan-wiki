#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Super Robot Taisen Compact 3, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Super Robot Taisen Compact 3 (WS, Japan Rev 6) cartridge SRAM.

Usage:
  python3 parse_save.py <save.sram> [more files...]
  python3 parse_save.py --fix <in.sram> <out.sram>

Decodes the 32 KiB SRAM image into JSON: global format header, the in-battle
save (file 0), the three between-maps saves (files 1-3), per-file
"checksum_ok"/"valid" flags and an overall "valid" flag.
--fix rewrites the checksum(s) of present files plus the global checksums.
Standard library only.
"""
import json
import struct
import sys
import unicodedata

SRAM_SIZE = 0x8000
MAGIC = 0x007B

# File geometry from the ROM address tables at d000:c860-c8cf.
MAGIC_ADDR = [0x264F, 0x35F4, 0x4599, 0x553E]
SUM_ADDR = [0x2651, 0x35F6, 0x459B, 0x5540]
START_ADDR = [0x0004, 0x2653, 0x35F8, 0x459D]

# Game katakana: byte 0x3D + gojuon index (derived from the default names:
# 0x3D=ア ... 0x60=ヤ, 0x65=ル, 0x6F=ォ). 0xF0 prefixes a voiced (dakuten)
# reading of the next kana, 0xBD is ー, 0xC0 is '=', 0xFF ends the string.
_KANA = ("アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホ"
         "マミムメモヤユヨラリルレロワヲンァィゥェォ")
KATAKANA = {0x3D + i: ch for i, ch in enumerate(_KANA)}
KATAKANA[0xBD] = "ー"
KATAKANA[0xC0] = "="
DAKUTEN = 0xF0
STR_END = 0xFF


def decode_name(raw):
    """Decode a 0xFF-terminated game-charset name to Unicode."""
    out = []
    voiced = False
    for b in raw:
        if b == STR_END:
            break
        if b == DAKUTEN:
            voiced = True
            continue
        ch = KATAKANA.get(b, "\ufffd")
        if voiced:
            ch += "\u3099"  # combining dakuten: タ->ダ, ハ->バ, ...
            voiced = False
        out.append(ch)
    return unicodedata.normalize("NFC", "".join(out))


def sum_len(start, sumaddr):
    """Byte length covered by a checksum (d000:d10a: 16-byte passes, min 16)."""
    cx = (sumaddr - 2 - start) - 0x10
    n = 0
    while True:
        n += 0x10
        if n >= cx:
            break
    return n


def sum16(data, start, length):
    end = start + length
    return sum(struct.unpack("<%dH" % ((end - start) // 2), data[start:end])) & 0xFFFF


def u16(data, off):
    return struct.unpack("<H", data[off:off + 2])[0]


def u32(data, off):
    return struct.unpack("<I", data[off:off + 4])[0]


def decode_unit(rec):
    """Decode one 62-byte map-unit record."""
    return {
        "flags": rec[0],
        "acted": bool(rec[0] & 0x20),
        "active": bool(rec[1] & 0x80),
        "kind": rec[1],
        "template_id": rec[6],
        "template_id_copy": rec[8],
        "pilot_index": rec[9],
        "link_id": rec[10],
        "phase": rec[12],
        "x": rec[17],
        "y": rec[18],
        "hp": rec[19] + (rec[20] << 8),
        "en": rec[21],
        "max_hp": rec[23] + (rec[24] << 8),
        "max_en": rec[25],
        "ammo": list(rec[30:38]),
        "combat_counter": rec[38],
        "ff_block": rec[44:49].hex(),
        "turn_order": rec[49],
        "wave": list(rec[50:54]),
        "last_opponent": list(rec[54:56]),
        "side": [rec[57], rec[58]],
        "raw": rec.hex(),
    }


def decode_pilot(rec):
    """Decode one 33-byte map-pilot record."""
    return {
        "exp": rec[4],
        "morale": rec[7],
        "raw": rec.hex(),
    }


def decode_roster_a(rec):
    return {"present": rec[0], "index": rec[1], "raw": rec.hex()}


def decode_roster_b(rec):
    return {"tag": rec[0], "index": rec[1], "raw": rec.hex()}


def decode_name_block(data, base):
    mecha = bytes(data[base:base + 0x1B])
    hero = bytes(data[base + 0x1B:base + 0x35])
    nick = bytes(data[base + 0x35:base + 0x42])
    return {
        "mech": {"text": decode_name(mecha), "raw": mecha.hex()},
        "hero": {"text": decode_name(hero), "raw": hero.hex()},
        "nickname": {"text": decode_name(nick), "raw": nick.hex()},
    }


def decode_file(data, n):
    """Decode save file n (0 = in-battle, 1-3 = between-maps)."""
    global_magic = u16(data, 0x0000)
    magic = u16(data, MAGIC_ADDR[n])
    stored = u16(data, SUM_ADDR[n])
    start = START_ADDR[n]
    calc = sum16(data, start, sum_len(start, SUM_ADDR[n]))
    checksum_ok = stored == calc
    present = magic == MAGIC and magic == global_magic
    f = {
        "file": n,
        "kind": "battle" if n == 0 else "normal",
        "magic": "0x%04x" % magic,
        "present": present,
        "stored_checksum": "0x%04x" % stored,
        "calc_checksum": "0x%04x" % calc,
        "checksum_ok": checksum_ok,
        "valid": present and checksum_ok,
    }
    if n == 0:
        b = start  # 0x0004
        f["funds"] = u32(data, b)
        f["total_earned"] = u32(data, b + 4)
        f["funds_at_map_start"] = u32(data, b + 8)
        f["stage"] = u16(data, 0x10)
        f["stage_flags"] = "0x%04x" % u16(data, 0x12)
        f["turn"] = u16(data, 0x14)
        f["block_08f2"] = bytes(data[0x16:0x36]).hex()
        f["cursor"] = {"y": data[0x36], "x": data[0x37]}
        f["block_08af"] = bytes(data[0x38:0x44]).hex()
        f["words_0268"] = [u16(data, 0x44), u16(data, 0x46)]
        f["view"] = {"y": data[0x48], "x": data[0x49]}
        f["block_013c"] = bytes(data[0x4A:0x60]).hex()
        f["packed_29d1"] = data[0x4F] & 0x0F
        f["packed_396b"] = data[0x4F] & 0xF0
        f["block_015f"] = bytes(data[0x60:0x6C]).hex()
        f["total_turns"] = u16(data, 0x6C)
        f["block_0912"] = bytes(data[0x6E:0x8E]).hex()
        f["scenario"] = u16(data, 0x8E)
        f["units"] = [decode_unit(bytes(data[0x90 + i * 62:0x90 + (i + 1) * 62]))
                      for i in range(42)]
        f["pilots"] = [decode_pilot(bytes(data[0xABC + i * 33:0xABC + (i + 1) * 33]))
                       for i in range(72)]
        f["roster_a"] = [decode_roster_a(bytes(data[0x1404 + i * 20:0x1404 + (i + 1) * 20]))
                         for i in range(70)]
        f["roster_b"] = [decode_roster_b(bytes(data[0x197C + i * 35:0x197C + (i + 1) * 35]))
                         for i in range(70)]
        f["map_data"] = bytes(data[0x230E:0x230E + 0x22D]).hex()
        f["block_f5a1"] = bytes(data[0x253B:0x253B + 0x1C]).hex()
        f["names"] = decode_name_block(data, 0x2557)
        f["bytes_0963"] = list(data[0x2599:0x259C])
        f["block_2371"] = bytes(data[0x259C:0x262F]).hex()
        f["byte_3944"] = data[0x262F]
        f["byte_39a8"] = data[0x2630]
        f["bytes_0251"] = list(data[0x2631:0x2634])
        f["block_394c"] = bytes(data[0x2634:0x2634 + 0x1B]).hex()
        f["extra_39b1"] = [u16(data, o) for o in range(0x5546, 0x5556, 2)]
        f["extra_08bb"] = {"b": data[0x5556],
                           "w": [u16(data, o) for o in range(0x5557, 0x5561, 2)]}
    else:
        f["funds"] = u32(data, b := start)
        f["total_earned"] = u32(data, b + 4)
        f["total_turns"] = u16(data, b + 8)
        f["block_0912"] = bytes(data[b + 0xA:b + 0x2A]).hex()
        f["scenario"] = u16(data, b + 0x2A)
        f["roster_a"] = [decode_roster_a(bytes(data[b + 0x2C + i * 20:b + 0x2C + (i + 1) * 20]))
                         for i in range(70)]
        f["roster_b"] = [decode_roster_b(bytes(data[b + 0x5A4 + i * 35:b + 0x5A4 + (i + 1) * 35]))
                         for i in range(70)]
        f["block_f5a1"] = bytes(data[b + 0xF36:b + 0xF52]).hex()
        f["names"] = decode_name_block(data, b + 0xF52)
        f["bytes_0963"] = list(data[b + 0xF94:b + 0xF97])
        f["unused"] = bytes(data[b + 0xF97:b + 0xFA1]).hex()
    return f


def decode_sram(data):
    glob_magic = u16(data, 0x0000)
    glob_sum = u16(data, 0x0002)
    glob_magic2 = u16(data, 0x5542)
    glob_sum2 = u16(data, 0x5544)
    calc = sum16(data, 0x0004, sum_len(0x0004, 0x5544))
    checksum_ok = glob_sum == calc == glob_sum2
    formatted = glob_magic == MAGIC == glob_magic2
    files = [decode_file(data, n) for n in range(4)]
    return {
        "medium": "cartridge SRAM",
        "size": len(data),
        "global_magic": "0x%04x" % glob_magic,
        "global_magic_copy": "0x%04x" % glob_magic2,
        "global_checksum": "0x%04x" % glob_sum,
        "global_checksum_copy": "0x%04x" % glob_sum2,
        "global_calc_checksum": "0x%04x" % calc,
        "checksum_ok": checksum_ok,
        "formatted": formatted,
        "valid": formatted and checksum_ok,
        "files": files,
        "live_names": decode_name_block(data, 0x5C2A),
        "work_5561": bytes(data[0x5561:0x5A2A]).hex()[:64] + "...",
        "flags_5a2a": bytes(data[0x5A2A:0x5C2A]).hex()[:64] + "...",
    }


def fix_checksums(data):
    """Recompute checksums of present files + global copies (game writer order)."""
    data = bytearray(data)
    for n in range(4):
        if u16(data, MAGIC_ADDR[n]) == MAGIC and u16(data, 0x0000) == MAGIC:
            start = START_ADDR[n]
            struct.pack_into("<H", data, SUM_ADDR[n],
                             sum16(data, start, sum_len(start, SUM_ADDR[n])))
    g = sum16(data, 0x0004, sum_len(0x0004, 0x5544))
    struct.pack_into("<H", data, 0x0002, g)
    struct.pack_into("<H", data, 0x5544, g)
    return bytes(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = open(argv[2], "rb").read()
        if len(data) != SRAM_SIZE:
            sys.exit("need a %d-byte SRAM image, got %d bytes" % (SRAM_SIZE, len(data)))
        open(argv[3], "wb").write(fix_checksums(data))
        print("wrote %s" % argv[3])
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.exit("usage: parse_save.py <save.sram> [more ...] | --fix <in> <out>")
    results = []
    for p in paths:
        data = open(p, "rb").read()
        if len(data) != SRAM_SIZE:
            results.append({"file": p, "error":
                            "need %d-byte SRAM image, got %d" % (SRAM_SIZE, len(data)),
                            "valid": False, "checksum_ok": False})
            continue
        r = decode_sram(data)
        r["file"] = p
        results.append(r)
    print(json.dumps(results[0] if len(results) == 1 else results,
                     indent=2, ensure_ascii=False))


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
