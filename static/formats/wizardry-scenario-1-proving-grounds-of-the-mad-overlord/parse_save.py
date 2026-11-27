#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Wizardry Scenario 1 - Proving Grounds of the Mad Overlord, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Wizardry Scenario 1 (WSC, Japan) cartridge-SRAM image into JSON.

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)

Standard library only. Exit status 0 unless a file cannot be read.
"""
import json
import struct
import sys

SIG1 = b"WANDER SWAN WIZ1"
SIG2 = b"2000BANDAI/STING"
SUM_LO, SUM_HI, SUM_AT = 0x2FC2, 0x4152, 0x4152
BACK_LO, BACK_HI, BACK_SUM = 0x4322, 0x54B2, 0x54B2

# Font-tile -> Unicode. Hiragana/katakana in gojuon order, decoded from the
# on-screen text buffers (SRAM 0x1602) matched against screenshots.
_HIRA = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん"
_HIRA_SMALL = "ぁぃぅぇぉっゃゅょ"
_KATA_SMALL = "ァィゥェォャュョッ"
_KATA = "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワン"
_DAKU = str.maketrans({
    "か": "が", "き": "ぎ", "く": "ぐ", "け": "げ", "こ": "ご",
    "さ": "ざ", "し": "じ", "す": "ず", "せ": "ぜ", "そ": "ぞ",
    "た": "だ", "ち": "ぢ", "つ": "づ", "て": "で", "と": "ど",
    "は": "ば", "ひ": "び", "ふ": "ぶ", "へ": "べ", "ほ": "ぼ",
    "カ": "ガ", "キ": "ギ", "ク": "グ", "ケ": "ゲ", "コ": "ゴ",
    "サ": "ザ", "シ": "ジ", "ス": "ズ", "セ": "ゼ", "ソ": "ゾ",
    "タ": "ダ", "チ": "ヂ", "ツ": "ヅ", "テ": "デ", "ト": "ド",
    "ハ": "バ", "ヒ": "ビ", "フ": "ブ", "ヘ": "ベ", "ホ": "ボ",
})
_HANDAKU = str.maketrans({"は": "ぱ", "ひ": "ぴ", "ふ": "ぷ", "へ": "ぺ", "ほ": "ぽ",
                          "ハ": "パ", "ヒ": "ピ", "フ": "プ", "ヘ": "ペ", "ホ": "ポ"})


def tile_char(t):
    if t == 0x00:
        return " "
    if 0x01 <= t <= 0x0A:
        return "0123456789"[t - 1]
    if 0x0B <= t <= 0x24:
        return chr(ord("A") + t - 0x0B)
    if t == 0x26:
        return "?"
    if t == 0x27:
        return "ー"
    if t == 0x29:
        return "/"
    if t == 0x2C:
        return "、"
    if t == 0x2D:
        return "("
    if t == 0x2E:
        return ")"
    if 0x30 <= t <= 0x30 + len(_HIRA) - 1:
        return _HIRA[t - 0x30]
    if 0x5E <= t <= 0x5E + len(_HIRA_SMALL) - 1:
        return _HIRA_SMALL[t - 0x5E]
    if 0x68 <= t <= 0x68 + len(_KATA_SMALL) - 1:
        return _KATA_SMALL[t - 0x68]
    if 0x71 <= t <= 0x71 + len(_KATA) - 1:
        return _KATA[t - 0x71]
    if t == 0xA8:
        return "。"
    return None


def decode_name(raw):
    """Raw 10-byte name field -> (text, tile list). 0x02 prefix, 0xFF end."""
    tiles = []
    for b in raw:
        if b == 0xFF:
            break
        tiles.append(b)
    if tiles and tiles[0] == 0x02:
        tiles = tiles[1:]
    out = ""
    for t in tiles:
        if t == 0x9E and out:
            out = out[:-1] + out[-1].translate(_DAKU)
        elif t == 0x9F and out:
            out = out[:-1] + out[-1].translate(_HANDAKU)
        else:
            c = tile_char(t)
            out += c if c is not None else "{%02X}" % t
    return out, tiles


ALIGN = {0: "G", 1: "N", 2: "E"}
RACE = {0: "human", 1: "elf", 2: "dwarf", 3: "gnome", 4: "hobbit"}
CLASS = {0: "fighter", 1: "mage", 2: "priest", 3: "thief",
         4: "bishop", 5: "samurai", 6: "lord", 7: "ninja"}
STAT_NAMES = ["str", "iq", "pie", "vit", "agi", "luk"]


def u16(b):
    return struct.unpack("<H", b)[0]


def u32(b):
    return struct.unpack("<I", b)[0]


def s8(v):
    return v - 256 if v >= 128 else v


def circles(block):
    out = []
    for w in struct.unpack("<7H", block):
        out.append({"word": "0x%04x" % w, "known_mask": "0x%02x" % (w & 0xFF),
                    "known_count": bin(w & 0xFF).count("1"),
                    "points": "0x%02x" % ((w >> 8) & 0xFF)})
    return out


def decode_record(rec, idx):
    name_text, name_tiles = decode_name(rec[0x00:0x0A])
    ac = s8(rec[0x15])
    status = u16(rec[0x5C:0x5E])
    lab = []
    if status & 0x0001:
        lab.append("away")
    if status & 0x0040:
        lab.append("dead")
    if status & 0x0080:
        lab.append("ashes")
    if status & 0x0100:
        lab.append("lost")
    if status & 0x8000:
        lab.append("unavailable?")
    if not lab and status == 0:
        lab.append("ok")
    n_count = rec[0x2F]
    return {
        "index": idx,
        "name": name_text,
        "name_tiles": ["%02x" % t for t in name_tiles],
        "level": u16(rec[0x0A:0x0C]),
        "unknown_0c": u16(rec[0x0C:0x0E]),
        "hp": u16(rec[0x0E:0x10]),
        "hp_max": u16(rec[0x10:0x12]),
        "ac_base": s8(rec[0x12]),
        "ac_mod1": s8(rec[0x13]),
        "ac_mod2": s8(rec[0x14]),
        "ac": ac,
        "ac_shown": ac + s8(rec[0x13]) + s8(rec[0x14]),
        "stats": {n: rec[0x16 + i] for i, n in enumerate(STAT_NAMES)},
        "alignment": ALIGN.get(rec[0x1C], "?(%d)" % rec[0x1C]),
        "age": rec[0x1D],
        "race": RACE.get(rec[0x1E], "unknown(%d)" % rec[0x1E]),
        "class": CLASS.get(rec[0x1F], "unknown(%d)" % rec[0x1F]),
        "saves": list(rec[0x20:0x25]),
        "item_props": "0x%04x" % u16(rec[0x25:0x27]),
        "attacks": rec[0x27],
        "to_hit": rec[0x28],
        "regen": s8(rec[0x29]),
        "damage": {"p0": rec[0x2A], "spread": rec[0x2B], "minimum": rec[0x2C]},
        "critical": rec[0x2D],
        "maze_slot": rec[0x2E],
        "item_count": n_count,
        "mage_spells": circles(rec[0x30:0x3E]),
        "priest_spells": circles(rec[0x3E:0x4C]),
        "items": [{"id": rec[0x4C + i * 2],
                   "flags": "0x%02x" % rec[0x4C + i * 2 + 1],
                   "worn": bool(rec[0x4C + i * 2 + 1] & 0x02),
                   "cursed": bool(rec[0x4C + i * 2 + 1] & 0x04)}
                  for i in range(8)],
        "status": "0x%04x" % status,
        "status_labels": lab,
        "exp": int.from_bytes(rec[0x5E:0x64], "little"),
        "gold": int.from_bytes(rec[0x64:0x6A], "little"),
        "age_days": u16(rec[0x6A:0x6C]),
        "unknown_6b": rec[0x6B:0x6F].hex(),
    }


def decode(path):
    data = open(path, "rb").read()
    if len(data) < 0x8000:
        return {"file": path, "error": "short file (%d bytes)" % len(data),
                "valid": False, "checksum_ok": False}
    sig_ok = data[0x2FB2:0x2FC2] == SIG1 and data[0x7FF0:0x8000] == SIG2
    total = sum(data[SUM_LO:SUM_HI]) & 0xFFFFFFFF
    stored = u32(data[SUM_AT:SUM_AT + 4])
    checksum_ok = total == stored
    btotal = sum(data[BACK_LO:BACK_HI]) & 0xFFFFFFFF
    bstored = u32(data[BACK_SUM:BACK_SUM + 4])
    backup_ok = btotal == bstored
    options = u16(data[0x386E:0x3870])
    return {
        "file": path,
        "valid": bool(sig_ok and checksum_ok),
        "checksum_ok": checksum_ok,
        "checksum": {"computed": "0x%08x" % total,
                     "stored": "0x%08x" % stored},
        "signatures_ok": bool(sig_ok),
        "backup": {"checksum_ok": backup_ok,
                   "computed": "0x%08x" % btotal,
                   "stored": "0x%08x" % bstored,
                   "identical_to_main": data[0x2FC2:0x4156] == data[0x4322:0x54B6]},
        "options": "0x%04x" % options,
        "options_english_race_names": bool(options & 1),
        "shop_stock": {str(i): data[0x3870 + i]
                       for i in range(0x7B) if data[0x3870 + i]},
        "roster_count": data[0x3BDC],
        "message_speed": data[0x3BDD],
        "maze_slots": [data[0x3BDE + i] for i in range(20)],
        "list_40f4": [data[0x40F4 + i] for i in range(10)],
        "text_4110": data[0x4110:0x4116].split(b"\0")[0].decode("ascii", "replace"),
        "records": [decode_record(data[0x2FC2 + i * 0x6F:0x2FC2 + (i + 1) * 0x6F], i)
                    for i in range(20)],
    }


def fix_checksums(data):
    data = bytearray(data)
    total = sum(data[SUM_LO:SUM_HI]) & 0xFFFFFFFF
    struct.pack_into("<I", data, SUM_AT, total)
    btotal = sum(data[BACK_LO:BACK_HI]) & 0xFFFFFFFF
    struct.pack_into("<I", data, BACK_SUM, btotal)
    return bytes(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = open(argv[2], "rb").read()
        open(argv[3], "wb").write(fix_checksums(data))
        print("wrote %s" % argv[3])
        return 0
    if len(argv) < 2 or argv[1] in ("-h", "--help"):
        print("Decode a Wizardry Scenario 1 (WSC, Japan) SRAM image into JSON.")
        print("Usage: python3 parse_save.py <save file> [more files] | --fix <in> <out>")
        return 0 if len(argv) >= 2 else 1
    out = [decode(p) for p in argv[1:]]
    print(json.dumps(out[0] if len(out) == 1 else out,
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
