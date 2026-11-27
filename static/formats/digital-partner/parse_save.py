#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digital Partner, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Digital Partner save parser.

Usage:
  python3 parse_save.py <sram image> [more images]
      Decode each raw SRAM image (*.sram, 32 KiB) to pretty JSON on stdout.
  python3 parse_save.py --fix <in.sram> <out.sram>
      Copy <in> to <out> with the save-block checksum recomputed.

Field layout: see save.h / the save map page on the wiki in this directory.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

MAGIC = b"-DIGITALPARTNER-"
SAVE_BASE = 0x6000
SAVE_LEN = 0x156          # bytes covered by the checksum (0x6000-0x6155)
CKSUM_OFF = 0x6156
BLOCK = 0x6010            # start of the RAM-image copy
REC_BASE = 0x6019
REC_LEN = 0x13
NREC = 11
LISTS_BASE = 0x0010
LIST_CH = 0x5FA           # 1530 bytes per character
LIST_N = 170
ENTRY_LEN = 9
NAMES_BASE = 0x6110
ALBUM_MAGIC = 0x7800
ALBUM_FLAGS = 0x7810
ALBUM_N = 72

REC_FIELDS = [
    ("flags", 1), ("char_id", 1), ("daily_a", 1), ("points", 1),
    ("list_count", 1), ("album_bits", 1), ("daily_b", 1), ("stat_a", 1),
    ("stat_b", 1), ("order", 1), ("init_10", 1), ("daily_c", 1),
    ("wait_sec", 1), ("wait_cycle", 1), ("with_sec_a", 1), ("with_cd", 1),
    ("with_sec_b", 1), ("with_min", 2),
]


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def parse_one(path):
    with open(path, "rb") as f:
        d = f.read()
    need = 0x785A
    out = {"file": path}
    if len(d) < need:
        out.update({"valid": False, "error": f"image too small ({len(d)} < {need})"})
        return out

    magic = d[SAVE_BASE:SAVE_BASE + 16]
    magic_ok = magic == MAGIC
    stored = u16(d, CKSUM_OFF)
    calc = sum(d[SAVE_BASE:SAVE_BASE + SAVE_LEN]) & 0xFFFF
    cksum_ok = stored == calc
    out["magic"] = {"ascii": magic.decode("ascii", "replace"), "ok": magic_ok}
    out["checksum"] = {"stored": stored, "computed": calc,
                       "checksum_ok": bool(cksum_ok)}
    out["valid"] = bool(magic_ok and cksum_ok)

    out["gender"] = d[BLOCK]
    name_raw = d[BLOCK + 1:BLOCK + 9]
    out["player_name"] = {"bytes": [f"{b:02X}" for b in name_raw],
                          "note": "game character codes (undecoded), FF padded"}

    chars = []
    for i in range(NREC):
        base = REC_BASE + i * REC_LEN
        rec = {"index": i}
        off = 0
        for fname, flen in REC_FIELDS:
            if flen == 1:
                rec[fname] = d[base + off]
            else:
                rec[fname] = u16(d, base + off)
            off += flen
        rec["flags_decoded"] = {
            "waiting_group": bool(rec["flags"] & 0x01),
            "joined": bool(rec["flags"] & 0x02),
            "no_autosave": bool(rec["flags"] & 0x04),
            "empty": rec["flags"] == 0xFF,
        }
        chars.append(rec)
    out["chars"] = chars

    o = REC_BASE + NREC * REC_LEN  # 0x60EA
    out["clock"] = {
        "flags": d[o],
        "flags_decoded": {"running": bool(d[o] & 0x01),
                          "day_ended": bool(d[o] & 0x80)},
        "frames_left": d[o + 1],
        "seconds_left": d[o + 2],
        "minutes_left": u16(d, o + 3),
        "minutes_played": u16(d, o + 5),
    }
    out["event_flags"] = u16(d, o + 7)
    out["counter_a"] = d[o + 9]
    out["counter_b"] = d[o + 10]
    opt = d[o + 11]
    out["option"] = {"raw": opt, "level": opt & 0x7F, "switch": bool(opt & 0x80)}
    out["partners"] = [d[o + 12], d[o + 13]]
    items = []
    for i in range(11):
        iid, cnt = d[o + 14 + i * 2], d[o + 15 + i * 2]
        items.append({"id": iid, "count": cnt,
                      "empty": iid == 0xFF})
    out["items"] = items
    out["unknown_610e"] = [f"{b:02X}" for b in d[0x610E:0x6110]]
    names = []
    for i in range(10):
        raw = d[NAMES_BASE + i * 7:NAMES_BASE + i * 7 + 7]
        names.append({"bytes": [f"{b:02X}" for b in raw],
                      "empty": all(b == 0xFF for b in raw)})
    out["name_history"] = names

    lists = []
    for c in range(11):
        used = 0
        first = None
        for n in range(LIST_N):
            b0 = d[LISTS_BASE + c * LIST_CH + n * ENTRY_LEN]
            if b0 != 0xFF:
                used += 1
                if first is None:
                    first = [f"{x:02X}" for x in
                             d[LISTS_BASE + c * LIST_CH + n * ENTRY_LEN:
                               LISTS_BASE + c * LIST_CH + n * ENTRY_LEN + 9]]
        lists.append({"char": c, "used_entries": used,
                      "first_entry": first})
    out["char_lists"] = lists

    m2 = d[ALBUM_MAGIC:ALBUM_MAGIC + 16]
    out["album"] = {
        "magic_ok": m2 == MAGIC,
        "flags": list(d[ALBUM_FLAGS:ALBUM_FLAGS + ALBUM_N]),
        "unlocked": sum(1 for b in d[ALBUM_FLAGS:ALBUM_FLAGS + ALBUM_N]
                        if b != 0),
        "unknown_7858": u16(d, 0x7858),
    }
    return out


def fix(in_path, out_path):
    with open(in_path, "rb") as f:
        d = bytearray(f.read())
    if len(d) < CKSUM_OFF + 2:
        raise SystemExit(f"{in_path}: image too small")
    calc = sum(d[SAVE_BASE:SAVE_BASE + SAVE_LEN]) & 0xFFFF
    struct.pack_into("<H", d, CKSUM_OFF, calc)
    with open(out_path, "wb") as f:
        f.write(d)
    print(f"{in_path} -> {out_path}: checksum set to {calc:04X}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix(argv[2], argv[3])
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.stderr.write(__doc__)
        raise SystemExit(2)
    res = [parse_one(p) for p in paths]
    json.dump(res[0] if len(res) == 1 else res, sys.stdout, indent=2)
    sys.stdout.write("\n")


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
