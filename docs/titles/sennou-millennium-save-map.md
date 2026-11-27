---
id: sennou-millennium-save-map
title: "Sennou Millennium — Save map"
sidebar_label: "Save map"
slug: /titles/sennou-millennium-save-map
---

# Sennou Millennium: save map

Part of [Sennou Millennium](/titles/sennou-millennium#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sennou-millennium/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sennou-millennium/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (128 bytes)](/saves/sennou-millennium/sennou-millennium.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


**Saved keypad entry:** In a prepared game state, entering 1 and entering 12 changed raw cartridge EEPROM offsets 0x0c and 0x0d, along with the checksum bytes at 0x7e and 0x7f. The game emitted the changed save memory, and a fresh start restored the selected entry.
The starting state was prepared, rather than reached by playing from the beginning. Only these two entries were checked; this does not establish all accepted characters, maximum length, successful transmission or a ranking-service response.

## Save layout (24 fields, 10 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x00-0x7f | 128 | word scrambling | Every 16-bit word n (n=0..63) is stored scrambled: value XOR 0x55AA, then n rounds of: rotate left 1 bit, and flip bit 0 when bit 6 was clear before the rotate. Reading reverses this. All rows below give the unscrambled value. | u16le scrambled per word | confirmed |
| cartridge EEPROM | 0x00 | 4 | ranking value A | Number received from the online ranking service (shown as an 8-digit number on the records screen when the hidden option is on; "????????" when zero). Cleared whenever a new endless-mode record is set. | u32le | likely |
| cartridge EEPROM | 0x04 | 4 | ranking value B | Second number from the online ranking service, shown next to value A. | u32le | likely |
| cartridge EEPROM | 0x08 | 4 | ranking date | Date and time of the received ranking: month, day, hour, minute, one byte each. | 4 x u8 | likely |
| cartridge EEPROM | 0x0c | 8 | network ID number | Up to 15 phone-keypad digits used when connecting to the ranking service. Low 4 bits of the first byte = number of digits; then one digit per 4 bits (high half of byte 0, then low/high halves of the next bytes). Digit values 0-11 mean 0-9, *, #. | packed nibbles | likely |
| cartridge EEPROM | 0x14 | 4 | endless mode best score | Score of the stored endless-mode ("play forever") record (maximum 99999999). A new result replaces it when its score is greater than or equal. | u32le | confirmed |
| cartridge EEPROM | 0x18 | 2 | endless mode record time | Play time of the stored record in seconds (shown as hh:mm:ss, maximum 9:59:59). | u16le seconds | confirmed |
| cartridge EEPROM | 0x1a | 1 | endless mode record level | Level reached in the stored record (3 digits on screen). | u8 | confirmed |
| cartridge EEPROM | 0x1b | 1 | endless mode result portrait | Which result portrait the record ended on: high 4 bits = first scale 0-9, low 4 bits = second scale 0-4; a new game starts at 4 and 1. | 2 x 4-bit | confirmed |
| cartridge EEPROM | 0x1c | 4 | second mode best score | Best score of the second scoring game mode. Replaced when a result's score is greater than or equal. | u32le | likely |
| cartridge EEPROM | 0x20 | 2 | second mode record time | Play time of that record in seconds. | u16le seconds | likely |
| cartridge EEPROM | 0x22 | 1 | second mode highest level | Highest level ever reached in the second mode, kept as the maximum across games; also offered as the starting level. | u8 | likely |
| cartridge EEPROM | 0x23 | 1 | second mode record level | Level reached in the stored second-mode record. | u8 | likely |
| cartridge EEPROM | 0x24 | 4 | course progress | Four bytes, one per course/set of the stage-based mode: best stage number reached; updated only when the new value is higher. | 4 x u8 | likely |
| cartridge EEPROM | 0x28 | 2 | versus matches played | Number of two-player matches played (stops at 9999). | u16le | likely |
| cartridge EEPROM | 0x2a | 2 | versus matches won | Number of two-player matches won (stops at 9999); the screen shows played minus this as losses, plus the win rate. | u16le | likely |
| cartridge EEPROM | 0x2c | 1 | versus history slot | Next slot (0-4) of the 5-entry match history to overwrite; advances with wraparound after each match. | u8 | likely |
| cartridge EEPROM | 0x2d | 1 | versus history results | One bit per history slot: the result of that match (1 = won, set in the same branch as the won counter). | bitflags | likely |
| cartridge EEPROM | 0x2e | 60 | versus history names | 5 entries of 12 bytes: the opponent's name, 16 characters packed 6 bits each in little-endian bit order, from the set " 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ[]+-?." (values 43-47 read as space). | 6-bit packed text | likely |
| cartridge EEPROM | 0x6a | 10 | unused | No code in the game reads or writes these words; stays zero. | - | confirmed |
| cartridge EEPROM | 0x74 | 1 | hidden option flag | 0 or 1. Toggled by holding Y1+Y4+A+B while the game starts. When on, menus and the records screen use the alternate layout that shows the online ranking items. | u8 | confirmed |
| cartridge EEPROM | 0x75 | 1 | unused | High byte of the option word; always written as 0. | u8 | confirmed |
| cartridge EEPROM | 0x76 | 8 | unused | No code in the game reads or writes these words; stays zero. | - | confirmed |
| cartridge EEPROM | 0x7e | 2 | checksum | Bitwise NOT of the XOR of the 63 unscrambled words 0x00-0x7d (stored scrambled like the others). If it does not match at power-on the game clears the whole save; if the clear fails, saving is switched off. | u16le | confirmed |

## Saved fields (14)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| Cartridge EEPROM offset 0x14 | 4 | ee_endless_best_score | code c000:230c write+compare; 0 in saves with screen 00000000 | c000:230c |
| Cartridge EEPROM offset 0x18 | 2 | ee_endless_best_time | natural saves 243 s then 131 s matching screens; code c000:2342 | c000:2348 |
| Cartridge EEPROM offset 0x1a | 1 | ee_endless_best_level | natural saves 0 with screen 000; code c000:2358 | c000:235e |
| Cartridge EEPROM offset 0x1b | 1 | ee_endless_best_portrait | natural saves 0x41 = init values; code c000:234d | c000:235e |
| Cartridge EEPROM offset 0x00 | 8 | ee_ranking_values | code c000:e315 write, c000:cce7/cd22 display | c000:e315 c000:2368 c000:d8b2 |
| Cartridge EEPROM offset 0x08 | 4 | ee_ranking_date | code c000:e187 parse, c000:e346 write, c000:cd4b display | c000:e315 |
| Cartridge EEPROM offset 0x0c | 8 | ee_net_id_digits | code c000:c597 pack / c000:c573 unpack, c000:c512 write | c000:c512 |
| Cartridge EEPROM offset 0x1c | 8 | ee_mode2_record | code c000:32ff write, c000:d225 read | c000:32dd c000:32ff |
| Cartridge EEPROM offset 0x24 | 4 | ee_course_progress | code c000:7393 gate + c000:73a6 write | c000:73a6 |
| Cartridge EEPROM offset 0x28 | 66 | ee_versus_block | code c000:28e4 write, c000:cf0b/c000:d054 read | c000:28e4 |
| Cartridge EEPROM offset 0x74 | 2 | ee_option | natural boot experiment: buttons held -> word 0x3a = 1; code c000:01ff | c000:01ff |
| Cartridge EEPROM offset 0x7e | 2 | ee_checksum | recomputed over all 125 images: 124 OK | c000:144f c000:13ae |
| Cartridge EEPROM offset 0x6a | 10 | ee_unused_35_39 | audit of all 74 EEPROM call sites: no access; 0 in all saves | - |
| Cartridge EEPROM offset 0x76 | 8 | ee_unused_3b_3e | audit of all 74 EEPROM call sites: no access; 0 in all saves | - |

## Game code that changes saved values (46)

| Address | Name | Updates |
|---|---|---|
| c000:12d0 | ee_write_enable | EEPROM write-enable latch |
| c000:12e1 | ee_read_raw | AX |
| c000:12f6 | ee_write_raw | EEPROM word BX (+CF on timeout) |
| c000:1314 | ee_erase_all | EEPROM |
| c000:1325 | iee_read | AX |
| c000:1343 | iee_write | internal EEPROM word BX |
| c000:1370 | ee_setup | EEPROM latch |
| c000:1376 | ee_disable | RAM 0x1a2 |
| c000:137c | ee_verify | RAM 0x1a0,  CF |
| c000:13ae | ee_format | EEPROM words 0-0x3f |
| c000:13d5 | ee_read_word | AX |
| c000:13ea | ee_read_block | ES:DI |
| c000:1408 | ee_write_word | EEPROM word BX,  RAM 0x1a0 |
| c000:1425 | ee_write_block | CX words from BX |
| c000:144f | ee_write_checksum | EEPROM word 0x3f |
| c000:1460 | ee_scramble | AX |
| c000:1475 | ee_unscramble | AX |
| c000:00b0 | boot_save_init | EEPROM/RAM 0x1a2 |
| c000:01ff | option_load_toggle | RAM 0x396,  eeprom:74 |
| c000:230c | save_endless_record | eeprom words 0xa-0xd (clears 0-1) |
| c000:2226 | endless_game_over | SI+8,  SI+0xa |
| c000:32ff | save_mode2_record | eeprom words 0xe-0x11 |
| c000:32dd | save_mode2_max_level | eeprom word 0x11 low byte |
| c000:28e4 | save_versus_result | eeprom words 0x14-0x34 |
| c000:7393 | save_course_progress | eeprom words 0x12-0x13 |
| c000:c512 | save_net_id | eeprom words 6-9 |
| c000:c549 | load_net_id | RAM 0x1480,  SI+8 |
| c000:e15f | parse_ranking_reply | RAM 0x1480 |
| c000:e315 | save_ranking_reply | eeprom words 0-5 |
| c000:d895 | clear_records | eeprom ranges by AL |
| c000:cbd6 | records_screen_endless | screen |
| c000:d225 | mode2_result_screen | screen |
| c000:cf0b | versus_screen | screen |
| c000:d054 | versus_history_unpack | ES:DI string |
| c000:d97b | iee_read_owner | ES:DI |
| c000:d93a | name_xlat16 | ES:DI string |
| c000:9e55 | name_pack | RAM 0x3a3 |
| c000:02a2 | play_clock_tick | RAM 0x11e-0x121 |
| c000:02fe | play_clock_reset | RAM 0x11e-0x121 |
| c000:031f | play_clock_seconds | AX |
| c000:f427 | portrait_init | RAM 0x620-0x628 |
| c000:f48f | portrait_update | RAM 0x627,  0x628 |
| c000:6629 | score_reset | RAM 0x680/0x684,  0x688 |
| c000:65d0 | score_add | RAM 0x680/0x684 |
| c000:6604 | score_sub | RAM 0x680/0x684 |
| c000:664e | score_display | screen |
