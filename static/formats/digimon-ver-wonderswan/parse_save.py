#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Digimon Ver. WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode Digimon Ver. WonderSwan cartridge SRAM saves.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw 32 KiB SRAM to JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksum(s), copy file

Only the standard library is used. Python 3.11+.
"""
import json
import struct
import sys

COPY_A = 0x7000
COPY_B = 0x7365
COPY_LEN = 0x361
DATA_LEN = 0x35B
GLOBALS_LEN = 0x143
PETS_LEN = 0x218


def crc_kermit(data: bytes) -> int:
    """CRC-16/KERMIT: reflected poly 0x8408, init 0, xorout 0."""
    crc = 0
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0x8408 if crc & 1 else crc >> 1
    return crc & 0xFFFF


def swap16(v: int) -> int:
    return ((v & 0xFF) << 8) | ((v >> 8) & 0xFF)


def decode_name(raw: bytes) -> str:
    """Game charset: 0x0c-0x25 = A-Z, 0x26-0x3f = a-z; NUL padded."""
    out = []
    for b in raw:
        if b == 0:
            break
        if 0x0C <= b <= 0x25:
            out.append(chr(ord('A') + b - 0x0C))
        elif 0x26 <= b <= 0x3F:
            out.append(chr(ord('a') + b - 0x26))
        else:
            out.append(f'<{b:02x}>')
    return ''.join(out)


def decode_pet(slot: bytes) -> dict:
    u16 = lambda o: struct.unpack_from('<H', slot, o)[0]
    return {
        'status': u16(0x00),
        'counters': [u16(o) for o in (0x02, 0x04, 0x06, 0x08)],
        'level': u16(0x0A),
        'unk_0c': slot[0x0C],
        'species': slot[0x0D],
        'name_raw': slot[0x0E:0x16].hex(),
        'name': decode_name(slot[0x0E:0x16]),
        'name_end': slot[0x16],
        'age_days': slot[0x17],
        'species_val_02': slot[0x18],
        'hunger': slot[0x19],
        'strength': slot[0x1A],
        'weight': slot[0x1B],
        'birth_hour': slot[0x1C],
        'birth_min': slot[0x1D],
        'unk_1e': list(slot[0x1E:0x21]),
        'species_val_18': slot[0x21],
        'meter_interval': slot[0x22],
        'hunger_countdown': slot[0x23],
        'strength_countdown': slot[0x24],
        'droppings': slot[0x25],
        'droppings_timer': slot[0x26],
        'unk_27': slot[0x27],
        'quarter_counter': slot[0x28],
        'care_mistakes': slot[0x29],
        'unk_2a': list(slot[0x2A:0x2C]),
        'evo_min': slot[0x2C],
        'evo_hours': u16(0x2D),
        'call_timer1': slot[0x2F],
        'call_timer2': slot[0x30],
        'unk_31': slot[0x31],
        'sick_time': u16(0x32),
        'sleep_time': u16(0x34),
        'injury_time': u16(0x36),
        'species_val_1e': slot[0x38],
        'evo_history': list(slot[0x39:0x3F]),
        'stage': slot[0x3F],
        'unk_40': u16(0x40),
        'unk_42': slot[0x42],
    }


def decode_globals(g: bytes) -> dict:
    return {
        'clock_subsec': g[0x00],
        'clock_sec': g[0x01],
        'clock_min': g[0x02],
        'clock_hour': g[0x03],
        'clock': f'{g[0x03]:02d}:{g[0x02]:02d}:{g[0x01]:02d}.{g[0x00]:02d}',
        'clock_speed': g[0x04],
        'link_counters': list(struct.unpack_from('<4H', g, 0x05)),
        'hours_played': struct.unpack_from('<I', g, 0x0D)[0],
        'unk_11': g[0x11],
        'progress_flags': g[0x12],
        'list_a': list(g[0x13:0x18]),
        'list_b': list(g[0x18:0x1D]),
        'money': struct.unpack_from('<H', g, 0x1D)[0],
        'items': list(g[0x1F:0x3D]),
        'unk_3d': g[0x3D],
        'table_c': [list(g[0x3E + i * 25:0x3E + (i + 1) * 25]) for i in range(10)],
        'table_d': list(g[0x137:0x142]),
    }


def decode_copy(buf: bytes, base: int, label: str) -> dict:
    blk = buf[base:base + COPY_LEN]
    res = {'label': label, 'offset': f'0x{base:04x}', 'present': blk != bytes(COPY_LEN)}
    if not res['present']:
        res.update({'checksum_ok': False, 'valid': False})
        return res
    start, ln = blk[0], struct.unpack_from('<H', blk, 1)[0]
    end = blk[0x35E]
    stored = (blk[0x35F] << 8) | blk[0x360]
    calc = swap16(crc_kermit(blk[1:-2]))
    res['start'] = start
    res['length'] = ln
    res['end'] = end
    res['stored_crc'] = f'{stored:04x}'
    res['computed_crc'] = f'{calc:04x}'
    res['checksum_ok'] = (stored == calc)
    res['valid'] = bool(start == 0x02 and ln == DATA_LEN and end == 0x03 and res['checksum_ok'])
    data = blk[3:3 + DATA_LEN]
    res['globals'] = decode_globals(data[:GLOBALS_LEN])
    res['pets'] = [decode_pet(data[GLOBALS_LEN + i * 0x43:GLOBALS_LEN + (i + 1) * 0x43])
                   for i in range(8)]
    return res


def decode_file(path: str) -> dict:
    buf = open(path, 'rb').read()
    if len(buf) < 0x8000:
        return {'file': path, 'error': f'size {len(buf)} < 32768', 'valid': False}
    copies = [decode_copy(buf, COPY_A, 'A'), decode_copy(buf, COPY_B, 'B')]
    return {'file': path, 'copies': copies,
            'valid': any(c['valid'] for c in copies)}


def fix_file(src: str, dst: str) -> dict:
    buf = bytearray(open(src, 'rb').read())
    fixed = []
    for base in (COPY_A, COPY_B):
        blk = buf[base:base + COPY_LEN]
        if blk == bytes(COPY_LEN):
            continue
        blk[1:-2]  # length+data+end range
        calc = swap16(crc_kermit(bytes(blk[1:-2])))
        buf[base + COPY_LEN - 2] = (calc >> 8) & 0xFF
        buf[base + COPY_LEN - 1] = calc & 0xFF
        fixed.append(f'0x{base:04x}')
    open(dst, 'wb').write(bytes(buf))
    return {'in': src, 'out': dst, 'fixed': fixed}


def main(argv):
    if len(argv) == 4 and argv[1] == '--fix':
        print(json.dumps(fix_file(argv[2], argv[3]), indent=2))
        return 0
    paths = [a for a in argv[1:] if not a.startswith('-')]
    if not paths or any(a.startswith('-') for a in argv[1:]):
        sys.stderr.write(__doc__)
        return 2
    out = [decode_file(p) for p in paths]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2))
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


if __name__ == '__main__':
    sys.exit(main(sys.argv))
