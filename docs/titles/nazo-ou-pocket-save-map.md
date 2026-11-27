---
id: nazo-ou-pocket-save-map
title: "Nazo-Ou Pocket — Save map"
sidebar_label: "Save map"
slug: /titles/nazo-ou-pocket-save-map
---

# Nazo-Ou Pocket: save map

Part of [Nazo-Ou Pocket](/titles/nazo-ou-pocket#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/nazo-ou-pocket/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/nazo-ou-pocket/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/nazo-ou-pocket/nazo-ou-pocket.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: questions_seen (field 43), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (48 fields, 14 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x0000 | 0x2 | hp | Current life points (生), the first number of 生 50/50 | u16le | confirmed |
| cartridge EEPROM | 0x0002 | 0x2 | hp max | Maximum life points (second number of 生 50/50); a new game sets 50 | u16le | confirmed |
| cartridge EEPROM | 0x0004 | 0x2 | map id | Current map/room number; on loading it looks up the start point | u16le | likely |
| cartridge EEPROM | 0x0006 | 0x2 | area id | Area/scene number; on loading, its low 5 bits pick the entry scene from a table | u16le | likely |
| cartridge EEPROM | 0x0008 | 0x2 | map state | Small map state value (0-3) set when entering/leaving places | u16le | guessed |
| cartridge EEPROM | 0x000a | 0x2 | flags 12a | Bit flags tested and set with per-place masks (probably places opened/visited) | bitflags | guessed |
| cartridge EEPROM | 0x000c | 0x2 | flags 7c4 | Bit flags set during map events | bitflags | guessed |
| cartridge EEPROM | 0x000e | 0x2 | flag 130 | On/off flag set together with map_state | u16le | guessed |
| cartridge EEPROM | 0x0010 | 0x2 | flags 7b2 | Two-bit flag word (set to 3, bits cleared one by one) | bitflags | guessed |
| cartridge EEPROM | 0x0012 | 0x2 | state 7ac | General game state word used by many routines | u16le | guessed |
| cartridge EEPROM | 0x0014 | 0x2 | flags 132 | Bit field (masked and merged) | bitflags | guessed |
| cartridge EEPROM | 0x0016 | 0x2 | count 136 | Counter shown on the status page item list; increased by an event | u16le | likely |
| cartridge EEPROM | 0x0018 | 0x2 | value 138 | Value read by the room setup code | u16le | guessed |
| cartridge EEPROM | 0x001a | 0x2 | story flags | Story event flags (bits 0x0100-0x4000 set as events happen) | bitflags | likely |
| cartridge EEPROM | 0x001c | 0x2 | item 11e | Item count (gains 5 from a pickup, used one at a time for a quiz-help effect) | u16le | likely |
| cartridge EEPROM | 0x001e | 0x2 | item 120 | Item count (gains 5 from a pickup, used one at a time) | u16le | likely |
| cartridge EEPROM | 0x0020 | 0x2 | item 122 | Healing item count: using one (while hurt) spends one and refills life to maximum | u16le | likely |
| cartridge EEPROM | 0x0022 | 0x2 | item 124 | Item/counter shown on the status page item list (raised and lowered by events) | u16le | likely |
| cartridge EEPROM | 0x0024 | 0x2 | mask 126 | Bit mask that starts as 0x00FF on a new game; bits are cleared during play | bitflags | likely |
| cartridge EEPROM | 0x0026 | 0x2 | state 7c2 | State value 0/1/2; picks which map start-point table is used | u16le | guessed |
| cartridge EEPROM | 0x0028 | 0x2 | sages count | Counter capped at 7, increased by an event (probably memories from the sages) | u16le | guessed |
| cartridge EEPROM | 0x002a | 0x2 | player x | Player position on the map, X in pixels; a new game starts at 0x280 | u16le | confirmed |
| cartridge EEPROM | 0x002c | 0x2 | player y | Player position on the map, Y in pixels; a new game starts at 0x288 | u16le | confirmed |
| cartridge EEPROM | 0x002e | 0x4 | play time | Time spent in the kingdom in frames (about 75.5 per second); shown as hours and minutes; stops at 0x019F0000 | u32le (two words) | confirmed |
| cartridge EEPROM | 0x0032 | 0x2 | value 75e | Index/counter used by an event script | u16le | guessed |
| cartridge EEPROM | 0x0034 | 0x4 | quiz sports | Quiz answers in sports: first word asked, second word correct; percent = correct x 100 / asked | u16le x2 | confirmed |
| cartridge EEPROM | 0x0038 | 0x4 | quiz arts | Quiz answers in arts: first word asked, second word correct; percent = correct x 100 / asked | u16le x2 | confirmed |
| cartridge EEPROM | 0x003c | 0x4 | quiz science | Quiz answers in science: first word asked, second word correct; percent = correct x 100 / asked | u16le x2 | confirmed |
| cartridge EEPROM | 0x0040 | 0x4 | quiz society | Quiz answers in society: first word asked, second word correct; percent = correct x 100 / asked | u16le x2 | confirmed |
| cartridge EEPROM | 0x0044 | 0x4 | quiz literature history | Quiz answers in literature/history: first word asked, second word correct; percent = correct x 100 / asked | u16le x2 | confirmed |
| cartridge EEPROM | 0x0048 | 0x2 | percent sports | Stored correct-answer percentage for sports, snapshotted from the counts at one story point | u16le | likely |
| cartridge EEPROM | 0x004a | 0x2 | percent arts | Stored correct-answer percentage for arts | u16le | likely |
| cartridge EEPROM | 0x004c | 0x2 | percent science | Stored correct-answer percentage for science | u16le | likely |
| cartridge EEPROM | 0x004e | 0x2 | percent society | Stored correct-answer percentage for society | u16le | likely |
| cartridge EEPROM | 0x0050 | 0x2 | percent literature history | Stored correct-answer percentage for literature/history | u16le | likely |
| cartridge EEPROM | 0x0052 | 0x2 | unused 52 | Not written by the game (stays zero) | - | confirmed |
| cartridge EEPROM | 0x0054 | 0x2 | magic | Save marker 0x0710; the save counts as present only if this word reads 0x0710 (tried 3 times) | u16le const | confirmed |
| cartridge EEPROM | 0x0056 | 0x2a | unused 56 | Not written by the game (stays zero) | - | confirmed |
| cartridge EEPROM | 0x0080 | 0x3c | quiz cat state | 15 question categories, 4 bytes each: remaining count and last question picked. Kept across new games | u16le x2 per category | likely |
| cartridge EEPROM | 0x00bc | 0x14a | quiz used bitmaps | Per-category bitmaps of asked questions (one bit each), so questions repeat only after a reset; kept across new games | bitflags | likely |
| cartridge EEPROM | 0x0190 | 0x2 | clear marker | Inside the bitmap area: the special save writes 0x0222 here; a menu reads it back to set the clear flag. A later normal save overwrites it | u16le const | likely |
| cartridge EEPROM | 0x0206 | 0x2 | quiz cycle flags | One bit per category, toggled each time a category runs out and resets | bitflags | likely |
| cartridge EEPROM | 0x0208 | 0x4 | quiz cycle seen | Two bit masks per category: finished once / finished twice (then picks stop counting as new) | bitflags x2 | likely |
| cartridge EEPROM | 0x020c | 0x2 | questions seen | Different questions met so far, capped at 5000; feeds the questions-used percentage page | u16le | likely |
| cartridge EEPROM | 0x020e | 0x2 | clear flag | Set to 2 when the special (probably post-game) save is made | u16le | guessed |
| cartridge EEPROM | 0x0210 | 0x2 | value 2d0 | Last word of the kept-across-games block; no other use found | u16le | guessed |
| cartridge EEPROM | 0x0212 | 0x5ec | unused 212 | Not written by the game (stays zero) | - | confirmed |
| cartridge EEPROM | 0x07fe | 0x2 | test word | Last word of the chip: routines write/read the life value here, but nothing calls them | u16le | guessed |

## Saved fields (48)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| Cartridge EEPROM offset 0x0000 | 0x2 | eep_hp | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 0); reader 4000:bfbb; status page 4000:468a prints it; diff test save: 50 matches screen [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0002 | 0x2 | eep_hp_max | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 1); reader 4000:bfbb; new-game init 4000:6535 sets 50; diff test save: 50 [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0004 | 0x2 | eep_map_id | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 2); reader 4000:bfbb; set by map change 4000:6004; start point lookup 4000:1d71; test save: 2 [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x0006 | 0x2 | eep_area_id | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 3); reader 4000:bfbb; copied from map_id at 4000:3150/34a4/564f; read at 4000:65e0 (value AND 0x1F indexes table 4000:51f3); test save: 8 [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x0008 | 0x2 | eep_map_state | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 4); reader 4000:bfbb; set 0/1/2/3 at 4000:1d8f,2764,397c,399f; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x000a | 0x2 | eep_flags_12a | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 5); reader 4000:bfbb; test 4000:2738, or 4000:27cb; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x000c | 0x2 | eep_flags_7c4 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 6); reader 4000:bfbb; or 4000:1e62, tests 4000:38f1/3914/3a70; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x000e | 0x2 | eep_flag_130 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 7); reader 4000:bfbb; set 0/1 at 4000:1d96,27e5,3998; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0010 | 0x2 | eep_flags_7b2 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 8); reader 4000:bfbb; 4000:26f5 (=3), 4000:1e9e/1ea8 (clear bits); test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0012 | 0x2 | eep_state_7ac | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 9); reader 4000:bfbb; about 70 references in bank 4; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0014 | 0x2 | eep_flags_132 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 10); reader 4000:bfbb; 4000:3c96/3c9d; cleared 4000:0047; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0016 | 0x2 | eep_count_136 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 11); reader 4000:bfbb; inc 4000:1e6e; printed (low byte) by status page 4000:468a; all saves 0 [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x0018 | 0x2 | eep_value_138 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 12); reader 4000:bfbb; read 4000:02be; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x001a | 0x2 | eep_story_flags | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 13); reader 4000:bfbb; or at 4000:1ee2,2bb1,5d95,7302,c451,c46e,c4eb,c542; test save: 0 [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x001c | 0x2 | eep_item_11e | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 14); reader 4000:bfbb; +5 at 4000:55e9; status page 4000:468a; new game 0 (4000:6560) [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x001e | 0x2 | eep_item_120 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 15); reader 4000:bfbb; +5 at 4000:55f2, dec 4000:22f6; status page 4000:468a; new game 0 [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x0020 | 0x2 | eep_item_122 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 16); reader 4000:bfbb; +2 at 4000:55e0; dec with life refill 4000:4fa3/4fa7; new game 0 [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x0022 | 0x2 | eep_item_124 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 17); reader 4000:bfbb; inc 4000:04e4/42ae, dec 4000:4286; printed (low byte) by status page 4000:468a; all saves 0 [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x0024 | 0x2 | eep_mask_126 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 18); reader 4000:bfbb; new game 4000:6544 sets 0xFF; and 4000:04da; test save: 0x00FF [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x0026 | 0x2 | eep_state_7c2 | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 19); reader 4000:bfbb; set 4000:254c,3967,39a9; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0028 | 0x2 | eep_sages_count | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 20); reader 4000:bfbb; cmp 7 at 4000:1db5/1ecc, inc 4000:1ed4; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x002a | 0x2 | eep_player_x | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 21); reader 4000:bfbb; copied from the player object X (RAM 0x60C) at 4000:5197; new game 4000:654b; diff a test save 0x298 / a test save 0x290 [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x002c | 0x2 | eep_player_y | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 22); reader 4000:bfbb; copied from the player object Y (RAM 0x610) at 4000:519e; new game 4000:6552; diff a test save 0x2B0 / a test save 0x2C0 / a test save 0x2A0 [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x002e | 0x4 | eep_play_time | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 23); reader 4000:bfbb and 24; +1 per frame in the vertical-blank handler 4000:9747; shown by 4000:4c7f (frames / 4528 = minutes); diff a test save 10058, a test save 12359, a test save 17773, a test save 19405, a test save 19395 frames = 4 min, matches 0時間 4分 on screen [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0032 | 0x2 | eep_value_75e | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 25); reader 4000:bfbb; inc 4000:cea0; test save: 0 [guessed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0034 | 0x4 | eep_quiz_sports | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 26); reader 4000:bfbb and 27; percentage routine 4000:516c called with RAM 0x106 at 4000:7309.. and status page; new game 0 [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0038 | 0x4 | eep_quiz_arts | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 28); reader 4000:bfbb and 29; percentage routine 4000:516c called with RAM 0x10a at 4000:7309.. and status page; new game 0 [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x003c | 0x4 | eep_quiz_science | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 30); reader 4000:bfbb and 31; percentage routine 4000:516c called with RAM 0x10e at 4000:7309.. and status page; new game 0 [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0040 | 0x4 | eep_quiz_society | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 32); reader 4000:bfbb and 33; percentage routine 4000:516c called with RAM 0x112 at 4000:7309.. and status page; new game 0 [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0044 | 0x4 | eep_quiz_literature_history | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 34); reader 4000:bfbb and 35; percentage routine 4000:516c called with RAM 0x116 at 4000:7309.. and status page; new game 0 [confirmed] | 4000:bf2c |
| Cartridge EEPROM offset 0x0048 | 0x2 | eep_percent_sports | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 36); reader 4000:bfbb; written at 4000:730f-7337 from 4000:516c; summed at 4000:784c/d2db [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x004a | 0x2 | eep_percent_arts | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 37); reader 4000:bfbb; written at 4000:730f-7337 from 4000:516c; summed at 4000:784c/d2db [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x004c | 0x2 | eep_percent_science | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 38); reader 4000:bfbb; written at 4000:730f-7337 from 4000:516c; summed at 4000:784c/d2db [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x004e | 0x2 | eep_percent_society | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 39); reader 4000:bfbb; written at 4000:730f-7337 from 4000:516c; summed at 4000:784c/d2db [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x0050 | 0x2 | eep_percent_literature_history | writer 4000:bf2c (RAM pointer table at 4000:bed4, entry 40); reader 4000:bfbb; written at 4000:730f-7337 from 4000:516c; summed at 4000:784c/d2db [likely] | 4000:bf2c |
| Cartridge EEPROM offset 0x0052 | 0x2 | eep_unused_52 | writer list stops at 0x51; diff all states 0 [confirmed] | - |
| Cartridge EEPROM offset 0x0054 | 0x2 | eep_magic | writer 4000:bf4b; check 4000:bff8 (callers 4000:6598, 4000:65c2); test save: 0x0710 [confirmed] | 4000:bf4b |
| Cartridge EEPROM offset 0x0056 | 0x2a | eep_unused_56 | writers cover 0x00-0x51, 0x54, 0x80-0x211 only; diff all states 0 [confirmed] | - |
| Cartridge EEPROM offset 0x0080 | 0x3c | eep_quiz_cat_state | writer 4000:bf61 (copies RAM 0x140-0x2D1, 0xC9 words); question picker 4000:0384 uses table 4000:0333 (0x140+4n); a test save all zero (no question answered yet) [likely] | 4000:bf2c,4000:bf4b |
| Cartridge EEPROM offset 0x00bc | 0x14a | eep_quiz_used_bitmaps | writer 4000:bf61; bitmap pointers table 4000:0351 (RAM 0x17C-0x2C5); picker sets bit at 4000:0453; a test save all zero [likely] | 4000:bf2c,4000:bf4b |
| Cartridge EEPROM offset 0x0190 | 0x2 | eep_clear_marker | writer 4000:c020 (called 4000:e748 after 4000:e745); reader 4000:c036 (called 4000:edbf); not seen in any state [likely] | 4000:c020 |
| Cartridge EEPROM offset 0x0206 | 0x2 | eep_quiz_cycle_flags | writer 4000:bf61 (RAM 0x2C6); xor 4000:03e1 [likely] | 4000:bf2c,4000:bf4b |
| Cartridge EEPROM offset 0x0208 | 0x4 | eep_quiz_cycle_seen | writer 4000:bf61 (RAM 0x2C8, 0x2CA); 4000:03ed-03fc, test 4000:0461 [likely] | 4000:bf2c,4000:bf4b |
| Cartridge EEPROM offset 0x020c | 0x2 | eep_questions_seen | writer 4000:bf61 (RAM 0x2CC); inc + cap 0x1388 at 4000:0468-0477; compared at 4000:4e06 on the time page [likely] | 4000:bf2c,4000:bf4b |
| Cartridge EEPROM offset 0x020e | 0x2 | eep_clear_flag | writer 4000:bf61 (RAM 0x2CE); set at 4000:c02e/c063, read 4000:ee20 [guessed] | 4000:bf2c,4000:bf4b |
| Cartridge EEPROM offset 0x0210 | 0x2 | eep_value_2d0 | writer 4000:bf61 (RAM 0x2D0) [guessed] | 4000:bf2c,4000:bf4b |
| Cartridge EEPROM offset 0x0212 | 0x5ec | eep_unused_212 | no writer covers it; diff all states 0 [confirmed] | - |
| Cartridge EEPROM offset 0x07fe | 0x2 | eep_test_word | 4000:be7c (write), 4000:bead (read); no call sites found; test save: 0 [guessed] | - |

## Game code that changes saved values (28)

| Address | Name | Updates |
|---|---|---|
| 4000:bf2c | save_all | eeprom 0x00-0x51,  0x54,  0x80-0x211 |
| 4000:bf4b | save_marker_and_history | eeprom 0x54,  0x80-0x211 |
| 4000:bf7e | erase_save | eeprom 0x00-0x51,  0x54,  0x80-0x211 (zero) |
| 4000:bfbb | load_all | RAM table vars + RAM 0x140-0x2D1 |
| 4000:bfd5 | load_history | RAM 0x140-0x2D1 |
| 4000:bff8 | check_marker | carry flag |
| 4000:c020 | write_clear_marker | eeprom 0x190,  RAM 0x2CE |
| 4000:c036 | check_clear_marker | RAM 0x2CE |
| 4000:c06c | eeprom_write_word | cart EEPROM word BX |
| 4000:c0ad | eeprom_read_word | DX |
| 4000:be7c | eeprom_write_last_word | eeprom word 0x3FF |
| 4000:bead | eeprom_read_last_word | RAM 0x100 |
| 4000:6518 | new_game_init | play_time,  hp,  hp_max,  mask_126,  player_x/y,  items,  quiz counts |
| 4000:65c2 | continue_game | game state |
| 4000:9730 | vblank_handler_body | play_time (RAM 0x11A/0x11C) |
| 4000:516c | genre_percent | AX |
| 4000:7302 | store_genre_percents | RAM 0x7E4-0x7EC,  story_flags bit 0x4000 |
| 4000:0370 | pick_question | RAM 0x140-0x2CD (category record,  bitmap,  cycle flags,  seen count) |
| 4000:468a | status_time_page | display |
| 4000:bd56 | save_prompt_handler | RAM 0x708 cursor,  save_all call,  next scene |
| 4000:5188 | record_position | RAM 0x12C/0x12E (saved X/Y) |
| 4000:1d71 | map_start | RAM 0x12C/0x12E (saved X/Y) |
| 4000:55d3 | pickup_event | items 0x11E/0x120/0x122 |
| 4000:2246 | use_item | items 0x11E/0x120/0x122,  hp |
| 4000:4f40 | use_healing_item_menu | hp,  item 0x122 |
| 4000:e73c | clear_save_menu | eeprom 0x54 + 0x80-0x211 (via bf4b),  eeprom 0x190 = 0x0222 |
| 4000:f037 | erase_menu | eeprom zeroed (via bf7e) |
| 4000:ebff | clear_check_menu | RAM 0x2CE via check_clear_marker |
