#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Hunter X Hunter: Greed Island, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Hunter X Hunter: Greed Island WonderSwan save image.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw 32KB cart-SRAM images to JSON
  python3 parse_save.py --fix <in> <out>             rewrite block checksums of an edited image

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SRAM_SIZE = 0x8000
BLOCK = 0x364          # slot copy size: 0x362 game bytes + 2 checksum bytes
PAYLOAD = 0x362
MAIN_OFF = [0x53E2, 0x5746, 0x5AAA, 0x5E0E]
BACKUP_OFF = [0x6172, 0x64D6, 0x683A, 0x6B9E]
SLOT_NAMES = ["AUTO", "FILE 01", "FILE 02", "FILE 03"]
SIG, SIG_OFF = b"HUNTERxHUNTER IV", 0x6FE0
ROMVER, ROMVER_OFF = b"rom0329-", 0x6FF0
RAMVER, RAMVER_OFF = b"ram0307-", 0x6FF8

# Place / hunter-title names actually observed (load screen); others unknown.
PLACE_NAMES = {0: "シソの木"}
TITLE_NAMES = {0: "初心者ハンター"}


def checksum_ok(block: bytes):
    stored = block[PAYLOAD] | (block[PAYLOAD + 1] << 8)
    computed = sum(block[:PAYLOAD]) & 0xFFFF
    return stored, computed, stored == computed


def decode_block(b: bytes):
    """Decode the 0x362 game-state bytes of one slot copy."""
    d = {}
    d["fieldMode"] = b[0x00]
    d["menuOpen"] = b[0x01]
    d["month"] = b[0x02]
    d["day"] = b[0x03]
    flags2 = struct.unpack("<I", b[0x04:0x08])[0]
    d["flags2"] = {"raw": f"0x{flags2:08x}",
                   "map_places_unlocked": [i for i in range(25) if flags2 >> i & 1]}
    d["location"] = b[0x08]
    d["location_hi"] = b[0x09]
    place = struct.unpack("<H", b[0x0A:0x0C])[0]
    d["place"] = {"index": place, "name": PLACE_NAMES.get(place)}
    d["areaEntry"] = struct.unpack("<H", b[0x0C:0x0E])[0]
    d["playerX"] = struct.unpack("<H", b[0x0E:0x10])[0]
    d["playerY"] = struct.unpack("<H", b[0x10:0x12])[0]
    d["facing"] = b[0x12]
    party = list(b[0x13:0x16])
    d["party"] = [{"slot": i, "char": (None if v == 0xFF else v)} for i, v in enumerate(party)]
    flags = b[0x16:0x4A]
    d["event_flags"] = {"hex": flags.hex(),
                        "bits_set": [i for i in range(52 * 8) if flags[i >> 3] >> (i & 7) & 1]}
    money = struct.unpack("<I", b[0x4A:0x4E])[0]
    d["money"] = {"raw": money, "jenny": money * 10000, "display": f"{money}万J"}
    chars = []
    for n in range(13):
        r = b[0x4E + n * 30:0x4E + (n + 1) * 30]
        lv, r01, r02, r03, gr, r05 = r[0:6]
        hp, hpmax, ap, apmax, pw, sp, sk, lk = struct.unpack("<8H", r[6:22])
        r16 = struct.unpack("<I", r[22:26])[0]
        exp = struct.unpack("<H", r[26:28])[0]
        face, title = r[28], r[29]
        chars.append({"level": lv, "binder": r01, "r02": r02, "r03": r03,
                      "growth": gr, "r05": r05, "hp": hp, "hpMax": hpmax,
                      "ap": ap, "apMax": apmax, "power": pw, "speed": sp,
                      "skill": sk, "luck": lk, "r16": f"0x{r16:08x}",
                      "exp": exp, "face": face,
                      "title": {"index": title, "name": TITLE_NAMES.get(title)}})
    d["characters"] = chars
    binders = []
    for n in range(6):
        base = 0x1D4 + n * 0x3A
        des = b[base:base + 13]
        free = list(b[base + 13:base + 58])
        binders.append({"designated_hex": des.hex(),
                        "designated_bits_set": [i for i in range(104)
                                                if des[i >> 3] >> (i & 7) & 1],
                        "free": free,
                        "free_nonzero": [v for v in free if v]})
    d["binders"] = binders
    d["locationState_hex"] = b[0x330:0x362].hex()
    return d


def decode_copy(img: bytes, off: int):
    blk = bytes(img[off:off + BLOCK])
    stored, computed, ok = checksum_ok(blk)
    empty = all(v == 0 for v in blk)
    status = "empty" if empty else ("valid" if ok else "bad")
    return {"offset": f"0x{off:05x}", "status": status,
            "checksum_stored": f"0x{stored:04x}",
            "checksum_computed": f"0x{computed:04x}", "checksum_ok": ok}


def decode_image(path: str):
    img = open(path, "rb").read()
    out = {"file": path, "size": len(img)}
    if len(img) != SRAM_SIZE:
        out["valid"] = False
        out["error"] = f"expected {SRAM_SIZE}-byte cart SRAM image"
        return out
    sig = bytes(img[SIG_OFF:SIG_OFF + 16])
    romv = bytes(img[ROMVER_OFF:ROMVER_OFF + 8])
    ramv = bytes(img[RAMVER_OFF:RAMVER_OFF + 8])
    out["signature"] = {"text": sig.decode("ascii", "replace"), "ok": sig == SIG}
    out["program_version"] = {"text": romv.decode("ascii", "replace"), "ok": romv == ROMVER}
    out["layout_version"] = {"text": ramv.decode("ascii", "replace"), "ok": ramv == RAMVER}
    last = img[0x53E0]
    out["last_saved"] = {"raw": f"0x{last:02x}", "file": last & 3 if last & 3 else None,
                         "auto_saved": bool(last & 0x80)}
    out["new_game_flag"] = f"0x{img[0x53E1]:02x}"
    slots = []
    for i in range(4):
        main = decode_copy(img, MAIN_OFF[i])
        backup = decode_copy(img, BACKUP_OFF[i])
        data = None
        for c, off in ((main, MAIN_OFF[i]), (backup, BACKUP_OFF[i])):
            if c["status"] == "valid":
                data = decode_block(bytes(img[off:off + PAYLOAD]))
                data["_source"] = "main" if off == MAIN_OFF[i] else "backup"
                break
        slots.append({"slot": i, "name": SLOT_NAMES[i], "main": main,
                      "backup": backup, "data": data})
    out["slots"] = slots
    out["valid"] = sig == SIG and ramv == RAMVER
    return out


def fix_image(inp: str, outp: str):
    img = bytearray(open(inp, "rb").read())
    if len(img) != SRAM_SIZE:
        sys.exit(f"error: expected {SRAM_SIZE}-byte image, got {len(img)}")
    for off in MAIN_OFF + BACKUP_OFF:
    # recompute 16-bit byte-sum of payload, store little-endian after it
        s = sum(img[off:off + PAYLOAD]) & 0xFFFF
        img[off + PAYLOAD] = s & 0xFF
        img[off + PAYLOAD + 1] = s >> 8
    open(outp, "wb").write(bytes(img))
    print(f"checksums rewritten: {outp}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_image(argv[2], argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.exit(__doc__.strip())
    for i, f in enumerate(files):
        if i:
            print()
        print(json.dumps(decode_image(f), indent=2, ensure_ascii=False))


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
