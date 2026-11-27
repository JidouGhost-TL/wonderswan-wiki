#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of SD Gundam Eiyuu Den - Musha Densetsu, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode an SD Gundam Eiyuu Den - Musha Densetsu SRAM
image into JSON. See save.h for the layout.

Usage: python3 parse_save.py <save file> [more files]
"""
import json
import struct
import sys

NOBJ = 16
NUNITS = 11
WORLD_LEN = 0x424
PARTY_LEN = 0x658
REC_LEN = 0xA81
COPIES = (("slot0", 0x0CF8), ("slot1", 0x1779))


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def flag_ids(bank):
    out = []
    for i, b in enumerate(bank):
        for bit in range(8):
            if b & (1 << bit):
                out.append(i * 8 + bit + 1)  # 1-based flag id (code: (id-1))
    return out


def parse_world(d, base):
    o = base
    w = lambda n: [u16(d, o + i * 2) for i in range(n)]
    world = {
        "obj_x": w(16),
        "obj_y": [u16(d, o + 0x20 + i * 2) for i in range(16)],
        "obj_x2": [u16(d, o + 0x40 + i * 2) for i in range(16)],
        "obj_y2": [u16(d, o + 0x60 + i * 2) for i in range(16)],
        "obj_flags": [u16(d, o + 0x80 + i * 2) for i in range(16)],
        "obj_sprite": [u16(d, o + 0xA0 + i * 2) for i in range(16)],
        "obj_tile_x": [u16(d, o + 0xC0 + i * 2) for i in range(16)],
        "obj_tile_y": [u16(d, o + 0xE0 + i * 2) for i in range(16)],
        "obj_aux_hex": d[o + 0x100:o + 0x140].hex(),
        "unk_c_hex": d[o + 0x140:o + 0x180].hex(),
        "zero_pad_all_zero": all(b == 0 for b in d[o + 0x180:o + 0x200]),
        "obj_facing": [u16(d, o + 0x200 + i * 2) for i in range(16)],
        "obj_attr": [u16(d, o + 0x220 + i * 2) for i in range(16)],
        "unk_d_hex": d[o + 0x240:o + 0x247].hex(),
        "leader_unit": d[o + 0x247],
    }
    ev = d[o + 0x248:o + 0x388]
    world["event_state_hex"] = ev.hex()
    world["event_cmd_result_3cd0"] = ev[0x108]
    world["event_last_dpad_3cd6"] = ev[0x10E]
    world["event_script_ptrs"] = [
        struct.unpack_from("<I", ev, i)[0]
        for i in (0x10, 0x14, 0x1D, 0x21, 0x25, 0x29, 0x2D, 0x31,
                  0x110, 0x114, 0x130, 0x134)
    ]
    bw = d[o + 0x388:o + 0x419]
    world["battle_counter_3d08"] = struct.unpack_from("<H", bw, 0)[0]
    world["battle_party_copy_3d11"] = list(bw[9:20])
    world["battle_work_hex"] = bw.hex()
    world["tail11_hex"] = d[o + 0x419:o + 0x424].hex()
    return world


def parse_unit(d, base):
    return {
        "type": u16(d, base + 0x00),
        "hp": u16(d, base + 0x02),
        "hp_max": u16(d, base + 0x04),
        "en": u16(d, base + 0x06),
        "en_max": u16(d, base + 0x08),
        "level": u16(d, base + 0x0A),
        "stats": [u16(d, base + 0x0C + i * 2) for i in range(4)],
        "zero_14": u16(d, base + 0x14),
        "exp": u16(d, base + 0x16),
        "zero_18": u16(d, base + 0x18),
        "equip": [d[base + 0x1A + s * 9:base + 0x1A + s * 9 + 9].hex()
                  for s in range(4)],
        "zero_3e": u16(d, base + 0x3E),
        "present": u16(d, base + 0x40),
    }


def parse_party(d, base):
    party = {
        "party_count": d[base],
        "party_members": list(d[base + 1:base + 12]),
        "hdr_pad1_hex": d[base + 0x0C:base + 0x17].hex(),
        "counter_6b7": u16(d, base + 0x17),
        "hdr_pad2_hex": d[base + 0x19:base + 0x20].hex(),
        "val_6c0": u16(d, base + 0x20),
        "val_6c2": u16(d, base + 0x22),
        "val_6c4": u16(d, base + 0x24),
        "val_6c6": u16(d, base + 0x26),
        "units": [parse_unit(d, base + 0x28 + i * 0x42)
                  for i in range(NUNITS)],
        "inv_hdr": list(d[base + 0x2FE:base + 0x302]),
        "gap_zero_all_zero": all(b == 0 for b in d[base + 0x302:base + 0x5F8]),
        "flags_a": flag_ids(d[base + 0x5F8:base + 0x628]),
        "flags_b": flag_ids(d[base + 0x628:base + 0x658]),
    }
    return party


def parse_slot(d, base):
    b = d[base]
    e = d[base + 0x425]
    c = d[base + 0xA7E]
    stored = u16(d, base + 0xA7F)
    calc = (sum(d[base + 1:base + 0x425]) +
            sum(d[base + 0x426:base + 0xA7E])) & 0xFFFF
    markers_ok = (b == 0x42 and e == 0x45 and c == 0x43)
    checksum_ok = (calc == stored)
    return {
        "marker_b": chr(b) if 32 <= b < 127 else f"0x{b:02x}",
        "marker_e": chr(e) if 32 <= e < 127 else f"0x{e:02x}",
        "marker_c": chr(c) if 32 <= c < 127 else f"0x{c:02x}",
        "markers_ok": markers_ok,
        "checksum_stored": f"0x{stored:04x}",
        "checksum_calc": f"0x{calc:04x}",
        "checksum_ok": checksum_ok,
        "valid": markers_ok and checksum_ok,
        "world": parse_world(d, base + 1),
        "party": parse_party(d, base + 0x426),
    }


def parse_file(path):
    d = open(path, "rb").read()
    if len(d) < 0x8000:
        return {"file": path, "error": f"too small ({len(d)} bytes)",
                "valid": False}
    slots = {}
    for name, base in COPIES:
        slots[name] = parse_slot(d, base)
    slots["copies_identical"] = (
        d[0x0CF8:0x0CF8 + REC_LEN] == d[0x1779:0x1779 + REC_LEN])
    return {"file": path, "size": len(d),
            "valid": slots["slot0"]["valid"] or slots["slot1"]["valid"],
            **slots}


def main(argv):
    if len(argv) < 2:
        sys.exit("usage: python3 parse_save.py <save file> [more files]")
    out = [parse_file(p) for p in argv[1:]]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2))


if __name__ == "__main__":
    main(sys.argv)
