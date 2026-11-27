---
id: inuyasha-fuuun-emaki-save-map
title: "Inuyasha: Fuuun Emaki — Save map"
sidebar_label: "Save map"
slug: /titles/inuyasha-fuuun-emaki-save-map
---

# Inuyasha: Fuuun Emaki: save map

Part of [Inuyasha: Fuuun Emaki](/titles/inuyasha-fuuun-emaki#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/inuyasha-fuuun-emaki/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/inuyasha-fuuun-emaki/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/inuyasha-fuuun-emaki/inuyasha-fuuun-emaki.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (30 fields, 12 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 20480 (0x5000) | working memory (low) | Game working memory kept in the battery RAM (screen, battle and script state). Not part of the save: at power-on nothing here is read before the game rewrites it. | mixed | confirmed |
| cartridge SRAM | 5000 | 2 | save type flags | Bit 0x10 = a story save exists (Continue resumes on the chapter map). Bit 0x20 = cleared-game save: the story restarts from the beginning but entries, techniques and counters are kept; written by a different save command that also resets the area number to 0x30. Either bit adds the third title menu item (Hundred-opponent mode) and the Continue choice. Other bits are always 0. | u16le bitflags (only 0x30 kept) | confirmed (bit 0x10); likely (bit 0x20 meaning) |
| cartridge SRAM | 5002 | 4 | obtained-entry flags | 32 flag bits. Bits 0-19 mark which of the 20 collectible entries (items/techniques that can be equipped) have been obtained; a story command sets bit N, the event menu and technique unlocks test bit N. Some upper bits double as story switches gating technique unlocks. New game starts with bits 0-3 and 16 set. | u32le bitflags (two u16le words) | likely |
| cartridge SRAM | 5006 | 40 (20 x 2) | entry counters | One use counter per collectible entry (20 entries, index 0-19). Raised by 1 (up to 0x1000) when that entry is used or earned, and shown as the entry level for equipped slots. Natural save: entry 16 = 1, all others 0. | u16le array [20] | likely |
| cartridge SRAM | 502e | 2 | return screen | Screen/mode number to return to; the save stores the remembered mode and loading puts it back as the current mode. Low byte used, high byte 0. Natural save: 0. | u16le (u8 used) | likely |
| cartridge SRAM | 5030 | 2 | map layout | Number of the chapter map layout; picks the ROM table that lists the map points. Set by a story command or by picking a destination in the event menu. Natural save (chapter 1, mountain): 0x1b. | u16le | likely |
| cartridge SRAM | 5032 | 2 | choice-menu number | Number selecting, together with the current mode, which ROM table row lists the destinations offered in the event choice menu; a story command sets it with a pending flag, and opening the map consumes the flag and shows the menu. Natural save: 0x0a. | u16le | likely |
| cartridge SRAM | 5034 | 2 | area number | Current area/scene number used by the story script to branch; areas 0x30/0x36/0x39/0x3c/0x3d/0x4c place the party at map point 0. Cleared-game save resets it to 0x30. Natural save: 0x30. | u16le | likely |
| cartridge SRAM | 5036 | 2 | map location | Index (0-39) of the map point where the party stands on the chapter map; loading puts it into both the cursor and the current-location variables. Natural save: 0x11 (point 17). | u16le | confirmed |
| cartridge SRAM | 5038 | 2 | console-memory byte | First byte of 10 bytes the game reads from the console's built-in memory at new game (the same read can also unlock an extra move bit for the first character). Saved and loaded but NOT covered by the check value, and nothing ever reads it back, so it has no effect. Natural save: 0. | u16le (u8 used) | guessed |
| cartridge SRAM | 503a | 2 | check value | 16-bit sum of the saved words (flags word masked to 0x30; skips 0x5038 and the per-point word +8) plus 0x17EF. On mismatch at load the game resets to new-game values and rewrites the save. | u16le sum16+0x17EF | confirmed |
| cartridge SRAM | 503c | 196 (0xc4) | unused | Never written by the save routine; zero. | - | confirmed |
| cartridge SRAM | 5100 | 4 | char record +00 (x5) | Not saved (always 0 in the save). Repeats for 5 character records at 0x5100 + 0x24 each. | - | confirmed |
| cartridge SRAM | 5104 | 2 | char level (x5) | Character level, 1 to 30. Gaining the remaining XP raises it by 1 and refills the XP field from a ROM table; battles and stat calculation read it. Natural save: all 1. | u16le | confirmed |
| cartridge SRAM | 5106 | 8 | char record +06  +0D (x5) | Not saved (always 0 in the save): derived battle stats, recomputed from level, ROM tables and stat bonuses whenever needed. | - | confirmed |
| cartridge SRAM | 510e | 2 | char XP to next level (x5) | Experience points still needed before the next level-up (new game: 50). Shown on the status screen. Natural save: all 50. | u16le | confirmed |
| cartridge SRAM | 5110 | 2 | char +10 (x5) | Unknown, always 0. Saved and loaded but nothing reads or changes it, so probably an unused leftover. | u16le | guessed |
| cartridge SRAM | 5112 | 8 (4 x 2) | char equipped slots (x5) | Four equip slots per character: index (0-19) of the collectible entry placed in the slot, 0xFFFF = empty. Natural save: all empty. | u16le [4] | likely |
| cartridge SRAM | 511a | 2 | char technique flags (x5) | Bit flags of the moves this character has unlocked; story commands OR bits in (only if the matching entry is owned), each character has a fixed mask (first 0x1FF, second 0x1F, third 0x03, fourth 0x07, fifth 0x0F). New game: 0x1F, 0x10, 0x01, 0x06, 0x07 (+0x100 on the first character if the console-memory read reports 0). Natural save: same as new game. | u16le bitflags | likely |
| cartridge SRAM | 511c | 8 (4 x 2) | char stat bonuses (x5) | Four bonus values added to the character's fighting stats when a fight starts (+1C capped at 100, +1E, +20, +22). Natural save: all 0. | u16le [4] | likely |
| cartridge SRAM | 51b4 | 204 (0xcc) | unused | Not written by the save routine; zero. | - | confirmed |
| cartridge SRAM | 5280 | 2 | map point flags (x40) | Flags of one chapter-map point; 40 records of 12 bytes at 0x5280 + 0x0C each. Bit 0x01 = point is present/selectable, 0x10 = its event is done, 0x40 = point created with no event value, 0x20 = special point that runs a fixed talk script (the old-man talk that offers saving) instead of its own event. Natural save: 5 points present (0, 8, 14, 17, 27). | u16le bitflags | likely |
| cartridge SRAM | 5282 | 2 | map point X (x40) | Horizontal position of the point on the map, in 1/16 pixel (ROM tile value x 128). | u16le | likely |
| cartridge SRAM | 5284 | 2 | map point Y (x40) | Vertical position of the point, same units. | u16le | likely |
| cartridge SRAM | 5286 | 2 | map point event (x40) | Scene/event number started when the party chooses this point; a story command can change it; 0 marks the point done. | u16le | likely |
| cartridge SRAM | 5288 | 2 | map point +08 (x40) | Not saved: live sprite handle. The save skips it and the load routine writes 0xFFFF here (into the save area itself); the save routine also resets the live copy to 0xFFFF. Not covered by the check value. | u16le (always 0xFFFF) | confirmed |
| cartridge SRAM | 528a | 2 | map point id (x40) | Point id (key into the ROM point table). Natural save ids: 0 (point 0), 0x16, 0x19, 0x04, 0x03. | u16le | likely |
| cartridge SRAM | 5460 | 2976 (0xba0) | working memory (mid) | Working memory (battle/menu state). Not read at power-on before being rewritten; not part of the save. | mixed | confirmed |
| cartridge SRAM | 6000 | 8192 (0x2000) | working memory (high, includes live copies) | Live game variables. 0x6000-0x60B3 hold the live character records, 0x6800-0x6866 the live progress values and 0x6870-0x6A4F the live map points that the save block copies; the rest is screen/battle state. Rewritten from the save block (or new-game values) when a game is started, so not part of the save itself (only a frame counter at 0x6810 is read before being written). | mixed | confirmed |
| built-in EEPROM | 0000 | 2048 | console memory | Not written by this game in any state (identical to the console default in every state). The game only reads a 10-byte block from it at new game and when continuing. | - | likely |

## Saved fields (16)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x15000-15001 | 2 | save_flags | code 4000:835b write, 4000:8503 load; diff new-game/story block; recomputed check | 4000:834d |
| SRAM window 0x15002-15005 | 4 | save_entry_flags | code 4000:838d/853a, 4000:8395/8542 | 4000:834d |
| SRAM window 0x15006-1502d | 40 | save_entry_counters | code 4000:839d-8435 / 4000:854a-85e5; diff (entry 16 = 1) | 4000:834d |
| SRAM window 0x1502e-1502f | 2 | save_return_mode | code 4000:8365/850f | 4000:834d |
| SRAM window 0x15030-15031 | 2 | save_map_layout | code 4000:836d/8517; diff 0 vs 0x1b | 4000:834d |
| SRAM window 0x15032-15033 | 2 | save_event_no | code 4000:8375/851f; diff 0 vs 0x0a | 4000:834d |
| SRAM window 0x15034-15035 | 2 | save_area_no | code 4000:837d/8527 | 4000:834d |
| SRAM window 0x15036-15037 | 2 | save_map_location | code 4000:8385/852f; map-move diff | 4000:834d |
| SRAM window 0x15038-15039 | 2 | save_console_byte | code 4000:843a/85e7; excluded from check | 4000:834d |
| SRAM window 0x1503a-1503b | 2 | save_checksum | code 4000:84ef write, 4000:869c verify; proven 155/155 | 4000:834d |
| SRAM window 0x1503c-150ff | 196 | save_reserved1 | code 4000:834d writes nothing here; all saves 0 | - |
| SRAM window 0x15100-151b3 | 180 | save_chars | code 4000:8449-84b0 / 85f6-865d | 4000:834d |
| SRAM window 0x151b4-1527f | 204 | save_reserved2 | code; all saves 0 | - |
| SRAM window 0x15280-1545f | 480 | save_map_points | code 4000:84bb-84e4 / 8668-8691; diff new-game/story | 4000:834d |
| SRAM window 0x10000-14fff | 20480 | sram_low | boot-time reads | many |
| SRAM window 0x15460-15fff | 2976 | sram_mid | boot-time reads | many |

## Game code that changes saved values (69)

| Address | Name | Updates |
|---|---|---|
| 4000:0ae1 | copy_into_v6816 *(guessed)* | - |
| 4000:0c1a | writes_17_vars_sram_6836_work_etc *(guessed)* | -, sram_6836_work, sram_6838_work, sram_683a_work, sram_683c_work, sram_683e_work, sram_6840_work, sram_6842_work, sram_6844_work, sram_6846_work, sram_6848_work, sram_684a_work, sram_684c_work, sram_684e_work, sra |
| 4000:0fea | set_sram_0c00_const *(guessed)* | sram_0c00 |
| 4000:106a | add_to_sram_0000_etc *(guessed)* | -, sram_0000, sram_0800, sram_0c00, sram_0c02 |
| 4000:1b3d | set_sram_60b4_const *(guessed)* | sram_60b4 |
| 4000:1d9c | set_sram_60c4_const *(guessed)* | sram_60c4 |
| 4000:2301 | battle_setup | fighter struct 0x7fxx from char level (+04,  table 0x6448) + stat bonuses (+1C..+23,  +1C cap 100) |
| 4000:25a9 | write_sram_60b6_etc *(guessed)* | sram_60b6, sram_60b8 |
| 4000:269f | script_set_map_layout | 0x6802 = operand |
| 4000:26bc | script_set_event_no | 0x6804 = operand,  0x6800 \|= 2 (pending) |
| 4000:26d4 | clear_bits_sram_6870 *(guessed)* | sram_6870 |
| 4000:26f8 | write_sram_60b8 *(guessed)* | sram_60b8 |
| 4000:2787 | set_sram_6812_const *(guessed)* | sram_6812 |
| 4000:2798 | set_bits_sram_60b4 *(guessed)* | sram_60b4 |
| 4000:2910 | script_or_char_tech_flags | char record +0x1A \|= operand,  gated by entry flags (ch0: 682a&1,  ch1: 6828&0x40,  ch2: 6828&0x20,  ch3: 6828&0x80,  ch4: 682a&8) |
| 4000:2980 | set_sram_601a_const *(guessed)* | sram_601a |
| 4000:29e9 | writes_6_vars_sram_60b6_etc *(guessed)* | sram_60b6, sram_60b7, sram_60b8, sram_6802, sram_6804, sram_6812 |
| 4000:2c9d | set_bits_sram_6870_etc *(guessed)* | sram_6870, sram_6876 |
| 4000:3624 | set_bits_sram_60b4_etc *(guessed)* | sram_60b4, sram_60b6, sram_60b8 |
| 4000:36b7 | set_sram_60b6_etc_const *(guessed)* | sram_60b6, sram_60b8 |
| 4000:3953 | set_sram_60b6_etc_const *(guessed)* | sram_60b6, sram_60b8 |
| 4000:3a6e | script_set_area_no | 0x6812 = operand |
| 4000:3a80 | script_set_entry_flag | 0x6828+ bit N = 1 |
| 4000:3ca8 | title_menu_input | title cursor 0x60d7; item count 3 if 0x6800&0x30 else 2 |
| 4000:3d23 | set_sram_60c4_const *(guessed)* | sram_60c4 |
| 4000:3e70 | story_menu | story submenu (adds Continue if 0x6800&0x30); new game (81c1) or Continue (84f8 + ieep re-read); 0x10 resumes map else story restarts with loaded data |
| 4000:3fd0 | boot_title_flow | boot: partial reset 6a54,  loader 84f8,  title loop 3d23 -> story 3e70 / versus+flag 805e |
| 4000:463e | write_sram_0000 *(guessed)* | sram_0000 |
| 4000:5135 | status_menu | char tech flags &= per-char mask (0:1ff 1:1f 2:3 3:7 4:f); sets 0x1cc6/0x1cc4; equip/status menu loop |
| 4000:5353 | write_sram_6012_etc *(guessed)* | sram_6012, sram_6014, sram_6016, sram_6018 |
| 4000:6860 | map_points_clear | clears live points unless 0x6800&0x10; creates point 0 at (0x680, 0x680) for areas 30/3d/39/4c/3c/36 |
| 4000:6935 | map_points_build | builds live points from ROM table (bank f2) keyed by mode+layout unless 0x6800&0x10; sets cursor/location |
| 4000:69b7 | add_sub_sram_6816_etc *(guessed)* | -, sram_6816, sram_6824 |
| 4000:6a54 | boot_partial_reset | 60b6=0,  entry flags f/1,  tech defaults,  6800/6802/6804/6806/6808/680a=0,  6812=0x30 |
| 4000:6ab3 | writes_6_vars_sram_681c_etc *(guessed)* | sram_681c, sram_681e, sram_6820, sram_6822, sram_6824, sram_6826 |
| 4000:6b24 | add_to_sram_6816_etc *(guessed)* | sram_6816, sram_681c |
| 4000:6c1b | add_to_sram_6816_etc *(guessed)* | sram_6816, sram_681c |
| 4000:76d6 | set_sram_681e_const *(guessed)* | sram_681e |
| 4000:777e | set_sram_681c_etc_const *(guessed)* | sram_681c, sram_6820, sram_6822, sram_6824, sram_6826 |
| 4000:790d | copy_into_sram_5980 *(guessed)* | sram_5980 |
| 4000:7974 | add_sub_sram_6864 *(guessed)* | -, sram_6864 |
| 4000:7a33 | add_sub_sram_6816_etc *(guessed)* | -, sram_6816, sram_685e, sram_6864 |
| 4000:7b64 | equip_to_level | per equip slot: 0x5986+i = entry idx (FFFF->0x13),  0x7f2e+i = its counter |
| 4000:805e | writes_13_vars_sram_5980_etc *(guessed)* | sram_5980, sram_5982, sram_5984, sram_6800, sram_681c, sram_681e, sram_6820, sram_6822, sram_6824, sram_6826, sram_685e, sram_6862, sram_6864 |
| 4000:81c1 | new_game_defaults | live progress/char/map defaults; 10 console-memory bytes via 8a87(10); byte0 -> 0x6866; 0x100 bit if read returns 0 |
| 4000:834d | save_write | save block + check 0x503a; clears live map +8 to FFFF |
| 4000:84f8 | save_load_and_check | live vars from save; forces save-copy map +8 to FFFF; check at 869c,  on mismatch 81c1+834d,  returns 1/0 |
| 4000:30c5 | script_save_story | 0x6800 \|= 0x10; save_write; 0x6800 &= ~0x30 (bits are transient live) |
| 4000:30ee | script_save_clear | 0x6800 \|= 0x20; 0x6812 = 0x30; save_write; 0x6800 &= ~0x30 |
| 4000:3a37 | script_save_noprompt | save_write; delay 0211(2) |
| 4000:2efc | save_yes_no_prompt | modal yes/no prompt; returns 1c97 (1 = yes) |
| 4000:713c | entry_counter_inc | counter[id] +1 cap 0x1000 via ROM table 0x70e4 + special-case bonus counters |
| 4000:747f | map_cursor_move | 0x6808 (d-pad,  skips inactive points,  wraps 0..39); chosen point event -> 0x60b8 |
| 4000:68de | map_point_create | one live point (flags, x, y, event, id) from ROM table |
| 4000:261d | script_set_point_event | map point +6 and done flag 0x10 |
| 4000:8a40 | console_memory_call | (thunk at 8a40) dispatcher 8a87 func 0-11; func 10 (8b78) reads console-memory block via port 0xBC |
| 4000:1b9e | story_script_run | runs ROM script bytes for mode/event via opcode table at 0x1c4c until 0xFF |
| 4000:4bc6 | status_redraw_a | redraws status screen incl. char level (+04) |
| 4000:5cbe | status_redraw_b | redraws XP/status panel incl. XP-to-next (+0E) |
| 4000:5e0e | level_up_apply | applies XP pot: +0E -= gain,  level +04 +1 (cap 30) with ROM table 0x8982 refill + carry |
| 4000:5eb9 | level_up_apply_b | same level-up loop as 5e0e (single-char variant) |
| 4000:60bf | level_up_fanfare | level-up celebration for 0x1cd8 gains |
| 4000:634b | char_stats_recalc | derives char +06..+0C from per-char base (0x6420),  level table (0x6448/0x644a) and saved bonuses +1C..+23 |
| 4000:71eb | event_menu_input | choice-menu cursor (0x681a) over 7284 list; A: 713c(id),  0x6802 = value,  done |
| 4000:7284 | event_list_build | builds choice list at 0x0004/0x0018 (count 0x0002) from ROM row [mode][0x6804],  filtered by entry flags |
| 4000:7303 | event_menu_show | runs 7284 then the 71eb choice menu with transition |
| 4000:7406 | map_input | map cursor: B returns to location (5); A on point: 0x20->3,  0x10->1,  0x40->4,  else event->60b8 (2); d-pad moves over present points |
| 4000:750c | map_loop | map main loop: clears live 0x30 bits,  consumes pending event (7303),  dispatches 7406 codes (2: point script,  3: mode-0xB talk script,  4: 6d03,  5: mode-0xC script) |
| 4000:0211 | delay_ticks | waits until tick counter 0x116 >= CX |
