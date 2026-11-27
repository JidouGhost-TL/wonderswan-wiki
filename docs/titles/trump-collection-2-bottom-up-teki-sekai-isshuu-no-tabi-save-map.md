---
id: trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi-save-map
title: "Trump Collection 2: Bottom-Up Teki Sekai Isshuu no Tabi — Save map"
sidebar_label: "Save map"
slug: /titles/trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi-save-map
---

# Trump Collection 2: Bottom-Up Teki Sekai Isshuu no Tabi: save map

Part of [Trump Collection 2: Bottom-Up Teki Sekai Isshuu no Tabi](/titles/trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [console's built-in EEPROM (128 bytes)](/saves/trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi/trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: country (field 6), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (12 fields, 9 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| built-in EEPROM | 0x00 | 7 | slot age | Shared age table for the 7 save slots of this memory (slot 1 at 0x00 ... slot 7 at 0x06). 0 = most recently used slot; others count up to 6. If all 7 read 0 the game first sets them all to 6. A game with no slot takes the oldest slot (largest age, lowest number on ties) | u8 x7 | confirmed |
| built-in EEPROM | 0x07 | 1 | slot age pad | Eighth byte of the age word block; written back through the caller's buffer, not used | u8 | confirmed |
| built-in EEPROM | 0x08 | 4 | reserved | Never touched by the slot code (records start at 0x0c) | - | confirmed |
| built-in EEPROM | 0x0c | 2 | slot1 key | Slot owner key 0x0017 (maker number). The game scans slots 1-7 for this key to find its save; the first Trump Collection uses the same key, so both games share one slot | u16le | confirmed |
| built-in EEPROM | 0x0e | 1 | game marker | Which game owns the record: 2 = this game (1 = the first Trump Collection). Any other value loads as no save | u8 | confirmed |
| built-in EEPROM | 0x0f | 1 | rules | House rules from the OPTION screen. Bits 0-1: Jokers in the deck (0, 1, 2). Bit 2 set = Joker forced take off. Bit 3 set = a lone Joker cannot be played. Bit 4 set = A-K wrap-around off. Bit 5 = in-match 4-choice input scheme (0: left/right move, A confirms; 1: each button picks directly). Bits 6-7 unused. New game 0x1c | bitflags | confirmed |
| built-in EEPROM | 0x10 | 1 | country | Current country on the world tour, 0 = Japan; goes up by 1 every 6 levels, 10 = tour finished | u8 | likely |
| built-in EEPROM | 0x11 | 4 | exp | Experience points (EXP NOW on the command screen). New game 100. After each match it is replaced by the player's final match score | u32le | confirmed |
| built-in EEPROM | 0x15 | 1 | level | Level 0-60; picks the EXP target shown as NEXT (150 at level 0, then 200, 250, 310 ... up to 50000 at level 60); raised when EXP reaches the target | u8 | likely |
| built-in EEPROM | 0x16 | 2 | unused | Part of the 10-byte record but no code reads or writes it; always 0 | - | likely |
| built-in EEPROM | 0x18 | 72 | slots 2 7 | Slots 2-7 (12 bytes each: 2-byte key + 10 data bytes) for other games using the same save scheme; this game only reads their keys | - | confirmed |
| built-in EEPROM | 0x60 | 32 | owner profile | Console owner profile (name, birthday, etc.) kept by the system; games only read it | - | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x00c0-00c9 | 10 | save_record | code 8000:0435 (save copy), 8000:015e (load target) | 8000:015e/0ca0 (load), 8000:0435, 8000:0419, 8000:03bc |
| 0x00ca-00d3 | 10 | save_out_buffer | code 8000:043f-044b copy, 8000:0172 (dx=00ca), 8000:0d01 scratch | 8000:0435, 8000:0d01 |

## Game code that changes saved values (48)

| Address | Name | Updates |
|---|---|---|
| 8000:0e52 | ieep_read_word | DX = EEPROM word BX |
| 8000:0e7f | ieep_write_word | EEPROM word bx = DX |
| 8000:0b70 | ieep_lib_entry | - |
| 8000:0bb7 | ieep_lib_dispatch | - |
| 8000:0cd6 | slot_find | CX = slot (AX = 0) or AX = 2 |
| 8000:0d01 | slot_age_touch | EEPROM 0x00-0x07 |
| 8000:0d98 | slot_pick_oldest | CX = oldest slot |
| 8000:0e24 | slot_write | EEPROM slot cx (key word + 5 words) |
| 8000:0e01 | slot_read | buffer DX (5 words) |
| 8000:0cb6 | slot_save | EEPROM slot + age table; AX = claimed? |
| 8000:0ca0 | slot_load | buffer DX; age table (carry = no key) |
| 8000:0172 | game_save_call | EEPROM (this game's slot) |
| 8000:015e | game_load_call | RAM 00c0-00c9 |
| 8000:0435 | save_game | RAM 00c0 (=2),  00ca-00d3; EEPROM |
| 8000:0465 | load_game | RAM 00c0-00c9; AX = failed? |
| 8000:0419 | new_game_init | RAM 00c1=0x1c,  00c2=0,  00c3=100,  00c5=0,  00c7=0 |
| 8000:03bc | power_on_defaults | RAM 00c1-00c7 (rules 0x3c,  country 10,  EXP 30000,  level 60) + match setup |
| 8000:47a6 | title_load_step | RAM 00e0,  01ce; state |
| 8000:32f7 | save_dialog_open | RAM 01cf = 1; dialog text |
| 8000:4175 | save_dialog_input | RAM 01cf; cursor sprite |
| 8000:330f | save_dialog_resolve | EEPROM (via 8000:0435) or cleared box |
| 8000:5f8c | rules_option_input | RAM 00c1,  033f; state |
| 8000:5fe5 | rules_toggle_jokers | RAM 00c1 bits 0-1 |
| 8000:5ffb | rules_toggle_forced | RAM 00c1 bit 2 |
| 8000:6002 | rules_toggle_alone | RAM 00c1 bit 3 |
| 8000:6009 | rules_toggle_wrap | RAM 00c1 bit 4 |
| 8000:6077 | rules_rows_redraw | screen tiles |
| 8000:6159 | game3_option_input | RAM 00c1 bit 5,  61bd block; state |
| 8000:61bd | game3_option_block_redraw | screen 26x8 block |
| 8000:2d4f | exp_to_match_score | RAM 0417-041a |
| 8000:2d68 | match_score_to_exp | RAM 00c3-00c6 |
| 8000:1a5e | exp_target | AX = threshold |
| 8000:1ae3 | levelup_check | AX = leveled? |
| 8000:5113 | level_up | RAM 00c7 + fanfare |
| 8000:51a6 | levelup_apply | RAM 00c2 (+1 when level % 6 == 0) |
| 8000:6309 | deck_setup | deck deal |
| 8000:6482 | match_branch_forced | state |
| 8000:66d6 | match_branch_forced2 | state |
| 8000:735b | joker_alone_check | AX = playable? |
| 8000:732c | wrap_search_on | SI/DX search |
| 8000:7498 | wrap_setup_on | RAM 0100 setup |
| 8000:84e9 | choice_input_dispatch | - |
| 8000:84f9 | choice_input_cursor | cursor 01ce,  confirm 86ce |
| 8000:855a | choice_input_direct | cursor 01ce,  confirm 86ce |
| 8000:8be1 | match_display_bits | RAM 013c/017c/01bc |
| 8000:8ff0 | award_points | RAM 0417 += CX |
| 8000:01e8 | boot_mode_dispatch | - |
| 9000:00a8 | play_sound | sound channels |
