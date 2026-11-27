---
id: blue-wing-blitz-save-map
title: "Blue Wing Blitz — Save map"
sidebar_label: "Save map"
slug: /titles/blue-wing-blitz-save-map
---

# Blue Wing Blitz: save map

Part of [Blue Wing Blitz](/titles/blue-wing-blitz#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/blue-wing-blitz/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/blue-wing-blitz/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/blue-wing-blitz/blue-wing-blitz.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (47 fields, 11 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x5FF0 | work area (not save data) | Live working data kept in battery memory; the save routine copies three blocks of it into the save area below | mixed | confirmed |
| cartridge SRAM | 0x5FF0 | 2 | last save kind | Which save was made last: 0 = none, 1 = short save, 2 = full mission save; the title menu reads it to put the cursor on CONTINUE | u16le | confirmed |
| cartridge SRAM | 0x5FF2 | 0x0E | unused | Never touched by the save routine; always zero | - | confirmed |
| cartridge SRAM | 0x6000 | 0x400 | unit table (64 records of 16 bytes) | Copy of the mission object/unit list (work 0x0200-0x05FF); record n at 0x6000+16n, last byte of each record holds its own index n; unused records are FF-filled except the index byte | records | confirmed (layout); per-byte meanings below |
| cartridge SRAM | 0x6000 | 1 | unit status flags | Status/phase flags; the enemy aircraft record reads 0x20 on even turns and 0x11 on odd turns in every save, so it carries side-to-move/phase state; player record constant 0x20 | u8 bitflags | likely |
| cartridge SRAM | 0x6001 | 1 | unit side/owner | 0x02 player aircraft, 0x01 enemy aircraft, 0xFF neutral or reserve slots; the building record (unit 9) flips 0x8A->0x0A when destroyed, so bit 7 means intact | u8 | likely |
| cartridge SRAM | 0x6002 | 2 | unit bytes 2-3 | 0xFF 0xFF on both aircraft; varies on other records | u8 | unknown |
| cartridge SRAM | 0x6004 | 2 | unit bytes 4-5 | Zero on the player record; equal to the record index twice on units 1-8; 0x54 0x1B on the building record; static during the stage | u8 | unknown |
| cartridge SRAM | 0x6006 | 1 | unit byte 6 | 0x00 on the player record, 0x80 on the enemy record | u8 | unknown |
| cartridge SRAM | 0x6007 | 1 | unit per-turn countdown | Counts down about 2 per turn (48 at mission start, 22 in the verified save); lowered by the script subtract opcode | u8 | likely (countdown confirmed; exact resource guessed) |
| cartridge SRAM | 0x6008 | 4 | unit part condition (4 parts) | Four per-part condition values, 100 when undamaged, lowered after battles (verified save: 75, 68, 90, 50) | 4 x u8 (percent-like) | likely |
| cartridge SRAM | 0x600C | 1 | unit condition/ammo | Overall condition: 200 at start, 149 in the verified save; the battle screen shows a matching 200 for the 8mm gun | u8 | likely |
| cartridge SRAM | 0x600D | 2 | unit constants | Fixed per unit (60 and 20 on the player record; 255 and 6 on the enemy record) | 2 x u8 | guessed |
| cartridge SRAM | 0x600F | 1 | unit index | Own record index n | 0-63 | confirmed |
| cartridge SRAM | 0x6010 | 0x70 | units 1-7 | Other stage objects (reserve aircraft and similar); same 16-byte layout, full stats, static during the stage | record | guessed |
| cartridge SRAM | 0x6080 | 16 | unit 8 (enemy aircraft) | Enemy aircraft: same layout as the player record; one part value already 0 in the verified save | record | likely |
| cartridge SRAM | 0x6090 | 16 | unit 9 (target building) | Stage building/object record; side byte bit 7 clears when it is destroyed | record | likely |
| cartridge SRAM | 0x60A0 | 0x360 | units 10-63 (empty) | FF-filled records with only the index byte set | record | confirmed |
| cartridge SRAM | 0x6400 | 0x40 | stage data table | Static per-stage table of repeating row values (looks like terrain/map data); set at mission start, never changes after | u8 array | guessed |
| cartridge SRAM | 0x6440 | 0x1C0 | mission variables | Script variables of the running mission (work 0x0640-0x07FF): counters and flags, mostly zero | u8 / u16 | confirmed (copied); meanings below or unknown |
| cartridge SRAM | 0x6482 | 1 | battle temp counter | Set during battles (values 2,4,7 seen) and cleared later | u8 | guessed |
| cartridge SRAM | 0x64B4 | 1 | progress counter (+8 per battle) | Grows by 8 after each battle: 0, 8, 16, 24 across the saves | u8 | guessed |
| cartridge SRAM | 0x6532 | 1 | event counter | Counts 0->1->2 as stage events happen | u8 | guessed |
| cartridge SRAM | 0x6533 | 1 | event flag 1 | Goes 0->1 at the first battle/event | u8 | guessed |
| cartridge SRAM | 0x6534 | 1 | event flag 2 | Goes 0->1 together with the building-destroyed event | u8 | guessed |
| cartridge SRAM | 0x65F6 | 1 | turn number | Current turn shown on the TURN nn/99 banner (8 in the verified save) | u8 | confirmed |
| cartridge SRAM | 0x6600 | 0x70 | campaign variables | Copy of work 0x0800-0x086F; campaign data | mixed | confirmed (copied); meaning unknown |
| cartridge SRAM | 0x6670 | 8 | per-unit battle values | Eight small values (4,4,2,4,2,3,4,4), blank before the first battle; cleared and refilled by the scripts | 8 x u8 | guessed |
| cartridge SRAM | 0x6678 | 0x88 | campaign variables (cont ) | Copy of work 0x0878-0x08FF | mixed | confirmed (copied); meaning unknown |
| cartridge SRAM | 0x6700 | 0x100 | aircraft roster (8 records of 32 bytes) | Record n at 0x6700+32n (index first, index again as u32 at +0x10, two u16 stats at +0x14/+0x16 such as 300/2000); static during the stage | record with u16le stats | confirmed (layout); meanings guessed |
| cartridge SRAM | 0x6800 | 0x100 | roster padding | 32 zero bytes then 224 0xFF bytes from mission start on (all zero before); inside the copied block | bytes | guessed |
| cartridge SRAM | 0x6900 | 0x10 | pilot first name | Name characters: single-byte codes with a 0x20 prefix added per byte when confirmed, ended by 0x01; here 3 characters | codes + 0x20 flag, 0x01 end | confirmed (slot/encoding); glyph map partial |
| cartridge SRAM | 0x6910 | 0x10 | pilot last name | Second part of the pilot name, shown and printed together with the first part (here 3 characters plus 0x40 space padding to 6) | codes + 0x20 flag, 0x01 end; 0x40 pad | likely |
| cartridge SRAM | 0x6920 | 0x60 | spare pilot names | Six 16-byte slots of unused default pilot names from the ROM table | bytes | confirmed (source); use guessed |
| cartridge SRAM | 0x6980 | 0x10 | first aircraft name | Name given to the first aircraft | codes + 0x20 flag, 0x01 end | likely |
| cartridge SRAM | 0x6990 | 0x10 | second aircraft name | Name given to the second aircraft | codes + 0x20 flag, 0x01 end | likely |
| cartridge SRAM | 0x69A0 | 0x60 | spare aircraft names | Six 16-byte slots of unused default aircraft names from the ROM table | bytes | confirmed (source); use guessed |
| cartridge SRAM | 0x6A00 | 0x100 | event flags | Copy of work 0x0F00-0x0FFF; byte 4 goes 0->1 with the building-destroyed event | u8 / bitflags | confirmed (copied); meanings guessed |
| cartridge SRAM | 0x6B00 | 0x100 | bit-mask block | Copy of work 0x1000-0x10FF; bit masks, static during the stage (possibly map visibility); the script store opcode has a bit-addressing mode for such data | bit arrays | confirmed (copied); meaning guessed |
| cartridge SRAM | 0x6C00 | 1 | save marker | Always 0x49 when the full save is valid; cleared to 0 while the save is being written | u8 const 0x49 | confirmed |
| cartridge SRAM | 0x6C01 | 1 | checksum | 8-bit sum of the 0xC01 bytes 0x6000-0x6C00 (includes the 0x49 marker); loading fails if it does not match | u8 sum8 | confirmed |
| cartridge SRAM | 0x6C02 | 0x9FE | unused | Never touched by the save routine; always zero | - | confirmed |
| cartridge SRAM | 0x7600 | 0x400 | short save data | Second save kind: copy of work 0x0800-0x0BFF only (roster and names, no map state); empty in every played save | bytes | confirmed (code); never seen filled |
| cartridge SRAM | 0x7A00 | 1 | short save marker | 0x49 when the short save is valid | u8 const 0x49 | confirmed (code only) |
| cartridge SRAM | 0x7A01 | 1 | short save checksum | 8-bit sum of 0x7600-0x7A00 (0x401 bytes, marker included) | u8 sum8 | confirmed (code only) |
| cartridge SRAM | 0x7A02 | 0x5FE | unused | Always zero | - | confirmed |
| built-in EEPROM | 0x000 | 0x800 | not used | The game never changes the console's internal memory | - | confirmed |

## Saved fields (9)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x15ff0 | 2 | sram_save_kind | code f000:7e6b, f000:7f6f, f000:a93b, f000:a948; diff; boot reads | f000:7df2,f000:a948 |
| SRAM window 0x16000 | 600 | sram_save_full_units | code f000:7e87..7ebe; write-watch pairs (delta 0x5e00) | f000:7df2 |
| SRAM window 0x16600 | 400 | sram_save_full_campaign | code f000:7ec6..7f03; write-watch pairs | f000:7df2 |
| SRAM window 0x16a00 | 200 | sram_save_full_flags | code f000:7f0b..7f48; write-watch pairs (delta 0x5b00) | f000:7df2 |
| SRAM window 0x16c00 | 1 | sram_save_full_marker | code f000:7e75, f000:7f50, f000:801f, f000:8183 | f000:7df2 |
| SRAM window 0x16c01 | 1 | sram_save_full_sum8 | code f000:7f56..7f6b; recomputed 68/68 | f000:7df2 |
| SRAM window 0x17600 | 400 | sram_save_short | code f000:7e0d..7e44 | f000:7df2 |
| SRAM window 0x17a00 | 1 | sram_save_short_marker | code f000:7e4c, f000:7f8f, f000:813c | f000:7df2 |
| SRAM window 0x17a01 | 1 | sram_save_short_sum8 | code f000:7e52..7e67 | f000:7df2 |

## Game code that changes saved values (15)

| Address | Name | Updates |
|---|---|---|
| f000:7df2 | script_op_save_game | sram_save_full_*, sram_save_short_*, sram_save_kind, script_result |
| f000:7f83 | script_op_load_or_check_save | work 10200-10bff, 10f00-110ff; script_result |
| f000:a93b | script_op_get_save_kind | script_result |
| f000:a948 | script_op_set_save_kind | sram_save_kind |
| f000:a9a3 | script_group_dispatch_0B | (dispatches) |
| f000:7de2 | script_group_dispatch_0A | (dispatches) |
| f000:204d | script_main_loop_map | thread script ptrs; (runs whole VM) |
| f000:d32d | script_main_loop_text | thread script ptrs; text output |
| f000:39ec | script_op_default_nop | - |
| f000:4452 | script_op_store_var | work vars (unit flags/indices,  battle counter,  event flags,  bit vars) |
| f000:53f1 | script_op_add_var | work_turn,  work_progress8,  work_mission_vars |
| f000:5428 | script_op_sub_var | work_unit_fuel |
| f000:81c6 | script_op_copy_block | work_unit0_condition,  work_battle_values |
| f000:825a | script_op_fill_block | work_battle_values |
| f000:4307 | script_resolve_operand | script_resolved_ptr,  script_access_size |
