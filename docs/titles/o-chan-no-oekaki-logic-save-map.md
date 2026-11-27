---
id: o-chan-no-oekaki-logic-save-map
title: "O-chan no Oekaki Logic — Save map"
sidebar_label: "Save map"
slug: /titles/o-chan-no-oekaki-logic-save-map
---

# O-chan no Oekaki Logic: save map

Part of [O-chan no Oekaki Logic](/titles/o-chan-no-oekaki-logic#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/o-chan-no-oekaki-logic/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/o-chan-no-oekaki-logic/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/o-chan-no-oekaki-logic/o-chan-no-oekaki-logic.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: story_chapter_seq (field 21), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (24 fields, 11 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 12 | magic | Format marker text OEKAKI, stored two letters per word in the words at 0x000 (OE), 0x004 (KA) and 0x008 (KI). The save routine erases it first and writes it back last, so an interrupted save leaves the data marked invalid; at load the data is used only when it matches | ascii (2 chars per word, 4-byte stride) | confirmed |
| cartridge EEPROM | 0x002 | 2 | unused odd words | Every second 16-bit word of the chip (bytes 2-3 of each 4-byte group, e.g. 0x002, 0x006, 0x00a ...) is never written: the game passes even word numbers to the chip, so all its data sits at 4-byte steps. Applies to the whole chip | zero | confirmed |
| cartridge EEPROM | 0x00c | 2 | save exists flags | Bit 0: a save from the logic-puzzle side exists (enables the Continue option on that menu). Bit 8: a save from story mode exists (enables Continue on the story side). Other bits unused | bitflags u16le | confirmed |
| cartridge EEPROM | 0x010 | 2 | bgm (bits 0-2) | Background-music setting 0-6 from the options menu; 6 switches the music off | bits 0-2 of u16le | likely |
| cartridge EEPROM | 0x010 | 2 | sound effects (bits 3-4) | Sound-effect setting 0-2 from the options menu; 2 switches effects off | bits 3-4 of u16le | likely |
| cartridge EEPROM | 0x010 | 2 | clue assist (bit 5) | Clue hint on/off from the options menu: 0 = finished clue numbers are marked automatically, 1 = off | bit 5 of u16le | likely |
| cartridge EEPROM | 0x010 | 2 | resume logic (bit 6) | An unfinished logic puzzle is stored (enables Resume in the puzzle list). Cleared when that puzzle is played to the end | bit 6 of u16le | confirmed |
| cartridge EEPROM | 0x010 | 2 | resume story (bit 7) | An unfinished story-mode puzzle is stored | bit 7 of u16le | likely |
| cartridge EEPROM | 0x010 | 2 | story chapter (bits 8-11) | Story chapter 1-8 (selects the chapter's picture set); only updated when saving in story mode | bits 8-11 of u16le | likely |
| cartridge EEPROM | 0x010 | 2 | unused (bits 12-15) | Kept from earlier save, never set by the game | bits | likely |
| cartridge EEPROM | 0x014 | 96 | cleared puzzles | One bit per puzzle: set when the puzzle has been solved. 24 words at 4-byte steps (0x014, 0x018 ... 0x070); bit n of word k = puzzle 16k+n. Puzzle numbering: 0-88 first logic category (shown as 初級, 89 puzzles), 89-178 second (90), 179-248 third (70), 249-299 fourth (51), 300-371 story mode (8 chapters of 9) | bitflags u16le, 4-byte stride | confirmed |
| cartridge EEPROM | 0x074 | 20 | unused 074 | Never written (words 0x074-0x084) | zero | confirmed |
| cartridge EEPROM | 0x088 | 2 | resume logic puzzle | Unfinished logic puzzle: low byte = category (0-3), high byte = puzzle number in that category, from 0. Written only when saving with an unfinished logic puzzle; left as is otherwise | u8 + u8 | confirmed |
| cartridge EEPROM | 0x08c | 2 | resume logic time | Elapsed time on the unfinished logic puzzle, minutes:seconds | BCD mm:ss u16le | confirmed |
| cartridge EEPROM | 0x090 | 212 | resume logic grid | Marks on the unfinished logic puzzle grid: 2 bits per square, row by row, 25 squares per row, 15 rows (smaller puzzles use the top-left corner); 8 squares per word, 53 words at 4-byte steps (0x090-0x160). 0 = empty, 1 = cross, 2 = dot, 3 = filled. Words 47-52 hold leftover data, not grid | 2-bit fields in u16le, 4-byte stride | confirmed |
| cartridge EEPROM | 0x164 | 2 | resume story puzzle | Unfinished story puzzle: low byte = 4 (story), high byte = story puzzle number 0-71 | u8 + u8 | likely |
| cartridge EEPROM | 0x168 | 2 | resume story time | Time left on the unfinished story puzzle (story puzzles count down from 30:00) | BCD mm:ss u16le | likely |
| cartridge EEPROM | 0x16c | 212 | resume story grid | Marks on the unfinished story puzzle grid, same packing as 0x090 (53 words at 4-byte steps, 0x16c-0x23c) | 2-bit fields in u16le, 4-byte stride | likely |
| cartridge EEPROM | 0x240 | 1200 | best times | Best clear time per logic puzzle, 300 words at 4-byte steps (0x240-0x6ec), same puzzle numbering as cleared_puzzles 0-299. 0xFFFF = no time yet (shown as --:--). A new time is kept only when it is lower | BCD mm:ss u16le, 4-byte stride | confirmed |
| cartridge EEPROM | 0x6f0 | 2 | story cursor col | Story map cursor column 0-2. Written only when saving in story mode | u16le | likely |
| cartridge EEPROM | 0x6f4 | 2 | story cursor row | Story map cursor row 0-2. Written only when saving in story mode | u16le | likely |
| cartridge EEPROM | 0x6f8 | 2 | story chapter seq | Story chapter-clear sequence state (high byte: 0 normal play, then 0x100/0x200/0x300 celebration steps when all 9 chapter puzzles are cleared); low byte always 0. Written only when saving in story mode | u16le | likely |
| cartridge EEPROM | 0x6fc | 2 | story play minutes | Story-mode play time counter: goes up by one about every minute of story play. Written only when saving in story mode | u16le | likely |
| cartridge EEPROM | 0x700 | 256 | unused 700 | Never written | zero | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (28)

| Address | Name | Updates |
|---|---|---|
| 8000:3f3d | eeprom_write_enable | chip (EWEN command) |
| 8000:3f9a | eeprom_read_word | dx (ax mirror) |
| 8000:4040 | eeprom_write_word | chip word bx; ax = 0 ok / 2 timeout |
| 8000:3ece | ieeprom_read_word | dx |
| 8000:61ea | save_game | chip 0x000-0x6fc |
| 8000:6174 | save_commit_marker | chip 0x000-0x008 (OEKAKI),  0x00c flags |
| 8000:6596 | load_game | 0459,  05cd,  0129,  012c,  012d,  014f,  00ea,  0133,  0137,  0135,  013d,  0151,  0153,  0155,  0141,  08b5 |
| 8000:990b | check_save_marker | ax (0 = valid) + dx = chip 0x00c flags |
| 8000:94dc | title_menu_setup | menu tiles,  cursor default (continue preselected when valid) |
| 8000:96a9 | start_menu_handler | 0459/05cd/0151/0153/0155/0141/014f/0585/0825 on new game; calls 8000:6596 |
| 8000:6888 | has_logic_resume | ax (0 = Resume available) |
| 8000:67b4 | match_resume_slot | 00ea bits 8/9 |
| 8000:682a | drop_resume_bit | chip 0x010 bits 6/7 |
| 8000:50d0 | mark_puzzle_cleared | 0459[base+0137] |
| 8000:5112 | update_best_time | 05cd[base+0137],  014d |
| 8000:589a | clock_tick | 013d,  013b,  013f,  0141 |
| 8000:4110 | puzzle_start | 013d (0 or 0x3000),  many play vars |
| 8000:6123 | category_table | base/count for 0133 (0/89,  89/90,  179/70,  249/51) |
| 8000:2d80 | start_menu_and_options | 012c/012d/0129 (options),  grid memo bits,  save trigger |
| 8000:6930 | play_update_and_check | clue cells (auto-mark),  solved detection |
| 8000:68b0 | resume_unpack_grid | 0173 grid |
| 8000:b4f2 | story_map_handler | 0151/0153 cursor,  0155 chapter seq,  0137 select |
| 8000:b006 | story_map_draw | screen tiles |
| 8000:5eee | picture_set_select | 3aa0 tile RAM |
| 8000:60af | bgm_start | 012b track id |
| 8000:60bb | bgm_stop | 012b = 0xFF |
| 8000:ca1f | sound_play | audio RAM |
| 8000:81c9 | puzzle_list_draw | list screen (cleared marks,  best times,  counts) |
