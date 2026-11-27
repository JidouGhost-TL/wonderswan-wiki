#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Kidou Senshi Gundam Vol. 2: Jaburo, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Kidou Senshi Gundam Vol.2 (Jaburo) raw SRAM image to JSON.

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

SRAM_SIZE = 0x8000
SIG = b"Gundam2_0716_00"
REC_LEN = 0xCF
NFLAGS = 185
RECORDS = (("main", 0x30), ("backup", 0xFF), ("second", 0x1CE))


def range_checks(rec):
    """Mirror of load_record_and_check (faad:021c). Returns (ok, detail)."""
    ep, fur = rec["episode"], rec["furthest"]
    c = {
        "episode_13_30": 13 <= ep <= 30,
        "furthest_12_or_16_31": fur == 12 or (16 <= fur <= 31),
        "total_a_le_9999": rec["score_a_tot"] <= 9999,
        "total_b_le_9999": rec["score_b_tot"] <= 9999,
        "total_c_le_9999": rec["score_c_tot"] <= 9999,
        # Loader compares trust against 100 but jumps to the very next
        # instruction either way: the check always passes.
        "trust_noop": True,
    }
    return all(c.values()), c


def parse_record(d, off):
    r = d[off:off + REC_LEN]
    u16 = lambda o: struct.unpack("<H", r[o:o + 2])[0]
    rec = {
        "offset": off,
        "in_use": r[0x00],
        "episode": r[0x01],
        "furthest": r[0x02],
        "last_result": r[0x03],
        "vol1_bonus": r[0x04],
        "menu_sel": r[0x05],
        "game_cleared": r[0x06],
        "clear_exported": r[0x07],
        "score_a_ep": u16(0x08),
        "score_a_tot": u16(0x0A),
        "score_b_ep": u16(0x0C),
        "score_b_tot": u16(0x0E),
        "score_c_ep": u16(0x10),
        "score_c_tot": u16(0x12),
        "crew_trust": u16(0x14),
        "story_flags": list(r[0x16:0x16 + NFLAGS]),
    }
    rec["story_flags_set"] = [i for i, v in enumerate(rec["story_flags"]) if v]
    ok, detail = range_checks(rec)
    # No stored checksum on this title: checksum_ok reports the range checks,
    # which are the loader's actual integrity test.
    rec["checksum_ok"] = ok
    rec["checks"] = detail
    return rec


def parse_sram(path, d):
    sig = bytes(d[0x20:0x20 + 16])
    sig_ok = sig[:15] == SIG and sig[15] == 0
    out = {
        "file": path,
        "medium": "cartridge SRAM",
        "size": len(d),
        "signature": sig.split(b"\0")[0].decode("ascii", "replace"),
        "signature_ok": sig_ok,
        "unused_prefix_zero": set(d[0:0x20]) == {0},
        "unused_suffix_zero": set(d[0x29D:0x2AD]) == {0},
    }
    recs = {}
    for name, off in RECORDS:
        recs[name] = parse_record(d, off)
    out["records"] = recs
    out["backup_matches_main"] = (
        bytes(d[0x30:0x30 + REC_LEN]) == bytes(d[0xFF:0xFF + REC_LEN]))
    out["second_empty"] = set(d[0x1CE:0x1CE + REC_LEN]) == {0}
    main = recs["main"]
    out["valid"] = bool(sig_ok and main["in_use"] == 1 and main["checksum_ok"])
    out["repairable_from_backup"] = bool(
        sig_ok and not main["checksum_ok"] and recs["backup"]["checksum_ok"])
    return out


def parse_file(path):
    d = open(path, "rb").read()
    if len(d) == SRAM_SIZE:
        return parse_sram(path, d)
    if len(d) == 2048:  # internal EEPROM image
        return {
            "file": path,
            "medium": "internal EEPROM",
            "size": len(d),
            "note": ("this title keeps no save data in the internal EEPROM; "
                     "the 8-byte cross-volume record lives in console shared "
                     "memory (key 0x8000) and is only written at game clear"),
            "valid": False,
        }
    return {"file": path, "size": len(d),
            "error": "expected 32768-byte SRAM or 2048-byte EEPROM image",
            "valid": False}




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
    if not files or any(a.startswith("-") for a in argv[1:]):
        sys.exit("usage: parse_save.py <save file> [more files] | "
                 "--fix <in> <out>")
    res = [parse_file(f) for f in files]
    print(json.dumps(res[0] if len(res) == 1 else res, indent=2))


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
