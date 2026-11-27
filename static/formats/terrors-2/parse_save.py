#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Terrors 2, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Parser for Terrors 2 WonderSwan cartridge-EEPROM save image.

Usage:
  python3 parse_save.py <save.eeprom> [more files...]
  python3 parse_save.py --fix <in.eeprom> <out.eeprom>

Decodes the 2 KiB raw cart-EEPROM image into JSON. Layout (see save.h):
  0x000-0x17F  bookmark copy 1 (24 x 16-byte groups)
  0x180-0x2FF  bookmark copy 2 (identical backup with its own check words)
  0x300-0x7FF  unused (zero)
Each 16-byte group holds 7 data words (u16le) + 1 check word (u16le):
  check = (sum of the 7 data words) & 0xFFFF.
The save is accepted only if magic is F1 A1 12 5F (u16le 0xA1F1, 0x5F12).

Standard library only, Python 3.11+.
"""

import json
import struct
import sys

IMAGE_SIZE = 0x800
COPY_SIZE = 0x180
GROUP_SIZE = 16
GROUPS_PER_COPY = 24

MAGIC0 = 0xA1F1
MAGIC1 = 0x5F12

TEXT_SPEED_NAMES = {0: "fastest", 1: "fast", 2: "normal", 3: "slow"}


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def group_check_ok(d, off):
    """True if the 16-byte group at off satisfies check == sum(words[0:7]) & 0xFFFF."""
    words = struct.unpack_from("<8H", d, off)
    return (sum(words[:7]) & 0xFFFF) == words[7]


def group_check_value(d, off):
    words = struct.unpack_from("<8H", d, off)
    return (sum(words[:7]) & 0xFFFF, words[7])


def is_check_slot(copy_off):
    """True if byte offset (within a 0x180 copy) is part of a check word."""
    return (copy_off % GROUP_SIZE) >= 14


def history_data_bytes(d, base):
    """Scene-history data bytes (raw 0x60-0x12B minus check slots), in order."""
    out = bytearray()
    for i in range(0x60, 0x12C):
        if not is_check_slot(i):
            out.append(d[base + i])
    return bytes(out)


def sprite_data_words(d, base):
    """Sprite-area data words (raw 0x130-0x177 minus check words), in order."""
    out = []
    for i in range(0x130, 0x178, 2):
        if not is_check_slot(i):
            out.append(u16(d, base + i))
    return out


def decode_copy(d, base, index):
    """Decode one 0x180-byte bookmark copy. Returns a dict."""
    c = {}
    c["copy"] = index
    c["offset"] = base
    c["magic"] = [u16(d, base + 0x00), u16(d, base + 0x02)]
    c["magic_ok"] = c["magic"] == [MAGIC0, MAGIC1]
    c["bookmark_present"] = d[base + 0x04]
    c["chapter"] = u16(d, base + 0x05)
    c["scene"] = u16(d, base + 0x07)
    speed = d[base + 0x09]
    c["text_speed"] = speed
    c["text_speed_name"] = TEXT_SPEED_NAMES.get(speed, "reserved(%d)" % speed)
    one_hand = d[base + 0x0A]
    c["one_hand_mode"] = one_hand
    c["one_hand_mode_name"] = "on" if one_hand == 0 else ("off" if one_hand == 1 else "reserved")
    c["extra_menu_unlocked"] = d[base + 0x0B]
    c["reserved_00c"] = u16(d, base + 0x0C)
    bg = u16(d, base + 0x10)
    c["background_picture"] = None if bg == 0xFFFF else bg
    layers = []
    for i in range(3):
        pid = u16(d, base + 0x12 + i * 4)
        param = u16(d, base + 0x14 + i * 4)
        layers.append({"id": None if pid == 0xFFFF else pid, "param": param})
    c["picture_layers"] = layers
    story_vars = []
    for i in range(7):
        story_vars.append(u16(d, base + 0x20 + i * 2))
    for i in range(7):
        story_vars.append(u16(d, base + 0x30 + i * 2))
    for i in range(7):
        story_vars.append(u16(d, base + 0x40 + i * 2))
    c["story_vars"] = story_vars
    rs = u16(d, base + 0x50)
    c["resume_script"] = None if rs == 0xFFFF else rs
    c["text_delay_base"] = d[base + 0x52]
    c["bookmarked_once"] = d[base + 0x53]
    c["sprite_count"] = u16(d, base + 0x54)
    c["reserved_056"] = list(d[base + 0x56:base + 0x5E])
    hist_len = u16(d, base + 0x12C)
    c["history_length"] = hist_len
    # history_length counts raw bytes including skipped check slots; walk the
    # raw region the way the game does and keep data bytes below the position.
    hist = bytearray()
    for i in range(0x60, 0x12C):
        if i - 0x60 >= hist_len:
            break
        if not is_check_slot(i):
            hist.append(d[base + i])
    c["scene_history"] = list(hist)
    words = sprite_data_words(d, base)
    records = []
    for r in range(8):
        w = words[r * 4:(r + 1) * 4]
        records.append({"w0_picture": w[0], "w1": w[1], "w2": w[2], "w3": w[3]})
    c["sprite_records"] = records
    c["sprite_records_used"] = records[:c["sprite_count"]] if c["sprite_count"] <= 8 else records
    c["reserved_178"] = list(d[base + 0x178:base + 0x17E])
    groups_ok = [group_check_ok(d, base + g * GROUP_SIZE) for g in range(GROUPS_PER_COPY)]
    c["groups_ok"] = groups_ok
    c["groups_bad"] = [g for g, ok in enumerate(groups_ok) if not ok]
    c["checksum_ok"] = all(groups_ok)
    c["valid"] = bool(c["magic_ok"] and c["checksum_ok"])
    return c


def loader_accepts(copies):
    """Mirror the boot loader (4000:8fec): read copy 1; a bad group whose word
    address is <= 0xA8 (groups 0-20, bytes 0x000-0x14F) restarts from copy 2;
    a bad group later in copy 1, or any bad group in copy 2, fails. Then the
    magic words must match. Returns (accepted: bool, used_copy: int|None)."""
    if len(copies) < 2:
        return False, None
    g1 = copies[0]["groups_ok"]
    # Copy 1 fully good?
    if all(g1):
        return (copies[0]["magic_ok"], 0 if copies[0]["magic_ok"] else None)
    # Bad group in groups 0-20 -> fall back to copy 2.
    if any(not ok for ok in g1[:21]):
        if copies[1]["checksum_ok"] and copies[1]["magic_ok"]:
            return True, 1
        return False, None
    # Bad group only in groups 21-23: no fallback (loader quirk).
    return False, None


def decode_image(data, name):
    if len(data) < COPY_SIZE * 2:
        return {"file": name, "error": "too small (%d bytes)" % len(data),
                "valid": False, "checksum_ok": False}
    copies = [decode_copy(data, 0x000, 0), decode_copy(data, 0x180, 1)]
    accepted, used = loader_accepts(copies)
    unused = data[0x300:IMAGE_SIZE] if len(data) >= IMAGE_SIZE else b""
    return {
        "file": name,
        "size": len(data),
        "copies_identical": data[0x000:0x180] == data[0x180:0x300],
        "unused_zero": (not any(unused)) if unused else None,
        "copies": copies,
        "loader_accepts": accepted,
        "loader_copy": used,
        "bookmark_present": copies[used if used is not None else 0]["bookmark_present"] if accepted else 0,
        "checksum_ok": bool(copies[0]["checksum_ok"] or copies[1]["checksum_ok"]),
        "valid": bool(accepted),
    }


def fix_image(data):
    """Recompute every check word of both copies. Returns fixed bytes."""
    buf = bytearray(data)
    if len(buf) < COPY_SIZE * 2:
        raise ValueError("image too small (%d bytes)" % len(buf))
    for base in (0x000, 0x180):
        for g in range(GROUPS_PER_COPY):
            off = base + g * GROUP_SIZE
            words = struct.unpack_from("<7H", buf, off)
            struct.pack_into("<H", buf, off + 14, sum(words) & 0xFFFF)
    return bytes(buf)


def main(argv):
    if len(argv) >= 2 and argv[1] == "--fix":
        if len(argv) != 4:
            print("usage: parse_save.py --fix <in.eeprom> <out.eeprom>", file=sys.stderr)
            return 2
        with open(argv[2], "rb") as f:
            data = f.read()
        fixed = fix_image(data)
        with open(argv[3], "wb") as f:
            f.write(fixed)
        print("wrote %s (%d bytes, checksums recomputed)" % (argv[3], len(fixed)))
        return 0
    if len(argv) < 2 or argv[1].startswith("--"):
        print(__doc__.strip().splitlines()[0], file=sys.stderr)
        print("usage: parse_save.py <save.eeprom> [more files...] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    results = []
    for path in argv[1:]:
        try:
            with open(path, "rb") as f:
                data = f.read()
        except OSError as e:
            results.append({"file": path, "error": str(e), "valid": False,
                            "checksum_ok": False})
            continue
        results.append(decode_image(data, path))
    print(json.dumps(results if len(results) != 1 else results[0], indent=2))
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
