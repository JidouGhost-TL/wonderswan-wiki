#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Uchuu Senkan Yamato, from the JidouGhost-TL ghidra-wonderswan research wiki.

"""Decode Uchuu Senkan Yamato save images (cartridge SRAM / internal EEPROM).

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite check word(s)

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

MAGIC = b"YAMATO"
SRAM_SIZE = 0x8000
IEEP_SIZE = 0x800

SLOTS = [
    ("file1", 0x0010, 0x1A3),
    ("file2", 0x01B5, 0x1A3),
    ("file1_backup", 0x035A, 0x1A3),
    ("file2_backup", 0x04FF, 0x1A3),
    ("suspend", 0x06A4, 0xCEE),
]


def yamato_check(buf):
    """Check word: low byte = XOR of all bytes, high = 8-bit sum."""
    x = 0
    s = 0
    for v in buf:
        x ^= v
        s = (s + v) & 0xFF
    return x | (s << 8)


def decode_block_a(b):
    return {
        "unk_18": b[0x00],
        "stage": b[0x01],
        "stage_part": b[0x02],
        "unk_1b": b[0x03],
        "unk_1c": b[0x04],
        "turn": struct.unpack_from("<H", b, 0x05)[0],
        "battle_phase": b[0x07],
        "units_active": b[0x08],
        "units_start": b[0x09],
        "units_pct": b[0x0A],
        "unk_23": list(b[0x0B:0x0D]),
        "unk_25": b[0x0D],
        "unk_26": b[0x0E],
        "day_index_a": struct.unpack_from("<H", b, 0x0F)[0],
        "day_index_b": struct.unpack_from("<H", b, 0x11)[0],
        "days_left": struct.unpack_from("<H", b, 0x13)[0],
        "year": struct.unpack_from("<H", b, 0x15)[0],
        "month": b[0x17],
        "day": b[0x18],
        "date": "%04d-%02d-%02d" % (struct.unpack_from("<H", b, 0x15)[0], b[0x17], b[0x18]),
        "unk_31": list(b[0x19:0x1B]),
        "unk_33": b[0x1B],
        "unk_34_nonzero": [[i, v] for i, v in enumerate(b[0x1C:0xAD]) if v],
        "stage_flags": list(b[0xAD:0xCD]),
        "cleared_flag": b[0xCD],
        "unlock_flags": list(b[0xCE:0xDE]),
        "unk_f6_nonzero": [[i, v] for i, v in enumerate(b[0xDE:0xF7]) if v],
        "flag_13dd_copy": b[0xF7],
        "flag_13de_copy": b[0xF8],
    }


def decode_block_b(b):
    return {
        "unk_111": b[0x00],
        "materials": struct.unpack_from("<H", b, 0x01)[0],
        "crew": b[0x03],
        "lost": b[0x04],
        "unk_116_nonzero": [[i, v] for i, v in enumerate(b[0x05:0x1F]) if v],
        "unk_130": list(b[0x1F:0x26]),
        "unk_137_nonzero": [[i, v] for i, v in enumerate(b[0x26:0x8C]) if v],
        "ship_slots": list(b[0x8C:0xA2]),
        "unk_1b3": struct.unpack_from("<H", b, 0xA2)[0],
    }


def decode_slot(data, name, off, body_len):
    stored, = struct.unpack_from("<H", data, off)
    magic = bytes(data[off + 2:off + 8])
    body = bytes(data[off + 2:off + 2 + body_len])
    computed = yamato_check(body)
    checksum_ok = stored == computed
    valid = checksum_ok and magic == MAGIC
    slot = {
        "offset": "0x%04x" % off,
        "check_stored": "0x%04x" % stored,
        "check_computed": "0x%04x" % computed,
        "checksum_ok": checksum_ok,
        "magic": magic.decode("ascii", "replace"),
        "valid": valid,
    }
    if magic == MAGIC or any(body):
        base = off + 2
        slot["block_a"] = decode_block_a(body[6:6 + 0xF9])
        slot["block_b"] = decode_block_b(body[6 + 0xF9:6 + 0xF9 + 0xA4])
        if name == "suspend":
            battle = body[6 + 0xF9 + 0xA4:]
            slot["battle_len"] = len(battle)
            slot["battle_sha1_hint"] = __import__("hashlib").sha1(bytes(battle)).hexdigest()[:16]
            nz = sum(1 for v in battle if v)
            slot["battle_nonzero_bytes"] = nz
    else:
        slot["empty"] = True
    return slot


def decode_sram(path, data):
    out = {"file": path, "medium": "cartridge SRAM", "size": len(data), "slots": {}}
    for name, off, body_len in SLOTS:
        out["slots"][name] = decode_slot(data, name, off, body_len)
    out["valid"] = any(s["valid"] for s in out["slots"].values())
    out["internal_eeprom_used"] = False
    return out


def decode_ieep(path, data):
    nz = [(i, v) for i, v in enumerate(data) if v]
    return {
        "file": path,
        "medium": "internal EEPROM",
        "size": len(data),
        "used_by_game": False,
        "note": "byte-identical in every save checked, including power-on; "
                "this game keeps all saves in cartridge SRAM",
        "nonzero_bytes": len(nz),
    }


def decode_file(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) == SRAM_SIZE:
        return decode_sram(path, data)
    if len(data) == IEEP_SIZE:
        return decode_ieep(path, data)
    return {"file": path, "size": len(data), "error": "unexpected size (want 32768 .sram or 2048 .ieep)",
            "valid": False}


def fix_file(src, dst):
    with open(src, "rb") as f:
        data = bytearray(f.read())
    if len(data) != SRAM_SIZE:
        raise SystemExit("error: --fix only handles 32768-byte SRAM images")
    fixed = []
    for name, off, body_len in SLOTS:
        if bytes(data[off + 2:off + 8]) == MAGIC:
            data[off:off + 2] = struct.pack("<H", yamato_check(bytes(data[off + 2:off + 2 + body_len])))
            fixed.append(name)
    with open(dst, "wb") as f:
        f.write(data)
    print("fixed checksums for: %s" % (", ".join(fixed) if fixed else "(no signed slots)"))


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix_file(argv[2], argv[3])
        return 0
    if len(argv) < 2 or argv[1].startswith("--"):
        sys.stderr.write(__doc__ + "\n")
        return 2
    results = [decode_file(p) for p in argv[1:]]
    json.dump(results[0] if len(results) == 1 else results, sys.stdout, indent=2,
              ensure_ascii=False)
    sys.stdout.write("\n")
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
