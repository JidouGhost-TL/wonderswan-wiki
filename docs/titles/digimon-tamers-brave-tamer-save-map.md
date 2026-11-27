---
id: digimon-tamers-brave-tamer-save-map
title: "Digimon Tamers: Brave Tamer — Save map"
sidebar_label: "Save map"
slug: /titles/digimon-tamers-brave-tamer-save-map
---

# Digimon Tamers: Brave Tamer: save map

Part of [Digimon Tamers: Brave Tamer](/titles/digimon-tamers-brave-tamer#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digimon-tamers-brave-tamer/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digimon-tamers-brave-tamer/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/digimon-tamers-brave-tamer/digimon-tamers-brave-tamer.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: map_id (field 21), 0 to 5, only with a later build (not released yet). Give it as `--value` `5`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (45 fields, 18 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 1 | start marker | Block start marker, always 2; loading rejects the save if it is not 2 | u8 | confirmed |
| cartridge EEPROM | 0x001 | 2 | body length | Length of the save body: 0x06AC (1708). The end marker sits at 0x003+length and the checksum right after it | u16le | confirmed |
| cartridge EEPROM | 0x003 | 16 | magic | Game ID text 'BRAVETAMER_V001' plus a zero byte, copied from the cartridge; loading compares the first 15 bytes and treats a mismatch as no save | ASCII | confirmed |
| cartridge EEPROM | 0x013 | 2 | unknown a86 | Unknown game value (zeroed at new game; no direct code users found in the full instruction dump) | u16le? | guessed |
| cartridge EEPROM | 0x015 | 2 | unknown a88 | Unknown game value (zeroed at new game) | u16le? | guessed |
| cartridge EEPROM | 0x017 | 102 | id list | List of up to 50 two-byte entry numbers (51 slots kept), 0xFFFF = empty; entry numbers fall in four ranges (0-32, 33-56, 57-157, 158-288), most likely the owned items/cards by kind | u16le x51 | likely |
| cartridge EEPROM | 0x07d | 1 | id list count | Number of used entries in the list above (maximum 50) | u8 | confirmed |
| cartridge EEPROM | 0x07e | 4 | unknown af1 | Two unknown values zeroed at new game | u16le x2? | guessed |
| cartridge EEPROM | 0x082 | 24 | unknown af5 | Unknown, part of the same RAM block | bytes | guessed |
| cartridge EEPROM | 0x09a | 1 | unknown b0d | Unknown value zeroed at new game | u8 | guessed |
| cartridge EEPROM | 0x09b | 19 | unknown b0e | Unknown, part of the same RAM block | bytes | guessed |
| cartridge EEPROM | 0x0ae | 6 | player name | Player (tamer) name in the game's own text code, ended by 0xFF; dialogue inserts it where the script has the name marker. All saves hold the default name from the cartridge | game text code, 0xFF-terminated | confirmed |
| cartridge EEPROM | 0x0b4 | 147 | unknown b27 | Unknown remainder of the RAM block 0xCA86-0xCBB9 (one byte read with an index by the field routine e000:2bd2; the byte at block +0x92 is set to 8 and compared by the title code d000:d4e3) | bytes | guessed |
| cartridge EEPROM | 0x147 | 327 | party records 3x109 | Three records of 109 bytes each, one per party follower (RAM 0xC932, 0xC99F, 0xCA0C); a slot counts as used when its byte at +0 and its word at +12 are both nonzero; other code compares words at +0/+4/+10/+14, bytes at +16..+22 and a flag bit at +29 | u8 active flag + u16le id word at +12, rest unknown | likely |
| cartridge EEPROM | 0x28e | 1 | party follow flag | Party flag: when 0 the three followers are drawn as the default type; also read by battle/menu code | u8 | likely |
| cartridge EEPROM | 0x28f | 975 | unknown records 15x65 | Fifteen records of 65 bytes each (RAM 0xF2D8); no code in the disassembled game reads or writes them except saving, loading and new-game setup, so their purpose is unknown | 15 x 65-byte record | guessed |
| cartridge EEPROM | 0x65e | 16 | block head16 | 16 bytes copied from the cartridge at new game (23 23 then zeros); purpose unknown | bytes | guessed |
| cartridge EEPROM | 0x66e | 1 | menu mode | Switch that picks a 2-entry or a 7-entry menu | u8 | likely |
| cartridge EEPROM | 0x66f | 9 | menu slots9 | Nine slots, 0xFF = empty | bytes | likely |
| cartridge EEPROM | 0x678 | 1 | tail byte | Unknown byte at the end of the block | u8 | guessed |
| cartridge EEPROM | 0x679 | 8 | lookup key8 | Eight-byte value matched against an 8-entry table (entries 26 bytes apart); the match position or 0xFF (no match) is the result | bytes | likely |
| cartridge EEPROM | 0x681 | 1 | map id | Current area / map number; the field code branches on it (values 0-14 seen) | u8 | likely |
| cartridge EEPROM | 0x682 | 1 | story progress | Story progress counter; the story dispatcher both advances it and switches on it to run each story step | u8 | confirmed |
| cartridge EEPROM | 0x683 | 1 | event flags | Event flag bits (bits 5-7 tested; the scripted save clears bits 5-7 first) | bitflags | likely |
| cartridge EEPROM | 0x684 | 1 | view x | Map view left edge (in tiles); added to the party X positions to get map positions | u8 | likely |
| cartridge EEPROM | 0x685 | 1 | view y | Map view top edge (in tiles); new game sets 22 | u8 | likely |
| cartridge EEPROM | 0x686 | 1 | saved view x | Copy of the view X kept by an event as a return point | u8 | likely |
| cartridge EEPROM | 0x687 | 1 | saved view y | Copy of the view Y kept by an event as a return point; new game sets 22 | u8 | likely |
| cartridge EEPROM | 0x688 | 4 | party x | X positions (tiles, inside the view) of the 4 party characters on the map (leader first); new game sets 8 | u8 x4 | confirmed |
| cartridge EEPROM | 0x68c | 4 | party y | Y positions (tiles, inside the view) of the 4 party characters; new game sets 12 | u8 x4 | confirmed |
| cartridge EEPROM | 0x690 | 1 | field mode | Field state switch; while set, a once-per-minute countdown timer runs | u8 | likely |
| cartridge EEPROM | 0x691 | 1 | unknown f110 | Unknown byte compared with 9 and 10 by the field code | u8 | guessed |
| cartridge EEPROM | 0x692 | 1 | unknown f10c | Unknown byte read by the field code | u8 | guessed |
| cartridge EEPROM | 0x693 | 5 | flags 5 | Five flag bytes cleared together with the story reset | bytes | guessed |
| cartridge EEPROM | 0x698 | 7 | flags 7 | Seven flag bytes (one is toggled with XOR by the field code) | bytes | guessed |
| cartridge EEPROM | 0x69f | 2 | event flag word | Story-script bit flags set one by one (bits 0, 1, 2, 13, 14, 15 and computed bits seen) | u16le bitflags | confirmed |
| cartridge EEPROM | 0x6a1 | 1 | timer seconds | Seconds part of the play timer (0-59), counted once per second (every 75 frames) | u8 | confirmed |
| cartridge EEPROM | 0x6a2 | 2 | timer minutes | Minutes part of the play timer, stops at 300; some story steps reset the timer to 0 | u16le | confirmed |
| cartridge EEPROM | 0x6a4 | 11 | padding | Zero bytes written by the save routine | zero | confirmed |
| cartridge EEPROM | 0x6af | 1 | end marker | Block end marker, always 3; loading rejects the save if it is not 3 | u8 | confirmed |
| cartridge EEPROM | 0x6b0 | 2 | checksum | CRC-16/KERMIT (reflected 0x1021, start 0, no final XOR) over bytes 0x001-0x6AF, stored low byte first | u16le CRC | confirmed |
| cartridge EEPROM | 0x6b2 | 78 | unused gap | Not written by the save | - | confirmed |
| cartridge EEPROM | 0x700 | 16 | cleared area | Cleared to zero after every save | zero | confirmed |
| cartridge EEPROM | 0x710 | 240 | unused tail | Not touched by the game | - | confirmed |
| built-in EEPROM | 0x000 | 2048 | console owner data | Console owner profile; not written by the game save | - | confirmed |

## Saved fields (1)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x03000 | 1714 | save_buffer | code b000:df4c/b000:ddc3/b000:dd2a; CRC recomputed on 3 saves | b000:df4c,b000:ddc3,b000:dd86 |

## Game code that changes saved values (35)

| Address | Name | Updates |
|---|---|---|
| b000:df4c | save_game | save_buffer, EEPROM 0x000-0x6b1, 0x700-0x70f |
| b000:ddc3 | save_frame_write_verify | save_buffer[0..2], end marker, crc;EEPROM via dd2a |
| b000:1f28 | crc16_kermit_block | AX = byteswapped KERMIT |
| b000:1f54 | crc16_kermit_step | BX = step(BX, AL) |
| b000:dd2a | eeprom_write_block_if_changed | cart EEPROM words |
| b000:dd86 | eeprom_read_block | save_buffer |
| b000:de73 | eeprom_read_and_check | save_buffer + AL status |
| b000:dead | save_check_markers_crc | AL = 0 ok / 1 bad-start / 2 bad-end / 3 bad-crc |
| b000:e159 | load_game | all saved RAM fields (or check-only if arg -1) |
| b000:e3f5 | eeprom_clear_700 | EEPROM words 0x380-0x387 (bytes 0x700-0x70f) |
| b000:0293 | cart_eeprom_read_word | AX = word |
| b000:02b5 | cart_eeprom_write_word | EEPROM word |
| b000:40b3 | cart_eeprom_read_word_hw | AX = word |
| b000:4159 | cart_eeprom_write_word_hw | ports C4-C8 (EEPROM word) |
| f000:dbee | far_memcpy | dst block |
| b000:c2ac | new_game_init | all saved RAM fields |
| b000:c267 | boot_load_or_init | 0e778 flag; saved RAM or defaults |
| b000:d8f2 | driver_params_init | 0e7cc..0e7d2 params |
| b000:4e98 | clock_tick | frame_counter, timer_seconds, timer_minutes, battle_countdown |
| f000:db3d | divmod32 | DX:CX = 32-bit remainder |
| c000:1504 | id_list_add | id_list, id_list_count |
| c000:1548 | id_list_remove | id_list, id_list_count |
| c000:14fa | id_list_clear | id_list, id_list_count |
| c000:003f | id_kind_of | (kind,  index-in-kind) |
| e000:0ad2 | field_main | party_x/y, saved_view_x/y, flags; menu save via df4c at e000:1989 |
| e000:416f | party_setup | sprites, party_slot_map,  follower x/y |
| f000:c880 | story_dispatcher | story_progress, event_flags, event_flag_word, timer reset; scripted save at f000:da54 (progress 'r'->'s') |
| e000:4a8a | dialogue_insert_name | text buffer 0f152 |
| f000:795c | block_f9fc_defaults | block head 16 bytes |
| f000:7975 | block_f9fc_init | block_f9fc head/mode/slots |
| f000:7701 | menu_build | menu state |
| f000:77e2 | menu_input | menu cursor/input |
| f000:7b97 | key_lookup_8 | index or 0xff |
| c000:0285 | record_compare_3 | - |
| d000:d60b | title_menu | title menu with/without Continue |
