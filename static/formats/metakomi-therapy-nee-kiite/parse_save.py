#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Metakomi Therapy - Nee Kiite! (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Metakomi Therapy - Nee Kiite! (WonderSwan) cartridge SRAM image.

Character data: the 1-byte codes below are the ROM font table at e800:5ae0
(256 entries) decoded to Unicode through JIS X 0208 (2-byte code C < 0xF200:
JIS offset C-0xF000; C >= 0xF200: JIS offset C-0xF200+1410, i.e. kanji rows
16+). None = unused table slot (renders as U+FFFD). 0xFF ends a string; the
game stops reading at the first 0xFF (routines e000:4349/45xx), so bytes after
it are reported separately as stale input-buffer echoes.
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

CHARMAP = [
    'あ', 'い', 'う', 'え', 'お', 'か', 'き', 'く', 'け', 'こ', 'さ', 'し', 'す', 'せ', 'そ', 'た',
    'ち', 'つ', 'て', 'と', 'な', 'に', 'ぬ', 'ね', 'の', 'は', 'ひ', 'ふ', 'へ', 'ほ', 'ま', 'み',
    'む', 'め', 'も', 'や', None, 'ゆ', None, 'よ', 'ら', 'り', 'る', 'れ', 'ろ', 'わ', None, 'を',
    None, 'ん', 'ぁ', 'ぃ', 'ぅ', 'ぇ', 'ぉ', 'ゃ', 'ゅ', 'ょ', 'っ', 'ー', '゛', '゜', None, None,
    '終', 'が', 'ぎ', 'ぐ', 'げ', 'ご', 'ざ', 'じ', 'ず', 'ぜ', 'ぞ', 'だ', 'ぢ', 'づ', 'で', 'ど',
    'ぱ', 'ぴ', 'ぷ', 'ぺ', 'ぽ', 'ば', 'び', 'ぶ', 'べ', 'ぼ', 'ア', 'イ', 'ウ', 'エ', 'オ', 'カ',
    'キ', 'ク', 'ケ', 'コ', 'サ', 'シ', 'ス', 'セ', 'ソ', 'タ', 'チ', 'ツ', 'テ', 'ト', 'ナ', 'ニ',
    'ヌ', 'ネ', 'ノ', 'ハ', 'ヒ', 'フ', 'ヘ', 'ホ', 'マ', 'ミ', 'ム', 'メ', 'モ', 'ヤ', None, 'ユ',
    None, 'ヨ', 'ラ', 'リ', 'ル', 'レ', 'ロ', 'ワ', None, 'ヲ', None, 'ン', 'ァ', 'ィ', 'ゥ', 'ェ',
    'ォ', 'ャ', 'ュ', 'ョ', 'ッ', 'ー', '゛', '゜', None, None, '終', 'ガ', 'ギ', 'グ', 'ゲ', 'ゴ',
    'ザ', 'ジ', 'ズ', 'ゼ', 'ゾ', 'ダ', 'ヂ', 'ヅ', 'デ', 'ド', 'パ', 'ピ', 'プ', 'ペ', 'ポ', 'バ',
    'ビ', 'ブ', 'ベ', 'ボ', 'Ａ', 'Ｈ', 'Ｏ', 'Ｖ', None, 'Ｂ', 'Ｉ', 'Ｐ', 'Ｗ', None, 'Ｃ', 'Ｊ',
    'Ｑ', 'Ｘ', None, 'Ｄ', 'Ｋ', 'Ｒ', 'Ｙ', None, 'Ｅ', 'Ｌ', 'Ｓ', 'Ｚ', None, 'Ｆ', 'Ｍ', 'Ｔ',
    None, None, 'Ｇ', 'Ｎ', 'Ｕ', None, None, None, None, None, None, None, '１', '２', '３', '４',
    '５', '６', '７', '８', '９', '０', '−', '〜', '／', '￥', '％', '！', '？', '・', '、', '。',
    None, None, None, None, '終', 'ヴ', None, None, None, None, 'が', None, None, None, 'は', None,
]

# Relationship vocabulary from ROM (one 100-string pool at e800:41cb, each
# getter indexes its own section; None = empty slot). Decoded via JIS X 0208.
FEELING = [  # record rel byte 2 & 0x3f, ROM e800:41cb (valid: 0-7)
    '大好き', '大嫌い', '好き', '嫌い',
    'ちょっと好き', 'ちょっと嫌い', 'ふつう', 'わからない',
    None, None, '親友', '遊び友達',
    '恋愛友達', '悪友', '恋人', '幼なじみ',
    '夫婦', '元恋人', 'アヤシイ関係', 'くされ縁',
    '浮気相手', '天敵', '相談相手', 'ライバル',
    '上司部下', '義理仲間', 'クラスメイト', '同僚',
    '兄弟姉妹', '親子', '師弟', '親戚',
    '有名人とファン', '知人', '他人', None,
    'ケンカした', '一緒に帰った', '旅行した', '映画を見た',
    '食事した', '料理を作った', 'ゲームした', 'ライブに行った',
    '踊った', 'ドライブした', 'カラオケ行った', '一緒に勉強した',
    '遊んだ', '語り合った', 'デートした', '付き合いはじめた',
    '手をつないだ', 'キスした', 'エッチなことした', '結婚した',
    'プレゼントした', 'いたずらした', '電話した', 'メール送った',
    'ウソをついた', '謝った', '逆らった', '告白した',
]
RELTYPE = [  # record rel byte 1 & 0x3f, ROM e800:426b (valid: 0-24)
    '親友', '遊び友達', '恋愛友達', '悪友',
    '恋人', '幼なじみ', '夫婦', '元恋人',
    'アヤシイ関係', 'くされ縁', '浮気相手', '天敵',
    '相談相手', 'ライバル', '上司部下', '義理仲間',
    'クラスメイト', '同僚', '兄弟姉妹', '親子',
    '師弟', '親戚', '有名人とファン', '知人',
    '他人', None, 'ケンカした', '一緒に帰った',
    '旅行した', '映画を見た', '食事した', '料理を作った',
    'ゲームした', 'ライブに行った', '踊った', 'ドライブした',
    'カラオケ行った', '一緒に勉強した', '遊んだ', '語り合った',
    'デートした', '付き合いはじめた', '手をつないだ', 'キスした',
    'エッチなことした', '結婚した', 'プレゼントした', 'いたずらした',
    '電話した', 'メール送った', 'ウソをついた', '謝った',
    '逆らった', '告白した', 'ふられた', 'セクハラした',
    'お金を貸した', 'キスした', '告げ口した', '説教した',
    'おごった', '感動した', None, None,
]
EVENT = [  # record rel bytes 16-18 & 0x3f, ROM e800:440b
    'ケンカした', '一緒に帰った', '旅行した', '映画を見た',
    '食事した', '料理を作った', 'ゲームした', 'ライブに行った',
    '踊った', 'ドライブした', 'カラオケ行った', '一緒に勉強した',
    '遊んだ', '語り合った', 'デートした', '付き合いはじめた',
    '手をつないだ', 'キスした', 'エッチなことした', '結婚した',
    'プレゼントした', 'いたずらした', '電話した', 'メール送った',
    'ウソをついた', '謝った', '逆らった', '告白した',
    'ふられた', 'セクハラした', 'お金を貸した', 'キスした',
    '告げ口した', '説教した', 'おごった', '感動した',
    None, None, None, None,
    'ほめた', 'くすぐった', '誘惑した', '裏切った',
    '無視した', 'いじめた', '傷つけた', '怒った',
    '殴った', '蹴った', 'バカにした', None,
    None, None, None, None,
    None, None, None, None,
    '本名', '性別', '血液型', '誕生日',
]

SEX_NAMES = {0: 'male', 1: 'female'}
BLOOD_NAMES = {0: 'A', 1: 'B', 2: 'O', 3: 'AB'}
SIG = b'YOUYOU00'
SRAM_SIZE = 0x8000
RECORD_SIZE = 0x2B4
RECORD_BASE = 0x0361


def decode_1byte(buf):
    """Decode 1-byte codes up to the first 0xFF. Returns (text|None, stale)."""
    chars = []
    end = None
    for i, b in enumerate(buf):
        if b == 0xFF:
            end = i
            break
        chars.append(CHARMAP[b] if CHARMAP[b] is not None else '\ufffd')
    text = ''.join(chars) or None
    stale = None
    if end is not None:
        tail = bytes(x for x in buf[end + 1:] if x != 0xFF)
        if tail:
            stale = tail.hex()
    return text, stale


def text1(buf):
    text, _ = decode_1byte(buf)
    return text


def decode_2byte(buf):
    """Decode 2-byte codes (big-endian pair order) up to F0 00."""
    out = []
    for i in range(0, len(buf) - 1, 2):
        code = (buf[i] << 8) | buf[i + 1]
        if code == 0xF000:
            break
        out.append(code_to_char(code))
    return ''.join(out)


def code_to_char(code):
    # Convert via the JIS X 0208 rule directly (a reverse lookup through the
    # 1-byte table would miss kanji such as 他, which has no 1-byte code).
    if code < 0xF200:
        off = code - 0xF000
    else:
        off = code - 0xF200 + 1410
    row, cell = off // 94 + 1, off % 94 + 1
    if not (1 <= row <= 94 and 1 <= cell <= 94):
        return '\ufffd'
    try:
        return bytes([row + 0xA0, cell + 0xA0]).decode('euc_jp')
    except Exception:
        return '\ufffd'


def decode_phone(raw7):
    """Packed BCD-ish nibbles; stored nibble n displays as digit (n+1)%10."""
    digits = []
    for b in raw7:
        for n in (b >> 4, b & 0xF):
            if n == 0xF:
                return ''.join(digits) or None
            digits.append(str((n + 1) % 10))
    return ''.join(digits)


def decode_birthday(raw2):
    v = struct.unpack('<H', raw2)[0]
    if v == 0xFFFF:
        return None
    return '%04d-%02d-%02d' % (1900 + (v >> 9), (v >> 5) & 0xF, v & 0x1F)


def parse_sram(data, name):
    if len(data) < SRAM_SIZE:
        raise ValueError('short image: %d bytes' % len(data))
    data = data[:SRAM_SIZE]
    sig = bytes(data[0:8])
    valid = sig == SIG
    count = data[0x0008]
    flags = bytes(data[0x0009:0x0029])
    counters = list(struct.unpack('<32H', data[0x0029:0x0069]))
    people = []
    for i in range(40):
        raw = bytes(data[0x0069 + i * 16:0x0069 + (i + 1) * 16])
        people.append({'index': i, 'raw': raw.hex(), 'text': decode_2byte(raw)})
    slots = []
    for i in range(8):
        raw = bytes(data[0x02E9 + i * 15:0x02E9 + (i + 1) * 15])
        t, stale = decode_1byte(raw)
        slots.append({'index': i, 'raw': raw.hex(), 'text': t or None,
                      'stale_after_end': stale})
    records = []
    for i in range(40):
        base = RECORD_BASE + i * RECORD_SIZE
        fam = bytes(data[base:base + 8])
        giv = bytes(data[base + 8:base + 16])
        cal = bytes(data[base + 16:base + 24])
        sxb = data[base + 24]
        sex, blood = sxb >> 4, sxb & 0xF
        braw = bytes(data[base + 25:base + 27])
        phone = bytes(data[base + 27:base + 34])
        f7 = struct.unpack('<H', data[base + 34:base + 36])[0]
        rels = []
        for e in range(24):
            eb = bytes(data[base + 36 + e * 19:base + 36 + (e + 1) * 19])
            if eb[0] == 0xFF:
                continue
            t, stale = decode_1byte(eb[4:16])
            rels.append({
                'slot': e, 'other': eb[0],
                'type': eb[1], 'type_name': RELTYPE[eb[1] & 0x3F],
                'feeling': eb[2], 'feeling_name': FEELING[eb[2] & 0x3F],
                'code3': eb[3], 'text_raw': eb[4:16].hex(),
                'text': t or None, 'stale_after_end': stale,
                'recent': [eb[16], eb[17], eb[18]],
                'recent_names': [EVENT[v & 0x3F] if v != 0xFF else None
                                 for v in eb[16:19]],
            })
        prof = []
        for q in range(24):
            pb = bytes(data[base + 0x1EC + q * 8:base + 0x1EC + (q + 1) * 8])
            t, stale = decode_1byte(pb)
            prof.append({'question': q, 'raw': pb.hex(), 'text': t or None,
                         'stale_after_end': stale})
        trailer = bytes(data[base + 0x2AC:base + 0x2B4])
        records.append({
            'index': i,
            'family': {'raw': fam.hex(), 'text': text1(fam) or None,
                       'stale_after_end': decode_1byte(fam)[1]},
            'given': {'raw': giv.hex(), 'text': text1(giv) or None,
                      'stale_after_end': decode_1byte(giv)[1]},
            'called': {'raw': cal.hex(), 'text': text1(cal) or None,
                       'stale_after_end': decode_1byte(cal)[1]},
            'sex': None if sex == 0xF else sex,
            'sex_name': (None if sex == 0xF
                         else SEX_NAMES.get(sex, 'unknown(%d)' % sex)),
            'blood': None if blood == 0xF else blood,
            'blood_name': (None if blood == 0xF
                           else BLOOD_NAMES.get(blood, 'unknown(%d)' % blood)),
            'birthday_raw': braw.hex(), 'birthday': decode_birthday(braw),
            'phone_raw': phone.hex(), 'phone': decode_phone(phone),
            'field7_u16': f7,
            'relationships': rels, 'relationship_slots_total': 24,
            'profile': prof,
            'trailer': trailer.hex(),
        })
    link = bytes(data[0x6F81:0x8000])
    return {
        'file': name,
        'medium': 'cart SRAM',
        'size': SRAM_SIZE,
        'signature': sig.decode('ascii', 'replace'),
        'valid': valid,
        'checksum': 'none',
        'checksum_ok': True,
        'person_count': count,
        'flag3_intro_done': bool(flags[0x21 - 0x09] & 0x08),
        'flags_raw': flags.hex(),
        'counters': counters,
        'people': people,
        'text_slots': slots,
        'records': records,
        'link_area_raw': link.hex(),
        'link_area_used': any(b != 0xFF for b in link),
    }


def parse_file(path):
    with open(path, 'rb') as f:
        data = f.read()
    if len(data) == 128:
        return {'file': path, 'medium': 'internal EEPROM', 'size': 128,
                'note': 'not used by this game (console owner data only)',
                'valid': True, 'checksum': 'none', 'checksum_ok': True,
                'raw': data.hex()}
    return parse_sram(data, path)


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
    files = [a for a in argv[1:] if not a.startswith('-')]
    if not files or any(a.startswith('-') for a in argv[1:]):
        print(__doc__.splitlines()[2] + '\n' + __doc__.splitlines()[4])
        print(__doc__.splitlines()[5])
        return 2
    results = [parse_file(p) for p in files]
    print(json.dumps(results[0] if len(results) == 1 else results,
                     ensure_ascii=False, indent=2))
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


if __name__ == '__main__':
    sys.exit(main(sys.argv))
