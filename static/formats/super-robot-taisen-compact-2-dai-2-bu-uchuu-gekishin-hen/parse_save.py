#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Super Robot Taisen Compact 2 Dai-2-bu: Uchuu Gekishin Hen, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Super Robot Taisen Compact 2 Part 2 (WS) cartridge-SRAM image to JSON.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>   # rewrite checksums of an edited image

Layout: battle save 0x33EB-0x53C1, Data 1 0x53C2-0x63A0, Data 2 0x63A5-0x7383,
four clear records 0x7388-0x7423, signature/area-sum pairs at 0x33E7/0x33E9 and
0x7424/0x7426. See save.h and the save map page on the wiki. Standard library only.
"""

import json
import struct
import sys

SIG = 0x007B
SIG_OFFS = (0x33E7, 0x7424)
AREA_SUM_OFFS = (0x33E9, 0x7426)
AREA_START, AREA_END = 0x33EB, 0x7424  # [start, end): words summed

SLOTS = (
    {"name": "suspend", "base": 0x33EB, "size": 0x1FD3,
     "marker": 0x53BE, "sum": 0x53C0},
    {"name": "data1", "base": 0x53C2, "size": 0xFDF,
     "marker": 0x63A1, "sum": 0x63A3},
    {"name": "data2", "base": 0x63A5, "size": 0xFDF,
     "marker": 0x7384, "sum": 0x7386},
)
CLEAR_BASES = (0x7388, 0x73AF, 0x73D6, 0x73FD)
CLEAR_MARK = (0x73AB, 0x73D2, 0x73F9, 0x7420)
CLEAR_SUM = (0x73AD, 0x73D4, 0x73FB, 0x7422)

# Game text codes (kana). Seen on the hero-setup screens; neighbors in
# gojuuon order are inferred. 0xF0 + base = voiced (dakuten) kana.
_KANA = (
    "アイウエオ"  # 0x3D-0x41
    "カキクケコ"  # 0x42-0x46
    "サシスセソ"  # 0x47-0x4B
    "タチツテト"  # 0x4C-0x50
    "ナニヌネノ"  # 0x51-0x55
    "ハヒフヘホ"  # 0x56-0x5A
    "マミムメモ"  # 0x5B-0x5F
    "ヤユヨ"      # 0x60-0x62
    "ラリルレロ"  # 0x63-0x67
    "ワヲン"      # 0x68-0x6A
    "ァィゥェォ"  # 0x6B-0x6F
    "ャュョッ"    # 0x70-0x73
)
GAMETEXT = {0x3D + i: ch for i, ch in enumerate(_KANA)}
GAMETEXT[0xBD] = "ー"
GAMETEXT[0xC0] = "="
_DAKUTEN = str.maketrans("カキクケコサシスセソタチツテトハヒフヘホウ",
                         "ガギグゲゴザジズゼゾダヂヅデドバビブベボヴ")


def checksum_stride_sum(data, start, length):
    """16-bit word sum exactly like d000:b0a6 (and the c000:4d5a area branch).

    length = (sum_addr - 2) - start for slots, 0x4039 for the whole area.
    The loop runs ceil((length - 0x10) / 16) 16-byte strides, so the last
    stride can overhang: covered bytes are [start, start + 16*iters).
    Suspend: length 0x1FD3 -> 509 strides -> [base, base+0x1FD0).
    Data:    length 0x0FDF -> 253 strides -> [base, base+0x0FD0).
    Area:    length 0x4039 -> 1027 strides -> [0x33EB, 0x741B).
    """
    room = (length - 0x10) & 0xFFFF
    total = 0
    done = 0
    while True:
        for k in range(0, 16, 2):
            total += data[start + done + k] | (data[start + done + k + 1] << 8)
        done += 16
        if not (done < room):
            break
    return total & 0xFFFF


def slot_sum_len(slot):
    return (slot["sum"] - 2) - slot["base"]


def checksum_clear(data, start):
    """Sum of the 17 little-endian words at a clear record start (c000:4d5a)."""
    return sum(struct.unpack_from("<17H", data, start)) & 0xFFFF


def u16(data, off):
    return struct.unpack_from("<H", data, off)[0]


def u32(data, off):
    return struct.unpack_from("<I", data, off)[0]


def decode_gametext(buf):
    """Decode game text codes up to 0xFF; unknown bytes become <XX>."""
    out = []
    i = 0
    while i < len(buf):
        b = buf[i]
        if b == 0xFF:
            break
        if b == 0xFE:
            out.append("\n")
            i += 1
            continue
        if b == 0xFD:  # substitution code + 1 arg byte
            out.append("<FD:%02X>" % (buf[i + 1] if i + 1 < len(buf) else 0))
            i += 2
            continue
        if 0xF0 <= b <= 0xFC and i + 1 < len(buf):
            base = GAMETEXT.get(buf[i + 1])
            out.append(base.translate(_DAKUTEN) if base else "<%02X%02X>" % (b, buf[i + 1]))
            i += 2
            continue
        out.append(GAMETEXT.get(b, "<%02X>" % b))
        i += 1
    return "".join(out)


def decode_owner_name(buf):
    """Console name codes: 0x0B-0x24 = A-Z, NUL padded."""
    out = []
    for b in buf:
        if b == 0x00:
            break
        out.append(chr(ord("A") + b - 0x0B) if 0x0B <= b <= 0x24 else "<%02X>" % b)
    return "".join(out)


def decode_battle_unit(rec):
    return {
        "status": rec[0],
        "flags1": rec[1],
        "w_+06": rec[6:10].hex(),
        "col_x": rec[0x11],
        "row_y": rec[0x12],
        "hp": u16(rec, 0x13),
        "en": u16(rec, 0x15),
        "hp_max": u16(rec, 0x17),
        "en_max": u16(rec, 0x19),
        "w_1f": rec[0x1F],
        "w_2a": rec[0x2A],
        "w_35": rec[0x35],
        "w_36": rec[0x36],
        "w_37": rec[0x37],
        "raw": rec.hex(),
    }


def decode_battle_object(rec):
    return {
        "b0": rec[0], "b1": rec[1],
        "empty_marker": u16(rec, 2) == 0xFFFF,
        "counter_+07": rec[7],
        "raw": rec.hex(),
    }


def decode_unit(rec):
    return {
        "flags": rec[0],
        "index": rec[1],
        "unit_type": rec[2],
        "upgrades": rec[3:6].hex(),
        "pilot": rec[0x0A],
        "parts": rec[0x0B:0x10].hex(),
        "group_mask": rec[0x10],
        "raw": rec.hex(),
    }


def decode_pilot(rec):
    return {
        "in_army": rec[0],
        "unit_ridden": u16(rec, 1),
        "pilot_id": rec[3],
        "points": u16(rec, 4),
        "w_+06": u16(rec, 6),
        "avail": rec[8],
        "raw": rec.hex(),
    }


def decode_names(block):
    """Six name strings in the 136-byte name block (FF-terminated)."""
    assert len(block) == 136
    # Order as stored in ROM (d000:b89c) and SRAM: male pilot first.
    # First strings start at fixed offsets; second strings are found by
    # scanning past the first FF (their exact fixed starts are +26/+13
    # in the observed sample but capacities are unconfirmed).
    def second_start(lo, hi):
        end = bytes(block[lo:hi]).find(b"\xff")
        if end < 0:
            return None
        i = lo + end + 1
        while i < hi and block[i] == 0:
            i += 1
        return i if i < hi else None

    out = {}
    out["unit_male"] = (0, 27)
    out["unit_female"] = (27, 54)
    out["full_male"] = (54, 106)
    s = second_start(54, 106)
    out["full_female"] = (s, 106) if s is not None else (None, None)
    out["short_male"] = (106, 136)
    s = second_start(106, 136)
    out["short_female"] = (s, 136) if s is not None else (None, None)
    res = {}
    for name, (a, b) in out.items():
        seg = block[a:b] if a is not None else b""
        res[name] = {"text": decode_gametext(bytes(seg)),
                     "raw": bytes(seg).hex(),
                     "offset": a}
    return res


# d000:a726 field addresses per slot (from the ROM pointer tables d000:a43c..).
CAMPAIGN_OFFS = {
    "suspend": {"money": 0x33EB, "counter": 0x33EF, "turns": 0x342B,
                "story": 0x342D, "name": 0x344D, "prof": 0x345D,
                "units": 0x441F, "pilots": 0x4C4A, "words": 0x4FA1,
                "stock": 0x5321, "text": 0x5335, "group": 0x53BD},
    "data1": {"money": 0x53C2, "counter": 0x53C6, "turns": 0x53CA,
              "story": 0x53CC, "name": 0x53EC, "prof": 0x53FC,
              "units": 0x5402, "pilots": 0x5C2D, "words": 0x5F84,
              "stock": 0x6304, "text": 0x6318, "group": 0x63A0},
    "data2": {"money": 0x63A5, "counter": 0x63A9, "turns": 0x63AD,
              "story": 0x63AF, "name": 0x63CF, "prof": 0x63DF,
              "units": 0x63E5, "pilots": 0x6C10, "words": 0x6F67,
              "stock": 0x72E7, "text": 0x72FB, "group": 0x7383},
}


def decode_campaign(data, which):
    """Fields shared by the suspend slot and Data 1/2 (written by d000:a726)."""
    o = CAMPAIGN_OFFS[which]
    turns = u16(data, o["turns"])
    return {
        "money": u32(data, o["money"]),
        "counter": u32(data, o["counter"]),
        "total_turns": turns,
        "total_turns_display": turns + 1,
        "story_progress": data[o["story"]:o["story"] + 32].hex(),
        "owner_name": decode_owner_name(data[o["name"]:o["name"] + 16]),
        "owner_name_raw": data[o["name"]:o["name"] + 16].hex(),
        "owner_birth_year": u16(data, o["prof"]),
        "owner_birth_month": data[o["prof"] + 2],
        "owner_birth_day": data[o["prof"] + 3],
        "owner_sex": data[o["prof"] + 4],
        "owner_blood": data[o["prof"] + 5],
        "units": [decode_unit(data[a:a + 17])
                  for a in range(o["units"], o["units"] + 123 * 17, 17)],
        "pilots": [decode_pilot(data[a:a + 9])
                   for a in range(o["pilots"], o["pilots"] + 95 * 9, 9)],
        "words": list(struct.unpack_from("<448H", data, o["words"])),
        "stock": data[o["stock"]:o["stock"] + 20].hex(),
        "names": decode_names(data[o["text"]:o["text"] + 136]),
        "group_flags": data[o["group"]],
    }


def decode_suspend(data):
    body = {
        "battle_a": u16(data, 0x33F3),
        "battle_b": u16(data, 0x33F5),
        "map_index": u16(data, 0x33F7),
        "battle_flags": u16(data, 0x33F9),
        "battle_flags_resumed": bool(u16(data, 0x33F9) & 0x0400),
        "map_turn": u16(data, 0x33FB),
        "battle_work": data[0x33FD:0x341D].hex(),
        "cursor_row_y": data[0x341D],
        "cursor_col_x": data[0x341E],
        "battle_values": list(struct.unpack_from("<6H", data, 0x341F)),
        "battle_units": [decode_battle_unit(data[a:a + 58])
                         for a in range(0x3463, 0x3463 + 54 * 58, 58)],
        "battle_objects": [decode_battle_object(data[a:a + 14])
                           for a in range(0x409F, 0x409F + 64 * 14, 14)],
    }
    body.update(decode_campaign(data, "suspend"))
    return body


def slot_status(data, slot):
    marker = u16(data, slot["marker"])
    stored = u16(data, slot["sum"])
    calc = checksum_stride_sum(data, slot["base"], slot_sum_len(slot))
    ok = marker == SIG and stored == calc
    empty = marker == 0xFFFF and stored == 0xFFFF
    return {"marker": marker, "checksum_stored": stored,
            "checksum_calc": calc, "checksum_ok": ok or empty,
            "valid": ok, "empty": empty}


def decode_image(data):
    if len(data) < 0x7428:
        raise ValueError("image too short (%d bytes, need >= %d)" % (len(data), 0x7428))
    sigs = [u16(data, o) for o in SIG_OFFS]
    area = [u16(data, o) for o in AREA_SUM_OFFS]
    area_calc = checksum_stride_sum(data, AREA_START, AREA_END - AREA_START)
    area_ok = sigs[0] == sigs[1] == SIG and area[0] == area[1] == area_calc
    out = {
        "signature": sigs[0], "signature_copy": sigs[1],
        "area_checksum": area[0], "area_checksum_copy": area[1],
        "area_checksum_calc": area_calc,
        "area_checksum_ok": area_ok,
    }
    sp = slot_status(data, SLOTS[0])
    out["suspend"] = {"valid": sp["valid"], "empty": sp["empty"],
                      "checksum_ok": sp["checksum_ok"],
                      "marker": sp["marker"],
                      "checksum_stored": sp["checksum_stored"],
                      "checksum_calc": sp["checksum_calc"]}
    out["suspend"].update(decode_suspend(data))
    for slot in SLOTS[1:]:
        st = slot_status(data, slot)
        entry = {"valid": st["valid"], "empty": st["empty"],
                 "checksum_ok": st["checksum_ok"], "marker": st["marker"],
                 "checksum_stored": st["checksum_stored"],
                 "checksum_calc": st["checksum_calc"]}
        entry.update(decode_campaign(data, slot["name"]))
        out[slot["name"]] = entry
    out["clear"] = []
    for i, base in enumerate(CLEAR_BASES):
        marker = u16(data, CLEAR_MARK[i])
        stored = u16(data, CLEAR_SUM[i])
        calc = checksum_clear(data, base)
        summ = data[base + 26:base + 35]
        v0 = u16(summ, 0)
        v1 = u16(summ, 1)
        out["clear"].append({
            "valid": marker == SIG and stored == calc,
            "empty": marker == 0xFFFF and stored == 0xFFFF,
            "checksum_ok": (marker == SIG and stored == calc) or
                           (marker == 0xFFFF and stored == 0xFFFF),
            "marker": marker, "checksum_stored": stored, "checksum_calc": calc,
            "name": decode_gametext(data[base:base + 26]),
            "name_raw": data[base:base + 26].hex(),
            "turns_carry": v0 & 0x3FF,
            "money_carry": ((v1 >> 2) & 0x3FF) * 5000,
            "summary_raw": summ.hex(),
        })
    out["valid"] = area_ok
    out["checksum_ok"] = area_ok
    return out


def fix_image(data):
    data = bytearray(data)
    for slot in SLOTS:
        if u16(data, slot["marker"]) == SIG:
            calc = checksum_stride_sum(data, slot["base"], slot_sum_len(slot))
            struct.pack_into("<H", data, slot["sum"], calc)
    for i, base in enumerate(CLEAR_BASES):
        if u16(data, CLEAR_MARK[i]) == SIG:
            struct.pack_into("<H", data, CLEAR_SUM[i], checksum_clear(data, base))
    calc = checksum_stride_sum(data, AREA_START, AREA_END - AREA_START)
    for off in AREA_SUM_OFFS:
        struct.pack_into("<H", data, off, calc)
    return bytes(data)


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        with open(argv[2], "rb") as f:
            data = f.read()
        with open(argv[3], "wb") as f:
            f.write(fix_image(data))
        print("wrote %s" % argv[3])
        return 0
    if len(argv) < 3 and not (len(argv) == 2 and not argv[1].startswith("--")):
        print(__doc__.strip().splitlines()[0])
        print("usage: parse_save.py [--fix <in> <out> | <save file> ...]")
        return 2
    results = {}
    for path in argv[1:]:
        with open(path, "rb") as f:
            results[path] = decode_image(f.read())
    if len(results) == 1:
        print(json.dumps(next(iter(results.values())), indent=2, ensure_ascii=False))
    else:
        print(json.dumps(results, indent=2, ensure_ascii=False))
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
