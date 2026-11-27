---
id: pro-mahjong-kiwame-for-wonderswan-save-map
title: "Pro Mahjong Kiwame for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/pro-mahjong-kiwame-for-wonderswan-save-map
---

# Pro Mahjong Kiwame for WonderSwan: save map

Part of [Pro Mahjong Kiwame for WonderSwan](/titles/pro-mahjong-kiwame-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/pro-mahjong-kiwame-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/pro-mahjong-kiwame-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/pro-mahjong-kiwame-for-wonderswan/pro-mahjong-kiwame-for-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: level progress (field 3), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (76 fields, 20 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 2 | magic | The letters "KW". Checked at power-on; if missing the game wipes save memory 0000-1FFF and starts as a first-time player (tip MEMO_001, then asks for a name) | ascii | confirmed |
| cartridge SRAM | 0002 | 8 | player name | Player name, 4 characters of 2 bytes each (example save: "なななな"; character code 0x0030 = な). A cancelled character is stored as 0 | u16le game character codes | confirmed |
| cartridge SRAM | 000A | 1 | player level | Player level shown on the title menu; 0 = LEVEL 1. Higher levels unlock menu items and records (code checks raw values 3, 5, 7, 9) | u8 (level-1; RAM bit 7 masked off on store) | confirmed |
| cartridge SRAM | 000B | 1 | level progress | Second level/progress value saved with the level (RAM 0121); exact meaning not established | u8 | guessed |
| cartridge SRAM | 000C | 2 | best score, match type A | Best final score in a type A match, in hundreds of points; a new best is staged at 0139 and moved here when announced (needs raw level 3+) | 2-byte BCD, high byte first | likely |
| cartridge SRAM | 000E | 2 | best score, match type B | Same as 000C for match type B | 2-byte BCD, high byte first | likely |
| cartridge SRAM | 0010 | 1 | record 2, type A | Best value ever of the 0120 counter in type A matches; kept as a max (pending announcement at 013F) | u8 | likely |
| cartridge SRAM | 0011 | 1 | record 2, type B | Same as 0010 for match type B | u8 | likely |
| cartridge SRAM | 0012 | 1 | record 3, type A | Best value ever of the 0122 BCD counter in type A matches; kept as a max (pending announcement at 0143) | u8 | likely |
| cartridge SRAM | 0013 | 1 | record 3, type B | Same as 0012 for match type B | u8 | likely |
| cartridge SRAM | 0014 | 1 | option value | A setting copied to RAM 012D at power-on; a new player starts with 7 | u8 | likely |
| cartridge SRAM | 0015 | 100 | tip pages seen | One byte per numbered tip page (MEMO_001..MEMO_100): 1 = already shown. Page n is at 0015+n-1. A new player starts with pages 1 and 5 marked | u8 flags | confirmed |
| cartridge SRAM | 0079 | 4 | kept-hand slot status | Status of the 4 kept-hand slots: 2 = empty (new player), 1 = in use; 0 = cleared on one level-up path | u8 x4 | likely |
| cartridge SRAM | 007D | 64 | kept-hand slot titles | A name of 8 game characters for each of the 4 kept-hand slots (16 bytes per slot); never filled in any save so far | u16le game character codes x8, x4 | likely |
| cartridge SRAM | 00BD | 12 | table, match type A | Six 2-byte values read by index on a records/opponent screen (not identified); zero in all saves | u16le x6 | guessed |
| cartridge SRAM | 00C9 | 12 | table, match type B | Same layout as 00BD for match type B; zero in all saves | u16le x6 | guessed |
| cartridge SRAM | 00D5 | 68 | unknown | No reader or writer found; zero in every save | - | likely |
| cartridge SRAM | 0119 | 1 | last menu choice, type A | Menu choice last used in a type A match, restored at power-on | u8 | likely |
| cartridge SRAM | 011A | 1 | last menu choice, type B | Same as 0119 for match type B | u8 | likely |
| cartridge SRAM | 011B | 1 | setting 011B | A setting read and written by one menu (not identified) | u8 | guessed |
| cartridge SRAM | 011C | 1 | setting 011C | A setting read and written by one menu (not identified) | u8 | guessed |
| cartridge SRAM | 011D | 1 | unknown | No access found; zero in every save | - | likely |
| cartridge SRAM | 011E | 2 | progress pair 011E | Two per-type progress values compared against 2..8 by menu logic (not identified); zero in all saves | u8 x2 | guessed |
| cartridge SRAM | 0120 | 2 | progress counters | Two per-type counters; the running value whose best is kept at 0010/0011. The type A counter at 0120 gates a level-up event at value 2 (level up, tip pages marked, 0124 cleared); zero in all saves | u8 x2 | guessed |
| cartridge SRAM | 0122 | 2 | streak counters | Two per-type BCD counters; the running value whose best is kept at 0012/0013. +1 (decimal) per finished match once past level 7, capped at 99; reset to 0 when RAM 01A7 is nonzero (so probably a win streak); zero in all saves | BCD u8 x2 | guessed |
| cartridge SRAM | 0124 | 1 | progress 0124 | Cleared (set 0) on the 0120 level-up path (not identified); zero in all saves | u8 | guessed |
| cartridge SRAM | 0125 | 1 | turn counter, type A | Turn number in the current hand of a type A match (example: 3 while the screen says 3巡目). Cleared when a hand starts, +1 each turn | BCD u8 | confirmed |
| cartridge SRAM | 0126 | 1 | turn counter, type B | Same as 0125 for match type B; zero in all saves | BCD u8 | likely |
| cartridge SRAM | 0127 | 8 | match block A1 | Four 2-byte values from RAM 018A saved at the end of a type A hand (not identified); zero in all saves | u16le x4 | guessed |
| cartridge SRAM | 012F | 8 | match block B1 | Same as 0127 for match type B; zero in all saves | u16le x4 | guessed |
| cartridge SRAM | 0137 | 2 | match byte A/B | One byte per match type copied from RAM 04E6 (not identified); zero in all saves | u8 x2 | guessed |
| cartridge SRAM | 0139 | 3 | new best score pending, type A | 0x80 + score when a new best is waiting to be announced; moved to 000C and cleared later; zero in all saves | u8 flag 0x80 + 2-byte BCD | likely |
| cartridge SRAM | 013C | 3 | new best score pending, type B | Same as 0139 for match type B; zero in all saves | u8 flag + 2-byte BCD | likely |
| cartridge SRAM | 013F | 4 | record 2 pending flags | Pending-announcement flags (0x80) and values for the 0010/0011 records; zero in all saves | u8 x4 | likely |
| cartridge SRAM | 0143 | 4 | record 3 pending flags | Pending-announcement flags (0x80) and values for the 0012/0013 records; zero in all saves | u8 x4 | likely |
| cartridge SRAM | 0147 | 12 | match scores, type A | Live scores of the four players in the type A match being played, in hundreds of points (example: 25000 each, as on the continue screen) | 3-byte BCD x4, high byte first | confirmed |
| cartridge SRAM | 0153 | 4 | match state, type A | Four bytes of match state from RAM 012F-0132 (probably round/wind data); zero in the observed matches | u8 x4 | guessed |
| cartridge SRAM | 0157 | 1 | match byte, type A | One byte from RAM 04A6 (not identified); zero in the observed matches | u8 | guessed |
| cartridge SRAM | 0158 | 1 | unknown | No access found; zero in every save | - | likely |
| cartridge SRAM | 0159 | 12 | match scores, type B | Same as 0147 for match type B; zero in all saves | 3-byte BCD x4 | likely |
| cartridge SRAM | 0165 | 4 | match state, type B | Same as 0153 for match type B; zero in all saves | u8 x4 | guessed |
| cartridge SRAM | 0169 | 2 | match bytes, type B | First byte as 0157 for match type B; the second byte's use was not seen | u8 | guessed |
| cartridge SRAM | 016B | 2 | match byte from RAM 014D | One byte per match type from RAM 014D (not identified); zero in all saves | u8 x2 | guessed |
| cartridge SRAM | 016D | 2 | value pair 016D | Two values written and read by one menu (not identified) | u8 x2 | guessed |
| cartridge SRAM | 016F | 1 | flag 016F | Set to 0x80 and cleared around a match start (not identified) | u8 flag | guessed |
| cartridge SRAM | 0170 | 1 | seat value | A random seat value 0-3 dealt into the next match setup (middle opponent slot) | u8 | likely |
| cartridge SRAM | 0171 | 6 | opponent data, type A | Five bytes from RAM 0162-0166 plus one from RAM 04E6, saved per match type (not identified); zero in all saves | u8 x6 | guessed |
| cartridge SRAM | 0177 | 6 | opponent data, type B | Same as 0171 for match type B; zero in all saves | u8 x6 | guessed |
| cartridge SRAM | 017D | 131 | unknown | No access found; zero in every save | - | likely |
| cartridge SRAM | 0200 | 256 | work memory (task slots) | Not save data: four 64-byte slots where the game parks running tasks | - | confirmed |
| cartridge SRAM | 0300 | 2048 | work memory (screen backup) | Not save data: copy of the background tile map kept while a window is open; 0340-04FF is also cleared at power-on | - | confirmed |
| cartridge SRAM | 0B00 | 256 | work memory (sprite backup) | Not save data: copy of the sprite table (RAM 0880-097F) | - | confirmed |
| cartridge SRAM | 0C00 | 1 | suspend valid, type A | 1 = a suspended type A hand exists; drives the continue offer (続きから) | u8 | confirmed |
| cartridge SRAM | 0C01 | 1 | game step at suspend | Game sequence step when the hand was saved (RAM 0480); 4 while a hand is in progress, 0 before the deal. The continue screen checks values 0, 4, 14h, 18h | u8 | confirmed |
| cartridge SRAM | 0C02 | 3 | opponents | The three computer opponents of the match (RAM 0491-0493, from the chosen opponents at RAM 012A-012C); the continue screen names three pros | u8 ids x3 | confirmed |
| cartridge SRAM | 0C05 | 1 | random value 1 | Random 0-3 drawn when the hand starts (RAM 04B0; probably the dice or start seat) | u8 | likely |
| cartridge SRAM | 0C06 | 1 | random value 2 | Random 0-3 drawn when the hand starts (RAM 04B2); in replay mode restored from RAM 077B instead | u8 | likely |
| cartridge SRAM | 0C07 | 4 | seat order | Seating order: 0,1,2,3 shuffled by 64 random swaps (RAM 0494-0497); a fresh shuffle each hand | u8 x4 permutation | confirmed |
| cartridge SRAM | 0C0B | 1 | match byte (RAM 012E) | Match setting from RAM 012E (not identified) | u8 | guessed |
| cartridge SRAM | 0C0C | 1 | match type | Match type of the suspended hand (RAM 0122: 0 = type A); selects slot 0C00/0F00/1E00 | u8 | confirmed |
| cartridge SRAM | 0C0D | 12 | scores at hand start | Four players scores when the hand began, in hundreds of points (example: 25000 each) | 3-byte BCD x4, high byte first | confirmed |
| cartridge SRAM | 0C19 | 3 | round bytes | Three bytes from RAM 0127-0129 (probably round, dealer-repeat and deposit counts); zero in the observed matches | u8 x3 | guessed |
| cartridge SRAM | 0C1C | 1 | hand byte (RAM 0484) | Hand state from RAM 0484 (not identified); zero in the observed matches | u8 | guessed |
| cartridge SRAM | 0C1D | 2 | hand bytes (RAM 048A) | Hand state from RAM 048A-048B (not identified); zero in the observed matches | u8 x2 | guessed |
| cartridge SRAM | 0C1F | 1 | hand byte (RAM 04A6) | Hand state from RAM 04A6 (not identified); zero in the observed matches | u8 | guessed |
| cartridge SRAM | 0C20 | 1 | hand byte (RAM 04EA) | Hand state from RAM 04EA (not identified); zero in the observed matches | u8 | guessed |
| cartridge SRAM | 0C21 | 4 | hand bytes (RAM 012F) | Hand state from RAM 012F-0132 (not identified); zero in the observed matches | u8 x4 | guessed |
| cartridge SRAM | 0C25 | 1 | hand byte (RAM 04E9) | Hand state from RAM 04E9 (not identified); zero in the observed matches | u8 | guessed |
| cartridge SRAM | 0C26 | 136 | tile wall | All 136 tiles of the hand in shuffled draw order. Codes 01-09, 11-19, 21-29 are the three suits 1-9, 31-37 the honour tiles; each code appears 4 times | u8 tile codes | confirmed |
| cartridge SRAM | 0CAE | 1 | wall end mark | Always FF, ends the wall | u8 0xFF | confirmed |
| cartridge SRAM | 0CAF | 593 | turn log | Log of the turns played since the hand started: 8-byte records back to back (first record usually 07 02 02 00..., later ones 07 02 0D 80... with occasional 00 FF 0D 80...), ended by FF FF; the rest of the slot is zero. Replayed on continue to rebuild the hand. Record bytes are game values from RAM 041D, 0418, 0415, 04E6, 042F, 0416, 014B, 014C (meaning of each not identified) | u8 x8 per record, FFFF end | confirmed |
| cartridge SRAM | 0F00 | 768 | suspend slot, type B | Same layout as 0C00-0EFF for a type B match; empty in every save | as 0C00 | likely |
| cartridge SRAM | 1200 | 3072 | kept hands 1-4 | Four kept-hand copies of 0x300 bytes each (1200, 1500, 1800, 1B00): a whole suspend slot copied when the player keeps a hand under a title (see 0079/007D); replayed later. Empty in every save | 4 x suspend-slot layout | likely |
| cartridge SRAM | 1E00 | 512 | replay slot | Suspend slot used while a kept hand is being replayed (RAM 0123 set). Only 0x200 bytes fit before the chip end; the turn log is never written here (append skips replay mode) | suspend-slot layout (truncated) | likely |
| cartridge SRAM | 2000 | 24576 | outside the chip | The cartridge has 8 KB of save memory; bytes past 1FFF are not on the chip (the file is padded) | - | confirmed |
| built-in EEPROM | 0000 | 128 | console owner data | Not written by this game: the console owner profile; identical in the blank and in every save | - | confirmed |

## Saved fields (69)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0367 | 1 | tile_wall | code 4000:a652 (shuffle), 6000:2dcc table entry 17; earlier per-byte split of 0367-03EF kept as rows but DISPROVEN below | 5 |
| 0x0368 | 1 | sram_0c27 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 3 |
| 0x0369-037f | 23 | sram_0c28 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x0380 | 1 | sram_0c3f | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 56 |
| 0x0381 | 1 | sram_0c40 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 47 |
| 0x0382-0383 | 2 | sram_0c41 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 31 |
| 0x0384-0385 | 2 | sram_0c43 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 28 |
| 0x0386 | 1 | sram_0c45 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 17 |
| 0x0387 | 1 | sram_0c46 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 13 |
| 0x0388 | 1 | sram_0c47 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 23 |
| 0x0389 | 1 | sram_0c48 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 10 |
| 0x038a-038b | 2 | sram_0c49 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 10 |
| 0x038c-038d | 2 | sram_0c4b | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 8 |
| 0x038e-038f | 2 | sram_0c4d | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 4 |
| 0x0390 | 1 | sram_0c4f | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 5 |
| 0x0391 | 1 | sram_0c50 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 7 |
| 0x0392 | 1 | sram_0c51 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 4 |
| 0x0393 | 1 | sram_0c52 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 8 |
| 0x0394-0395 | 2 | sram_0c53 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 6 |
| 0x0396-0397 | 2 | sram_0c55 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 17 |
| 0x0398-039a | 3 | sram_0c57 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x039b | 1 | sram_0c5a | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 4 |
| 0x039c-03ab | 16 | sram_0c5b | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x03ac | 1 | sram_0c6b | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 4 |
| 0x03ad-03af | 3 | sram_0c6c | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x03b0 | 1 | sram_0c6f | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 3 |
| 0x03b1 | 1 | sram_0c70 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x03b2 | 1 | sram_0c71 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 4 |
| 0x03b3-03b4 | 2 | sram_0c72 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x03b5 | 1 | sram_0c74 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x03b6-03b8 | 3 | sram_0c75 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x03b9 | 1 | sram_0c78 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x03ba-03e5 | 44 | sram_0c79 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x03e6 | 1 | sram_0ca5 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x03e7-03ef | 9 | sram_0ca6 | earlier writers write RAM 0480+ with base register 0100 (e.g. 4000:09a9 INC [BX+380] = RAM 0480), not this byte | 2 |
| 0x1800-1941 | 322 | sram_0301 | code 4000:a38a/a39b (screen backup) | 6 |
| 0x1942-1943 | 2 | sram_0443 | code 4000:a38a/a39b (screen backup) | 5 |
| 0x1944-198e | 75 | sram_0445 | code 4000:a38a/a39b (screen backup) | 5 |
| 0x03f0-03f7 | 8 | player_name | code 4000:1a4a write to SRAM, 4000:0c03/4000:282e load | name entry screen |
| 0x0120 | 1 | player_level | code 6000:19ec | level-up logic |
| 0x0121 | 1 | level_progress | code 6000:19f3 | - |
| 0x012d | 1 | option_014 | code 6000:19fa; 4000:0997 load | - |
| 0x0480 | 1 | game_step | code 6000:2e15 table entry 0; writers 4000:09a9, 4000:0b38 etc. | 4000:07ac..4000:30f1 (many) |
| 0x0491-0493 | 3 | opponents | save table entry 1 | 4000:3193-31a4 (from RAM 012A-012C) |
| 0x04b0 | 1 | hand_random_1 | code 4000:324e | 4000:30f1 (random) |
| 0x04b2 | 1 | hand_random_2 | code 4000:3257 | 4000:30f1 (random), 4000:326e |
| 0x0494-0497 | 4 | seat_order | code 4000:3205-3245 shuffle | 4000:30f1 |
| 0x0122 | 1 | match_type | code 6000:2dcc | menu |
| 0x0123 | 1 | replay_mode | code 6000:2dd1, 4000:7dd5 | menu |
| 0x019b-01a6 | 12 | player_scores | code 4000:31a8-31b2 init 25000; 6000:2bdf | 4000:31a8 (init), scoring routines (not traced) |
| 0x0486 | 1 | menu_choice | code 4000:0fe2/0fe9, load 4000:0c35 | menu |
| 0x075d-076c | 16 | kept_hand_title | code 4000:4e44-4e79 | name entry |
| 0x0122 | 1 | match_type | code 6000:2dcc/2e2f + every per-type branch | menu (match setup) |
| 0x0123 | 1 | replay_mode | code 6000:2dd1, 4000:7dd5, 6000:2bbf guards | menu (kept-hand replay) |
| 0x014D | 1 | match_extra_byte | code 6000:2d04-2d07 save, 6000:2c75-2c80 load | - |
| 0x0162-0166 | 5 | opponent_bytes | code 6000:2d10-2d3e save, 6000:2c89-2cb7 load | - |
| 0x018A-0191 | 8 | hand_end_block | code 6000:2d7c-2d8b save, 6000:2d8e load | hand-end logic (not traced) |
| 0x0127-0129 | 3 | round_state | code snapshot table entries 8-10 | round logic (not traced) |
| 0x012E | 1 | match_setting | code snapshot table entry 5 | match setup (not traced) |
| 0x012F-0132 | 4 | hand_state_012f | code snapshot entry 15; 6000:2bbf/2c19/2cbc | hand logic (not traced) |
| 0x0484 | 1 | hand_state_0484 | code snapshot table entry 11 | hand logic (not traced) |
| 0x048A-048B | 2 | hand_state_048a | code snapshot table entry 12 | hand logic (not traced) |
| 0x04A6 | 1 | hand_state_04a6 | code snapshot entry 13; 6000:2bbf/2c19 | hand logic (not traced) |
| 0x04E6 | 1 | hand_state_04e6 | code 6000:2d5b-2d6f; 4000:7dd5 | hand/turn logic (not traced) |
| 0x04E9 | 1 | hand_state_04e9 | code snapshot table entry 16 | hand logic (not traced) |
| 0x04EA | 1 | hand_state_04ea | code snapshot table entry 14 | hand logic (not traced) |
| 0x03F0-03F7 | 8 | player_name_codes | code 4000:1a35 | name entry screen |
| ROM5000:F1F0 | 72 | snapshot_table | ROM bytes verified against code + boot-time reads | - |
| ROM5000:EED8 | 136 | wall_tile_table | ROM histogram 34x4; code 4000:a652 | - |

## Game code that changes saved values (66)

| Address | Name | Updates |
|---|---|---|
| 4000:01d0 | add_to_sram_0c3f *(guessed)* | sram_0c3f |
| 4000:02b9 | add_to_sram_0c3f *(guessed)* | sram_0c3f |
| 4000:039e | add_to_sram_0c3f *(guessed)* | sram_0c3f |
| 4000:0487 | add_to_sram_0c3f *(guessed)* | sram_0c3f |
| 4000:07ac | writes_6_vars_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c41, sram_0c43, sram_0c52, sram_0c53 |
| 4000:090d | add_sub_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c41, sram_0c43, sram_0c52 |
| 4000:094a | writes_8_vars_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c47, sram_0c49, sram_0c4b, sram_0c4d, sram_0c55, sram_0c5a |
| 4000:09b4 | add_sub_sram_0c41_etc *(guessed)* | sram_0c41, sram_0c43 |
| 4000:0ad1 | add_sub_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c4b, sram_0c4d, sram_0c5a |
| 4000:0b3d | writes_6_vars_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c41, sram_0c45, sram_0c47, sram_0c48 |
| 4000:0ecc | writes_6_vars_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c41, sram_0c43, sram_0c45, sram_0c47 |
| 4000:147f | add_to_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c45, sram_0c49 |
| 4000:14fa | add_sub_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c41, sram_0c45, sram_0c49 |
| 4000:173e | writes_8_vars_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c43, sram_0c45, sram_0c46, sram_0c47, sram_0c48, sram_0c49 |
| 4000:17bc | writes_7_vars_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c41, sram_0c45, sram_0c46, sram_0c47, sram_0c49 |
| 4000:1b2c | set_sram_0c45_const *(guessed)* | sram_0c45 |
| 4000:1b78 | add_sub_sram_0c43_etc *(guessed)* | sram_0c43, sram_0c48 |
| 4000:1ba7 | add_to_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c45, sram_0c46, sram_0c4f, sram_0c55 |
| 4000:1c62 | writes_7_vars_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c45, sram_0c45_work, sram_0c46, sram_0c4f, sram_0c50, sram_0c55 |
| 4000:280a | add_to_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c45 |
| 4000:2883 | add_sub_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c41, sram_0c45, sram_0c46 |
| 4000:2b30 | add_to_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c41, sram_0c45_work |
| 4000:2c0b | sub_from_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c41 |
| 4000:2e79 | add_to_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40 |
| 4000:2e9a | add_to_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c71_work |
| 4000:30f1 | writes_11_vars_sram_0c3f_etc *(guessed)* | sram_0c3f, sram_0c40, sram_0c48, sram_0c50, sram_0c51, sram_0c52, sram_0c53, sram_0c55, sram_0c6b, sram_0c6f, sram_0c71 |
| 4000:9b70 | add_to_sram_0c55 *(guessed)* | sram_0c55 |
| 4000:9c40 | write_sram_0301_etc *(guessed)* | sram_0301, sram_0443, sram_0445 |
| 4000:9c79 | write_sram_0301_etc *(guessed)* | sram_0301, sram_0445 |
| 4000:9cc3 | rng_step | - |
| 4000:9cde | memset_ds | -, sram_0c26, sram_0c27, sram_0c28, sram_0c3f, sram_0c40, sram_0c41, sram_0c43, sram_0c45, sram_0c45_work, sram_0c46, sram_0c47, sram_0c48, sram_0c49, sram_0c4b, sram_0c4d, sram_0c4f, sram_0c50, sram_0c51, sram_0c52, sra |
| 4000:a652 | shuffle_wall | sram_0c26, sram_0c27 |
| 6000:0030 | add_to_sram_0c41_etc *(guessed)* | sram_0301, sram_0443, sram_0445, sram_0c41, sram_0c53 |
| 6000:0087 | add_to_sram_0c41 *(guessed)* | sram_0c41 |
| 6000:00c9 | add_to_sram_0c41_etc *(guessed)* | sram_0c41, sram_0c43, sram_0c47, sram_0c55 |
| 6000:120f | write_sram_0301_etc *(guessed)* | sram_0301, sram_0443, sram_0445 |
| 6000:12ee | write_sram_0443 *(guessed)* | sram_0443 |
| 6000:152e | write_sram_0301 *(guessed)* | sram_0301 |
| 6000:2e2f | restore_hand_snapshot | sram_0c26, sram_0c27, sram_0c28, sram_0c3f, sram_0c40, sram_0c41, sram_0c43, sram_0c45, sram_0c46, sram_0c47, sram_0c48, sram_0c49, sram_0c4b, sram_0c4d, sram_0c4f, sram_0c50, sram_0c51, sram_0c52, sram_0c53, sram_0c55,  |
| 6000:4036 | load_sram_0301_etc_from_rom *(guessed)* | sram_0301, sram_0443, sram_0445 |
| 4000:009a | boot_check_magic | wipes SRAM 0000-1FFF when magic missing |
| 4000:010c | save_wipe | SRAM 0000-1FFF = 0 |
| 4000:0bef | poweron_load_profile | RAM 03F0 (name),  0120,  0121,  012D,  0486,  07E8 |
| 4000:1a35 | store_name_new_player | SRAM 0002-0009 (FFFF->0); new player: magic,  0014=7,  0015=1,  0019=1,  0079-007C=2 |
| 6000:19df | store_level_records | SRAM 000A/000B/0014; pending best 0139/013C; pending rec2/rec3 013F/0143; streak 0122 |
| 6000:22e8 | tip_mark_seen | SRAM 0015+n-1 = 1 |
| 6000:22f8 | tip_test_unseen | carry = page unseen |
| 6000:2b57 | turn_clear | SRAM 0125/0126 = 0 (guarded by 0123/07EA/07E8) |
| 6000:2b7f | turn_inc | SRAM 0125/0126 BCD +1 (DAA; same guards) |
| 6000:2bac | turn_read | CL = SRAM 0125/0126 |
| 6000:2bbf | match_save_scores | SRAM 0147-0157/0159-0169: 6 words RAM 019B,  2 words RAM 012F,  byte RAM 04A6 (guarded) |
| 6000:2c19 | match_load_scores | RAM 019B/012F/04A6/014D/0162-0166/04E6 |
| 6000:2cbc | match_save_extra | SRAM 0153/0165 (RAM 012F),  0157 (RAM 04A6),  016B (RAM 014D),  0171 (RAM 0162-0166, 04E6) |
| 6000:2d43 | match_save_block | SRAM 0137/0138 (RAM 04E6); SRAM 0127/012F (4 words RAM 018A) |
| 6000:2dcc | snapshot_save | slot flag = 1; slot+1.. = 18 RAM pieces via ROM 5000:F1F0 |
| 6000:2e2f | snapshot_restore | 17 RAM pieces (skips game step) |
| 6000:2e88 | kept_hand_load | 17 RAM pieces from kept slot+2 (1202/1502/1802/1B02) |
| 6000:2827 | kept_hand_copy | SRAM 1200/1500/1800/1B00 = 0x300 bytes of slot 0C00/0F00 |
| 4000:4e44 | kept_title_store | SRAM 007D+16*slot (8 chars,  FFFF->0); SRAM 0079+slot = 1 |
| 4000:9d08 | suspend_slot_clear | SRAM 0C00-0EFF or 0F00-11FF = 0 (0x180 words) |
| 4000:7dd5 | turn_log_append | 8 bytes at SRAM [RAM 07EC] + FFFF after; pointer += 8 |
| 4000:7e36 | turn_log_replay_read | RAM 041D.. &lt;- record at [RAM 07EC]; pointer += 8; FFFF ends (clears 07E8/07EB) |
| 4000:36b1 | turn_log_init | SRAM16[RAM 07EC] = 0xFFFF (empty log at hand setup) |
| 4000:a652 | shuffle_wall | RAM 0367-03EE = random permutation of 0-135 mapped via ROM 5000:EED8; RAM 03EF = FF |
| 4000:30f1 | hand_setup | RAM opponents/seats/scores/randoms; calls clear + snapshot |
| 4000:9cc3 | rng_step | RAM 0124 += port 0x92 + port 0x02 low byte; returns it |
