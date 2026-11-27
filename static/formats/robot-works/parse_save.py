#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Robot Works, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Robot Works save parser: decodes a raw 32 KiB cartridge SRAM image.

No checksums: integrity fields are the signature and per-slot markers.
Exit status is 0 even for invalid images; check the "valid" key.
Standard library only, Python 3.11+.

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

SIG = b"ROBOTWORKS_R01.1"
MARKER = b"SAVE2YOU"
SIZE = 0x8000

_HIRA_BASE = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよらりるれろわをん"
_HIRA_VOICED = "がぎぐげござじずぜぞだぢづでどばびぶべぼぱぴぷぺぽ"
_HIRA_SMALL = "ぁぃぅぇぉっゃゅょ"
_KATA_BASE = "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワヲン"
_KATA_VOICED = "ガギグゲゴザジズゼゾダヂヅデドバビブベボパピプペポ"
_KATA_SMALL = "ァィゥェォッャュョ"


def _build_codec():
    c = {}
    c[0x01] = "?"
    c[0x02] = "!"
    c[0x03] = "\u201c"
    c[0x04] = "\u201d"
    c[0x05] = ":"
    c[0x06] = ";"
    c[0x07] = "("
    c[0x08] = ")"
    c[0x09] = "\u300c"
    c[0x0A] = "\u300d"
    c[0x0B] = "["
    c[0x0C] = "]"
    c[0x0D] = "\u30fc"
    c[0x0E] = "\uff5e"
    for i in range(10):
        c[0x10 + i] = chr(ord("0") + i)
    for i in range(26):  # grid3 order; glyphs never seen on screen
        c[0x1A + i] = chr(ord("A") + i)
        c[0x34 + i] = chr(ord("a") + i)
    # hiragana: 0x50..0x7d in gojuuon order with gaps at 0x00 cells
    order = ([0x50 + i for i in range(5)] + [0x55 + i for i in range(5)] +
             [0x5A + i for i in range(5)] + [0x5F + i for i in range(5)] +
             [0x64 + i for i in range(5)] + [0x69 + i for i in range(5)] +
             [0x6E + i for i in range(5)] + [0x73, 0x74, 0x75] +
             [0x76 + i for i in range(5)] + [0x7B, 0x7C, 0x7D])
    assert len(order) == len(_HIRA_BASE) == 46
    for code, ch in zip(order, _HIRA_BASE):
        c[code] = ch
    for i, ch in enumerate(_HIRA_VOICED):
        c[0x7E + i] = ch
    for i, ch in enumerate("ぁぃぅぇぉ"):
        c[0x97 + i] = ch
    c[0x9C] = "っ"
    for code, ch in zip((0x9D, 0x9E, 0x9F), "ゃゅょ"):
        c[code] = ch
    # katakana: same layout shifted by 0x50
    for code in list(c.keys()):
        if 0x50 <= code <= 0x9F and code + 0x50 <= 0xEF:
            kata = (_KATA_BASE + _KATA_VOICED + _KATA_SMALL)
            hira = (_HIRA_BASE + _HIRA_VOICED + _HIRA_SMALL)
            try:
                idx = hira.index(c[code])
                c[code + 0x50] = kata[idx]
            except ValueError:
                pass
    c[0xF0] = "\u3001"
    c[0xF1] = "\u3002"
    c[0xF2] = "."
    c[0xF3] = "'"
    c[0xF4] = "\u30fb"
    c[0xF5] = ","
    return c


CODEC = _build_codec()


def decode_name(raw):
    """Decode 8 game-code bytes to Unicode; unknown codes become <XX>."""
    out = []
    for b in raw:
        if b == 0x00:
            continue  # blank
        out.append(CODEC.get(b, "<%02X>" % b))
    return "".join(out)


def parse_image(data):
    if len(data) < SIZE:
        return {"error": "short image: %d bytes" % len(data), "valid": False}
    data = bytes(data[:SIZE])
    sig_ok = data[0x7FE0:0x7FF0] == SIG
    files = []
    for n in range(15):
        off = 0x0020 + 16 * n
        name_raw = data[off:off + 8]
        marker = data[off + 8:off + 16]
        used = marker == MARKER
        prog_off = 0x0110 + 0x400 * (n + 1)
        prog = data[prog_off:prog_off + 0x400]
        pages = []
        for p in range(8):
            page = prog[p * 128:(p + 1) * 128]
            nz = [(i, v) for i, v in enumerate(page) if v != 0]
            pages.append({"nonzero_cells": [[i, v] for i, v in nz]})
        files.append({
            "file": n + 1,
            "used": used,
            "marker_ok": used,
            "name_raw": name_raw.hex(),
            "name": decode_name(name_raw) if used else "",
            "program_nonzero_bytes": sum(1 for b in prog if b != 0),
            "pages": pages,
        })
    courses = []
    for k in range(15):
        off = 0x7D20 + 8 * k
        rec = data[off:off + 8]
        marker = data[0x7DA8 + 8 * k:0x7DA8 + 8 * k + 8]
        prog_off = 0x4110 + 0x400 * k
        prog = data[prog_off:prog_off + 0x400]
        courses.append({
            "course": k + 1,
            "cleared": rec[0],
            "best_time": {"minutes": rec[1], "seconds": rec[2],
                          "hundredths": rec[3]},
            "attempted": rec[4],
            "reserved_5_7": list(rec[5:8]),
            "program_stored": marker == MARKER,
            "program_nonzero_bytes": sum(1 for b in prog if b != 0),
        })
    editor = data[0x0110:0x0510]
    return {
        "signature": data[0x7FE0:0x7FF0].decode("ascii", "replace"),
        "signature_ok": sig_ok,
        "checksum_ok": sig_ok,
        "valid": bool(sig_ok),
        "title_option": struct.unpack_from("<H", data, 0x7FD0)[0],
        "course_mode_counter": data[0x7D9F],
        "current_program_name": decode_name(data[0x0010:0x0018]),
        "current_program_name_raw": data[0x0010:0x0018].hex(),
        "name_entry": decode_name(data[0x0018:0x0020]),
        "name_entry_raw": data[0x0018:0x0020].hex(),
        "editor_nonzero_bytes": sum(1 for b in editor if b != 0),
        "files": files,
        "courses": courses,
    }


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
    paths = [a for a in argv[1:] if not a.startswith("-")]
    if not paths or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return 0 if paths else 1
    out = {}
    for p in paths:
        try:
            with open(p, "rb") as f:
                out[p] = parse_image(f.read())
        except OSError as e:
            out[p] = {"error": str(e), "valid": False}
    print(json.dumps(out if len(out) > 1 else next(iter(out.values())), indent=2,
                     ensure_ascii=False))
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
