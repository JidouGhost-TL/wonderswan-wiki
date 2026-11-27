---
id: super-robot-taisen-compact-2-dai-1-bu-chijou-gekidou-hen-save-map
title: "Super Robot Taisen Compact 2 Dai-1-bu: Chijou Gekidou Hen — Save map"
sidebar_label: "Save map"
slug: /titles/super-robot-taisen-compact-2-dai-1-bu-chijou-gekidou-hen-save-map
---

# Super Robot Taisen Compact 2 Dai-1-bu: Chijou Gekidou Hen: save map

Part of [Super Robot Taisen Compact 2 Dai-1-bu: Chijou Gekidou Hen](/titles/super-robot-taisen-compact-2-dai-1-bu-chijou-gekidou-hen#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/super-robot-taisen-compact-2-dai-1-bu-chijou-gekidou-hen/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/super-robot-taisen-compact-2-dai-1-bu-chijou-gekidou-hen/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/super-robot-taisen-compact-2-dai-1-bu-chijou-gekidou-hen/super-robot-taisen-compact-2-dai-1-bu-chijou-gekidou-hen.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (69 fields, 20 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 16458 | work memory | Live game state kept in battery memory (map, unit, pilot and item tables, names). The save slots are copies of parts of it; it is not a save by itself | mixed | confirmed |
| cartridge SRAM | 404A | 2 | signature | Save-area signature, value 007B. If this or its copy at 7D84 is wrong, or the area checksum fails, the game rewrites all slots to empty at power-on | u16le | confirmed |
| cartridge SRAM | 404C | 2 | area checksum | Checksum of the whole save area 404E-7D7D: 16-bit sum of little-endian words, carry dropped. Copy at 7D86 | u16le sum16 | confirmed |
| cartridge SRAM | 404E | 4 | battle save: money | Money (funds) at the time of the battle-map save, cap 9999999 | u32le | confirmed |
| cartridge SRAM | 4052 | 4 | battle save: counter | Second 32-bit counter, cleared with money at new game; 0 here | u32le | guessed |
| cartridge SRAM | 4056 | 4 | battle save: battle values | Two 16-bit battle values, restored on Continue | u16le x2 | guessed |
| cartridge SRAM | 405A | 2 | battle save: battle value | Battle value restored on Continue | u16le | guessed |
| cartridge SRAM | 405C | 2 | battle save: battle mode flags | Battle mode bits; the loader sets bit 0400 when resuming | u16le bitflags | guessed |
| cartridge SRAM | 405E | 2 | battle save: battle value | Battle value restored on Continue | u16le | guessed |
| cartridge SRAM | 4060 | 32 | battle save: battle work block | 32-byte battle work block (phase/map state); byte 4074 = 3 here | bytes | guessed |
| cartridge SRAM | 4080 | 1 | battle save: cursor row | Map cursor row (Y) when saved | u8 | confirmed |
| cartridge SRAM | 4081 | 1 | battle save: cursor column | Map cursor column (X) when saved | u8 | confirmed |
| cartridge SRAM | 4082 | 12 | battle save: battle values | Six 16-bit battle values restored on Continue | u16le x6 | guessed |
| cartridge SRAM | 408E | 2 | battle save: total turns | Total turns; the screen shows this value plus 1 | u16le | confirmed |
| cartridge SRAM | 4090 | 32 | battle save: story progress | Story progress: first byte is the scene index, the word at +2 counts cleared maps (bit flags); read to show the scene/stage on the save list; all zero on the first map | bytes | likely |
| cartridge SRAM | 40B0 | 16 | battle save: owner name | Owner name copied from the console owner profile (codes A=0B to Z=24), zero-padded | console name codes | confirmed |
| cartridge SRAM | 40C0 | 2 | battle save: owner birth year | Owner birth year from the console profile, converted from BCD (0 when not set) | u16le | confirmed |
| cartridge SRAM | 40C2 | 1 | battle save: owner birth month | Owner birth month from the console profile | u8 | confirmed |
| cartridge SRAM | 40C3 | 1 | battle save: owner birth day | Owner birth day from the console profile | u8 | confirmed |
| cartridge SRAM | 40C4 | 1 | battle save: owner sex | Owner sex from the console profile | u8 | confirmed |
| cartridge SRAM | 40C5 | 1 | battle save: owner blood type | Owner blood type from the console profile | u8 | confirmed |
| cartridge SRAM | 40C6 | 3132 | battle save: units on the map | 54 records of 58 bytes, one per unit on the battle map: +0 side (00 player, 09 enemy), +1 flags (80 present, 30 set after the unit has moved), +6 unit type, +9 index, +A pilot, +C moves left this turn, +11 column, +12 row, +13 HP, +15 EN, +17 max HP, +19 max EN (u16le); unused records are zero/type FF | records | likely |
| cartridge SRAM | 4D02 | 896 | battle save: pilots on the map | 64 records of 14 bytes for the pilots on the battle map (+2 pilot id, +4 u16 value, +8 spirit-points-like value, +B second copy of it cleared after acting) | records | guessed |
| cartridge SRAM | 5082 | 1870 | battle save: unit table | 110 unit (robot) records of 17 bytes: +0 flags (bit0 in your army), +1 index, +2 unit type, +A assigned pilot (FF none), +B..+F parts (FF none), +10 story-group mask | records | likely |
| cartridge SRAM | 57D0 | 819 | battle save: pilot table | 91 pilot records of 9 bytes: +0 flag, +1 unit ridden (u16le, FFFF none), +3 pilot id, +4 points (u16le), +8 availability flag | records | likely |
| cartridge SRAM | 5B03 | 896 | battle save: word table | 448 16-bit values (probably upgrade or growth data) | u16le x448 | guessed |
| cartridge SRAM | 5E83 | 20 | battle save: item stock | 20 small counters (probably part stock); all zero here | u8 x20 | guessed |
| cartridge SRAM | 5E97 | 136 | battle save: names | Text strings in the game's own character codes, FF-terminated (the protagonist and other entered names) | game text codes | likely |
| cartridge SRAM | 5F1F | 1 | battle save: story group flags | Story-route / party-group flags (1 at new game) | u8 bitflags | likely |
| cartridge SRAM | 5F20 | 2 | battle save: marker | Battle save in use: 007B = valid, FFFF = empty. The title menu only offers Continue when this is valid and the checksum matches | u16le | confirmed |
| cartridge SRAM | 5F22 | 2 | battle save: checksum | Battle save checksum: 16-bit sum of little-endian words over 404E-5F1D (the last 2 data bytes are not covered) | u16le sum16 | confirmed |
| cartridge SRAM | 5F24 | 4 | Data 1: money | Money (funds) shown on the save list | u32le | likely |
| cartridge SRAM | 5F28 | 4 | Data 1: counter | Second 32-bit counter | u32le | guessed |
| cartridge SRAM | 5F2C | 2 | Data 1: total turns | Total turns; the screen shows this value plus 1 | u16le | likely |
| cartridge SRAM | 5F2E | 32 | Data 1: story progress | Story progress block (scene index, cleared-map flags) | bytes | likely |
| cartridge SRAM | 5F4E | 16 | Data 1: owner name | Owner name from the console profile | console name codes | likely |
| cartridge SRAM | 5F5E | 6 | Data 1: owner birthday, sex, blood type | Birth year (u16le), month, day, sex, blood type from the console profile | u16le+u8x4 | likely |
| cartridge SRAM | 5F64 | 1870 | Data 1: unit table | 110 unit records of 17 bytes (same layout as the battle save) | records | likely |
| cartridge SRAM | 66B2 | 819 | Data 1: pilot table | 91 pilot records of 9 bytes | records | likely |
| cartridge SRAM | 69E5 | 896 | Data 1: word table | 448 16-bit values | u16le x448 | guessed |
| cartridge SRAM | 6D65 | 20 | Data 1: item stock | 20 small counters | u8 x20 | guessed |
| cartridge SRAM | 6D79 | 136 | Data 1: names | Name strings in game text codes | game text codes | likely |
| cartridge SRAM | 6E01 | 1 | Data 1: story group flags | Story-route / party-group flags | u8 bitflags | likely |
| cartridge SRAM | 6E02 | 2 | Data 1: marker | Slot in use: 007B = saved, FFFF = empty | u16le | likely |
| cartridge SRAM | 6E04 | 2 | Data 1: checksum | 16-bit sum of little-endian words over the first ED0h bytes of the slot (last 0Eh data bytes not covered) | u16le sum16 | likely |
| cartridge SRAM | 6E06 | 4 | Data 2: money | Money (funds) shown on the save list | u32le | likely |
| cartridge SRAM | 6E0A | 4 | Data 2: counter | Second 32-bit counter | u32le | guessed |
| cartridge SRAM | 6E0E | 2 | Data 2: total turns | Total turns; the screen shows this value plus 1 | u16le | likely |
| cartridge SRAM | 6E10 | 32 | Data 2: story progress | Story progress block (scene index, cleared-map flags) | bytes | likely |
| cartridge SRAM | 6E30 | 16 | Data 2: owner name | Owner name from the console profile | console name codes | likely |
| cartridge SRAM | 6E40 | 6 | Data 2: owner birthday, sex, blood type | Birth year (u16le), month, day, sex, blood type from the console profile | u16le+u8x4 | likely |
| cartridge SRAM | 6E46 | 1870 | Data 2: unit table | 110 unit records of 17 bytes (same layout as the battle save) | records | likely |
| cartridge SRAM | 7594 | 819 | Data 2: pilot table | 91 pilot records of 9 bytes | records | likely |
| cartridge SRAM | 78C7 | 896 | Data 2: word table | 448 16-bit values | u16le x448 | guessed |
| cartridge SRAM | 7C47 | 20 | Data 2: item stock | 20 small counters | u8 x20 | guessed |
| cartridge SRAM | 7C5B | 136 | Data 2: names | Name strings in game text codes | game text codes | likely |
| cartridge SRAM | 7CE3 | 1 | Data 2: story group flags | Story-route / party-group flags | u8 bitflags | likely |
| cartridge SRAM | 7CE4 | 2 | Data 2: marker | Slot in use: 007B = saved, FFFF = empty | u16le | likely |
| cartridge SRAM | 7CE6 | 2 | Data 2: checksum | 16-bit sum of little-endian words over the first ED0h bytes of the slot (last 0Eh data bytes not covered) | u16le sum16 | likely |
| cartridge SRAM | 7CE8 | 39 | record 1 (carry-over) | Small record: 26 bytes copied from the names area (work memory 1CFF) + 9 packed bytes from RAM 0923 at +1A, marker 007B/FFFF at +23, word sum of +00..+21 at +25. The extra title-menu entry is only offered when one is valid. Probably finished-game data passed on to the next part; empty in all saves | mixed | guessed |
| cartridge SRAM | 7D0F | 39 | record 2 (carry-over) | Small record: 26 bytes copied from the names area (work memory 1CFF) + 9 packed bytes from RAM 0923 at +1A, marker 007B/FFFF at +23, word sum of +00..+21 at +25. The extra title-menu entry is only offered when one is valid. Probably finished-game data passed on to the next part; empty in all saves | mixed | guessed |
| cartridge SRAM | 7D36 | 39 | record 3 (carry-over) | Small record: 26 bytes copied from the names area (work memory 1CFF) + 9 packed bytes from RAM 0923 at +1A, marker 007B/FFFF at +23, word sum of +00..+21 at +25. The extra title-menu entry is only offered when one is valid. Probably finished-game data passed on to the next part; empty in all saves | mixed | guessed |
| cartridge SRAM | 7D5D | 39 | record 4 (carry-over) | Small record: 26 bytes copied from the names area (work memory 1CFF) + 9 packed bytes from RAM 0923 at +1A, marker 007B/FFFF at +23, word sum of +00..+21 at +25. The extra title-menu entry is only offered when one is valid. Probably finished-game data passed on to the next part; empty in all saves | mixed | guessed |
| cartridge SRAM | 7D84 | 2 | signature copy | Copy of the signature 007B | u16le | confirmed |
| cartridge SRAM | 7D86 | 2 | area checksum copy | Copy of the area checksum at 404C | u16le sum16 | confirmed |
| cartridge SRAM | 7D88 | 632 | unused | Not written by the game (zero in every save) | - | confirmed |
| built-in EEPROM | 0060 | 16 | owner name (not save data) | Console owner name in console memory; the game only reads it (codes A=0B to Z=24) and never writes it | console format | confirmed |
| built-in EEPROM | 0000 | 96 | console memory before profile (not save data) | Console memory the game does not use for saves | console format | confirmed |
| built-in EEPROM | 0070 | 16 | console profile remainder (not save data) | Birthday/sex/blood-type profile area the game reads at new game (defaults to 0 when unset) | console format | likely |

## Saved fields (4)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| sram:404a | 2 | save_signature | code d000:adfe | d000:adfe |
| sram:404c | 2 | area_sum | code d000:af68; recomputed on all 112 saves | d000:a5e8, c000:282a, d000:adfe |
| sram:5f20 | 2 | battle_save_marker | code d000:af08; diff FFFF->007B on save | d000:a5e8 (slot 0); d000:adfe (FFFF) |
| sram:5f22 | 2 | battle_save_sum | code d000:af68; recomputed on both battle saves | d000:a5e8 |

## Game code that changes saved values (36)

| Address | Name | Updates |
|---|---|---|
| d000:a36e | save_battle | sram 4056-408d,  40c6-5081 (battle save) then calls d000:a5e8 slot 0 |
| d000:a5e8 | save_slot | slot fields (tables d000:a2fc-a357),  slot sum (a2ee),  marker (a2e0),  area sum 404c/7d86 |
| d000:af68 | checksum | (returns sum) |
| d000:af08 | slot_valid | (returns 0/ffff) |
| d000:adfe | poweron_check | rebuilds area (a36e,  a5e8 x4 incl. stray AX=3,  c000:282a x4,  all markers ffff,  signature,  sums) when invalid |
| d000:a8ca | load_battle | ram 096c/096e/0248/024a(+0400)/0242/08da/02fb/02fc/0179-0184; sram 2279/2eb5; then d000:ab56(0) |
| d000:ab56 | load_slot | ram 0244/0968/0240/08fa/0938/0948-094d/095d and work tables |
| c000:282a | save_carryover | sram 7ce8+27*n records (26+9 bytes),  marker,  sum,  area sum |
| c000:27a2 | carry_area_checksum | (returns sum) |
| c000:2740 | carry_valid | (returns valid?) |
| c000:28bb | unpack_carryover_a | ram (turns?) |
| c000:28dc | unpack_carryover_b | ram (money?) |
| d000:9cee | read_owner_profile | ram 0938-094d; clears 0240/0244/0968/096c/096e |
| d000:9f4c | read_console_profile | (returns profile field) |
| d000:94a2 | new_game_init | 095d=1; clears 0240/0244/0968/096c/096e/0938/0948-094d |
| d000:058b | data_save_menu | calls d000:a5e8(091d+1) on confirm; save list via b1b4 |
| d000:b026 | story_progress_text | (returns scene/stage for display) |
| d000:b0ce | print_turns | (screen) |
| d000:b1b4 | save_list_entry | (screen) |
| d000:b13e | save_list | (screen) |
| e000:f0ac | continue_entry | calls d000:a8ca when slot 0 valid |
| e000:efed | continue_go | calls d000:a8ca |
| 5000:182b | map_menu_save | calls d000:a36e on yes |
| 5000:7834 | cursor_to_unit | ram 02fb/02fc |
| f000:5136 | map_unit_ptr | (returns SRAM pointer) |
| f000:51b0 | map_pilot_ptr | (returns SRAM pointer) |
| f000:517c | unit_ptr | (returns SRAM pointer) |
| f000:51dc | pilot_ptr | (returns SRAM pointer) |
| f000:51f4 | word_ptr | (returns SRAM pointer) |
| f000:520a | item_ptr | (returns SRAM pointer) |
| f000:87cb | add_money | ram 0244/0246 clamp 9999999 |
| d000:c8f1 | carry_turns_a | ram 0240 = 047f & 3ff; prints +1 |
| d000:c909 | carry_turns_b | ram 0240 = 047f & 3ff |
| d000:8694 | unit_stats_clear | zeroes map-unit +13/+15/+17/+19 |
| c000:1085 | battle_coord_use | (uses unit coords) |
| c000:117f | battle_coord_use2 | (uses unit coords) |
