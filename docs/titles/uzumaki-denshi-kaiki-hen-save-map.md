---
id: uzumaki-denshi-kaiki-hen-save-map
title: "Uzumaki: Denshi Kaiki Hen — Save map"
sidebar_label: "Save map"
slug: /titles/uzumaki-denshi-kaiki-hen-save-map
---

# Uzumaki: Denshi Kaiki Hen: save map

Part of [Uzumaki: Denshi Kaiki Hen](/titles/uzumaki-denshi-kaiki-hen#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/uzumaki-denshi-kaiki-hen/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/uzumaki-denshi-kaiki-hen/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (128 bytes)](/saves/uzumaki-denshi-kaiki-hen/uzumaki-denshi-kaiki-hen.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Background brightness (field 10), Light (0) to Dark (1), with Swankit v0.1.1. Give it as `--value` `1`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Editing background brightness:** Changing the cartridge save from Light to Dark, with its checksum updated, made the game display the darker background. After advancing the story, confirming Save and Quit saved the new position and kept Dark on the next start. Skipping the final confirmation left the save unchanged. Restoring the original cartridge save brought back Light.
Checked on the Japanese revision 4.

## Save layout (22 fields, 9 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x00 | 2 | format mark | Chip format mark 0xF32D. If it is missing at power-on, the game clears the whole chip and writes the mark. | u16le | confirmed |
| cartridge EEPROM | 0x02 | 2 | save magic | Bytes 'U' 'Z': marks that a story save exists. | 2 bytes ASCII | confirmed |
| cartridge EEPROM | 0x04 | 2 | current page | Number of the story page (scene) being read; also shown as the page number in the in-game menu (20 in the verified save). | u16le | confirmed |
| cartridge EEPROM | 0x06 | 2 | read position | Byte position inside the page's script where reading had reached. | u16le | confirmed |
| cartridge EEPROM | 0x08 | 2 | resume point | Script position of the last line that waited for a button press; Continue restarts reading here. | u16le | confirmed |
| cartridge EEPROM | 0x0a | 1 | music | Music track playing when saving (0xFF = none); restarted on Continue. | u8 | likely |
| cartridge EEPROM | 0x0b | 1 | text speed | Text speed setting: 0 fast, 1 normal, 2 slow. | u8 | confirmed |
| cartridge EEPROM | 0x0c | 1 | text column | Screen column where the current page's text starts. | u8 | likely |
| cartridge EEPROM | 0x0d | 1 | text row | Screen row where the current page's text starts. | u8 | likely |
| cartridge EEPROM | 0x0e | 1 | ambient sound | Looping sound effect playing when saving (0 = none); restarted on Continue. | u8 | likely |
| cartridge EEPROM | 0x0f | 1 | background brightness | Background brightness setting: 0 light, 1 dark. | u8 | confirmed |
| cartridge EEPROM | 0x10 | 1 | story mark 1 | Story branch mark (0/1) set by the scenario; later picks page 12 or 13. | u8 | likely |
| cartridge EEPROM | 0x11 | 1 | story mark 2 | Story branch mark (0/1) set by the scenario; later decides whether page 29 is taken and picks page 43 or 44. | u8 | likely |
| cartridge EEPROM | 0x12 | 1 | story mark 3 | Story branch mark (0/1) set by the scenario; later decides whether page 33 is taken and picks page 51 or 52. | u8 | likely |
| cartridge EEPROM | 0x13 | 1 | story mark 4 (spare) | Spare story mark: saved and restored with the others, but no scenario command sets or reads it. | u8 | guessed |
| cartridge EEPROM | 0x14 | 1 | story mark 5 | Story branch mark (0/1) set by the scenario; later picks page 86 or 89. | u8 | likely |
| cartridge EEPROM | 0x15 | 1 | story mark 6 | Story branch mark (0/1) set by the scenario; later picks page 96 or 97 and page 98 or 99. | u8 | likely |
| cartridge EEPROM | 0x16 | 2 | checksum | 16-bit sum (carry dropped) of the ten little-endian words at 0x02-0x15, from the magic through story mark 6. | u16le | confirmed |
| cartridge EEPROM | 0x18 | 70 | unused | Not written by any save routine seen; zero in every observed image. | - | guessed |
| cartridge EEPROM | 0x5e | 2 | bonus mode record | Best result kept for the hidden ??? title-menu mode; rewritten when a new result is at least as high. | u16le | likely |
| cartridge EEPROM | 0x60 | 32 | pages read | One bit per story page: bit n (byte 0x60+n/8, bit n mod 8) is set the first time page n is shown. Written immediately while reading, not by the save, and outside the checksum; the menu's page-jump option only offers pages already read. | bitflags | confirmed |
| cartridge EEPROM | 0x71 | 1 bit | ending reached | Bit 7 of byte 0x71 (page-flag number 0x8F): set by the scenario at an ending; when set, the title menu enables the ??? option. | bit | likely |

## Saved fields (16)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0643-0644 | 2 | cur_page | save 4000:5c7d, load 4000:5d39; script fetch 4000:35cf indexes page table 5000:4310; verified save holds 0x14 while the menu shows 20 | 4000:34ae (start at page AX), 4000:37af/37eb (script goto / choice goto), 4000:3928..3acd (branch-mark gotos), 4000:3450 (new game 0), 4000:44c0 (1, settings path), 4000:5d39 (load on Continue) |
| 0x0645-0646 | 2 | read_pos | save 4000:5c8c, load 4000:5d46; a save made after reading further shows 0x294 vs 0x239 | 4000:35f9 (+1 per script byte fetched), 4000:37e4 (add), 4000:37b2/37ee/392d.. (0 at page change), 4000:2d17/3506 (= resume_pos on Continue), 4000:5d46 (load) |
| 0x0647-0648 | 2 | resume_pos | 4000:376d writes read_pos-1 at each wait; 4000:3502 copies it back to read_pos on resume; later save shows 0x258 vs 0x21c | 4000:376d (from 0645), 4000:3463/34b9 (0), 4000:5d53 (load) |
| 0x0649 | 1 | music_track | 4000:3844 script arg -> play 4000:2af7; 4000:38a9 0xFF; replayed 4000:2ce0/3544; 0x74 in verified save | 4000:3844 (script byte via 4000:35be), 4000:38a9 (0xFF), 4000:346a/34c0 (0), 4000:5d60 |
| 0x064a | 1 | text_speed | menu 4000:2f27-2f5e inside 4000:2e01 (decomp verified); 4000:2de0 maps to delay; save after choosing fast shows 0 vs 1 | 4000:2f34/2f5e (menu, player), 4000:3437 (default 1), 4000:3b8d (script forces 2), 4000:3b9f (restored from 0659), 4000:5d65 |
| 0x064b | 1 | ambient_sfx | 4000:3b59 script byte+0x23 -> 4000:3f91 start; 4000:3b73 0 + stop; 0 in all saves | 4000:3b68, 4000:3b73, 4000:3470/34c6 (0), 4000:5d84 |
| 0x064c | 1 | bg_dark | menu 4000:2f9d-2fcd inside 4000:2e01 (decomp verified); palette 4000:4943; save after choosing dark shows 1 vs 0 | 4000:2fa5/2fcd (menu), 4000:343c (default 0), 4000:5d89 |
| 0x064d | 1 | text_col | script sets 4000:3790, 4000:38b7/38f6; copied to live cursor 065d on resume 4000:351a and at waits 4000:3776 | 4000:3790, 4000:38b7, 4000:38f6, 4000:348c/34e2 (0x18), 4000:5d72 |
| 0x064e | 1 | text_row | as 064d; later save in same page shows 0x0f vs 0x0d | 4000:379b, 4000:38bf, 4000:38fe, 4000:3498/34ee (0x0f), 4000:5d77 |
| 0x064f | 1 | story_mark1 | script cmd 0/1 4000:390b/3916 (spot-checked: 390b writes 0 to 064f); cmd 2 picks page 12/13 4000:3921 | 4000:390b, 4000:3916, 4000:5d96 |
| 0x0650 | 1 | story_mark2 | cmd 3/4 set 4000:3953/395e; cmd 5 page 29 4000:3969; cmd 9 page 43/44 4000:39bf | 4000:3953, 4000:395e, 4000:5d9b |
| 0x0651 | 1 | story_mark3 | cmd 6/7 set 4000:3989/3994; cmd 8 page 33 4000:399f; cmd 10 page 51/52 4000:39f1 | 4000:3989, 4000:3994, 4000:5da8 |
| 0x0652 | 1 | story_mark4_spare | only save/load references in segment 4000 (4000:5cff save, 4000:5dad load) | 4000:5dad |
| 0x0653 | 1 | story_mark5 | cmd 0x14/0x15 set 4000:3a23/3a2e; cmd 0x16 page 86/89 4000:3a39 | 4000:3a23, 4000:3a2e, 4000:5dba |
| 0x0654 | 1 | story_mark6 | cmd 0x17/0x18 set 4000:3a6b/3a76; cmd 0x19 page 96/97, 0x1a page 98/99 | 4000:3a6b, 4000:3a76, 4000:5dbf |
| 0x0655-0656 | 2 | bonus_record | 4000:4f39 load from word 0x2F (spot-checked lcall); 4000:4f74 compare with 0680, 4000:4f7b/4f7f update+save; 0 in all states | 4000:4f3e (load), 4000:4f7b (from 0680) |

## Game code that changes saved values (38)

| Address | Name | Updates |
|---|---|---|
| 4000:5c64 | save_story_record | EEPROM words 1-11 (0x02-0x17) |
| 4000:5d2b | load_story_record | 0643, 0645, 0647, 0649-0654 |
| 4000:5dc6 | check_story_record | - (returns 1 if valid) |
| 4000:5b60 | eeprom_format_check | EEPROM word 0 (F32D),  words 0-63 cleared |
| 4000:5be0 | erase_all_prompt | EEPROM word 0 = F32E then reformat |
| 4000:5e4f | eeprom_read_word | DX |
| 4000:5e8f | eeprom_write_word | EEPROM word BX |
| 4000:5ec1 | set_page_read_flag | EEPROM word 0x30+n/16 bit n%16 |
| 4000:5ef5 | test_page_read_flag | - (AX=bit) |
| 4000:5f1c | write_bonus_record | EEPROM word 0x2F |
| 4000:5f2b | read_bonus_record | AX |
| 4000:0359/03b6/045c | eeprom_driver (enable/read/write) | cart EEPROM |
| 4000:3444 | new_game_reset | 0643=0, 0645=0, 0647=0, 0649=0, 064b=0, 064a=1, 064c=0, 064d=18, 064e=0F, flag page 0 |
| 4000:34a0 | start_at_page | 0643=AX, 0645=0, 0647=0, 0649=0, 064b=0, 064d=18, 064e=0F |
| 4000:34f6 | resume_from_checkpoint | 0645=0647,  065d/065e=064d/064e |
| 4000:2c94 | resume_restore_sound | 0645=0647 |
| 4000:35be | script_fetch_byte | 0645 += 1 |
| 4000:3768 | script_wait_checkpoint | 0647 = 0645-1,  065d/065e |
| 4000:3788 | script_set_text_origin | 064d, 064e, 065d, 065e |
| 4000:37a0 | script_goto_page | 0643, 0645=0,  page flag |
| 4000:37c3 | script_choice_goto | 0643, 0645=0,  page flag |
| 4000:3830 | script_music | 0649 |
| 4000:3902 | script_branch_marks | 064f, 0650, 0651, 0653, 0654, 0643 (branch gotos),  page flags |
| 4000:3b59 | script_ambient_sound | 064b |
| 4000:3b7c | script_force_slow_text | 064a, 0659 |
| 4000:2e01 | ingame_menu | 0637, 064a, 064c + calls save_story_record |
| 4000:308a | page_jump_prev | 0637 |
| 4000:30d0 | page_jump_next | 0637 |
| 4000:4f31 | bonus_mode_run | 0655,  EEPROM word 0x2F |
| 4000:35a0 | script_mark_ending | page flag 0x8F |
| 4000:2000 | boot_clear | 0637, 0643, 0645, 0647 (RAM clear) |
| 4000:2701 | set_st0643_0643_work_const *(guessed)* | 0637 |
| 4000:4472 | title_menu_dispatch | 0 Continue: load_story_record + resume_from_checkpoint; 1 New: new_game_reset; 2 Settings: 0643=1 then settings screen 4200:0e01 (start_at_page if it returns 3); 3 ??? |
| 4000:4795 | add_to_st0643_0643_work *(guessed)* | 0637 |
| 4000:2a84 | boot_erase_test | - (AX = 1 erase prompt?) |
| 4000:44fd | title_menu | 062b/062d/062e cursor state; returns menu result |
| 4000:2de0 | text_speed_to_delay | - (returns delay 1/4/8) |
| 4000:4937 | palette_apply | video palette |
