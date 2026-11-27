---
id: gunpey-ex-save-map
title: "Gunpey EX — Save map"
sidebar_label: "Save map"
slug: /titles/gunpey-ex-save-map
---

# Gunpey EX: save map

Part of [Gunpey EX](/titles/gunpey-ex#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/gunpey-ex/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/gunpey-ex/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/gunpey-ex/gunpey-ex.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Suspended game scene (field 40), 5 to 10, with Swankit v0.1.1. Give it as `--value` `10`. Use a cartridge EEPROM backup and name the definition: v0.1.1 also writes a same-size console EEPROM file without complaint. Continuing uses up the suspend save. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (97 fields, 22 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 16 | magic | Format marker text "HENO_EX_VER_00.3"; if it does not match at power-on the game wipes and re-creates all save data | ascii | confirmed |
| cartridge EEPROM | 0x010 | 4 | endless best score | ENDLESS mode personal best score, stored in units of 100 points (screen shows value x 100) | u32le | confirmed |
| cartridge EEPROM | 0x014 | 2 | endless best panels | ENDLESS mode: panels erased (count, max 9999) at the time of the best score | u16le | confirmed |
| cartridge EEPROM | 0x016 | 2 | endless best rank | ENDLESS mode: performance rank 0-6 from score thresholds (50000/20000/10000/5000/1000/500), shown as icons on the record screen | u16le | likely |
| cartridge EEPROM | 0x018 | 24 | unused 018 | Unused padding of this mode's record block (always zero) | zero | confirmed |
| cartridge EEPROM | 0x030 | 4 | stage best score | STAGE mode personal best score, stored in units of 100 points (screen shows value x 100) | u32le | likely |
| cartridge EEPROM | 0x034 | 2 | stage best stage | STAGE mode: stage reached at the time of the best score | u16le | likely |
| cartridge EEPROM | 0x036 | 2 | stage best rank | STAGE mode: performance rank 0-6 from stage thresholds (70/50/30/20/10/5), shown as icons | u16le | likely |
| cartridge EEPROM | 0x038 | 24 | unused 038 | Unused padding of this mode's record block (always zero) | zero | confirmed |
| cartridge EEPROM | 0x050 | 2 | puzzle best no | PUZZLE mode best: highest puzzle number reached (record kept when this is equal or higher) | u16le | likely |
| cartridge EEPROM | 0x052 | 1 | puzzle best sec | PUZZLE mode best: clear-time seconds (low byte of the game timer) | u8 | likely |
| cartridge EEPROM | 0x053 | 1 | puzzle best min | PUZZLE mode best: clear-time minutes (low byte of the game timer) | u8 | likely |
| cartridge EEPROM | 0x054 | 2 | puzzle best rank | PUZZLE mode: performance rank 0-6 (rank 6 needs puzzle 100+ cleared in 60:00), shown as icons | u16le | likely |
| cartridge EEPROM | 0x056 | 2 | unused 056 | Unused (always zero) | zero | confirmed |
| cartridge EEPROM | 0x058 | 24 | unused 058 | Unused padding of this mode's record block (always zero) | zero | confirmed |
| cartridge EEPROM | 0x070 | 4 | time attack best score | TIME ATTACK mode personal best score, stored in units of 100 points (screen shows value x 100) | u32le | likely |
| cartridge EEPROM | 0x074 | 2 | time attack best panels | TIME ATTACK mode: panels erased (count) at the time of the best score | u16le | likely |
| cartridge EEPROM | 0x076 | 2 | time attack best rank | TIME ATTACK mode: performance rank 0-6 from score thresholds (2500/1500/800/500/300/200), shown as icons | u16le | likely |
| cartridge EEPROM | 0x078 | 24 | unused 078 | Unused padding of this mode's record block (always zero) | zero | confirmed |
| cartridge EEPROM | 0x090 | 4 | free best score | FREE mode personal best score, stored in units of 100 points (screen shows value x 100) | u32le | likely |
| cartridge EEPROM | 0x094 | 2 | free best panels | FREE mode: panels erased (count) at the time of the best score | u16le | likely |
| cartridge EEPROM | 0x096 | 2 | free best rank | FREE mode: performance rank 0-6 from score thresholds (5000/3500/2500/1500/1000/500), shown as icons | u16le | likely |
| cartridge EEPROM | 0x098 | 24 | unused 098 | Unused padding of this mode's record block (always zero) | zero | confirmed |
| cartridge EEPROM | 0x0b0 | 8 | play counter | Total play counter across all games (counts up once per game-loop tick during play) | u64le | likely |
| cartridge EEPROM | 0x0b8 | 24 | unused 0b8 | Unused (always zero; the live code saves only the 8 counter bytes) | zero | likely |
| cartridge EEPROM | 0x0d0 | 2 | history index | Next slot (0-9) of a 10-entry history list | u16le | confirmed |
| cartridge EEPROM | 0x0d2 | 6 | unused 0d2 | Unused (always zero) | zero | likely |
| cartridge EEPROM | 0x0d8 | 312 | history entries | 10 history entries 0x20 apart: 2-byte outcome code 0-3 at +0 (shown as an icon) and 16 detail bytes at +8; entries 0-8 have an 8-byte gap after them, entry 9 ends at 0x20f | 10 x \{u16le, pad 6, 16 bytes\} with stride 0x20 (last entry 24 bytes, no trailing gap) | likely |
| cartridge EEPROM | 0x210 | 32 | scene unlocked | One flag per background scene (32 scenes): 1 = scene available; scenes 0, 5, 10, 15 and 20 start unlocked | u8 x32 (0/1) | confirmed |
| cartridge EEPROM | 0x230 | 5 | mode scene | Per game mode (ENDLESS, STAGE, PUZZLE, TIME ATTACK, FREE): the background scene the mode is on; defaults 0,5,10,15,20 | u8 x5 | confirmed |
| cartridge EEPROM | 0x235 | 3 | mode scene pad | Padding of the scene block (written as zero with it) | zero | confirmed |
| cartridge EEPROM | 0x238 | 8 | unused 238 | Unused (always zero) | zero | likely |
| cartridge EEPROM | 0x240 | 32 | unknown 240 | Cleared when save data is created; no other use found | zero | guessed |
| cartridge EEPROM | 0x260 | 16 | continue marker | Suspend-save marker text "EXIST_CONTINUE_D": present = CONTINUE is offered on the title menu; erased again when the saved game is resumed | ascii | confirmed |
| cartridge EEPROM | 0x270 | 2 | rng a | Random number generator state, word 1 | u16le | confirmed |
| cartridge EEPROM | 0x272 | 2 | rng b | Random number generator state, word 2 | u16le | confirmed |
| cartridge EEPROM | 0x274 | 2 | game state | Game program state at the moment of saving | u16le (low byte used) | likely |
| cartridge EEPROM | 0x276 | 2 | mode | Game mode + 6 (6 ENDLESS, 7 STAGE, 8 PUZZLE, 9 TIME ATTACK, 10 FREE); verified save: 7 = STAGE | u16le (low byte used) | confirmed |
| cartridge EEPROM | 0x278 | 2 | sub state | Game sub-state at save | u16le (low byte used) | likely |
| cartridge EEPROM | 0x27a | 2 | state aux | Saved copy of a state value | u16le | guessed |
| cartridge EEPROM | 0x27c | 2 | scene | Background scene of the saved game (verified save: 5, the castle scene) | u16le | confirmed |
| cartridge EEPROM | 0x27e | 2 | unknown 27e | Game variable (verified save: 4) | u16le | guessed |
| cartridge EEPROM | 0x280 | 4 | score | Current score in units of 100 points (max 999999 = 99999900 on screen) | u32le | confirmed |
| cartridge EEPROM | 0x284 | 2 | score gain | Points (x100) being added for the current clear | u16le | likely |
| cartridge EEPROM | 0x286 | 2 | panels erased | Panels erased in this game (max 9999) | u16le | likely |
| cartridge EEPROM | 0x288 | 2 | unknown 288 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x28a | 2 | unknown 28a | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x28c | 8 | play counter copy | Copy of the total play counter (same variable as 0x0b0; verified save: 677) | u64le | confirmed |
| cartridge EEPROM | 0x294 | 2 | panel count | PANEL number shown on screen (verified save: 15, "PANEL 015") | u16le | confirmed |
| cartridge EEPROM | 0x296 | 2 | timer min | Game timer minutes, 0-100 (count-up cap) or counting down | u16le | likely |
| cartridge EEPROM | 0x298 | 2 | timer sec | Game timer seconds, 0-59 | u16le | likely |
| cartridge EEPROM | 0x29a | 2 | timer frames | Game timer frames, 0-74 (75 per second) | u16le | likely |
| cartridge EEPROM | 0x29c | 2 | timer countdown | Nonzero = the timer counts down instead of up | u16le | likely |
| cartridge EEPROM | 0x29e | 2 | rank | Current performance rank 0-6 (same scale as the best-record ranks) | u16le | likely |
| cartridge EEPROM | 0x2a0 | 2 | stage | Stage/puzzle number (verified save: 1, "STAGE 1") | u16le | confirmed |
| cartridge EEPROM | 0x2a2 | 2 | level | Level: +1 each time panel progress reaches the threshold | u16le | likely |
| cartridge EEPROM | 0x2a4 | 2 | panel threshold | Panels needed per level (starts at 12 in every mode; verified save: 12) | u16le | likely |
| cartridge EEPROM | 0x2a6 | 2 | panel progress | Panel progress toward the next level | u16le | likely |
| cartridge EEPROM | 0x2a8 | 12 | game vars 2a8 | Further game variables of the running game | u16le x6 | guessed |
| cartridge EEPROM | 0x2b4 | 2 | unknown 2b4 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x2b6 | 2 | unknown 2b6 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x2b8 | 4 | game vars 2b8 | Game variables (verified save: 0x0105, 0) | u16le x2 | guessed |
| cartridge EEPROM | 0x2bc | 4 | game vars 2bc | Game variables (verified save: 1, 0) | u16le x2 | guessed |
| cartridge EEPROM | 0x2c0 | 2 | unknown 2c0 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x2c2 | 2 | unknown 2c2 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x2c4 | 32 | game vars 2c4 | Game variables (verified save: 0x74fc, 0x00f0, ...) | u16le x16 | guessed |
| cartridge EEPROM | 0x2e4 | 2 | unknown 2e4 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x2e6 | 2 | unknown 2e6 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x2e8 | 2 | unknown 2e8 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x2ea | 2 | unknown 2ea | Game variable (verified save: 1) | u16le | guessed |
| cartridge EEPROM | 0x2ec | 96 | board a | Playfield data, first array of 48 words (cell encoding unknown) | u16le x48 | likely |
| cartridge EEPROM | 0x34c | 96 | board b | Playfield data, second array of 48 words (all zero in verified save) | u16le x48 | likely |
| cartridge EEPROM | 0x3ac | 96 | board c | Playfield data, third array of 48 words (cell encoding unknown) | u16le x48 | likely |
| cartridge EEPROM | 0x40c | 8 | game vars 40c | Further game variables (zero in verified save) | u16le x4 | guessed |
| cartridge EEPROM | 0x414 | 8 | game vars 414 | Further game variables (zero in verified save) | u16le x4 | guessed |
| cartridge EEPROM | 0x41c | 2 | unknown 41c | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x41e | 2 | unknown 41e | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x420 | 2 | unknown 420 | Game variable (verified save: 1) | u16le | guessed |
| cartridge EEPROM | 0x422 | 2 | unknown 422 | Game variable (verified save: 487) | u16le | guessed |
| cartridge EEPROM | 0x424 | 16 | game vars 424 | Further game variables (zero in verified save) | u16le x8 | guessed |
| cartridge EEPROM | 0x434 | 8 | game vars 434 | Further game variables (zero in verified save) | u16le x4 | guessed |
| cartridge EEPROM | 0x43c | 4 | game vars 43c | Further game variables (zero in verified save) | u16le x2 | guessed |
| cartridge EEPROM | 0x440 | 2 | unknown 440 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x442 | 2 | panel dec | Panels subtracted from the PANEL count when a clear is scored | u16le | likely |
| cartridge EEPROM | 0x444 | 2 | panels this clear | Panels erased by the current clear (added to the total, then zeroed) | u16le | likely |
| cartridge EEPROM | 0x446 | 6 | game vars 446 | Further game variables (zero in verified save) | u16le x3 | guessed |
| cartridge EEPROM | 0x44c | 2 | clear aux | Per-clear value, zeroed together with the score add | u16le | likely |
| cartridge EEPROM | 0x44e | 16 | game vars 44e | Further game variables (zero in verified save) | u16le x8 | guessed |
| cartridge EEPROM | 0x45e | 2 | unknown 45e | Game variable (verified save: 676) | u16le | guessed |
| cartridge EEPROM | 0x460 | 2 | unknown 460 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x462 | 2 | unknown 462 | Game variable (zero in verified save) | u16le | guessed |
| cartridge EEPROM | 0x464 | 2 | unknown 464 | Game variable (verified save: 0xd382) | u16le | guessed |
| cartridge EEPROM | 0x466 | 8 | game vars 466 | Further game variables (zero in verified save) | u16le x4 | guessed |
| cartridge EEPROM | 0x46e | 18 | unused 46e | Unused (always zero) | zero | likely |
| cartridge EEPROM | 0x480 | 2 | wondergate id | Online-feature id word (only the low 4 bits are used) | u16le | likely |
| cartridge EEPROM | 0x482 | 16 | wondergate data | Online-feature payload, 8 words | u16le x8 | likely |
| cartridge EEPROM | 0x492 | 878 | unused tail | Unused (always zero) | zero | likely |

## Saved fields (32)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0e46 | 32 | eep_scratch | code e000:40c0,4192,44a4,44c8,44fa,451e,4536,4558; decomp clean | e000:4192,e000:44a4,e000:44fa,e000:469c |
| 0x12e4 | 8 | rec_endless | code f000:5e06 -> e000:4226; diff game-over save | f000:5ec0 |
| 0x12ec | 8 | rec_stage | code f000:5edc tail store verified | f000:5f96 |
| 0x12f4 | 6 | rec_puzzle | code f000:5fb2 (DL=[0eb2] sec, AL=[0eb0] min) | f000:6052 |
| 0x12fa | 8 | rec_timeattack | code f000:606e tail store verified | f000:6128 |
| 0x1302 | 8 | rec_free | code f000:6144 tail store verified | f000:61fe |
| 0x0ea6 | 8 | play_counter | code f000:6bcc,6fec,76ec,7c6c,815c,82ec; diffs show 2505, 7897 | f000:6bcc (+5 more) |
| 0x0e6e | 2 | history_idx | code e000:43ea/443e decomp | e000:43ea |
| 0x1158 | 2 | history_val | setters f000:83e3..9b43 (0-3); display f000:b98c masks &3 | f000:83e3.. (9 sites) |
| 0x135e | 16 | history_data | code e000:43ea writer, f000:b9f8 display | unknown |
| 0x0e0a | 2 | rng_a | code e000:0b08 decomp (e0a=old e0c) | e000:0b08 |
| 0x0e0c | 2 | rng_b | code e000:0b08 decomp (e0c=AX+e0c+0x3711) | e000:0b08 |
| 0x0e8e | 1 | game_state | code f000:b2ec sets 0x85 etc. | f000:b2ec,e000:56c3 |
| 0x0e90 | 1 | game_mode | code f000:a85a (index=value-6); verified STAGE save=7 | e000:47d4 (+9) |
| 0x0e92 | 1 | sub_state | code f000:ad82/ad95 set 2/4 | f000:ad82.. |
| 0x0e94 | 2 | state_aux | code: suspend table | unknown |
| 0x0e96 | 2 | scene | code f000:a85f,b45d; verified =5 | f000:6e97 (+13) |
| 0x0e98 | 2 | unk_0e98 | code: suspend table | unknown |
| 0x0e9a | 4 | score | code f000:347c-349c; verified 0 | f000:347f,f000:4066,f000:43e1 |
| 0x0ea0 | 2 | panels_erased | code f000:34a2 (adds [112e]) | f000:34a5 |
| 0x0eae | 1 | panel_display | code f000:34d9,3c39; verified PANEL 015 | f000:3c39 |
| 0x0eb0 | 2 | timer_min | code f000:398e (count up) / 39ca (count down); init 100 at 3bd7 | f000:39b4,39ff |
| 0x0eb2 | 2 | timer_sec | code f000:398e/39ca; wrap 60 | f000:39a6,3a09 |
| 0x0eb4 | 2 | timer_frames | code f000:398e/39ca; wrap 75 | f000:3998,39ea |
| 0x0eb6 | 2 | timer_countdown | code f000:39ca (0 = count up) | unknown |
| 0x0eb8 | 2 | rank_now | code per-mode ladders f000:5996/5a1a/5a74/5af4/5b66; icons f000:5bfb | f000:59a8.. (35 sites) |
| 0x0eba | 2 | stage_no | code f000:3c3e (inc); verified STAGE 1 | f000:3c3e |
| 0x0f0e | 96 | board_a | suspend table e000:49f0; verified partly nonzero | unknown |
| 0x0fce | 96 | board_b | suspend table; all zero in verified save | unknown |
| 0x108e | 96 | board_c | suspend table; verified partly nonzero | unknown |
| 0x13d0 | 2 | wg_live_id | code f000:c7ea write, f000:c81e+bab0 read&mask | f000:bab0,f000:c856 |
| 0x13d2 | 16 | wg_live_data | code f000:c7ea/c81e; zero in all saves | f000:bab0,f000:c95a |

## Game code that changes saved values (48)

| Address | Name | Updates |
|---|---|---|
| e000:464e | eep_write_words | EEPROM words at DI/2.. (CX/2 words) |
| e000:469c | eep_read_words | RAM words at DI |
| e000:46ec | eep_fill | EEPROM bytes BX..BX+CX (word fill with AX) |
| e000:10eb | eep_write_word | one EEPROM word at BX |
| e000:1045 | eep_read_word | DX = one EEPROM word at BX |
| e000:40c0 | eep_boot_check | whole layout on magic mismatch |
| e000:4136 | eep_clear_records | EEPROM 0x010-0x20f |
| e000:4192 | eep_reset_scene_tables | EEPROM 0x210-0x22f,  0x230-0x237 |
| e000:420a | eep_clear_continue_marker | EEPROM 0x260-0x26f |
| e000:4218 | eep_clear_240 | EEPROM 0x240-0x25f |
| e000:4226 | eep_save_records | EEPROM 0x010-0x097,  0x0b0-0x0b7 |
| e000:4308 | eep_load_records | RAM 12e4-1309,  0ea6 |
| e000:4484 | eep_save_counter16_unused | (none: dead code) |
| e000:4493 | eep_load_counter16_unused | (none: dead code) |
| e000:43ea | eep_history_append | EEPROM 0x0d0,  0x0d8+i*0x20 |
| e000:443e | eep_history_read | RAM 0e6e, 1158, 135e |
| e000:44a4 | eep_scene_unlock | EEPROM 0x210+AX = 1 |
| e000:44c8 | eep_scene_is_unlocked | (test only,  ZF) |
| e000:44fa | eep_mode_scene_set | EEPROM 0x230+AX = DL |
| e000:451e | eep_mode_scene_get | AX = scene |
| e000:4536 | eep_continue_exists | (test only,  ZF) |
| e000:4558 | eep_continue_mark | EEPROM 0x260-0x26f |
| e000:458a | eep_continue_save | EEPROM 0x270-0x46d |
| e000:45ec | eep_continue_load | RAM per table e000:49f0 |
| e000:0b08 | rng_next | 0e0a,  0e0c (=AX+0e0c+0x3711) |
| e000:0b1e | mem_compare | (test only,  ZF) |
| e000:0b36 | mem_copy | RAM DI |
| e000:5d6f | title_menu_continue_check | 0e77 (=0 when marker present) |
| f000:ad9b | pause_save_yes | calls e000:458a then e000:4558 |
| f000:addd | title_continue_load | calls e000:45ec then e000:420a |
| f000:5e06 | rec_update_endless | RAM 12e4-12eb saved + top-3 130a-131b (unsaved) |
| f000:5edc | rec_update_stage | RAM 12ec-12f3 saved + top-3 131c-132c |
| f000:5fb2 | rec_update_puzzle | RAM 12f4-12f9 saved + top-3 132e-1339 |
| f000:606e | rec_update_timeattack | RAM 12fa-1301 saved + top-3 133a-134a |
| f000:6144 | rec_update_free | RAM 1302-1309 saved + top-3 134c-135c |
| f000:5996 | rank_endless | 0eb8 rank 0-6 |
| f000:5a1a | rank_stage | 0eb8 rank 0-6 |
| f000:5a74 | rank_puzzle | 0eb8 rank 0-6 |
| f000:5af4 | rank_timeattack | 0eb8 rank 0-6 |
| f000:5b66 | rank_free | 0eb8 rank 0-6 |
| f000:347c | score_add | 0e9a/0e9c score,  0ea0 panels,  0ebc level,  0eae PANEL |
| f000:398e | timer_count_up | 0eb0 min,  0eb2 sec,  0eb4 frames (+1 tick,  caps 100/60/75) |
| f000:39ca | timer_count_down | 0eb0/0eb2/0eb4 (-1 tick,  borrows) |
| f000:69e0 | rank_tables_reset | RAM 130a-135c = ROM defaults |
| f000:c81e | wg_data_read | RAM 15d9-15e9 |
| f000:c7ea | wg_data_write | EEPROM words 0x240-0x248 (bytes 0x480-0x491) |
| f000:bab0 | wondergate_menu_init | RAM 13d0-13e0 via 15d9 shadow |
| f000:b970 | history_screen_show | screen |
