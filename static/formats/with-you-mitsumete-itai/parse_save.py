#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of With You - Mitsumete Itai, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a With You - Mitsumete Itai cart-EEPROM save image as JSON.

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

SIZE = 2048
PITCH = 0xA0
FILE_LEN = 0x8C
NFILES = 11


def sjis_word(buf, off):
    """One Shift-JIS char stored as a little-endian 16-bit word."""
    raw = bytes(buf[off:off + 2])
    be = bytes((raw[1], raw[0]))
    try:
        return be.decode("shift_jis")
    except UnicodeDecodeError:
        return None


def name_str(buf, off):
    chars = [sjis_word(buf, off + i * 2) for i in range(4)]
    return "".join(c if c else "\ufffd" for c in chars)


def set_flags(buf, base):
    return [base + n for n in range(len(buf) * 8)
            if buf[n // 8] >> (n % 8) & 1]


def parse_file(buf, n):
    base = n * PITCH
    f = bytes(buf[base:base + FILE_LEN])
    (cp1, v24, month, day) = struct.unpack_from("<BBBB", f, 0)
    first = name_str(f, 4)
    last = name_str(f, 15)
    story_var = list(struct.unpack_from("<28H", f, 26))
    (scene,) = struct.unpack_from("<H", f, 82)
    bank = f[84]
    (script_start,) = struct.unpack_from("<H", f, 85)
    (block,) = struct.unpack_from("<H", f, 87)
    (counter,) = struct.unpack_from("<H", f, 89)
    (st9c,) = struct.unpack_from("<H", f, 91)
    (spd, wait, auto) = struct.unpack_from("<BBB", f, 93)
    disp = f[96]
    text_state = list(f[97:102])
    char_pics = list(f[102:107])
    pic_set2 = list(f[107:112])
    pic_a, bg = f[112], f[113]
    prev_char = list(f[114:119])
    prev_a, prev_bg = f[119], f[120]
    mus_req, mus_now = f[121], f[122]
    (fade1,) = struct.unpack_from("<H", f, 123)
    fade2, fade3 = f[125], f[126]
    chapter = f[127]
    flags = set_flags(f[129:140], 0)
    return {
        "slot": n,
        "offset": base,
        "used": cp1 != 0,
        "chapter_plus1": cp1,
        "chapter": chapter,
        "var24_lo": v24,
        "month": month,
        "day": day,
        "first_name": first,
        "last_name": last,
        "pad_after_first": list(f[12:15]),
        "pad_before_vars": list(f[23:26]),
        "story_var": story_var,
        "story_var_aliases": {
            "var1_return_point": story_var[1],
            "var2_gauge_a": story_var[2],
            "var3_gauge_b": story_var[3],
            "var19": story_var[19],
            "var21_last_choice": story_var[21],
            "var22_date": story_var[22],
            "var24": story_var[24],
        },
        "scene": scene,
        "script_bank": bank,
        "script_start": script_start,
        "script_block": block,
        "message_counter": counter,
        "script_state_0c9c": st9c,
        "opt_msg_speed": spd,
        "opt_page_wait_off": wait,
        "opt_auto_advance": auto,
        "disp_0ca1": disp,
        "text_state": text_state,
        "char_pics": char_pics,
        "pic_set2": pic_set2,
        "pic_a": pic_a,
        "bg_pic": bg,
        "prev_char_pics": prev_char,
        "prev_pic_a": prev_a,
        "prev_bg_pic": prev_bg,
        "music_req": mus_req,
        "music_now": mus_now,
        "fade1": fade1,
        "fade2": fade2,
        "fade3": fade3,
        "pad_after_chapter": f[128],
        "flags_set": flags,
    }


def parse_image(path):
    with open(path, "rb") as fh:
        data = fh.read()
    if len(data) != SIZE:
        return {"file": path, "error": f"size {len(data)}, want {SIZE}",
                "valid": False, "checksum_ok": True}
    magic = bytes(data[0x20:0x22])
    (last,) = struct.unpack_from("<H", data, 0x22)
    shared = set_flags(data[0x24:0x30], 104)
    files = [parse_file(data, n) for n in range(1, NFILES + 1)]
    used = [f for f in files if f["used"]]
    return {
        "file": path,
        "magic": magic.decode("ascii", "replace"),
        "last_file": last,
        "shared_flags_104_199_set": shared,
        "shared_flags_raw": list(data[0x24:0x30]),
        "files": files,
        "used_slots": [f["slot"] for f in used],
        # No checksum in this format; validity = magic present.
        "checksum_ok": True,
        "checksum_note": "none: no checksum stored; raw words only",
        "valid": magic == b"WY",
    }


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
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.stderr.write(__doc__ + "\n")
        return 2
    out = [parse_image(p) for p in paths]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2,
                     ensure_ascii=False))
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
