#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Wasabi Produce: Street Dancer, from the JidouGhost-TL ghidra-wonderswan research wiki.

"""Parser for Wasabi Produce: Street Dancer cartridge SRAM.

The game keeps its whole working RAM in battery-backed cartridge SRAM
(32 KiB); only the fields decoded here persist meaningfully across
power-on (see save.h). There is no checksum: power-on validation is a
5-byte signature "UCHI!" at 0x958 (code 4000:b730); a mismatch wipes the
save area to defaults via 4000:b764.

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

SIG = b"UCHI!"
SIG_OFF = 0x958
SRAM_SIZE = 0x8000

LEVELS = {0: "EASY", 1: "NORMAL", 2: "HARD"}


def name_text(raw: bytes) -> str:
    """Game alphabet: 0x21-0x3A = A-Z, 0x3B = space (name entry 4000:870d,
    bytes drawn directly as glyph ids by 4000:1c0c)."""
    out = []
    for b in raw:
        if 0x21 <= b <= 0x3A:
            out.append(chr(ord("A") + b - 0x21))
        elif b == 0x3B:
            out.append(" ")
        else:
            out.append(f"<{b:02X}>")
    return "".join(out)


def decode_pad(mask: int) -> str:
    """Pad latch bits observed in 0922 readers (8d76: up/down, name entry
    and menus: START/A/B). Left/right order is unresolved."""
    names = []
    if mask & 0x0010:
        names.append("LEFT/RIGHT?")
    if mask & 0x0020:
        names.append("DOWN")
    if mask & 0x0040:
        names.append("RIGHT/LEFT?")
    if mask & 0x0080:
        names.append("UP")
    if mask & 0x0200:
        names.append("START")
    if mask & 0x0400:
        names.append("A")
    if mask & 0x0800:
        names.append("B")
    rest = mask & ~0x0FF0
    if rest:
        names.append(f"0x{rest:04X}")
    return "+".join(names) if names else "none"


def parse_score_entry(d: bytes, off: int) -> dict:
    score = struct.unpack_from("<H", d, off)[0]
    return {
        "score": score,
        "dancer": d[off + 2],
        "name": name_text(d[off + 3:off + 6]),
    }


def parse_slot(d: bytes, off: int) -> dict:
    used = d[off]
    return {
        "used": bool(used),
        "song": d[off + 1],
        "dancer": d[off + 2],
        "rating_pct": d[off + 3],
        "name": name_text(d[off + 4:off + 12]),
        "routine": list(d[off + 12:off + 32]),
    }


def parse_replay_inputs(d: bytes, off: int, size: int) -> tuple:
    """Run-length (frame count, buttons) u16 pairs ending with FFFF
    (packer 4000:1c7a, unpacker 4000:1cd3)."""
    pairs = []
    end = off
    o = off
    while o + 1 < off + size:
        count = struct.unpack_from("<H", d, o)[0]
        if count == 0xFFFF:
            end = o + 2
            break
        buttons = struct.unpack_from("<H", d, o + 2)[0]
        pairs.append({"frames": count, "buttons": f"{buttons:04x}",
                      "buttons_decoded": decode_pad(buttons)})
        o += 4
    else:
        end = off + size
    return pairs, end


def parse_sram(d: bytes, path: str) -> dict:
    sig_ok = bytes(d[SIG_OFF:SIG_OFF + 5]) == SIG
    # move unlock table: 4 dancers x 48
    moves = []
    for dancer in range(4):
        base = 0x95E + dancer * 0x30
        unlocked = [m + 1 for m in range(48) if d[base + m]]
        moves.append({"dancer": dancer, "unlocked": unlocked})
    # score table: 2 pages (0 story, 1 free) x 9 songs x 3 entries
    scores = []
    for page in range(2):
        for song in range(9):
            base = 0xA24 + page * 0xA2 + song * 0x12
            scores.append({
                "page": "story" if page == 0 else "free",
                "song": song,
                "entries": [parse_score_entry(d, base + e * 6)
                            for e in range(3)],
            })
    slots = [parse_slot(d, 0xB68 + n * 0x20) for n in range(3)]
    replay_valid = bool(d[0xBC9])
    pairs, inputs_end = parse_replay_inputs(d, 0xBF6, 0xE20)
    U = struct.unpack_from
    out = {
        "file": path,
        "size": len(d),
        "signature": bytes(d[SIG_OFF:SIG_OFF + 5]).decode("ascii", "replace"),
        "signature_ok": sig_ok,
        "checksum_ok": sig_ok,  # no checksum exists; signature is the check
        "valid": sig_ok and len(d) == SRAM_SIZE,
        "frame_counter": U("<H", d, 0x94E)[0],
        "songs_open": [bool(v) for v in d[0x2BA:0x2C3]],
        "moves": moves,
        "level": d[0xA1E],
        "level_name": LEVELS.get(d[0xA1E], "???"),
        "extra_mode_flag_0a20": d[0xA20],
        "scores": scores,
        "slots": slots,
        "replay": {
            "saved": replay_valid,
            "level": d[0xBCA],
            "level_name": LEVELS.get(d[0xBCA], "???"),
            "mode": d[0xBCB],
            "song": d[0xBCC],
            "play_context": d[0xBCD],
            "play_context_name": ("free-play" if d[0xBCD] == 4
                                  else f"story-course-{d[0xBCD]}"),
            "dancer": d[0xBCE],
            "course": d[0xBCF],
            "stage": d[0xBD0],
            "dance_context": d[0xBD1],
            "dance_context_name": ("story" if d[0xBD1] == 0
                                   else "free" if d[0xBD1] == 1 else "???"),
            "name": name_text(d[0xBD2:0xBE2]),
            "routine": list(d[0xBE2:0xBF6]),
            "input_pairs": pairs,
            "input_end": f"{inputs_end:04x}",
        },
        "continue": {
            "saved": bool(d[0x6BF8]),
            "stage": d[0x6BF9],
            "dancer": d[0x6BFA],
            "course": d[0x6BFB],
            "phase": d[0x6BFC],
            "song_states": list(d[0x6BFD:0x6C06]),
        },
        "dancer_course2_unlock": list(d[0x6C06:0x6C0A]),
        "reserved": {
            "095d": d[0x95D],
            "0a1f": d[0xA1F],
            "0a21": d[0xA21],
            "0a22": d[0xA22],
            "0a23": d[0xA23],
            "0bc8": d[0xBC8],
        },
    }
    return out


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
    if not paths or any(a.startswith("-") for a in argv[1:]):
        print(__doc__.strip().splitlines()[-3:])
        print("usage: python3 parse_save.py <save file> [more files] | "
              "--fix <in> <out>")
        return 1
    results = []
    for p in paths:
        with open(p, "rb") as f:
            d = f.read()
        if len(d) != SRAM_SIZE:
            print(f"{p}: warning: size {len(d)}, expected {SRAM_SIZE}",
                  file=sys.stderr)
            d = d.ljust(SRAM_SIZE, b"\0")[:SRAM_SIZE]
        results.append(parse_sram(d, p))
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
