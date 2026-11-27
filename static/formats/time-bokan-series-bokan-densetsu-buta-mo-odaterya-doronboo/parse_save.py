#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
# Save format of Time Bokan Series: Bokan Densetsu: Buta mo Odaterya Doronboo, from the JidouGhost-TL ghidra-wonderswan research wiki.

"""Decode Time Bokan Series (WS) cart SRAM into JSON. See save.h for layout."""
import json, struct, sys

SIG = b"99/12/21"
BASES = (("player", 0x7400), ("start_point", 0x7a00))
COPY_LEN = 0x5AE
# katakana codes observed: 23 24 25 26 27 = ダ イ ド コ ロ ン (status screen)
KATA = {0x23: "ダ", 0x24: "イ", 0x25: "ド", 0x26: "コ", 0x27: "ロン"}  # 5 codes render 6 glyphs on screen; 0x27 = ロン ligature?
ITEM_PRICES = (1000, 1000, 1000, 1000, 1000, 250, 750, 2500, 400, 1500, 3500)  # ROM 0xde12

def sum16(b):
    return sum(b) & 0xFFFF

def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]

def decode_copy(d, base):
    g = lambda o, n=1: d[base + o: base + o + n]
    rec = {}
    h = {}
    h["episode"] = g(0x00)[0]
    h["episode_display"] = h["episode"] + 1
    h["state_flags"] = g(0x01)[0]
    h["state_flag_bit1"] = bool(g(0x01)[0] & 2)
    h["map"] = u16(d, base + 0x02)
    h["player_x"] = u16(d, base + 0x04)
    h["player_y"] = u16(d, base + 0x06)
    h["move_flags"] = g(0x08)[0]
    h["unk_09"] = u16(d, base + 0x09)
    h["leader_facing"] = g(0x0b)[0]
    h["unk_0c"] = g(0x0c)[0]
    h["unk_0d"] = g(0x0d)[0]
    h["unk_0e"] = list(g(0x0e, 10))
    h["unk_18"] = list(g(0x18, 10))
    h["party_facing"] = list(g(0x22, 4))
    h["party_pos"] = [{"x": u16(d, base + 0x26 + i * 4), "y": u16(d, base + 0x28 + i * 4)} for i in range(4)]
    h["unk_36"] = g(0x36)[0]
    h["camera_x"] = u16(d, base + 0x37)
    h["camera_y"] = u16(d, base + 0x39)
    h["warp_flag"] = g(0x3b)[0]
    h["unk_3c"] = list(g(0x3c, 5))
    h["episodes_cleared"] = g(0x41)[0]
    h["unk_42"] = g(0x42)[0]
    h["sig_a"] = g(0x43, 8).decode("ascii", "replace")
    h["sum_a_stored"] = u16(d, base + 0x4b)
    h["sum_a_computed"] = sum16(g(0x00, 0x4b))
    rec["header"] = h
    s = {}
    s["bonus"] = list(g(0x4d, 4))
    s["points"] = u16(d, base + 0x51)
    s["money"] = u16(d, base + 0x53)
    s["item_count"] = g(0x55)[0]
    items = list(g(0x56, 32))
    s["items"] = [{"id": v, "price": ITEM_PRICES[v - 1] if 1 <= v <= len(ITEM_PRICES) else None} for v in items]
    s["counter_a"] = g(0x76)[0]
    s["counter_b"] = g(0x77)[0]
    s["unk_78"] = g(0x78)[0]
    s["unk_79"] = g(0x79)[0]
    s["unk_7a"] = g(0x7a)[0]
    s["sig_b"] = g(0x7b, 8).decode("ascii", "replace")
    s["sum_b_stored"] = u16(d, base + 0x83)
    s["sum_b_computed"] = sum16(g(0x4d, 0x36))
    rec["section_b"] = s
    c = {}
    c["parts_count"] = g(0x85)[0]
    parts = []
    for i in range(128):
        e = g(0x86 + i * 8, 8)
        parts.append({"fitted": bool(e[0] & 0x80), "num_lo": e[0] & 0x7f, "num_hi": e[1],
                      "mecha": (e[2] >> 6) & 3, "mid": (e[2] >> 3) & 7, "slot": e[2] & 7,
                      "stat": [b if b < 128 else b - 256 for b in e[3:8]]})
    c["parts"] = parts
    c["sel_mecha"] = g(0x486)[0]
    c["sel_copy"] = g(0x487)[0]
    c["sel_ptr"] = u16(d, base + 0x488)
    mechas = []
    for m in range(3):
        o = 0x48a + m * 0x59
        r = {"unk_00": g(o)[0], "unk_01": g(o + 1)[0],
             "stats": [u16(d, base + o + 2 + i * 2) for i in range(5)],
             "unk_0c": u16(d, base + o + 0x0c), "stat5": u16(d, base + o + 0x0e),
             "hp_cur": u16(d, base + o + 0x10), "sp_cur": u16(d, base + o + 0x12),
             "hp_max": u16(d, base + o + 0x14), "sp_max": u16(d, base + o + 0x16),
             "fitted": list(g(o + 0x18, 60))}
        name = list(g(o + 0x54, 5))
        r["name_codes"] = name
        r["name"] = "".join(KATA.get(b, f"[{b:02x}]") for b in name)
        mechas.append(r)
    c["mecha"] = mechas
    c["tail"] = list(g(0x595, 15))
    c["sig_c"] = g(0x5a4, 8).decode("ascii", "replace")
    c["sum_c_stored"] = u16(d, base + 0x5ac)
    c["sum_c_computed"] = sum16(g(0x85, 0x527))
    rec["section_c"] = c
    ok_a = h["sum_a_computed"] == h["sum_a_stored"] and g(0x43, 8) == SIG
    ok_b = s["sum_b_computed"] == s["sum_b_stored"] and g(0x7b, 8) == SIG
    ok_c = c["sum_c_computed"] == c["sum_c_stored"] and g(0x5a4, 8) == SIG
    rec["checksum_ok"] = {"a": ok_a, "b": ok_b, "c": ok_c}
    rec["valid"] = ok_a and ok_b and ok_c
    # title gates on RAM 01c01 bit1 (fresh boot = clear) + SRAM sum/sig + map>0x0c (2000:dee3)
    rec["continue_ok"] = rec["valid"] and h["map"] > 0x0c
    return rec

def parse_image(path):
    d = open(path, "rb").read()
    if len(d) == COPY_LEN:  # bare single copy
        return {"file": path, "copies": {"single": decode_copy(d, 0)}, "valid": decode_copy(d, 0)["valid"]}
    if len(d) != 32768:
        raise SystemExit(f"{path}: expected 32768-byte SRAM or {COPY_LEN}-byte copy, got {len(d)}")
    out = {"file": path, "copies": {}}
    for name, base in BASES:
        out["copies"][name] = decode_copy(d, base)
    out["valid"] = out["copies"]["player"]["valid"]
    out["continue_ok"] = out["copies"]["player"]["continue_ok"]
    return out

def fix_image(inp, outp):
    d = bytearray(open(inp, "rb").read())
    if len(d) not in (32768, COPY_LEN):
        raise SystemExit(f"{inp}: bad size {len(d)}")
    bases = [0] if len(d) == COPY_LEN else [b for _, b in BASES]
    for base in bases:
        for start, ln, spos in ((0x00, 0x4b, 0x4b), (0x4d, 0x36, 0x83), (0x85, 0x527, 0x5ac)):
            struct.pack_into("<H", d, base + spos, sum16(d[base + start:base + start + ln]))
    open(outp, "wb").write(bytes(d))

def main():
    args = sys.argv[1:]
    if len(args) == 3 and args[0] == "--fix":
        fix_image(args[1], args[2])
        print(f"checksums rewritten: {args[1]} -> {args[2]}")
        return
    files = [a for a in args if not a.startswith("-")]
    if not files:
        raise SystemExit("usage: parse_save.py <save file> [more files] | --fix <in> <out>")
    for f in files:
        print(json.dumps(parse_image(f), indent=2, ensure_ascii=False))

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
    main()
