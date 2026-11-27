#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of One Piece: Chopper no Daibouken, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Chopper no Daibouken cartridge-SRAM image (32768 bytes) into JSON.

Usage: python3 parse_save.py <save.sram> [more files] | --fix <in> <out>
Stdlib only, Python 3.11+.
"""
import json
import struct
import sys

MAGIC = b"WscActRpgChopperAdventure2003^^;"
REC_LEN = 0x23D
NSLOTS = 5
MAIN = lambda n: 0x0010 + n * REC_LEN
BACKUP = lambda n: 0x0B41 + n * REC_LEN
LAST_SLOT_OFF = 0x1672
SRAM_LEN = 32768
SLOT_NAMES = ["file1", "file2", "file3", "suspend", "checkpoint"]


def checksum_ok(rec: bytes) -> bool:
    if len(rec) != REC_LEN:
        return False
    stored = struct.unpack_from("<H", rec, 0x20)[0]
    return (sum(rec[0x22:0x23D]) & 0xFFFF) == stored


def decode_record(rec: bytes) -> dict:
    u8 = lambda o: rec[o]
    u16 = lambda o: struct.unpack_from("<H", rec, o)[0]
    u32 = lambda o: struct.unpack_from("<I", rec, o)[0]
    magic_ok = rec[0:32] == MAGIC
    csum = checksum_ok(rec)
    frames = u32(0x22)
    d = {
        "magic_ok": magic_ok,
        "checksum_ok": csum,
        "valid": magic_ok and csum,
        "stored_checksum": f"0x{u16(0x20):04x}",
        "computed_checksum": f"0x{sum(rec[0x22:0x23D]) & 0xFFFF:04x}",
        "play_frames": frames,
        "play_hms": f"{frames // 270000}:{(frames // 4500) % 60:02d}:{(frames // 75) % 60:02d}",
        "icons": f"0x{u8(0x26):02x}",
        "level_copy": u8(0x27),
        "hp_copy": u16(0x28),
        "max_hp_copy": u16(0x2A),
        "money_copy": u32(0x2C),
        "base_max_hp": u16(0x30),
        "level": u8(0x32),
        "stat_stamina": u8(0x33),
        "stat_strength": u8(0x34),
        "stat_speed": u8(0x35),
        "status_flags": f"0x{u16(0x36):04x}",
        "hp": u16(0x38),
        "counters_43a": {"b43a": u8(0x3A), "b43b": u8(0x3B), "form_mode": u8(0x3C),
                         "b43d": u8(0x3D), "w43e": u16(0x3E), "w440": u16(0x40),
                         "form_enable": u16(0x42), "w444": u16(0x44)},
        "max_hp": u16(0x46),
        "eff_stamina": u8(0x48),
        "eff_strength": u8(0x49),
        "eff_speed": u8(0x4A),
        "rp": u8(0x4B),
        "exp": u16(0x4C),
        "exp_needed": (u8(0x32) * 20 + 100) if u8(0x32) < 99 else None,
        "money": u32(0x4E),
        "unk_452": u16(0x52),
        "unk_454": u16(0x54),
        "items": [{"id": f"0x{rec[0x56 + i * 3]:02x}",
                   "count": rec[0x56 + i * 3 + 1],
                   "unk": f"0x{rec[0x56 + i * 3 + 2]:02x}"}
                  for i in range(32)],
        "item_count": u16(0xB6),
        "equipment": [f"0x{b:02x}" for b in rec[0xB8:0xB8 + 12]],
        "bonus_block": {
            "pad_4c4": f"0x{u16(0xC4):04x}",
            "bonus_sta_val": u8(0xC6), "unk_4c7": f"0x{u8(0xC7):02x}",
            "bonus_sta_flag": f"0x{u16(0xC8):04x}",
            "bonus_str_val": u8(0xCA), "unk_4cb": f"0x{u8(0xCB):02x}",
            "bonus_str_flag": f"0x{u16(0xCC):04x}",
            "bonus_spd_val": u8(0xCE), "unk_4cf": f"0x{u8(0xCF):02x}",
            "bonus_spd_flag": f"0x{u16(0xD0):04x}",
            "bonus_3_flags": f"0x{u16(0xD2):04x}",
            "unk_4d4": f"0x{u16(0xD4):04x}", "unk_4d6": f"0x{u16(0xD6):04x}",
            "bonus_idx_flag": f"0x{u16(0xD8):04x}",
            "unk_4da": f"0x{u16(0xDA):04x}", "unk_4dc": f"0x{u16(0xDC):04x}",
            "bonus5_sta_flag": f"0x{u16(0xDE):04x}",
            "bonus5_str_flag": f"0x{u16(0xE0):04x}",
            "bonus5_spd_flag": f"0x{u16(0xE2):04x}",
            "unk_4e4": f"0x{u16(0xE4):04x}", "unk_4e6": f"0x{u16(0xE6):04x}",
            "scale34_flag": f"0x{u16(0xE8):04x}",
            "bonus_idx_target": u8(0xEA),
            "descend_flags": f"0x{u16(0xEB):04x}",
        },
        "resume_marker": f"0x{u8(0xED):02x}",
        "pad_4ee": f"0x{u8(0xEE):02x}",
        "area": u16(0xEF),
        "floor": u16(0xF1),
        "entry_dir": u8(0xF3),
        "unk_4f4": [f"0x{b:02x}" for b in rec[0xF4:0xF7]],
        "unk_4f7": f"0x{u16(0xF7):04x}",
        "unk_4f9": f"0x{u16(0xF9):04x}",
        "unk_4fb_nonzero": {f"+0x{0xFB + i:02x}": f"0x{b:02x}"
                            for i, b in enumerate(rec[0xFB:0xFB + 44]) if b},
        "play_frames2": u32(0x127),
        "storage_nonempty": [{"slot": i, "id": f"0x{rec[0x12B + i * 2]:02x}",
                              "count": rec[0x12B + i * 2 + 1]}
                             for i in range(100) if rec[0x12B + i * 2] != 0xFF],
        "unk_5f3": f"0x{u16(0x1F3):04x}",
        "unk_5f5": f"0x{u16(0x1F5):04x}",
        "pad_5f7": [f"0x{b:02x}" for b in rec[0x1F7:0x1FB]],
        "event_flags_set": [i for i in range(256)
                            if (rec[0x1FB + i // 8] >> (i % 8)) & 1],
        "story_word": u16(0x21B),
        "chapter": u16(0x21D),
        "story_vars_nonzero": {f"+0x{0x21F + i:02x}": f"0x{b:02x}"
                               for i, b in enumerate(rec[0x21F:0x21F + 28]) if b},
        "text_speed": u16(0x23B),
    }
    return d


def decode_image(data: bytes, name: str) -> dict:
    if len(data) == 2048:  # console internal EEPROM: game never uses it
        return {"file": name, "medium": "internal EEPROM",
                "note": "game uses cartridge SRAM only; EEPROM stays blank",
                "all_zero": all(b == 0 for b in data),
                "valid": False, "checksum_ok": None}
    if len(data) != SRAM_LEN:
        return {"file": name, "error": f"expected {SRAM_LEN} bytes, got {len(data)}",
                "valid": False, "checksum_ok": False}
    slots = []
    any_valid = False
    for n in range(NSLOTS):
        main = decode_record(data[MAIN(n):MAIN(n) + REC_LEN])
        bak = decode_record(data[BACKUP(n):BACKUP(n) + REC_LEN])
        main["offset"] = f"0x{MAIN(n):04x}"
        bak["offset"] = f"0x{BACKUP(n):04x}"
        main["backup_identical"] = (data[MAIN(n):MAIN(n) + REC_LEN]
                                   == data[BACKUP(n):BACKUP(n) + REC_LEN])
        slot_valid = main["valid"] or bak["valid"]
        any_valid = any_valid or slot_valid
        slots.append({"slot": n, "name": SLOT_NAMES[n], "valid": slot_valid,
                      "main": main, "backup": bak})
    last_slot = struct.unpack_from("<H", data, LAST_SLOT_OFF)[0]
    head_zero = all(b == 0 for b in data[0:0x10])
    tail_zero = all(b == 0 for b in data[0x1674:])
    return {"file": name, "medium": "cartridge SRAM",
            "slots": slots, "last_slot": last_slot,
            "unused_head_zero": head_zero, "unused_tail_zero": tail_zero,
            "valid": any_valid,
            "checksum_ok": all(s["main"]["checksum_ok"] or not s["main"]["magic_ok"]
                               for s in slots)}


def fix_image(data: bytes) -> bytes:
    """Recompute and rewrite the checksum of every record with a valid magic."""
    if len(data) != SRAM_LEN:
        raise ValueError(f"expected {SRAM_LEN} bytes, got {len(data)}")
    out = bytearray(data)
    for off in [MAIN(n) for n in range(NSLOTS)] + [BACKUP(n) for n in range(NSLOTS)]:
        if bytes(out[off:off + 32]) == MAGIC:
            s = sum(out[off + 0x22:off + REC_LEN]) & 0xFFFF
            struct.pack_into("<H", out, off + 0x20, s)
    return bytes(out)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = f.read()
        with open(argv[3], "wb") as f:
            f.write(fix_image(data))
        print(f"fixed checksums: {argv[2]} -> {argv[3]}")
        return
    if len(argv) < 2 or argv[1].startswith("--"):
        print(__doc__.strip().splitlines()[0])
        print("Usage: python3 parse_save.py <save.sram> [more files] | --fix <in> <out>")
        sys.exit(2)
    results = []
    for path in argv[1:]:
        with open(path, "rb") as f:
            results.append(decode_image(f.read(), path))
    print(json.dumps(results if len(results) > 1 else results[0], indent=2))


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
