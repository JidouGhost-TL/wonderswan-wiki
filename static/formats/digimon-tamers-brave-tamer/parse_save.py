#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digimon Tamers - Brave Tamer, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Digimon Tamers - Brave Tamer cartridge-EEPROM image.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>   # rewrite checksum(s) of an edited image

Prints pretty JSON per file: every field from save.h with decoded values,
plus "checksum_ok" and "valid" flags. Standard library only.
"""
import json
import struct
import sys

MAGIC = b"BRAVETAMER_V001\0"
BODY_LEN = 0x6AC
IMG_LEN = 0x6B2  # framed image: 02 len magic ... 03 crc


def crc16_kermit(data: bytes) -> int:
    """CRC-16/KERMIT: reflected poly 0x1021, init 0, no xorout."""
    c = 0
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return c


def parse(path: str) -> dict:
    raw = open(path, "rb").read()
    d = raw[:2048] + bytes(max(0, 2048 - len(raw)))
    o = {}
    o["start_marker"] = d[0]
    (o["body_length"],) = struct.unpack_from("<H", d, 1)
    o["magic"] = d[3:19].decode("ascii", "replace")
    n = o["body_length"]

    o["unknown_a86"] = struct.unpack_from("<H", d, 0x13)[0]
    o["unknown_a88"] = struct.unpack_from("<H", d, 0x15)[0]
    o["id_list"] = list(struct.unpack_from("<51H", d, 0x17))
    o["id_list_count"] = d[0x7D]
    o["unknown_af1"] = list(struct.unpack_from("<2H", d, 0x7E))
    o["unknown_af5"] = d[0x82:0x9A].hex()
    o["unknown_b0d"] = d[0x9A]
    o["unknown_b0e"] = d[0x9B:0xAE].hex()
    name = d[0xAE:0xB4]
    o["player_name_raw"] = name.hex()
    o["player_name_codes"] = [b for b in name if b != 0xFF]
    o["unknown_b27"] = {"hex": d[0xB4:0x147].hex(), "cb29": d[0xB4 + 0x28],
                        "cb79": d[0xB4 + 0x92]}
    recs = []
    for i in range(3):
        r = d[0x147 + i * 109:0x147 + (i + 1) * 109]
        recs.append({"active": r[0], "id_word": struct.unpack_from("<H", r, 12)[0],
                     "hex": r.hex()})
    o["party_records_3x109"] = recs
    o["party_follow_flag"] = d[0x28E]
    o["unknown_records_15x65"] = [d[0x28F + i * 65:0x28F + (i + 1) * 65].hex()
                                  for i in range(15)]
    o["block_head16"] = d[0x65E:0x66E].hex()
    o["menu_mode"] = d[0x66E]
    o["menu_slots9"] = list(d[0x66F:0x678])
    o["tail_byte"] = d[0x678]
    o["lookup_key8"] = d[0x679:0x681].hex()
    o["map_id"] = d[0x681]
    o["story_progress"] = d[0x682]
    o["event_flags"] = d[0x683]
    o["view_x"] = d[0x684]
    o["view_y"] = d[0x685]
    o["saved_view_x"] = d[0x686]
    o["saved_view_y"] = d[0x687]
    o["party_x"] = list(d[0x688:0x68C])
    o["party_y"] = list(d[0x68C:0x690])
    o["field_mode"] = d[0x690]
    o["unknown_f110"] = d[0x691]
    o["unknown_f10c"] = d[0x692]
    o["flags_5"] = list(d[0x693:0x698])
    o["flags_7"] = list(d[0x698:0x69F])
    o["event_flag_word"] = struct.unpack_from("<H", d, 0x69F)[0]
    o["timer_seconds"] = d[0x6A1]
    o["timer_minutes"] = struct.unpack_from("<H", d, 0x6A2)[0]
    o["timer_text"] = f"{o['timer_minutes']}:{o['timer_seconds']:02d}"
    o["padding"] = d[0x6A4:0x6AF].hex()
    o["end_marker"] = d[n + 3] if n + 3 < len(d) else None
    o["stored_checksum"] = struct.unpack_from("<H", d, n + 4)[0] if n + 5 < len(d) else None

    ok_len = (n == BODY_LEN)
    body = d[1:1 + n + 3] if n + 4 <= len(d) else b""
    calc = crc16_kermit(body) if body else None
    o["computed_checksum"] = calc
    o["checksum_ok"] = (calc == o["stored_checksum"]) if calc is not None else False
    o["magic_ok"] = bytes(d[3:18]) == MAGIC[:15]
    o["valid"] = bool(d[0] == 2 and ok_len and o["end_marker"] == 3
                      and o["magic_ok"] and o["checksum_ok"])
    o["unused_gap_zero"] = all(v == 0 for v in d[0x6B2:0x700])
    o["cleared_area_zero"] = all(v == 0 for v in d[0x700:0x710])
    o["unused_tail_zero"] = all(v == 0 for v in d[0x710:0x800])
    o["file"] = path
    return o


def fix(fin: str, fout: str) -> None:
    d = bytearray(open(fin, "rb").read())
    if len(d) < 2048:
        d += bytes(2048 - len(d))
    n = d[1] | (d[2] << 8)
    d[0] = 2
    d[n + 3] = 3
    c = crc16_kermit(bytes(d[1:1 + n + 3]))
    d[n + 4] = c & 0xFF
    d[n + 5] = (c >> 8) & 0xFF
    open(fout, "wb").write(bytes(d))
    print(f"wrote {fout}: checksum=0x{c:04x} over 0x001-0x{n + 3:03x}")


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        fix(argv[2], argv[3])
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files:
        sys.exit(__doc__.strip().splitlines()[2:5])
    for f in files:
        print(json.dumps(parse(f), indent=2, ensure_ascii=False))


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
