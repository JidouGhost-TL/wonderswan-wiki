---
id: super-robot-taisen-compact-save-map
title: "Super Robot Taisen Compact — Save map"
sidebar_label: "Save map"
slug: /titles/super-robot-taisen-compact-save-map
---

# Super Robot Taisen Compact: save map

Part of [Super Robot Taisen Compact](/titles/super-robot-taisen-compact#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/super-robot-taisen-compact/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/super-robot-taisen-compact/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/super-robot-taisen-compact/super-robot-taisen-compact.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (75 fields, 47 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x3CC9 | live work area | The game's live working memory in cartridge RAM while playing (map units, robot/pilot tables, map data). Not a save and not checksummed; saving copies parts of it into the save area and loading copies them back | mixed | confirmed |
| cartridge SRAM | 0x3CC9 | 2 | format mark | Format mark 0x007B. Checked at every power-on together with its copy at 0x7FE7; if either is wrong the save area is formatted and all saves are lost. Each slot mark must also equal this value | u16le | confirmed |
| cartridge SRAM | 0x3CCB | 2 | global checksum | 16-bit sum of the little-endian words 0x3CCD-0x7FDC (all four slots including their checksums, but not the last 10 bytes before 0x7FE7); its copy at 0x7FE9 must match too | u16le | confirmed |
| cartridge SRAM | 0x3CCD | 4 | slot 0: funds | Money (the 資金 counter). Slot 0 is the mid-battle save | u32le | likely |
| cartridge SRAM | 0x3CD1 | 2 | slot 0: var 248 | Map word from RAM 0x0248, used as an index by map code (f000:3189); 0 in all saves so far (possibly a map script cursor) | u16le | guessed |
| cartridge SRAM | 0x3CD3 | 2 | slot 0: map state | Map state bits (0x1000 during battle); loading sets bit 0x0400 in addition (resume marker) | u16le | guessed |
| cartridge SRAM | 0x3CD5 | 2 | slot 0: map turn | Turn number of the current map counted from 0 (save holds 2 where the screen shows turn 3) | u16le | likely |
| cartridge SRAM | 0x3CD7 | 0x20 | slot 0: map flags | 32 bytes of map event flags from RAM 0x08AE (2 bytes set mid-battle); cleared at power-on | u16le[16] | guessed |
| cartridge SRAM | 0x3CF7 | 1 | slot 0: cursor y | Map cursor Y tile from RAM 0x02FB (starts at 4 each map) | u8 | confirmed |
| cartridge SRAM | 0x3CF8 | 1 | slot 0: cursor x | Map cursor X tile from RAM 0x02FA (starts at 7 each map) | u8 | confirmed |
| cartridge SRAM | 0x3CF9 | 6 | slot 0: map vars | Three map words from RAM 0x0912/0x0914/0x0916, all 0 in every save | u16le[3] | guessed |
| cartridge SRAM | 0x3CFF | 2 | slot 0: total turns | Turns played over the whole game (set to 0 at new game, kept in every slot) | u16le | likely |
| cartridge SRAM | 0x3D01 | 0x20 | slot 0: story flags | 32 bytes of story/scenario progress flags from RAM 0x08CE (all 0 on the first map); saved in every slot | bytes | guessed |
| cartridge SRAM | 0x3D21 | 2 | slot 0: owner birth year | Birth year of the console owner, copied from the console's own profile at new game (0 when none is set) | u16le | confirmed |
| cartridge SRAM | 0x3D23 | 1 | slot 0: owner birth month | Birth month of the console owner, from the console profile | u8 | confirmed |
| cartridge SRAM | 0x3D24 | 1 | slot 0: owner birth day | Birth day of the console owner, from the console profile | u8 | confirmed |
| cartridge SRAM | 0x3D25 | 1 | slot 0: owner sex | Owner profile entry 0-2 (0 when none is set) | u8 | confirmed |
| cartridge SRAM | 0x3D26 | 1 | slot 0: owner blood type | Owner profile entry 0-4 (0 when none is set) | u8 | confirmed |
| cartridge SRAM | 0x3D27 | 0xC72 | slot 0: map units | 54 records of 59 bytes: every unit on the current map, both sides. Mid-battle save only | struct[54] | confirmed |
| cartridge SRAM | 0x3D27+0x00 | 1 | slot 0: map units[] side acted | Side and acted flag: 0x00 player's unit, 0x09 enemy; bit 0x20 is set once the unit has acted that turn | u8 | confirmed |
| cartridge SRAM | 0x3D27+0x01 | 1 | slot 0: map units[] status | Bit 0x80 = record in use (empty slots hold 0x00); bit 0x01 set on player-side units; bit 0x02 flips between saves (purpose unknown) | u8 | likely |
| cartridge SRAM | 0x3D27+0x06 | 2 | slot 0: map units[] ref | On player units both bytes equal the robot number (matches the roster entry exactly); enemies vary | bytes | likely |
| cartridge SRAM | 0x3D27+0x08 | 1 | slot 0: map units[] group | Unit type/group id (shared per enemy group) | u8 | likely |
| cartridge SRAM | 0x3D27+0x09 | 1 | slot 0: map units[] robot index | Robot roster index (0xFF = none) | u8 | confirmed |
| cartridge SRAM | 0x3D27+0x0B | 2 | slot 0: map units[] nosave | Two bytes the writer skips (left as they were); 0 in saves | bytes | confirmed |
| cartridge SRAM | 0x3D27+0x0D | 1 | slot 0: map units[] level | Unit level | u8 | likely |
| cartridge SRAM | 0x3D27+0x12 | 1 | slot 0: map units[] x | Map X tile | u8 | confirmed |
| cartridge SRAM | 0x3D27+0x13 | 1 | slot 0: map units[] y | Map Y tile | u8 | confirmed |
| cartridge SRAM | 0x3D27+0x14 | 2 | slot 0: map units[] hp | Current hit points | u16le | confirmed |
| cartridge SRAM | 0x3D27+0x16 | 2 | slot 0: map units[] en | Current energy | u16le | confirmed |
| cartridge SRAM | 0x3D27+0x18 | 2 | slot 0: map units[] max hp | Maximum hit points | u16le | confirmed |
| cartridge SRAM | 0x3D27+0x1A | 2 | slot 0: map units[] max en | Maximum energy | u16le | confirmed |
| cartridge SRAM | 0x3D27+0x1C | 4 | slot 0: map units[] upgrades | Four upgrade values; the first three mirror the deployed robot's roster upgrades exactly | u8[4] | likely |
| cartridge SRAM | 0x3D27+0x20 | 8 | slot 0: map units[] ammo | Eight per-weapon ammo counters | u8[8] | likely |
| cartridge SRAM | 0x3D27+0x2B | 1 | slot 0: map units[] exp lo | Counter that rises in combat (0->1, 0->4, 0->14 seen); possibly experience | u8 | guessed |
| cartridge SRAM | 0x3D27+0x30 | 1 | slot 0: map units[] slot no | Deployment number: index+1 (unit 0 holds 0) | u8 | likely |
| cartridge SRAM | 0x3D27+0x34 | 1 | slot 0: map units[] protagonist | 0x01 only on unit 0, 0xFF elsewhere (possibly the protagonist marker) | u8 | guessed |
| cartridge SRAM | 0x3D27+0x35 | 1 | slot 0: map units[] unit index | Unit array index (two late player units hold index+1 instead; reason unknown) | u8 | likely |
| cartridge SRAM | 0x3D27+0x37 | 2 | slot 0: map units[] wave | Reinforcement/spawn group marker (shared per enemy group, 0 elsewhere) | u8[2] | guessed |
| cartridge SRAM | 0x4999 | 0x32A | slot 0: map pilots | 54 records of 15 bytes: pilot state for the map units. Mid-battle save only | struct[54] | confirmed |
| cartridge SRAM | 0x4999+0x00 | 1 | slot 0: map pilots[] side | 0x00 player, 0x01 enemy | u8 | confirmed |
| cartridge SRAM | 0x4999+0x02 | 1 | slot 0: map pilots[] pilot no | Pilot number | u8 | confirmed |
| cartridge SRAM | 0x4999+0x03 | 1 | slot 0: map pilots[] roster index | Pilot roster index, 0xFF = generic enemy pilot | u8 | confirmed |
| cartridge SRAM | 0x4999+0x04 | 1 | slot 0: map pilots[] rank | Small value 0-5 (possibly level or kill count) | u8 | guessed |
| cartridge SRAM | 0x4999+0x05 | 2 | slot 0: map pilots[] exp | Experience | u16le | likely |
| cartridge SRAM | 0x4999+0x09 | 1 | slot 0: map pilots[] morale | Fighting spirit, starts at 100 | u8 | likely |
| cartridge SRAM | 0x4999+0x0A | 4 | slot 0: map pilots[] spirit | Per-pilot nonzero pattern (possibly spirit-command state) | u8[4] | guessed |
| cartridge SRAM | 0x4CC3 | 0x5A0 | slot 0: robot roster | 96 records of 15 bytes: the robot list | struct[96] | confirmed |
| cartridge SRAM | 0x4CC3+0x00 | 1 | slot 0: robot roster[] owned | 0x01 owned by the player, 0x00 not | u8 | confirmed |
| cartridge SRAM | 0x4CC3+0x01 | 1 | slot 0: robot roster[] robot no | Robot number from the ROM list | u8 | confirmed |
| cartridge SRAM | 0x4CC3+0x02 | 1 | slot 0: robot roster[] form | Current form (transformation/combination state) | u8 | confirmed |
| cartridge SRAM | 0x4CC3+0x03 | 4 | slot 0: robot roster[] upg | Upgrade levels (nonzero only on the 5 pre-upgraded robots; mirrored into deployed map units) | u8[4] | likely |
| cartridge SRAM | 0x4CC3+0x0A | 5 | slot 0: robot roster[] links | Combination component robot numbers, 0xFF = none | u8[5] | confirmed |
| cartridge SRAM | 0x5263 | 0x300 | slot 0: pilot roster | 96 records of 8 bytes: the pilot list | struct[96] | confirmed |
| cartridge SRAM | 0x5263+0x00 | 1 | slot 0: pilot roster[] flags | Bit 0x08 = ROM-defined pilot trait | u8 | confirmed |
| cartridge SRAM | 0x5263+0x01 | 1 | slot 0: pilot roster[] robot no | Assigned/personal robot number, 0xFF = none (map deployment may already differ, e.g. after pilot swaps) | u8 | likely |
| cartridge SRAM | 0x5263+0x02 | 1 | slot 0: pilot roster[] pilot no | Pilot number from the ROM list, 0xFF = empty slot | u8 | confirmed |
| cartridge SRAM | 0x5263+0x03 | 2 | slot 0: pilot roster[] exp | Experience (initial value = ROM base times 25) | u16le | confirmed |
| cartridge SRAM | 0x5563 | 0x3F0 | slot 0: table 38c5 | 336 records of 3 bytes: \{0x00, level, static value\}. The static values come from ROM at init; 5 groups of 3-5 entries gain level 0x02/0x03 during new-game setup (matching the 5 pre-upgraded robots); nothing changes mid-battle | struct[336] | guessed |
| cartridge SRAM | 0x5953 | 0x14 | slot 0: table 3cb5 | 20 bytes, meaning unknown (all 0; zeroed at init). Its last 10 bytes (0x595D-0x5966) sit outside the slot checksum | bytes | guessed |
| cartridge SRAM | 0x5967 | 2 | slot 0: valid | Slot 0 mark: 0x007B = holds a save, 0xFFFF = empty | u16le | confirmed |
| cartridge SRAM | 0x5969 | 2 | slot 0: checksum | 16-bit sum of the little-endian words 0x3CCD-0x595C (whole 16-byte blocks; the last 10 data bytes are not included) | u16le | confirmed |
| cartridge SRAM | 0x596B | 0xCD0 | slot 1: data | Save slot 1 (between-map save): funds +0x000, total turns +0x004, story flags +0x006, owner profile +0x026..+0x02B, robots +0x02C, pilots +0x5CC, table_38c5 +0x8CC, table_3cb5 +0xCBC. Same field meanings as slot 0; no map-only parts. Empty in the verified save | struct | confirmed |
| cartridge SRAM | 0x663B | 2 | slot 1: valid | Slot 1 mark (0x007B used, 0xFFFF empty) | u16le | confirmed |
| cartridge SRAM | 0x663D | 2 | slot 1: checksum | Sum of words 0x596B-0x662A (the last 16 data bytes are not included) | u16le | confirmed |
| cartridge SRAM | 0x663F | 0xCD0 | slot 2: data | Save slot 2, same layout as slot 1 | struct | confirmed |
| cartridge SRAM | 0x730F | 2 | slot 2: valid | Slot 2 mark | u16le | confirmed |
| cartridge SRAM | 0x7311 | 2 | slot 2: checksum | Sum of words 0x663F-0x72FE | u16le | confirmed |
| cartridge SRAM | 0x7313 | 0xCD0 | slot 3: data | Save slot 3, same layout as slot 1 | struct | confirmed |
| cartridge SRAM | 0x7FE3 | 2 | slot 3: valid | Slot 3 mark (outside the global checksum) | u16le | confirmed |
| cartridge SRAM | 0x7FE5 | 2 | slot 3: checksum | Sum of words 0x7313-0x7FD2 | u16le | confirmed |
| cartridge SRAM | 0x7FE7 | 2 | format mark copy | Copy of the format mark 0x007B | u16le | confirmed |
| cartridge SRAM | 0x7FE9 | 2 | global checksum copy | Copy of the global checksum | u16le | confirmed |
| cartridge SRAM | 0x7FEB | 0x15 | unused | Never written (zero in every image) | unknown | likely |
| built-in EEPROM | 0x0000 | 0x80 | not used for saves | The console's own memory is not written by the game; at new game it only reads the owner profile (birthday, sex, blood type) from it | - | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (22)

| Address | Name | Updates |
|---|---|---|
| d000:9658 | save_map_slot0 | sram 3CCD-5968 (slot 0 map-only part 3CD1-3CFE,  3D27-4CC2) then calls d000:98A8 with slot 0 |
| d000:98A8 | save_slot_common | slot n: funds,  total turns,  story flags,  owner profile,  robots,  pilots,  two tables; then slot checksum,  mark 0x7B,  global checksum + copy |
| d000:A0CE | save_checksum | returns 16-bit word sum over 16-byte blocks: AX&lt;4 slot AX,  else global 0x3CCD-0x7FDC |
| d000:9F96 | check_or_format | at power-on: checks marks 0x3CC9/0x7FE7 = 0x7B and global checksum; on failure writes all slots from live memory,  marks them empty (0xFFFF),  sets marks and global checksum |
| d000:A06E | slot_valid | returns 0 when slot mark equals format mark and slot checksum matches,  else 0xFFFF |
| d000:9B0C | load_map_slot0 | restores the map-only part of slot 0 (OR 0x400 into map state) then calls d000:9D6C |
| d000:9D6C | load_slot_common | restores slot common part into ram 0244/0246/0240/08CE/090C-0911 and sram tables |
| d000:93B4 | new_game_profile | ram 090C-0911 from console profile (BCD convert,  validated,  16 retries); clears 0240,  0244,  0246 |
| d000:890E | roster_init | builds live robot/pilot rosters + tables 38C5/3CB5 from ROM; clears turns/funds/profile/map vars |
| d000:95A6 | ieep_read_word | reads internal-EEPROM word BX via ports 0xBA-0xBE with busy poll |
| d000:9574 | profile_field | dispatches profile field reads (indices 2/3/4 -> year,  sex,  blood) |
| f000:31AA | map_start_init | map/system init; on fresh maps (02DE==0) resets turn,  state,  cursor 7/4 |
| f000:6DE6 | sram_unit_ptr | returns live map-unit record address (0x2089 + n*0x3B) |
| f000:6E46 | sram_mpilot_ptr | returns live map-pilot record address (0x2CFB + n*0x0F) |
| f000:6E12 | sram_robot_ptr | returns live robot record address (0x3025 + n*0x0F) |
| f000:6E72 | sram_pilot_ptr | returns live pilot record address (0x35C5 + n*8) |
| f000:6E8A | sram_t38c5_ptr | returns live table_38C5 record address (0x38C5 + n*3) |
| f000:6EA0 | sram_t3cb5_ptr | returns live table_3CB5 byte address (0x3CB5 + n) |
| e000:BDEC | power_on_init | clears 08AE/08CE,  cursor,  0248,  masks 024A; calls f000:31AA,  d000:890E,  d000:9F96 |
| e000:A96C | title_menu_tick | title menu state machine: start/load/continue dispatch,  slot-0-gated cursor wrap |
| e000:BD84 | hold_to_continue | hold-button path: after 75 ticks with valid slot 0,  loads it |
| f000:AFE4 | t38c5_value | computes init value for table_38C5 entry (via f000:6E5E) |
