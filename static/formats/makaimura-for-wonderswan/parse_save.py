#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Makaimura for WonderSwan, from the JidouGhost-TL
# ghidra-wonderswan research wiki.
"""Makaimura for WonderSwan - save parser.

Reads a raw 32768-byte cartridge SRAM image (and, if a sibling .ieep file
with the same basename exists, the 128-byte console internal EEPROM) and
decodes every field from save.h into pretty-printed JSON.

Usage:
  python3 parse_save.py <save file> [more files]
  python3 parse_save.py --fix <in> <out>

There is no checksum. --fix does nothing to the save data: it copies all
bytes unchanged, including invalid markers or inconsistent backup records.
Decode the file without --fix to inspect its validity. No repair is performed.

Standard library only, Python 3.11+.
"""
import json
import os
import struct
import sys

SRAM_SIZE = 32768
SIGNATURE = bytes([0x17, 0x0B, 0x15, 0x0B, 0x13, 0x17, 0x1F, 0x1C, 0x0B])

STAGE_NAMES = ["STAGE1", "STAGE2", "STAGE3A", "STAGE3B",
               "STAGE4", "STAGE5", "STAGE?", "STAGE?"]
LEVEL_NAMES = {0: "EASY", 1: "NORMAL", 2: "HARD"}


def tile_text(raw: bytes) -> str:
    """Decode tile-code bytes: 0x0B..0x24 -> 'A'..'Z' (code + 0x36).
    Stops at the first 0x00 (padding). Unknown bytes -> U+FFFD."""
    out = []
    for b in raw:
        if b == 0x00:
            break
        if 0x0B <= b <= 0x24:
            out.append(chr(b + 0x36))
        else:
            out.append("\ufffd")
    return "".join(out)


def hms(b3: bytes) -> dict:
    return {"seconds": b3[0], "minutes": b3[1], "hours": b3[2],
            "text": "%02dh%02dm%02ds" % (b3[2], b3[1], b3[0])}


def parse_sram(buf: bytes) -> dict:
    if len(buf) < SRAM_SIZE:
        raise ValueError(f"short image: {len(buf)} < {SRAM_SIZE} bytes")
    d = {}
    d["signature_raw"] = list(buf[0x00:0x09])
    d["signature_text"] = tile_text(bytes(buf[0x00:0x09]))
    sig_ok = bytes(buf[0x00:0x09]) == SIGNATURE

    d["practice_active"] = buf[0x09]
    d["practice_backup"] = {"area": struct.unpack_from("<H", buf, 0x0A)[0],
                            "map": buf[0x0C], "section": buf[0x0D]}
    d["current_map"] = buf[0x0E]
    d["current_section"] = buf[0x0F]
    d["option_level"] = {"value": buf[0x10],
                         "name": LEVEL_NAMES.get(buf[0x10], "?")}
    d["option_players"] = buf[0x11]
    d["option_buttons"] = {"value": buf[0x12], "name":
                           "jump A / shot B" if buf[0x12] == 0 else
                           "swapped" if buf[0x12] == 1 else "?"}
    d["unknown_0013"] = buf[0x13]
    d["checkpoint"] = {
        "weapon": struct.unpack_from("<H", buf, 0x14)[0],
        "area": struct.unpack_from("<H", buf, 0x16)[0],
        "score_resume_flag": buf[0x18],
        "score": struct.unpack_from("<H", buf, 0x19)[0],
        "lives": buf[0x1B],
    }
    demons = []
    for n in range(42):
        o = 0x1C + n * 7
        demons.append({"seen": buf[o], "unknown_a": buf[o + 1] | (buf[o + 2] << 8),
                       "count_shown": buf[o + 3] | (buf[o + 4] << 8),
                       "count_b": buf[o + 5] | (buf[o + 6] << 8)})
    d["demon_book"] = demons
    d["book_tail_0142"] = list(buf[0x142:0x14A])
    items = []
    for n in range(22):
        o = 0x14A + n * 3
        items.append({"seen": buf[o], "count": buf[o + 1] | (buf[o + 2] << 8)})
    d["item_book"] = items
    d["unknown_018c"] = buf[0x18C]
    d["arthur"] = {
        "times_hit": struct.unpack_from("<H", buf, 0x18D)[0],
        "deaths": struct.unpack_from("<H", buf, 0x18F)[0],
        "jumps": struct.unpack_from("<H", buf, 0x191)[0],
        "crouches": struct.unpack_from("<H", buf, 0x193)[0],
        "ladder_climbs": struct.unpack_from("<H", buf, 0x195)[0],
        "walks": struct.unpack_from("<H", buf, 0x197)[0],
        "armor_lost_count": struct.unpack_from("<H", buf, 0x199)[0],
        "underwear_time": hms(buf[0x19B:0x19E]),
        "baby_count": struct.unpack_from("<H", buf, 0x19E)[0],
        "baby_time": hms(buf[0x1A0:0x1A3]),
        "oldman_count": struct.unpack_from("<H", buf, 0x1A3)[0],
        "oldman_time": hms(buf[0x1A5:0x1A8]),
        "woman_count": struct.unpack_from("<H", buf, 0x1A8)[0],
        "woman_time": hms(buf[0x1AA:0x1AD]),
    }
    d["tips_unlocked"] = list(buf[0x1AD:0x1DF])
    d["tips_unlocked_count"] = sum(1 for b in buf[0x1AD:0x1DF] if b)
    d["play_time"] = {"seconds": buf[0x1DF], "minutes": buf[0x1E0],
                      "hours": struct.unpack_from("<H", buf, 0x1E1)[0]}
    d["new_game_count"] = struct.unpack_from("<H", buf, 0x1E3)[0]
    hs = struct.unpack_from("<H", buf, 0x1E5)[0]
    d["high_score"] = {"stored": hs, "displayed": hs * 100}
    d["continue_count"] = struct.unpack_from("<H", buf, 0x1E7)[0]
    d["stage_best_times"] = [
        {"stage": STAGE_NAMES[i], "minutes": buf[0x1E9 + i * 2],
         "seconds": buf[0x1EA + i * 2]} for i in range(8)]
    d["tip_counter_a_01F9"] = buf[0x1F9]
    d["tip_counter_b_01FA"] = buf[0x1FA]
    d["zone_counters_01FB"] = list(buf[0x1FB:0x202])
    d["hit_this_area"] = buf[0x202]
    d["true_final_reached"] = buf[0x203]
    d["unknown_0204"] = buf[0x204]
    d["no_weapon_change"] = buf[0x205]
    d["unknown_0206"] = list(buf[0x206:0x20C])
    d["game_start_counter"] = buf[0x20C]
    d["running"] = {
        "oldman_timer": hms(buf[0x20D:0x210]),
        "unknown_0210": buf[0x210],
        "baby_timer": hms(buf[0x211:0x214]),
        "unknown_0214": buf[0x214],
        "underwear_timer": hms(buf[0x215:0x218]),
        "unknown_0218": buf[0x218],
        "play_timer": {"seconds": buf[0x219], "minutes": buf[0x21A],
                       "hours": struct.unpack_from("<H", buf, 0x21B)[0]},
        "unknown_021D": list(buf[0x21D:0x220]),
    }
    d["tip_counter_c_0220"] = buf[0x220]
    d["unknown_0221"] = list(buf[0x221:0x224])
    d["tip_counters_d_0224"] = list(buf[0x224:0x22A])
    d["tips_pending_022A"] = list(buf[0x22A:0x231])
    d["owner_name_raw"] = list(buf[0x231:0x23D])
    d["owner_name"] = tile_text(bytes(buf[0x231:0x23D]))
    d["owner_profile_023D"] = list(buf[0x23D:0x243])
    d["game_clear_state"] = buf[0x243]
    d["stage_record_mask"] = buf[0x244]
    nsp = struct.unpack_from("<H", buf, 0x245)[0]
    sprites = []
    for i in range(min(nsp, 15)):
        o = 0x247 + i * 4
        sprites.append({"tile": buf[o], "attr": buf[o + 1],
                        "y": buf[o + 2], "x": buf[o + 3]})
    d["sprite_text"] = {"count": nsp, "sprites": sprites}
    d["tail_0283"] = list(buf[0x283:0x285])
    rest = buf[0x285:SRAM_SIZE]
    d["unused_nonzero_bytes"] = sum(1 for b in rest if b)

    # Validity: signature + the loader's range checks (4000:053f/0653).
    area = d["checkpoint"]["area"]
    weapon = d["checkpoint"]["weapon"]
    lives = d["checkpoint"]["lives"]
    ranges_ok = (area <= 0x111
                 and (area & 0xFF) <= 0x11 and (area >> 8) <= 1
                 and (weapon & 0xFF) <= 7 and lives <= 8)
    d["signature_ok"] = sig_ok
    d["ranges_ok"] = ranges_ok
    d["checksum_ok"] = True  # no checksum in this game; nothing to verify
    d["valid"] = bool(sig_ok and ranges_ok)
    return d


def parse_file(path: str) -> dict:
    with open(path, "rb") as f:
        buf = f.read()
    out = {"file": path, "size": len(buf)}
    # A sibling .ieep (console settings) is informational only.
    base, ext = os.path.splitext(path)
    ieep = base + ".ieep"
    if ext.lower() == ".sram" and os.path.exists(ieep):
        with open(ieep, "rb") as f:
            ib = f.read()
        out["ieep_file"] = ieep
        out["ieep_size"] = len(ib)
        out["console_owner_name"] = tile_text(bytes(ib[0x60:0x6C])) if len(ib) >= 0x6C else None
    out.update(parse_sram(buf))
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
    if len(argv) < 2 or argv[1].startswith("-"):
        print(__doc__.strip().splitlines()[-3:], file=sys.stderr)
        print("usage: parse_save.py <save.sram> [more files...] | --fix <in> <out>",
              file=sys.stderr)
        return 2
    all_ok = True
    for i, path in enumerate(argv[1:]):
        try:
            info = parse_file(path)
        except (OSError, ValueError) as e:
            print(json.dumps({"file": path, "error": str(e),
                              "valid": False}, indent=2))
            all_ok = False
            continue
        print(json.dumps(info, indent=2))
        if i < len(argv[1:]) - 1:
            print()
        all_ok = all_ok and info["valid"]
    return 0 if all_ok else 1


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
