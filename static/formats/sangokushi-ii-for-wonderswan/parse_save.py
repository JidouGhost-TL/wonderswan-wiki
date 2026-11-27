#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Sangokushi II for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
"""Decode a Sangokushi II (WonderSwan, Japan) cartridge-SRAM image (32 KiB).

Usage:
  python3 parse_save.py <save file> [more files]   decode to pretty JSON
  python3 parse_save.py --fix <in> <out>            rewrite checksums, save copy

Layout (see save.h): live state at 0x0478 (0x1BCA bytes); 3 slots of 0x1BD2
at 0x2710/0x42E2/0x5EB4, each an 8-byte header plus a copy of the live state.
Checksum: sum16 of the 0x1BCA data bytes, stored at header+6; a slot counts
as used only when its last 4 data bytes are b'KOEI'.

`"valid"` is true when at least one slot is used and every used slot's
checksum matches. The save holds no text (person numbers index ROM tables),
so names are reported as numbers. Stdlib only, Python 3.11+.
"""
import json
import struct
import sys

LIVE_BASE, LIVE_LEN = 0x0478, 0x1BCA
SLOT_BASES = (0x2710, 0x42E2, 0x5EB4)
SLOT_LEN = 0x1BD2
N_OFFICERS, OFF_LEN, OFF_BASE = 215, 0x17, 0x00AA
N_RULERS, RUL_LEN, RUL_BASE = 16, 0x28, 0x13FC
N_PROV, PROV_LEN, PROV_BASE = 41, 0x21, 0x167C


def far_of(data, o):
    off, seg = struct.unpack_from("<HH", data, o)
    lin = (seg << 4) + off
    return {"off": off, "seg": seg, "linear": lin,
            "sram": lin - 0x10000 if lin >= 0x10000 else None}


def point_target(fp):
    """Resolve a pointer to an officer/ruler/province index where aligned."""
    if fp["off"] == 0 and fp["seg"] == 0:
        return None
    s = fp["sram"]
    if s is None:
        return None
    g = s - LIVE_BASE
    for base, ln, n, kind in ((OFF_BASE, OFF_LEN, N_OFFICERS, "officer"),
                              (RUL_BASE, RUL_LEN, N_RULERS, "ruler"),
                              (PROV_BASE, PROV_LEN, N_PROV, "province")):
        if base <= g < base + ln * n and (g - base) % ln == 0:
            return {"kind": kind, "index": (g - base) // ln}
    return None


def far(data, o):
    fp = far_of(data, o)
    fp["target"] = point_target(fp)
    return fp


def decode_globals(d):
    g = {}
    g["unk_0478"] = list(d[0x00:0x04])
    g["year"] = struct.unpack_from("<H", d, 0x04)[0]
    g["month_index"] = d[0x06]          # 0-11
    g["month"] = d[0x06] + 1            # as shown
    g["unk_047f"] = d[0x07]
    g["ruler_count"] = d[0x08]
    g["unk_0481"] = d[0x09]
    g["ruler_param"] = list(d[0x0A:0x1A])
    g["officer_ptr_0492"] = far(d, 0x1A)
    g["human_flags"] = list(d[0x1E:0x2E])
    g["human_rulers"] = [i for i, v in enumerate(g["human_flags"]) if v]
    g["ruler_order"] = [far(d, 0x2E + 4 * i) for i in range(17)]
    g["turn_index"] = d[0x72]
    g["unk_04eb"] = d[0x73]
    g["current_ruler"] = far(d, 0x74)
    g["officer_focus"] = far(d, 0x78)
    g["province_cursor"] = d[0x7C]
    g["unk_04f5"] = d[0x7D]
    g["province_focus"] = far(d, 0x7E)
    g["unk_04fa"] = d[0x82]
    g["unk_04fb"] = d[0x83]
    g["unk_04fc"] = list(d[0x84:0x8D])
    g["unk_0505"] = d[0x8D]
    g["unk_0506"] = list(d[0x8E:0x97])
    g["unk_050f"] = d[0x97]
    g["option_0510"] = d[0x98]
    g["unk_0511"] = d[0x99]
    g["menu_flags"] = d[0x9A]
    g["save_menu_open"] = bool(d[0x9A] & 0x20)
    g["unk_0513"] = d[0x9B]
    g["speed"] = d[0x9C]
    g["unk_0515"] = d[0x9D]
    g["unk_0516"] = list(d[0x9E:0xA5])
    g["unk_051d"] = d[0xA5]
    g["unk_051e"] = struct.unpack_from("<H", d, 0xA6)[0]
    g["unk_0520"] = d[0xA8]
    g["unk_0521"] = d[0xA9]
    return g


def decode_officer(d, i):
    o = OFF_BASE + i * OFF_LEN
    r = dict(index=i)
    r["next"] = far(d, o)
    r["flag_04"] = struct.unpack_from("<H", d, o + 4)[0]
    r["int"], r["war"], r["charm"] = d[o + 6], d[o + 7], d[o + 8]
    r["force"] = d[o + 9]
    r["loyalty"] = d[o + 0xA]
    r["service"] = d[o + 0xB]
    r["unk_0c"] = struct.unpack_from("<H", d, o + 0xC)[0]
    r["soldiers"] = struct.unpack_from("<H", d, o + 0xE)[0]
    r["weapons"] = struct.unpack_from("<H", d, o + 0x10)[0]
    r["training"] = d[o + 0x12]
    r["unk_13"] = struct.unpack_from("<H", d, o + 0x13)[0]
    r["person"] = struct.unpack_from("<H", d, o + 0x15)[0]
    return r


def decode_ruler(d, i):
    o = RUL_BASE + i * RUL_LEN
    r = dict(index=i)
    r["officer"] = far(d, o)
    r["province"] = far(d, o + 4)
    r["officer2"] = far(d, o + 8)
    r["trust"] = d[o + 12]
    r["unk_0d"] = list(d[o + 13:o + 20])
    r["relations"] = list(d[o + 20:o + 36])
    r["unk_24"] = list(d[o + 36:o + 40])
    r["empty"] = all(v == 0 for v in d[o:o + 12])
    return r


def decode_province(d, i):
    o = PROV_BASE + i * PROV_LEN
    r = dict(number=i + 1)
    r["next"] = far(d, o)
    r["officers"] = far(d, o + 4)
    r["ptr_08"] = far(d, o + 8)
    r["officers_free"] = far(d, o + 12)
    r["gold"] = struct.unpack_from("<H", d, o + 0x10)[0]
    r["food"] = struct.unpack_from("<H", d, o + 0x12)[0]
    r["population"] = struct.unpack_from("<H", d, o + 0x14)[0]
    r["owner"] = d[o + 0x16]
    r["unk_17"] = d[o + 0x17]
    r["flag_18"] = d[o + 0x18]
    r["unk_19"] = d[o + 0x19]
    r["unk_1a"] = list(d[o + 0x1A:o + 0x1C])
    r["land"], r["people_loyalty"] = d[o + 0x1C], d[o + 0x1D]
    r["flood"], r["horses"], r["rice_rate"] = d[o + 0x1E], d[o + 0x1F], d[o + 0x20]
    return r


def decode_state(d):
    return {
        "globals": decode_globals(d),
        "officers": [decode_officer(d, i) for i in range(N_OFFICERS)],
        "rulers": [decode_ruler(d, i) for i in range(N_RULERS)],
        "provinces": [decode_province(d, i) for i in range(N_PROV)],
        "unk_203d": d[LIVE_LEN - 5],
        "signature": bytes(d[LIVE_LEN - 4:LIVE_LEN]).decode("ascii", "replace"),
    }


def checksum_of(data):
    return sum(data) & 0xFFFF


def decode_image(img):
    if len(img) != SRAM_SIZE:
        raise ValueError(f"expected {SRAM_SIZE} bytes, got {len(img)}")
    slots = []
    for n, base in enumerate(SLOT_BASES):
        hdr = img[base:base + 8]
        data = img[base + 8:base + SLOT_LEN]
        year, month, players, person, stored = struct.unpack("<HBBHH", hdr)
        computed = checksum_of(data)
        sig = bytes(data[LIVE_LEN - 4:LIVE_LEN])
        used = sig == b"KOEI"
        entry = {
            "slot": n + 1,
            "offset": base,
            "used": used,
            "header": {
                "year": year, "month_index": month, "month": month + 1,
                "players": players, "ruler_person": person,
                "checksum_stored": stored, "checksum_computed": computed,
            },
            "checksum_ok": stored == computed,
            "signature": sig.decode("ascii", "replace"),
        }
        if used:
            entry["data"] = decode_state(data)
        slots.append(entry)
    used = [s for s in slots if s["used"]]
    return {
        "game": "Sangokushi II for WonderSwan",
        "image": SRAM_SIZE,
        "slots": slots,
        "live": decode_state(img[LIVE_BASE:LIVE_BASE + LIVE_LEN]),
        "valid": bool(used) and all(s["checksum_ok"] for s in used),
    }


SRAM_SIZE = 0x8000


def fix_image(img):
    out = bytearray(img)
    fixed = []
    for base in SLOT_BASES:
        data = out[base + 8:base + SLOT_LEN]
        if bytes(data[LIVE_LEN - 4:LIVE_LEN]) != b"KOEI":
            continue
        struct.pack_into("<H", out, base + 6, checksum_of(data))
        fixed.append(base)
    return bytes(out), fixed


def main(argv):
    if len(argv) == 4 and argv[1] == "--fix":
        img = open(argv[2], "rb").read()
        if len(img) != SRAM_SIZE:
            raise SystemExit(f"expected {SRAM_SIZE} bytes, got {len(img)}")
        out, fixed = fix_image(img)
        open(argv[3], "wb").write(out)
        print(json.dumps({"wrote": argv[3], "fixed_slots": fixed}, indent=2))
        return
    files = [a for a in argv[1:] if not a.startswith("-")]
    if not files or any(a.startswith("-") for a in argv[1:]):
        raise SystemExit(__doc__.splitlines()[2] + "\n" + __doc__.splitlines()[3])
    res = []
    for f in files:
        with open(f, "rb") as fh:
            res.append({"file": f, **decode_image(fh.read())})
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
