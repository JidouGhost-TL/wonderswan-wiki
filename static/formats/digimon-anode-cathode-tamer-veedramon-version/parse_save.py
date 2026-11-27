#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digimon - Anode Tamer & Cathode Tamer, Veedramon Version (HK English), from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Digimon Anode/Cathode Tamer (Veedramon HK EN) raw SRAM image.

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s)

Standard library only, Python 3.11+.
"""
import json
import struct
import sys

COPY_OFFS = (0x6000, 0x6B29)
DATA_LEN = 0x0B1F
GIFT_OFF = 0x7800

SPECIES = [
    "Botamon", "Koromon", "Agumon", "Betamon", "Tyrannomon", "Airdramon",
    "Numemon", "Punimon", "Tsunomon", "Gabumon", "Elecmon", "Frigimon",
    "Vegiemon", "Poyomon", "Tokomon", "Patamon", "Kunemon", "Unimon",
    "Centarumon", "Ogremon", "Shellmon", "Drimogemon", "Sukamon", "Etemon",
    "Yuramon", "Tanemon", "Palmon", "Kokatorimon", "Leomon", "Mojyamon",
    "Nanimon", "Zurumon", "Pagumon", "Gazimon", "Gizamon", "DarkTyrannomon",
    "Cyclonemon", "Devidramon", "Tuskmon", "Flymon", "Deltamon", "Raremon",
    "Pabumon", "Motimon", "Tentomon", "Gotsumon", "Otamamon", "Tortomon",
    "Monochromon", "Starmon", "Kuwagamon", "Gekomon", "Pichimon", "Bukamon",
    "Gomamon", "Crabmon", "Syakomon", "Dolphmon", "Seadramon", "Coelamon",
    "Gesomon", "Octomon", "Mokumon", "DemiMeramon", "Tapirmon", "Candlemon",
    "DemiDevimon", "Apemon", "Meramon", "Wizardmon", "Devimon", "Bakemon",
    "Myotismon", "Piedmon", "Nyokimon", "Yokomon", "Biyomon", "Floramon",
    "Mushroomon", "Veedramon", "Kiwimon", "Woodmon", "RedVegiemon", "Choromon",
    "Kapurimon", "ToyAgumon", "Kokuwamon", "Hagurumon", "Deputymon", "Tankmon",
    "Clockmon", "Guardromon", "Mekanorimon", "Gatomon", "Ebidramon",
    "Gorillamon", "Vilemon", "Roachmon", "Minotarumon", "Dokugumon",
    "Musyamon", "Rockmon", "Snimon", "Penguinmon", "Goburimon",
    "Ninjamon", "ShimaUnimon", "Soulmon", "Flarerizamon", "Yanmamon",
    "Kimeramon", "Machinedramon", "Millenniummon",
]
assert len(SPECIES) == 113, len(SPECIES)

TAG_ANODE = "ｱﾉｰﾄﾞﾃﾞｼﾞﾓﾝV000"
TAG_CATHODE = "ｶｿｰﾄﾞﾃﾞｼﾞﾓﾝV000"
TAG_GIFT = "ﾓﾝﾓﾝﾃﾞｼﾞﾓﾝ V002"


def crc16_kermit(data: bytes) -> int:
    crc = 0
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0x8408 if crc & 1 else crc >> 1
    return crc & 0xFFFF


def decode_text(raw: bytes) -> str:
    """Game letter codes: A-Z 0x21-0x3A, a-z 0x3E-0x57, space 00, FF end."""
    out = []
    for b in raw:
        if b == 0xFF:
            break
        if 0x21 <= b <= 0x3A:
            out.append(chr(ord("A") + b - 0x21))
        elif 0x3E <= b <= 0x57:
            out.append(chr(ord("a") + b - 0x3E))
        elif b == 0x00:
            out.append(" ")
        else:
            out.append(f"<{b:02x}>")
    return "".join(out)


def decode_tag(raw: bytes) -> str:
    """Half-width katakana (0xA1-0xDF) + ASCII, NUL terminated."""
    out = []
    for b in raw:
        if b == 0x00:
            break
        if 0xA1 <= b <= 0xDF:
            out.append(chr(0xFF61 + b - 0xA1))
        elif 0x20 <= b <= 0x7E:
            out.append(chr(b))
        else:
            out.append(f"<{b:02x}>")
    return "".join(out)


def side_of(tag: str) -> str:
    if tag == TAG_ANODE:
        return "anode"
    if tag == TAG_CATHODE:
        return "cathode"
    return "unknown"


def decode_record(r: bytes) -> dict:
    sp = r[1]
    return {
        "in_use": r[0],
        "species": sp,
        "species_name": SPECIES[sp] if sp < len(SPECIES) else None,
        "name": decode_text(r[0x02:0x0A]),
        "name_raw": r[0x02:0x0A].hex(),
        "name2": decode_text(r[0x0A:0x12]),
        "name2_raw": r[0x0A:0x12].hex(),
        "mp_max": r[0x12],
        "unk13": list(r[0x13:0x15]),
        "dp": struct.unpack_from("<H", r, 0x15)[0],
        "ap": struct.unpack_from("<H", r, 0x17)[0],
        "pp": struct.unpack_from("<H", r, 0x19)[0],
        "sp": struct.unpack_from("<H", r, 0x1B)[0],
        "vp": struct.unpack_from("<H", r, 0x1D)[0],
        "mp_cur": r[0x1F],
        "cycle_down": r[0x20],
        "up_cur": r[0x21],
        "unk22": list(r[0x22:0x24]),
        "steps_cycle": r[0x24],
        "steps150": r[0x25],
        "unk26": r[0x26:0x34].hex(),
        "tech_slots": [[r[0x34 + i * 2], r[0x34 + i * 2 + 1]] for i in range(10)],
    }


def decode_copy(img: bytes, base: int) -> dict:
    start = img[base]
    (ln,) = struct.unpack_from("<H", img, base + 1)
    d = img[base + 3:base + 3 + DATA_LEN]
    end = img[base + 3 + DATA_LEN] if base + 3 + DATA_LEN < len(img) else None
    stored = struct.unpack_from("<H", img, base + 3 + DATA_LEN + 1)[0]
    calc = crc16_kermit(img[base + 1:base + 3 + DATA_LEN + 1])
    ok = start == 0x02 and ln == DATA_LEN and end == 0x03 and stored == calc
    tag = decode_tag(d[0:16])
    o = 0x10
    resume_mode = d[o]
    o += 1
    (money,) = struct.unpack_from("<I", d, o)
    o += 4
    (battle_pts,) = struct.unpack_from("<I", d, o)
    o += 4
    digimon = [decode_record(d[o + i * 0x48:o + (i + 1) * 0x48]) for i in range(30)]
    o += 30 * 0x48
    items = list(d[o:o + 0x20])
    o += 0x20
    item_count = d[o]
    o += 1
    digimon_count = d[o]
    o += 1
    timers_a = list(d[o:o + 3])
    o += 3
    timer_count = d[o]
    o += 1
    unk_0a30 = d[o]
    o += 1
    trigger = list(d[o:o + 0x12])
    o += 0x12
    capacity = d[o]
    o += 1
    species = list(d[o:o + 0x71])
    o += 0x71
    parallel_13b8 = list(d[o:o + 0x49])
    o += 0x49
    species_cnt = list(d[o:o + 0x71])
    o += 0x71
    stale_0952 = d[o:o + 0xD8].hex()
    o += 0xD8
    unk_0a38 = d[o:o + 0x0B].hex()
    o += 0x0B
    mmap, px, py = d[o], d[o + 1], d[o + 2]
    o += 3
    map_asset = list(d[o:o + 0x12])
    o += 0x12
    flag_369e = d[o]
    o += 1
    done = list(d[o:o + 0x0C])
    o += 0x0C
    flag_3796 = d[o]
    o += 1
    tamer_name = decode_text(d[o:o + 11])
    tamer_raw = d[o:o + 11].hex()
    o += 11
    unk_52d1 = d[o:o + 9].hex()
    o += 9
    counter_384c = d[o]
    o += 1
    story_id = d[o]
    o += 1
    chapter = d[o]
    o += 1
    stage = d[o]
    o += 1
    tbl_0948 = list(struct.unpack_from("<HHH", d, o))
    o += 6
    tbl_1340 = list(struct.unpack_from("<HHH", d, o))
    o += 6
    timers_b = list(d[o:o + 3])
    o += 3
    (gate_counter,) = struct.unpack_from("<I", d, o)
    o += 4
    assert o == DATA_LEN, hex(o)
    owned = [i for i, v in enumerate(species) if v == 2]
    seen = [i for i, v in enumerate(species) if v == 1]
    return {
        "offset": f"0x{base:04x}",
        "start_marker": start,
        "length": ln,
        "end_marker": end,
        "stored_crc": f"0x{stored:04x}",
        "computed_crc": f"0x{calc:04x}",
        "checksum_ok": ok,
        "tag": tag,
        "side": side_of(tag),
        "resume_mode": resume_mode,
        "money": money,
        "battle_pts": battle_pts,
        "digimon": digimon,
        "items": items,
        "item_count": item_count,
        "digimon_count": digimon_count,
        "timers_a": timers_a,
        "timer_count": timer_count,
        "unk_0a30": unk_0a30,
        "trigger": trigger,
        "capacity": capacity,
        "species": species,
        "owned_species": [SPECIES[i] for i in owned],
        "seen_species": [SPECIES[i] for i in seen],
        "parallel_13b8": parallel_13b8,
        "species_cnt": species_cnt,
        "stale_0952_nonzero": stale_0952.strip("0") != "",
        "unk_0a38": unk_0a38,
        "map": mmap,
        "player_x": px,
        "player_y": py,
        "map_asset": map_asset,
        "flag_369e": flag_369e,
        "event_done": done,
        "flag_3796": flag_3796,
        "tamer_name": tamer_name,
        "tamer_name_raw": tamer_raw,
        "unk_52d1": unk_52d1,
        "counter_384c": counter_384c,
        "story_id": story_id,
        "chapter": chapter,
        "stage": stage,
        "tbl_0948": tbl_0948,
        "tbl_1340": tbl_1340,
        "timers_b": timers_b,
        "gate_counter": gate_counter,
    }


def decode_image(img: bytes, name: str) -> dict:
    if len(img) < 0x8000:
        return {"file": name, "error": f"too small ({len(img)} bytes)", "valid": False}
    copies = [decode_copy(img, b) for b in COPY_OFFS]
    gift_tag = decode_tag(img[GIFT_OFF:GIFT_OFF + 16])
    gift_record = decode_record(img[GIFT_OFF + 16:GIFT_OFF + 16 + 0x48])
    gift_active = gift_tag == TAG_GIFT
    valid = any(
        c["checksum_ok"] and c["side"] in ("anode", "cathode") for c in copies
    )
    return {
        "file": name,
        "copies": copies,
        "gift_mailbox": {
            "tag": gift_tag,
            "active": gift_active,
            "record": gift_record,
        },
        "valid": valid,
    }


def fix_image(img: bytearray) -> list:
    fixed = []
    for base in COPY_OFFS:
        if img[base] != 0x02:
            continue
        (ln,) = struct.unpack_from("<H", img, base + 1)
        if ln != DATA_LEN:
            continue
        crc = crc16_kermit(bytes(img[base + 1:base + 3 + DATA_LEN + 1]))
        struct.pack_into("<H", img, base + 3 + DATA_LEN + 1, crc)
        fixed.append(f"0x{base:04x}")
    return fixed


def main(argv: list) -> int:
    if len(argv) >= 2 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in> <out>", file=sys.stderr)
            return 2
        img = bytearray(open(argv[2], "rb").read())
        fixed = fix_image(img)
        open(argv[3], "wb").write(bytes(img))
        print(json.dumps({"fixed_copies": fixed}, indent=2, ensure_ascii=False))
        return 0 if fixed else 1
    if len(argv) < 2:
        print(__doc__.strip().splitlines()[0], file=sys.stderr)
        print("usage: parse_save.py <save file> [more files]", file=sys.stderr)
        return 2
    out = [decode_image(open(p, "rb").read(), p) for p in argv[1:]]
    print(json.dumps(out if len(out) > 1 else out[0], indent=2, ensure_ascii=False))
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
