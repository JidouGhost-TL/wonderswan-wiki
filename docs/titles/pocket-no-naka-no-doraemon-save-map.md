---
id: pocket-no-naka-no-doraemon-save-map
title: "Pocket no Naka no Doraemon — Save map"
sidebar_label: "Save map"
slug: /titles/pocket-no-naka-no-doraemon-save-map
---

# Pocket no Naka no Doraemon: save map

Part of [Pocket no Naka no Doraemon](/titles/pocket-no-naka-no-doraemon#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/pocket-no-naka-no-doraemon/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/pocket-no-naka-no-doraemon/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/pocket-no-naka-no-doraemon/pocket-no-naka-no-doraemon.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (56 fields, 14 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM (16 Kbit, 2 KB) | 0x000 | 0x2c0 | copy A chapter | Copy A, the chapter copy (EEPROM 0x000-0x2BF). Same layout as copy B. Written when a story starts (chapter 0, checkpoint 0) and by one other save call; Continue uses it only when copy B is missing or damaged, then repairs copy B from it | block | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x400 | 0x2c0 | copy B resume | Copy B, the resume copy (EEPROM 0x400-0x6BF). Rewritten automatically at every story checkpoint; Continue loads this copy first and resumes exactly where play stopped | block | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x2c0-0x3ff / 0x6c0-0x7ff | 0x140 each | unused | Never written by the game (stays zero) | - | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x000 / 0x400 | 0x4 | magic | Signature bytes 01 02 03 04; a copy without them is treated as empty | bytes | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x004 / 0x404 | 0x2 | checksum | 16-bit sum of all 352 little-endian words of the copy, counted with this field as zero | u16le | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x006 / 0x406 | 0x1 | title menu flag | Title-screen flag selecting a 3-item or 4-item menu; 0 in every save | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x007 / 0x407 | 0x1 | current scene | Current room/scene number (0xFF = none); picks the scene graphics table row, re-shown when resuming | u8 | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x008 / 0x408 | 0x2 | unknown 08 | Unknown; first byte is cleared when a new game starts | u8 x2 | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x00a / 0x40a | 0x4 | birthday | Player birthday as four decimal digits: month tens, month units, day tens, day units. Default 09/24; used to pick the star sign | 4 x u8 digit | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x00e / 0x40e | 0xb | date text template | Fixed date-prompt text from the ROM (game character codes, ends 0xFF); not player data | game text codes | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x019 / 0x419 | 0x1 | unknown 19 | Unknown | u8 | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x01a / 0x41a | 0x1 | chapter | Story chapter / script group number; picks the automatic-save rule from a table; 0 at new game | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x01b / 0x41b | 0x1 | checkpoint | Story checkpoint number inside the chapter; set by the script at each checkpoint, which then saves copy B | u8 | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x01c / 0x41c | 0x1 | scene resource | Live scene resource number (backdrop or music id); 0xFF at new game | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x01d / 0x41d | 0x1 | scene resource at checkpoint | Copy of the scene resource taken at the last checkpoint; replayed when resuming | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x01e / 0x41e | 0x1 | scene resource copy2 | Second copy of the scene resource, taken by the checkpoint script command | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x01f / 0x41f | 0x22 | unknown 1f | Unknown; two bytes (+0x21, +0x31) became 02 together at one checkpoint, rest always 0 | bytes | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x041 / 0x441 | 0x2 | saved game mode | Saved game mode pair (main, sub), restored when returning to play | u8 x2 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x043 / 0x443 | 0x1 | scene resource copy3 | Third copy of the scene resource | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x044 / 0x444 | 0x15 | unknown 44 | Unknown; one byte (+0x54) is cleared at new game and at every checkpoint | bytes | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x059 / 0x459 | 0x6 | chapter return stack | Return stack of (chapter, checkpoint) pairs for nested scripts: 3 chapter bytes then 3 checkpoint bytes | u8 x3 + u8 x3 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x05f / 0x45f | 0x1 | script state | Story script run state (1, 2 or 4); forced to 2 when resuming from a checkpoint | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x060 / 0x460 | 0x4 | script position | Current story script position (offset, then segment) in the ROM | u16le offset + u16le segment | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x064 / 0x464 | 0x1d | script call stack | Saved script positions for nested script calls (4 bytes each); only two bytes ever changed | u16le pairs | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x081 / 0x481 | 0x1 | script call depth | Depth for the call stack above; cleared on load | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x082 / 0x482 | 0x1 | unknown 82 | Unknown flag (alternates 0/1 between saves) | u8 | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x083 / 0x483 | 0x24 | unknown 83 | Unknown; first byte is a mode flag set to 0/1/2 by several routines | bytes | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x0a7 / 0x4a7 | 0x100 | name table | Table of 32 names, 8 game character codes each, 0xFF ends/pads; all 0xFF at new game; only slot 0 ever filled (6 codes at the name-entry step) | 32 x 8 game text codes | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1a7 / 0x5a7 | 0x1 | unknown 1a7 | Unknown | u8 | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1a8 / 0x5a8 | 0x1 | screen layout | Number of the last screen layout loaded | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1a9 / 0x5a9 | 0x1 | unknown 1a9 | Unknown | u8 | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1aa / 0x5aa | 0x1 | action active | Doraemon action flag: the behaviour routine runs only while set; 0 in every save | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1ab / 0x5ab | 0x2 | action param | Value set together with the action state by a script command | u16le | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1ad / 0x5ad | 0x2 | action state | Doraemon behaviour state number (selects the routine run each frame) | u16le | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1af / 0x5af | 0x1 | action sub | Sub-state for the behaviour number | u8 | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1b0 / 0x5b0 | 0xb | unknown 1b0 | Unknown | bytes | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1bb / 0x5bb | 0x1 | action timer | Action timer decayed each frame; 0 in every save | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1bc / 0x5bc | 0x1 | unknown 1bc | Unknown | u8 | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1bd / 0x5bd | 0x2 | meter 1 | First mood meter, 0-100; with meter 2 decides the mood | u16le | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1bf / 0x5bf | 0x2 | meter 2 | Second mood meter, 0-100 (raised by 5 per action, capped at 100) | u16le | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1c1 / 0x5c1 | 0x3 | unknown 1c1 | Unknown transient bytes cleared when entering a scene | bytes | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1c4 / 0x5c4 | 0x1 | mood | Doraemon mood class 0-4 computed from the two meters | u8 | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1c5 / 0x5c5 | 0x6 | sprite1 at checkpoint | On-screen character 1 at the last checkpoint: shown flag, X (u16le), Y (u16le), extra byte; restored when resuming | u8 + u16le + u16le + u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1cb / 0x5cb | 0x6 | sprite2 at checkpoint | On-screen character 2 at the last checkpoint: shown flag, X, Y, extra byte | u8 + u16le + u16le + u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1d1 / 0x5d1 | 0x1 | chapter save count | How many times the chapter save call has run; reset at new game; picks extra scenes when 1 or above 2 | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1d2 / 0x5d2 | 0x1 | resume snap flag | Resume flag: if 1, resuming forces character-1 X to 0xb8; 0 in every save | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1d3 / 0x5d3 | 0x1a | unknown 1d3 | Unknown (constant since new game: +0x1D3=01, +0x1D7/+0x1D8=23 23, +0x1E7=01, +0x1EC=4F) | bytes | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x1ed / 0x5ed | 0x9b | unknown 1ed | Unknown | bytes | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x288 / 0x688 | 0x4 | checkpoint script position | Story script position (offset, segment) of the last checkpoint; Continue from the chapter copy restarts here | u16le offset + u16le segment | confirmed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x28c / 0x68c | 0xe | scene transient | Transient scene state cleared when entering a scene; one byte became 01 once play began | bytes | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x29a / 0x69a | 0xa | text buffer 1 | Short text string used by the script (0xFF ends it; empty in all saves) | game text codes | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x2a4 / 0x6a4 | 0xa | text buffer 2 | Second short text string used by the script | game text codes | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x2ae / 0x6ae | 0x4 | unknown 2ae | Unknown | bytes | guessed |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x2b2 / 0x6b2 | 0x1 | pending jump flag | Pending script-jump flag: while 1, a button press jumps the script to the saved position below, then clears; 0 in all saves | u8 | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x2b3 / 0x6b3 | 0x4 | pending jump position | Stale script position (offset, segment) left behind by the pending jump above | u16le offset + u16le segment | likely |
| cartridge EEPROM (16 Kbit, 2 KB) | 0x2b7 / 0x6b7 | 0x9 | unknown 2b7 | Unknown | bytes | guessed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| c:000-2bf | 704 | eep_copy_a | code d000:9dfb AX=0; written once early, unchanged after; checksum recomputed OK | d000:9dfb |
| c:400-6bf | 704 | eep_copy_b | code d000:9dfb AX=1; rewritten at checkpoints; checksum recomputed OK | d000:9dfb |

## Game code that changes saved values (39)

| Address | Name | Updates |
|---|---|---|
| d000:9dfb | save_block_to_eeprom | eep copy A (AX=0,  word 0x000) or copy B (AX!=0,  word 0x200); save_magic; save_checksum |
| d000:68ef | load_block_from_eeprom | RAM 0ce6-0fa5 |
| d000:6a5c | load_header_from_eeprom | RAM 0ce6-0ced |
| d000:6938 | validate_copy | - (loads copy into RAM as side effect) |
| d000:6a11 | header_magic_ok | - |
| d000:6a00 | title_check_resume_header | 0cec |
| d000:58f0 | title_screen_init | title menu; 0cec |
| d000:59f8 | title_menu_select | 0eb7, 0d46, 0d48, 0770, 0771, 0799, 0912 |
| d000:9f33 | autosave_resume_copy | eep copy B |
| d000:9f43 | chapter_save_allowed | - |
| d000:9dd5 | save_chapter_copy | eep copy A; 0eb7 += 1 |
| d000:9ec5 | erase_copy | eep copy zero-filled |
| d000:a01f | erase_both_copies | eep copies A and B zeroed |
| d000:9e9d | set_checkpoint_from_call_stack | 0f6e, 0f70, 0eab, 0eb1 |
| f000:5c16 | story_script_interpreter | 0d00, 0d01, 0d04, 0eab-0eb0, 0eb1-0eb6, 0e91, 0e93 |
| f000:6d7d | checkpoint_script_op | 0d01, 0d04, 0d3a, 0eab-0eb6, 0eaa,  eep copies |
| f000:7051 | record_checkpoint_position | 0f6e, 0f70, 0d03 |
| f000:7817 | checkpoint_event_dispatch | - (runs setup) |
| d000:6730 | resume_after_load | 0d46, 0d48, 0d45, 0d67,  live sprites |
| d000:670d | scene_transient_clear | 0f72, 0f74-0f79, 0ea7 zeroed |
| d000:9da0 | enter_scene_mode | 0d45 2->4; 0d29 = 0d02; transients; submode |
| f000:5bf2 | script_init | 0d45, 0d69, 0d67, 0d8b, 0d3a zeroed; 0910 = 0d45 |
| d000:5d30 | scene_state_handler | 0d45, 0d29 |
| f000:3ebb | birthday_to_star_sign | 0b01 text |
| f000:2729 | new_game_init | 0cf0-0cf3 = 09/24; 0cee, 0d3a, 0d8d-0e8c = FF, 0e8e, 0e90, 0c93 = 0 |
| f000:26c8 | new_game_init2 | 0d00 = 0; 0f80, 0f8a = FF |
| a000:00e2 | compute_mood | 0eaa mood 0-4 |
| a000:00b6 | add_meter_2 | 0ea5 = min(0ea5+n,  100) |
| a000:0168 | set_meters_from_table | 0ea3, 0ea5 |
| f000:78b2 | save_game_mode | 0d27, 0d28 |
| f000:78bf | restore_game_mode | 0770, 0771 |
| f000:78cc | push_chapter_checkpoint | 0d3f+i, 0d42+i |
| f000:0bc0 | load_scene | 0ced |
| f000:7ed0 | load_screen_layout | 0e8e |
| e000:0170 | doraemon_action_tick | (action routine side effects); 0ea1 decay |
| f000:8600 | pending_jump_poll | 0f98 cleared; 0d46/0d48 jumped |
| a000:1125 | eeprom_read_word | AX data |
| a000:11cb | eeprom_write_word | cart EEPROM word |
| a000:10c9 | eeprom_write_enable | EEPROM write latch |
