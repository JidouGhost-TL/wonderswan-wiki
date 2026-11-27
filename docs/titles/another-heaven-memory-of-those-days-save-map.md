---
id: another-heaven-memory-of-those-days-save-map
title: "Another Heaven: Memory of Those Days — Save map"
sidebar_label: "Save map"
slug: /titles/another-heaven-memory-of-those-days-save-map
---

# Another Heaven: Memory of Those Days: save map

Part of [Another Heaven: Memory of Those Days](/titles/another-heaven-memory-of-those-days#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/another-heaven-memory-of-those-days/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/another-heaven-memory-of-those-days/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/another-heaven-memory-of-those-days/another-heaven-memory-of-those-days.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Notebook entry 1 play time (field 16), 0:10 to 0:42, with Swankit v0.1.1. Give it as `--value` `42` (and `42` for field 5). Change field 5 (the overall play clock) to the same time as well; only the two edits together were tested. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (35 fields, 16 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 2 | init mark | Format mark 0x1234. If it is missing at power-on the game clears the whole memory and writes the mark | u16le | confirmed |
| cartridge EEPROM | 0x002 | 2 | unused | Never written (the settings record starts at 0x004) | - | confirmed |
| cartridge EEPROM | 0x004 | 2 | sys magic | Settings record marker, text "SY" | ascii | confirmed |
| cartridge EEPROM | 0x006 | 2 | sys check | Check value of the settings record: 16-bit sum of the 16 words at 0x004-0x023 with this word counted as 0 | u16le sum16 | confirmed |
| cartridge EEPROM | 0x008 | 4 | story marks | 32 story marks shared by all save slots (bit n-1 = mark n). Set or cleared by story script command 0x31; scripts branch on them with commands 0x32/0x33; mark 20 is also checked by one menu screen | bitflags u32le | likely |
| cartridge EEPROM | 0x00C | 2 | play minutes | Total play time in minutes (stops at 5999 = 99 h 59 min). Copied into a slot when saving and shown as hour/minute in the slot list | u16le | confirmed |
| cartridge EEPROM | 0x00E | 2 | play frames | Frames counted toward the next play-time minute (0-4500, about 60 s); counts only while the story runs, not in menus | u16le | confirmed |
| cartridge EEPROM | 0x010 | 1 | menu choice a | Remembered cursor of an extras-menu screen (picture 0x514+n is shown for the remembered entry) | u8 | likely |
| cartridge EEPROM | 0x011 | 1 | menu choice b | Remembered choice 0-2 of an extras-menu screen that plays music 11/12/13 for the choice | u8 | likely |
| cartridge EEPROM | 0x012 | 15 | dial code | Code typed on the dial-pad screen (digits, *, #; up to 14 characters plus end mark), default "##". Shared by all slots | NUL-terminated ascii | likely |
| cartridge EEPROM | 0x021 | 3 | sys reserved | End of the settings record, always 0; covered by the check sum | - | unknown |
| cartridge EEPROM | 0x024 | 60 | unused | Never written after the power-on clear | - | confirmed |
| cartridge EEPROM | 0x060 | 32 | seen chapters | One bit per story file (bit n of byte 0x060+n/8): set the first time that story file is entered. Shared by all slots. Read by the in-game contents page | bitflags | confirmed |
| cartridge EEPROM | 0x080 | 384 | seen scenes | Four bytes per story file (0x080+file*4): bit b of the first word = scene b of that file has been reached (scenes 0-15). Scenes 16 and above set bit (scene/256) of the second word (a code quirk). Shared by all slots. Written immediately, followed by a settings save | bitflags | confirmed |
| cartridge EEPROM | 0x200 | 2 | slot1 magic | Save slot 1 (search note 1) marker "AH"; slots 2 and 3 are the same 32-byte record at 0x400 and 0x600 | ascii | confirmed |
| cartridge EEPROM | 0x202 | 2 | slot check | Slot check value: 16-bit sum of the slot's 16 words with this word counted as 0. A slot is listed as empty if the marker or sum is wrong | u16le sum16 | confirmed |
| cartridge EEPROM | 0x204 | 2 | slot minutes | Play time in minutes at the moment of saving (copy of 0x00C); shown in the save/load list | u16le | confirmed |
| cartridge EEPROM | 0x206 | 2 | story file | Current story file number (1 = start of a new game; 0x5c/0x5d are other start points) | u16le | confirmed |
| cartridge EEPROM | 0x208 | 2 | scene | Current scene number inside the story file | u16le | confirmed |
| cartridge EEPROM | 0x20A | 2 | script pos | Read position inside the current scene | u16le | likely |
| cartridge EEPROM | 0x20C | 2 | resume pos | Read position to resume from; the restore code copies it into the read position | u16le | likely |
| cartridge EEPROM | 0x20E | 1 | background | Background picture number shown when the save was made | u8 | likely |
| cartridge EEPROM | 0x20F | 1 | slot 0x0f | Unknown (RAM 0231), 0 in saves | u8 | unknown |
| cartridge EEPROM | 0x210 | 1 | portrait | Character picture on screen (0xFF = none; below 0x80 = picture number) | u8 | likely |
| cartridge EEPROM | 0x211 | 1 | picture2 | Second picture number (0xFF = none) | u8 | likely |
| cartridge EEPROM | 0x212 | 2 | picture2 pos | Position/parameters of the second picture (two bytes) | 2 x u8 | likely |
| cartridge EEPROM | 0x214 | 1 | text speed | Text speed: 0 = fast, 1 = normal, 2 = slow | u8 | confirmed |
| cartridge EEPROM | 0x215 | 1 | music | Background music track playing when saved (0 = none); restarted on load | u8 | likely |
| cartridge EEPROM | 0x216 | 1 | slot 0x16 | Flag restored on load (RAM 0238): when set, loading runs an extra restore step; cleared whenever a story starts | u8 | likely |
| cartridge EEPROM | 0x217 | 1 | palette toggle | Two-state display setting (RAM 0239): picks screen palette 0x3210/0x5320. Its only writer sits in an unused duplicate menu, so it is always 0 in practice | u8 | likely |
| cartridge EEPROM | 0x218 | 1 | window mode | Text window mode set by story script (0 or 1, default 1) | u8 | likely |
| cartridge EEPROM | 0x219 | 2 | window pos | Text window position/size (default 0x19,0x0f; other layout 0x15,0x03) | 2 x u8 | likely |
| cartridge EEPROM | 0x21B | 4 | slot marks | Per-slot 32 story marks (bit n-1 = mark n), tested by script commands 0x2f/0x30; cleared at new game | bitflags u32le | likely |
| cartridge EEPROM | 0x21F | 1 | slot 0x1f | Unknown (RAM 0241), 0 in saves | u8 | unknown |
| cartridge EEPROM | 0x220 | 480 | unused | Rest of the 0x200-byte area after each slot record (0x220-0x3FF, 0x420-0x5FF, 0x620-0x7FF) | - | confirmed |

## Saved fields (4)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0200-021f | 32 | sys_record | code 4200:800d/8065/8093; sums recomputed on all 246 images | 4200:800d (builds magic+sum), 4200:8065 (load), 4200:0195 (defaults) |
| 0x0222-0241 | 32 | slot_record | code 4200:7e77/7edf/7f0f; slot diffs | 4200:7e77 (magic, sum, 0226), 4200:7edf (load) |
| eeprom 0060-007f | 32 | seen_chapters | code 4200:818d set, 4200:81c1 test; diff at new game | 4200:818d |
| eeprom 0080-01ff | 384 | seen_scenes | code 4200:8157 set, 4200:81e8 test; diffs across saves | 4200:8157 |

## Game code that changes saved values (43)

| Address | Name | Updates |
|---|---|---|
| 4000:0359 | eep_write_enable | - |
| 4000:03b6 | eep_read_word | - |
| 4000:045c | eep_write_word | - |
| 4200:80e5 | eep_read | - |
| 4200:8125 | eep_write | - |
| 4200:7cf0 | eep_format_check | EEPROM word 0,  all words |
| 4200:7d70 | erase_all_screen | EEPROM word 0 (then full wipe) |
| 4200:0f54 | erase_combo_test | - |
| 4200:800d | sys_save | EEPROM 0x004-0x023 |
| 4200:8065 | sys_load | RAM 0200-021f |
| 4200:8093 | sys_check | - |
| 4200:0195 | sys_defaults | RAM 0204-0210 |
| 4200:7e77 | slot_save | EEPROM (n+1)*0x200 +0x00..0x1f |
| 4200:7edf | slot_load | RAM 0222-0241 |
| 4200:7f0f | slot_check | - |
| 4200:7f6f | any_slot_valid | - |
| 4200:818d | mark_seen_chapter | EEPROM 0x060-0x07f |
| 4200:8157 | mark_seen_scene | EEPROM 0x080-0x1ff |
| 4200:81c1 | test_seen_chapter | - |
| 4200:81e8 | test_seen_scene | - |
| 4200:8ce6 | frame_tick_playtime | RAM 020a,  0208 |
| 4200:450b | cmd_story_mark | RAM 0204-0207 |
| 4200:455c | cmd_branch_mark_set | 022a/022c (scene jump) |
| 4200:45b1 | cmd_branch_mark_clear | 022a/022c (scene jump) |
| 4200:4465 | cmd_branch_slotmark_set | 022a/022c (scene jump) |
| 4200:44ba | cmd_branch_slotmark_clear | 022a/022c (scene jump) |
| 4200:3daf | script_step | 022a/022c via handlers; sys save on 0x16 |
| 4200:3df2 | script_fetch | 022c (advance) |
| 4200:1209 | story_start_handler | RAM 022c (=022e),  music restart |
| 4200:1aa0 | notebook_menu | via 4200:1cae (0236) |
| 4200:1cae | notebook_input | RAM 0236 (text speed 0-2) |
| 4200:1481 | notebook_menu_dead | 0236/0239 (never runs) |
| 4200:844b | save_note_list | via 4200:7e77 + 4200:800d |
| 4200:8512 | load_note_list | RAM 0222-0241 via 4200:7edf |
| 4200:3ce2 | story_restore | screen from 0230/0232/0233-35/0237/0238 |
| 4200:1460 | speed_to_wait | RAM 02a0 |
| 4200:6abc | palette_apply | I/O port 0x20 |
| 4200:53f1 | dial_code_entry | RAM 020e-021c,  then sys save |
| 4200:5290 | dial_code_setup | RAM 02e9-02f7 |
| 4200:3100 | extras_menu | via 4200:35ea/3876/4800 |
| 4200:4800 | dial_code_flow | via 4200:53f1 |
| 4200:0000 | boot | RAM clear; format check; erase path |
| 4200:67bc | title_setup | title menu incl. Continue gate |
