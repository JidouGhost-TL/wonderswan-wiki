---
id: shanghai-pocket-save-map
title: "Shanghai Pocket — Save map"
sidebar_label: "Save map"
slug: /titles/shanghai-pocket-save-map
---

# Shanghai Pocket: save map

Part of [Shanghai Pocket](/titles/shanghai-pocket#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/shanghai-pocket/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/shanghai-pocket/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/shanghai-pocket/shanghai-pocket.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Shanghai difficulty (LEVEL) (field 5), Hard (2) to Easy (0), with Swankit v0.1.1. Give it as `--value` `0`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Editing Shanghai difficulty:** Changing the cartridge save from Hard to Easy made the Shanghai CONFIG screen show Easy on a fresh start. Selecting LEVEL and pressing Right changed it to Normal. A fresh start from the game’s updated save still showed Normal. With the Right press omitted, LEVEL stayed at Easy. Restoring the original save brought back Hard.

## Save layout (22 fields, 9 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x7e00 | work memory | The game's working memory (board, screens, sound). Rebuilt at every power-on; not part of the save. | - | confirmed |
| cartridge SRAM | 0x7e00 | 4 | signature | Save signature "MS" 01 03. If it does not match at power-on the whole 0x120-byte save block is reset to factory defaults. | bytes 4d 53 01 03 | confirmed |
| cartridge SRAM | 0x7e04 | 2 | Shanghai: BGM | SHANGHAI mode music: 0 = ON, 1 = OFF. | u16le | confirmed |
| cartridge SRAM | 0x7e06 | 2 | Shanghai: reserved | Unused padding; always 0, never shown nor copied. | u16le | guessed |
| cartridge SRAM | 0x7e08 | 2 | Shanghai: TIME | SHANGHAI mode time limit in minutes, 5 to 10, or 11 = no limit (shown as an infinity mark). | u16le | confirmed |
| cartridge SRAM | 0x7e0a | 2 | Shanghai: LEVEL | SHANGHAI mode difficulty: 0 = Easy, 1 = Normal, 2 = Hard. | u16le | confirmed |
| cartridge SRAM | 0x7e0c | 2 | Shanghai: ROW1 tile design | Tile faces for row 1 of the set: 0 = standard mahjong faces, 1 = alternate faces (plain numbers). | u16le | confirmed |
| cartridge SRAM | 0x7e0e | 2 | Shanghai: ROW2 tile design | Tile faces for row 2: 0 = standard, 1 = alternate (roman numerals). | u16le | confirmed |
| cartridge SRAM | 0x7e10 | 6 | Shanghai: ROW3-ROW5 tile design | Tile faces for rows 3-5, one word each, same 0/1 meaning. | 3 x u16le | likely |
| cartridge SRAM | 0x7e16 | 18 | CHALLENGE options | Option record for CHALLENGE mode, same layout as SHANGHAI (BGM, reserved, TIME, LEVEL, ROW1-5). Its CONFIG screen shows BGM and rows only. | 9 x u16le | likely |
| cartridge SRAM | 0x7e28 | 18 | KONG KONG options | Option record for KONG KONG mode, same layout. Its CONFIG screen shows BGM and rows only. | 9 x u16le | likely |
| cartridge SRAM | 0x7e3a | 18 | GOLD RUSH options | Option record for GOLD RUSH mode, same layout. Its CONFIG screen shows BGM, LEVEL and rows. | 9 x u16le | likely |
| cartridge SRAM | 0x7e4c | 12 | Shanghai: cleared layouts | One byte per zodiac board layout (12 layouts): 1 = cleared. Clearing with all 12 set resets the flags and SHANGHAI options to defaults. | 12 x u8 flag | likely |
| cartridge SRAM | 0x7e58 | 2 | CHALLENGE: current stage | Next CHALLENGE stage to play, counted from 0; 20 means all 20 stages done. | u16le | likely |
| cartridge SRAM | 0x7e5a | 100 | CHALLENGE: stage times | Play time per CHALLENGE stage, 25 slots of 4 bytes (20 used), counted at 36 ticks per second up to 2 hours. | u32le ticks | likely |
| cartridge SRAM | 0x7ebe | 50 | CHALLENGE: undo counts | Undos used per CHALLENGE stage, 25 slots (20 used); counted into the rank total. | u16le | likely |
| cartridge SRAM | 0x7ef0 | 20 | KONG KONG: top 5 scores | High score table, 5 scores highest first (defaults 10000 down to 6000). | 5 x u32le | likely |
| cartridge SRAM | 0x7f04 | 4 | KONG KONG: play counters | Two counters raised by one at the end of a game depending on its result (win/loss split unproven). | 2 x u16le | guessed |
| cartridge SRAM | 0x7f08 | 20 | GOLD RUSH: top 5 scores | High score table, 5 scores highest first (defaults 20000 down to 16000). | 5 x u32le | likely |
| cartridge SRAM | 0x7f1c | 4 | GOLD RUSH: play counters | Two counters, same behaviour as KONG KONG. | 2 x u16le | guessed |
| cartridge SRAM | 0x7f20 | 0xe0 | unused | Not used: zero in every save seen. | - | confirmed |
| built-in EEPROM | 0x00 | 0x80 | console owner data | Console owner profile only; the game never writes it. | - | confirmed |

## Saved fields (8)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x17e00 | 4 | save_signature | code 9000:828c; boot read trace | 9000:828c |
| SRAM window 0x17e04 | 0x48 | mode_options[4] | diffs test saves-a test save; code 8000:cccf | 8000:d180,9000:8059,9000:828c |
| SRAM window 0x17e4c | 12 | shanghai_layout_cleared[12] | code 8000:67b5 | 8000:67b5,9000:80a5 |
| SRAM window 0x17e58 | 2 | challenge_stage | code 8000:8304, 8000:900c, 8000:8107 | 8000:900c |
| SRAM window 0x17e5a | 100 | challenge_time[25] | code 8000:74e8 (inc+display), 8000:805c, 8000:8ef2 | 8000:74e8,8000:805c |
| SRAM window 0x17ebe | 50 | challenge_undos[25] | code 8000:79c8, 8000:805c, 8000:8ef2 | 8000:79c8,8000:805c |
| SRAM window 0x17ef0 | 0x18 | kongkong_scores | code 9000:67e4, 9000:69a3, 9000:685c | 9000:69a3,9000:685c |
| SRAM window 0x17f08 | 0x18 | goldrush_scores | code 9000:67e4, 9000:69a3, 9000:685c | 9000:69a3,9000:685c |

## Game code that changes saved values (24)

| Address | Name | Updates |
|---|---|---|
| 9000:828c | save_check_or_format | save_signature,  whole block 7e00-7f1f |
| 9000:8059 | reset_mode_options | mode_options[n] |
| 9000:80a5 | reset_shanghai_progress | shanghai_layout_cleared,  mode_options[0] |
| 9000:8190 | layouts_are_default | - |
| 9000:81cf | challenge_is_default | - |
| 9000:820e | kongkong_is_default | - |
| 9000:824d | goldrush_is_default | - |
| 8000:cccf | option_screen_open | option_copy (0f82-0f90) |
| 8000:ce77 | option_screen_draw | - |
| 8000:d180 | option_screen_input | mode_options[game_mode] fields |
| 8000:7ff1 | start_music_if_bgm_on | - |
| 8000:6011 | deal_tiles_shuffle | work board tiles |
| 8000:67b5 | mark_layout_cleared | shanghai_layout_cleared[board_id] |
| 8000:6588 | count_layouts_cleared | - |
| 8000:8304 | challenge_setup_board | board_id |
| 8000:900c - | challenge_advance_stage | challenge_stage (+1) |
| 8000:80fd - | challenge_all_done | test |
| 8000:74e8 | challenge_hud_tick | challenge_time[stage] (+1/tick,  cap 0x3f480) |
| 8000:8ef2 | challenge_rank_totals | - |
| 8000:805c | challenge_retry_clear | challenge_time[stage],  challenge_undos[stage] |
| 8000:79c8 (in | undo_increment | challenge_undos[stage] (+1) |
| 9000:67e4 | ranking_load | score_table_work |
| 9000:685c | ranking_count_result | score_table_work counters -> 7f04/7f06 or 7f1c/7f1e |
| 9000:69a3 - | ranking_insert_score | kongkong_scores / goldrush_scores |
