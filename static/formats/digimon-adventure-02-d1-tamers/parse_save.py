#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digimon Adventure 02 - D1 Tamers, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Digimon Adventure 02 - D1 Tamers cart-SRAM saves.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw SRAM image(s) to JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s), copy rest

Field layout mirrors save.h. Standard library only, Python 3.11+.
"""
import json
import struct
import sys
import unicodedata

COPY_A = 0x6000
COPY_B = 0x6943
STRIDE = 0x943
BODY_LEN = 0x903

# Partial game text-code table (only kana confirmed from partner names yet).
# 0xFF = padding/end. Unknown bytes render as <0xNN>.
GAME_CODE = {
    0x5A: "ア", 0x5B: "イ", 0x7A: "ム", 0x7C: "モ", 0x85: "ワ",
    0x87: "ン", 0x8A: "グ", 0x99: "ブ", 0xAB: "ー",
}

def decode_magic(raw: bytes) -> dict:
    text = raw.split(b"\x00")[0].decode("shift_jis", errors="replace")
    # Halfwidth katakana + voice marks (U+FF9E/FF9F) fold to precomposed kana.
    text = unicodedata.normalize("NFKC", text)
    return {"raw": raw.hex(), "text": text}


FACING = {0: "up", 1: "right", 2: "down", 3: "left"}


def kermit(data: bytes) -> int:
    c = 0
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return c


def decode_game_text(raw: bytes) -> dict:
    out = ""
    for b in raw:
        if b == 0xFF:
            break
        out += GAME_CODE.get(b, "<0x%02X>" % b)
    return {"raw": raw.hex(), "text": out}


def decode_record(d: bytes) -> dict:
    u16 = lambda o: struct.unpack_from("<H", d, o)[0]
    return {
        "in_use": d[0x00],
        "species": u16(0x01),
        "name": decode_game_text(d[0x03:0x09]),
        "h": [u16(0x09), u16(0x0B)],
        "a": [u16(0x0D), u16(0x0F)],
        "p": [u16(0x11), u16(0x13)],
        "s": [d[0x15], d[0x16]],
        "x": [d[0x17], d[0x18]],
        "d": [u16(0x19), u16(0x1B)],
        "unk_1d": d[0x1D],
        "status_flags": d[0x1E],
        "unk_1f": d[0x1F],
        "slot_state": d[0x20],
        "prev_species": u16(0x21),
        "base_species": u16(0x23),
        "list_a": d[0x25:0x2D].hex(),
        "growth_param": d[0x2D],
        "unk_2e": d[0x2E],
        "unk_2f": d[0x2F],
        "unk_30": d[0x30],
        "unk_31": u16(0x31),
        "unk_33": u16(0x33),
        "growth_stage": d[0x35],
        "evo_param": d[0x36],
        "unk_37": d[0x37],
        "unk_38": d[0x38],
        "evo_route": d[0x39],
        "unk_3a": d[0x3A:0x3D].hex(),
        "list_b": d[0x3D:0x4D].hex(),
        "unk_4d": d[0x4D],
        "list_c": d[0x4E:0x62].hex(),
        "unk_62": d[0x62:0x66].hex(),
        "steps": d[0x66],
        "unk_67": d[0x67],
    }


def decode_copy(img: bytes, base: int, name: str) -> dict:
    d = img[base:base + STRIDE]
    if len(d) < STRIDE:
        return {"copy": name, "base": "0x%04X" % base, "valid": False,
                "error": "image too short"}
    n = struct.unpack_from("<H", d, 1)[0]
    stored = struct.unpack_from("<H", d, n + 4)[0] if n + 6 <= len(d) else None
    calc = kermit(d[1:n + 4]) if n + 4 <= len(d) else None
    magic = decode_magic(d[0x003:0x013])
    checksum_ok = stored == calc
    framing_ok = d[0] == 2 and n == BODY_LEN and d[n + 3] == 3
    magic_ok = d[0x003:0x013] == bytes.fromhex("c3debcdeb1c4de30325f563030303100")
    copy_ok = bool(framing_ok and magic_ok and checksum_ok)
    body = d[0x003:0x003 + BODY_LEN]
    u16 = lambda o: struct.unpack_from("<H", body, o)[0]
    seen_raw = body[0x24A - 3:0x286 - 3]
    registered = [i for i in range(238)
                  if (seen_raw[i >> 2] >> ((i & 3) * 2)) & 2]
    items = [u16(0x29C + i * 2) for i in range(33)]
    return {
        "copy": name,
        "base": "0x%04X" % base,
        "start_marker": d[0],
        "body_length": n,
        "magic": magic,
        "magic_ok": magic_ok,
        "party": [decode_record(body[0x10 + i * 0x68:0x10 + (i + 1) * 0x68])
                  for i in range(3)],
        "party_count": body[0x148],
        "species_bytes": {"nonzero": sum(1 for b in body[0x149:0x149 + 238] if b),
                          "raw": body[0x149:0x149 + 238].hex()},
        "gap_23a": body[0x237],
        "started": body[0x238],
        "unk_3868": body[0x239:0x247].hex(),
        "seen": {"registered_species": registered,
                 "registered_count": len(registered),
                 "raw": seen_raw.hex()},
        "unk_38b2": body[0x283:0x28C].hex(),
        "unk_377c": u16(0x28C),
        "unk_377e": u16(0x28E),
        "unk_3780": body[0x290:0x294].hex(),
        "formation": [{"cell": body[0x294 + i * 2], "slot": body[0x295 + i * 2]}
                      for i in range(3)],
        "unk_378a": body[0x29A:0x29C].hex(),
        "items": {"list": items,
                  "nonempty": [v for v in items if v],
                  "count": body[0x2DE]},
        "list_37cf": {"nonzero": sum(1 for i in range(51) if u16(0x2DF + i * 2)),
                      "raw": body[0x2DF:0x345].hex()},
        "unk_3835": body[0x345],
        "area_select": body[0x346],
        "map_id": body[0x347],
        "room": [body[0x348], body[0x349]],
        "player": [body[0x34A], body[0x34B]],
        "unk_383c": body[0x34C],
        "facing": {"value": body[0x34D],
                   "direction": FACING.get(body[0x34D], "?")},
        "flags_383e_3846": body[0x34E:0x357].hex(),
        "unk_3847": body[0x357],
        "unk_3848": body[0x358],
        "unk_3849": body[0x359],
        "unk_384a": body[0x35A],
        "unk_384b": body[0x35B],
        "unk_384c": body[0x35C],
        "story_progress": body[0x35D],
        "flags_384e_3854": body[0x35E:0x365].hex(),
        "event_flag_a": body[0x365],
        "event_flag_b": body[0x366],
        "unk_3857": body[0x367:0x369].hex(),
        "player_name": decode_game_text(body[0x369:0x36F]),
        "stored": [decode_record(body[0x36F + i * 0x68:0x36F + (i + 1) * 0x68])
                   for i in range(9)],
        "gap2": {"all_zero": not any(body[0x717:0x77F]),
                 "raw": body[0x717:0x717 + 16].hex() + "..."},
        "block_4894": {
            "head": body[0x77F:0x78F].hex(),
            "mode": body[0x78F],
            "slots": list(body[0x790:0x799]),
            "mid_all_zero": not any(body[0x799:0x873]),
            "default_text": decode_game_text(body[0x873:0x880]),
            "tail_all_zero": not any(body[0x880:0x8F3]),
        },
        "block_390e": body[0x8F3:0x8FA].hex(),
        "dialog_subst": body[0x8FA],
        "block_390e_rest": body[0x8FB:0x903].hex(),
        "end_marker": d[n + 3] if n + 3 < len(d) else None,
        "checksum_stored": ("0x%04X" % stored) if stored is not None else None,
        "checksum_calc": ("0x%04X" % calc) if calc is not None else None,
        "checksum_ok": bool(checksum_ok),
        "valid": copy_ok,
    }


def decode_image(path: str) -> dict:
    try:
        img = open(path, "rb").read()
    except OSError as e:
        return {"file": path, "valid": False, "error": str(e)}
    if len(img) < COPY_B + STRIDE:
        return {"file": path, "size": len(img), "valid": False,
                "error": "not a 32 KiB cart-SRAM image (internal EEPROM "
                         "profiles hold no game save)"}
    a = decode_copy(img, COPY_A, "A")
    b = decode_copy(img, COPY_B, "B")
    return {"file": path, "size": len(img),
            "copies_identical": img[COPY_A:COPY_A + STRIDE] == img[COPY_B:COPY_B + STRIDE],
            "copy_a": a, "copy_b": b,
            "valid": bool(a["valid"] or b["valid"])}


def fix_image(inp: str, outp: str) -> dict:
    img = bytearray(open(inp, "rb").read())
    fixed = []
    for base in (COPY_A, COPY_B):
        d = img[base:base + STRIDE]
        if len(d) < STRIDE or d[0] != 2:
            continue
        n = struct.unpack_from("<H", d, 1)[0]
        if n != BODY_LEN or d[n + 3] != 3:
            continue
        c = kermit(d[1:n + 4])
        struct.pack_into("<H", img, base + n + 4, c)
        fixed.append("0x%04X=0x%04X" % (base, c))
    open(outp, "wb").write(bytes(img))
    return {"in": inp, "out": outp, "fixed": fixed}


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        print(json.dumps(fix_image(argv[2], argv[3]), indent=2))
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths:
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    results = [decode_image(p) for p in paths]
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
