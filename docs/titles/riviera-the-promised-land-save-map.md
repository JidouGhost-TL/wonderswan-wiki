---
id: riviera-the-promised-land-save-map
title: "Riviera: The Promised Land — Save map"
sidebar_label: "Save map"
slug: /titles/riviera-the-promised-land-save-map
---

# Riviera: The Promised Land: save map

Part of [Riviera: The Promised Land](/titles/riviera-the-promised-land#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/riviera-the-promised-land/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/riviera-the-promised-land/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/riviera-the-promised-land/riviera-the-promised-land.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (40 fields, 17 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| sram | 20D0 | 16 | magic | File tag "WANDER SWAN RIVI" | ASCII | confirmed |
| sram | 20E0 | 1 | flags valid | Low nibble: bit i set = DATA i+1 holds a save (bit 3 = fourth region, never seen set) | bits | confirmed |
| sram | 20E0 | 1 | flags last | High nibble: last-saved slot + 1 (0 = none) | 4-bit int | confirmed |
| sram | 20E0 | 1 | flags reserved | Bits 3 and 7, always 0 | bits | likely |
| sram | 20E1 | 1 | flags pad | Always 0x00 between flags and DATA 1 | raw | unknown |
| sram | 20E2 | 3108 | slot0 data | DATA 1 gameplay state (time, progress, party, records) | mixed binary | confirmed |
| sram | 2D06 | 4 | slot0 checksum | 32-bit sum of the 3108 DATA 1 bytes | u32 little-endian | confirmed |
| sram | 2D0A | 3108 | slot1 data | DATA 2 gameplay state, same layout as DATA 1 | mixed binary | confirmed |
| sram | 392E | 4 | slot1 checksum | 32-bit sum of the 3108 DATA 2 bytes | u32 little-endian | confirmed |
| sram | 3932 | 3108 | slot2 data | DATA 3 gameplay state, same layout (empty here) | mixed binary | confirmed |
| sram | 4556 | 4 | slot2 checksum | 32-bit sum of the 3108 DATA 3 bytes | u32 little-endian | confirmed |
| sram | slot+0x00 | 3 | play time | Play clock hours, minutes, seconds (00:14:33 on Continue) | 3 bytes binary, not BCD | confirmed |
| sram | slot+0x03 | 1 | play tick | Sub-second clock tick (values 0x1B/0x25/0x2A seen) | byte | likely |
| sram | slot+0x04 | 1 | location id | Area/location id (0x03 at AREA 1-2, road to the grotto) | byte | guessed |
| sram | slot+0x05 | 1 | unk 05 | 0x10 | raw | unknown |
| sram | slot+0x06 | 1 | unk 06 | 0x03 | raw | unknown |
| sram | slot+0x07 | 1 | unk 07 | 0x00 | raw | unknown |
| sram | slot+0x08 | 1 | score hi guess | 0x24 (36): possibly score/100 (36*100 = 3600 SCORE) | byte | guessed |
| sram | slot+0x116 | 6 | unk pairs | 02 10 0A 10 08 10: three value/0x10 pairs | raw | unknown |
| sram | slot+0x2A2 | 10 | record flags | FF x8 then 01 01 (8 empty + 2 filled flags?) | raw | unknown |
| sram | slot+0x30E | 92 | stats block | Dense stats block with several 0x64 (100) values | raw | unknown |
| sram | slot+0x369 | 1 | turn guess a | 0x06: TURN counter (6 on Continue)? | byte | guessed |
| sram | slot+0x475 | 1 | volatile b | 00->05->00 across three saves at same progress | byte | unknown |
| sram | slot+0x465 | 36 | party flags | Party/status flags with FF holes | raw | unknown |
| sram | slot+0x510 | 33 | empty slots | FF x33 (33 empty record slots?) | raw | guessed |
| sram | slot+0x5CC | 5x156 | char records | Five 156-byte records starting 07 0B 0F 13 17 (per-character data?) | raw | guessed |
| sram | slot+0x8D8 | 8 | record6 | 01 01 01 06 ... (6th record or turn-related?) | raw | unknown |
| sram | slot+0x8DE | 48 | bitmask block | A8/86/8D-prefixed triplets mixed with FF (bitmask table?) | raw | unknown |
| sram | slot+0xB38 | 24 | slot tail | AF/32, 09 57 55 5F 6F, C6 FF, FF 01 (battle log?) | raw | unknown |
| sram | 455A | 4640 | region3 data | Fourth save region, 4640 bytes (system records?) | mixed binary | confirmed |
| sram | 577A | 4 | region3 checksum | 32-bit sum of region3 |  u32 little-endian | confirmed |
| sram | 577E | 3112 | work mirror | Copy of the last-saved slot (data + checksum) | raw | confirmed |
| sram | 63A6 | 4644 | work3 mirror | Copy of region3 (data + checksum), zeros here | raw | confirmed |
| sram | 75CA | 396 | sysblock | System block: options + menu/UI state (unprotected) | raw | unknown |
| sram | 7756 | 4 | sysblock checksum | Stale zeros (checksum never written) | u32 little-endian | confirmed |
| sram | 7FF0 | 16 | stamp | "2002BANDAI/STING" | ASCII | confirmed |
| ieep | 0000 | 2048 | internal eeprom | Console EEPROM, unused (22 constant factory bytes) | raw | confirmed |
| sram | 0000 | 1248 | scratch gfx | Work graphics/scratch (not a save) | raw | unknown |
| sram | 13F0 | 1064 | scratch map | Map/tile work area (not a save) | raw | unknown |
| sram | 1DD0 | 88 | scratch battle | Battle staging area (not a save) | raw | unknown |

## Saved fields (4)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM:20E0 | 1 | save_slot_flags | save_slot sets, slotflag_rebuild rebuilds, load_slot clears bits 7/3 | save_slot, slotflag_rebuild |
| SRAM:20E2 | 3108 | save_slot0..2 | checksum range = copy range; Continue verifies then displays | save_slot, slot_erase, work_commit |
| SRAM:2D06 | 4 | save_checksum0..2 | stored by checksum_store right after each save | checksum_store |
| SRAM:75CA | 396 | sysblock_live | boot reads scattered bytes (7624/7746/774E/7752); values change in menus | options/UI code (untraced) |

## Game code that changes saved values (25)

| Address | Name | Updates |
|---|---|---|
| 4000:035E | slot_erase | slot data+checksum zeroed |
| 4000:0387 | save_slot | slot data,  checksum,  flags,  work mirror |
| 4000:0417 | load_slot | RAM 0x0364 from slot; clears flag bits 7, 3 |
| 4000:045C | work_commit | slot from work mirror (or zeroes slot on bad work) |
| 4000:04CE | slot_base | DI=slot base from table |
| 4000:04DF | slot_time | AX/BL/CX=slot clock fields |
| 4000:0503 | slot_time_publish | RAM 0x028A words |
| 4000:07C0 | selected_slot_base | DI=base of menu-selected slot |
| 4000:0CC5 | slot_nibble | RAM 0xCC4C = last-saved slot |
| 4000:0CE1 | checksum32 | AX:BX = 32-bit byte sum |
| 4000:0D14 | checksum_store | checksum u32 at slot end |
| 4000:0D21 | checksum_verify | CF=1 ok; fail falls into u32_store (quirk) |
| 4000:0D33 | u32_store_quirk | ES:[DI] = BX (overwrites AX store; no callers) |
| 4000:0D3B | slotflag_rebuild | SRAM 0x20E0 low nibble from content |
| 4000:0D75 | slot_iterator | per-slot banked callback for slots 0-2 |
| 4000:0D9D | settings_sum | AX:BX = sum of 0x75CA..0x7755 |
| 4000:0DC0 | settings_store | (dead) would store settings sum |
| 4000:0DCD | settings_verify | (dead) would verify/wipe settings |
| ROM72:4370 | boot_check | DX bit flags: magic+stamp present? |
| ROM72:43B4 | sram_clear | whole 32 KiB SRAM zeroed |
| ROM72:43C2 | save_init | magic + stamp written to fresh SRAM |
| 2000:C03D | sram_unlock_guess | SRAM/bank access on (bank TBD) |
| 2000:C91B | sram_lock_guess | SRAM/bank access off (bank TBD) |
| 5000:106E | boot_verify_all | invalid slots erased,  flags rebuilt |
| 5000:139F | save_menu_confirm | save_slot(BL=selected) |
