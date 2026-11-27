---
id: beatmania-for-wonderswan-save-map
title: "beatmania for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/beatmania-for-wonderswan-save-map
---

# beatmania for WonderSwan: save map

Part of [beatmania for WonderSwan](/titles/beatmania-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/beatmania-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/beatmania-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/beatmania-for-wonderswan/beatmania-for-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: practice_progress (field 11), 0 to 2, only with a later build (not released yet). Give it as `--value` `2`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (60 fields, 20 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x2 | unknown | never seen non-zero | - | unknown |
| cartridge SRAM | 0x0002 | 0x4 | magic | save signature, ASCII 'Beat'; when missing at power-on the game clears 0x0000-0x03FF, restores default rankings and unlocks, then writes the signature | ascii | confirmed |
| cartridge SRAM | 0x0006 | 0x7a | unknown | cleared on first start, never seen non-zero | - | unknown |
| cartridge SRAM | 0x0080 | 0x1 | option a | first OPTION menu setting, stored 0-2 (the game uses value+1) | u8 | likely |
| cartridge SRAM | 0x0081 | 0x1 | option b | second OPTION menu setting, 0-1; also sent to the link-cable partner | u8 | likely |
| cartridge SRAM | 0x0082 | 0x1 | option c | third OPTION menu setting, 0-1 | u8 | likely |
| cartridge SRAM | 0x0083 | 0x1 | option d | fourth OPTION menu setting, 0-2; when not 0 the song list is filtered and no ranking entry is made at game end | u8 | likely |
| cartridge SRAM | 0x0084 | 0x2 | songs unlocked | song unlock bits (bit n = song n+1); the played song's bit is set after each stage; first start unlocks songs 1 and 3 | u16le bitflags | confirmed |
| cartridge SRAM | 0x0086 | 0x2 | extras unlocked | extra unlock bits (5 used), expanded into the extra pick list | u16le bitflags | likely |
| cartridge SRAM | 0x0088 | 0x2 | unknown | no code reference found, never seen non-zero | - | unknown |
| cartridge SRAM | 0x008a | 0x1 | extra unlock flag | set to 1 when a special clear is made after unlocking all ten base songs | u8 flag | likely |
| cartridge SRAM | 0x008b | 0x1 | practice progress | PRACTICE progress: 0 none, 1 started, 2 passed with a full gauge | u8 | likely |
| cartridge SRAM | 0x008c | 0x1 | link state | link-cable work byte, rewritten at every start | u8 | guessed |
| cartridge SRAM | 0x008d | 0x1 | unknown | no code reference found | - | unknown |
| cartridge SRAM | 0x008e | 0x1 | expert course1 clear | set when EXPERT course 1 is cleared | u8 flag | likely |
| cartridge SRAM | 0x008f | 0x1 | expert course2 clear | set when EXPERT course 2 is cleared | u8 flag | likely |
| cartridge SRAM | 0x0090 | 0x1 | normal all clear | set when a NORMAL game is cleared | u8 flag | likely |
| cartridge SRAM | 0x0091 | 0x1 | link clear | set when a stage result is recorded in a link-cable game | u8 flag | likely |
| cartridge SRAM | 0x0092 | 0x1 | continue chosen | 1 when CONTINUE was picked on the main menu, 0 for a new game | u8 flag | likely |
| cartridge SRAM | 0x0093 | 0x1 | stage in progress | 1 while a stage is being played, 0 once its result is recorded; resuming with an unfinished stage drops the running total | u8 flag | confirmed |
| cartridge SRAM | 0x0094 | 0x1 | link session | link-cable session flag, cleared at every power-on | u8 flag | likely |
| cartridge SRAM | 0x0095 | 0x1 | game mode | mode of the game in progress: 0 none, 1 PRACTICE, 2 NORMAL, 3 EXPERT; the main menu offers CONTINUE when not 0; set at mode pick, cleared at game end or when backing out | u8 enum | confirmed |
| cartridge SRAM | 0x0096 | 0x1 | course | sound/course choice of the game in progress (picks songs and ranking table; 5 vs odd vs even selects the EXPERT table) | u8 | likely |
| cartridge SRAM | 0x0097 | 0x1 | play type | 0 single player, 1 or 2 link-cable play (set at boot: 1, or 2 when link hardware answers) | u8 enum | likely |
| cartridge SRAM | 0x0098 | 0x1 | current song | song number of the current stage (1-based) | u8 | likely |
| cartridge SRAM | 0x0099 | 0x1 | current stage | stage number of the game in progress (1-based; PRACTICE has 3 stages, NORMAL 4, EXPERT 5) | u8 | confirmed |
| cartridge SRAM | 0x009a | 0x1 | unknown | no code reference found | - | unknown |
| cartridge SRAM | 0x009b | 0x1 | final stage | 1 when the current stage is the last one of the mode (the game ends instead of advancing) | u8 flag | likely |
| cartridge SRAM | 0x009c | 0x2 | songs cleared this game | bits of songs cleared in the current game (same layout as the unlock bits; cleared songs are excluded from the pick list) | u16le bitflags | likely |
| cartridge SRAM | 0x009e | 0x4 | stage score | score of the last finished stage (binary of the 6-digit on-screen stage money) | u32le | confirmed |
| cartridge SRAM | 0x00a2 | 0x2 | stage notes | notes judged in the last stage (sum of its four judgement counts) | u16le | confirmed |
| cartridge SRAM | 0x00a4 | 0x4 | total score | running total money of the game in progress (stage scores plus clear bonuses); reset to 0 on retry | u32le | confirmed |
| cartridge SRAM | 0x00a8 | 0x4 | total before stage | running total before the last stage | u32le | likely |
| cartridge SRAM | 0x00ac | 0x1 | grade | grade from the running total: 7 minus total/50000 (0 best, 7 lowest; total halved first outside NORMAL with course 5) | u8 | confirmed |
| cartridge SRAM | 0x00ad | 0x1 | ranking place | place (1-3) reached in the ranking at the end of the game | u8 | likely |
| cartridge SRAM | 0x00ae | 0x2 | game notes | notes judged over the whole game | u16le | likely |
| cartridge SRAM | 0x00b0 | 0x8 | game judgements | judgement totals over the whole game: GREAT, GOOD, BAD, POOR | 4 x u16le | likely |
| cartridge SRAM | 0x00b8 | 0x8 | game percents | judgement percentages over the whole game (rounded, max 100) | 4 x u16le | likely |
| cartridge SRAM | 0x00c0 | 0x8 | stage percents | judgement percentages of the last stage: GREAT, GOOD, BAD, POOR (count*100/notes, rounded half up, max 100) | 4 x u16le | confirmed |
| cartridge SRAM | 0x00c8 | 0xa | stage songs | song number played at each stage (stages 1-10) | 10 x u8 | confirmed |
| cartridge SRAM | 0x00d2 | 0x2 | unknown | padding after the stage songs, always zero | - | unknown |
| cartridge SRAM | 0x00d4 | 0x50 | stage judgements | judgement counts for each stage, 10 stages x (GREAT, GOOD, BAD, POOR) | 10 x 4 x u16le | confirmed |
| cartridge SRAM | 0x0124 | 0x8 | unknown | never seen non-zero | - | unknown |
| cartridge SRAM | 0x012c | 0x36 | ranking normal | ranking for PRACTICE and NORMAL games: 3 records of 18 bytes, best first | 3 x record | confirmed |
| cartridge SRAM | 0x0162 | 0x36 | ranking expert odd | EXPERT ranking for odd course numbers: 3 records | 3 x record | likely |
| cartridge SRAM | 0x0198 | 0x36 | ranking expert even | EXPERT ranking for even course numbers: 3 records | 3 x record | likely |
| cartridge SRAM | 0x01ce | 0x36 | ranking expert c5 | EXPERT ranking for course 5: 3 records | 3 x record | likely |
| cartridge SRAM | rec+0x00 | 0x4 | rank name | player name, 4 letters (1=A ... 26=Z, 27 is a symbol, 0 undocumented); from the console owner name or the entered name | 4 x u8 letter code | confirmed |
| cartridge SRAM | rec+0x04 | 0x4 | rank score | total score | u32le | confirmed |
| cartridge SRAM | rec+0x08 | 0x8 | rank judgements | whole-game GREAT, GOOD, BAD, POOR totals | 4 x u16le | confirmed |
| cartridge SRAM | rec+0x10 | 0x1 | rank grade | grade (same scale as the grade byte) | u8 | confirmed |
| cartridge SRAM | rec+0x11 | 0x1 | rank mark | 1 when the game was played over the link cable or on EXPERT courses 3/4 | u8 flag | likely |
| cartridge SRAM | 0x0204 | 0xe | song available | one byte per song (14 songs): 1 = may be picked; rebuilt from the unlock bits (bit 13 lands at 0x0211); the menu loader reads the first 13 as a block and the last one separately | 14 x u8 flag | likely |
| cartridge SRAM | 0x0212 | 0x5 | extra available | five extra flags rebuilt from the extra unlock bits (first two forced on) | 5 x u8 flag | likely |
| cartridge SRAM | 0x0217 | 0x4 | entered name | name entered on the name screen (letter codes as rank_name); used instead of the owner name when set | 4 x u8 | likely |
| cartridge SRAM | 0x021b | 0x1 | song list ready | set to 1 by the song/extra-list rebuild, cleared on retry; the menu loader copies (value != 0) | u8 flag | likely |
| cartridge SRAM | 0x021c | 0x1 | ranking category | ranking table of the game in progress: 1 PRACTICE/NORMAL, 2 EXPERT odd courses, 3 EXPERT even courses, 4 EXPERT course 5 | u8 | confirmed |
| cartridge SRAM | 0x021d | 0x1 | link flag | set to 10 when a link-cable session starts | u8 | guessed |
| cartridge SRAM | 0x021e | 0x7de2 | unused | never written; zero in every save | - | confirmed |
| built-in EEPROM | 0x00 | 0x80 | owner profile | console owner name and settings; only read (for ranking names), never written by the game | console format | confirmed |

## Saved fields (32)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10002 | 4 | sram_magic | decompiled f000:ff00 (check + write); diff blank->first-start | f000:ff00 |
| SRAM window 0x10080 | 4 | sram_options | writer 7000:10a9 disassembled (option A); loader 7000:1774 decompiled (clamps); zero in all 186 saves | 7000:10a9,7000:1244,7000:124b,7000:1252 |
| SRAM window 0x10084 | 2 | sram_songs_unlocked | decompiled f000:ff00 (default 5), e000:6b46 (OR bit, PC 6d50); trace; diff | e000:6b46,f000:ff00 |
| SRAM window 0x10086 | 2 | sram_extras_unlocked | decompiled e000:6630 (OR 0x10/extra bits at clear), e000:69bd (expand); code e000:6781/6793 | e000:6630,e000:6781,e000:6793,f000:ff00(combo) |
| SRAM window 0x1008a | 1 | sram_extra_flag | decompiled e000:6630 (=1 at clear); code e000:6787; loader 7000:1774 | e000:6630,e000:6787,f000:ff00(combo) |
| SRAM window 0x1008b | 1 | sram_practice_progress | decompiled e000:6630 practice driver (=1 started, =2 full gauge); code e000:680d/6827; loader tests ==2 | e000:6630,e000:680d,e000:6827 |
| SRAM window 0x1008e | 3 | sram_clear_flags | decompiled e000:6630 game-over path (=1); code e000:6760/676e/6799 | e000:6630,e000:6760,e000:676e,e000:6799 |
| SRAM window 0x10091 | 1 | sram_link_clear | decompiled e000:6b46 (set when play_type == 2); zero in all saves | e000:6b46 |
| SRAM window 0x10092 | 1 | sram_continue_chosen | disassembled 7000:0a7a (MOV ES:[0x92],1 then sequencer); code 7000:0e58; zero in all saves | 7000:0a7a,7000:0e58,7000:0ea1,7000:0ee9 |
| SRAM window 0x10093 | 1 | sram_stage_in_progress | diff (0->1 start, 1->0 result); disassembled e000:6890 (=1); decompiled e000:6b46 (=0); trace PC 6d82 | e000:6890,e000:6b46,e000:6630 |
| SRAM window 0x10095 | 1 | sram_game_mode | diff (0->2 pick, 2->0 back-out); disassembled 7000:0e4e; decompiled e000:6630/6b46 (clears); verified save | 7000:0e4e,7000:0e97,7000:0edf,e000:6630,e000:6b46 |
| SRAM window 0x10096 | 1 | sram_course | decompiled e000:6ea7/6f81/7003/6630 (reads); code 7000:55d2; zero in all saves | 7000:55d2,7000:5450 |
| SRAM window 0x10097 | 1 | sram_play_type | disassembled e000:0065/007b (=1, =2 on link detect); decompiled e000:6630 (=0), e000:6b46/6f81 (==2 tests) | e000:0065,e000:007b,e000:6630 |
| SRAM window 0x10098 | 1 | sram_current_song | diff (0->1); disassembled 7000:544c; decompiled e000:6b46/6630 (reads) | 7000:544c,e000:6acf,e000:6ade |
| SRAM window 0x10099 | 1 | sram_current_stage | diff (0->1); decompiled e000:6b46 (read/inc), e000:6630 (++, practice); code 7000:5c45 | 7000:5c45,e000:6630,e000:6b46 |
| SRAM window 0x1009c | 2 | sram_songs_cleared_game | decompiled e000:6b46 (OR bit when gauge ok), e000:690e (reset); code e000:6d67 | e000:6b46,e000:690e |
| SRAM window 0x1009e | 4 | sram_stage_score | diff (=1948, screen 001948); decompiled e000:6b46 (BCD convert); trace PCs 6be5/6be9 | e000:6b46 |
| SRAM window 0x100a2 | 2 | sram_stage_notes | diff (=426, recomputed); decompiled e000:6b46; trace PC 6b8c | e000:6b46 |
| SRAM window 0x100a4 | 4 | sram_total_score | diff (=1948; 0 on retry); decompiled e000:6b46 (+= score + bonuses); disassembled e000:691f prelude; trace PCs 6bf4/6bf8 | e000:6b46,e000:691f |
| SRAM window 0x100a8 | 4 | sram_total_before_stage | decompiled e000:6b46 (copy); trace PCs 6b92/6b98 (same-value rewrite) | e000:6b46 |
| SRAM window 0x100ac | 1 | sram_grade | diff (=7, recomputed); decompiled e000:6b46 (7-total/50000); trace PC 6c81 | e000:6b46 |
| SRAM window 0x100ad | 1 | sram_ranking_place | decompiled e000:6ea7 (4-remaining); zero in all saves | e000:6ea7 |
| SRAM window 0x100ae | 0x12 | sram_game_totals | decompiled e000:6d83 (sums + formula); loader 7000:1774 (clamps); zero in all saves | e000:6d83 |
| SRAM window 0x100c0 | 8 | sram_stage_percents | diff (1,0,3,96, recomputed); decompiled e000:6b46; trace PCs 6cae/6cdb/6d08/6d35 | e000:6b46 |
| SRAM window 0x100c8 | 10 | sram_stage_songs | diff (stage1=song1); decompiled e000:6b46 (write), 7000:1774 (clamp &lt;=13); trace PC 6b5d | e000:6b46 |
| SRAM window 0x100d4 | 0x50 | sram_stage_judgements | diff (3,1,14,408; 0,0,1,158); decompiled e000:6b46; trace PCs 6b68-6b86; RAM 0260 source byte-identical | e000:6b46 |
| SRAM window 0x1012c | 0xd8 | sram_rankings | decompiled e000:6ea7 (pick + insert), f000:ff00 (defaults from ROM), 7000:07d6 (display read) | e000:6ea7,f000:ff00 |
| SRAM window 0x10204 | 0xe | sram_song_flags | diff (songs 1-4); decompiled e000:6a14 (14-bit expand); loader reads 13 + 0x211 separately | e000:6a14 |
| SRAM window 0x10212 | 5 | sram_extra_flags | decompiled e000:69bd (expand of 0x86 OR 3); zero in all saves | e000:69bd |
| SRAM window 0x10217 | 4 | sram_entered_name | decompiled e000:6ea7 (override read); code 7000:4de2; zero in all saves | 7000:4de2 |
| SRAM window 0x1021b | 1 | sram_song_list_ready | diff (0->1 with flags, 1->0 on retry); decompiled e000:69bd (=1); loader 7000:1774 | e000:69bd,e000:697a,e000:69d4,e000:69ee |
| SRAM window 0x1021c | 1 | sram_ranking_category | diff (0->1); decompiled e000:7003 (write), e000:6ea7/6f81/6630 (reads) | e000:7003 |

## Game code that changes saved values (29)

| Address | Name | Updates |
|---|---|---|
| f000:ff00 | boot_reset | sram_magic, sram_rankings, sram_songs_unlocked, sram_extras_unlocked, sram_link_session=0 |
| 7000:1774 | load_settings_to_menu | ram_menu_block (+28..+124,  pick lists,  flags) |
| 7000:07d6 | read_ranking_record | ram 05de..05ef |
| 7000:0e2d | start_game_mode | sram_game_mode, play_type, continue_chosen |
| 7000:0a65 | start_continue | sram_continue_chosen=1,  then sequencer |
| e000:6630 | game_sequencer | sram_current_stage, sram_game_mode, sram_clear_flags, sram_practice_progress, sram_final_stage, sram_extras, resets |
| e000:6862 | play_stage | sram_stage_in_progress=1 |
| e000:6b46 | record_stage_result | sram_stage_songs, sram_stage_judgements, sram_stage_notes, sram_stage_score, sram_total_score, sram_total_before_stage, sram_grade, sram_stage_percents, sram_songs_unlocked, sram_songs_cleared_game, sram_link_clear, sram_stage_in_progress=0 |
| e000:68e8 | new_game_reset | game_totals, current_stage, songs_cleared_game, stage blocks 0xc8-0x121 |
| e000:691f | reset_total_score | sram_total_score=0 (+bank/seg setup) |
| e000:6d83 | compute_game_totals | sram_game_totals |
| e000:6ea7 | insert_ranking | sram_rankings, sram_ranking_place |
| e000:6fa6 | fetch_owner_name | ram_owner_staging (descrambled codes) |
| e000:6f81 | rank_mark | rank record mark byte |
| e000:7003 | ranking_category | sram_ranking_category |
| e000:6a14 | rebuild_song_flags | sram_song_flags (0x204-0x211) |
| e000:69bd | rebuild_extra_flags | 0x212-0x216,  0x21b=1 |
| e000:49f2 | stage_score_lookup | ram_stage_score_bcd |
| f000:f800 | eeprom_syscall_entry | internal-EEPROM op dispatch (thunk: CLC; JMP f847) |
| f000:f847 | eeprom_syscall | dispatch AX=0..B to op handlers |
| f000:fae2 | ieep_read | (return) one ieep word |
| f000:fb0f | ieep_write | one ieep word (DEAD: no live caller) |
| f000:f930 | opA_slot_load | (DEAD) slot load via verify/age/copy |
| f000:f946 | opB_slot_save | (DEAD) slot save via verify/scan/write/age |
| f000:f966 | slot_verify | (DEAD) slot tag check,  0 match / 2 none |
| f000:f991 | slot_age_rmw | (DEAD) slot age LRU update |
| f000:fa28 | oldest_slot_scan | (DEAD) oldest slot pick |
| f000:fa91 | ieep_copy_out | (DEAD) timed multi-word ieep copy |
| f000:fab4 | slot_write_tag_and_words | (DEAD) slot tag + 5 words write |
