#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Ring Infinity, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Ring Infinity save parser.

Usage:
  python3 parse_save.py <save file> [more files]   decode raw 2 KB cart-EEPROM image(s) to JSON
  python3 parse_save.py --fix <in> <out>            rewrite the checksum words of an edited image

Layout: RAM block 0B97-0D36 stored twice (bytes 0000-019F, 01A0-033F);
bytes 0340-07FF unused. Each copy is 26 groups of 8 words; the 8th word
of each group is the 16-bit sum of the 7 words before it.
No text is stored in the save (all fields are numeric/flags), so there
is no text decoding step. Standard library only, Python 3.11+.
"""
import json
import struct
import sys

MAGIC = bytes((0xF3, 0xA1, 0x1F, 0x5F))
COPY_LEN = 0x1A0
SPEED_NAMES = ("fastest", "fast", "normal", "slow")


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def groups_ok(copy_bytes):
    """Per-group checksum results for one 0x1A0-byte copy: list of dicts."""
    out = []
    for g in range(26):
        off = g * 16
        words = struct.unpack_from("<8H", copy_bytes, off)
        expect = sum(words[:7]) & 0xFFFF
        out.append({"group": g, "offset": off, "ok": expect == words[7],
                    "stored": words[7], "computed": expect})
    return out


def fix_copy(copy_bytes):
    """Return a copy with all 26 checksum words recomputed."""
    b = bytearray(copy_bytes)
    for g in range(26):
        off = g * 16
        words = struct.unpack_from("<7H", b, off)
        struct.pack_into("<H", b, off + 14, sum(words) & 0xFFFF)
    return bytes(b)


def history_entries(copy_bytes, length):
    """Section history bytes, skipping the 13 checksum words."""
    raw = []
    for g in range(13):
        raw.extend(copy_bytes[0x80 + g * 16:0x80 + g * 16 + 14])
    raw.extend(copy_bytes[0x140:0x14C])
    return list(raw[:max(0, min(length, len(raw)))])


def layer_entries(copy_bytes, count):
    """Picture layers (8 bytes each), skipping checksum words."""
    raw = bytearray()
    for g in range(4):
        raw.extend(copy_bytes[0x150 + g * 16:0x150 + g * 16 + 14])
    raw.extend(copy_bytes[0x190:0x198])
    layers = []
    for i in range(max(0, min(count, 8))):
        w = struct.unpack_from("<4H", raw, i * 8)
        layers.append({"picture": w[0], "params": list(w[1:])})
    return layers


def used_episodes(words, base):
    return sorted(n for w, word in enumerate(words)
                  for b in range(16) if word & (1 << b)
                  for n in (base + w * 16 + b,))[:128]


def decode_copy(copy_bytes, base):
    g = groups_ok(copy_bytes)
    magic = bytes(copy_bytes[0:4])
    speed = copy_bytes[0x0A]
    one_hand = copy_bytes[0x0B]
    used_a = [u16(copy_bytes, 0x52 + 2 * i) for i in range(6)]
    used_b = [u16(copy_bytes, 0x60 + 2 * i) for i in range(2)]
    ep = list(copy_bytes[0x64:0x6E]) + list(copy_bytes[0x70:0x77])
    hist_len = u16(copy_bytes, 0x14C)
    layer_count = u16(copy_bytes, 0x7B)
    return {
        "base_offset": base,
        "magic_ok": magic == MAGIC,
        "magic": magic.hex(),
        "checksum_ok": all(x["ok"] for x in g),
        "groups": g,
        "bookmark": copy_bytes[0x04],
        "continue_offered": copy_bytes[0x04] == 1,
        "story_progress": copy_bytes[0x05],
        "scene": u16(copy_bytes, 0x06),
        "section": u16(copy_bytes, 0x08),
        "text_speed": speed,
        "text_speed_name": SPEED_NAMES[speed] if speed < 4 else "invalid",
        "one_hand_mode": one_hand,
        "one_hand_on": one_hand == 0,
        "extra_menu_b": copy_bytes[0x0C],
        "extra_index": copy_bytes[0x0D],
        "snapshot": {
            "overlay_pic": u16(copy_bytes, 0x10),
            "bg_pic": u16(copy_bytes, 0x12),
            "bg_param": u16(copy_bytes, 0x14),
            "char1_pic": u16(copy_bytes, 0x16),
            "char1_param": u16(copy_bytes, 0x18),
            "char2_pic": u16(copy_bytes, 0x1A),
            "char2_param": u16(copy_bytes, 0x1C),
            "effect": u16(copy_bytes, 0x4C),
            "layer_count": layer_count,
            "layers": layer_entries(copy_bytes, layer_count),
        },
        "story_vars_0_6": [u16(copy_bytes, 0x20 + 2 * i) for i in range(7)],
        "story_vars_7_13": [u16(copy_bytes, 0x30 + 2 * i) for i in range(7)],
        "story_var_14": u16(copy_bytes, 0x40),
        "extra_gate_a": copy_bytes[0x42],
        "extra_gate_b": copy_bytes[0x43],
        "endings_total": u16(copy_bytes, 0x44),
        "endings_g1_0_6": u16(copy_bytes, 0x46),
        "endings_g2_7_11": u16(copy_bytes, 0x48),
        "endings_g3_12_14": u16(copy_bytes, 0x4A),
        "text_pace": copy_bytes[0x50],
        "save_present": copy_bytes[0x51],
        "used_episodes_a": used_a,
        "used_episodes_a_ids": used_episodes(used_a, 0x00),
        "used_episodes_b": used_b,
        "used_episodes_b_ids": used_episodes(used_b, 0x60),
        "episode_list": ep,
        "extra_seen": [u16(copy_bytes, 0x77), u16(copy_bytes, 0x79)],
        "next_extra": copy_bytes[0x7D],
        "history_len": hist_len,
        "history": history_entries(copy_bytes, hist_len),
        "padding_198": bytes(copy_bytes[0x198:0x19E]).hex(),
    }


def decode_image(data):
    if len(data) != 2048:
        raise ValueError(f"expected 2048-byte raw EEPROM image, got {len(data)}")
    c1 = decode_copy(data[0x000:0x1A0], 0x000)
    c2 = decode_copy(data[0x1A0:0x340], 0x1A0)
    tail = data[0x340:0x800]
    copies_match = data[0x000:0x1A0] == data[0x1A0:0x340]
    valid = c1["magic_ok"] and c1["checksum_ok"]
    return {
        "copy1": c1,
        "copy2": c2,
        "copies_match": copies_match,
        "checksum_ok": c1["checksum_ok"] and c2["checksum_ok"],
        "valid": valid,
        "unused_tail_nonzero": sum(1 for b in tail if b),
    }


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        data = open(argv[2], "rb").read()
        if len(data) != 2048:
            raise SystemExit("error: input must be a 2048-byte raw image")
        out = (fix_copy(data[0x000:0x1A0]) + fix_copy(data[0x1A0:0x340])
               + data[0x340:0x800])
        open(argv[3], "wb").write(out)
        print(f"wrote {argv[3]}")
        return
    if len(argv) < 2 or argv[1].startswith("-"):
        raise SystemExit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    results = {}
    for path in argv[1:]:
        try:
            results[path] = decode_image(open(path, "rb").read())
        except (OSError, ValueError) as e:
            results[path] = {"error": str(e)}
    print(json.dumps(results if len(results) > 1 else results[argv[1]], indent=2))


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
