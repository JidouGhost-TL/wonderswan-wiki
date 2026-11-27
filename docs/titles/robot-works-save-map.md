---
id: robot-works-save-map
title: "Robot Works — Save map"
sidebar_label: "Save map"
slug: /titles/robot-works-save-map
---

# Robot Works: save map

Part of [Robot Works](/titles/robot-works#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/robot-works/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/robot-works/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/robot-works/robot-works.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: FILE 01 name (field 3), first two characters swapped, with Swankit v0.1.1. Give it as `--value` the 8 name bytes as a JSON array with the first two swapped; for the sample save `[115,80,115,115,115,115,115,115]`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Editing one file name and saving another:** An edited cartridge save changed the name shown for FILE 01. Using SAVE to create FILE 02 kept the edited FILE 01 name, and both files appeared on the list after a fresh start. Skipping the final confirmation left FILE 02 empty. Restoring the original save brought back the original file list.

## Save layout (33 fields, 12 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 16 | unused | Never written by the game; zero | - | likely |
| cartridge SRAM | 0010 | 8 | current program name (work) | Name of the program now in the editor, copied in when a file is loaded; cleared at power-on, so not part of the save | game character codes, 8 characters, 00 = blank | confirmed |
| cartridge SRAM | 0018 | 8 | name entry buffer (work) | Letters typed on the name screen; copied into the file entry when saving | game character codes, 8 characters, 00 = blank (00 blank; 01 ?, 02 !, 03-04 quotes, 05 :, 06 ;, 07-08 parentheses, 09-0a corner brackets, 0b-0c square brackets, 0d long mark, 0e ~, 10-19 digits 0-9, 1a-33 A-Z, 34-4d a-z, 50-7d hiragana, 7e-96 voiced kana, 97-9b small vowels, 9c small tsu, 9d-9f small ya/yu/yo, a0-ef katakana mirror, f0 、, f1 。, f2 ., f3 ', f4 ・, f5 ,) | confirmed |
| cartridge SRAM | 0020 | 8 | file 1 name | Name of FILE 01 as shown on the save/load list | game character codes, 8 characters, 00 = blank (same code list as name entry buffer) | confirmed |
| cartridge SRAM | 0028 | 8 | file 1 in-use marker | Letters SAVE2YOU when FILE 01 holds a program; anything else = empty file | ascii | confirmed |
| cartridge SRAM | 0030 | 16 | file 2 entry | FILE 02: name (8) + SAVE2YOU marker (8), same layout as file 1 | game character codes + ascii | confirmed |
| cartridge SRAM | 0040 | 16 | file 3 entry | FILE 03: name (8) + SAVE2YOU marker (8), same layout as file 1 | game character codes + ascii | likely |
| cartridge SRAM | 0050 | 16 | file 4 entry | FILE 04: name (8) + SAVE2YOU marker (8), same layout as file 1 | game character codes + ascii | confirmed |
| cartridge SRAM | 0060 | 176 | files 5-15 entries | FILE 05..FILE 15: one 16-byte entry each at 0020 + 16*(file-1); name then marker | same as file 1 | likely |
| cartridge SRAM | 0110 | 1024 | program in editor (work) | The robot program being edited: 8 pages of 128 bytes (page tabs 1-8). Cleared at power-on and when a new program is started, so it is not part of the save; saving copies it to a file block | see program block rows | confirmed |
| cartridge SRAM | 0510 | 1024 | file 1 program | Program stored in FILE 01: an exact copy of the 1024-byte editor program at save time | program block (see below) | confirmed |
| cartridge SRAM | 0510 | 128 | program page (inside each program block) | One page tab of the program; page n (1-8) at block + 128*(n-1). Placing a block in the editor sets one or two bytes in the page to 01 (sensor block: 1 byte, command block: 2 bytes). The cell order inside a page is not yet worked out | u8 cells, layout unknown | guessed |
| cartridge SRAM | 0910 | 1024 | file 2 program | Program stored in FILE 02: exact copy of the editor program at save time | program block | confirmed |
| cartridge SRAM | 0d10 | 1024 | file 3 program | Program for FILE 03, 1024 bytes | program block | likely |
| cartridge SRAM | 1110 | 1024 | file 4 program | Program stored in FILE 04: exact copy of the editor program at save time | program block | confirmed |
| cartridge SRAM | 1510 | 12544 | files 5-15 programs | Programs for FILE 05..FILE 15, 1024 bytes each at 0110 + 1024*file | program block | likely |
| cartridge SRAM | 4110 | 15360 | course record programs | 15 more program blocks (1024 bytes each, 4110 + 1024*course), one per time-trial course: the program kept with that course record | program block | likely |
| cartridge SRAM | 7d10 | 16 | unused | Never written; zero | - | likely |
| cartridge SRAM | 7d20 | 1 | course 1 cleared flag | Per-course record (8 bytes each, 7d20 + 8*course, 15 courses): 1 once the course has been cleared; when all 15 are set the ending/bonus routine runs | u8 0/1 | likely |
| cartridge SRAM | 7d21 | 3 | course 1 best time | Best time for the course: minutes, seconds, hundredths (each a plain byte, max 99:59.99) | 3 x u8 (min, sec, 1/100) | likely |
| cartridge SRAM | 7d24 | 1 | course 1 attempted flag | Second per-course flag: 1 once the course has been started (set at course start, test-and-set so it sticks); distinct from the cleared flag | u8 0/1 | likely |
| cartridge SRAM | 7d25 | 3 | course 1 reserved | Rest of the 8-byte course record; never written | - | guessed |
| cartridge SRAM | 7d28 | 112 | courses 2-15 records | Same 8-byte record for each further course | as course 1 | likely |
| cartridge SRAM | 7d98 | 7 | unused gap | Between the course records and the course counter; only zeroed by the whole-range boot erase, never referenced | - | guessed |
| cartridge SRAM | 7d9f | 1 | course mode counter | Counts how often course mode has been entered; its lowest bit alternates a course-mode setting | u8 | likely |
| cartridge SRAM | 7da0 | 8 | unused | Before the first course marker; never referenced | - | guessed |
| cartridge SRAM | 7da8 | 120 | course program markers | Letters SAVE2YOU at 7da8 + 8*course when that course record program is stored | ascii | likely |
| cartridge SRAM | 7e20 | 1768 | unused | Never written | - | likely |
| cartridge SRAM | 7fd0 | 2 | title screen option | Low bit = which of two title-screen choices was last picked (changes the graphics set loaded at start); saved when the game is started from the title | u16le, bit 0 | likely |
| cartridge SRAM | 7fd2 | 14 | unused | Never written | - | guessed |
| cartridge SRAM | 7fe0 | 16 | signature | Letters ROBOTWORKS_R01.1. Checked at power-on; if it does not match, the game erases 0010-7fef, clears the course records and writes the signature | ascii | confirmed |
| cartridge SRAM | 7ff0 | 16 | unused | Outside the erased range; never written | - | likely |
| built-in EEPROM | 0000 | 128 | console owner data (not used by the game) | Console owner/name area of the handheld itself; identical (all zero) in all 83 save images | - | confirmed |

## Saved fields (11)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10020-1010f | 240 | sram_file_dir | diff test saves; code; screenshots of FILE 02/04 | f000:67d2 |
| SRAM window 0x10510-1410f | 15360 | sram_file_programs | diff a test save (file1),a test save (file2),a test save (file4); code tables | f000:67d2 |
| SRAM window 0x14110-17d0f | 15360 | sram_course_programs | code table e000:3d03 rows 16-30; empty in all saves | e000:3c74 via f000:3298/334f |
| SRAM window 0x17d20-17d23 | 64 | sram_course_flags_times | code f000:9b0a/9bb6/9ab5; never exercised | f000:9b37,f000:9b3f,f000:9b69,f000:d0a0 (clear) |
| SRAM window 0x17d24-17d24 | 16 | sram_course_attempted | code f000:d0dd&lt;-a79e; never exercised | f000:d0dd,f000:d0a0 (clear) |
| SRAM window 0x17d25-17d27 | 48 | sram_course_reserved | full-SRAM code scan: no reference; zero in all saves | - |
| SRAM window 0x17d98-17d9e | 7 | sram_gap_7d98 | code f000:d0a0 loop bounds; zero in all saves | e000:0372 via boot erase only |
| SRAM window 0x17d9f | 1 | sram_course_counter | code f000:aaeb,f000:d0b7 | f000:aaeb,f000:d0b7 |
| SRAM window 0x17da8-17e1f | 120 | sram_course_markers | code table f000:34f5; empty in all saves | f000:3319/3378 |
| SRAM window 0x17fd0-17fd1 | 2 | sram_title_option | code f000:04fb/0189/090c; boot-time reads | f000:04fb |
| SRAM window 0x17fe0-17fef | 16 | sram_signature | diff boot->a test save; code; boot-time reads | f000:0184 |

## Game code that changes saved values (38)

| Address | Name | Updates |
|---|---|---|
| f000:67d2 | save_program_to_file | sram_file_programs, sram_file_dir |
| f000:681e | load_program_from_file | sram_edit_program, sram_cur_prog_name |
| f000:6856 | prefill_name_from_file | sram_name_entry |
| f000:67a2 | check_file_marker | - |
| f000:5fb0 | save_confirm_driver | - |
| f000:6034 | save_select_file | sram_name_entry |
| f000:60cd | load_select_file | sram_edit_program, sram_cur_prog_name |
| f000:674a | file_no_clamp | ram_file_no, ram_list_cursor |
| f000:678e | file_no_from_list | ram_file_no |
| f000:7636 | name_put_char | sram_name_entry |
| f000:7658 | name_del_char | sram_name_entry |
| f000:75a8 | name_cursor_char | ram_name_char, ram_grid_row, ram_grid_col |
| e000:4c24 | commit_edit_page | sram_edit_program |
| e000:4bc7 | fetch_page | ram_page_buffer |
| e000:3c74 | copy_program_slot | sram block/entry (index table e000:3cc3/3d03) |
| f000:3298 | save_course_program | sram_course_programs, sram_course_markers |
| f000:33ae | load_course_program | sram_edit_program |
| f000:327a | editor_empty_scan | - |
| f000:34c8 | course_marker_check | - |
| f000:9b0a | course_record_update | sram_course_flags_times |
| f000:9bb6 | course_time_compare | - |
| f000:9ab5 | course_time_display | - |
| f000:acec | course_timer_tick | ram_course_time, ram_timer_frac |
| f000:a792 | course_init | ram_course_time |
| f000:d0be | course_flag_test | - |
| f000:d0dd | course_flag_set | sram_course_attempted |
| f000:d0a0 | clear_course_records | sram_course_records, sram_course_counter |
| f000:0150 | boot_sram_check | sram_signature, all of 10010-17fef (erase) |
| f000:04d8 | title_option_toggle | ram_title_option |
| f000:04fb | title_option_store | sram_title_option |
| f000:090c | title_graphics_load | VRAM tileset |
| f000:aaeb | course_mode_counter | sram_course_counter, ram_course_alt |
| f000:1066 | erase_all_data | 10010-17fcf |
| e000:0998 | memcmp_far | - |
| e000:09b0 | memcpy_far | far_dest |
| e000:0372 | zero_fill_range | SRAM range |
| e000:038c | fill_bytes | SRAM bytes |
| e000:039e | fill_words | SRAM words |
