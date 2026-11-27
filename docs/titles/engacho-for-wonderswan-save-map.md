---
id: engacho-for-wonderswan-save-map
title: "Engacho! for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/engacho-for-wonderswan-save-map
---

# Engacho! for WonderSwan: save map

Part of [Engacho! for WonderSwan](/titles/engacho-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/engacho-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/engacho-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (128 bytes)](/saves/engacho-for-wonderswan/engacho-for-wonderswan.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Computer level (field 10), 0 to 2, with Swankit v0.1.1. Give it as `--value` `2`. Swankit v0.1.1 shows value 2 as unknown. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (14 fields, 6 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x00 | 6 | magic | Save signature: the text NAC0YK (three 16-bit words 0x414E, 0x3043, 0x4B59). The last word is blanked before writing and restored last, so an interrupted save is rejected | ascii (3 x u16le) | confirmed |
| cartridge EEPROM | 0x06 | 1 | puzzle cleared | PUZZLE mode progress: highest stage number cleared (0-100). At 100 the hidden fifth mode on the main menu opens | u8 | likely |
| cartridge EEPROM | 0x07 | 1 | hidden mode cleared | Progress in the hidden fifth main-menu mode: highest stage number cleared (0-100) | u8 | likely |
| cartridge EEPROM | 0x08 | 1 | vscom cleared | VS COM mode progress: highest opponent number cleared (0-100) | u8 | likely |
| cartridge EEPROM | 0x09 | 1 | unknown | Unknown; always 0, cleared to 0 by the reset-to-defaults routine; no readers found | u8 | guessed |
| cartridge EEPROM | 0x0A | 100 | puzzle best moves | PUZZLE mode records: one byte per stage 1-100, the fewest moves used to clear that stage; 0xFF = stage not cleared yet | u8 x 100 | likely |
| cartridge EEPROM | 0x6E | 7 | unknown | Unknown/unused; 0 in every save seen; no readers found | bytes | guessed |
| cartridge EEPROM | 0x75 | 1 | control style | Game Option: control style. 0 = move with A (default), 1 = move with X | u8 | confirmed |
| cartridge EEPROM | 0x76 | 1 | match length | Game Option: match length. Value n means best-of-(2n+1), 0-9 (1 to 19 rounds); default 2 = 5 rounds | u8 | confirmed |
| cartridge EEPROM | 0x77 | 1 | unknown | Unknown; 0 in every save seen; no readers found | u8 | guessed |
| cartridge EEPROM | 0x78 | 1 | com level | Game Option: computer opponent strength, 0-4; 0 = weakest, 4 = strongest (default) | u8 | confirmed |
| cartridge EEPROM | 0x79 | 1 | sound test | Game Option: last tune picked in the sound test, 0-41; 0 = title music (default) | u8 | confirmed |
| cartridge EEPROM | 0x7A | 4 | unknown | Unknown/unused; 0 in every save seen; no readers found | bytes | guessed |
| cartridge EEPROM | 0x7E | 2 | checksum | Checksum over bytes 0x06-0x7D taken as 60 16-bit words: low byte = sum of the low bytes (mod 256), high byte = XOR of the high bytes. Save is ignored at power-on if it does not match | u16le (sum8 lo / xor8 hi) | confirmed |

## Saved fields (12)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0b80 | 1 | puzzle_cleared | code f000:2bb5 max-update; f000:1946,1b4f test >=100 | f000:2bb5,f000:1a23(button-combo shortcut),f000:1172,f000:0b11(loader copy) |
| 0x0b81 | 1 | hidden_mode_cleared | code f000:3dbd max-update | f000:3dbd,f000:1b3c(button-combo shortcut),f000:1172,f000:0b11 |
| 0x0b82 | 1 | vscom_cleared | code f000:3ee0 max-update | f000:3ee0,f000:1a39(button-combo shortcut),f000:1172,f000:0b11 |
| 0x0b83 | 1 | save_unknown_0b83 | code f000:1172 only | f000:1172,f000:0b11 |
| 0x0b84-0be7 | 100 | puzzle_best_moves | code f000:2ba2-2ba8 min-update from 027e; defaults f000:1180 | f000:2ba8,f000:1180,f000:0b11 |
| 0x0be8-0bee | 7 | save_unused_0be8 | code f000:1172 only | f000:1172,f000:0b11 |
| 0x0bef | 1 | opt_control_style | diff X-movement kept; code f000:40da toggle | f000:40da,f000:1172,f000:0b11 |
| 0x0bf0 | 1 | opt_match_length | diff 5->7 rounds; code f000:3929 match end | f000:40e7,f000:4247,f000:42a9,f000:1190,f000:0b11 |
| 0x0bf1 | 1 | save_unknown_0bf1 | code f000:1172 only | f000:1172,f000:0b11 |
| 0x0bf2 | 1 | opt_com_level | diff 4->0 alone in new save; code f000:3e83 cap | f000:40fd,f000:4258,f000:42b1,f000:118b,f000:0b11 |
| 0x0bf3 | 1 | opt_sound_test | diff tune kept; code f000:410d play | f000:4269,f000:42c0,f000:1172,f000:0b11 |
| 0x0bf4-0bf7 | 4 | save_unused_0bf4 | code f000:1172 only | f000:1172,f000:0b11 |

## Game code that changes saved values (26)

| Address | Name | Updates |
|---|---|---|
| f000:0a10 | eep_write_enable | cart EEPROM |
| f000:0a1a | eep_read_word | AX |
| f000:0a30 | eep_write_word | EEPROM word BX |
| f000:0a68 | save_write | EEPROM 0x00-0x7F |
| f000:0ac8 | save_load | RAM 0b80-0bf7 |
| f000:1060 | reset | whole machine (save seq: EWEN,  defaults,  load) |
| f000:1172 | save_defaults | RAM 0b80-0bff |
| f000:40b8 | option_exit_save | EEPROM (via f000:0a68) |
| f000:2208 | stage_end_save | EEPROM (via f000:0a68) |
| f000:246b | save_prompt | - |
| f000:2b96 | puzzle_record_update | 0b84+stage,  0b80,  0268 |
| f000:3db2 | hidden_progress_update | 0b81,  0268 |
| f000:3ed5 | vscom_progress_update | 0b82,  0268 |
| f000:40d4 | opt_toggle_control | 0bef |
| f000:40e1 | opt_cycle_match_length | 0bf0 |
| f000:4247 | opt_match_inc_right | 0bf0 |
| f000:40f7 | opt_cycle_com_level | 0bf2 |
| f000:4258 | opt_com_inc_right | 0bf2 |
| f000:410d | opt_sound_test_play | - |
| f000:4269 | opt_sound_inc | 0bf3 |
| f000:42c0 | opt_sound_dec | 0bf3 |
| f000:4121 | opt_clear_save | RAM 0b80-0bff |
| f000:125c | save_gate_tick | 0216,  0240 |
| f000:0077 | save_gate_clear | 0216 |
| f000:1da7 | move_counter_inc_a | 027e |
| f000:1de2 | move_counter_inc_b | 027e |
