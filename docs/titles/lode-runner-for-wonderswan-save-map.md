---
id: lode-runner-for-wonderswan-save-map
title: "Lode Runner for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/lode-runner-for-wonderswan-save-map
---

# Lode Runner for WonderSwan: save map

Part of [Lode Runner for WonderSwan](/titles/lode-runner-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/lode-runner-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/lode-runner-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/lode-runner-for-wonderswan/lode-runner-for-wonderswan.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: MAP 2 tiles (field 12), one tile (row 2, column 4) from 0 to 5, with Swankit v0.1.1. Give it as `--value` a JSON array of all 504 MAP 2 bytes, with item 60 (row 2, column 4) set to `5`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**MAP 2 record and music provenance:** The checked MAP 2 record occupies cartridge EEPROM offsets `0x0400–0x05FF`: 504 map bytes at `0x0400–0x05F7`, a two-byte music value at `0x05F8–0x05F9`, a four-byte checksum at `0x05FA–0x05FD`, and marker bytes `4C 97` at `0x05FE–0x05FF` (little-endian word `0x974C`). The checksum input is the preceding 506 bytes. With segment register `ES` equal to zero in these checks, working music byte RAM `0x058D` is read at ROM offset `0x861EE`; the writer clears the high byte and stages the word at RAM `0x17F8` before saving it at `0x05F8`. The checked loader code at ROM offset `0x86282` restores the low byte to RAM `0x058D`.
These coordinates describe the selected MAP 2 path. They do not establish every save slot or field. The stored two-byte width does not establish the allowed music-value range.

**Changed music value survives a fresh start:** An unchanged value-0 load, genuine save and fresh-start reload provided the control. A prepared save then changed the music byte from 0 to 1 and repaired its checksum: five EEPROM bytes changed in total. The game loaded value 1, genuinely saved it through the map editor, and restored it in a new emulator process using only the resulting save memory, without an emulator save state. All 504 map bytes stayed unchanged.
Only values 0 and 1 were tested in this experiment. This proves persistence for this selected record, not audible playback, the complete menu range or general validity of other values. The starting edited save was prepared.

**Bad-checksum fallback and subsequent repair:** A second prepared input changed only the music byte at `0x05F8` to 1 while keeping the old checksum. The checked load took the checksum-mismatch branch and the editor received a fallback map with music value 0; loading alone left the incoming save memory unchanged. Saving that fallback through the editor changed nine EEPROM bytes: four map bytes, the music byte and four checksum bytes. A fresh process then restored the newly valid fallback save and value 0.
The final reload tested the repaired valid save, not the original damaged input again. One damaged record was tested; this does not prove universal rejection of corrupt saves. The fallback helper’s complete execution was not recorded.

## Save layout (18 fields, 5 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 0x0E | settings block | Game settings: valid marker plus 6 words copied from work memory (stage/score-related bytes and a score-like 32-bit value). Never written during recorded play; layout from code only | u16le words; marker 0x974C valid / 0x96B3 being written | likely |
| cartridge EEPROM | 0x00E | 0x32 | unused | Not touched by any routine found; zero in every save | - | likely |
| cartridge EEPROM | 0x040 | 0x14 | stage-clear flags | Marker word then 9 words (144 bits) of per-stage clear flags, set/cleared/tested one bit at a time; default when absent is bit 0 set | u16le marker + bitflags | likely |
| cartridge EEPROM | 0x054 | 0x0C | unused | Not touched by any routine found; zero in every save | - | likely |
| cartridge EEPROM | 0x060 | 0x06 | best record | Marker word then a 32-bit best record (score-like); updated only when the current value beats the stored one | u16le marker + u32le | likely |
| cartridge EEPROM | 0x066 | 0x3A | unused | Not touched by any routine found; zero in every save | - | likely |
| cartridge EEPROM | 0x0A0 | 0x16 | name block | Marker word then 20 bytes of name/record text; default when absent is "##" | u16le marker + 20 text bytes | likely |
| cartridge EEPROM | 0x0B6 | 0x14A | unused | Not touched by any routine found; zero in every save | - | likely |
| cartridge EEPROM | 0x200 | 0x1F8 | MAP 1 tiles | Edited stage MAP 1: 28 columns x 18 rows, one byte per cell, row by row from the top-left. 0 = empty, 5 = solid frame block (the editor border: left/right columns and bottom row), 4 = brick block; the editor offers 23 tile codes (valid range 0x00-0x1E) | u8 tile codes, 28x18 row-major | confirmed (layout, codes 0/4/5) |
| cartridge EEPROM | 0x3F8 | 0x02 | MAP 1 music | Background music choice for MAP 1 (one of 4 tunes picked in the editor), 0-3 | u16le (high byte 0) | likely |
| cartridge EEPROM | 0x3FA | 0x04 | MAP 1 checksum | CRC-32 of the MAP 1 record bytes 0x200-0x3F9 (standard reflected CRC-32: polynomial 0xEDB88320, start 0xFFFFFFFF, final inversion); low word first, then high word | u32 as two u16le words (low, high) | confirmed |
| cartridge EEPROM | 0x3FE | 0x02 | MAP 1 valid marker | 0x974C when MAP 1 holds a map (bytes 4C 97); 0x96B3 is written first while saving, so an interrupted save reads as empty | u16le magic | confirmed |
| cartridge EEPROM | 0x400 | 0x1F8 | MAP 2 tiles | Edited stage MAP 2, same layout as MAP 1 (28x18 cells, row by row) | u8 tile codes, 28x18 row-major | confirmed (layout, codes 0/4/5) |
| cartridge EEPROM | 0x5F8 | 0x02 | MAP 2 music | Background music choice for MAP 2, 0-3 (0 in all recorded saves) | u16le (high byte 0) | likely |
| cartridge EEPROM | 0x5FA | 0x04 | MAP 2 checksum | CRC-32 of the MAP 2 record bytes 0x400-0x5F9, as for MAP 1 | u32 as two u16le words (low, high) | confirmed |
| cartridge EEPROM | 0x5FE | 0x02 | MAP 2 valid marker | 0x974C when MAP 2 holds a map | u16le magic | confirmed |
| cartridge EEPROM | 0x600 | 0x200 | unused | Zero in every save; the map routines address slot n at (n+1)*0x200 but the editor only offers MAP 1 and MAP 2 | - | likely |
| built-in EEPROM | 0x000 | 0x80 | console owner data | Console owner profile (name, birthday etc.), not written by this game; unchanged from power-on in every save | console format | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (37)

| Address | Name | Updates |
|---|---|---|
| 8000:61DA | save_edit_map | EEPROM slot (n+1)*0x200 bytes (marker,  map,  music,  CRC) |
| 8000:6229 | load_edit_map | edit_map_buffer,  map_width/height,  edit_map_music |
| 8000:61C3 | edit_map_exists | flags (ZF set iff marker present) |
| 8000:628B | invalidate_edit_map | EEPROM slot marker |
| 8000:62A2 | blank_map_fallback | edit_map_buffer (ROM blank),  edit_map_music = 0 |
| 8000:62BB | load_rom_stage | edit_map_buffer,  edit_map_music = 0 |
| 8000:632D | edit_slot_word_base | BX |
| 8000:7AB4 | crc32 | DX:AX |
| 8000:6307 | eeprom_write_word_verified | cart EEPROM word BX |
| 8000:6326 | eeprom_read_word | AX |
| 8000:0C19 | eeprom_write_word | cart EEPROM |
| 8000:0BFE | eeprom_read_word_raw | AX |
| 8000:0BE4 | eeprom_write_enable | cart EEPROM |
| 8000:6038 | save_trigger | EEPROM slot (via 61DA),  UI state + message 7 |
| 8000:5F4E | slot_picker | states,  edit_map_slot |
| 8000:60ED | music_picker | edit_map_music |
| 8000:6E35 | continue_from_map | edit_map_buffer or "no data" text |
| 8000:6482 | stage_to_buffer | edit_map_buffer,  map_width/height |
| 8000:64BD | convert_variants | edit_map_buffer (0x19->0x1B,  0x1A->0x1C) |
| 8000:64E4 | editor_cell_ptr | SI = &buffer[y][x] |
| 8000:6500 | editor_palette_lookup | cell code 0584,  palette table/index 0585/0586 |
| 8000:654D | tile_draw_at_cursor | video tilemap |
| 8000:656A | tile_draw | video tilemap (0x800 window) |
| 8000:6A1A | save_options | EEPROM words 0-6 |
| 8000:6A69 | load_options | 0300 fields |
| 8000:6AB2 | options_exist | flags (CF) |
| 8000:6AC7 | invalidate_options | EEPROM word 0 |
| 8000:6B2A | save_stage_flags | EEPROM words 0x20-0x29 |
| 8000:6AD3 | load_stage_flags | 0591 |
| 8000:6B51 | set_flag_bit | EEPROM words 0x20-0x29 (via load/set/save) |
| 8000:6B70 | clear_flag_bit | EEPROM words 0x20-0x29 (via load/clear/save) |
| 8000:6B91 | test_flag_bit | flags (ZF) |
| 8000:6BD7 | save_best_record | EEPROM words 0x30-0x32 |
| 8000:6BAA | load_best_record | 0591 (staging) |
| 8000:6C53 | record_progress | stage flags + best record |
| 8000:6C2D | save_name_block | EEPROM words 0x50-0x5A |
| 8000:6BFD | load_name_block | 068C |
