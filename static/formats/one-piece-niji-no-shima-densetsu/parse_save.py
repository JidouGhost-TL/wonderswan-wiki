#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of One Piece: Niji no Shima Densetsu, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode One Piece - Niji no Shima Densetsu (WSC) cartridge SRAM.

Usage: python3 parse_save.py <save file> [more files] [--fix <in> <out>]
Decodes the 32 KiB raw SRAM image into pretty-printed JSON.
--fix rewrites the check words of every non-empty copy (edit helper).
"""
import json
import struct
import sys

KATA = "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワヲン"
HIRA = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん"
SMALL_KATA = "ァィゥェォッャュョ"          # 0x88-0x90 inferred
DAKUTEN = "ガギグゲゴザジズゼゾダヂヅデド"  # 0x91-0x9F (グ,ド confirmed)
PA_ROW = "パピプペポ"                        # 0xA0-0xA4 likely (Whisky Peak)
BA_ROW = "バビブベボ"                        # 0xA5-0xA9 likely
KANJI = {0x42A: "白", 0x558: "紙", 0x291: "航", 0xFB: "海",
         0xF2: "日", 0x292: "誌"}            # confirmed in blank-log text
PLACES = {1: "ローグタウン", 2: "グランドライン＋＋", 3: "ウイスキーピーク",
          4: "シルバーアロー", 5: "ロワイヤルサン", 6: "グレートグラウンド",
          7: "フォスタサークル", 8: "＜E1＞の＜E2＞", 9: "＜E1＞の＜E2＞"}


def decode_char(code):
    if 0x0A <= code <= 0x37:
        return HIRA[code - 0x0A]
    if 0x5A <= code <= 0x87:
        return KATA[code - 0x5A]
    if 0x88 <= code <= 0x90:
        return SMALL_KATA[code - 0x88]
    if 0x91 <= code <= 0x9F:
        return DAKUTEN[code - 0x91]
    if 0xA0 <= code <= 0xA4:
        return PA_ROW[code - 0xA0]
    if 0xA5 <= code <= 0xA9:
        return BA_ROW[code - 0xA5]
    if code == 0xAB:
        return "ー"
    if code == 0xAC:
        return ""  # blank / end
    if code in KANJI:
        return KANJI[code]
    return "<%X>" % code


def decode_name(words):
    return "".join(decode_char(w) for w in words)


def checksum(block):
    s = sum(block[i] | (block[i + 1] << 8) for i in range(0, 0x1E6, 2))
    return ((~((s >> 16) & 0xFFFF)) & 0xFFFF, ((~s) & 0xFFFF))


def parse_copy(d, base):
    blk = d[base:base + 0x1E6]
    hi, lo = struct.unpack_from("<HH", d, base + 0x1E6)
    empty = (hi, lo) == (0xFFFF, 0xFFFF)
    ok = empty or (hi, lo) == checksum(blk)
    u8 = lambda o: blk[o]
    u16 = lambda o: blk[o] | (blk[o + 1] << 8)
    data = {
        "story_counter": u8(0x00),
        "chapter": u8(0x01),
        "place": PLACES.get(u8(0x01), "?"),
        "map_id": u8(0x02),
        "hero_name_codes": [u16(o) for o in (0x03, 0x05, 0x07, 0x09)],
        "rank": list(blk[0x0B:0x12]),
        "fame": [u16(o) for o in range(0x12, 0x20, 2)],
        "stamina": [u16(o) for o in range(0x20, 0x2E, 2)],
        "attack": [u16(o) for o in range(0x2E, 0x3C, 2)],
        "defense": [u16(o) for o in range(0x3C, 0x4A, 2)],
        "knockback": [u16(o) for o in range(0x4A, 0x58, 2)],
        "endurance": [u16(o) for o in range(0x58, 0x66, 2)],
        "speed": [u16(o) for o in range(0x66, 0x74, 2)],
        "techniques": [list(blk[0x74 + 7 * k:0x7B + 7 * k]) for k in range(6)],
        "flags_19e": list(blk[0x9E:0xA6]),
        "player_pos": u16(0xA6),
        "table_1a8": list(blk[0xA8:0xB8]),
        "table_1b8": list(blk[0xB8:0xC8]),
        "crew_event_state": list(blk[0xC8:0xCE]),
        "crew_event_timer": u8(0xCE),
        "crew_event_delay": u8(0xCF),
        "crew_event_index": u8(0xD0),
        "chart_cursor": u16(0xD1),
        "crew_joined": list(blk[0xD3:0xD9]),
        "flag_1d9": u8(0xD9),
        "counters_1da": list(blk[0xDA:0xE0]),
        "counters_1e0": list(blk[0xE0:0xE3]),
        "counters_1e3": list(blk[0xE3:0xE6]),
        "event_flags_set": [i for i in range(256) if blk[0xE6 + i] & 1],
    }
    data["hero_name"] = decode_name(data.pop("hero_name_codes"))
    return {"offset": base, "empty": empty, "checksum_ok": ok,
            "check_stored": [hi, lo],
            "check_computed": list(checksum(blk)), "data": None if empty else data}


def parse_file(path):
    d = open(path, "rb").read()
    if len(d) < 0x8000:
        raise SystemExit("too small for SRAM image: %s" % path)
    sig = d[0x7000:0x7015]
    logs = []
    for n in range(3):
        copies = [parse_copy(d, 0x100 + n * 0x600 + k * 0x200) for k in range(3)]
        used = [c for c in copies if not c["empty"]]
        logs.append({"slot": n + 1, "copies": copies,
                     "present": bool(used),
                     "checksum_ok": all(c["checksum_ok"] for c in copies),
                     "copies_agree": len({bytes(d[c["offset"]:c["offset"] + 0x200])
                                                  for c in copies}) == 1})
    sig_ok = sig == b"TOMCATSYSTEM ONEPIECE"
    valid = sig_ok and all(l["checksum_ok"] for l in logs)
    return {"file": path, "valid": valid, "signature_ok": sig_ok,
            "signature": sig.decode("ascii", "replace"), "logs": logs}


def fix_file(src, dst):
    d = bytearray(open(src, "rb").read())
    for n in range(3):
        for k in range(3):
            b = 0x100 + n * 0x600 + k * 0x200
            hi = d[b + 0x1E6] | (d[b + 0x1E7] << 8)
            lo = d[b + 0x1E8] | (d[b + 0x1E9] << 8)
            if (hi, lo) == (0xFFFF, 0xFFFF) or not any(d[b:b + 0x1E6]):
                continue
            hi2, lo2 = checksum(d[b:b + 0x1E6])
            struct.pack_into("<HH", d, b + 0x1E6, hi2, lo2)
    open(dst, "wb").write(bytes(d))


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_file(argv[2], argv[3])
        print("wrote %s" % argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files:
        raise SystemExit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    out = [parse_file(p) for p in files]
    print(json.dumps(out if len(out) > 1 else out[0], ensure_ascii=False, indent=1))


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
