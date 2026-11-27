#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Umizuri ni Ikou!, from the JidouGhost-TL ghidra-wonderswan research wiki.

"""Decode Umizuri ni Ikou! save data.

The game keeps its continue password in the console's built-in EEPROM
(128-byte raw image, 64 words). It owns one 12-byte entry (key 0x000A)
in a 7-entry table shared with other games; the entry holds a 7-byte
packed progress record plus a 0xAA marker.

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

KANA = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん"
ALPHA = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
GAME_KEY = 0x000A
ENTRY_LEN = 12
NSTAGES = 5
# Fish/monster species ids per stage (ROM f000:2512 lists, FF-terminated).
STAGE_LISTS = {
    0: [1, 2, 5, 6, 12, 13, 14, 18, 19, 23],
    1: [0, 5, 7, 8, 9, 15, 16, 17, 20, 21],
    2: [0, 7, 8, 11, 14, 16, 18, 19, 20, 22, 23, 24],
    3: [1, 2, 3, 4, 6, 9, 10, 13, 15, 17, 21, 22],
    4: [25, 26, 27, 28, 29, 30, 31, 32],
}
STAGE_NAMES = ["1", "2", "3", "4", "special"]


def digit_to_char(d):
    return KANA[d] if d < 46 else ALPHA[d - 46]


def char_to_digit(c):
    if c in KANA:
        return KANA.index(c)
    return 46 + ALPHA.index(c)


def unpack_record(rec7):
    """Split the 7-byte big-endian record into fields (f000:a917/a65f order)."""
    v = int.from_bytes(rec7, "big")
    out = {
        "key": v & 0x1F,
        "stage": (v >> 5) & 0x07,
    }
    out["catch_grades"] = [(v >> (8 + 2 * i)) & 0x03 for i in range(12)]
    out["items"] = (v >> 32) & 0x3F
    out["unknown_e28"] = (v >> 38) & 0xFF
    out["special_counter"] = (v >> 46) & 0xFF
    out["padding"] = v >> 54
    return out


def record_to_password(rec7):
    """Rebuild the 10-character screen password (f000:a5c1)."""
    b = list(rec7)
    r = b[6] & 0x1F
    for k in range(6):
        b[k] = (b[k] + (r << k)) & 0xFF
    v = int.from_bytes(bytes(b), "big")
    vals = []
    for _ in range(9):
        digit = 0
        for _ in range(6):
            digit = (digit << 1) | (v & 1)
            v >>= 1
        vals.append(digit)
    shown = vals[::-1] + [sum(vals) & 0x3F]
    return "".join(digit_to_char(x) for x in shown), shown


def password_to_record(pw):
    """Decode a 10-character password back to the 7-byte record (f000:a80e).

    Returns None when the sum digit is wrong.
    """
    d = [char_to_digit(c) for c in pw]
    if sum(d[:9]) & 0x3F != d[9]:
        return None
    v = 0
    for val in (d[8 - i] for i in range(9)):  # last shown char first
        for j in range(6):
            v = (v >> 1) | (((val >> (5 - j)) & 1) << 55)
    v >>= 2  # two padding bits
    b = list(v.to_bytes(7, "big"))
    r = b[6] & 0x1F
    for k in range(6):
        b[k] = (b[k] - (r << k)) & 0xFF
    return bytes(b)


def decode_image(data, name="<input>"):
    if len(data) < 128:
        return {"file": name, "valid": False, "checksum_ok": False,
                "error": f"short image: {len(data)} bytes, need 128"}
    ages = list(data[0:7])
    spare = data[7]
    entries = []
    for n in range(7):
        off = 0x0C + 12 * n
        words = struct.unpack_from("<6H", data, off)
        entries.append({"slot": n + 1, "offset": off, "key": words[0],
                        "words": list(words)})
    ours = next((e for e in entries if e["key"] == GAME_KEY), None)
    owner = bytes(data[0x60:0x80]).hex()
    res = {"file": name, "ages": ages, "header_spare": spare,
           "owner_data_hex": owner, "valid": False, "checksum_ok": False}
    if ours is None:
        res["entry"] = None
        res["note"] = "no entry with game key 0x000A; no save stored"
        return res
    off = ours["offset"]
    rec = bytes(data[off + 2:off + 9])
    unused = bytes(data[off + 9:off + 11])
    marker = data[off + 11]
    fields = unpack_record(rec)
    pw_text, pw_digits = record_to_password(rec)
    # Validity = key found + AA marker (f000:9f4d); password self-checks
    # via its sum digit (f000:a80e), recomputed here as checksum_ok.
    valid = marker == 0xAA
    checksum_ok = valid and (sum(pw_digits[:9]) & 0x3F) == pw_digits[9]
    stage = fields["stage"]
    fish = []
    spec = STAGE_LISTS.get(stage, [])
    for i, g in enumerate(fields["catch_grades"]):
        fish.append({"slot": i + 1,
                     "species": spec[i] if i < len(spec) else None,
                     "grade": g})
    res.update({
        "entry_slot": ours["slot"],
        "entry_offset": off,
        "record_hex": rec.hex(),
        "key": fields["key"],
        "stage": stage,
        "stage_name": STAGE_NAMES[stage] if stage < NSTAGES else "invalid",
        "catch_grades": fields["catch_grades"],
        "fish": fish,
        "items": fields["items"],
        "items_binary": format(fields["items"], "06b"),
        "unknown_e28": fields["unknown_e28"],
        "special_counter": fields["special_counter"],
        "padding": fields["padding"],
        "unused_hex": unused.hex(),
        "marker": f"0x{marker:02X}",
        "password": pw_text,
        "password_digits": pw_digits,
        "checksum_ok": checksum_ok,
        "valid": valid,
    })
    return res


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
    if len(argv) < 2:
        print(__doc__.strip().splitlines()[-4:])
        print("usage: parse_save.py <save file> [more files] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    out = [decode_image(open(p, "rb").read(), p) for p in argv[1:]]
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
