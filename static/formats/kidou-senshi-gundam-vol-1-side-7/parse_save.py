#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kidou Senshi Gundam Vol. 1: Side 7, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parse Kidou Senshi Gundam Vol.1 - Side 7 save images.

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

MAGIC = b"Gundam1_1116_17\x00"

# ROM event-flag table (segment 0x4DE5 offset 0; 12 bytes per episode,
# 0-terminated flag ids). Episode e counts flags in row e-1.
EVENT_TABLE = [
    [0x03, 0x04, 0x05, 0x08],
    [0x0E, 0x0F, 0x10, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1D],
    [0x24, 0x25, 0x26, 0x27, 0x29, 0x2C],
    [0x30, 0x31, 0x32, 0x33, 0x34, 0x36, 0x38],
    [0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x43],
    [0x47, 0x48, 0x49, 0x4A, 0x4B, 0x50, 0x51, 0x52, 0x53, 0x55],
    [0x58, 0x59, 0x5C, 0x5D, 0x5E, 0x61, 0x63, 0x65],
    [0x68, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x72],
    [0x76, 0x77, 0x78, 0x79, 0x7A, 0x7C],
    [0x7F, 0x80, 0x83, 0x86, 0x87, 0x88, 0x8B],
    [0x8E, 0x8F, 0x91, 0x93],
    [0x96, 0x97, 0x98, 0x9C],
]

SKILLS = ("shooting", "melee", "reaction")


def s8(b):
    return b - 256 if b >= 128 else b


def s16(w):
    return w - 65536 if w >= 32768 else w


def block_check_ok(blk):
    """Replicate the loader check f7c2:0443 over a 221-byte block.

    Counter starts at 10; each passed test decrements; two unconditional
    decrements (one is the dead kills compare at f7c2:04E4 whose jg falls
    through to the dec). Returns True iff counter reaches 0.
    Level/total compares are SIGNED (jg), episode compares unsigned.
    """
    n = 10
    if 1 <= blk[0x01] <= 12:
        n -= 1  # episode (f7c2:0480, jb/ja)
    if 1 <= blk[0x02] <= 13:
        n -= 1  # furthest (f7c2:0491)
    for lv in blk[0x06:0x09]:
        if not (s8(lv) > 99):
            n -= 1  # levels <= 99 (signed jg)
    for off in (0x0B, 0x0F, 0x13):
        (t,) = struct.unpack_from("<H", blk, off)
        if not (s16(t) > 9999):
            n -= 1  # totals <= 9999 (signed jg)
    n -= 1  # unconditional (f7c2:04E1)
    # kills "test" (f7c2:04E4): jg target is the next instruction, so the
    # value is never rejected; the dec always runs.
    n -= 1
    return n == 0


def parse_block(blk):
    ep = blk[0x01]
    flags = list(blk[0x29:0x29 + 180])
    eps = []
    for i, row in enumerate(EVENT_TABLE):
        seen = sum(1 for f in row if flags[f])
        eps.append({"episode": i + 1, "seen": seen, "total": len(row),
                    "flags": row})
    return {
        "save_present": blk[0x00],
        "episode": blk[0x01],
        "furthest_episode": blk[0x02],
        "scene": blk[0x03],
        "game_cleared": blk[0x04],
        "bonus_record_ok": blk[0x05],
        "levels": {k: blk[0x06 + i] for i, k in enumerate(SKILLS)},
        "gains": {k: struct.unpack_from("<H", blk, o)[0]
                  for k, o in zip(SKILLS, (0x09, 0x0D, 0x11))},
        "totals": {k: struct.unpack_from("<H", blk, o)[0]
                   for k, o in zip(SKILLS, (0x0B, 0x0F, 0x13))},
        "trust": struct.unpack_from("<H", blk, 0x15)[0],
        "unlock": list(blk[0x17:0x1B]),
        "unit_counters": [
            {"uses": blk[0x1B + 2 * i], "rank": blk[0x1B + 2 * i + 1]}
            for i in range(6)],
        "kills": struct.unpack_from("<H", blk, 0x27)[0],
        "event_flags_set": [i for i, v in enumerate(flags) if v],
        "events_by_episode": eps,
        "current_episode_events": eps[ep - 1] if 1 <= ep <= 12 else None,
    }


def parse_sram(buf):
    magic_ok = bytes(buf[0x20:0x30]) == MAGIC
    main = bytes(buf[0x30:0x10D])
    backup = bytes(buf[0x10D:0x1EA])
    main_ok = block_check_ok(main)
    backup_ok = block_check_ok(backup)
    out = {
        "medium": "cart SRAM",
        "size": len(buf),
        "magic_ok": magic_ok,
        "magic": bytes(buf[0x20:0x30]).decode("ascii", "replace"),
        "main": parse_block(main),
        "backup_matches_main": backup == main,
        "main_checksum_ok": main_ok,
        "backup_checksum_ok": backup_ok,
        "checksum_note": ("no stored checksum; checksum_ok = loader "
                          "range-check verdict (f7c2:0443)"),
        # Loader: try main, else restore backup and retry, else erase.
        "valid": main_ok or backup_ok,
        "gap_zero": all(b == 0 for b in buf[0x1EA:0x1FA]),
    }
    return out


def parse_ieep(buf):
    slots = []
    for k in range(7):
        off = 0x0C + 12 * k
        (tag,) = struct.unpack_from("<H", buf, off)
        data = list(buf[off + 2:off + 12])
        rec = {"slot": k, "tag": tag, "data": data}
        if tag == 0x8000:
            rec["gundam1"] = {
                "levels": dict(zip(SKILLS, data[0:3])),
                "all_events": data[3],
            }
        slots.append(rec)
    return {
        "medium": "internal EEPROM",
        "size": len(buf),
        "age_table": list(buf[0:8]),
        "slots": slots,
        "valid": any(s["tag"] == 0x8000 for s in slots),
        "checksum_ok": None,
        "checksum_note": "shared records carry no checksum",
    }


def parse_file(path):
    buf = open(path, "rb").read()
    if len(buf) == 32768:
        doc = parse_sram(buf)
    elif len(buf) == 2048:
        doc = parse_ieep(buf)
    else:
        raise SystemExit(f"{path}: unsupported size {len(buf)}")
    doc["file"] = path
    return doc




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
    if len(argv) < 2 or argv[1].startswith("-"):
        raise SystemExit(__doc__.splitlines()[3] + "\n" + __doc__.splitlines()[4])
    docs = [parse_file(p) for p in argv[1:]]
    print(json.dumps(docs[0] if len(docs) == 1 else docs, indent=2))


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
