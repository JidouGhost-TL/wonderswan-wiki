#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Dokodemo Hamster, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Parser for Dokodemo Hamster cartridge SRAM saves.

Layout (32 KiB SRAM image, one slot):
  0x000-0x31F  word table: 80 x 10-byte records (count at 0x325)
  0x320-0x324  save-present marker 2F 40 19 1F F7 (only integrity check)
  0x325        word count
  0x326-0x394  copy of RAM 0100-016E (hamster, clock, names, tricks, bitmask)
  0x395-0x400  copy of RAM 0299-0304 (mailbox, counters, queue slots 0-6)
  0x401-0x402  never written (loader over-reads 2 bytes into queue slot 7)
  0x403+       unused (zero)

Standard library only. Python 3.11+.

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

MARKER = bytes([0x2F, 0x40, 0x19, 0x1F, 0xF7])
SRAM_SIZE = 0x8000
TICKS_PER_DAY = 0x5A00  # 16 ticks per game minute


def decode_text(raw: bytes) -> dict:
    """Decode game kana bytes. Hiragana page confirmed (0x01-0x50 Unicode
    order U+3041+, 0x51=NN, 0x52=WO); 0xFE ends/pads; rest escaped."""
    chars = []
    for b in raw:
        if b == 0xFE:
            break
        elif 0x01 <= b <= 0x50:
            chars.append(chr(0x3040 + b))
        elif b == 0x51:
            chars.append("\u3093")  # NN (game order, not Unicode order)
        elif b == 0x52:
            chars.append("\u3092")  # WO
        else:
            chars.append("<%02X>" % b)
    return {"text": "".join(chars), "raw": raw.hex(" ")}


def bcd_hour(b: int):
    """Mail-arrival hour stored as BCD (from clock via 8000:0567)."""
    hi, lo = (b >> 4) & 15, b & 15
    if hi > 9 or lo > 9:
        return None
    return hi * 10 + lo


def parse_sram(data: bytes, name: str = "") -> dict:
    if len(data) < 0x403:
        raise ValueError(f"{name}: too small ({len(data)} bytes), need >= 0x403")
    out: dict = {"file": name, "size": len(data)}

    marker = data[0x320:0x325]
    marker_ok = bytes(marker) == MARKER
    out["save_marker"] = {"raw": bytes(marker).hex(" "), "ok": marker_ok}
    # No checksum exists; the marker is the only protection, so it doubles
    # as the integrity verdict.
    out["protection"] = "marker-only (5-byte magic, no checksum)"
    out["checksum_ok"] = marker_ok
    out["valid"] = marker_ok

    count = data[0x325]
    out["word_count"] = count
    words = []
    for n in range(min(count, 80)):
        rec = data[10 * n:10 * n + 10]
        meaning = struct.unpack_from("<H", rec, 6)[0]
        words.append({
            "index": n,
            "word": decode_text(rec[:6]),
            "meaning": f"0x{meaning:04x}",
            "meaning_group": meaning >> 10,
            "meaning_number": meaning & 0x3FF,
            "pad_zero": rec[8] == 0 and rec[9] == 0,
        })
    out["words"] = words

    a = data[0x326:0x395]  # RAM 0100-016E image
    ticks = struct.unpack_from("<H", a, 0x17)[0]
    mins = ticks // 16
    out["block_a"] = {
        "unknown_0100": a[0x00],
        "fullness": a[0x01],
        "happiness": a[0x02],
        "unknown_0103": a[0x03],
        "timers_0104_0105": [a[0x04], a[0x05]],
        "unknown_0106_0109": list(a[0x06:0x0A]),
        "room_dirt": a[0x0A],
        "room_picture": min(a[0x0A] // 26, 4),
        "tendencies": list(a[0x0B:0x0F]),
        "flags_010f": {
            "raw": a[0x0F],
            "top_tendency": a[0x0F] & 0x07,  # 1-based index, 0 = none yet
            "illness_bits": (a[0x0F] >> 6) & 0x03,
        },
        "unknown_0110_0114": list(a[0x10:0x15]),
        "list_count_0115": struct.unpack_from("<H", a, 0x15)[0],
        "clock": {
            "ticks": ticks,
            "hh": (mins // 60) % 24,
            "mm": mins % 60,
            "str": "%02d:%02d" % ((mins // 60) % 24, mins % 60),
        },
        "day": a[0x19],
        "stress": a[0x1A],
        "event_timer": struct.unpack_from("<H", a, 0x1B)[0],
        "name_2": decode_text(a[0x1D:0x23]),
        "hamster_name": decode_text(a[0x23:0x29]),
        "tricks_learned": list(a[0x29:0x3D]),
        "trick_count": sum(1 for b in a[0x29:0x3D] if b >= 1),
        "trick_progress": list(a[0x3D:0x51]),
    }
    # RAM 0151-0161: seen-bits for letter ids 0x296-0x31B (set by 8000:09B0).
    seen = []
    for i in range(17):
        byte = a[0x51 + i]
        for bit in range(8):
            if byte & (0x80 >> bit):
                seen.append(0x296 + i * 8 + bit)
    out["block_a"]["seen_letter_ids"] = [f"0x{v:03x}" for v in seen
                                         if v <= 0x31B]
    out["block_a"]["seen_bitmask_raw"] = bytes(a[0x51:0x62]).hex(" ")
    out["block_a"]["transient_0162_016e"] = list(a[0x62:0x6F])

    b = data[0x395:0x403]  # RAM 0299-0304 image (+2 overrun bytes)
    mbox_count = data[0x3F1]
    pending = data[0x3F2]
    mailbox = []
    for n in range(6):
        rec = b[15 * n:15 * n + 15]
        lid = struct.unpack_from("<H", rec, 0)[0]
        mailbox.append({
            "slot": n,
            "valid": n < mbox_count,
            "letter_id": f"0x{lid:03x}",
            "name": decode_text(rec[2:8]),
            "pad_zero": all(x == 0 for x in rec[8:14]),
            "arrival_hour_bcd": f"0x{rec[14]:02x}",
            "arrival_hour": bcd_hour(rec[14]),
        })
    queue = []
    for n in range(7):
        qid = struct.unpack_from("<H", b, 0x5E + 2 * n)[0]
        queue.append({"slot": n, "valid": n < pending,
                      "letter_id": f"0x{qid:03x}"})
    out["block_b"] = {
        "mailbox": mailbox,
        "mail_total": struct.unpack_from("<H", b, 0x5A)[0],
        "mailbox_count": mbox_count,
        "mail_pending": pending,
        "mail_queue": queue,
        "load_overrun_0401": list(data[0x401:0x403]),
    }
    out["unused_zero_ok"] = all(x == 0 for x in data[0x403:])
    return out




def main(argv: list) -> int:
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
    if len(argv) < 2 or argv[1].startswith("--"):
        print(__doc__.strip().splitlines()[2:5], file=sys.stderr)
        print("usage: parse_save.py <save.sram> [more.sram ...] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    results = []
    for path in argv[1:]:
        with open(path, "rb") as f:
            data = f.read()
        try:
            results.append(parse_sram(data, path))
        except ValueError as e:
            results.append({"file": path, "error": str(e)})
    print(json.dumps(results[0] if len(results) == 1 else results,
                     indent=2, ensure_ascii=False))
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
