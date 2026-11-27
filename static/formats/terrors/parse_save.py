#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Terrors, from the JidouGhost-TL ghidra-wonderswan
# research wiki.
"""Terrors save parser: decode cart SRAM (32 KiB) or internal EEPROM (128 B) to JSON.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>   # recompute all checksums
Stdlib only, Python 3.11+.
"""
import json
import struct
import sys
from signal import SIG_DFL, SIGPIPE, signal

signal(SIGPIPE, SIG_DFL)

COPY_SIZE = 0x14DE
NUM_COPIES = 6
NUM_BOOKS = 3
NUM_CHAPTERS = 6
BOOK_SIZE = 0x6F2
PAGE_SIZE = 0x126
MAGIC = 0x0114
SRAM_SIZE = 0x8000
IEEP_SIZE = 128

CNT = [6, 14, 8, 16, 16, 16, 64]
OFF = [0, 0x0E, 0x2C, 0x3E, 0x60, 0x82, 0xA4]


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def s16(d, o, n):
    return sum(u16(d, o + 2 * i) for i in range(n)) & 0xFFFF


def bits_set(data):
    return [i for i in range(len(data) * 8) if (data[i // 8] >> (i % 8)) & 1]


def decode_page(d, P):
    times_started = u16(d, P + 0x00)
    times_finished = u16(d, P + 0x02)
    in_progress = u16(d, P + 0x04)
    story_mode_a = u16(d, P + 0x06)
    story_mode_b = u16(d, P + 0x08)
    story_mode_c = u16(d, P + 0x0A)
    block1_sum = u16(d, P + 0x0C)
    scene_display = [u16(d, P + 0x0E + 2 * i) for i in range(12)]
    scene_number = u16(d, P + 0x26)
    story_position = u16(d, P + 0x28)
    block2_sum = u16(d, P + 0x2A)
    run_values = [u16(d, P + 0x2C + 2 * i) for i in range(8)]
    block3_sum = u16(d, P + 0x3C)
    story_flags = bytes(d[P + 0x3E:P + 0x3E + 32])
    block4_sum = u16(d, P + 0x5E)
    seen_flags = bytes(d[P + 0x60:P + 0x60 + 32])
    block5_sum = u16(d, P + 0x80)
    run_flags = bytes(d[P + 0x82:P + 0x82 + 32])
    block6_sum = u16(d, P + 0xA2)
    scene_table = bytes(d[P + 0xA4:P + 0xA4 + 128])
    block7_sum = u16(d, P + 0x124)
    sums = [block1_sum, block2_sum, block3_sum, block4_sum, block5_sum, block6_sum, block7_sum]
    chk = []
    for i in range(7):
        expect = s16(d, P + OFF[i], CNT[i])
        chk.append(sums[i] == expect)
    return {
        "times_started": times_started,
        "times_finished": times_finished,
        "in_progress": in_progress,
        "story_mode_a": story_mode_a,
        "story_mode_b": story_mode_b,
        "story_mode_c": story_mode_c,
        "block1_sum": block1_sum,
        "block1_checksum_ok": chk[0],
        "scene_display": scene_display,
        "scene_number": scene_number,
        "story_position": story_position,
        "block2_sum": block2_sum,
        "block2_checksum_ok": chk[1],
        "run_values": run_values,
        "block3_sum": block3_sum,
        "block3_checksum_ok": chk[2],
        "story_flags": story_flags.hex(),
        "story_flags_set": bits_set(story_flags),
        "block4_sum": block4_sum,
        "block4_checksum_ok": chk[3],
        "seen_flags": seen_flags.hex(),
        "seen_flags_set": bits_set(seen_flags),
        "block5_sum": block5_sum,
        "block5_checksum_ok": chk[4],
        "run_flags": run_flags.hex(),
        "run_flags_set": bits_set(run_flags),
        "block6_sum": block6_sum,
        "block6_checksum_ok": chk[5],
        "scene_table": scene_table.hex(),
        "block7_sum": block7_sum,
        "block7_checksum_ok": chk[6],
        "page_checksum_ok": all(chk),
        "nonzero": any(d[P:P + PAGE_SIZE]),
    }


def decode_sram(path, d):
    copies = []
    for c in range(NUM_COPIES):
        B = c * COPY_SIZE
        magic = u16(d, B)
        last_book = u16(d, B + 2)
        last_chapter = u16(d, B + 4)
        header_sum = u16(d, B + 6)
        header_ok = (s16(d, B, 3) == header_sum)
        books = []
        for k in range(NUM_BOOKS):
            S = B + 8 + k * BOOK_SIZE
            results = [u16(d, S + 2 * i) for i in range(5)]
            all_done = u16(d, S + 10)
            hdr_sum = u16(d, S + 12)
            hdr_ok = (s16(d, S, 6) == hdr_sum)
            pages = []
            for j in range(NUM_CHAPTERS):
                P = S + 0x0E + j * PAGE_SIZE
                pages.append(decode_page(d, P))
            books.append({
                "chapter_results": results,
                "all_chapters_done": all_done,
                "book_header_sum": hdr_sum,
                "book_header_checksum_ok": hdr_ok,
                "chapters": pages,
            })
        copies.append({
            "magic": magic,
            "last_book": last_book,
            "last_chapter": last_chapter,
            "header_sum": header_sum,
            "header_checksum_ok": header_ok,
            "magic_ok": (magic == MAGIC),
            "books": books,
        })
    tail = bytes(d[NUM_COPIES * COPY_SIZE:])
    # valid: any copy has magic + good header sum (loader can boot).
    valid = any(c["magic_ok"] and c["header_checksum_ok"] for c in copies)
    # best copy: first fully checksummed copy (header + all book headers + all pages).
    best = None
    for i, c in enumerate(copies):
        if not (c["header_checksum_ok"] and c["magic_ok"]):
            continue
        ok = True
        for b in c["books"]:
            if not b["book_header_checksum_ok"]:
                ok = False
                break
            for p in b["chapters"]:
                if not p["page_checksum_ok"]:
                    ok = False
                    break
            if not ok:
                break
        if ok:
            best = i
            break
    return {
        "file": path,
        "medium": "cart SRAM",
        "size": len(d),
        "valid": valid,
        "best_copy": best,
        "copies": copies,
        "tail_zero": all(b == 0 for b in tail),
        "tail_size": len(tail),
    }


def decode_ieep(path, d):
    # Game never uses internal EEPROM: identical to blank (all zero except
    # console area 0x60-0x7f which is not game data). Report as unused.
    return {
        "file": path,
        "medium": "internal EEPROM",
        "size": len(d),
        "valid": True,
        "unused": True,
        "note": "Not used by this game; identical across all saves seen.",
        "hex": bytes(d).hex(),
    }


def decode_file(path):
    d = open(path, "rb").read()
    if len(d) == SRAM_SIZE:
        return decode_sram(path, d)
    if len(d) == IEEP_SIZE:
        return decode_ieep(path, d)
    return {"file": path, "size": len(d), "valid": False,
            "error": f"unexpected size {len(d)}, want {SRAM_SIZE} (.sram) or {IEEP_SIZE} (.ieep)"}


def fix_sram(d):
    d = bytearray(d)
    for c in range(NUM_COPIES):
        B = c * COPY_SIZE
        struct.pack_into("<H", d, B + 6, s16(d, B, 3))
        for k in range(NUM_BOOKS):
            S = B + 8 + k * BOOK_SIZE
            struct.pack_into("<H", d, S + 12, s16(d, S, 6))
            for j in range(NUM_CHAPTERS):
                P = S + 0x0E + j * PAGE_SIZE
                for i in range(7):
                    struct.pack_into("<H", d, P + OFF[i] + 2 * CNT[i], s16(d, P + OFF[i], CNT[i]))
    return bytes(d)


def main(argv):
    if len(argv) >= 2 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in> <out>", file=sys.stderr)
            return 2
        d = open(argv[2], "rb").read()
        if len(d) != SRAM_SIZE:
            print(f"--fix wants {SRAM_SIZE}-byte .sram, got {len(d)}", file=sys.stderr)
            return 2
        open(argv[3], "wb").write(fix_sram(d))
        print(f"fixed checksums: {argv[2]} -> {argv[3]}")
        return 0
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return 0 if files else 2
    out = [decode_file(f) for f in files]
    print(json.dumps(out[0] if len(out) == 1 else out, indent=2, ensure_ascii=False))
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
    raise SystemExit(main(sys.argv))
