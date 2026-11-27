---
id: xi-sai-little-save-map
title: "XI [sai] Little — Save map"
sidebar_label: "Save map"
slug: /titles/xi-sai-little-save-map
---

# XI [sai] Little: save map

Part of [XI [sai] Little](/titles/xi-sai-little#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/xi-sai-little/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/xi-sai-little/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/xi-sai-little/xi-sai-little.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (16 fields, 8 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x3550 | 0xe | signature | Game title text "WonderSwan Xi " marking a saved file; if missing, the game starts with no save | ASCII | confirmed |
| cartridge SRAM | 0x355e | 0x2 | checksum | 16-bit sum of all bytes from offset 0x10 to the end of the copy (0x528 bytes) | u16le | confirmed |
| cartridge SRAM | 0x3560 | 0x60 | endless ranking | Endless mode best-score table, 8 entries of 12 bytes, best first: score (4 bytes), player initials (4 letters), three result grades 0-4 (1 byte each) and a spare byte | 8 x \{u32le score; 4 x letter code (1=A..26=Z, 0=blank); 3 x u8 grade; u8 pad\} | confirmed |
| cartridge SRAM | 0x35c0 | 0x40 | time limited ranking | Time Limited mode best-score table, 8 entries of 8 bytes: score (4 bytes) and initials (4 letters) | 8 x \{u32le score; 4 x letter code\} | confirmed |
| cartridge SRAM | 0x3600 | 0x18 | stat ranking 1 | Top 3 for a result statistic shared by both scored modes (value stored is the in-game value minus 1); 3 entries of value and initials | 3 x \{u16le value; 2 pad bytes (never written); 4 x letter code\} | likely |
| cartridge SRAM | 0x3618 | 0x18 | stat ranking 2 | Top 3 for a second result statistic shared by both scored modes; 3 entries of value and initials | 3 x \{u32le value; 4 x letter code\} | likely |
| cartridge SRAM | 0x3630 | 0x8 | stat record 3 | Single best value for a third result statistic (Endless mode only) with initials; replaced only when the new value beats it | u16le value; 2 spare; 4 x letter code | likely |
| cartridge SRAM | 0x3638 | 0x64 | puzzle status a | Status byte for each of 100 puzzles: 0xFF = never played, bit 7 tested as a played-state flag | 100 x u8 bitflags | likely |
| cartridge SRAM | 0x369c | 0x3e8 | puzzle status b | Status byte for each of 1000 further entries: 0xFF = never played, bits 7 and 6 each counted as progress flags | 1000 x u8 bitflags | likely |
| cartridge SRAM | 0x3a84 | 0x1 | start level | Starting level cursor chosen on the level-select screen, kept between 0 and the highest unlocked level | u8 | confirmed |
| cartridge SRAM | 0x3a85 | 0x1 | unlocked level | Highest starting level unlocked; rises to 3, 4 or 5 when all three Endless grades reach 2, 3 or 4 | u8 | confirmed |
| cartridge SRAM | 0x3a86 | 0x1 | option setting | A setting from a 5-choice menu (values 0-4); which setting is unidentified | u8 (0-4) | likely |
| cartridge SRAM | 0x3a87 | 0x1 | unknown pad | Covered by the checksum but never written or read by the save code | u8 (0) | confirmed |
| cartridge SRAM | 0x3a88 | 0x538 | backup copy | Second identical copy of the whole save (header, records, settings). Written right after the main copy; used only when the main copy has a bad title text or checksum. | same layout as 0x3550-0x3a87 | confirmed |
| cartridge SRAM | 0x0000 | 0x3550 | work memory low | Game working memory that happens to live in the battery-backed chip; reset by the game at power-on, not part of the save | - | likely |
| cartridge SRAM | 0x3fc0 | 0x4040 | work memory high | Game working memory, not part of the save | - | likely |

## Saved fields (259)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000 | 1 | sram_0000 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10001 | 1 | sram_0001 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 6 |
| SRAM window 0x10002 | 1 | sram_0002 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x10003 | 1 | sram_0003 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x10010-10011 | 2 | sram_0010 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x10012-10013 | 2 | sram_0012 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 30 |
| SRAM window 0x10014-10015 | 2 | sram_0014 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x10016-10017 | 2 | sram_0016 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x10018-1001b | 4 | sram_0018 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10020-10021 | 2 | sram_0020 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 69 |
| SRAM window 0x10022-10023 | 2 | sram_0022 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10024-10025 | 2 | sram_0024 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10026-10027 | 2 | sram_0026 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10028-1003f | 24 | sram_0028 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x10040-10041 | 2 | sram_0040 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x10042 | 1 | sram_0042 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 13 |
| SRAM window 0x10043 | 1 | sram_0043 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 13 |
| SRAM window 0x10044-10045 | 2 | sram_0044 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 6 |
| SRAM window 0x10046-10047 | 2 | sram_0046 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x10048-1004f | 8 | sram_0048 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x10050-10051 | 2 | sram_0050 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x10052 | 1 | sram_0052 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x10053 | 1 | sram_0053 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10054-10055 | 2 | sram_0054 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x10056-1005b | 6 | sram_0056 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 6 |
| SRAM window 0x1005c-1005d | 2 | sram_005c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 16 |
| SRAM window 0x1005e-1005f | 2 | sram_005e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x10060-1007d | 30 | sram_0060 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x1007e-1007f | 2 | sram_007e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10080-100a7 | 40 | sram_0080 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x100a8-100a9 | 2 | sram_00a8 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x100aa | 1 | sram_00aa | save/load code f000:8307/7fa0 copies only 3550-3fbf | 6 |
| SRAM window 0x100ab | 1 | sram_00ab | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x100ac-100ad | 2 | sram_00ac | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x100ae-100af | 2 | sram_00ae | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x100b0 | 1 | sram_00b0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x100b1 | 1 | sram_00b1 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 0 |
| SRAM window 0x100b2-100b3 | 2 | sram_00b2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x100b4-100b5 | 2 | sram_00b4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x100b6-100b7 | 2 | sram_00b6 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x100bc-100bd | 2 | sram_00bc | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x100be-100bf | 2 | sram_00be | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x100c4-100c5 | 2 | sram_00c4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x100c6-100cb | 6 | sram_00c6 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x100d0-100d1 | 2 | sram_00d0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x100d2-100d3 | 2 | sram_00d2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x100d4-100fb | 40 | sram_00d4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 32 |
| SRAM window 0x100fc-100fd | 2 | sram_00fc | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x100fe-10125 | 40 | sram_00fe | save/load code f000:8307/7fa0 copies only 3550-3fbf | 19 |
| SRAM window 0x10126-10127 | 2 | sram_0126 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10128-10bff | 2776 | sram_0128 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 134 |
| SRAM window 0x10c00-10c01 | 2 | sram_0c00 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10c02 | 1 | sram_0c02 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10c03-10c04 | 2 | sram_0c03 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c05 | 1 | sram_0c05 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10c06 | 1 | sram_0c06 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x10c07 | 1 | sram_0c07 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c08 | 1 | sram_0c08 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c09 | 1 | sram_0c09 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10c0a | 1 | sram_0c0a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10c0b | 1 | sram_0c0b | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c0c | 1 | sram_0c0c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c0d | 1 | sram_0c0d | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c0e-10c11 | 4 | sram_0c0e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10c12 | 1 | sram_0c12 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c13-10c14 | 2 | sram_0c13 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10c15-10c16 | 2 | sram_0c15 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c17-10c24 | 14 | sram_0c17 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10c25 | 1 | sram_0c25 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c26 | 1 | sram_0c26 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10c27-10c29 | 3 | sram_0c27 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10c2a-10c2b | 2 | sram_0c2a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10c2c-10d4f | 292 | sram_0c2c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10d50 | 1 | sram_0d50 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10d51 | 1 | sram_0d51 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x10d52 | 1 | sram_0d52 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10d53 | 1 | sram_0d53 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10d54 | 1 | sram_0d54 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10d55 | 1 | sram_0d55 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10d56-10d57 | 2 | sram_0d56 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10d58 | 1 | sram_0d58 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10d59 | 1 | sram_0d59 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x10d5a | 1 | sram_0d5a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x10d5b | 1 | sram_0d5b | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x10d5c | 1 | sram_0d5c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10d5d | 1 | sram_0d5d | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10d5e | 1 | sram_0d5e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x10d5f-10d60 | 2 | sram_0d5f | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x10d61-10d62 | 2 | sram_0d61 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x10d63-10d64 | 2 | sram_0d63 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x10d65-10d66 | 2 | sram_0d65 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x10d67 | 1 | sram_0d67 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10d68 | 1 | sram_0d68 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10d69 | 1 | sram_0d69 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10d6a-10d6c | 3 | sram_0d6a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10d6d | 1 | sram_0d6d | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x10d6e | 1 | sram_0d6e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x10d6f-118d5 | 2919 | sram_0d6f | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x118d6-118d7 | 2 | sram_18d6 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x118d8-120f1 | 2074 | sram_18d8 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 26 |
| SRAM window 0x120f2-120f3 | 2 | sram_20f2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x120f4-120f5 | 2 | sram_20f4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x120f6-120f7 | 2 | sram_20f6 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x120f8-120f9 | 2 | sram_20f8 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x12140-12141 | 2 | sram_2140 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x12180 | 1 | sram_2180 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 23 |
| SRAM window 0x12181 | 1 | sram_2181 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 15 |
| SRAM window 0x12182 | 1 | sram_2182 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x12183 | 1 | sram_2183 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 0 |
| SRAM window 0x12184 | 1 | sram_2184 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 10 |
| SRAM window 0x12185 | 1 | sram_2185 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 29 |
| SRAM window 0x12186 | 1 | sram_2186 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 6 |
| SRAM window 0x12187 | 1 | sram_2187 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x12191-12192 | 2 | sram_2191 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 11 |
| SRAM window 0x12193 | 1 | sram_2193 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 14 |
| SRAM window 0x1219c | 1 | sram_219c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x1219d | 1 | sram_219d | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x1219e | 1 | sram_219e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x1219f | 1 | sram_219f | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x121a0-121a1 | 2 | sram_21a0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x121a2-121a3 | 2 | sram_21a2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121a4-121a5 | 2 | sram_21a4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121a6-121a7 | 2 | sram_21a6 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121a8-121a9 | 2 | sram_21a8 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121aa-121ab | 2 | sram_21aa | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121ac-121ad | 2 | sram_21ac | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121ae-121af | 2 | sram_21ae | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121b0-121b1 | 2 | sram_21b0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121b2-121b3 | 2 | sram_21b2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121b4-121b5 | 2 | sram_21b4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121b6-121b7 | 2 | sram_21b6 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121b8-121b9 | 2 | sram_21b8 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121ba-121bb | 2 | sram_21ba | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x121bc-12217 | 92 | sram_21bc | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x12218-12219 | 2 | sram_2218 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x1221a-1221b | 2 | sram_221a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x1221c-12287 | 108 | sram_221c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x12288-12289 | 2 | sram_2288 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x1228a-1228b | 2 | sram_228a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 0 |
| SRAM window 0x1228c | 1 | sram_228c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x1228d | 1 | sram_228d | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x1228e | 1 | sram_228e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x1228f | 1 | sram_228f | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x12290 | 1 | sram_2290 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x12291-122f3 | 99 | sram_2291 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 0 |
| SRAM window 0x122f4 | 1 | sram_22f4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 0 |
| SRAM window 0x122f5-126db | 999 | sram_22f5 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 0 |
| SRAM window 0x126dc | 1 | sram_26dc | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x126dd | 1 | sram_26dd | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x126de-126df | 2 | sram_26de | save/load code f000:8307/7fa0 copies only 3550-3fbf | 0 |
| SRAM window 0x126e0 | 1 | sram_26e0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 32 |
| SRAM window 0x126e1 | 1 | sram_26e1 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x126e2 | 1 | sram_26e2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x126e3-126e9 | 7 | sram_26e3 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x126ea | 1 | sram_26ea | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x126eb | 1 | sram_26eb | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x126ec | 1 | sram_26ec | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x126ed-126ef | 3 | sram_26ed | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x126f0-126f1 | 2 | sram_26f0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x126f2-12d8b | 1690 | sram_26f2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 44 |
| SRAM window 0x12d8c-12d8d | 2 | sram_2d8c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 11 |
| SRAM window 0x12d8e | 1 | sram_2d8e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x12d8f | 1 | sram_2d8f | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x12d90 | 1 | sram_2d90 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x12d96 | 1 | sram_2d96 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x12d97-12d9c | 6 | sram_2d97 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 6 |
| SRAM window 0x12da2-12da8 | 7 | sram_2da2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x12dae-12db4 | 7 | sram_2dae | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x12dba-12dbd | 4 | sram_2dba | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x12dbe-12dbf | 2 | sram_2dbe | save/load code f000:8307/7fa0 copies only 3550-3fbf | 6 |
| SRAM window 0x12dc0-12dc1 | 2 | sram_2dc0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x12dc2-12ebf | 254 | sram_2dc2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x12ec0-12ec1 | 2 | sram_2ec0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x12ec2-12f13 | 82 | sram_2ec2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x12fc0-12fc1 | 2 | sram_2fc0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x12fc2-13013 | 82 | sram_2fc2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x130c0-130c1 | 2 | sram_30c0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 11 |
| SRAM window 0x130c2-130c3 | 2 | sram_30c2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 10 |
| SRAM window 0x130c4-1311b | 88 | sram_30c4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x1311c-1311d | 2 | sram_311c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 9 |
| SRAM window 0x1311e-1311f | 2 | sram_311e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 9 |
| SRAM window 0x13120-13177 | 88 | sram_3120 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x13178-13179 | 2 | sram_3178 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 11 |
| SRAM window 0x1317a-1317b | 2 | sram_317a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 10 |
| SRAM window 0x1317c-1319f | 36 | sram_317c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x131a0-131a1 | 2 | sram_31a0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x131a2-13205 | 100 | sram_31a2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 12 |
| SRAM window 0x13216-1324d | 56 | sram_3216 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x13286-13287 | 2 | sram_3286 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x13288-13289 | 2 | sram_3288 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 22 |
| SRAM window 0x1328a-1328b | 2 | sram_328a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 13 |
| SRAM window 0x1328c-1328d | 2 | sram_328c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x1328e-1328f | 2 | sram_328e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x13290-13291 | 2 | sram_3290 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x13292-13293 | 2 | sram_3292 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x13294-13295 | 2 | sram_3294 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x13296-13297 | 2 | sram_3296 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x13298-13299 | 2 | sram_3298 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x1329a-1329b | 2 | sram_329a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x1329c-1329d | 2 | sram_329c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x1329e-1329f | 2 | sram_329e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x132a0-132a1 | 2 | sram_32a0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x132a2-132a3 | 2 | sram_32a2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x132a4-132a5 | 2 | sram_32a4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x132a6-132a7 | 2 | sram_32a6 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x132a8 | 1 | sram_32a8 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 9 |
| SRAM window 0x132a9 | 1 | sram_32a9 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 4 |
| SRAM window 0x132aa-132ab | 2 | sram_32aa | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x132ac-132ad | 2 | sram_32ac | save/load code f000:8307/7fa0 copies only 3550-3fbf | 13 |
| SRAM window 0x132ae-132af | 2 | sram_32ae | save/load code f000:8307/7fa0 copies only 3550-3fbf | 13 |
| SRAM window 0x132d0-132d1 | 2 | sram_32d0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x132e4 | 1 | sram_32e4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x132e5 | 1 | sram_32e5 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x132f0-132f1 | 2 | sram_32f0 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x132f2-132f3 | 2 | sram_32f2 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 9 |
| SRAM window 0x132f4-132f5 | 2 | sram_32f4 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 9 |
| SRAM window 0x132f6-132f7 | 2 | sram_32f6 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 12 |
| SRAM window 0x132f8-132f9 | 2 | sram_32f8 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 12 |
| SRAM window 0x132fa-132fb | 2 | sram_32fa | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x132fc-132fd | 2 | sram_32fc | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x13310-13311 | 2 | sram_3310 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x13312-13313 | 2 | sram_3312 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x13314-13315 | 2 | sram_3314 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 9 |
| SRAM window 0x13316-13317 | 2 | sram_3316 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x13318-13319 | 2 | sram_3318 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 9 |
| SRAM window 0x1331a-1331b | 2 | sram_331a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x1331c-1331d | 2 | sram_331c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 6 |
| SRAM window 0x1331e-1331f | 2 | sram_331e | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x13320-13321 | 2 | sram_3320 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x13322-13323 | 2 | sram_3322 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x13324-13325 | 2 | sram_3324 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x13326-13327 | 2 | sram_3326 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x13328-13329 | 2 | sram_3328 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 1 |
| SRAM window 0x1332a-1332b | 2 | sram_332a | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x1332c-13351 | 38 | sram_332c | save/load code f000:8307/7fa0 copies only 3550-3fbf | 12 |
| SRAM window 0x13368-133cf | 104 | sram_3368 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 3 |
| SRAM window 0x134c8 | 1 | sram_34c8 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x134c9-134f8 | 48 | sram_34c9 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 2 |
| SRAM window 0x1353d | 1 | sram_353d | save/load code f000:8307/7fa0 copies only 3550-3fbf | 7 |
| SRAM window 0x13550 | 1 | sram_3550 | - | 2 |
| SRAM window 0x13551-1355d | 13 | sram_3551 | - | 2 |
| SRAM window 0x1355e-1355f | 2 | sram_355e | - | 3 |
| SRAM window 0x13560-13fbf | 2656 | sram_3560 | - | 7 |
| SRAM window 0x14060-14061 | 2 | sram_4060 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 8 |
| SRAM window 0x14070 | 1 | sram_4070 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 11 |
| SRAM window 0x14071 | 1 | sram_4071 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 5 |
| SRAM window 0x14072 | 1 | sram_4072 | save/load code f000:8307/7fa0 copies only 3550-3fbf | 6 |
| SRAM window 0x13550-1355d | 14 | save_signature | code f000:845b writes from ROM f000:9154; f000:7fb2 checks | f000:845b |
| SRAM window 0x1355e-1355f | 2 | save_checksum | code f000:85f2-860b; recomputed 0x5705 over a test save | f000:860b |
| SRAM window 0x13560-135bf | 96 | save_endless_ranking | code f000:8483 copy from 121b8 | f000:8483 |
| SRAM window 0x135c0-135ff | 64 | save_timelimit_ranking | code f000:8c13/84ab copy from 12218; RECORD 004210 shown in Time Limited play = table top | f000:84ab |
| SRAM window 0x13600-13617 | 24 | save_stat1_top3 | code f000:84d3 copy from 12258 | f000:84d3 |
| SRAM window 0x13618-1362f | 24 | save_stat2_top3 | code f000:84fc copy from 12270 | f000:84fc |
| SRAM window 0x13630-13637 | 8 | save_stat3_best | code f000:8525 copy from 12288 | f000:8525 |
| SRAM window 0x13638-13a83 | 1100 | save_puzzle_status | code f000:854e copy from 12290 | f000:854e |
| SRAM window 0x13a84 | 1 | save_start_level | code f000:8577 copy from 12191 | f000:8577 |
| SRAM window 0x13a85 | 1 | save_unlocked_level | code f000:85a0 copy from 126dc | f000:85a0 |
| SRAM window 0x13a86 | 1 | save_option | code f000:85c9 copy from 126dd | f000:85c9 |
| SRAM window 0x13a88-13fbf | 1336 | save_backup_copy | code f000:860e copy; restore f000:7fc6,f000:810c | f000:8632 |

## Game code that changes saved values (120)

| Address | Name | Updates |
|---|---|---|
| - | writes_184_vars_sram_0000_etc *(guessed)* | sram_0000, sram_0001, sram_0002, sram_0003, sram_0010, sram_0012, sram_0014, sram_0016, sram_0018, sram_0020, sram_0024, sram_00d0, sram_00d2, sram_00d4, sram_00fc, sram_00fe, sram_0126, sram_0128, sram_0c00, sram_0c02,  |
| ROM 0x2073c | add_to_sram_0000 *(guessed)* | sram_0000 |
| ROM 0x20786 | set_sram_0003_const *(guessed)* | sram_0003 |
| ROM 0x20795 | add_to_sram_0001_etc *(guessed)* | sram_0001, sram_0002 |
| ROM 0x207ec | add_to_sram_2140 *(guessed)* | sram_2140 |
| ROM 0x207ff | set_sram_0001_etc_const *(guessed)* | sram_0001, sram_0003 |
| ROM 0x20907 | set_sram_00d0_const *(guessed)* | sram_00d0 |
| ROM 0x20936 | set_sram_18d6_const *(guessed)* | sram_18d6 |
| ROM 0x20959 | set_sram_0044_const *(guessed)* | sram_0044 |
| ROM 0x209b1 | set_sram_0040_etc_const *(guessed)* | sram_0040, sram_0046 |
| ROM 0x20a20 | set_bits_sram_0044 *(guessed)* | sram_0044 |
| ROM 0x20a4b | write_sram_00d0 *(guessed)* | sram_00d0 |
| ROM 0x20a8a | write_sram_00d0 *(guessed)* | sram_00d0 |
| ROM 0x20b6e | copy_into_sram_0046 *(guessed)* | sram_0046 |
| ROM 0x20c85 | set_sram_00d0_etc_const *(guessed)* | sram_00d0, sram_20f2, sram_20f4, sram_20f6, sram_20f8 |
| ROM 0x20ff6 | add_to_sram_2140 *(guessed)* | sram_2140 |
| ROM 0x210d7 | update_sram_0010_etc *(guessed)* | -, sram_0010, sram_0012 |
| ROM 0x21178 | write_sram_0010_etc *(guessed)* | sram_0010, sram_2180 |
| ROM 0x211c2 | writes_10_vars_sram_0002_etc *(guessed)* | -, sram_0002, sram_0002_work, sram_0010, sram_2140, sram_2140_work, sram_2186, sram_2187, sram_2191, sram_219f |
| ROM 0x2167a | writes_7_vars_sram_0010_etc *(guessed)* | sram_0010, sram_0012, sram_0014, sram_0016, sram_0020, sram_2180, sram_2181 |
| ROM 0x2184f | set_sram_0020_etc_const *(guessed)* | sram_0020, sram_2180, sram_2181 |
| ROM 0x218de | set_sram_2180_const *(guessed)* | sram_2180 |
| ROM 0x21991 | writes_7_vars_sram_0010_etc *(guessed)* | sram_0010, sram_0012, sram_0014, sram_0016, sram_0020, sram_2180, sram_2181 |
| ROM 0x21b41 | set_sram_0020_etc_const *(guessed)* | sram_0020, sram_2180, sram_2181 |
| ROM 0x21d78 | writes_10_vars_sram_2185_etc *(guessed)* | -, sram_0042_work, sram_0043_work, sram_2185, sram_2186, sram_2187, sram_2193, sram_219c, sram_219d, sram_219e |
| ROM 0x2201e | writes_7_vars_sram_2182_etc *(guessed)* | sram_2182, sram_2186, sram_2187, sram_2191, sram_219f, sram_26dc, sram_26dd |
| ROM 0x239e5 | set_sram_2dc0_const *(guessed)* | sram_2dc0 |
| ROM 0x23a43 | writes_6_vars_sram_30c0_etc *(guessed)* | sram_30c0, sram_30c2, sram_311c, sram_311e, sram_3178, sram_317a |
| ROM 0x23c7a | writes_9_vars_sram_2d8c_etc *(guessed)* | sram_2d8c, sram_2d8e, sram_2d8f, sram_2d90, sram_2d96, sram_2dbe, sram_2dc0, sram_2ec0, sram_2fc0 |
| ROM 0x2513e | write_sram_0042_etc *(guessed)* | sram_0042, sram_0043, sram_32aa |
| ROM 0x252c1 | add_to_sram_3286_etc *(guessed)* | sram_3286, sram_3288, sram_328a, sram_328c, sram_328e |
| ROM 0x2530c | writes_6_vars_sram_26e0_etc *(guessed)* | -, sram_0042_work, sram_0043_work, sram_26e0, sram_26e1, sram_26e2 |
| ROM 0x25486 | set_sram_26e0_const *(guessed)* | sram_26e0 |
| ROM 0x25539 | add_to_sram_2180_etc *(guessed)* | sram_2180, sram_3288, sram_328a |
| ROM 0x25592 | add_to_sram_005c_etc *(guessed)* | sram_005c, sram_005e, sram_3288, sram_328a |
| ROM 0x25b14 | writes_6_vars_sram_2290_etc *(guessed)* | sram_2290, sram_26ec, sram_26f0, sram_32ac, sram_32ae, sram_353d |
| ROM 0x25c8e | add_sub_sram_3288_etc *(guessed)* | sram_3288, sram_32ac, sram_32ae |
| ROM 0x25e63 | write_sram_0042_etc *(guessed)* | sram_0042, sram_0043, sram_3288, sram_32aa |
| ROM 0x2605c | add_to_sram_21a0 *(guessed)* | sram_21a0 |
| ROM 0x260b8 | writes_7_vars_sram_21a0_etc *(guessed)* | sram_21a0, sram_3288, sram_328a, sram_328c, sram_32a9, sram_32ac, sram_32ae |
| ROM 0x26532 | writes_7_vars_sram_2d8c_etc *(guessed)* | sram_2d8c, sram_30c0, sram_30c2, sram_311c, sram_311e, sram_3178, sram_317a |
| ROM 0x26669 | writes_7_vars_sram_2d8c_etc *(guessed)* | sram_2d8c, sram_30c0, sram_30c2, sram_311c, sram_311e, sram_3178, sram_317a |
| ROM 0x26772 | writes_7_vars_sram_2d8c_etc *(guessed)* | sram_2d8c, sram_30c0, sram_30c2, sram_311c, sram_311e, sram_3178, sram_317a |
| ROM 0x2687b | write_sram_26ea *(guessed)* | sram_26ea |
| ROM 0x26ae9 | set_sram_26e0_etc_const *(guessed)* | sram_26e0, sram_3288, sram_328a, sram_328c |
| ROM 0x26d02 | writes_9_vars_sram_2d8c_etc *(guessed)* | sram_2d8c, sram_30c0, sram_30c2, sram_311c, sram_311e, sram_3178, sram_317a, sram_31a0, sram_32aa |
| ROM 0x26e22 | writes_18_vars_sram_26e0_etc *(guessed)* | sram_26e0, sram_26e1, sram_26e2, sram_2d8c, sram_30c0, sram_30c2, sram_311c, sram_311e, sram_3178, sram_317a, sram_31a0, sram_3286, sram_3288, sram_328a, sram_328c, sram_32aa, sram_32ac, sram_32ae |
| ROM 0x27088 | writes_33_vars_sram_26e0_etc *(guessed)* | sram_26e0, sram_26e1, sram_26e2, sram_2d8c, sram_30c0, sram_30c2, sram_311c, sram_311e, sram_3178, sram_317a, sram_31a0, sram_3286, sram_3288, sram_328a, sram_328c, sram_328e, sram_3290, sram_3292, sram_3294, sram_3296,  |
| ROM 0x273d9 | set_sram_30c0_etc_const *(guessed)* | sram_30c0, sram_311c, sram_3178 |
| ROM 0x281eb | write_sram_005c_etc *(guessed)* | sram_005c, sram_32d0, sram_32e4, sram_32e5 |
| ROM 0x28730 | set_sram_0020_etc_const *(guessed)* | sram_0020, sram_2180 |
| ROM 0x288f2 | add_sub_sram_2193 *(guessed)* | sram_2193 |
| ROM 0x28981 | set_sram_0020_etc_const *(guessed)* | sram_0020, sram_2180 |
| ROM 0x28b84 | set_sram_0020_etc_const *(guessed)* | sram_0020, sram_2180 |
| ROM 0x2929b | writes_10_vars_sram_3294_etc *(guessed)* | sram_3294, sram_3296, sram_3298, sram_32f0, sram_32f2, sram_32f4, sram_32f6, sram_32f8, sram_32fa, sram_32fc |
| ROM 0x29a23 | writes_6_vars_sram_32f0_etc *(guessed)* | sram_32f0, sram_32f2, sram_32f4, sram_32f6, sram_32f8, sram_32fa |
| ROM 0x29f28 | writes_7_vars_sram_32f0_etc *(guessed)* | sram_32f0, sram_32f2, sram_32f4, sram_32f6, sram_32f8, sram_32fa, sram_32fc |
| ROM 0x2a1c5 | set_sram_0052_const *(guessed)* | sram_0052 |
| ROM 0x2a284 | update_sram_26e0_etc *(guessed)* | sram_0012_work, sram_26e0, sram_26e1, sram_26e2 |
| ROM 0x2a404 | set_sram_0012_const *(guessed)* | sram_0012 |
| ROM 0x2a4f0 | update_sram_0012_etc *(guessed)* | -, sram_0012, sram_0012_work |
| ROM 0x2ac4d | copy_into_sram_0012_work *(guessed)* | sram_0012_work |
| ROM 0x2ad8d | copy_into_sram_0012_work *(guessed)* | sram_0012_work |
| ROM 0x2aeab | update_sram_26e0_etc *(guessed)* | sram_0012_work, sram_26e0, sram_26e1, sram_26e2 |
| ROM 0x2b06c | load_sram_0012_etc_from_rom *(guessed)* | -, sram_0012, sram_0012_work |
| ROM 0x2b841 | writes_8_vars_sram_3290_etc *(guessed)* | sram_3290, sram_3292, sram_329a, sram_329c, sram_32a0, sram_32a2, sram_32a6, sram_32a8 |
| ROM 0x2c09e | set_sram_34c8_const *(guessed)* | sram_34c8 |
| ROM 0x2e4d2 | set_sram_0012_etc_const *(guessed)* | sram_0012, sram_353d |
| ROM 0x2ea6e | writes_20_vars_sram_0042_etc *(guessed)* | -, sram_0012_work, sram_0042, sram_0043, sram_0050, sram_3310, sram_3312, sram_3314, sram_3316, sram_3318, sram_331a, sram_331c, sram_331e, sram_3320, sram_3322, sram_3324, sram_3326, sram_3328, sram_332a, sram_353d |
| ROM 0x2f3e1 | load_sram_4070_etc_from_rom *(guessed)* | sram_4070, sram_4072 |
| ROM 0x2f40f | write_sram_4070_etc *(guessed)* | sram_4070, sram_4071 |
| ROM 0x2f494 | write_sram_4070_etc *(guessed)* | sram_4070, sram_4071, sram_4072 |
| e000:0000 | set_sram_0d51_etc_const *(guessed)* | sram_0d51, sram_0d5b |
| e000:000b | set_sram_0d51_etc_const *(guessed)* | sram_0d51, sram_0d5b |
| e000:0014 | set_sram_0d58_etc_const *(guessed)* | sram_0d58, sram_0d59, sram_0d5a |
| e000:0022 | writes_12_vars_sram_0054_etc *(guessed)* | sram_0054, sram_007e, sram_00a8, sram_00d2, sram_00fc, sram_0126, sram_0c00, sram_0c2a, sram_0d51, sram_0d5b, sram_0d5d, sram_0d6d |
| e000:00aa | write_sram_0c03_etc *(guessed)* | sram_0c03, sram_0c0a, sram_0c15 |
| e000:0219 | writes_20_vars_sram_0c00_etc *(guessed)* | sram_0c00, sram_0c06, sram_0c07, sram_0c08, sram_0c0a, sram_0c0b, sram_0c0c, sram_0c0d, sram_0c12, sram_0c25, sram_0c26, sram_0d50, sram_0d52, sram_0d53, sram_0d54, sram_0d55, sram_0d58, sram_0d5a, sram_0d5d, sram_0d69 |
| e000:05a9 | set_clear_bits_sram_0d51_etc *(guessed)* | sram_0d51, sram_0d69, sram_0d6d |
| e000:07b0 | clear_bits_sram_0d51 *(guessed)* | sram_0d51 |
| e000:0a54 | set_sram_0d5e_etc_const *(guessed)* | sram_0d5e, sram_0d5f, sram_0d61, sram_0d63, sram_0d65 |
| e000:0a72 | writes_6_vars_sram_0d5e_etc *(guessed)* | sram_0d5e, sram_0d5f, sram_0d61, sram_0d63, sram_0d65, sram_0d67 |
| e000:0ac3 | load_sram_0d5f_etc_from_rom *(guessed)* | sram_0d5f, sram_0d61, sram_0d63, sram_0d65, sram_0d67 |
| e000:0aef | set_sram_0d5e_etc_const *(guessed)* | sram_0d5e, sram_0d5f, sram_0d61, sram_0d63, sram_0d65 |
| f000:0000 | set_sram_00b0_const *(guessed)* | sram_00b0 |
| f000:0359 | writes_8_vars_sram_00aa_etc *(guessed)* | sram_00aa, sram_00b2, sram_00b4, sram_00b6, sram_00bc, sram_00be, sram_00c4, sram_00c6 |
| f000:0675 | add_to_sram_00aa_etc *(guessed)* | sram_00aa, sram_00b2, sram_00b4, sram_00bc, sram_00c4 |
| f000:11e7 | add_to_sram_00aa_etc *(guessed)* | sram_00aa, sram_00b2, sram_00b4, sram_00bc, sram_00c4 |
| f000:1272 | add_sub_sram_00b0_etc *(guessed)* | sram_00b0, sram_00d4, sram_00fc, sram_00fe, sram_0128 |
| f000:15db | write_sram_00d4_etc *(guessed)* | sram_00d4, sram_0128 |
| f000:15ec | update_sram_0024_etc *(guessed)* | sram_0024, sram_00d4, sram_0128 |
| f000:1626 | write_sram_00d4_etc *(guessed)* | sram_00d4, sram_00fc, sram_00fe, sram_0128 |
| f000:16ba | write_sram_31a2 *(guessed)* | sram_31a2 |
| f000:1703 | writes_11_vars_sram_0040_etc *(guessed)* | sram_0040, sram_0042, sram_0043, sram_0048, sram_0050, sram_0052, sram_0053, sram_0056, sram_0060, sram_31a2, sram_332c |
| f000:17e7 | writes_24_vars_sram_0028_etc *(guessed)* | sram_0028, sram_0040, sram_0042, sram_0043, sram_0044, sram_0046, sram_0048, sram_0050, sram_0052, sram_0053, sram_0054, sram_0056, sram_005c, sram_005e, sram_0060, sram_007e, sram_0080, sram_00a8, sram_00aa, sram_00ab,  |
| f000:18bb | writes_19_vars_sram_0028_etc *(guessed)* | sram_0028, sram_0040, sram_0042, sram_0043, sram_0044, sram_0046, sram_0048, sram_0050, sram_0052, sram_0053, sram_0054, sram_0056, sram_005c, sram_005e, sram_0060, sram_007e, sram_0080, sram_00d4, sram_0128 |
| f000:192a | set_sram_0022_etc_const *(guessed)* | sram_0022, sram_0024, sram_0026, sram_00ab |
| f000:195b | set_sram_0020_etc_const *(guessed)* | sram_0020, sram_00ac, sram_00ae |
| f000:5f16 | set_sram_0003_etc_const *(guessed)* | sram_0003, sram_0020 |
| f000:7fa0 | load_from_save *(guessed)* | sram_3550, sram_3551, sram_355e, sram_3560 |
| f000:9a31 | writes_6_vars_sram_26e0_etc *(guessed)* | -, sram_0042_work, sram_0043_work, sram_26e0, sram_26e1, sram_26e2 |
| f000:bb90 | sub_from_sram_005c_etc *(guessed)* | sram_005c, sram_005e, sram_18d8 |
| f000:bdff | write_sram_00fe_etc *(guessed)* | sram_00fe, sram_18d8 |
| f000:be2a | write_sram_0128_etc *(guessed)* | sram_0128, sram_18d8 |
| f000:be55 | set_sram_0020_etc_const *(guessed)* | sram_0020, sram_00fe, sram_18d8 |
| f000:c06f | add_sub_sram_0020_etc *(guessed)* | sram_0020, sram_00d4, sram_2184, sram_2186, sram_4060 |
| f000:c429 | set_sram_0020_etc_const *(guessed)* | sram_0020, sram_4060 |
| f000:c4bf | set_sram_0020_const *(guessed)* | sram_0020 |
| f000:8307 | save_data_prompt_and_write | 13550-13a87, 13a88-13fbf |
| f000:7fa0 | load_data_at_boot | 12191, 121b8-126db, 126dc, 126dd (and 13550 from backup on error) |
| f000:8b51 + f000:8db9 | menu_save_and_menu_load_verify | 13550-13fbf / work copies |
| f000:79ed | endless_results_records | 121b8-12217, 12258-12287, 12288, 126dc |
| f000:7489 | timelimit_results_records | 12218-12257, 12258-12287 |
| f000:7856 | result_grades | 1219c-1219e |
| f000:9dd8 | level_select | 12191 |
| f000:6298 | name_entry | 13540-13543 |
| f000:5be9 | ranking_viewer | 12180, 12185 tile regs |
| f000:50ae | puzzle_completion_count | display tiles |
| f000:85f2 (inline) | save_checksum_write | 1355e |
| f000:80ec (inline) | save_checksum_check | 13550 (via restore), 12191, 121b8-126dd |
