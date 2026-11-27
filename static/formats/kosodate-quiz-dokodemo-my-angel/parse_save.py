#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kosodate Quiz: Dokodemo My Angel, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Kosodate Quiz: Dokodemo My Angel (WonderSwan) save images.

Usage:
  python3 parse_save.py <save file> [more files]   # SRAM (.sram, 32 KiB)
                                                    # or IEEP (.ieep, 128 B)
  python3 parse_save.py --fix <in> <out>            # rewrite checksums

Prints pretty JSON per file. SRAM slots carry "checksum_ok" (null when the
slot is empty); "valid" means at least one used slot and every used slot's
checksum verifies. Only verified text codes are decoded to Unicode (see
TEXT); unknown codes render as <XXXX>.
"""
import json
import struct
import sys

MAGIC = b"namco myangel "
SLOT = 0x12C
NBODY = 0x11C // 2  # 142 words per slot body
NEXTRA = 0x34 // 2  # 26 words per link extra block

# Game text codes verified from code/screens: 0 = あ (blank-file default,
# slot list shows あああああ); 0xD5+d = digit d (slot-list age/slot-no
# rendering, f000:bfda); 0xEB = '-' (empty-slot dashes); 0x249 = 才
# (after the age digits); 0xFFFC = blank name char (c000:1916).
TEXT = {0x0000: "あ", 0xFFFC: ""}
TEXT.update({0xD5 + d: str(d) for d in range(10)})
TEXT.update({0xEB: "-", 0x249: "才"})
BLOOD = {0: "A"}  # code 0 shown as A型; other codes never observed

STAT_NAMES = ["majime", "iroke", "otaku", "wanpaku",
              "humanities", "social", "nature"]
PTYPE_CAPTIONS = {1: "セクシーなまじめ", 15: "ねっからわんぱく"}


def text(codes):
    return "".join(TEXT.get(c, "<%04X>" % c) for c in codes)


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def slot_bases():
    return [n * SLOT for n in range(3)] + [0x384 + n * SLOT for n in range(3)]


def checksum_body(d, base, link_slot):
    """Recompute a slot checksum the way f000:c704/c812 do."""
    s = sum(struct.unpack_from("<%dH" % NBODY, d, base + 0x10)) & 0xFFFF
    mode = u16(d, base + 0x14)
    if mode & 0x100 and link_slot is not None:
        eb = 0x708 + link_slot * 0x34
        s = (s + sum(struct.unpack_from("<%dH" % NEXTRA, d, eb))) & 0xFFFF
    return s


def decode_slot(d, idx):
    base = slot_bases()[idx]
    group = "home" if idx < 3 else "link"
    magic = bytes(d[base:base + 14])
    used = magic == MAGIC
    out = {"slot": idx + 1, "group": group, "offset": "0x%04X" % base,
           "used": used, "magic": magic.decode("ascii", "replace")}
    if not used:
        out["checksum_ok"] = None
        return out
    stored = u16(d, base + 0x0E)
    comp = checksum_body(d, base, idx - 3 if idx >= 3 else None)
    out["checksum_stored"] = "0x%04X" % stored
    out["checksum_computed"] = "0x%04X" % comp
    out["checksum_ok"] = stored == comp
    mode = u16(d, base + 0x14)
    fam = list(struct.unpack_from("<5H", d, base + 0x16))
    dau = list(struct.unpack_from("<5H", d, base + 0x20))
    pap = list(struct.unpack_from("<5H", d, base + 0x2A))
    mam = list(struct.unpack_from("<5H", d, base + 0x34))
    bb = d[base + 0x3F]
    ptype = u16(d, base + 0x42)
    stats = list(struct.unpack_from("<7H", d, base + 0x4A))
    missn = u16(d, base + 0x66)
    miss = list(struct.unpack_from("<35H", d, base + 0x68))
    album = []
    for n in range(31):
        b0, b1, age, pad = d[base + 0xB0 + n * 4: base + 0xB0 + n * 4 + 4]
        album.append({"index": n, "empty": (b0, b1, age, pad) == (0xFF,) * 4,
                      "type_flags": "0x%02X" % b0, "event_byte": "0x%02X" % b1,
                      "age": age, "pad": pad})
    out["fields"] = {
        "file_id": ["0x%04X" % v for v in struct.unpack_from("<2H", d, base + 0x10)],
        "age": d[base + 0x14],
        "mode_flags": {"raw": "0x%02X" % d[base + 0x15],
                       "link_slots": bool(mode & 0x100),
                       "link_companion": bool(mode & 0x200),
                       "creation_variant": bool(mode & 0x400)},
        "family_name": {"codes": ["0x%04X" % c for c in fam], "text": text(fam)},
        "daughter_name": {"codes": ["0x%04X" % c for c in dau], "text": text(dau)},
        "papa_name": {"codes": ["0x%04X" % c for c in pap], "text": text(pap)},
        "mama_name": {"codes": ["0x%04X" % c for c in mam], "text": text(mam)},
        "birth_day": d[base + 0x3E],
        "birth_month": bb & 0x0F,
        "blood_type": {"code": bb >> 4, "label": BLOOD.get(bb >> 4)},
        "hearts": d[base + 0x40], "hearts_max": d[base + 0x41],
        "personality_type": {"id": ptype, "caption": PTYPE_CAPTIONS.get(ptype)},
        "last_event": "0x%04X" % u16(d, base + 0x44),
        "stage_count_b": u16(d, base + 0x46),
        "event_flags": "0x%04X" % u16(d, base + 0x48),
        "stats": {n: v for n, v in zip(STAT_NAMES, stats)},
        "unused_0x58": "0x%04X" % u16(d, base + 0x58),
        "judgment": u16(d, base + 0x5A),
        "intelligence": u16(d, base + 0x5C),
        "money": struct.unpack_from("<I", d, base + 0x5E)[0],
        "power_on_flags": "0x%04X" % u16(d, base + 0x62),
        "stage": u16(d, base + 0x64),
        "missed_count": missn,
        "missed_questions": ["0x%04X" % q for q in miss[:missn]],
        "progress_flags": "0x%04X" % u16(d, base + 0xAE),
        "album": album,
    }
    return out


def decode_sram(path, d):
    slots = [decode_slot(d, i) for i in range(6)]
    used = [s for s in slots if s["used"]]
    link_extra = []
    for n in range(3):
        eb = 0x708 + n * 0x34
        link_extra.append({"slot": n + 4, "offset": "0x%04X" % eb,
                           "all_zero": not any(d[eb:eb + 0x34]),
                           "hex": bytes(d[eb:eb + 0x34]).hex()})
    return {"file": path, "medium": "cart SRAM", "size": len(d),
            "valid": bool(used) and all(s["checksum_ok"] for s in used),
            "slots": slots,
            "link_extra": link_extra,
            "link_work": {"offset": "0x07A4",
                          "all_zero": not any(d[0x7A4:0x7D8]),
                          "hex": bytes(d[0x7A4:0x7D8]).hex()},
            "unused_0x7D8": {"all_zero": not any(d[0x7D8:])}}


def decode_ieep(path, d):
    order = list(d[0:7])
    entries = []
    for n in range(7):
        e = bytes(d[0x0C + n * 12:0x0C + n * 12 + 12])
        entries.append({"index": n, "empty": not any(e), "hex": e.hex()})
    return {"file": path, "medium": "internal EEPROM", "size": len(d),
            "valid": True,  # no checksum; console history, not progress
            "console_history_order": order,
            "gap_0x07": bytes(d[7:12]).hex(),
            "console_history_entries": entries,
            "owner_info": bytes(d[0x60:0x80]).hex()}


def decode(path):
    d = open(path, "rb").read()
    if len(d) == 32768:
        return decode_sram(path, d)
    if len(d) == 128:
        return decode_ieep(path, d)
    return {"file": path, "error": "unknown size %d" % len(d), "valid": False}


def fix(fin, fout):
    d = bytearray(open(fin, "rb").read())
    if len(d) != 32768:
        sys.exit("fix only supports 32 KiB SRAM images")
    n = 0
    for i, base in enumerate(slot_bases()):
        if bytes(d[base:base + 14]) != MAGIC:
            continue
        s = checksum_body(d, base, i - 3 if i >= 3 else None)
        struct.pack_into("<H", d, base + 0x0E, s)
        n += 1
    open(fout, "wb").write(bytes(d))
    print("fixed %d slot(s): %s -> %s" % (n, fin, fout))


def main(args):
    if len(args) == 3 and args[0] == "--fix":
        fix(args[1], args[2])
        return
    if not args or args[0].startswith("-"):
        sys.exit(__doc__)
    for path in args:
        print(json.dumps(decode(path), indent=2, ensure_ascii=False))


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
    main(sys.argv[1:])
