---
id: neon-genesis-evangelion-shito-ikusei-save-map
title: "Neon Genesis Evangelion: Shito Ikusei — Save map"
sidebar_label: "Save map"
slug: /titles/neon-genesis-evangelion-shito-ikusei-save-map
---

# Neon Genesis Evangelion: Shito Ikusei: save map

Part of [Neon Genesis Evangelion: Shito Ikusei](/titles/neon-genesis-evangelion-shito-ikusei#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/neon-genesis-evangelion-shito-ikusei/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/neon-genesis-evangelion-shito-ikusei/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/neon-genesis-evangelion-shito-ikusei/neon-genesis-evangelion-shito-ikusei.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: clock_hours (field 9), 9 to 0, only with a later build (not released yet). Give it as `--value` `0`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (51 fields, 16 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 0x6000 | work area | The game keeps its running state in cartridge SRAM 0x0000-0x5FFF (the live copy of the save block is at 0x101E). This area is not loaded as a save; only the block below is | work memory | confirmed |
| cartridge SRAM | 6000 | 0x2 | save kind | Save type. 1 = normal save (automatic save after a scheduled event, and the save-and-return-to-title choice); 4 = save made at a special scene, resumed at the scene number in the next field; 5 = save written when a raising run ends and the game resets | u16le | confirmed (values); likely (meanings of 4 and 5) |
| cartridge SRAM | 6002 | 0x2 | resume scene | Scene to resume at when the save type is 4 (copied from the current scene number); 0 otherwise | u16le | likely |
| cartridge SRAM | 6004 | 0x2 | clock flags | Clock/status bits: bit0 clock running, bit1 a minute passed, bit2 an hour passed, bit3 it is 9:00, bit4 it is 21:00, bit5 alarm hour reached. Transient bits are cleared each frame, so the save normally holds 0 | bitflags16 | confirmed |
| cartridge SRAM | 6006 | 0x2 | clock speed | Clock speed: amount added to the sub-second counter each frame (default 0x38); set from a table by a menu choice | u16le | likely |
| cartridge SRAM | 6008 | 0x2 | clock subtick | Sub-second accumulator of the game clock; wraps at 75 (subtract 75, one tick) | u16le | confirmed |
| cartridge SRAM | 600a | 0x2 | clock ticks | Game-second counter: +1 per tick, i.e. elapsed game seconds since 9:00 (bit3 blinks the clock colon) | u16le | confirmed |
| cartridge SRAM | 600c | 0x2 | clock seconds | Game clock seconds 0-59 | u16le | confirmed |
| cartridge SRAM | 600e | 0x2 | clock minutes | Game clock minutes 0-59 | u16le | confirmed |
| cartridge SRAM | 6010 | 0x2 | clock hours | Game clock hours 0-23 (the raising day runs from 9:00 to 21:00) | u16le | confirmed |
| cartridge SRAM | 6012 | 0x2 | clock day | Day counter, +1 each time the clock passes midnight; also selects the day's scheduled events | u16le | confirmed |
| cartridge SRAM | 6014 | 0xc | attr words | Six parameter words (2240/2440/FFFF x4 at new game). Copied as a group into new record entries (words 1-6), into a work struct and into the creature-display struct; values look like tile/attribute words | u16le x6 | likely |
| cartridge SRAM | 6020 | 0x2 | event select | Scheduled-event/scene selector. Event dispatch clamps it to 8..30 and jumps through a handler table; two menus use it as a cursor (ranges 0-24 and 8-30); the facility routine mirrors the last evaluation result into it; evaluations read it as input | u16le | likely |
| cartridge SRAM | 6022 | 0x2 | growth stage | Growth stage index of the creature; selects per-stage tables for the periodic changes | u16le | likely |
| cartridge SRAM | 6024 | 0x2 | condition flags | Condition bits set by the simulation (bit0 when the 180-minute counter fills, bit2 timed random event, bit3, bit4 in the 10:00-20:00 window via a stage-gated roll while meter_d is empty, bit6) | bitflags16 | likely (bits), guessed (meanings) |
| cartridge SRAM | 6026 | 0x2 | selected item | Index into the 48-byte item table | u16le | likely |
| cartridge SRAM | 6028 | 0x2 | modifier flags | Modifier bits for the meters (bit0 halves meter_d decay, bit1 freezes meter C, bits4/6 freeze or boost meter A, bits5/7 for meter B) | bitflags16 | confirmed (use), guessed (in-game meaning) |
| cartridge SRAM | 602a | 0x2 | meter d | Meter 0-0xA00: decays every game minute by a per-stage amount (25/min at stage 0, halved by modifier bit0); +0x200 per action | u16le | confirmed (mechanics), guessed (in-game name) |
| cartridge SRAM | 602c | 0x2 | counter 2c | Counter 0-15: -1 each hour, +1 mod 16 per stat-gain call | u16le | likely |
| cartridge SRAM | 602e | 0x2 | random 2e | Random value 0-59 latched when condition bit2 fires | u16le | likely |
| cartridge SRAM | 6030 | 0x2 | action count | Counter raised by an action (+1) and lowered over time; while above 2 the 180-minute counter runs at double speed | u16le | likely |
| cartridge SRAM | 6032 | 0x2 | minute count 180 | Minutes counted (+1, or +2 when action_count > 2) up to 180, then sets condition bit0 and restarts | u16le | confirmed |
| cartridge SRAM | 6034 | 0x2 | minutes meter d empty | Minutes counted while meter_d is 0; reset when it is not | u16le | confirmed |
| cartridge SRAM | 6036 | 0x2 | stat 1 | Stat 0-400; gains double when growth_type is 1 | u16le | likely |
| cartridge SRAM | 6038 | 0x2 | stat 2 | Stat 0-400; gains double when growth_type is 3 | u16le | likely |
| cartridge SRAM | 603a | 0x2 | stat 3 | Stat 0-400; gains double when growth_type is 2 | u16le | likely |
| cartridge SRAM | 603c | 0x2 | meter a | Meter 0-25600 (starts 12800), changed every game minute between 9:00 and 21:00 by a rate picked by mode_a (-21/min at mode 2) | u16le | confirmed (mechanics), guessed (in-game name) |
| cartridge SRAM | 603e | 0x2 | meter b | Meter 0-25600 (starts 12800), changed every game minute by a rate picked by mode_b; equal to meter_a in all saves seen | u16le | confirmed (mechanics), guessed (in-game name) |
| cartridge SRAM | 6040 | 0x2 | meter c | Meter 0-25600 (starts 0), +42 every game minute unless frozen; raised and lowered by actions | u16le | confirmed (mechanics), guessed (in-game name) |
| cartridge SRAM | 6042 | 0x2 | mode a | Rate selector 0-2 for meter_a (default 2) | u16le | likely |
| cartridge SRAM | 6044 | 0x2 | mode b | Rate selector 0-2 for meter_b (default 2) | u16le | likely |
| cartridge SRAM | 6046 | 0x6 | hourly totals | Three running totals, each hour adding the high byte of meter_a, meter_b and meter_c; consumed by the evaluations | u16le x3 | confirmed |
| cartridge SRAM | 604c | 0x2 | eval kind | Which evaluation produced the result: 1 fixed, 2 from hourly totals of meters A+B, 3 from the event selector, 4 two-dimensional classification of hourly totals against ROM tables, 5 keep previous | u16le | likely |
| cartridge SRAM | 604e | 0x2 | eval result | Evaluation outcome: small ids (kinds 1-3: 1-7; kind 4: ROM table scene/event ids 8-30); compared against the event selector by the facility routine | u16le | likely |
| cartridge SRAM | 6050 | 0x8 | flags 50 | Bit flags (8 bytes) set/cleared/tested by the flag helpers | bitflags | likely |
| cartridge SRAM | 6058 | 0x38 | entry states | 56 one-byte entry states (0 untouched, 1 set by event scripts, 2, or 0xFF cleared) | u8 x56 | likely |
| cartridge SRAM | 6090 | 0x30 | item table | 48-byte table indexed by the selected item; first byte 0x84 at new game, top bit set on use | u8 x48 | likely |
| cartridge SRAM | 60c0 | 0xc | entry rolls | 12 per-entry rolled values (0 = unrolled; rolled once from the RNG against a ROM table, then kept) | u8 x12 | likely |
| cartridge SRAM | 60cc | 0x2 | event flags cc | Start of a bit-flag area used by the flag helper (byte-indexed from here) | bitflags | likely |
| cartridge SRAM | 60ce | 0x2 | growth type | Selects which of the three stats gains double (1, 2 or 3); 3 at new game | u16le | likely |
| cartridge SRAM | 60d0 | 0x4 | script select | Script-selected entry (id + sub-index): set from the event-script stream, tested by a branch opcode (a mismatch hangs); reset to (0xFF, 0) | u16le x2 | likely |
| cartridge SRAM | 60d4 | 0x4 | seen flags | Bit flags tested and set by the scheduled-event code | bitflags | likely |
| cartridge SRAM | 60d8 | 0x2 | script counter | Event-script counter: compared, set from the script stream, and incremented after a scene call by script opcodes | u16le | likely |
| cartridge SRAM | 60da | 0x2 | ending counter | Counter +1 per new scheduled event; at 23 the raising run ends and the game resets with a type-5 save | u16le | likely |
| cartridge SRAM | 60dc | 0x2 | run count | Raising runs started: +1 at New Game, adjusted around the type-5 reset save | u16le | likely |
| cartridge SRAM | 60de | 0x380 | records | 32 record slots of 14 words (28 bytes). Word 0 is the entry id (0 = free slot): the loader builds pointer tables over non-empty slots and insertion scans for the first free slot. New entries are staged as: id, the 6 attr words, stat levels (stat/50, 0-8), min-of-stats level, more stat-derived values | 28-byte records x32 | likely (structure), guessed (payload semantics) |
| cartridge SRAM | 645e | 0x2 | save counter | Snapshot of the per-frame system counter taken at save time; grows with every save (re-saving identical state bumps only this and the check byte) | u16le | confirmed |
| cartridge SRAM | 6460 | 0x1 | check | Check byte = XOR of bytes 0x000-0x45F, then XOR 0x04 | u8 | confirmed |
| cartridge SRAM | 6461 | 927 | unused a | Unused, always 0 | - | confirmed |
| cartridge SRAM | 6800 | 0x461 | backup copy | Second copy of the whole block 0x6000-0x6460, written right after the first; loaded only if the first copy fails its check byte | same as 0x6000 | confirmed |
| cartridge SRAM | 6c61 | 0x139f | unused b | Unused, always 0 | - | confirmed |

## Saved fields (230)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10014 | 1 | sram_0014 | - | 1 |
| SRAM window 0x10114 | 1 | sram_0114 | - | 1 |
| SRAM window 0x10214 | 1 | sram_0214 | - | 1 |
| SRAM window 0x10314 | 1 | sram_0314 | - | 1 |
| SRAM window 0x10414 | 1 | sram_0414 | - | 1 |
| SRAM window 0x10514 | 1 | sram_0514 | - | 1 |
| SRAM window 0x10614 | 1 | sram_0614 | - | 1 |
| SRAM window 0x10714 | 1 | sram_0714 | - | 1 |
| SRAM window 0x10814 | 1 | sram_0814 | - | 1 |
| SRAM window 0x10900-10914 | 21 | sram_0900 | - | 16 |
| SRAM window 0x10a00-10a17 | 24 | sram_0a00 | - | 18 |
| SRAM window 0x10a20-10a2f | 16 | sram_0a20 | - | 42 |
| SRAM window 0x10a34-10a43 | 16 | sram_0a34 | - | 30 |
| SRAM window 0x10b00-10b17 | 24 | sram_0b00 | - | 35 |
| SRAM window 0x10b20-10b61 | 66 | sram_0b20 | - | 136 |
| SRAM window 0x10c00-10c61 | 98 | sram_0c00 | - | 150 |
| SRAM window 0x10c66-10c85 | 32 | sram_0c66 | - | 39 |
| SRAM window 0x10d00-10d61 | 98 | sram_0d00 | - | 175 |
| SRAM window 0x10d66-10d85 | 32 | sram_0d66 | - | 35 |
| SRAM window 0x10e00 | 1 | sram_0e00 | - | 3 |
| SRAM window 0x10e01 | 1 | sram_0e01 | - | 6 |
| SRAM window 0x10e02 | 1 | sram_0e02 | - | 4 |
| SRAM window 0x10e03 | 1 | sram_0e03 | - | 4 |
| SRAM window 0x10e04 | 1 | sram_0e04 | - | 5 |
| SRAM window 0x10e05 | 1 | sram_0e05 | - | 6 |
| SRAM window 0x10e06-10e07 | 2 | sram_0e06 | - | 2 |
| SRAM window 0x10e08 | 1 | sram_0e08 | - | 3 |
| SRAM window 0x10e09 | 1 | sram_0e09 | - | 2 |
| SRAM window 0x10e0a | 1 | sram_0e0a | - | 5 |
| SRAM window 0x10e0b | 1 | sram_0e0b | - | 2 |
| SRAM window 0x10e0c | 1 | sram_0e0c | - | 1 |
| SRAM window 0x10e0d | 1 | sram_0e0d | - | 3 |
| SRAM window 0x10e0e | 1 | sram_0e0e | - | 5 |
| SRAM window 0x10e0f-10e10 | 2 | sram_0e0f | - | 6 |
| SRAM window 0x10e11-10e12 | 2 | sram_0e11 | - | 7 |
| SRAM window 0x10e13-10e14 | 2 | sram_0e13 | - | 9 |
| SRAM window 0x10e15-10e16 | 2 | sram_0e15 | - | 12 |
| SRAM window 0x10e17 | 1 | sram_0e17 | - | 10 |
| SRAM window 0x10e18 | 1 | sram_0e18 | - | 1 |
| SRAM window 0x10e19 | 1 | sram_0e19 | - | 3 |
| SRAM window 0x10e1a-10e1c | 3 | sram_0e1a | - | 2 |
| SRAM window 0x10e1d-10e1e | 2 | sram_0e1d | - | 4 |
| SRAM window 0x10e1f | 1 | sram_0e1f | - | 1 |
| SRAM window 0x10e20-10e21 | 2 | sram_0e20 | - | 5 |
| SRAM window 0x10e22 | 1 | sram_0e22 | - | 4 |
| SRAM window 0x10e23 | 1 | sram_0e23 | - | 7 |
| SRAM window 0x10e24 | 1 | sram_0e24 | - | 3 |
| SRAM window 0x10e25 | 1 | sram_0e25 | - | 3 |
| SRAM window 0x10e26 | 1 | sram_0e26 | - | 1 |
| SRAM window 0x10e27 | 1 | sram_0e27 | - | 3 |
| SRAM window 0x10e28 | 1 | sram_0e28 | - | 3 |
| SRAM window 0x10e29 | 1 | sram_0e29 | - | 3 |
| SRAM window 0x10e2a | 1 | sram_0e2a | - | 2 |
| SRAM window 0x10e2b-10e2e | 4 | sram_0e2b | - | 5 |
| SRAM window 0x10e2f | 1 | sram_0e2f | - | 3 |
| SRAM window 0x10e30-10e31 | 2 | sram_0e30 | - | 15 |
| SRAM window 0x10e32-10e33 | 2 | sram_0e32 | - | 4 |
| SRAM window 0x10e34-10e41 | 14 | sram_0e34 | - | 33 |
| SRAM window 0x10e42 | 1 | sram_0e42 | - | 2 |
| SRAM window 0x10e43 | 1 | sram_0e43 | - | 3 |
| SRAM window 0x10e44-10e46 | 3 | sram_0e44 | - | 5 |
| SRAM window 0x10e47-10e48 | 2 | sram_0e47 | - | 5 |
| SRAM window 0x10e49-10e61 | 25 | sram_0e49 | - | 45 |
| SRAM window 0x10e66-10e85 | 32 | sram_0e66 | - | 38 |
| SRAM window 0x10f00-10f3b | 60 | sram_0f00 | - | 113 |
| SRAM window 0x11000-11001 | 2 | sram_1000 | - | 3 |
| SRAM window 0x11002-11003 | 2 | sram_1002 | - | 3 |
| SRAM window 0x11004-11005 | 2 | sram_1004 | - | 4 |
| SRAM window 0x11006-11011 | 12 | sram_1006 | - | 10 |
| SRAM window 0x11012-11013 | 2 | sram_1012 | - | 3 |
| SRAM window 0x11014-11015 | 2 | sram_1014 | - | 3 |
| SRAM window 0x11016-11017 | 2 | sram_1016 | - | 4 |
| SRAM window 0x11018-1101d | 6 | sram_1018 | - | 3 |
| SRAM window 0x1147f-11480 | 2 | sram_147f | - | 3 |
| SRAM window 0x11481-11488 | 8 | sram_1481 | - | 6 |
| SRAM window 0x11489-1148a | 2 | sram_1489 | - | 1 |
| SRAM window 0x1148b-1148c | 2 | sram_148b | - | 9 |
| SRAM window 0x1148d-1148e | 2 | sram_148d | - | 8 |
| SRAM window 0x1148f-11490 | 2 | sram_148f | - | 9 |
| SRAM window 0x11491-11492 | 2 | sram_1491 | - | 12 |
| SRAM window 0x11493-11494 | 2 | sram_1493 | - | 2 |
| SRAM window 0x11495-11496 | 2 | sram_1495 | - | 0 |
| SRAM window 0x11497-1149e | 8 | sram_1497 | - | 11 |
| SRAM window 0x1149f-114a0 | 2 | sram_149f | - | 7 |
| SRAM window 0x114a1-114a2 | 2 | sram_14a1 | - | 7 |
| SRAM window 0x114a7-114a8 | 2 | sram_14a7 | - | 12 |
| SRAM window 0x114a9-114aa | 2 | sram_14a9 | - | 2 |
| SRAM window 0x114ab-114ac | 2 | sram_14ab | - | 3 |
| SRAM window 0x114ad-114ae | 2 | sram_14ad | - | 3 |
| SRAM window 0x114af-114b0 | 2 | sram_14af | - | 1 |
| SRAM window 0x114b1-114b2 | 2 | sram_14b1 | - | 1 |
| SRAM window 0x114b3-114b4 | 2 | sram_14b3 | - | 1 |
| SRAM window 0x114b5-114b6 | 2 | sram_14b5 | - | 1 |
| SRAM window 0x114b7-114b8 | 2 | sram_14b7 | - | 1 |
| SRAM window 0x114b9-114ba | 2 | sram_14b9 | - | 1 |
| SRAM window 0x114bb-114bc | 2 | sram_14bb | - | 3 |
| SRAM window 0x114bd-114be | 2 | sram_14bd | - | 3 |
| SRAM window 0x114bf-114c0 | 2 | sram_14bf | - | 1 |
| SRAM window 0x114c1-114c2 | 2 | sram_14c1 | - | 7 |
| SRAM window 0x114c3-114c4 | 2 | sram_14c3 | - | 2 |
| SRAM window 0x114c5-114c6 | 2 | sram_14c5 | - | 2 |
| SRAM window 0x114c7-114c8 | 2 | sram_14c7 | - | 2 |
| SRAM window 0x114d1-114d2 | 2 | sram_14d1 | - | 2 |
| SRAM window 0x114d3-114d4 | 2 | sram_14d3 | - | 2 |
| SRAM window 0x114d5-114d6 | 2 | sram_14d5 | - | 6 |
| SRAM window 0x114d7-114d8 | 2 | sram_14d7 | - | 8 |
| SRAM window 0x114d9-114da | 2 | sram_14d9 | - | 3 |
| SRAM window 0x114db-114dc | 2 | sram_14db | - | 3 |
| SRAM window 0x114dd-114de | 2 | sram_14dd | - | 2 |
| SRAM window 0x114df-114e0 | 2 | sram_14df | - | 2 |
| SRAM window 0x114e1-114e2 | 2 | sram_14e1 | - | 2 |
| SRAM window 0x114e3-114e4 | 2 | sram_14e3 | - | 2 |
| SRAM window 0x114e5-114e6 | 2 | sram_14e5 | - | 7 |
| SRAM window 0x114e7-114e8 | 2 | sram_14e7 | - | 7 |
| SRAM window 0x114e9-114ea | 2 | sram_14e9 | - | 3 |
| SRAM window 0x114eb-114ec | 2 | sram_14eb | - | 3 |
| SRAM window 0x114ed-114ee | 2 | sram_14ed | - | 3 |
| SRAM window 0x114ef-114f0 | 2 | sram_14ef | - | 3 |
| SRAM window 0x114f1-114f2 | 2 | sram_14f1 | - | 2 |
| SRAM window 0x114f3-114f4 | 2 | sram_14f3 | - | 2 |
| SRAM window 0x114f5-114f6 | 2 | sram_14f5 | - | 1 |
| SRAM window 0x114f7-114f8 | 2 | sram_14f7 | - | 1 |
| SRAM window 0x114f9-114fa | 2 | sram_14f9 | - | 1 |
| SRAM window 0x114fb-114fc | 2 | sram_14fb | - | 1 |
| SRAM window 0x11637-11638 | 2 | sram_1637 | - | 2 |
| SRAM window 0x11639 | 1 | sram_1639 | - | 2 |
| SRAM window 0x1163a | 1 | sram_163a | - | 1 |
| SRAM window 0x1163b-1163c | 2 | sram_163b | - | 2 |
| SRAM window 0x1163d-1163e | 2 | sram_163d | - | 1 |
| SRAM window 0x1163f-11640 | 2 | sram_163f | - | 2 |
| SRAM window 0x11641-11642 | 2 | sram_1641 | - | 1 |
| SRAM window 0x11643-11644 | 2 | sram_1643 | - | 2 |
| SRAM window 0x11645-11646 | 2 | sram_1645 | - | 1 |
| SRAM window 0x11647-11648 | 2 | sram_1647 | - | 2 |
| SRAM window 0x11649-1164a | 2 | sram_1649 | - | 1 |
| SRAM window 0x1164b-1164c | 2 | sram_164b | - | 2 |
| SRAM window 0x1164d-1164e | 2 | sram_164d | - | 1 |
| SRAM window 0x1164f-11650 | 2 | sram_164f | - | 2 |
| SRAM window 0x11651-11652 | 2 | sram_1651 | - | 1 |
| SRAM window 0x11653-11654 | 2 | sram_1653 | - | 2 |
| SRAM window 0x11655-11656 | 2 | sram_1655 | - | 1 |
| SRAM window 0x11657-11658 | 2 | sram_1657 | - | 2 |
| SRAM window 0x11659-1165a | 2 | sram_1659 | - | 1 |
| SRAM window 0x1165b-1165c | 2 | sram_165b | - | 2 |
| SRAM window 0x1165d-1165e | 2 | sram_165d | - | 1 |
| SRAM window 0x1165f-11660 | 2 | sram_165f | - | 1 |
| SRAM window 0x11695-11696 | 2 | sram_1695 | - | 29 |
| SRAM window 0x11697-11698 | 2 | sram_1697 | - | 29 |
| SRAM window 0x11699-1169a | 2 | sram_1699 | - | 2 |
| SRAM window 0x1169b-1169c | 2 | sram_169b | - | 2 |
| SRAM window 0x1169d-1169e | 2 | sram_169d | - | 2 |
| SRAM window 0x1169f-116a0 | 2 | sram_169f | - | 2 |
| SRAM window 0x116a1-116a2 | 2 | sram_16a1 | - | 2 |
| SRAM window 0x116a3-116a4 | 2 | sram_16a3 | - | 13 |
| SRAM window 0x116a5-116a6 | 2 | sram_16a5 | - | 4 |
| SRAM window 0x116a7-116ac | 6 | sram_16a7 | - | 3 |
| SRAM window 0x116ad-116ae | 2 | sram_16ad | - | 2 |
| SRAM window 0x116af-116b0 | 2 | sram_16af | - | 4 |
| SRAM window 0x116b1-116b8 | 8 | sram_16b1 | - | 4 |
| SRAM window 0x116b9-116ba | 2 | sram_16b9 | - | 2 |
| SRAM window 0x116bb-116bc | 2 | sram_16bb | - | 3 |
| SRAM window 0x116bd-116be | 2 | sram_16bd | - | 2 |
| SRAM window 0x116bf-116c0 | 2 | sram_16bf | - | 2 |
| SRAM window 0x116c1-116c2 | 2 | sram_16c1 | - | 4 |
| SRAM window 0x116c3-116c4 | 2 | sram_16c3 | - | 4 |
| SRAM window 0x116c5-116c6 | 2 | sram_16c5 | - | 1 |
| SRAM window 0x116cb-116d0 | 6 | sram_16cb | - | 3 |
| SRAM window 0x116d5-116da | 6 | sram_16d5 | - | 3 |
| SRAM window 0x116df-116e4 | 6 | sram_16df | - | 3 |
| SRAM window 0x116e9-116ee | 6 | sram_16e9 | - | 3 |
| SRAM window 0x116f3-116f8 | 6 | sram_16f3 | - | 3 |
| SRAM window 0x116fd-11702 | 6 | sram_16fd | - | 4 |
| SRAM window 0x11707-1170a | 4 | sram_1707 | - | 4 |
| SRAM window 0x1175b-1175c | 2 | sram_175b | - | 3 |
| SRAM window 0x1175d-1175e | 2 | sram_175d | - | 2 |
| SRAM window 0x1175f-11760 | 2 | sram_175f | - | 1 |
| SRAM window 0x11761-11762 | 2 | sram_1761 | - | 1 |
| SRAM window 0x11763-118b0 | 334 | sram_1763 | - | 1 |
| SRAM window 0x118b1-118b2 | 2 | sram_18b1 | - | 1 |
| SRAM window 0x118b3-11930 | 126 | sram_18b3 | - | 1 |
| SRAM window 0x11931-11932 | 2 | sram_1931 | - | 2 |
| SRAM window 0x11933-11934 | 2 | sram_1933 | - | 2 |
| SRAM window 0x11935-11936 | 2 | sram_1935 | - | 1 |
| SRAM window 0x16000-16001 | 2 | save_kind | code 4000:2900/28f1/2909 store 1/4/5 before the shared copy; diff: 1 in all 11 natural saves | 4000:2934 |
| SRAM window 0x16002-16003 | 2 | resume_scene | code 4000:28f7 (copy of the live scene id); diff: 0 in all saves | 4000:2934 |
| SRAM window 0x16004-16005 | 2 | clock_flags | code 4000:33cf-344a, 4000:3916-396e; diff: 0 in all saves | 4000:2934 |
| SRAM window 0x16006-16007 | 2 | clock_speed | code 4000:2951 (default), 4000:da7d (from table by menu index), 4000:33db (use); diff: 0x38 in all saves | 4000:2934 |
| SRAM window 0x16008-16009 | 2 | clock_subtick | code 4000:33d8-33e7; diff: varies across saves | 4000:2934 |
| SRAM window 0x1600a-1600b | 2 | clock_ticks | code 4000:33ec, 4000:3468; diff: save-to-save deltas equal elapsed game seconds exactly (e.g. +2443 over 40 min 43 s) | 4000:2934 |
| SRAM window 0x1600c-1600d | 2 | clock_seconds | code 4000:33f0-33fc; diff | 4000:2934 |
| SRAM window 0x1600e-1600f | 2 | clock_minutes | code 4000:3407-3413, display 4000:3453; diff matches the on-screen clock (44 at 09:44, 51 at 09:51, 10/11/13 at 10:xx) | 4000:2934 |
| SRAM window 0x16010-16011 | 2 | clock_hours | code 4000:341e-342a, display 4000:345c, range check 4000:38f7; diff: 9 then 10, matching the screen | 4000:2934 |
| SRAM window 0x16012-16013 | 2 | clock_day | code 4000:3430 (increment), 4000:3972 (event table index); diff: 1 in all saves | 4000:2934 |
| SRAM window 0x16014-1601f | 12 | attr_words | code 4000:296c-2985 (init), 4000:ecb4 (record staging), 4000:f002 (work struct), 4000:be3d (display struct); diff: constant | 4000:2934 |
| SRAM window 0x16020-16021 | 2 | event_select | code 4000:ee04 (dispatch), 4000:caed/cece (menu cursors), 4000:47c4/484f (mirror), 4000:3a33/3a7e (eval input); diff: 0 in all saves | 4000:2934 |
| SRAM window 0x16022-16023 | 2 | growth_stage | code reads at 4000:35f0/36a1/36db/37b3/3b5a/47f0 used as table index; diff: 0 in all saves | 4000:2934 |
| SRAM window 0x16024-16025 | 2 | condition_flags | code 4000:3723 3771 359d 36cf 3871 4297; diff: 0 in all saves | 4000:2934 |
| SRAM window 0x16026-16027 | 2 | selected_item | code 4000:4748 then item_table(si) at 4000:4781/478b; diff: 0 | 4000:2934 |
| SRAM window 0x16028-16029 | 2 | modifier_flags | code 4000:34a5-3514, 4000:36e6; written 4000:3332 33c6; diff: 0 | 4000:2934 |
| SRAM window 0x1602a-1602b | 2 | meter_d | code 4000:36d5-3705 (decay), 4000:384c (+0x200); diff: a new save verifies +0x200 and -25/min exactly over 2 minutes | 4000:2934 |
| SRAM window 0x1602c-1602d | 2 | counter_2c | code 4000:373f 4000:38f3 4000:387f-tail; diff: 0 | 4000:2934 |
| SRAM window 0x1602e-1602f | 2 | random_2e | code 4000:378f 4000:387b; diff: 0 | 4000:2934 |
| SRAM window 0x16030-16031 | 2 | action_count | code 4000:384f 4000:3812 4000:3710; diff: 0,1,2,3,4 across saves | 4000:2934 |
| SRAM window 0x16032-16033 | 2 | minute_count_180 | code 4000:3719-372b; diff: tracks the clock (40/41/44/51/70/71/75); a new save verifies the +2 rate | 4000:2934 |
| SRAM window 0x16034-16035 | 2 | minutes_meter_d_empty | code 4000:368b-368f, 4000:36d5; diff: exact (3 at 09:44, 10 at 09:51, 29/30 at 10:10/10:11 after meter_d hit 0 at 09:41) | 4000:2934 |
| SRAM window 0x16036-16037 | 2 | stat_1 | code 4000:387f-38a3; diff: 0 | 4000:2934 |
| SRAM window 0x16038-16039 | 2 | stat_2 | code 4000:38a6-38c6; diff: 0 | 4000:2934 |
| SRAM window 0x1603a-1603b | 2 | stat_3 | code 4000:38c9-38e9; diff: 0 | 4000:2934 |
| SRAM window 0x1603c-1603d | 2 | meter_a | code 4000:34c6-34ff; diff: 0x3200 decaying to 0x2c03 at -21/min | 4000:2934 |
| SRAM window 0x1603e-1603f | 2 | meter_b | code 4000:3502-353d; diff: same values as meter_a | 4000:2934 |
| SRAM window 0x16040-16041 | 2 | meter_c | code 4000:34a2-34c3, 3816, 3854; diff: +42/min verified exactly over 1/2/3/7/19-minute spans | 4000:2934 |
| SRAM window 0x16042-16043 | 2 | mode_a | code 4000:29c7, 4000:34c6; diff: 2 | 4000:2934 |
| SRAM window 0x16044-16045 | 2 | mode_b | code 4000:29cc, 4000:3502; diff: 2 | 4000:2934 |
| SRAM window 0x16046-1604b | 6 | hourly_totals | code 4000:3549-355e; diff: 0 until the 10:10 save, then 0x2d/0x2d/0x09 (the meters' high bytes) | 4000:2934 |
| SRAM window 0x1604c-1604d | 2 | eval_kind | code 4000:39b8/39c5/3a33/3a54/3b2c; diff: 0 (no evaluation reached in these saves) | 4000:2934 |
| SRAM window 0x1604e-1604f | 2 | eval_result | code 4000:39b8-3ae0 (compute), 4000:4795/482a (compare, gated to 25-30); diff: 0 | 4000:2934 |
| SRAM window 0x16050-16057 | 8 | flags_50 | code 4000:7cc1 7cd5 7d10; diff: 0 | 4000:2934 |
| SRAM window 0x16058-1608f | 56 | entry_states | code 4000:3301-3342, 7f98-8020; diff: 0 | 4000:2934 |
| SRAM window 0x16090-160bf | 48 | item_table | code 4000:2a4c, 4000:4781-478b, 7da5-7e3f; diff: byte0 0x84, rest 0 | 4000:2934 |
| SRAM window 0x160c0-160cb | 12 | entry_rolls | code 4000:3329, 33bd, 8012 (init), 4000:8fc6/9002 (roll-once use); diff: 0 | 4000:2934 |
| SRAM window 0x160cc-160cd | 2 | event_flags_cc | code 4000:7c37 7c4e 7c65, 331e/3358; diff: 0 | 4000:2934 |
| SRAM window 0x160ce-160cf | 2 | growth_type | code 4000:2a61, 4000:387f, 7d2d/7d4a; diff: 3 | 4000:2934 |
| SRAM window 0x160d0-160d3 | 4 | script_select | code 4000:7fce/7fdc (set), 4000:7f86-7fad (test), 4000:3310/3316/7ffb/8025 (reset); diff: 0xFF, 0 | 4000:2934 |
| SRAM window 0x160d4-160d7 | 4 | seen_flags | code 4000:ee31/ee5c, 80e1; diff: 0 | 4000:2934 |
| SRAM window 0x160d8-160d9 | 2 | script_counter | code 4000:80fc (compare), 4000:8277 (set), 4000:f4fe (+1); diff: 0 | 4000:2934 |
| SRAM window 0x160da-160db | 2 | ending_counter | code 4000:ee37-ee60, 8117, 8285 (script-settable); diff: 0 | 4000:2934 |
| SRAM window 0x160dc-160dd | 2 | run_count | code 4000:2d93 2dae 2c26; diff: 1 | 4000:2934 |
| SRAM window 0x160de-1645d | 896 | records | code 4000:2871-288a (scan), 4000:e7cb (pointer tables), 4000:edb7/edf2 (insert from staging buffer SRAM 15df), 4000:eca0 (stage from stats/attrs); diff: all zero in every save | 4000:2934 |
| SRAM window 0x1645e-1645f | 2 | save_counter | code 4000:2918-291c; source +1 each frame at 4000:0276; diff: strictly rising across saves | 4000:2934 |
| SRAM window 0x16460 | 1 | check | code 4000:2a8c, compared at 4000:2855/2861 and 4000:28ca/28d6; recomputed and proven on all 97 valid save images (11 distinct blocks) | 4000:2934 |

## Game code that changes saved values (183)

| Address | Name | Updates |
|---|---|---|
| - | writes_57_vars_sram_0a00_etc *(guessed)* | -, sram_0a00, sram_0a20, sram_0a34, sram_0b00, sram_0b20, sram_0c00, sram_0c66, sram_0d00, sram_0d66, sram_0e34, sram_0e47, sram_0e49, sram_0e66, sram_0f00, sram_101e, sram_1022, sram_1032, sram_1034, sram_1036, sram_103 |
| 4000:0880 | writes_19_vars_sram_0900_etc *(guessed)* | sram_0900, sram_0a00, sram_0b00, sram_0c00, sram_0d00, sram_0e00, sram_0e01, sram_0e02, sram_0e03, sram_0e04, sram_0e05, sram_0f00, sram_1000, sram_1002, sram_1004, sram_1006, sram_1012, sram_1014, sram_1016 |
| 4000:08db | writes_14_vars_sram_0b00_etc *(guessed)* | sram_0b00, sram_0c00, sram_0e02, sram_0e03, sram_0e04, sram_0e05, sram_0f00, sram_1000, sram_1002, sram_1004, sram_1006, sram_1012, sram_1014, sram_1016 |
| 4000:0906 | writes_19_vars_sram_0900_etc *(guessed)* | sram_0900, sram_0a00, sram_0b00, sram_0c00, sram_0d00, sram_0e06, sram_0e08, sram_0e09, sram_0e0a, sram_0e0b, sram_0f00, sram_1000, sram_1002, sram_1004, sram_1006, sram_1012, sram_1014, sram_1016, sram_1018 |
| 4000:0915 | writes_16_vars_sram_0014_etc *(guessed)* | sram_0014, sram_0114, sram_0214, sram_0314, sram_0414, sram_0514, sram_0614, sram_0714, sram_0814, sram_0900, sram_0a00, sram_0b00, sram_0c00, sram_0d00, sram_0e13, sram_0f00 |
| 4000:0970 | writes_12_vars_sram_0900_etc *(guessed)* | sram_0900, sram_0a00, sram_0b00, sram_0c00, sram_0d00, sram_0e0c, sram_0e0d, sram_0e0e, sram_0e0f, sram_0e11, sram_0e13, sram_0f00 |
| 4000:0a42 | writes_8_vars_sram_0900_etc *(guessed)* | sram_0900, sram_0a00, sram_0b00, sram_0c00, sram_0d00, sram_0e11, sram_0e13, sram_0f00 |
| 4000:0a8a | writes_8_vars_sram_0900_etc *(guessed)* | sram_0900, sram_0a00, sram_0b00, sram_0c00, sram_0d00, sram_0e11, sram_0e13, sram_0f00 |
| 4000:0ad8 | writes_8_vars_sram_0900_etc *(guessed)* | sram_0900, sram_0a00, sram_0b00, sram_0c00, sram_0d00, sram_0e0e, sram_0e0f, sram_0f00 |
| 4000:0ae4 | writes_7_vars_sram_0a00_etc *(guessed)* | sram_0a00, sram_0b00, sram_0c00, sram_0d00, sram_0e15, sram_0e17, sram_0f00 |
| 4000:0aed | writes_6_vars_sram_0900_etc *(guessed)* | sram_0900, sram_0a00, sram_0b00, sram_0c00, sram_0d00, sram_0f00 |
| 4000:0b08 | write_sram_0c00_etc *(guessed)* | sram_0c00, sram_0d00 |
| 4000:0c40 | writes_10_vars_sram_0a20_etc *(guessed)* | sram_0a20, sram_0b20, sram_0c00, sram_0d00, sram_0e20, sram_0e22, sram_0e23, sram_0f00, sram_1931, sram_1933 |
| 4000:0c7c | writes_13_vars_sram_0a20_etc *(guessed)* | sram_0a20, sram_0b20, sram_0c00, sram_0d00, sram_0e20, sram_0e22, sram_0e23, sram_0e24, sram_0e25, sram_0f00, sram_1931, sram_1933, sram_1935 |
| 4000:0e7f | writes_8_vars_sram_0a20_etc *(guessed)* | sram_0a20, sram_0b20, sram_0c00, sram_0d00, sram_0e24, sram_0e25, sram_0e30, sram_0f00 |
| 4000:1217 | write_sram_1761_etc *(guessed)* | sram_1761, sram_1763 |
| 4000:1254 | write_sram_18b1_etc *(guessed)* | sram_18b1, sram_18b3 |
| 4000:159b | write_sram_0d00 *(guessed)* | sram_0d00 |
| 4000:15b9 | write_sram_0f00 *(guessed)* | sram_0f00 |
| 4000:18d0 | writes_22_vars_sram_0a20_etc *(guessed)* | -, sram_0a20, sram_0a34, sram_0b20, sram_0c00, sram_0d00, sram_0e26, sram_0e27, sram_0e28, sram_0e29, sram_0e2a, sram_0e2b, sram_0e2f, sram_0e30, sram_0e32, sram_0e34, sram_0e42, sram_0e43, sram_0e44, sram_0e47, sram_0e4 |
| 4000:1953 | write_sram_0e28_etc *(guessed)* | sram_0e28, sram_0e29 |
| 4000:1967 | writes_10_vars_sram_0a20_etc *(guessed)* | sram_0a20, sram_0a34, sram_0b20, sram_0c00, sram_0d00, sram_0e2b, sram_0e30, sram_0e32, sram_0e34, sram_0f00 |
| 4000:19a9 | writes_8_vars_sram_0a34_etc *(guessed)* | sram_0a34, sram_0b20, sram_0c00, sram_0d00, sram_0e30, sram_0e34, sram_0e44, sram_0e49 |
| 4000:19c8 | writes_8_vars_sram_0a34_etc *(guessed)* | -, sram_0a34, sram_0b20, sram_0c00, sram_0d00, sram_0e34, sram_0e49, sram_0f00 |
| 4000:1b87 | writes_6_vars_sram_0a34_etc *(guessed)* | sram_0a34, sram_0b20, sram_0c00, sram_0d00, sram_0e30, sram_0e34 |
| 4000:1bac | writes_6_vars_sram_0a34_etc *(guessed)* | sram_0a34, sram_0b20, sram_0c00, sram_0d00, sram_0e30, sram_0e34 |
| 4000:1bcd | write_sram_0c00_etc *(guessed)* | sram_0c00, sram_0d00, sram_0e30, sram_0e34, sram_0e44 |
| 4000:1e80 | writes_32_vars_sram_14a9_etc *(guessed)* | sram_14a9, sram_14ab, sram_14ad, sram_14bb, sram_14bd, sram_14bf, sram_14c1, sram_14c3, sram_14c5, sram_14c7, sram_14d1, sram_14d3, sram_14d5, sram_14d7, sram_14d9, sram_14db, sram_14dd, sram_14df, sram_14e1, sram_14e3,  |
| 4000:1ee3 | writes_20_vars_sram_14c1_etc *(guessed)* | sram_14c1, sram_14c3, sram_14c5, sram_14c7, sram_14d1, sram_14d3, sram_14d5, sram_14d7, sram_14d9, sram_14db, sram_14dd, sram_14df, sram_14e1, sram_14e3, sram_14e5, sram_14e7, sram_14e9, sram_14eb, sram_14ed, sram_14ef |
| 4000:2118 | writes_8_vars_sram_14d5_etc *(guessed)* | sram_14d5, sram_14d7, sram_14d9, sram_14db, sram_14e5, sram_14e7, sram_14e9, sram_14eb |
| 4000:21f1 | writes_6_vars_sram_14d5_etc *(guessed)* | sram_14d5, sram_14d7, sram_14e5, sram_14e7, sram_14f1, sram_14f3 |
| 4000:22a1 | writes_11_vars_sram_16bb_etc *(guessed)* | sram_16bb, sram_16c1, sram_16c3, sram_16c5, sram_16cb, sram_16d5, sram_16df, sram_16e9, sram_16f3, sram_16fd, sram_1707 |
| 4000:230a | load_sram_14ab_etc_from_rom *(guessed)* | sram_14ab, sram_14ad, sram_14bb, sram_14bd |
| 4000:2333 | writes_13_vars_sram_14ab_etc *(guessed)* | sram_14ab, sram_14ad, sram_14af, sram_14b1, sram_14b3, sram_14b5, sram_14b7, sram_14b9, sram_14bb, sram_14bd, sram_169d, sram_169f, sram_16a1 |
| 4000:2840 | set_sram_149f_etc_const *(guessed)* | sram_149f, sram_14a1 |
| 4000:284f | set_sram_147f_const *(guessed)* | sram_147f |
| 4000:2891 | set_sram_149f_etc_const *(guessed)* | sram_149f, sram_14a1 |
| 4000:28ac | set_sram_149f_etc_const *(guessed)* | sram_149f, sram_14a1 |
| 4000:28b8 | set_sram_149f_etc_const *(guessed)* | sram_149f, sram_14a1 |
| 4000:28c4 | writes_64_vars_sram_101e_etc *(guessed)* | sram_101e, sram_1020, sram_1022, sram_1024, sram_1026, sram_1028, sram_102a, sram_102c, sram_102e, sram_1030, sram_1032, sram_1034, sram_1036, sram_1038, sram_103a, sram_103c, sram_103e, sram_1040, sram_1042, sram_1044,  |
| 4000:28f1 | update_sram_101e_etc *(guessed)* | sram_101e, sram_1020 |
| 4000:2909 | writes_70_vars_sram_101e_etc *(guessed)* | sram_101e, sram_147c, sram_147e, sram_6000, sram_6001, sram_6004, sram_6006, sram_6008, sram_600a, sram_600c, sram_600e, sram_6010, sram_6012, sram_6014, sram_6016, sram_6018, sram_601a, sram_601c, sram_601e, sram_6020,  |
| 4000:294c | writes_94_vars_sram_1022_etc *(guessed)* | -, sram_1022, sram_1024, sram_1026, sram_1028, sram_102a, sram_102c, sram_102e, sram_1030, sram_1032, sram_1034, sram_1036, sram_1038, sram_103a, sram_103c, sram_103e, sram_1040, sram_1042, sram_1044, sram_1046, sram_104 |
| 4000:29e5 | writes_28_vars_sram_106e_etc *(guessed)* | sram_106e, sram_106f, sram_1076, sram_1077, sram_1085, sram_1086, sram_1087, sram_1088, sram_1089, sram_1092, sram_1093, sram_1094, sram_1095, sram_1096, sram_10de, sram_10df, sram_10ea, sram_10ec, sram_10ee, sram_10f0,  |
| 4000:2b72 | add_to_sram_10fa_etc *(guessed)* | sram_10fa, sram_14a7, sram_1695, sram_1697 |
| 4000:2c37 | add_to_sram_14d5_etc *(guessed)* | sram_14d5, sram_14d7 |
| 4000:2dae | add_to_sram_10fa_etc *(guessed)* | sram_10fa, sram_14a7, sram_1695, sram_1697 |
| 4000:2dcc | update_sram_14a7_etc *(guessed)* | sram_14a7, sram_1695, sram_1697 |
| 4000:2de6 | set_clear_bits_sram_1022_etc *(guessed)* | sram_1022, sram_14a7, sram_1695, sram_1697 |
| 4000:2ea2 | set_clear_bits_sram_1022 *(guessed)* | sram_1022 |
| 4000:2f26 | writes_6_vars_sram_1699_etc *(guessed)* | sram_1699, sram_169b, sram_169d, sram_169f, sram_16a1, sram_16a3 |
| 4000:2f66 | update_sram_1695_etc *(guessed)* | sram_1695, sram_1697 |
| 4000:2f87 | set_clear_bits_sram_1022_etc *(guessed)* | sram_1022, sram_1042, sram_1695, sram_1697 |
| 4000:3201 | writes_23_vars_sram_0f00_etc *(guessed)* | sram_0f00, sram_1637, sram_1639, sram_163a, sram_163b, sram_163d, sram_163f, sram_1641, sram_1643, sram_1645, sram_1647, sram_1649, sram_164b, sram_164d, sram_164f, sram_1651, sram_1653, sram_1655, sram_1657, sram_1659,  |
| 4000:32fc | writes_6_vars_sram_1046_etc *(guessed)* | sram_1046, sram_1076, sram_10de, sram_10ea, sram_10ee, sram_10f0 |
| 4000:3336 | writes_14_vars_sram_1046_etc *(guessed)* | sram_1046, sram_1076, sram_1085, sram_1086, sram_1087, sram_1088, sram_1092, sram_1093, sram_1094, sram_1095, sram_10de, sram_10ea, sram_10ee, sram_10f0 |
| 4000:33d0 | writes_7_vars_sram_1022_etc *(guessed)* | sram_1022, sram_1026, sram_1028, sram_102a, sram_102c, sram_102e, sram_1030 |
| 4000:4006 | write_sram_0b20_etc *(guessed)* | sram_0b20, sram_0d00 |
| 4000:41fe | set_sram_1040_const *(guessed)* | sram_1040 |
| 4000:4f90 | copy_into_v10068 *(guessed)* | - |
| 4000:50db | set_sram_14c1_const *(guessed)* | sram_14c1 |
| 4000:50fe | set_sram_14c1_const *(guessed)* | sram_14c1 |
| 4000:5182 | set_sram_14c1_const *(guessed)* | sram_14c1 |
| 4000:51a5 | set_sram_14c1_const *(guessed)* | sram_14c1 |
| 4000:51e5 | add_to_sram_14d7 *(guessed)* | sram_14d7 |
| 4000:51f7 | set_sram_14c1_const *(guessed)* | sram_14c1 |
| 4000:5963 | set_sram_14a7_const *(guessed)* | sram_14a7 |
| 4000:5a6b | set_sram_1695_etc_const *(guessed)* | sram_1695, sram_1697 |
| 4000:5a91 | set_sram_1695_etc_const *(guessed)* | sram_1695, sram_1697 |
| 4000:5ba8 | set_sram_1697_work_const *(guessed)* | sram_1697_work |
| 4000:5bdc | copy_into_sram_1697_work *(guessed)* | sram_1697_work |
| 4000:5c0c | copy_into_v10066 *(guessed)* | - |
| 4000:5c85 | set_v10066_const *(guessed)* | - |
| 4000:5ca8 | load_v10066_from_rom *(guessed)* | - |
| 4000:5ea3 | set_sram_14a7_const *(guessed)* | sram_14a7 |
| 4000:6241 | set_v1303e_const *(guessed)* | - |
| 4000:632e | set_v1302c_const *(guessed)* | - |
| 4000:6374 | set_v1302c_const *(guessed)* | - |
| 4000:638d | copy_into_v1302a *(guessed)* | - |
| 4000:6423 | copy_into_v1302a *(guessed)* | - |
| 4000:6a66 | copy_into_v10066 *(guessed)* | - |
| 4000:6ef5 | set_v13042_const *(guessed)* | - |
| 4000:72b0 | set_bits_sram_0b20_etc *(guessed)* | sram_0b20, sram_0c00, sram_0d00, sram_0f00, sram_16a3 |
| 4000:72d6 | clear_bits_sram_16a3 *(guessed)* | sram_16a3 |
| 4000:7452 | writes_19_vars_sram_0b00_etc *(guessed)* | -, sram_0b00, sram_0b20, sram_0c00, sram_0c66, sram_0d00, sram_0d66, sram_0f00, sram_106e, sram_106f, sram_1697_work, sram_16a3, sram_16bb, sram_16bd, sram_16bf, sram_16c1, sram_16c3, sram_16fd, sram_1707 |
| 4000:7c2c | set_bits_sram_10ea *(guessed)* | sram_10ea |
| 4000:828f | add_to_sram_0b20_etc *(guessed)* | sram_0b20, sram_0c00, sram_0d00 |
| 4000:832d | add_to_sram_0b20_etc *(guessed)* | sram_0b20, sram_0c00, sram_0d00 |
| 4000:83e6 | write_sram_0b20_etc *(guessed)* | sram_0b20, sram_0d00 |
| 4000:83f3 | write_sram_0b20_etc *(guessed)* | sram_0b20, sram_0d00 |
| 4000:8401 | write_sram_0b20 *(guessed)* | sram_0b20 |
| 4000:842d | write_sram_0b20 *(guessed)* | sram_0b20 |
| 4000:8700 | writes_9_vars_sram_16a5_etc *(guessed)* | sram_16a5, sram_16a7, sram_16ad, sram_16af, sram_16b1, sram_16b9, sram_175b, sram_175d, sram_175f |
| 4000:874d | set_sram_16a5_etc_const *(guessed)* | sram_16a5, sram_16a7, sram_16af, sram_16b1 |
| 4000:8766 | writes_8_vars_sram_0c66_etc *(guessed)* | -, sram_0c66, sram_0d66, sram_1697_work, sram_16a5, sram_16a7, sram_16af, sram_16b1 |
| 4000:87bb | writes_8_vars_sram_0e66_etc *(guessed)* | -, sram_0e66, sram_1697_work, sram_16a5, sram_16ad, sram_16af, sram_16b1, sram_16b9 |
| 4000:8814 | write_sram_0c00_etc *(guessed)* | sram_0c00, sram_0d00, sram_0e30 |
| 4000:8841 | writes_9_vars_sram_0a20_etc *(guessed)* | sram_0a20, sram_0b20, sram_0c00, sram_0d00, sram_0e2b, sram_0e2f, sram_0e30, sram_0e47, sram_0e49 |
| 4000:88ca | write_sram_0a34_etc *(guessed)* | sram_0a34, sram_0b20, sram_0c00, sram_0d00, sram_0e34 |
| 4000:88e5 | writes_7_vars_sram_0b20_etc *(guessed)* | sram_0b20, sram_0c00, sram_0c66, sram_0d00, sram_0d66, sram_0e49, sram_0e66 |
| 4000:892c | write_sram_0e34_etc *(guessed)* | -, sram_0e34, sram_0e66 |
| 4000:897a | writes_7_vars_sram_0c00_etc *(guessed)* | -, sram_0c00, sram_0c66, sram_0d00, sram_0d66, sram_0e34, sram_0e66 |
| 4000:89b1 | write_v10076 *(guessed)* | - |
| 4000:89e8 | modify_sram_0a34_etc *(guessed)* | sram_0a34, sram_0b20, sram_0c00, sram_0d00, sram_0e34 |
| 4000:8a40 | set_clear_bits_sram_0c66_etc *(guessed)* | -, sram_0c66, sram_0d66 |
| 4000:8a6f | set_clear_bits_sram_0e66 *(guessed)* | -, sram_0e66 |
| 4000:8ab7 | set_sram_0c66_etc_const *(guessed)* | sram_0c66, sram_0e66 |
| 4000:8af4 | set_sram_0c66_etc_const *(guessed)* | sram_0c66, sram_0d66, sram_0e66 |
| 4000:8ba5 | load_sram_0c66_etc_from_rom *(guessed)* | sram_0c66, sram_0d66, sram_0e66 |
| 4000:8bfb | update_sram_1695_etc *(guessed)* | sram_1695, sram_1697 |
| 4000:8cd6 | update_sram_1695_etc *(guessed)* | sram_1695, sram_1697 |
| 4000:8d23 | set_sram_1695_etc_const *(guessed)* | sram_1695, sram_1697 |
| 4000:8d6e | set_bits_sram_0e66_etc *(guessed)* | sram_0e66, sram_16a3 |
| 4000:8e35 | write_sram_175b_etc *(guessed)* | -, sram_1697_work, sram_175b |
| 4000:8e81 | set_sram_175b_const *(guessed)* | sram_175b |
| 4000:8e93 | write_sram_175d_etc *(guessed)* | -, sram_1697_work, sram_175d |
| 4000:9e08 | load_sram_0c00_etc_from_rom *(guessed)* | sram_0c00, sram_0f00 |
| 4000:9e43 | add_to_sram_0c00_etc *(guessed)* | sram_0c00, sram_0f00 |
| 4000:9ee0 | add_to_sram_0c00_etc *(guessed)* | sram_0c00, sram_0f00 |
| 4000:a0a3 | load_sram_148b_etc_from_rom *(guessed)* | sram_148b, sram_148d |
| 4000:a6b3 | write_sram_0f00_etc *(guessed)* | sram_0f00, sram_1491 |
| 4000:a6fa | set_sram_0f00_etc_const *(guessed)* | sram_0f00, sram_148b, sram_148d, sram_148f, sram_1491 |
| 4000:a727 | write_sram_0f00_etc *(guessed)* | sram_0f00, sram_148b, sram_148d, sram_148f, sram_1491 |
| 4000:a86f | set_sram_0e15_etc_const *(guessed)* | sram_0e15, sram_0e17 |
| 4000:a8cd | set_sram_0f00_etc_const *(guessed)* | sram_0f00, sram_148b, sram_148d, sram_148f, sram_1491 |
| 4000:a95d | writes_7_vars_sram_0d00_etc *(guessed)* | sram_0d00, sram_0e18, sram_0e19, sram_0e1a, sram_0e1d, sram_0f00, sram_1489 |
| 4000:a97d | update_sram_0d00_etc *(guessed)* | sram_0d00, sram_0e30, sram_0e34, sram_0f00 |
| 4000:a9b8 | modify_sram_0d00_etc *(guessed)* | sram_0d00, sram_0e34, sram_0e49 |
| 4000:ab00 | update_sram_14a7_etc *(guessed)* | sram_14a7, sram_1695, sram_1697 |
| 4000:b983 | add_to_sram_1639 *(guessed)* | sram_1639 |
| 4000:e683 | set_sram_148f_const *(guessed)* | sram_148f |
| 4000:e8bc | set_sram_148f_etc_const *(guessed)* | sram_148f, sram_1491 |
| 4000:edb7 | update_sram_10fc_etc *(guessed)* | sram_10fc, sram_1118 |
| 4000:ee04 | add_to_sram_103e_etc *(guessed)* | sram_103e, sram_10f2, sram_10f8 |
| 4000:eeba | set_sram_14a7_const *(guessed)* | sram_14a7 |
| 4000:eff9 | set_sram_14a7_etc_const *(guessed)* | sram_14a7, sram_1695, sram_1697 |
| 4000:f563 | set_sram_14a7_etc_const *(guessed)* | sram_14a7, sram_1695, sram_1697 |
| 4000:f5ac | set_sram_1695_etc_const *(guessed)* | sram_1695, sram_1697 |
| 4000:f646 | set_sram_1695_etc_const *(guessed)* | sram_1695, sram_1697 |
| 4000:f68f | set_sram_1695_etc_const *(guessed)* | sram_1695, sram_1697 |
| 4000:f6b8 | set_sram_1695_etc_const *(guessed)* | sram_1695, sram_1697 |
| f000:0014 | set_sram_0e08_etc_const *(guessed)* | sram_0e08, sram_0e09, sram_0e0a |
| f000:0022 | set_sram_0e01_etc_const *(guessed)* | sram_0e01, sram_0e0b, sram_0e0d, sram_0e1d, sram_0e47 |
| f000:00a8 | writes_7_vars_sram_0e01_etc *(guessed)* | sram_0e01, sram_0e06, sram_0e1d, sram_0e1f, sram_0e20, sram_0e27, sram_0e32 |
| f000:01eb | writes_20_vars_sram_0e00_etc *(guessed)* | sram_0e00, sram_0e02, sram_0e03, sram_0e04, sram_0e05, sram_0e08, sram_0e0a, sram_0e0d, sram_0e19, sram_0e1d, sram_0e23, sram_0e24, sram_0e25, sram_0e27, sram_0e28, sram_0e29, sram_0e2a, sram_0e2f, sram_0e42, sram_0e43 |
| f000:0570 | set_clear_bits_sram_0e01_etc *(guessed)* | sram_0e01, sram_0e19 |
| f000:0771 | clear_bits_sram_0e01 *(guessed)* | sram_0e01 |
| f000:0a15 | set_sram_0e0e_etc_const *(guessed)* | sram_0e0e, sram_0e0f, sram_0e11, sram_0e13, sram_0e15 |
| f000:0a33 | writes_6_vars_sram_0e0e_etc *(guessed)* | sram_0e0e, sram_0e0f, sram_0e11, sram_0e13, sram_0e15, sram_0e17 |
| f000:0a84 | load_sram_0e0f_etc_from_rom *(guessed)* | sram_0e0f, sram_0e11, sram_0e13, sram_0e15, sram_0e17 |
| f000:0ab0 | set_sram_0e0e_etc_const *(guessed)* | sram_0e0e, sram_0e0f, sram_0e11, sram_0e13, sram_0e15 |
| 4000:2900 | save_normal | save_kind=1 then shared copy 4000:2918 |
| 4000:28f1 | save_scene | save_kind=4,  resume_scene=SRAM 14a7,  then 4000:2918 |
| 4000:2909 | save_reset | save_kind=5,  re-init header fields (4000:294c),  then 4000:2918 |
| 4000:2918 | save_commit | SRAM 147c(+0x45e)=SS:042a; check byte (4000:2a8c) to +0x460; copy SRAM 101e..147e (0x461 bytes) to 6000 and 6800 |
| 4000:2a8c | save_check | returns XOR of 0x460 bytes at SI,  XOR 0x04 |
| 4000:284f | save_probe_title | check copy A then B; if valid copy to live (4000:28c4) and set SRAM 147f=1/2 (Continue offered); else 147f=0 |
| 4000:28c4 | save_load | copy first valid block (A,  else B) 0x460 bytes to SRAM 101e; if none valid re-init live block (4000:29e5) |
| 4000:2891 | save_new_game | re-init live block and both saved copies (check byte left invalid,  so the old save is gone) |
| 4000:294c | block_init_header | new-game defaults for header +0x04..+0x4e |
| 4000:29e5 | block_init_full | 4000:294c plus clear records/tables,  +0x90=0x84,  growth_type=3,  pair_d0=ff/0 |
| 4000:33cf | clock_tick | clock_subtick/ticks/seconds/minutes/hours/day,  clock_flags |
| 4000:34a2 | meters_minute | meter_c,  meter_a,  meter_b; hourly_totals |
| 4000:3683 | sim_minute | minutes_meter_d_empty,  meter_d,  minute_count_180,  condition_flags,  counter_2c,  random_2e |
| 4000:387f | stats_gain | stat_1..3 (cap 400),  counter_2c |
| 4000:44f1 | event_end_autosave | after a scheduled event: 4000:2900 |
| 4000:459c | save_and_title | save prompt; on YES 4000:2900 then back to title |
| 4000:0276 | frame_tick_inc | work RAM 042a +1 |
| 4000:ee04 | event_dispatch | jump via table 4000:ee6d[event_select] |
| 4000:eca0 | record_stage | staging buffer SRAM 15df (14 words: id,  attr copy,  stat levels) |
| 4000:edb7 | record_insert | first free record slot &lt;- 14 words from SRAM 15df |
| 4000:e7cb | record_index | pointer tables SRAM 14fd/156d over non-empty records |
| 4000:39c5 | eval_kind2 | eval_kind=2,  eval_result from hourly totals A+B |
| 4000:3a33 | eval_kind3 | eval_kind=3,  eval_result from event_select |
| 4000:3a54 | eval_kind4 | eval_kind=4,  eval_result from 2-D classification vs ROM tables |
| 4000:caed | menu_cursor_8_30 | event_select 8..30 wraparound |
| 4000:cece | menu_cursor_0_24 | event_select 0..24 wraparound |
| 4000:7f86 | script_branch_select | branch on script_select match |
| 4000:7fba | script_set_select | script_select &lt;- script bytes; entry_states[id]=1 |
| 4000:80f8 | script_branch_counter | branch on script_counter compare |
| 4000:8273 | script_set_counter | script_counter/script+0xda &lt;- script words |
| 4000:8fc6 | roll_once | entry_rolls[slot] rolled once from RNG+ROM table |
| 4000:3972 | day_event_pick | picks minute events for the day |
