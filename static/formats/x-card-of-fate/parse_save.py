#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of X - Card of Fate, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""X - Card of Fate save parser.

Save medium: cartridge EEPROM, 2048 bytes (0x400 words), single slot = whole chip.
Save image is a byte copy of RAM 2000-27ff. No checksum: validity = signature
"C of F X" at 0x7f6 plus word 0x55AA at 0x7fe (checked by 5000:8c84/5000:1e9c).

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

SIG = b"C of F X"
VALID_MARKER = 0x55AA

SCENES = {0: "boot", 1: "title", 2: "character select", 3: "story intro",
          4: "map/battle", 5: "?", 7: "?", 9: "load", 10: "save", 11: "?"}

# Ward order: 0-11 East Tokyo, 12-22 West Tokyo (map list + screenshots).
WARDS = ["Edogawa", "Katsushika", "Adachi", "Arakawa", "Sumida", "Koto",
         "Chuo", "Taito", "Kita", "Bunkyo", "Chiyoda", "Minato",
         "Itabashi"] + [f"West-{i}" for i in range(13, 23)]


def decode_slot(w):
    """Decode one 16-bit card slot word."""
    if w == 0 or not (w & 0x8000):
        return {"raw": w, "used": False}
    return {"raw": w, "used": True, "card": w & 0xFF,
            "kind": (w >> 12) & 0x7, "level": (w >> 8) & 0xF,
            "profile": ((w >> 8) & 0xF) == 7}


def parse(data):
    if len(data) < 2048:
        return {"valid": False, "checksum_ok": "N/A",
                "error": f"short image: {len(data)} bytes, need 2048"}
    d = bytes(data[:2048])
    sig_ok = d[0x7F6:0x7FE] == SIG
    mark = struct.unpack_from("<H", d, 0x7FE)[0]
    mark_ok = mark == VALID_MARKER
    valid = bool(sig_ok and mark_ok)

    scene, ret = d[0], d[1]
    wards_raw = list(d[0x06:0x1D])
    decks = []
    for n in range(14):
        base = 0x4C + n * 0x8C
        slots = [struct.unpack_from("<H", d, base + i * 2)[0] for i in range(70)]
        dec = [decode_slot(w) for w in slots]
        used = [s for s in dec if s["used"]]
        decks.append({"character": n, "count": len(used),
                      "distinct_cards": len({s["card"] for s in used}),
                      "slots": dec})
    flagbits = int.from_bytes(d[0x2C:0x4C], "little")
    flag_cards = [n for n in range(256) if flagbits >> n & 1]
    ch = d[0x1D]
    # cross-check: flags must equal distinct card numbers of current deck
    deck_cards = ({s["card"] for s in decks[ch]["slots"] if s["used"]}
                  if ch < 14 else set())
    return {
        "valid": valid,
        "checksum_ok": "N/A",
        "signature_ok": bool(sig_ok),
        "signature": d[0x7F6:0x7FE].decode("ascii", "replace"),
        "valid_marker_ok": bool(mark_ok),
        "valid_marker": f"{mark:#06x}",
        "scene": scene, "scene_name": SCENES.get(scene, "?"),
        "return_scene": ret, "return_scene_name": SCENES.get(ret, "?"),
        "map_page": d[2], "map_page_name": "West Tokyo" if d[2] else "East Tokyo",
        "ward_list_row": d[3],
        "round_finished": d[4] == 0xFF,
        "selected_ward": d[5],
        "selected_ward_name": WARDS[d[5]] if d[5] < 23 else
        ("none (round finished)" if d[5] == 0xFF else "?"),
        "ward_occupants": [
            {"ward": i, "name": WARDS[i], "raw": v,
             "state": "finished" if v == 0xFF else
             ("character %d" % v if v < 14 else "generic opponent %d" % v)}
            for i, v in enumerate(wards_raw)],
        "player_character": ch,
        "life_max": struct.unpack_from("<H", d, 0x1E)[0],
        "life_current": struct.unpack_from("<H", d, 0x20)[0],
        "characters_completed": [n for n in range(14)
                                 if (struct.unpack_from("<H", d, 0x22)[0] >> n) & 1],
        "reserved_0024": d[0x24:0x2A].hex(),
        "events_seen": [n for n in range(16)
                        if (struct.unpack_from("<H", d, 0x2A)[0] >> n) & 1],
        "card_flags": flag_cards,
        "card_flags_match_deck": set(flag_cards) == deck_cards,
        "unused_07f4": d[0x7F4:0x7F6].hex(),
        "decks": decks,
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
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files:
        sys.stderr.write(__doc__ + "\n")
        return 2
    for f in files:
        try:
            res = parse(open(f, "rb").read())
        except OSError as e:
            res = {"file": f, "valid": False, "checksum_ok": "N/A",
                   "error": str(e)}
        res = {"file": f, **res}
        print(json.dumps(res, indent=2))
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
