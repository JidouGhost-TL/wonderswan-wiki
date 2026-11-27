#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Senkaiden Ni (TV Animation Senkaiden Houshin Engi Yori, WonderSwan), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Senkaiden Ni (WonderSwan) save image to JSON.

Usage:
  python3 parse_save.py <save.sram> [more.sram ...] [save.ieep ...]
      .sram = 32 KB cartridge SRAM image; .ieep = 2 KB internal EEPROM image.
      Prints one pretty JSON object per file.
  python3 parse_save.py --fix <in.sram> <out.sram>
      Rewrites the SRAM checksum (and IEEP link XOR for .ieep) of an edited image.

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

MAGIC = b"000925190422\x00\xff\x00"  # 15 bytes, ROM 9000:16a8
SAVE_START, SAVE_END = 0x5900, 0x7FFE  # checksum range (end exclusive)
CHECK_OFF = 0x7FFE


def checksum(data: bytes) -> int:
    """A=B=0; per byte: B=2B; A+=b; B+=A (all 8-bit). Returns A | B<<8."""
    a = b = 0
    for byte in data[SAVE_START:SAVE_END]:
        b = (2 * b) & 0xFF
        a = (a + byte) & 0xFF
        b = (b + a) & 0xFF
    return a | (b << 8)


def u24le(b: bytes) -> int:
    return b[0] | (b[1] << 8) | (b[2] << 16)


def flags_set(data: bytes, base: int, nbytes: int = 4096):
    return [i * 8 + j for i in range(nbytes)
            for j in range(8) if (data[base + i] >> j) & 1]


def decode_record(data: bytes, off: int) -> dict:
    skills = []
    for i in range(9):
        sid = struct.unpack_from("<H", data, off + 0x19 + i * 4)[0]
        pad = data[off + 0x19 + i * 4 + 2: off + 0x19 + i * 4 + 4]
        skills.append({"id": sid, "pad": list(pad)})
    return {
        "id": data[off],
        "unk_01": data[off + 1],
        "unk_02": data[off + 2],
        "nibbles": {"hi": data[off + 3] >> 4, "lo": data[off + 3] & 0xF},
        "level": data[off + 4],
        "unk_05": data[off + 5],
        "exp_guess": struct.unpack_from("<H", data, off + 6)[0],
        "hp_cur": struct.unpack_from("<H", data, off + 8)[0],
        "ep_cur": struct.unpack_from("<H", data, off + 0x0A)[0],
        "hp_max": struct.unpack_from("<H", data, off + 0x0C)[0],
        "ep_max": struct.unpack_from("<H", data, off + 0x0E)[0],
        "stats": list(data[off + 0x10: off + 0x17]),
        "unk_17": data[off + 0x17],
        "skill_count": data[off + 0x18],
        "skills": skills,
    }


def decode_area(data: bytes, base: int) -> dict:
    """Decode the game-state area (base 0x0000 live or 0x5900 saved copy)."""
    inv_id = list(data[base + 0x1036: base + 0x1066])
    inv_n = list(data[base + 0x1066: base + 0x1096])
    key_id = list(data[base + 0x1096: base + 0x10AE])
    key_n = list(data[base + 0x10AE: base + 0x10C6])
    return {
        "magic": data[base:base + 15].hex(),
        "magic_ok": bytes(data[base:base + 15]) == MAGIC,
        "flags_set": flags_set(data, base + 0x30),
        "money": u24le(data[base + 0x1030: base + 0x1033]),
        "reward_total": u24le(data[base + 0x1033: base + 0x1036]),
        "inventory": [{"id": i, "count": c} for i, c in zip(inv_id, inv_n) if i],
        "inventory_empty_slots": sum(1 for i in inv_id if not i),
        "key_items": [{"id": i, "count": c} for i, c in zip(key_id, key_n) if i],
        "key_empty_slots": sum(1 for i in key_id if not i),
        "characters": [decode_record(data, base + 0x10C6 + r * 0x3D)
                       for r in range(22)],
        "unk_1684": data[base + 0x1684],
        "map_id": struct.unpack_from("<H", data, base + 0x1686)[0],
        "pos_x": data[base + 0x1688],
        "pos_y": data[base + 0x1689],
        "cam_x": data[base + 0x168A],
        "cam_y": data[base + 0x168B],
        "step_counter": struct.unpack_from("<H", data, base + 0x168E)[0],
        "unk_1691": data[base + 0x1691],
        "unk_1692": struct.unpack_from("<H", data, base + 0x1692)[0],
        "unk_1698": struct.unpack_from("<H", data, base + 0x1698)[0],
        "unk_169a": struct.unpack_from("<H", data, base + 0x169A)[0],
        "unk_169d": data[base + 0x169D],
        "map_bytes": f"{base + 0x169E:#x}..{base + 0x218F:#x} ({0x218F - 0x169E + 1} bytes)",
        "iram_image": f"{base + 0x2190:#x}..{base + 0x265E:#x} (IRAM 00D0..059E snapshot)",
        "rom_bank_c2": data[base + 0x265F],
        "rom_bank_c3": data[base + 0x2660],
    }


def parse_sram(path: str) -> dict:
    with open(path, "rb") as f:
        data = f.read()
    if len(data) != 0x8000:
        return {"file": path, "error": f"expected 32768 bytes, got {len(data)}",
                "valid": False, "checksum_ok": False}
    calc = checksum(data)
    stored = data[CHECK_OFF] | (data[CHECK_OFF + 1] << 8)
    checksum_ok = calc == stored
    magic_ok = bytes(data[SAVE_START:SAVE_START + 15]) == MAGIC
    out = {
        "file": path,
        "medium": "cart SRAM",
        "magic_ok": magic_ok,
        "checksum_stored": f"{stored:#06x}",
        "checksum_calc": f"{calc:#06x}",
        "checksum_ok": checksum_ok,
        "valid": bool(magic_ok and checksum_ok),
        "live": decode_area(data, 0x0000),
        "saved": decode_area(data, 0x5900),
        "name_check_record": {
            "offset": "0x2e10",
            "bytes": list(data[0x2E10:0x2E14]),
        },
    }
    return out


def parse_ieep(path: str) -> dict:
    with open(path, "rb") as f:
        data = f.read()
    if len(data) != 0x800:
        return {"file": path, "error": f"expected 2048 bytes, got {len(data)}",
                "valid": False, "checksum_ok": False}
    key = struct.unpack_from("<H", data, 0x0C)[0]
    rec = data[0x0E:0x17]  # 9 bytes before XOR
    xor_calc = 0
    for b in rec:
        xor_calc ^= b
    xor_ok = xor_calc == data[0x17]
    flag_bits = rec[0] | (rec[1] << 8) | (rec[2] << 16)
    return {
        "file": path,
        "medium": "internal EEPROM",
        "lru": list(data[0:7]),
        "link_record": {
            "key": key,
            "key_is_this_game": key == 6,
            "flags_9001_9022": [9001 + i for i in range(22) if (flag_bits >> i) & 1],
            "has_item_70": bool(rec[4] & 0x01),
            "has_item_72": bool(rec[4] & 0x02),
            "has_item_6f": bool(rec[4] & 0x04),
            "has_item_71": bool(rec[4] & 0x08),
            "flag_8050": bool(rec[4] & 0x10),
            "flag_8051": bool(rec[4] & 0x20),
            "flag_8052": bool(rec[4] & 0x40),
            "flag_8000": bool(rec[4] & 0x80),
            "version": rec[8],
            "xor_stored": data[0x17],
            "xor_calc": xor_calc,
        },
        "checksum_ok": bool(xor_ok),
        "valid": bool(key == 6 and rec[8] == 8 and xor_ok),
    }


def fix_file(inp: str, outp: str) -> None:
    with open(inp, "rb") as f:
        data = bytearray(f.read())
    if len(data) == 0x8000:
        c = checksum(bytes(data))
        data[CHECK_OFF] = c & 0xFF
        data[CHECK_OFF + 1] = (c >> 8) & 0xFF
        print(f"SRAM checksum set to {c:#06x}")
    elif len(data) == 0x800:
        x = 0
        for b in data[0x0E:0x17]:
            x ^= b
        data[0x17] = x
        print(f"IEEP link XOR set to {x:#04x}")
    else:
        sys.exit(f"error: {inp}: expected 32768 or 2048 bytes, got {len(data)}")
    with open(outp, "wb") as f:
        f.write(data)
    print(f"wrote {outp}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_file(argv[2], argv[3])
        return
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a.startswith("-") for a in argv[1:]):
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    for p in paths:
        if p.endswith(".ieep"):
            print(json.dumps(parse_ieep(p), indent=2, ensure_ascii=False))
        else:
            print(json.dumps(parse_sram(p), indent=2, ensure_ascii=False))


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
