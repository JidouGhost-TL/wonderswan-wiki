---
id: with-you-mitsumete-itai-save-map
title: "With You: Mitsumete Itai — Save map"
sidebar_label: "Save map"
slug: /titles/with-you-mitsumete-itai-save-map
---

# With You: Mitsumete Itai: save map

Part of [With You: Mitsumete Itai](/titles/with-you-mitsumete-itai#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/with-you-mitsumete-itai/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/with-you-mitsumete-itai/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/with-you-mitsumete-itai/with-you-mitsumete-itai.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (53 fields, 24 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 0x20 | unused (slot 0 position) | Never written; list position 0 is the Exit entry, so no file is stored here | zero | likely |
| cartridge EEPROM | 0x020 | 2 | header magic | The letters "WY"; without them the game treats the save memory as empty: it clears the header and marks every file empty | ascii | confirmed |
| cartridge EEPROM | 0x022 | 2 | last file used | Number (1-11) of the file saved most recently; the file list opens with the cursor on it | u16le | confirmed |
| cartridge EEPROM | 0x024 | 12 | shared story flags | Story flags 104-199 kept for all files: every save adds (bitwise OR) the flags reached in the current game; read back by an extras-type screen | bitflags (flag n = byte (n-104)/8, bit (n-104)%8) | confirmed (what each flag marks: guessed) |
| cartridge EEPROM | 0x030 | 0x70 | unused header space | Cleared by the erase-all routine, never written otherwise | zero | confirmed |
| cartridge EEPROM | 0x0a0 | 1 | file used / chapter | Chapter number plus 1 (1 = prologue); 0 means the file is empty (NO DATA). Files 1-11 start at file number x 0xA0; every offset below is for file 1 | u8 | confirmed |
| cartridge EEPROM | 0x0a1 | 1 | list value from story variable 24 | Low byte of story variable 24, copied into the file header next to the date; meaning unknown (0 in all saves) | u8 | guessed |
| cartridge EEPROM | 0x0a2 | 1 | month | In-story calendar month shown in the file list | u8 | confirmed |
| cartridge EEPROM | 0x0a3 | 1 | day | In-story calendar day shown in the file list | u8 | confirmed |
| cartridge EEPROM | 0x0a4 | 8 | first name | Player's first name, 4 full-width characters | Shift-JIS, each character a 16-bit little-endian word (second byte stored first) | confirmed |
| cartridge EEPROM | 0x0ac | 3 | padding | Gap between the two name buffers; zero in all saves | padding (no code reads or writes these bytes) | likely |
| cartridge EEPROM | 0x0af | 8 | last name | Player's last name, 4 full-width characters | Shift-JIS, 16-bit little-endian words | confirmed |
| cartridge EEPROM | 0x0b7 | 3 | padding | Gap between the last name and the story variables; zero in all saves | padding (no code reads or writes these bytes) | likely |
| cartridge EEPROM | 0x0ba | 2 | story variable 0 | First of 28 16-bit story variables used by the scenario script (variable n at 0x0ba + 2n) | u16le | likely |
| cartridge EEPROM | 0x0bc | 2 | story variable 1 (return point) | Script position the scenario can jump back to; set together with the current position | u16le | confirmed |
| cartridge EEPROM | 0x0be | 2 | story variable 2 (feeling gauge A) | One side of the two-sided feeling gauge; starts at 1100, scenario choices add or subtract | u16le | likely |
| cartridge EEPROM | 0x0c0 | 2 | story variable 3 (feeling gauge B) | Other side of the gauge; starts at 1101 | u16le | likely |
| cartridge EEPROM | 0x0c2 | 0x1e | story variables 4-18 | Further scenario variables; zero in all saves so far | u16le x15 | unknown |
| cartridge EEPROM | 0x0e0 | 2 | story variable 19 | Scenario variable, 1 in all saves | u16le | unknown |
| cartridge EEPROM | 0x0e2 | 2 | story variable 20 | Scenario variable, zero in all saves | u16le | unknown |
| cartridge EEPROM | 0x0e4 | 2 | story variable 21 (last choice) | Number (from 1) of the last answer picked in a choice menu | u16le | likely |
| cartridge EEPROM | 0x0e6 | 2 | story variable 22 (date) | In-story date as month x 100 + day; source of the month/day in the file header | u16le | confirmed |
| cartridge EEPROM | 0x0e8 | 2 | story variable 23 | Scenario variable, zero in all saves | u16le | unknown |
| cartridge EEPROM | 0x0ea | 2 | story variable 24 | Scenario variable whose low byte is also copied to 0x0a1; zero in all saves | u16le | unknown |
| cartridge EEPROM | 0x0ec | 6 | story variables 25-27 | Scenario variables; zero in all saves | u16le x3 | unknown |
| cartridge EEPROM | 0x0f2 | 2 | scene number | Number of the scenario script being played; it selects the script's place in the cartridge | u16le | confirmed |
| cartridge EEPROM | 0x0f4 | 1 | script bank | Cartridge bank of the current script (looked up from the scene number) | u8 | confirmed |
| cartridge EEPROM | 0x0f5 | 2 | script start | Address of the current script inside its bank | u16le | confirmed |
| cartridge EEPROM | 0x0f7 | 2 | script block | Block (label) inside the current script where play continues | u16le | likely |
| cartridge EEPROM | 0x0f9 | 2 | message counter | How many steps into the current block play has gone; resuming skips to this point | u16le | confirmed |
| cartridge EEPROM | 0x0fb | 2 | unknown script state | Cleared when a script starts; zero in all saves | u16le | unknown |
| cartridge EEPROM | 0x0fd | 1 | message speed | Text speed option 0 (slow) to 5 (fast); default 2 | u8 | confirmed |
| cartridge EEPROM | 0x0fe | 1 | page wait | Page-wait option: 0 = wait for a button at each page, 1 = do not wait | u8 | confirmed |
| cartridge EEPROM | 0x0ff | 1 | auto-advance time | Auto-advance option 0 (short) to 5 (long); default 2 | u8 | confirmed |
| cartridge EEPROM | 0x100 | 1 | unknown display setting | Set to 1 at new game; 1 in all saves | u8 | unknown |
| cartridge EEPROM | 0x101 | 5 | text window / speaker state | Display state used by the text routines; new game sets ff ff | bytes | guessed |
| cartridge EEPROM | 0x106 | 5 | character pictures on screen | Picture numbers of the characters shown (ff = none), restored on load | u8 x5 | likely |
| cartridge EEPROM | 0x10b | 5 | second picture set | Picture numbers set by a script command (slot n = command argument); ff = none | u8 x5 | likely |
| cartridge EEPROM | 0x110 | 1 | picture number A | Picture shown (ff = none); new game sets ff | u8 | likely |
| cartridge EEPROM | 0x111 | 1 | background picture | Background/event picture number used to pick graphics from the picture table (ff = none) | u8 | likely |
| cartridge EEPROM | 0x112 | 5 | previous character pictures | Copy of the on-screen character pictures made when the picture changes | u8 x5 | confirmed |
| cartridge EEPROM | 0x117 | 2 | previous pictures A/background | Copies of the picture-A and background bytes | u8 x2 | confirmed |
| cartridge EEPROM | 0x119 | 1 | music requested | Background music number to play (100 = none) | u8 | likely |
| cartridge EEPROM | 0x11a | 1 | music playing | Music number currently playing | u8 | likely |
| cartridge EEPROM | 0x11b | 2 | screen fade state 1 | Saved screen fade/brightness value, put back on load | u16le | likely |
| cartridge EEPROM | 0x11d | 1 | screen fade state 2 | Saved fade level, put back on load | u8 | likely |
| cartridge EEPROM | 0x11e | 1 | screen fade state 3 | Saved fade mode, put back on load | u8 | likely |
| cartridge EEPROM | 0x11f | 1 | chapter | Chapter number (0 = prologue), set by the scenario; header byte 0x0a0 is this plus 1 | u8 | confirmed |
| cartridge EEPROM | 0x120 | 1 | padding | Padding after the chapter byte; zero in all saves | padding (no code reads or writes this byte) | likely |
| cartridge EEPROM | 0x121 | 11 | story flags 0-87 | Per-file scenario flags (flag n = byte n/8, bit n%8) | bitflags | confirmed |
| cartridge EEPROM | 0x12c | 0x14 | gap between files | Not written; the next file starts at 0x140 | zero | confirmed |
| cartridge EEPROM | 0x140 | 0x640 | files 2-11 | Same layout as file 1, file n at n x 0xA0 (file 11 ends at 0x76b) | as file 1 | confirmed |
| cartridge EEPROM | 0x76c | 0x94 | unused | Never written | zero | confirmed |

## Saved fields (37)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0c35 | 12 | shared_flags | code f000:1d2c reads, f000:1d78/1def OR 0ccf-0cda in (write-watch PC 1ddc) and write via f000:1d53 | f000:1d2c,f000:1d78,f000:1def |
| 0x0c41 | 0x8c | save_file_image | code f000:1cf4 writes 0x46 words from it, f000:1cba reads into it; diffs | f000:1d78,f000:1cba,f000:aab9 |
| 0x0c41 | 1 | file_chapter_plus1 | code f000:1d78 = [0cc0]+1 (write-watch PC 1db0) | f000:1d78 |
| 0x0c42 | 1 | file_var24_lo | code f000:1d78 (write-watch PC 1db6) | f000:1d78 |
| 0x0c43 | 2 | file_month_day | code f000:1d78 div by 100 of 0c87 (write-watch PCs 1dc4/1dc8) | f000:1d78 |
| 0x0c45 | 8 | first_name | code f000:2e26 (index 0675); name screen | f000:2e26,f000:3b90 |
| 0x0c4d | 3 | pad_names_1 | code (no references in any decompiled function); zero in all saves | - |
| 0x0c50 | 8 | last_name | code f000:2e26 (index 0674); name screen | f000:2e26 |
| 0x0c58 | 3 | pad_names_2 | code (no references); zero in all saves | - |
| 0x0c5b | 0x38 | story_vars | code f000:74c5,f000:75a5,f000:7729,f000:7750 index 0c5b+2n | script ops in f000:6ea0 |
| 0x0c5d | 2 | story_var1_return_point | code f000:7729 (n=1 also sets 0c98), f000:6ea0 op 0x65 | f000:6ea0 |
| 0x0c5f | 2 | feeling_gauge_a | code f000:0060, f000:6ea0 ops 0x68 (+10), 0x71 (-20); f000:8120 reads | f000:0060,f000:6ea0 |
| 0x0c61 | 2 | feeling_gauge_b | code f000:0060, f000:6ea0 ops 0x67 (+10), 0x70 (-20), 0x72/0x73 (-10); f000:8120 | f000:0060,f000:6ea0 |
| 0x0c85 | 2 | story_var21_last_choice | code f000:6e45 (from 06af+1), f000:88a2 (from 066d+1) | f000:6e45,f000:88a2 |
| 0x0c87 | 2 | story_date | code f000:1d78 /100; played save 528 shown as May 28 | script ops (var 22) |
| 0x0c93 | 2 | scene_number | code f000:6ea0 op 0xf0, f000:20b0 clears | f000:6ea0,f000:20b0 |
| 0x0c95 | 3 | script_bank_offset | code f000:6ea0 op 0x66, f000:20b0 (bank default c0), f000:20fe sets ROM banks | f000:6ea0,f000:20b0 |
| 0x0c98 | 2 | script_block | code f000:6ea0, f000:20fe compares | f000:6ea0,f000:7729 |
| 0x0c9a | 2 | message_counter | code f000:20fe/f000:6ea0; only byte changing when only more text is read | f000:6ea0 |
| 0x0c9c | 2 | script_state_0c9c | code f000:20b0 clears it | f000:20b0 |
| 0x0c9e | 1 | opt_message_speed | code f000:a061; option-change diff | f000:a061,f000:0060 |
| 0x0c9f | 1 | opt_page_wait_off | code f000:a061; option-change diff | f000:a061,f000:0dd0 |
| 0x0ca0 | 1 | opt_auto_advance | code f000:a061 | f000:a061,f000:0060 |
| 0x0ca1 | 1 | disp_0ca1 | code f000:0060 writes 1; no other references | f000:0060 |
| 0x0ca2 | 5 | text_window_state | code f000:617e/f000:621b/f000:62b8 read 0ca2-0ca3; f000:0060 sets ff ff | f000:0060,f000:617e |
| 0x0ca7 | 5 | char_pictures | code f000:0060,f000:9a41,f000:5c10,f000:82c0 | f000:6ea0,f000:9a41 |
| 0x0cac | 5 | picture_set2 | code f000:6ea0 op 0x69 | f000:6ea0 |
| 0x0cb1 | 1 | pic_a | code f000:6ea0, f000:82c0 backs it up to 0cb8 | f000:6ea0,f000:9a41 |
| 0x0cb2 | 1 | background_picture | code f000:582e,f000:5b88; writers f000:4a73,f000:9564,f000:95fd,f000:b014,f000:ba92 | f000:6ea0,f000:4a73,f000:9564 |
| 0x0cb3 | 5 | prev_char_pics | code f000:82c0 copies 0ca7.. to 0cb3.. | f000:82c0 |
| 0x0cb8 | 2 | prev_pic_ab | code f000:82c0 (0cb8 = 0cb1, 0cb9 = 0cb2) | f000:82c0 |
| 0x0cba | 1 | music_request | code f000:1b33,f000:1ab5 | f000:6ea0,f000:50a5,f000:9a41,f000:b71f |
| 0x0cbb | 1 | music_playing | code f000:1b33,f000:5301; loaders set 0cba+1 to force restart | f000:1b33,f000:5301,f000:ac75,f000:5395 |
| 0x0cbc | 4 | fade_state | code f000:20fe saves, f000:a292 state 5 restores | f000:20fe |
| 0x0cc0 | 1 | chapter | code f000:9a41 site 9d76 (0684-1 when 1&lt;0684&lt;4) | f000:9a41 |
| 0x0cc1 | 1 | pad_chapter | code (no references); zero in all saves | - |
| 0x0cc2 | 11 | story_flags_file | code f000:7540/7563/7582 | f000:6ea0 (flag ops) |

## Game code that changes saved values (33)

| Address | Name | Updates |
|---|---|---|
| f000:1d78 | save_file | EEPROM 0x20 'WY',  0x22 last file,  0x24 shared flags,  file n; RAM 0c41-0c44,  0c35 |
| f000:1cf4 | eeprom_write_file | EEPROM words 0x50*n .. +0x45 |
| f000:1cba | eeprom_read_file | RAM 0c41-0ccc |
| f000:1e18 | read_file_list | RAM 0c34,  0b16 (11 x 0x1a bytes) |
| f000:1c92 | erase_all | EEPROM words 0x10-0x4f and first word of files 1-11 |
| f000:1c70 | erase_header | EEPROM words 0x10-0x4f |
| f000:1c60 | eeprom_write_enable | EEPROM EWEN |
| f000:1d2c | eeprom_read_shared_flags | RAM at SI (0c35) |
| f000:1d53 | eeprom_write_shared_flags | EEPROM words 0x12-0x17 |
| f000:1def | merge_shared_flags | EEPROM 0x24,  RAM 0c35 |
| f000:a95c | file_list_input | 0066 |
| f000:ab02 | save_screen | 0066,  EEPROM via 1d78/1c92 |
| f000:ac75 | load_screen | 0066,  RAM file image via 1cba |
| f000:5395 | title_continue | 0066,  RAM file image via 1cba |
| f000:aab9 | clear_list_ram | RAM 0c41 (0x18 bytes),  0b16,  0c34 |
| f000:0060 | new_game_init | 0c5f,  0c61,  0c9e-0ca3,  0ca7-0cb2 |
| f000:2e26 | name_entry_put_char | 0c45,  0c50 |
| f000:6ea0 | script_interpreter | 0c5d-0c92,  0c93-0c9a,  0cac,  0cb1/0cb2,  0cba,  0684 |
| f000:a061 | options_input | 0067,  0c9e,  0c9f,  0ca0 |
| f000:20fe | script_run | 0cbc-0cbf,  0cb1/0cb2 |
| f000:20b0 | script_state_init | 0c93,  0c95-0c9c |
| f000:9a41 | chapter_start | 0cc0,  0ca7,  0cb1/0cb2,  0cba |
| f000:82c0 | picture_backup | 0cb3-0cb9 |
| f000:6e45 | choice_store | 0c85 |
| f000:88a2 | choice_store2 | 0c85 |
| f000:8120 | gauge_draw | VRAM gauge sprites |
| f000:1b33 | music_update | 0cbb |
| f000:4920 | extras_flags_build | 0ad5 (7 words) |
| f000:a292 | settings_return | 0080,  007d,  007c |
| f000:aa21 | dialog_result | dialog return code |
| f000:aada | secret_combo | check flag |
| f000:617e | draw_char_pic | VRAM text/char layer |
| f000:582e | load_background | VRAM background |
