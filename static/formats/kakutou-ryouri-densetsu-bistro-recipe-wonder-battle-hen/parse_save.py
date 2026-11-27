#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kakutou Ryouri Densetsu Bistro Recipe - Wonder Battle Hen, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for Kakutou Ryouri Densetsu Bistro Recipe (WonderSwan) cartridge SRAM.

Usage:
  python3 parse_save.py <save.sram> [more.sram ...]
  python3 parse_save.py --fix <in.sram> <out.sram>

Decodes the 2 KB save slot at SRAM 0x0000-0x07FF into pretty-printed JSON.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

# --- Game text code table (1 byte per kana; see the decode table below).
# hiragana gojuon 0x01-0x2E, small hiragana 0x2F-0x37, katakana gojuon
# 0x38-0x65, small katakana 0x66-0x6E, voiced hiragana 0x6F-0x82,
# voiced katakana 0x83-0x96, 0x98-0x9C hiragana pa-row, 0x9D-0xA1 katakana
# pa-row, 0xC7 prolonged mark, 0xFF blank/end, 0x00 end.
_HIRA = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん"
_HIRA_S = "ぁぃぅぇぉゃゅょっ"
_KATA = "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワヲン"
_KATA_S = "ァィゥェォャュョッ"
_HIRA_V = "がぎぐげござじずぜぞだぢづでどばびぶべぼ"
_KATA_V = "ガギグゲゴザジズゼゾダヂヅデドバビブベボ"
_HIRA_P = "ぱぴぷぺぽ"
_KATA_P = "パピプペポ"

_TEXT = {}
for _i, _ch in enumerate(_HIRA):
    _TEXT[0x01 + _i] = _ch
for _i, _ch in enumerate(_HIRA_S):
    _TEXT[0x2F + _i] = _ch
for _i, _ch in enumerate(_KATA):
    _TEXT[0x38 + _i] = _ch
for _i, _ch in enumerate(_KATA_S):
    _TEXT[0x66 + _i] = _ch
for _i, _ch in enumerate(_HIRA_V):
    _TEXT[0x6F + _i] = _ch
for _i, _ch in enumerate(_KATA_V):
    _TEXT[0x83 + _i] = _ch
for _i, _ch in enumerate(_HIRA_P):
    _TEXT[0x98 + _i] = _ch
for _i, _ch in enumerate(_KATA_P):
    _TEXT[0x9D + _i] = _ch
_TEXT[0xC7] = "ー"
del _i, _ch


def decode_text(raw: bytes) -> str:
    """Decode game-code bytes to Unicode. Stops at 0x00/0xFF; unknown codes
    are escaped as {XX}."""
    out = []
    for b in raw:
        if b in (0x00, 0xFF):
            break
        out.append(_TEXT.get(b, "{%02X}" % b))
    return "".join(out)


def checksum16(slot: bytes) -> int:
    """16-bit sum of the 1023 little-endian words at 0x000-0x7FD."""
    return sum(struct.unpack_from("<1023H", slot, 0)) & 0xFFFF


def parse_slot(slot: bytes) -> dict:
    stored = struct.unpack_from("<H", slot, 0x7FE)[0]
    computed = checksum16(slot)
    mark_ok = all(
        struct.unpack_from("<H", slot, 0x6EC + 2 * k)[0] == k for k in range(0x89)
    )
    checksum_ok = stored == computed
    valid = bool(checksum_ok and mark_ok)

    def u16(off):
        return struct.unpack_from("<H", slot, off)[0]

    flags = [i for i in range(0xC0 * 8) if slot[i // 8] >> (i % 8) & 1]

    map_chars = []
    for n in range(15):
        o = 0xD4 + n * 8
        x, y, pose, state = struct.unpack_from("<4H", slot, o)
        map_chars.append({"x": x, "y": y, "pose": pose, "state": state})

    items = []
    for n in range(40):
        o = 0x15C + n * 2
        items.append({"id": slot[o], "count": slot[o + 1]})

    def foodon(o):
        cook = decode_text(slot[o:o + 8])
        return {
            "cook": cook,
            "cook_raw": slot[o:o + 8].hex(),
            "id_number": u16(o + 8),
            "name": decode_text(slot[o + 0x0A:o + 0x10]),
            "name_raw": slot[o + 0x0A:o + 0x10].hex(),
            "kind": slot[o + 0x10],
            "unk_11": slot[o + 0x11],
            "fp": u16(o + 0x12),
            "moves": [slot[o + 0x14], slot[o + 0x15], slot[o + 0x16]],
            "evade": slot[o + 0x17],
            "luck": slot[o + 0x18],
            "defence": slot[o + 0x19],
            "level": slot[o + 0x1A],
            "unk_1b_1f": slot[o + 0x1B:o + 0x20].hex(),
        }

    party = [foodon(0x1EC + n * 0x20) for n in range(15)]
    kept = [foodon(0x3CC + n * 0x20) for n in range(25)]

    return {
        "valid": valid,
        "checksum_ok": checksum_ok,
        "checksum_stored": "0x%04x" % stored,
        "checksum_computed": "0x%04x" % computed,
        "format_mark_ok": mark_ok,
        "event_flags_set": flags,
        "playtime": {
            "ticks": slot[0xC0],
            "seconds": slot[0xC1],
            "minutes": slot[0xC2],
            "hours": slot[0xC3],
            "display": "%02d:%02d:%02d" % (slot[0xC3], slot[0xC2], slot[0xC1]),
        },
        "reserved_00c4": slot[0xC4:0xCC].hex(),
        "map": u16(0xCC),
        "player_x": u16(0xCE),
        "player_y": u16(0xD0),
        "player_pose": u16(0xD2),
        "map_characters": map_chars,
        "reserved_014c": slot[0x14C:0x154].hex(),
        "player_name": decode_text(slot[0x154:0x15A]),
        "player_name_raw": slot[0x154:0x15A].hex(),
        "unk_015a": slot[0x15A],
        "item_kinds": slot[0x15B],
        "items": items,
        "blank_cards": slot[0x1AC],
        "foodon_count": slot[0x1AD],
        "money": u16(0x1AE),
        "id_number": u16(0x1B0),
        "collection": list(slot[0x1B2:0x1E4]),
        "reserved_01e4": slot[0x1E4:0x1EC].hex(),
        "foodon_party": party,
        "party_used": sum(1 for r in party if r["kind"] != 0),
        "foodon_kept": kept,
        "kept_used": sum(1 for r in kept if r["kind"] != 0),
    }


def parse_file(path: str) -> dict:
    with open(path, "rb") as f:
        data = f.read()
    if len(data) < 0x800:
        return {"file": path, "error": "file smaller than 2 KB slot"}
    out = parse_slot(data[:0x800])
    out["file"] = path
    # working copy at 0x800 mirrors the slot layout while playing
    if len(data) >= 0x1000:
        work = data[0x800:0x1000]
        out["working_copy"] = {
            "playtime_display": "%02d:%02d:%02d" % (work[0xC3], work[0xC2], work[0xC1]),
            "map": struct.unpack_from("<H", work, 0xCC)[0],
        }
    return out


def fix_file(src: str, dst: str) -> None:
    with open(src, "rb") as f:
        data = bytearray(f.read())
    if len(data) < 0x800:
        raise SystemExit("file smaller than 2 KB slot")
    # write format mark words 0..0x88, then checksum over 0x000-0x7FD
    for k in range(0x89):
        struct.pack_into("<H", data, 0x6EC + 2 * k, k)
    s = sum(struct.unpack_from("<1023H", data, 0)) & 0xFFFF
    struct.pack_into("<H", data, 0x7FE, s)
    with open(dst, "wb") as f:
        f.write(data)
    print("wrote %s (checksum 0x%04x, mark rewritten)" % (dst, s))


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_file(argv[2], argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return
    results = [parse_file(p) for p in files]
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
