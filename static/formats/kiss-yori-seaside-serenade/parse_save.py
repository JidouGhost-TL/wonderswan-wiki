#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kiss yori...: Seaside Serenade, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Kiss yori ... Seaside Serenade (WonderSwan) cartridge-SRAM saves.

Usage:
  python3 parse_save.py <save.sram> [more.sram ...]
  python3 parse_save.py --fix <in.sram> <out.sram>

Decodes the 0x1000-0x1FFF save area: signature, slot header, four save
files + AUTO file, player profile and shared settings. Prints one JSON
object per input file (pretty-printed).

With --fix, recomputes every stored checksum and writes the image to <out>.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIG = b"Kiss yori WS EDT"
SIG_OFF = 0x1000
USED_OFF = 0x1010
SUM_OFF = 0x1012          # 5 x u16le: files 1-4, AUTO
PROFILE_SUM_OFF = 0x101C
SHARED_SUM_OFF = 0x101D
LAST_OFF = 0x101E
FILE_BASES = [0x1020, 0x1320, 0x1620, 0x1920]  # files 1-4
AUTO_BASE = 0x1C20
FILE_SIZE = 0x300
PROFILE_OFF = 0x1F20
PROFILE_SIZE = 0x20
SHARED_OFF = 0x1F40
SHARED_SIZE = 0x24

# Kana-index table (name bytes). Order from the ROM tile table at
# f000:4177 via f000:4164 plus on-screen names (8 indices confirmed:
# 0x01,0x05,0x06,0x08,0x0f,0x1a,0x28,0x2d); the rest is standard
# gojuuon order corroborated by the tile pairing (small/large pairs and
# dakuten rows reuse the base kana tiles). 0xFF = empty, holes read '?'.
KANA = [
    "あ", "い", "う", "え", "お",  # 0x00
    "か", "き", "く", "け", "こ",  # 0x05
    "さ", "し", "す", "せ", "そ",  # 0x0A
    "た", "ち", "つ", "て", "と",  # 0x0F
    "な", "に", "ぬ", "ね", "の",  # 0x14
    "は", "ひ", "ふ", "へ", "ほ",  # 0x19
    "ま", "み", "む", "め", "も",  # 0x1E
    "や", None, "ゆ", None, "よ",  # 0x23
    "ら", "り", "る", "れ", "ろ",  # 0x28
    "わ", None, "を", None, "ん",  # 0x2D
    "ぁ", "ぃ", "ぅ", "ぇ", "ぉ",  # 0x32
    "ゃ", "ゅ", "ょ", "っ", None,  # 0x37
    "が", "ぎ", "ぐ", "げ", "ご",  # 0x3C
    "ざ", "じ", "ず", "ぜ", "ぞ",  # 0x41
    "だ", "ぢ", "づ", "で", "ど",  # 0x46
    "ば", "び", "ぶ", "べ", "ぼ",  # 0x4B
    "ぱ", "ぴ", "ぷ", "ぺ", "ぽ",  # 0x50
]
WEEKDAYS = ["日", "月", "火", "水", "木", "金", "土"]
# Place names observed on screen (0 = own room, 1 = beach park).
PLACES = {0: "自室", 1: "さざ波海岸公園"}
# Time-of-day glyphs (0 = morning confirmed; 1 seen after moving).
TIMES = {0: "朝"}
HOBBIES = {0x0A: "読書"}
BLOOD = {1: "A", 2: "B", 3: "O", 4: "AB"}


def word_sum(block: bytes) -> int:
    return sum(struct.unpack("<%dH" % (len(block) // 2), block)) & 0xFFFF


def byte_sum(block: bytes) -> int:
    return sum(block) & 0xFF


def decode_name(raw: bytes) -> str:
    out = []
    for b in raw:
        if b == 0xFF:
            continue
        out.append(KANA[b] if b < len(KANA) and KANA[b] else "�")
    return "".join(out)


def decode_date(day: int) -> dict:
    # f000:59c9: date = July (21 + day), rolling into Aug/Sep past the 31st.
    mday = 21 + day
    month = 7
    if mday > 31:
        mday -= 31
        month = 8
        if mday > 31:
            mday -= 31
            month = 9
    return {"month": month, "day": mday,
            "weekday": WEEKDAYS[(day + 3) % 7]}


def decode_file(block: bytes) -> dict:
    tod = block[0x35]
    day = block[0x36]
    place = block[0x37]
    fam = decode_name(block[0x1CC:0x1D1])
    giv = decode_name(block[0x1D1:0x1D6])
    return {
        "block_a": list(block[0x000:0x011]),
        "block_b": list(block[0x011:0x021]),
        "unk_021": block[0x021],
        "unk_022": block[0x022],
        "story_vars_1": list(block[0x023:0x02F]),
        "profile_copy": {
            "birth_month": block[0x02F],
            "birth_day": block[0x030],
            "blood_type": block[0x031],
            "hobby": block[0x032],
            "unk": list(block[0x033:0x035]),
        },
        "time_of_day": tod,
        "time_of_day_name": TIMES.get(tod),
        "day": day,
        "date": decode_date(day),
        "place": place,
        "place_name": PLACES.get(place),
        "story_vars_2": list(block[0x038:0x1CC]),
        "name_family": fam,
        "name_given": giv,
        "name_raw": list(block[0x1CC:0x1D6]),
        "affinity": list(struct.unpack("<9H", block[0x1D6:0x1E8])),
        "unk_words_1e8": list(struct.unpack("<3H", block[0x1E8:0x1EE])),
        "block_e1": list(block[0x200:0x207]),
        "block_e2": list(block[0x207:0x211]),
        "unk_211": block[0x211],
        "block_e3": list(block[0x212:0x219]),
        "thread_state": list(block[0x219:0x249]),
    }


def parse(data: bytes) -> dict:
    if len(data) < 0x2000:
        raise ValueError(f"image too small ({len(data)} bytes, need >= 0x2000)")
    sig = data[SIG_OFF:SIG_OFF + 16]
    sig_ok = sig == SIG
    used = struct.unpack("<H", data[USED_OFF:USED_OFF + 2])[0]
    names = ["file1", "file2", "file3", "file4", "auto", "profile"]
    slots = {n: bool(used >> i & 1) for i, n in enumerate(names)}

    files = {}
    files_ok = True
    for i, base in enumerate(FILE_BASES + [AUTO_BASE]):
        name = names[i]
        block = data[base:base + FILE_SIZE]
        stored = struct.unpack("<H", data[SUM_OFF + 2 * i:SUM_OFF + 2 * i + 2])[0]
        computed = word_sum(block)
        ok = stored == computed
        if slots[name] and not ok:
            files_ok = False
        entry = {"slot_used": slots[name], "checksum_stored": stored,
                 "checksum_computed": computed, "checksum_ok": ok}
        entry.update(decode_file(block))
        files[name] = entry

    prof = data[PROFILE_OFF:PROFILE_OFF + PROFILE_SIZE]
    prof_stored = data[PROFILE_SUM_OFF]
    prof_computed = byte_sum(prof)
    prof_ok = prof_stored == prof_computed
    profile = {
        "slot_used": slots["profile"],
        "checksum_stored": prof_stored,
        "checksum_computed": prof_computed,
        "checksum_ok": prof_ok,
        "birth_month": prof[0],
        "birth_day": prof[1],
        "blood_type": prof[2],
        "blood_type_name": BLOOD.get(prof[2]),
        "hobby": prof[3],
        "hobby_name": HOBBIES.get(prof[3]),
        "unk": list(prof[4:6]),
        "name_family": decode_name(prof[6:11]),
        "name_given": decode_name(prof[11:16]),
        "name_raw": list(prof[6:16]),
    }

    shared = data[SHARED_OFF:SHARED_OFF + SHARED_SIZE]
    sh_stored = data[SHARED_SUM_OFF]
    sh_computed = byte_sum(shared)
    sh_ok = sh_stored == sh_computed
    shared_d = {
        "checksum_stored": sh_stored,
        "checksum_computed": sh_computed,
        "checksum_ok": sh_ok,
        "block_a": list(shared[0:7]),
        "options": list(shared[7:14]),
    }

    # Loader rule (f000:0466): any used file also requires the shared sum;
    # the profile requires its own sum. A used slot with a bad sum, or a
    # bad signature, makes the save unusable.
    valid = sig_ok and files_ok
    if slots["profile"] and not prof_ok:
        valid = False
    if any(slots[n] for n in names[:5]) and not sh_ok:
        valid = False

    return {
        "signature": sig.decode("ascii", "replace"),
        "signature_ok": sig_ok,
        "slots_used": slots,
        "last_file": struct.unpack("<H", data[LAST_OFF:LAST_OFF + 2])[0],
        "files": files,
        "profile": profile,
        "shared": shared_d,
        "checksum_ok": files_ok and prof_ok and sh_ok,
        "valid": valid,
    }


def fix(data: bytes) -> bytes:
    img = bytearray(data)
    for i, base in enumerate(FILE_BASES + [AUTO_BASE]):
        struct.pack_into("<H", img, SUM_OFF + 2 * i,
                         word_sum(bytes(img[base:base + FILE_SIZE])))
    img[PROFILE_SUM_OFF] = byte_sum(bytes(img[PROFILE_OFF:PROFILE_OFF + PROFILE_SIZE]))
    img[SHARED_SUM_OFF] = byte_sum(bytes(img[SHARED_OFF:SHARED_OFF + SHARED_SIZE]))
    return bytes(img)


def main(argv: list) -> int:
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = f.read()
        with open(argv[3], "wb") as f:
            f.write(fix(data))
        print(f"checksums rewritten: {argv[2]} -> {argv[3]}")
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().splitlines()[0])
        print("usage: parse_save.py <save.sram> [...] | --fix <in> <out>")
        return 2
    for path in argv[1:]:
        with open(path, "rb") as f:
            data = f.read()
        print(json.dumps({"file": path, "save": parse(data)},
                         ensure_ascii=False, indent=1))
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
