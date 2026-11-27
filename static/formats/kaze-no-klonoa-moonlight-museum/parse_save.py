#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kaze no Klonoa - Moonlight Museum, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Kaze no Klonoa - Moonlight Museum (WonderSwan) save images to JSON.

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

SIG = b"KLONOA  "
MARKER = 0xFEFE
FPS = 75

CONF = {  # confidence per field, mirrors save.h
    "signature": "confirmed", "mid": "confirmed", "slot1": "confirmed",
    "slot2": "confirmed", "slot3": "confirmed", "current": "confirmed",
}


def vision_text(v):
    if v == 0xFF:
        return "cleared"
    return f"{v >> 4:X}-{v & 0xF:X}"


def time_text(frames):
    s = frames / FPS
    m, s = divmod(s, 60)
    return f"{int(m):02d}:{s:05.2f}"


def decode_progress(d, base):
    """Decode the 60-byte progress record at d[base:base+60] (after marker)."""
    g = lambda o, n=1: bytes(d[base + o:base + o + n])
    u8 = lambda o: d[base + o]
    u16 = lambda o: struct.unpack_from("<H", d, base + o)[0]

    def world(i):
        o = i * 8
        stones = list(g(o, 6))
        return {"best": stones, "total": u8(o + 6)}

    w = [world(i) for i in range(6)]
    best61 = (u16(0x30) << 16) | u16(0x32)
    best62 = (u16(0x34) << 16) | u16(0x36)
    extra = u8(0x27)
    completion = u8(0x17)
    return {
        "worlds": [
            {"best": w[i]["best"], "total": w[i]["total"]} for i in range(5)
        ],
        "extra_world_best": w[5]["best"],
        "extra_world_total": w[5]["total"],
        "progress": {"raw": u8(0x0F), "vision": vision_text(u8(0x0F))},
        "completion": {
            "raw": completion,
            "all_stones_worlds": [i + 1 for i in range(5) if completion & (1 << i)],
            "all_extras_cleared": bool(completion & 0x20),
        },
        "lives_carried": u8(0x1F),
        "file_number": u8(0x07),
        "extra_cleared": {
            "raw": extra,
            "visions": [f"6-{i + 1}" for i in range(6) if extra & (1 << i)],
        },
        "last_vision": {"raw": u8(0x2F), "vision": vision_text(u8(0x2F))},
        "best_time_61": {"frames": best61, "time": time_text(best61)},
        "best_time_62": {"frames": best62, "time": time_text(best62)},
        "settings": {"raw": u8(0x38), "bits_0_2": u8(0x38) & 7},
        "pad_3b": u8(0x39),
        "uninit_tail": list(g(0x3A, 2)),
    }


def decode_mid(d):
    """Decode the 32-byte mid-vision record at d[0x42:0x62]."""
    b = 0x42
    u8 = lambda o: d[b + o]
    u16 = lambda o: struct.unpack_from("<H", d, b + o)[0]
    lives = struct.unpack_from("<b", d, b + 1)[0]
    lives_ckpt = struct.unpack_from("<b", d, b + 0x17)[0]
    flags = u8(3)
    taken = [u8(8), u8(9)]
    return {
        "hearts": u8(0),
        "lives": lives,
        "pad_02": u8(2),
        "vision_flags": {
            "raw": flags,
            "bit0_rom_table": bool(flags & 0x01),
            "settings_bits_1_2": (flags >> 1) & 3,
            "bit7_rom_table": bool(flags & 0x80),
        },
        "restart_x": u16(4),
        "restart_y": u16(6),
        "taken_flags": {
            "raw": taken,
            "heart_type_bits": [i for i in range(8) if taken[0] & (1 << i)],
            "bonus_type_bits": [i for i in range(8) if taken[1] & (1 << i)],
        },
        "checkpoint_scroll": list(d[b + 0x0A:b + 0x14]),
        "checkpoint_taken": list(d[b + 0x14:b + 0x16]),
        "checkpoint_hearts": u8(0x16),
        "checkpoint_lives": lives_ckpt,
        "checkpoint_stone_bits": u16(0x18) | (u16(0x1A) << 16),
        "checkpoint_stones": u8(0x1C),
        "flag_1d": u8(0x1D),
        "entry_point": u8(0x1E),
        "vision": {"raw": u8(0x1F), "vision": vision_text(u8(0x1F))},
    }


def block(d, off, kind):
    marker = struct.unpack_from("<H", d, off)[0]
    valid = marker == MARKER
    body = None
    if kind == "mid":
        body = decode_mid(d)
    else:
        body = decode_progress(d, off + 2)
    return {
        "offset": f"{off:04x}",
        "marker": f"{marker:04x}",
        "marker_valid": valid,
        "checksum": "none",
        "checksum_ok": True,
        "record": body,
    }


def parse_sram(d, name):
    if len(d) < 0x200:
        raise ValueError(f"{name}: too short ({len(d)} bytes, need >= 512)")
    sig = bytes(d[0:8])
    sig_ok = sig == SIG
    out = {
        "medium": "cart SRAM",
        "file": name,
        "size": len(d),
        "signature": {"raw": sig.hex(), "text": sig.decode("ascii", "replace"),
                      "ok": sig_ok},
        "mid_vision": block(d, 0x40, "mid"),
        "slot1": block(d, 0x80, "prog"),
        "slot2": block(d, 0xC0, "prog"),
        "slot3": block(d, 0x100, "prog"),
        "current_game": block(d, 0x140, "prog"),
        "unused_nonzero": sorted({f"{i:04x}"
                                  for i in list(range(8, 0x40)) + list(range(0x62, 0x80))
                                  + [0xBE, 0xBF, 0xFE, 0xFF, 0x13E, 0x13F]
                                  + list(range(0x17E, min(len(d), 0x2000)))
                                  if d[i] != 0}),
        "checksum": "none (signature + FEFE markers only)",
        "checksum_ok": True,
        "valid": bool(sig_ok),
    }
    return out


def parse_ieep(d, name):
    if len(d) < 0x18:
        raise ValueError(f"{name}: too short ({len(d)} bytes, need >= 24)")
    ages = list(d[0:7])
    key = struct.unpack_from("<H", d, 0x0C)[0]
    entry = bytes(d[0x0E:0x18])
    slots27 = bytes(d[0x18:0x60]) if len(d) >= 0x60 else b""
    foreign = bytes(d[0x60:0x80]) if len(d) >= 0x80 else b""
    return {
        "medium": "internal EEPROM (shared table)",
        "file": name,
        "size": len(d),
        "ages": {"raw": ages, "this_game_slot_age": ages[0]},
        "header_pad": d[7],
        "reserved_08_0b": bytes(d[8:12]).hex(),
        "key": f"{key:04x}",
        "key_ok": key == 1,
        "entry_data": entry.hex(),
        "entry_version_ok": entry[:1] == b"\x03",
        "other_slots_nonzero": sorted({f"{i:04x}" for i in range(0x18, 0x18 + len(slots27))
                                       if slots27[i - 0x18] != 0}),
        "foreign_60_7f": foreign.hex(),
        "checksum": "none",
        "checksum_ok": True,
        "valid": bool(key == 1 and entry[:1] == b"\x03"),
    }


def parse_file(path):
    d = open(path, "rb").read()
    pl = path.lower()
    if pl.endswith(".ieep") or (not pl.endswith(".sram") and len(d) == 128):
        return parse_ieep(d, path)
    return parse_sram(d, path)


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
        sys.exit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    results = [parse_file(p) for p in argv[1:]]
    if len(results) == 1:
        print(json.dumps(results[0], indent=2))
    else:
        print(json.dumps({"files": {r["file"]: r for r in results}}, indent=2))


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
