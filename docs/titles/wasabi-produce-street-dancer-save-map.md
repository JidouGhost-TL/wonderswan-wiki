---
id: wasabi-produce-street-dancer-save-map
title: "Wasabi Produce: Street Dancer — Save map"
sidebar_label: "Save map"
slug: /titles/wasabi-produce-street-dancer-save-map
---

# Wasabi Produce: Street Dancer: save map

Part of [Wasabi Produce: Street Dancer](/titles/wasabi-produce-street-dancer#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/wasabi-produce-street-dancer/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/wasabi-produce-street-dancer/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/wasabi-produce-street-dancer/wasabi-produce-street-dancer.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: continue saved (field 25), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (48 fields, 31 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 02ba | work memory | Game working memory (screen, sprite and input state). The game keeps its normal variables in the cartridge memory, so this area changes every frame; it is not part of the save (none of it is read at power-on before being rewritten) | - | confirmed |
| cartridge SRAM | 02ba | 9 | songs open | One flag per song (1 = available in free play); song 0 open from the start, the current song is marked when its stage is cleared | u8 flags x9 | likely |
| cartridge SRAM | 02c3 | 068b | work memory | Working memory (current song, dancer, stage and menu variables that the save code copies from) | - | confirmed |
| cartridge SRAM | 094e | 2 | frame counter | Counter that goes up by one every frame and is never reset, so it carries over across power-offs; stops at FFFF. Not shown to the player | u16le | confirmed |
| cartridge SRAM | 0950 | 8 | work memory | Working memory (screen timing flag, menu cursors and state bytes) | - | likely |
| cartridge SRAM | 0958 | 5 | signature | Save signature, the letters UCHI! If any letter does not match at power-on the whole save area is wiped and set to defaults | ascii | confirmed |
| cartridge SRAM | 095d | 1 | unused | Unused padding byte; never read or written by any game code, 00 in every save seen | u8 | confirmed |
| cartridge SRAM | 095e | c0 | learned moves | Step book: one flag per dance move, 4 groups (one per dancer) of 48 moves (1 = move available). Moves 1, 17 and 33 of each group start unlocked. Address = 095e + dancer x 0x30 + move - 1 | u8 flags x192 | confirmed |
| cartridge SRAM | 0a1e | 1 | level | Difficulty: 0 = EASY, 1 = NORMAL (default), 2 = HARD. Changed with left/right on the setup menu; wraps around | u8 | confirmed |
| cartridge SRAM | 0a1f | 1 | unused | Unused padding byte; never read or written by any game code, 00 in every save seen | u8 | confirmed |
| cartridge SRAM | 0a20 | 1 | extra mode flag | Cleared when saves are rebuilt; while not 0 the mode-select screen keeps 2 choices instead of 1. No game code ever sets it, so it is always 0 in practice | u8 | likely |
| cartridge SRAM | 0a21 | 1 | unused | Unused padding byte; never read or written by any game code, 00 in every save seen | u8 | confirmed |
| cartridge SRAM | 0a22 | 1 | reserved | Cleared when saves are rebuilt; never read by any game code | u8 | likely |
| cartridge SRAM | 0a23 | 1 | unused | Unused padding byte; never read or written by any game code, 00 in every save seen | u8 | confirmed |
| cartridge SRAM | 0a24 | 144 | score table | High scores: 2 pages (story scores, free-play scores) of 9 songs x 3 entries x 6 bytes, best first. Address = 0a24 + page x 0xa2 + song x 0x12 | 6-byte records x54 | confirmed |
| cartridge SRAM | 0a24+6n | 2 | score | Score of this entry (default 0; a score of 0 never enters the table) | u16le | confirmed |
| cartridge SRAM | 0a26+6n | 1 | score dancer | Dancer used for this score (defaults cycle 0,1,2) | u8 | confirmed |
| cartridge SRAM | 0a27+6n | 3 | score name | First 3 letters of the name typed after the stage (default letters W Z B) | game alphabet (A=21 .. Z=3A) | confirmed |
| cartridge SRAM | 0b68 | 60 | step data slots | The D-DATA / STEP DATA screen: 3 slots of 0x20 bytes each (slot n at 0b68 + n x 0x20) holding a saved dance routine | 32-byte records x3 | confirmed |
| cartridge SRAM | 0b68+20n | 1 | slot used | 1 = slot holds a routine; 0 = shows NO-DATA | u8 | confirmed |
| cartridge SRAM | 0b69+20n | 1 | slot song | Song the routine was made for; shown as the label (HIPHOP#1 for 0; label picture id = song + 5) | u8 | likely |
| cartridge SRAM | 0b6a+20n | 1 | slot dancer | Dancer the routine belongs to; picks the face shown at the right of the slot (face picture id = dancer + 1) | u8 | likely |
| cartridge SRAM | 0b6b+20n | 1 | slot rating | Best perfect-rate percentage reached with this routine (0-100), shown as 000%. Written when saved, and raised later if a new run does better | u8 | confirmed |
| cartridge SRAM | 0b6c+20n | 8 | slot name | Name typed on the name-entry screen | game alphabet (A=21, B=22, 3B=space) | confirmed |
| cartridge SRAM | 0b74+20n | 14 | slot routine | The dance routine itself: 20 move numbers (1-based index into that dancer's move list), 14 used in the normal routine plus 6 spare (00) | u8 x20 | confirmed |
| cartridge SRAM | 0bc8 | 1 | unused | Unused padding byte; never read or written by any game code, 00 in every save seen | u8 | confirmed |
| cartridge SRAM | 0bc9 | 1 | replay saved | 1 = a dance replay is saved (REPLAY D-SAVE on the pause menu) | u8 | confirmed |
| cartridge SRAM | 0bca | 1 | replay level | Level the replay was danced on | u8 | confirmed |
| cartridge SRAM | 0bcb | 1 | replay mode | Game mode at the time of the replay (0-3) | u8 | likely |
| cartridge SRAM | 0bcc | 1 | replay song | Song of the replay (0-8) | u8 | likely |
| cartridge SRAM | 0bcd | 1 | replay play context | Where the replay was danced: story course 0-2, or 4 = free play | u8 | confirmed |
| cartridge SRAM | 0bce | 1 | replay dancer | Dancer of the replay (0-3) | u8 | likely |
| cartridge SRAM | 0bcf | 1 | replay course | Story course length setting at replay time (0-2) | u8 | likely |
| cartridge SRAM | 0bd0 | 1 | replay stage | Stage number within the course at replay time | u8 | confirmed |
| cartridge SRAM | 0bd1 | 1 | replay dance context | Dance setting at replay time: 0 = story dance, 1 = free dance | u8 | confirmed |
| cartridge SRAM | 0bd2 | 10 | replay name | Name typed when saving the replay | game alphabet | confirmed |
| cartridge SRAM | 0be2 | 14 | replay routine | The dance routine used in the replay (same 20-byte form as the step data slots) | u8 x20 | confirmed |
| cartridge SRAM | 0bf6 | e20 | replay inputs | Button presses of the recorded dance, packed as pairs of 16-bit words (number of frames, buttons held), ended by FFFF | u16le pairs | confirmed |
| cartridge SRAM | 1a16 | 51e2 | work memory | Working memory, including the packing buffer for the replay (1bf6-) and the frame-by-frame button log (2bf8-6bf7, cleared by the rebuild routine) | - | likely |
| cartridge SRAM | 6bf8 | 1 | continue saved | 1 = a story game can be continued (CONTINUE on the title menu); set after each cleared stage, cleared when the course is finished | u8 | confirmed |
| cartridge SRAM | 6bf9 | 1 | continue stage | Stage reached in the story course | u8 | confirmed |
| cartridge SRAM | 6bfa | 1 | continue dancer | Dancer used in the story | u8 | likely |
| cartridge SRAM | 6bfb | 1 | continue course | Story course setting (course ends after 3, 6 or 8 stages for values 0, 1, 2) | u8 | likely |
| cartridge SRAM | 6bfc | 1 | continue phase | Story phase (0-2) within the course; picks which dance scene runs | u8 | likely |
| cartridge SRAM | 6bfd | 9 | continue song states | Per-song story progress: 1 = song still to dance in this course, cleared song by song | u8 x9 | likely |
| cartridge SRAM | 6c06 | 4 | dancer course unlocks | One flag per dancer: 1 = the long 8-stage course is unlocked for that dancer. Without it the course choice only offers the shorter two | u8 x4 | likely |
| cartridge SRAM | 6c0a | 13f6 | work memory | Working memory (name-entry buffer at 6c78, result counters at 6c50-6c54, menu state) | - | likely |
| built-in EEPROM | 0000 | 80 | not used | The console's own memory is not changed by the game | - | confirmed |

## Saved fields (14)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10958 | 5 | sram_signature_UCHI | code 4000:b730/b841; power-on trace | 4000:b841 |
| SRAM window 0x1094e | 2 | sram_frame_counter | code 4000:00e8; trace 4000:00e5 | 4000:00e8 |
| SRAM window 0x102ba | 9 | sram_song_open | code 4000:b804,4000:b3f8,4000:71f4 | 4000:b3f8,4000:b83c |
| SRAM window 0x1095e | 192 | sram_move_unlock | code 4000:b764,4000:621c | 4000:b764,4000:ba1c,4000:b5fc |
| SRAM window 0x10a1e | 1 | sram_level | code 4000:6b85,4000:b7ab; trace 4000:6a7b | 4000:6b8c,4000:6b91,4000:6bee,4000:6bf3,4000:ca19 |
| SRAM window 0x10a20 | 1 | sram_flag_extra_mode | code 4000:b7b0,4000:6690 | 4000:b7b0 |
| SRAM window 0x10a22 | 1 | sram_reserved_0a22 | code 4000:b7fa | 4000:b7fa |
| SRAM window 0x10a24 | 324 | sram_score_table | code 4000:b4ec,4000:b531,4000:cf0a,4000:cf46,4000:c511 | 4000:b531,4000:cf51,4000:b7ba |
| SRAM window 0x10b68 | 96 | sram_ddata_slots | code 4000:cb0d,4000:cbf4,4000:c6da; real-save diffs | 4000:cb0d,4000:cd5a,4000:b828 |
| SRAM window 0x10bc9 | 1 | sram_replay_valid | code 4000:7d6d | 4000:7d6d,4000:b7ff |
| SRAM window 0x10bca | 44 | sram_replay_header | code 4000:7cfd; real-save diff | 4000:7cfd |
| SRAM window 0x10bf6 | 3616 | sram_replay_inputs | code 4000:7d54,4000:1cd3; real-save diff | 4000:7d54 |
| SRAM window 0x16bf8 | 14 | sram_continue_block | code 4000:b443-b470,4000:64fe | 4000:b443,4000:b470,4000:b41c |
| SRAM window 0x16c06 | 4 | sram_dancer_course2_unlock | code 4000:b5fc,4000:6f03,4000:703b | 4000:b606,4000:b7e6 |

## Game code that changes saved values (34)

| Address | Name | Updates |
|---|---|---|
| 4000:00dd | boot_save_init | - |
| 4000:b730 | save_check_signature | (cur_dancer, cur_course, cur_song cleared) |
| 4000:b764 | save_format_defaults | all save fields |
| 4000:8d76 | data_reset_menu | (all via 4000:b764) |
| 4000:cb0d | ddata_slot_save | sram_ddata_slots |
| 4000:cd35 | ddata_slot_best_percent | sram_ddata_slots(+3) |
| 4000:cbf4 | ddata_slot_load | cur_song, cur_dancer, cur_course(=1), routine_edit |
| 4000:c6da | ddata_slot_draw | - |
| 4000:7cfd | replay_save | sram_replay_valid, sram_replay_header, sram_replay_inputs |
| 4000:1c7a | replay_pack | replay_pack_buf |
| 4000:1cd3 | replay_unpack | replay_frame_log |
| 4000:ca13 | replay_load | sram_level, cur_song, play_context, cur_dancer, cur_course, dance_context, stage(=0), routine_edit |
| 4000:b3ee | story_stage_clear_continue | sram_song_open, sram_continue_block |
| 4000:64fe | story_continue_load | cur_stage, cur_dancer, cur_course, story_phase, sched_stages |
| 4000:b4ec | score_rank_story | score_rank |
| 4000:b531 | score_insert_story | sram_score_table |
| 4000:cf0a | score_rank_free | score_rank |
| 4000:cf46 | score_insert_free | sram_score_table |
| 4000:c511 | score_page_draw | - |
| 4000:c48b | score_entry_draw | - |
| 4000:b5fc | story_reward_move | sram_dancer_course2_unlock, sram_move_unlock, ?sram_song_open |
| 4000:ba1c | move_unlock_base | sram_move_unlock(group starts) |
| 4000:6b80 | setup_level_change | sram_level |
| 4000:6a76 | setup_level_draw | - |
| 4000:7990 | result_percent_calc | result_percent |
| 4000:7900 | result_ratio_calc | result_judge_pct |
| 4000:9a15 | score_award | cur_score, judge totals |
| 4000:9f0e | frame_log_step | replay_frame_log, pad_latch |
| 4000:71f4 | song_list_pick | play_context(cur_song) |
| 4000:8556 | name_entry_step | - |
| 4000:8548 | name_entry_init | name_entry_state |
| 4000:870d | name_entry_edit | name_entry_buf |
| 4000:1c0c | text_draw | - |
| 4000:6f03 | dancer_flag_cache | dancer_flag_cache |
