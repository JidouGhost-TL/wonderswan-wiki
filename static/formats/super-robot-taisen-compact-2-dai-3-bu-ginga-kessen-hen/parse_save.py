#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Super Robot Taisen Compact 2 Dai-3-bu: Ginga Kessen Hen, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Super Robot Taisen Compact 2 Dai-3-bu (WS) cartridge-SRAM image.

Usage:
  python3 parse_save.py <save.sram> [more.sram ...]   decode to pretty JSON
  python3 parse_save.py --fix <in.sram> <out.sram>     rewrite checksums

A 128-byte file is decoded as the console internal-EEPROM owner profile.
Standard library only, Python 3.11+.
"""
import json
import struct
import sys

SIG = 0x007B
SIG_OFF, SIG_COPY = 0x33E7, 0x7424
AREA_OFF, AREA_COPY = 0x33E9, 0x7426
AREA_START, AREA_END = 0x33EB, 0x741A  # inclusive summed range (d000:AF88)
SLOT_START = (0x33EB, 0x53C2, 0x63A5)  # suspend, Data 1, Data 2
SLOT_MARK = (0x53BE, 0x63A1, 0x7384)
SLOT_SUM = (0x53C0, 0x63A3, 0x7386)
SLOT_NAMES = ("suspend", "data1", "data2")
SLOT_DLEN = 0xFDF  # data bytes per campaign slot; sum covers first 0xFD0
NUNITS, UNIT_SZ = 123, 17
NPILOTS, PILOT_SZ = 95, 9
NWORDS, NSTOCK, NTEXT = 448, 20, 136
RECORD_OFF = (0x7388, 0x73AF, 0x73D6, 0x73FD)
SCENE_BASE = (0, 4, 9, 15, 20, 26, 30, 31)  # ROM table d000:A37C


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def sum16_af88(d, start, sum_addr):
    """d000:AF88: word sum over a slot or the whole area.

    CX = sum_addr-2-start, then 8 words per 16 bytes are added while
    BX < CX-0x10, i.e. the last 0x10 bytes before sum_addr-2 stay uncovered.
    For a campaign slot (start+0xFDF = marker) the covered range is
    start..start+0xFCF; the last 15 data bytes are not checksummed.
    Returns (value, covered_end_excl)."""
    limit = (sum_addr - 2 - start - 0x10) & 0xFFFF
    s1 = s2 = bx = 0
    while True:
        for k in (0, 2, 4, 6):
            s1 += u16(d, start + bx + k)
        for k in (8, 10, 12, 14):
            s2 += u16(d, start + bx + k)
        bx += 16
        if not bx < limit:
            break
    return (s1 + s2) & 0xFFFF, start + bx


def slot_sum(d, slot):
    return sum16_af88(d, SLOT_START[slot], SLOT_SUM[slot])[0]


def area_sum(d):
    return sum16_af88(d, AREA_START, AREA_COPY)[0]


def record_sum(d, rec):
    """c000:85EE block path: plain word sum over the 35 data bytes except the
    last one. Unproven on data (no valid record block observed)."""
    start = RECORD_OFF[rec]
    total, bx = 0, 0
    while bx < 33:
        total += u16(d, start + bx)
        bx += 2
    return total & 0xFFFF


def decode_console_name(raw):
    """Owner-name bytes to text. Console codes: 0x0B-0x24 hold A-Z (byte+0x36),
    0x00 pads/ends. Other bytes are shown as escapes (encoding unknown)."""
    out = []
    for b in raw:
        if b == 0:
            break
        if 0x0B <= b <= 0x24:
            out.append(chr(b + 0x36))
        else:
            out.append("\\x%02x" % b)
    return "".join(out)


def split_strings(raw):
    """Game-text block: 0xFF-terminated strings of unknown encoding."""
    strings, cur = [], bytearray()
    for b in raw:
        if b == 0xFF:
            strings.append({"hex": cur.hex(), "length": len(cur)})
            cur = bytearray()
        else:
            cur.append(b)
    if cur:
        strings.append({"hex": cur.hex(), "length": len(cur), "unterminated": True})
    return strings


def decode_unit(rec):
    flags = rec[0]
    up = rec[3:6]
    return {
        "flags": flags,
        "in_army": bool(flags & 1),
        "usable_now": bool(flags & 0x80),
        "index": rec[1],
        "type": rec[2],
        "upgrade_levels": [up[0] & 15, up[0] >> 4, up[1] & 15,
                            up[1] >> 4, up[2] & 15, up[2] >> 4],
        "reserved": rec[6:10].hex(),
        "pilot": rec[10] if rec[10] != 0xFF else None,
        "parts": [p if p != 0xFF else None for p in rec[11:16]],
        "group_mask": rec[16],
    }


def decode_pilot(rec):
    flags = rec[0]
    unit = struct.unpack_from("<H", rec, 1)[0]
    points = (rec[6] << 16) | struct.unpack_from("<H", rec, 4)[0]
    return {
        "flags": flags,
        "in_army": bool(flags & 1),
        "rom_flag3": bool(flags & 8),
        "usable_now": bool(flags & 0x80),
        "unit": unit if unit != 0xFFFF else None,
        "pilot_id": rec[3],
        "points": points,
        "unknown07": rec[7],
        "group_mask": rec[8],
    }


def decode_campaign(d, base):
    money = u32(d, base)
    turns = u16(d, base + 8)
    scene = d[base + 10]
    maps = u16(d, base + 12)
    cleared = (SCENE_BASE[scene] if scene < len(SCENE_BASE) else None)
    stages = (cleared + bin(maps).count("1")) if cleared is not None else None
    name = bytes(d[base + 0x2A:base + 0x3A])
    uoff = base + 0x40
    poff = uoff + NUNITS * UNIT_SZ
    woff = poff + NPILOTS * PILOT_SZ
    soff = woff + NWORDS * 2
    toff = soff + NSTOCK
    growth = [u16(d, woff + 2 * i) for i in range(NWORDS)]
    return {
        "money": money,
        "counter": u32(d, base + 4),
        "total_turns": turns,
        "total_turns_shown": turns + 1,
        "scene_index": scene,
        "scene_shown": scene + 1,
        "maps_cleared_bits": maps,
        "stages_cleared_shown": stages,
        "unknown0b": d[base + 11],
        "event_flags": bytes(d[base + 14:base + 42]).hex(),
        "owner_name_raw": name.hex(),
        "owner_name": decode_console_name(name),
        "birth_year": u16(d, base + 0x3A),
        "birth_month": d[base + 0x3C],
        "birth_day": d[base + 0x3D],
        "sex": d[base + 0x3E],
        "blood_type": d[base + 0x3F],
        "units": [decode_unit(bytes(d[uoff + UNIT_SZ * i:uoff + UNIT_SZ * (i + 1)]))
                  for i in range(NUNITS)],
        "pilots": [decode_pilot(bytes(d[poff + PILOT_SZ * i:poff + PILOT_SZ * (i + 1)]))
                   for i in range(NPILOTS)],
        "growth": growth,
        "growth_hi": [g >> 8 for g in growth],
        "growth_level": [g & 0xFF for g in growth],
        "stock": list(d[soff:soff + NSTOCK]),
        "text_raw": bytes(d[toff:toff + NTEXT]).hex(),
        "text_strings": split_strings(bytes(d[toff:toff + NTEXT])),
        "group_flags": d[base + 0xFDE],
    }


def decode_suspend_battle(d):
    b = 0x33F3
    fields = {
        "ram_096f": u16(d, b), "ram_0971": u16(d, b + 2),
        "ram_0248": u16(d, b + 4), "ram_024a": u16(d, b + 6),
        "ram_0242": u16(d, b + 8),
        "ram_08dc": bytes(d[b + 10:b + 42]).hex(),
        "ram_02fc": d[b + 42], "ram_02fb": d[b + 43],
        "ram_0179": u16(d, b + 44), "ram_017b": u16(d, b + 46),
        "ram_017d": u16(d, b + 48), "ram_017f": u16(d, b + 50),
        "ram_0181": u16(d, b + 52), "ram_0183": u16(d, b + 54),
    }
    units = [bytes(d[0x3463 + 58 * i:0x3463 + 58 * (i + 1)]).hex()
             for i in range(54)]
    objs = [bytes(d[0x409F + 14 * i:0x409F + 14 * (i + 1)]).hex()
            for i in range(64)]
    return {"fields": fields, "battle_units": units, "battle_objects": objs}


def decode_sram(path, data):
    if len(data) != 0x8000:
        raise ValueError("%s: expected 32768 bytes, got %d" % (path, len(data)))
    sig1, sig2 = u16(data, SIG_OFF), u16(data, SIG_COPY)
    a1, a2 = u16(data, AREA_OFF), u16(data, AREA_COPY)
    acalc = area_sum(data)
    area_ok = (a1 == acalc and a2 == acalc)
    sig_ok = (sig1 == SIG and sig2 == SIG)
    slots = []
    for i in range(3):
        mark = u16(data, SLOT_MARK[i])
        stored = u16(data, SLOT_SUM[i])
        calc = slot_sum(data, i)
        ok = (mark == SIG and stored == calc)
        entry = {"name": SLOT_NAMES[i], "offset": SLOT_START[i],
                 "marker": mark, "checksum_stored": stored,
                 "checksum_computed": calc, "checksum_ok": ok, "valid": ok}
        if i == 0:
            entry["battle"] = decode_suspend_battle(data)
        # campaign header exists in every slot image (suspend: 0x342B)
        entry["campaign"] = decode_campaign(
            data, SLOT_START[i] if i else 0x342B)
        slots.append(entry)
    records = []
    for r in range(4):
        base = RECORD_OFF[r]
        mark = u16(data, base + 35)
        stored = u16(data, base + 37)
        calc = record_sum(data, r)
        ok = (mark == SIG and stored == calc)
        records.append({"index": r, "offset": base,
                        "data": bytes(data[base:base + 35]).hex(),
                        "marker": mark, "checksum_stored": stored,
                        "checksum_computed": calc, "checksum_ok": ok,
                        "valid": ok})
    campaign_valid = any(s["valid"] for s in slots[1:])
    return {
        "file": path,
        "size": len(data),
        "signature": [sig1, sig2],
        "signature_ok": sig_ok,
        "area_checksum_stored": [a1, a2],
        "area_checksum_computed": acalc,
        "area_checksum_ok": area_ok,
        "checksum_ok": area_ok,  # top-level: whole-image protection state
        "valid": bool(sig_ok and area_ok and campaign_valid),
        "slots": slots,
        "records": records,
        "unused_zero": set(data[0x7428:]) == {0},
    }


def decode_ieep(path, data):
    name = bytes(data[0x60:0x70])
    year = (data[0x70] | (data[0x71] << 8))
    return {
        "file": path,
        "size": len(data),
        "kind": "console_owner_profile",
        "owner_name_raw": name.hex(),
        "owner_name": decode_console_name(name),
        "birth_year_bcd": "%02x%02x" % (data[0x71], data[0x70]),
        "birth_month_day_word": "%02x%02x" % (data[0x73], data[0x72]),
        "sex_blood_word": "%02x%02x" % (data[0x75], data[0x74]),
    }


def decode_file(path):
    with open(path, "rb") as f:
        data = f.read()
    if len(data) == 128:
        return decode_ieep(path, data)
    return decode_sram(path, data)


def fix_checksums(data):
    """Rewrite area + slot/record checksums in a 32 KiB image (bytearray).

    Slot/record sums are rewritten only where the marker claims valid; the
    area sum is always rewritten."""
    if len(data) != 0x8000:
        raise ValueError("expected 32768 bytes, got %d" % len(data))
    for i in range(3):
        if u16(data, SLOT_MARK[i]) == SIG:
            struct.pack_into("<H", data, SLOT_SUM[i], slot_sum(data, i))
    for r in range(4):
        base = RECORD_OFF[r]
        if u16(data, base + 35) == SIG:
            struct.pack_into("<H", data, base + 37, record_sum(data, r))
    area = area_sum(data)
    struct.pack_into("<H", data, AREA_OFF, area)
    struct.pack_into("<H", data, AREA_COPY, area)
    return data


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = bytearray(f.read())
        fix_checksums(data)
        with open(argv[3], "wb") as f:
            f.write(data)
        print("wrote %s" % argv[3])
        return 0
    if len(argv) < 2 or argv[1].startswith("-"):
        sys.stderr.write(__doc__)
        return 2
    results = [decode_file(p) for p in argv[1:]]
    json.dump(results[0] if len(results) == 1 else results, sys.stdout,
              indent=2, ensure_ascii=False)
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
