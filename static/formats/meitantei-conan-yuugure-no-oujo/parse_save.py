#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Detective Conan - Yuugure no Oujo (WonderSwan, Japan),
# from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for Detective Conan: Yuugure no Oujo (WonderSwan) cartridge SRAM.

The game keeps no checksum: validity = signature + registered own card.
Standard library only, Python 3.11+.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

There is no checksum. --fix does nothing to the save data: it copies all
bytes unchanged, including invalid markers or inconsistent backup records.
Decode the file without --fix to inspect its validity. No repair is performed.

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIG = b"WONDERSWANCONAN3"
SRAM_SIZE = 0x8000

# --- text glyph table (card fields store one u16 glyph id per character) ---
_HIRA_GO = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん"
_HIRA_SM = "ぁぃぅぇぉっゃゅょ"
_HIRA_DK = "がぎぐげござじずぜぞだぢづでどばびぶべぼ"
_HIRA_HD = "ぱぴぷぺぽ"
_HIRA = _HIRA_GO + _HIRA_SM + _HIRA_DK + _HIRA_HD  # 80 chars: ids 0x0A-0x59
_KATA = "".join(chr(ord(c) + 0x60) for c in _HIRA)  # 80 chars: ids 0x5A-0xA9

GLYPH = {i: str(i) for i in range(10)}
for _i, _c in enumerate(_HIRA):
    GLYPH[0x0A + _i] = _c
for _i, _c in enumerate(_KATA):
    GLYPH[0x5A + _i] = _c
for _i in range(26):
    GLYPH[0xAD + _i] = chr(65 + _i)  # latin A-Z
GLYPH[0xAC] = "␣"  # blank (also birthday single-digit pad on built-in cards)
GLYPH[0xAB] = "ー"  # prolonged sound mark (seen in ラベンダー, カレー, ...)
GLYPH[0xCF] = "-"  # separator seen at fixed phone-number positions
GLYPH[0xDD] = "♂"
GLYPH[0xDE] = "♀"


def gtext(words):
    """Decode glyph-id words to text; unknown ids as [hex], FFFF (unused) dropped."""
    out = []
    for w in words:
        if w == 0xFFFF:
            continue
        out.append(GLYPH.get(w, "[%x]" % w))
    return "".join(out)


def card(base, s, kind="profile"):
    st, = struct.unpack_from("<H", s, base)
    f = {}
    f["status_raw"] = "0x%04x" % st
    if kind == "cast":
        # cast cards are rebuilt from ROM at every reset; FFFF = fresh, 0000 = case started
        f["status"] = "reset" if st == 0xFFFF else "in_case"
    elif st == 0xFFFF:
        f["status"] = "empty"
    elif st == 0xFFFE:
        f["status"] = "registered"
    else:
        f["status"] = "in_case" if st & 0xFF == 0 else "registered"
        if st & 0xFF00:
            f["cast_card"] = (st >> 8)  # 1-based index of cast card this profile fills
    f["family_name"] = gtext(struct.unpack_from("<5H", s, base + 0x02))
    f["given_name"] = gtext(struct.unpack_from("<5H", s, base + 0x0C))
    dd = struct.unpack_from("<2H", s, base + 0x16)
    mm = struct.unpack_from("<2H", s, base + 0x1A)
    f["birth_day"] = None if dd == (0xFFFF, 0xFFFF) else "".join(
        str(w) if w < 10 else (" " if w == 0xAC else "[%x]" % w) for w in dd).strip()
    f["birth_month"] = None if mm == (0xFFFF, 0xFFFF) else "".join(
        str(w) if w < 10 else (" " if w == 0xAC else "[%x]" % w) for w in mm).strip()
    bl, = struct.unpack_from("<H", s, base + 0x1E)
    f["blood_type"] = None if bl == 0xFFFF else gtext([bl & 0xFF])
    gx, = struct.unpack_from("<H", s, base + 0x20)
    f["gender"] = None if gx == 0xFFFF else gtext([gx & 0xFF])
    f["own_card_bit"] = bool(gx & 0x8000) if gx != 0xFFFF else False
    f["phone"] = gtext(struct.unpack_from("<13H", s, base + 0x22)) or None
    f["fav_food"] = gtext(struct.unpack_from("<8H", s, base + 0x3C)) or None
    f["fav_celebrity"] = gtext(struct.unpack_from("<8H", s, base + 0x4C)) or None
    f["fav_colour"] = gtext(struct.unpack_from("<8H", s, base + 0x5C)) or None
    f["fav_sport"] = gtext(struct.unpack_from("<8H", s, base + 0x6C)) or None
    f["nickname"] = gtext(struct.unpack_from("<8H", s, base + 0x7C)) or None
    return f


def parse(path):
    with open(path, "rb") as fh:
        s = fh.read()
    if len(s) != SRAM_SIZE:
        return {"file": path, "valid": False, "error": "size %d, want %d" % (len(s), SRAM_SIZE)}
    r = {"file": path}
    r["unused_head_zero"] = not any(s[0x0000:0x0E00])
    r["cast_cards"] = [card(0x0E00 + i * 0x8C, s, "cast") for i in range(32)]
    r["friend_cards"] = [card(0x2000 + i * 0x8C, s) for i in range(20)]
    r["own_card"] = card(0x2AF0, s)
    r["unused_mid_zero"] = not any(s[0x2B7C:0x6000])
    snap = s[0x6000:0x6300]
    r["suspend_snapshot_present"] = any(snap)
    r["suspend_snapshot"] = {"nonzero_bytes": sum(1 for b in snap if b)} if any(snap) else None
    r["best_records"] = [("0x%04x" % v) if v != 0xFFFF else None
                         for v, in struct.iter_unpack("<H", s[0x6370:0x63AC])]
    r["colour_hw_flag"] = s[0x63B0]
    r["story_flags"] = list(s[0x63B1:0x63B4])
    r["case_files_open"] = [bool(b & 1) for b in s[0x63B4:0x63BE]]
    r["minigame_flags"] = ["0x%02x" % b for b in s[0x63BE:0x63C0]]
    r["case_ranks"] = [{0: "A", 1: "B", 2: "C", 3: "D", 4: "E", 5: "F"}.get(b, "?(%d)" % b)
                       for b in s[0x63D0:0x63DC]]
    sig = bytes(s[0x63E0:0x63F0])
    marker = bytes(s[0x63F0:0x6400])
    try:
        r["signature"] = sig.decode("ascii")
    except UnicodeDecodeError:
        r["signature"] = sig.hex()
    r["suspend_marker_valid"] = marker == SIG
    r["calendar_grid"] = [b if b != 0xFF else None for b in s[0x6400:0x642A]]
    marks = []
    for i in range(1024):
        y, mo, d, mk = struct.unpack_from("<HBBB", s, 0x6600 + i * 5)
        if y not in (0xFFFF, 0x0000):  # game formats to FF; 0 = never formatted
            marks.append({"year": y, "month": mo, "day": d, "mark": mk})
    r["calendar_marks"] = marks
    memos = []
    for i in range(32):
        y, mo, d = struct.unpack_from("<HBB", s, 0x7A00 + i * 34)
        if y not in (0xFFFF, 0x0000):
            memos.append({"year": y, "month": mo, "day": d,
                          "text_raw": bytes(s[0x7A00 + i * 34 + 4:0x7A00 + i * 34 + 34]).hex()})
    r["calendar_memos"] = memos
    y, = struct.unpack_from("<H", s, 0x7FFD)
    r["calendar_page"] = {"year": None if y in (0xFFFF, 0) else y,
                          "month": None if s[0x7FFF] in (0xFF, 0) else s[0x7FFF]}
    own_st, = struct.unpack_from("<H", s, 0x2AF0)
    # No checksum anywhere in this game's save; validity is the boot check.
    r["checksum_ok"] = True
    r["checksum_note"] = "no checksum in this game; validity is signature + own card"
    r["valid"] = sig == SIG and own_st != 0xFFFF
    return r


def main(argv):
    if len(argv) > 1 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in> <out>", file=sys.stderr)
            return 2
        # No checksum exists: preserve markers, backups and all other bytes.
        with open(argv[2], "rb") as source:
            data = source.read()
        with open(argv[3], "wb") as target:
            target.write(data)
        print("No checksum; save data copied unchanged.")
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files:
        print(__doc__.strip().splitlines()[-4:])
        return 2
    out = [parse(p) for p in files]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2, ensure_ascii=False))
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
