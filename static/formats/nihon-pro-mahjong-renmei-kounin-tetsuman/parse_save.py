#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Nihon Pro Mahjong Renmei Kounin - Tetsuman (WonderSwan, Japan, Rev 2), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Tetsuman (Nihon Pro Mahjong Renmei Kounin, WonderSwan) save image.

Usage:
  python3 parse_save.py <save.sram> [more files...]   decode to pretty JSON
  python3 parse_save.py --fix <in.sram> <out.sram>     rewrite checksums

A save image is the raw 32 KiB cartridge SRAM. The console's 128-byte internal
EEPROM is not used by this game. Standard library only, Python 3.11+.
"""
import json
import struct
import sys

REC_LEN = 0x1D4
REC_WORDS = REC_LEN // 2
COPY_A = 0x0010
COPY_B = 0x01E4
WORK = 0x1E94
INDEX_OFF = 0x0410
MAGIC = 0x5200

# Game character codes -> Unicode. Hiragana/katakana grids read off the
# name-entry screen plus the ROM code tables (0xE0350/0xE03C8/0xE0440);
# voiced codes derived from the dakuten-combine arithmetic in 4800:1f07;
# letters/digits assume row-major A-Z, 0-9 (grid layout unplayed).
CHAR_MAP = {
    0x00: None, 0x01: " ", 0x02: "゛", 0x03: "゜",
    0x04: "は", 0x05: "ひ", 0x06: "ふ", 0x07: "へ", 0x08: "ほ",
    0x09: "ハ", 0x0A: "ヒ", 0x0B: "フ", 0x0C: "ヘ", 0x0D: "ホ",
    0x0E: "た", 0x0F: "ち", 0x10: "つ", 0x11: "て", 0x12: "と",
    0x13: "タ", 0x14: "チ", 0x15: "ツ", 0x16: "テ", 0x17: "ト",
    0x18: "さ", 0x19: "し", 0x1A: "す", 0x1B: "せ", 0x1C: "そ",
    0x1D: "サ", 0x1E: "シ", 0x1F: "ス", 0x20: "セ", 0x21: "ソ",
    0x22: "か", 0x23: "き", 0x24: "く", 0x25: "け", 0x26: "こ",
    0x27: "カ", 0x28: "キ", 0x29: "ク", 0x2A: "ケ", 0x2B: "コ",
    0x2C: "ウ",
    0x2D: "ば", 0x2E: "び", 0x2F: "ぶ", 0x30: "べ", 0x31: "ぼ",
    0x32: "バ", 0x33: "ビ", 0x34: "ブ", 0x35: "ベ", 0x36: "ボ",
    0x37: "だ", 0x38: "ぢ", 0x39: "づ", 0x3A: "で", 0x3B: "ど",
    0x3C: "ダ", 0x3D: "ヂ", 0x3E: "ヅ", 0x3F: "デ", 0x40: "ド",
    0x41: "ざ", 0x42: "じ", 0x43: "ず", 0x44: "ぜ", 0x45: "ぞ",
    0x46: "ザ", 0x47: "ジ", 0x48: "ズ", 0x49: "ゼ", 0x4A: "ゾ",
    0x4B: "が", 0x4C: "ぎ", 0x4D: "ぐ", 0x4E: "げ", 0x4F: "ご",
    0x50: "ガ", 0x51: "ギ", 0x52: "グ", 0x53: "ゲ", 0x54: "ゴ",
    0x55: "ヴ",
    0x56: "ぱ", 0x57: "ぴ", 0x58: "ぷ", 0x59: "ぺ", 0x5A: "ぽ",
    0x5B: "パ", 0x5C: "ピ", 0x5D: "プ", 0x5E: "ペ", 0x5F: "ポ",
    0x60: "を", 0x61: "ヲ", 0x62: "ん", 0x63: "ン", 0x65: "ー",
    0x90: "あ", 0x91: "い", 0x92: "う", 0x93: "え", 0x94: "お",
    0x95: "ま", 0x96: "み", 0x97: "む", 0x98: "め", 0x99: "も",
    0x9A: "や", 0x9B: "ゆ", 0x9C: "よ",
    0x9D: "ら", 0x9E: "り", 0x9F: "る", 0xA0: "れ", 0xA1: "ろ",
    0xA2: "わ",
    0xA3: "な", 0xA4: "に", 0xA5: "ぬ", 0xA6: "ね", 0xA7: "の",
    0xA8: "ぁ", 0xA9: "ぃ", 0xAA: "ぅ", 0xAB: "ぇ", 0xAC: "ぉ",
    0xAD: "ゃ", 0xAE: "ゅ", 0xAF: "ょ", 0xB0: "っ",
    0xB1: "ア", 0xB2: "イ", 0xB3: "エ", 0xB4: "オ",
    0xB5: "マ", 0xB6: "ミ", 0xB7: "ム", 0xB8: "メ", 0xB9: "モ",
    0xBA: "ヤ", 0xBB: "ユ", 0xBC: "ヨ",
    0xBD: "ラ", 0xBE: "リ", 0xBF: "ル", 0xC0: "レ", 0xC1: "ロ",
    0xC2: "ワ",
    0xC3: "ナ", 0xC4: "ニ", 0xC5: "ヌ", 0xC6: "ネ", 0xC7: "ノ",
    0xC8: "ァ", 0xC9: "ィ", 0xCA: "ゥ", 0xCB: "ェ", 0xCC: "ォ",
    0xCD: "ャ", 0xCE: "ュ", 0xCF: "ョ", 0xD0: "ッ",
}
for _i, _ch in enumerate("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"):
    CHAR_MAP.setdefault(0x66 + _i, _ch)

RULE_LABELS = [
    ("rule_open_tanyao", "喰い断么 (open tanyao)", {0: "無し", 1: "有り"}),
    ("rule_ura_dora", "裏ドラ (ura dora)", {0: "無し", 1: "有り"}),
    ("rule_kan_dora", "槓ドラ (kan dora)", {0: "無し", 1: "有り"}),
    ("rule_kan_ura", "槓ウラ (kan ura)", {0: "無し", 1: "有り"}),
    ("rule_double_ron", "二家和 (double ron)", {0: "無し", 1: "有り"}),
    ("rule_ippatsu", "一発 (ippatsu)", {0: "無し", 1: "有り"}),
    ("rule_ippatsu_loss", "一発失効 (ippatsu loss)", {1: "捨前"}),
    ("rule_two_han_min", "二飜縛り (two-han minimum)", {0: "無し", 1: "有り"}),
    ("rule_noten_penalty", "不聴罰符 (no-ten penalty)", {0: "無し", 1: "有り"}),
    ("rule_tsumo_pinfu", "自摸平和 (tsumo pinfu)", {0: "無し", 1: "有り"}),
    ("rule_seven_pairs", "七対子 (seven pairs fu)", {0: "25符"}),
    ("rule_open_pinfu", "副露平和 (open pinfu fu)", {1: "30符"}),
    ("rule_ryanpeikou", "二盃口 (ryanpeikou)", {1: "3飜"}),
    ("rule_consec_triplets", "三四連刻 (consecutive triplets)", {0: "無し", 1: "有り"}),
    ("rule_uma", "馬 (placement bonus)", {1: "5・10"}),
    ("rule_start_points", "持点 (starting points)", {0: "25,000"}),
]

SETTINGS_LABELS = [
    ("opt_bgm", "BGM", {0: "無し", 1: "有り"}),
    ("opt_alarm", "アラーム (alarm)", {0: "無し?", 1: "有り", 3: "自動"}),
    ("opt_tsumo", "自摸 (auto win claim)", {0: "手動", 1: "自動"}),
    ("opt_after_riichi", "立直後 (after riichi)", {0: "手動", 1: "自動"}),
    ("opt_warning", "警告 (warning)", {0: "無し?", 1: "有り", 3: "自動"}),
    ("opt_key_layout", "キー設定 (key layout)", {0: "layout 0"}),
]


def wordsum(rec: bytes) -> int:
    return sum(struct.unpack("<234H", rec)) & 0xFFFF


def compute_checksum(rec: bytes) -> int:
    words = struct.unpack("<234H", rec)
    return (0 - (sum(words) - words[0xE9])) & 0xFFFF


def decode_name(raw: bytes) -> dict:
    chars = []
    for b in raw:
        if b == 0x00:
            break
        chars.append(CHAR_MAP.get(b, "�"))
    return {"raw_hex": raw.hex(), "text": "".join(chars)}


def decode_record(rec: bytes) -> dict:
    magic, stored = struct.unpack("<HH", rec[0x1D0:0x1D4])
    u16 = lambda o: struct.unpack("<H", rec[o:o + 2])[0]  # noqa: E731
    s32 = lambda o: struct.unpack("<i", rec[o:o + 4])[0]  # noqa: E731
    u32 = lambda o: struct.unpack("<I", rec[o:o + 4])[0]  # noqa: E731
    out = {
        "magic_ok": magic == MAGIC,
        "checksum_ok": wordsum(rec) == 0,
        "stored_checksum": f"0x{stored:04x}",
        "computed_checksum": f"0x{compute_checksum(rec):04x}",
        "player_name": decode_name(rec[0x00:0x08]),
        "player_gender": {"value": rec[0x08],
                          "label": {0: "男性 (male)", 1: "女性 (female)"}.get(rec[0x08])},
        "menu_flags": f"0x{rec[0x09]:02x}",
        "settings": {},
        "rules": [],
        "suspend_table_hex": rec[0x20:0x3C].hex(),
        "suspend_table_scores_x100": list(struct.unpack("<4H", rec[0x34:0x3C])),
        "suspend_context_hex": rec[0x3C:0x86].hex(),
        "suspend_progress_state": rec[0x3C],
        "suspend_hand": {
            "setup_hex": rec[0x86:0x8A].hex(),
            "wall_hex": rec[0x8A:0x112].hex(),
            "packed_hex": rec[0x112:0x113].hex(),
            "move_log_hex": rec[0x113:0x186].hex(),
        },
        "mm_opponents": list(rec[0x186:0x18A]),
        "mm_tickets_at_start": rec[0x18A],
        "tickets": rec[0x18B],
        "master_titles": rec[0x18C],
        "leagues_cleared": f"0x{rec[0x18D]:02x}",
        "mm_flags2": f"0x{rec[0x18E]:02x}",
        "mm_per_entry": list(rec[0x18F:0x193]),
        "mm_stage": rec[0x193],
        "mm_state_a": rec[0x194],
        "mm_state_b": rec[0x195],
        "opponent_order": list(rec[0x196:0x19C]),
        "player_rating": u16(0x19C),
        "league_tries": list(rec[0x19E:0x1A2]),
        "league_clear_games": list(struct.unpack("<4H", rec[0x1A2:0x1AA])),
        "mm_games": u16(0x1AA),
        "stats": {
            "games": u16(0x1AC),
            "points_total": s32(0x1AE),
            "riichi_hands": u16(0x1B2),
            "called_hands": u16(0x1B4),
            "hands": u16(0x1B6),
            "places": list(struct.unpack("<4H", rec[0x1B8:0x1C0])),
            "wins": u16(0x1C0),
            "deal_ins": u16(0x1C2),
            "win_points": u32(0x1C4),
            "deal_in_points": u32(0x1C8),
            "best_top_streak": rec[0x1CC],
            "best_no_last_streak": rec[0x1CD],
            "top_streak": rec[0x1CE],
            "no_last_streak": rec[0x1CF],
        },
    }
    for i, (key, label, choices) in enumerate(SETTINGS_LABELS):
        v = rec[0x0A + i]
        out["settings"][key] = {"value": v, "label": label,
                                "choice": choices.get(v)}
    for i, (key, label, choices) in enumerate(RULE_LABELS):
        v = rec[0x10 + i]
        out["rules"].append({"field": key, "label": label, "value": v,
                             "choice": choices.get(v)})
    return out


def vote_index(triple) -> int:
    a, b, c = triple
    if a != b and b == c:
        return b
    return a


def decode_file(path: str) -> dict:
    data = open(path, "rb").read()
    if len(data) == 128:
        return {"file": path, "medium": "internal EEPROM (128 bytes)",
                "used_by_save": False,
                "note": "byte-identical in every played state; the save "
                        "lives in cartridge SRAM only.",
                "valid": False, "checksum_ok": None}
    if len(data) != 0x8000:
        return {"file": path, "error": f"unexpected size {len(data)} "
                "(want 32768 .sram or 128 .ieep)", "valid": False}
    triple = list(struct.unpack("<3H", data[INDEX_OFF:INDEX_OFF + 6]))
    voted = vote_index(triple)
    copies = {"A": decode_record(data[COPY_A:COPY_A + REC_LEN]),
              "B": decode_record(data[COPY_B:COPY_B + REC_LEN]),
              "working": decode_record(data[WORK:WORK + REC_LEN])}
    newest = {2: "A", 1: "B"}.get(voted)
    sel = copies.get(newest, {}) if newest else {}
    valid = bool(newest and sel.get("magic_ok") and sel.get("checksum_ok"))
    boots_to_menu = bool(valid and copies["working"]["checksum_ok"]
                         and copies["working"]["magic_ok"])
    return {
        "file": path,
        "medium": "cartridge SRAM (32 KiB)",
        "newest_index": {"raw": triple, "voted": voted, "newest": newest},
        "valid": valid,
        "boots_to_menu": boots_to_menu,
        "load_result": "main menu" if boots_to_menu else "name entry (new game)",
        "play_counter": f"0x{struct.unpack('<I', data[0x416:0x41A])[0]:08x}",
        "copies": copies,
        "save": copies[newest] if newest else None,
    }


def fix_file(src: str, dst: str) -> dict:
    data = bytearray(open(src, "rb").read())
    if len(data) != 0x8000:
        raise SystemExit(f"{src}: unexpected size {len(data)}, want 32768")
    fixed = {}
    for name, base in (("A", COPY_A), ("B", COPY_B), ("working", WORK)):
        rec = bytes(data[base:base + REC_LEN])
        new = compute_checksum(rec)
        struct.pack_into("<H", data, base + 0x1D2, new)
        fixed[name] = f"0x{new:04x}"
    open(dst, "wb").write(bytes(data))
    return {"in": src, "out": dst, "checksums_written": fixed}


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        print(json.dumps(fix_file(argv[2], argv[3]), indent=2,
                         ensure_ascii=False))
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.stderr.write(__doc__ + "\n")
        raise SystemExit(2)
    results = [decode_file(p) for p in paths]
    print(json.dumps(results[0] if len(results) == 1 else results, indent=2,
                     ensure_ascii=False))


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
