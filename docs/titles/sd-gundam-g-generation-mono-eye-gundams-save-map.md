---
id: sd-gundam-g-generation-mono-eye-gundams-save-map
title: "SD Gundam G Generation: Mono-Eye Gundams — Save map"
sidebar_label: "Save map"
slug: /titles/sd-gundam-g-generation-mono-eye-gundams-save-map
---

# SD Gundam G Generation: Mono-Eye Gundams: save map

Part of [SD Gundam G Generation: Mono-Eye Gundams](/titles/sd-gundam-g-generation-mono-eye-gundams#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sd-gundam-g-generation-mono-eye-gundams/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sd-gundam-g-generation-mono-eye-gundams/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sd-gundam-g-generation-mono-eye-gundams/sd-gundam-g-generation-mono-eye-gundams.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: clear_flag (field 37), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (63 fields, 15 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x3000 | working area | Live game state kept in battery RAM while playing (unit tables, map data, counters). Not a save file: it is not read back at power-on, and saving copies parts of it into a file | bytes | confirmed |
| cartridge SRAM | 0x3000 | 0x4FEC | slots | Three save files of 0x1AA4 bytes, file n (n=1..3) at 0x3000 + (n-1)*0x1AA4 (0x3000, 0x4AA4, 0x6548). Rows below use file-1 offsets; every file has the same layout | struct[3] | confirmed |
| cartridge SRAM | 0x3000 | 0x2 | magic | Text "WV"; a file without it shows as NO DATA | ascii | confirmed |
| cartridge SRAM | 0x3002 | 0x1 | valid flag | Always 0 in a good file; the file is only accepted when this byte is 0 | u8 | confirmed |
| cartridge SRAM | 0x3003 | 0x1 | turn | Turn number shown in the file list ("1ターン"); 0 shows a different label instead of a turn | u8 | confirmed |
| cartridge SRAM | 0x3004 | 0x1 | area | Current map/area number; picks the area name shown in the file list (1 = space patrol area); value 0x35 shows a special label | u8 | confirmed |
| cartridge SRAM | 0x3005 | 0x1 | option flags | Bit flags (bits 0 and 1 are switched on/off by one menu routine); likely game settings | bitflags | guessed |
| cartridge SRAM | 0x3006 | 0x4 | map view | Four map position bytes (map cursor and view position on the battle map) | u8[4] | likely |
| cartridge SRAM | 0x300A | 0x4 | play time | Total play time in frames (75 per second; 4500 per minute), capped at 100 hours; the list shows hours and minutes | u32le | confirmed |
| cartridge SRAM | 0x300E | 0x4 | supply points | Supply points (0-999999) shown in the file list | u32le | confirmed |
| cartridge SRAM | 0x3012 | 0x4 | stage counter a | Counter cleared when a stage starts | u32le | guessed |
| cartridge SRAM | 0x3016 | 0x4 | stage counter b | Counter cleared when a stage starts; added as a bonus term in the post-stage supply tally | u32le | guessed |
| cartridge SRAM | 0x301A | 0x4 | stage counter c | Counter cleared when a stage starts; feeds the income term of the post-stage supply tally | u32le | guessed |
| cartridge SRAM | 0x301E | 0xD48 | units | 100 unit records of 0x22 bytes (unit n at 0x301E + n*0x22). Records 0-9 hold the player and map units in the saves seen; empty records are zero except byte 0x1E | struct[100] | confirmed |
| cartridge SRAM | unit+0x00 | 0x1 | unit team pos | Position of the unit inside its team (0-3); 0xFF = not in a team. Used on load to rebuild the team lists | u8 | likely |
| cartridge SRAM | unit+0x01 | 0x2 | unit team key | Team the unit belongs to (key into the team table); 0xFFFF = none | u16le | likely |
| cartridge SRAM | unit+0x03 | 0x2 | unit flags | State flags. Bit 8 = unit in use; bits 12-14 = state (1 before the first move, 2 on the map, 3 destroyed); low byte 0x10 = player side, 0x01 = enemy side | u16le | likely |
| cartridge SRAM | unit+0x05 | 0x2 | unit type | Unit (mobile suit) type number; the same number appears in the matching 12-byte table record | u16le | likely |
| cartridge SRAM | unit+0x07 | 0x4 | unit ammo | Ammunition left per weapon slot (99 = unlimited) | u8[4] | likely |
| cartridge SRAM | unit+0x0B | 0x5 | unit unknown 0b | Five bytes copied from the live record (0xFF filled for all units seen) | bytes | guessed |
| cartridge SRAM | unit+0x10 | 0x1 | unit index | Record number of the unit (0, 1, 2 ...) | u8 | likely |
| cartridge SRAM | unit+0x11 | 0x2 | unit hp | Current hit points | u16le | likely |
| cartridge SRAM | unit+0x13 | 0x2 | unit battle stat | Word nonzero (372, 378) only on the two enemy units that took damage | u16le | guessed |
| cartridge SRAM | unit+0x15 | 0x1 | unit unknown 15 | Byte holding 0x11 on exactly one unit per save (a different unit each save), 0 elsewhere | u8 | guessed |
| cartridge SRAM | unit+0x16 | 0x1 | unit unknown 16 | Byte copied from the live record; 0 everywhere seen | u8 | guessed |
| cartridge SRAM | unit+0x17 | 0x6 | unit counts | Six bytes; the first rose by 1 for units that destroyed an enemy (likely kill count); the other five are always 0 | u8[6] | guessed |
| cartridge SRAM | unit+0x1D | 0x1 | unit unknown 1d | Byte copied from the live record; constant per unit (1, 3 or 5) | u8 | guessed |
| cartridge SRAM | unit+0x1E | 0x1 | unit turn mark | Per-turn mark; 0 in the turn-1 save and 0xFF in all 100 records in the turn-2 save | u8 | guessed |
| cartridge SRAM | unit+0x1F | 0x3 | unit unknown 1f | One byte and one word copied from the live record (00 0000 on player units, 05 AB40 on enemies, 06 AF00 on one unit) | u8,u16le | guessed |
| cartridge SRAM | 0x3D66 | 0x690 | table 140 | 140 records of 12 bytes, copied from the live area with the last three words rotated. Records 0-9 match the 10 used units: byte 4 = record number, word 6 = the same type number as the unit; empty records read 00 00 00 00 FF 00... | struct[140] | confirmed |
| cartridge SRAM | rec140+0x01 | 0x1 | rec140 active | 1 on records of units in use, 0 on unused/empty records | u8 | likely |
| cartridge SRAM | rec140+0x08 | 0x4 | rec140 points | Value that grows in battle (+1, +43, +89 seen); likely experience or score | u32le | guessed |
| cartridge SRAM | 0x43F6 | 0x12 | block 43f6 | 0x12 bytes copied from the working area; all zero | bytes | guessed |
| cartridge SRAM | 0x4408 | 0x1 | byte 4408 | Byte copied from the working area; 0 | u8 | guessed |
| cartridge SRAM | 0x4409 | 0x1 | byte 4409 | Byte copied from the working area; 0 | u8 | guessed |
| cartridge SRAM | 0x440A | 0x1AF | block 440a | 0x1AF bytes copied from the working area; only offsets +0xD3/+0xDF/+0x197 set (01), rest 0 | bytes | guessed |
| cartridge SRAM | 0x45B9 | 0x14 | block 45b9 | 0x14 bytes copied from the working area (word copy); all zero | bytes | guessed |
| cartridge SRAM | 0x45CD | 0x14 | unused 45cd | Not written by the save routine; stays zero | zero | confirmed |
| cartridge SRAM | 0x45E1 | 0x28 | block 45e1 | 0x28 bytes copied from the working area; all zero | bytes | guessed |
| cartridge SRAM | 0x4609 | 0x20 | block 4609 | 0x20 bytes copied from main RAM; all 0xFF | bytes | guessed |
| cartridge SRAM | 0x4629 | 0xC | unused 4629 | Not written by the save routine; stays zero | zero | confirmed |
| cartridge SRAM | 0x4635 | 0x80 | block 4635 | 0x80 bytes copied from the working area; all zero | bytes | guessed |
| cartridge SRAM | 0x46B5 | 0x1 | byte 46b5 | Byte from main RAM; 0 | u8 | guessed |
| cartridge SRAM | 0x46B6 | 0x1 | byte 46b6 | Byte from main RAM; 0 | u8 | guessed |
| cartridge SRAM | 0x46B7 | 0x2 | word 46b7 | Word of bit flags from main RAM (0x0420; bit 15 tested by the supply tally) | u16le | guessed |
| cartridge SRAM | 0x46B9 | 0x1 | byte 46b9 | Byte from main RAM (1) | u8 | guessed |
| cartridge SRAM | 0x46BA | 0x1 | byte 46ba | Byte from main RAM (1 after a new game) | u8 | guessed |
| cartridge SRAM | 0x46BB | 0x64 | block 46bb | 0x64 bytes from main RAM (all zero here); byte 0x44 of this block is the difficulty shown in the file list (0 = normal) | bytes | likely |
| cartridge SRAM | 0x471F | 0x40 | flags 471f | 0x40 bytes of on/off flags (4 set in turn 1, 13 in turn 2) | u8[64] | guessed |
| cartridge SRAM | 0x475F | 0x2D | table 475f | 5 x 3 entries of 3 bytes (0xFF,0,0 when empty) | struct[15] | likely |
| cartridge SRAM | 0x478C | 0x9 | block 478c | 9 bytes from main RAM (23 04 17 01 22 04 00 00 20) | bytes | guessed |
| cartridge SRAM | 0x4795 | 0x1 | selected unit | A unit number from main RAM (0x22 -> 0x21 between saves; set to 0xFF on reset) | u8 | guessed |
| cartridge SRAM | 0x4796 | 0x2 | word 4796 | Word of flags from main RAM; 0 | u16le | guessed |
| cartridge SRAM | 0x4798 | 0x40 | block 4798 | 0x40 bytes from main RAM; all zero | bytes | guessed |
| cartridge SRAM | 0x47D8 | 0x1 | clear flag | Game-clear mark: when set, the file list shows an extra label on this file and the title menu checks it on every file | u8 | likely |
| cartridge SRAM | 0x47D9 | 0x1 | byte 47d9 | Byte from main RAM (a counter increased by one routine); 0 | u8 | guessed |
| cartridge SRAM | 0x47DA | 0x5 | block 47da | 5 bytes from main RAM; all zero | bytes | guessed |
| cartridge SRAM | 0x47DF | 0x1 | byte 47df | Byte from main RAM; 0 | u8 | guessed |
| cartridge SRAM | 0x47E0 | 0x1 | byte 47e0 | Byte from main RAM; 0 | u8 | guessed |
| cartridge SRAM | 0x47E1 | 0x4 | stage counter d | Counter cleared when a stage starts; feeds the expense term of the post-stage supply tally | u32le | guessed |
| cartridge SRAM | 0x47E5 | 0x2BD | unused 47e5 | Not written by the save routine; stays zero | zero | confirmed |
| cartridge SRAM | 0x4AA2 | 0x2 | checksum | CRC-16 (reflected polynomial 0x8408, start 0xFFFF, result inverted; CRC-16/X-25) over the 0x1AA2 bytes before it; a file with a wrong value is treated as empty | u16le | confirmed |
| cartridge SRAM | 0x7FEC | 0x14 | unused tail | After the third file; never written | zero | confirmed |

## Saved fields (9)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x13000 | 0x2 | sram_slot_magic | code 4c6c:18ec/4c6c:17d1 | 4c6c:18ec |
| SRAM window 0x13002 | 0x1 | sram_slot_valid | code 4c6c:1904/4c6c:17f2 | 4c6c:1904 |
| SRAM window 0x13003 | 0x1 | sram_slot_turn | code 4c6c:1998, list c000:0389; turn-1/turn-2 diff | 4c6c:1998 |
| SRAM window 0x13004 | 0x1 | sram_slot_area | code 4c6c:1998, list c000:02b7 | 4c6c:1998 |
| SRAM window 0x1300a | 0x4 | sram_slot_play_time | code 4c6c:191c, c000:0045; +330 frames over 4.4 s | 4c6c:191c |
| SRAM window 0x1300e | 0x4 | sram_slot_supply_points | code 4c6c:1998, c000:0402 | 4c6c:1998 |
| SRAM window 0x1301e | 0xd48 | sram_slot_units | code 4c6c:1b5e/4c6c:21b8 | 4c6c:1b5e |
| SRAM window 0x13d66 | 0x690 | sram_slot_table140 | code 4c6c:1cb8/4c6c:2394 | 4c6c:1cb8 |
| SRAM window 0x14aa2 | 0x2 | sram_slot_crc | code 4c6c:18d6/4c6c:1826; recomputed on all played files | 4c6c:18d6 |

## Game code that changes saved values (24)

| Address | Name | Updates |
|---|---|---|
| c000:08fe | save_to_slot | sram_slots |
| 4c6c:1844 | write_slot | sram_slot (all fields),  sram_slot_crc |
| 4c6c:1998 | write_slot_header_misc | file+3..0x1d,  +0x16b5..0x16ba,  +0x16bb(0x64),  +0x171f(0x40),  +0x178c..0x17e4,  +0x1609(0x20) |
| 4c6c:1b5e | write_slot_units | file+0x1e (100 x 0x22) |
| 4c6c:1cb8 | write_slot_table140 | file+0xd66 (140 x 0xc) |
| 4c6c:1d60 | write_slot_sram_blocks | file+0x13f6..0x16b4 |
| 4c6c:1e1d | write_slot_table5x3 | file+0x175f (45) |
| 8000:79b4 | crc16_x25 | returns crc |
| 4c6c:17d1 | check_slot_magic | - (returns bool) |
| 4c6c:17f2 | check_slot_flag | - (returns bool) |
| 4c6c:1813 | check_slot_crc | - (returns bool) |
| c000:00f6 | slot_state | - (returns bool) |
| 4c6c:1ec7 | load_slot | RAM vars and SRAM work area |
| 4c6c:21b8 | load_units | 1000:1a52,  1000:0f24,  1000:1328 |
| c000:0240 | draw_slot_entry | screen |
| c000:002a | tick_play_time | ds:0842 |
| 4c6c:0df5 | tally_supply | 1000:19ea (supply) |
| a000:0c9a | stage_start_init | ds:1af0=1,  1000:0406/0402/1324/19e4=0,  ds:021b=1,  ds:020e/020c=0 |
| 8000:0671 | new_game_init | ds:020a/020b/021c/0211/0212/0100/1a6c, 01e6,  1000:19e8/19ea |
| c000:071f | save_menu | screen,  sram_slots (via save_to_slot) |
| c000:0b0a | load_menu | RAM + SRAM work area (via load_slot) |
| c000:0179 | title_clear_check | - (returns bool) |
| c000:1314 | set_game_clear | ds:1a6c=0x35,  ds:1af0=0,  ds:0100=1 |
| 8000:877f | map_scroll | ds:0616-0619 (±3 steps) |
