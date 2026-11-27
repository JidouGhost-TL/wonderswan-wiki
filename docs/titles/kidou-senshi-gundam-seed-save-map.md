---
id: kidou-senshi-gundam-seed-save-map
title: "Kidou Senshi Gundam SEED — Save map"
sidebar_label: "Save map"
slug: /titles/kidou-senshi-gundam-seed-save-map
---

# Kidou Senshi Gundam SEED: save map

Part of [Kidou Senshi Gundam SEED](/titles/kidou-senshi-gundam-seed#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kidou-senshi-gundam-seed/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kidou-senshi-gundam-seed/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/kidou-senshi-gundam-seed/kidou-senshi-gundam-seed.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: bonus rank (field 5), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Loading saved data:** In a prepared-save emulator test, the loading code read 32 bytes through the cartridge SRAM window and wrote them to internal RAM at 0xc5d1–0xc5f0. With the declared 32 KiB save-memory mapping, these correspond to save-file offsets 0x19–0x38; offset 0x33 reaches RAM 0xc5eb.
These are 32 observed iterations of a longer copy, not its complete length. The prepared save’s earlier origin is unknown. Field meanings and writing these values back to the save have not been verified.

**An observed save-byte write:** In a prepared-save emulator test, save-file byte 0x07 changed from 0x01 to 0x00. The captured byte store was at 5000:eb6f (ROM offset 0x35eb6f), writing to ES:SI+7 with ES=0x1000 and SI=0. The save-file offset assumes the declared 32 KiB save-memory mapping.
This test does not establish the field's meaning or the source of the written value. It also does not establish whether the change survives loading the save again.

**Following one loaded byte:** In a prepared-save emulator test, value 0x02 at save-file offset 0x33 loaded into RAM 0xc5eb. Code at 4000:aaa0 read that RAM byte, then directly called the routine at 4000:0562 with 0x02 in register AL. A later observed store wrote 0x02 to RAM 0xc5eb.
This follows the observed value 0x02 only; it does not establish a rule for other values, the field's meaning or writing byte 0x33 back to the save. The file offset assumes the declared 32 KiB save-memory mapping. The prepared save's earlier origin is unknown.

## Save layout (24 fields, 15 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 4 | signature | Save signature, the letters SEED; anything else at power-on means no save and all save flags are cleared | ascii | confirmed |
| cartridge SRAM | 0004 | 2 | format version | Format number 0x0870, checked together with the signature | u16le | confirmed |
| cartridge SRAM | 0006 | 1 | story save present | 1 when a story progress record (offsets 000b-0014) has been written; cleared when that record is erased | u8 bool | confirmed |
| cartridge SRAM | 0007 | 1 | suspended game present | 1 when a suspended (paused) mission snapshot is stored at 0019-48b5; set when the player suspends, cleared again as soon as the snapshot is resumed, so a suspend can be resumed only once | u8 bool | confirmed |
| cartridge SRAM | 0008 | 1 | game cleared | Set to 1 when the ending is reached; only while set do later missions add to the bonus counter at 000a | u8 bool | likely |
| cartridge SRAM | 0009 | 1 | bonus rank | Rank 0-5 derived from the bonus counter (0-2 -> 0, 3-5 -> 1, 6-8 -> 2, 9-11 -> 3, 12-14 -> 4, 15+ -> 5); only ever rises | u8 | likely |
| cartridge SRAM | 000a | 1 | bonus counter | Count of 20,000-point score milestones earned after the game is cleared, capped at 100 | u8 | likely |
| cartridge SRAM | 000b | 1 | story: mission number | Mission (stage) the story save resumes at, 0 = first mission; values 8-12 are used by special start modes that do not add score | u8 | likely |
| cartridge SRAM | 000c | 4 | story: four settings | Four gauges, values 1-6 in two tradeoff pairs (each pair sums to 6: raising one lowers its partner); they start at 3,3,3,3 on a new game | u8 x4 | guessed |
| cartridge SRAM | 0010 | 1 | story: score milestones | Number of 20,000-point milestones reached in the campaign, capped at 6 | u8 | likely |
| cartridge SRAM | 0011 | 4 | story: total score | Campaign total score, capped at 9,999,999; each mission result adds its points (low word first) | u32le (two u16le, low then high) | confirmed |
| cartridge SRAM | 0015 | 4 | unused | Never written or read by the save code | - | confirmed |
| cartridge SRAM | 0019 | 2 | suspend: scene number | Game scene the snapshot was taken in (7 = mission in progress); part of the copied work memory block below | u16le | confirmed |
| cartridge SRAM | 001b | 1059 | suspend: game work memory | Rest of the mission work memory (RAM c5d3-c9f5): unit, map and mission state; copied as one block, individual fields not mapped | raw copy | confirmed |
| cartridge SRAM | 043e | 181 | suspend: work memory 2 | Second work memory block (RAM daf0-dba4); meaning not mapped | raw copy | confirmed |
| cartridge SRAM | 04f3 | 512 | suspend: colour palettes | All colour palettes at the moment of suspending (RAM fe00-ffff) | 16-bit colours (raw copy) | confirmed |
| cartridge SRAM | 06f3 | 12288 | suspend: tile graphics | Tile graphics in video memory (RAM 4000-6fff) | raw copy | confirmed |
| cartridge SRAM | 36f3 | 4096 | suspend: screen maps | Screen layout maps and sprite table area (RAM 0800-17ff) | raw copy | likely |
| cartridge SRAM | 46f3 | 440 | suspend: object list | Object list of 40 entries x 11 bytes (RAM c412-c5c9), the moving objects on screen | raw copy, 40 x 11 bytes | confirmed |
| cartridge SRAM | 48ab | 5 | suspend: settings and milestones | Copy of the four settings and the milestone count (RAM efe4-efe8), same meaning as 000c-0010 | u8 x5 | confirmed |
| cartridge SRAM | 48b0 | 1 | suspend: flag A | Single mission flag (RAM da93), values 0/1; meaning not traced | u8 | guessed |
| cartridge SRAM | 48b1 | 1 | suspend: flag B | Single mission flag (RAM daa1), values 0-2; meaning not traced | u8 | guessed |
| cartridge SRAM | 48b2 | 4 | suspend: total score | Copy of the campaign total score (RAM f008-f00b), same as 0011 | u32le | confirmed |
| cartridge SRAM | 48b6 | 14154 | unused | Rest of the 32 KiB save memory; never written or read | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| sram:0000-000a | 11 | sram_header | code 5000:eb41 writes / 5000:eace reads; decompiled both | 5000:eb41 |
| sram:000b-0014 | 10 | sram_story_record | code 5000:ea20 writes / 5000:ea7c reads; decompiled both | 5000:ea20 |
| sram:0019-48b5 | 18589 | sram_suspend_snapshot | code 5000:eb8c writes / 5000:ec5d reads; decompiled both; block sizes verified | 5000:eb8c |

## Game code that changes saved values (16)

| Address | Name | Updates |
|---|---|---|
| 5000:eb41 | save_write_header | sram:0000-000a |
| 5000:eace | save_check_header | c5cc-c5d0 |
| 5000:ea20 | save_write_story_record | sram:0006 (=1),  sram:000b-0014 |
| 5000:ea7c | save_load_story_record | c652,  efe4-efe8,  f008-f00b |
| 5000:eb8c | save_write_suspend | sram:0007 (=1),  sram:0019-48b5; c5ea (=0) |
| 5000:ec5d | save_load_suspend | the same RAM blocks; sram:0007 (=0) |
| 5000:c000 | suspend_check_and_power_off | c5cb (=0),  port 62 (power off),  scene (=2) |
| 4000:fa5b | bonus_counter_update | c5d0,  c5cf,  sram header |
| 4000:f931 | mission_result_score | f008-f00b,  efe8,  300c |
| 4000:c425 | title_menu_dispatch | c652,  efe4-efe8,  f008 (new game),  scene c5d1 |
| bank3a:09eb | title_cursor_init | 2fd5 (0/1/2) |
| 4000:fbc9 | erase_save_menu | c5cc-c5d0 (=0),  sram header |
| 4000:e562 | story_record_menu | choice1: c652 (=0) + record reload; choice2: c5cc (=0) + header |
| 4000:e128 | post_mission_save_step | eff2,  sram story record |
| 4000:ca8a | settings_adjust | efe4-efe7 (paired 1-6),  2fe9 (=10) |
| 4000:c8ad | settings_display | screen bars |
