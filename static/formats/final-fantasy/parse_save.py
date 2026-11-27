#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Final Fantasy, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Final Fantasy (WonderSwan, Japan) cartridge-SRAM save image to JSON.

Usage:
  python3 parse_save.py <save.sram> [more files...]
  python3 parse_save.py --fix <in.sram> <out.sram>   # recompute slot/suspend checksums

Layout: 32 KiB SRAM. Header texts at 0x10/0x20, eight 0x300-byte slots at
0x30+n*0x300, per-slot 16-bit word-sums at 0x1bb2, suspend record at 0x1830,
last-used-slot byte at 0x1bca. See save.h for the full field map.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIG = b"FF1_SAVE_VER_008"
CART = b"FF1DG-SRAM_ID/01"
SLOT_MAGIC = b"F1"
SIZE = 32768

# Partial game-text mapping (observed on screen vs save bytes):
#   0x00 = hiragana A (member names), 0xFB = blank filler, 0xFF = end mark.
NAME_CHARS = {0x00: "\u3042"}  # あ
NAME_BLANK = 0xFB
NAME_END = 0xFF


def sum16_words(data: bytes) -> int:
    s = 0
    for i in range(0, len(data), 2):
        s = (s + struct.unpack_from("<H", data, i)[0]) & 0xFFFF
    return s


def decode_name(raw: bytes):
    """Decode 4 name bytes; returns (text, list_of_code_points)."""
    text = ""
    for b in raw:
        if b == NAME_BLANK:
            continue
        elif b in NAME_CHARS:
            text += NAME_CHARS[b]
        else:
            text += f"[0x{b:02x}]"
    return text


def set_flags(data: bytes):
    return [i for i in range(len(data) * 8) if data[i // 8] & (1 << (i % 8))]


def parse_character(chunk: bytes, idx: int):
    assert len(chunk) == 0x58
    name_raw = chunk[0x16:0x1A]
    stats = chunk[0x0C:0x11]
    combat = chunk[0x11:0x16]
    return {
        "index": idx + 1,
        "class": chunk[0x00],
        "status": struct.unpack_from("<H", chunk, 0x01)[0],
        "level": chunk[0x03],
        "exp": struct.unpack_from("<I", chunk, 0x04)[0],
        "hp": struct.unpack_from("<H", chunk, 0x08)[0],
        "max_hp": struct.unpack_from("<H", chunk, 0x0A)[0],
        "stats": {"str": stats[0], "agi": stats[1], "int": stats[2],
                  "vit": stats[3], "luck": stats[4]},
        "combat": {"attack": combat[0], "hit": combat[1], "defence": combat[2],
                   "evasion": combat[3], "magic_defence": combat[4]},
        "name_raw": name_raw.hex(),
        "name": decode_name(name_raw),
        "name_end": chunk[0x1A],
        "name_end_ok": chunk[0x1A] == NAME_END,
        "byte_1b": chunk[0x1B],  # 0x02 for mage jobs in ROM defaults, else 0
        "byte_23": chunk[0x23],  # 0x02 for mage jobs in ROM defaults, else 0
        "unknown_1c_47": chunk[0x1C:0x48].hex(),
        "unknown_1c_47_zero": all(b == 0 for b in chunk[0x1C:0x48]),
        "ff_block": chunk[0x48:0x58].hex(),
        "ff_block_all_ff": all(b == 0xFF for b in chunk[0x48:0x58]),
    }


def parse_slot(data: bytes, n: int):
    off = 0x30 + n * 0x300
    raw = data[off:off + 0x300]
    magic = raw[0:2]
    body = raw[2:]  # copy of RAM 0x0600..0x08b9 (0x2ba bytes) + zero padding
    stored = struct.unpack_from("<H", data, 0x1BB2 + n * 2)[0]
    computed = sum16_words(raw)
    checksum_ok = (computed == stored)
    has_magic = (magic == SLOT_MAGIC)
    if has_magic and checksum_ok:
        state = "valid"
    elif not has_magic and computed == 0 and stored == 0:
        state = "empty"
    elif not has_magic:
        state = "empty"  # game treats bad-magic as EMPTY even if sum nonzero
    else:
        state = "corrupt"

    def u32(ram):
        return struct.unpack_from("<I", body, ram - 0x600)[0]

    gil = u32(0x73D)
    steps = u32(0x741)
    hh, mm, ss, ff = body[0x745 - 0x600:0x749 - 0x600]
    inv = []
    for i in range(86):
        iid = body[0x691 - 0x600 + i * 2]
        cnt = body[0x691 - 0x600 + i * 2 + 1]
        if iid != 0:
            inv.append({"id": iid, "count": cnt})
    key_items = [b for b in body[0x671 - 0x600:0x691 - 0x600] if b != 0]
    chars = []
    for k in range(4):
        base = 0x75B - 0x600 + k * 0x58
        chunk = body[base:base + 0x58]
        if k == 3:
            # Last byte of member 4 (RAM 0x08ba) is never saved; file holds 0.
            chunk = chunk[:0x57] + b"\x00"
        chars.append(parse_character(bytes(chunk), k))

    slot = {
        "index": n + 1,
        "offset": f"0x{off:04x}",
        "magic": magic.decode("ascii", "replace"),
        "state": state,
        "checksum_ok": checksum_ok,
        "valid": state == "valid",
        "checksum": {"stored": f"0x{stored:04x}", "computed": f"0x{computed:04x}"},
    }
    if state == "empty":
        return slot
    b = body
    slot["fields"] = {
        "map_pos_a": [b[0], b[1]],
        "map_id": b[2],
        "unknown_603": b[3],
        "map_pos_b": [b[4], b[5]],
        "unknown_606": b[6],
        "vehicle_pos": [b[7], b[8], b[9], b[10]],
        "unknown_60b": b[11],
        "chest_flags": {"count": len(set_flags(b[0x0C:0x2C])),
                        "set": set_flags(b[0x0C:0x2C])},
        "event_flags": {"count": len(set_flags(b[0x2C:0x4C])),
                        "set": set_flags(b[0x2C:0x4C])},
        "settings": b[0x4C:0x5C].hex(),
        "unknown_65c": [b[0x5C], b[0x5D]],
        "text_colour": f"0x{struct.unpack_from('<H', b, 0x5E)[0]:04x}",
        "unknown_660": b[0x60],
        "window_palette": [f"0x{v:04x}" for v in
                           struct.unpack_from("<8H", b, 0x61)],
        "key_items": key_items,
        "inventory": inv,
        "gil": gil,
        "steps": steps,
        "time": {"hours": hh, "minutes": mm, "seconds": ss,
                 "frames_75hz": ff, "text": f"{hh:02d}:{mm:02d}"},
        "flags_749": b[0x149],
        "unknown_74a": b[0x14A],
        "table_74b": b[0x14B:0x15B].hex(),
        "characters": chars,
        "char4_last_byte_saved": f"0x{raw[0x2BC]:02x}",
        "padding_zero": all(x == 0 for x in raw[0x2BD:]),
    }
    return slot


def parse_image(path: str):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) != SIZE:
        return {"file": path, "size": len(data),
                "error": f"expected {SIZE}-byte SRAM image",
                "valid": False, "checksum_ok": False}
    sig_ok = data[0x10:0x20] == SIG
    cart_ok = data[0x20:0x30] == CART
    h_stored = struct.unpack_from("<H", data, 0x1BB0)[0]
    h_computed = sum16_words(data[0x20:0x1BB0])
    slots = [parse_slot(data, n) for n in range(8)]
    s_raw = data[0x1830:0x1BB0]
    s_stored = struct.unpack_from("<H", data, 0x1BC2)[0]
    s_computed = sum16_words(s_raw)
    s_magic = data[0x1830:0x1832]
    if s_magic == SLOT_MAGIC and s_computed == s_stored:
        s_state = "valid"
    elif s_magic == b"\x00\x00" and s_computed == 0 and s_stored == 0:
        s_state = "empty"
    elif s_magic != SLOT_MAGIC:
        s_state = "empty"
    else:
        s_state = "corrupt"
    return {
        "file": path,
        "size": len(data),
        "signature": data[0x10:0x20].decode("ascii", "replace"),
        "signature_ok": sig_ok,
        "cart_id": data[0x20:0x30].decode("ascii", "replace"),
        "cart_id_ok": cart_ok,
        "header_check": {"stored": f"0x{h_stored:04x}",
                         "computed": f"0x{h_computed:04x}",
                         "match": h_stored == h_computed,
                         "expected_format_value": "0x0125",
                         "format_value_ok": h_stored == 0x0125,
                         "checked_by_game": False,
                         "note": "format-time constant 0x0125; never updated or checked; mismatch against the current save-area sum is normal"},
        "slots": slots,
        "suspend": {"offset": "0x1830",
                    "magic": s_magic.decode("ascii", "replace"),
                    "state": s_state,
                    "checksum_ok": s_computed == s_stored,
                    "valid": s_state == "valid",
                    "checksum": {"stored": f"0x{s_stored:04x}",
                                 "computed": f"0x{s_computed:04x}"}},
        "unknown_1bc4": data[0x1BC4:0x1BCA].hex(),
        "last_slot": data[0x1BCA],
        "tail_zero": all(x == 0 for x in data[0x1BCB:]),
        "valid": bool(sig_ok and cart_ok),
    }


def fix_image(src: str, dst: str):
    with open(src, "rb") as f:
        data = bytearray(f.read())
    if len(data) != SIZE:
        raise SystemExit(f"{src}: expected {SIZE} bytes, got {len(data)}")
    for n in range(8):
        off = 0x30 + n * 0x300
        struct.pack_into("<H", data, 0x1BB2 + n * 2,
                         sum16_words(bytes(data[off:off + 0x300])))
    struct.pack_into("<H", data, 0x1BC2,
                     sum16_words(bytes(data[0x1830:0x1BB0])))
    with open(dst, "wb") as f:
        f.write(data)
    print(f"wrote {dst} with recomputed slot+suspend checksums")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_image(argv[2], argv[3])
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        raise SystemExit(0 if paths else 1)
    out = [parse_image(p) for p in paths]
    print(json.dumps(out[0] if len(out) == 1 else out,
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
