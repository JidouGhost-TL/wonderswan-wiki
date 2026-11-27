---
id: bakusou-dekotora-densetsu-for-wonderswan-save-map
title: "Bakusou Dekotora Densetsu for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/bakusou-dekotora-densetsu-for-wonderswan-save-map
---

# Bakusou Dekotora Densetsu for WonderSwan: save map

Part of [Bakusou Dekotora Densetsu for WonderSwan](/titles/bakusou-dekotora-densetsu-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/bakusou-dekotora-densetsu-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/bakusou-dekotora-densetsu-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/bakusou-dekotora-densetsu-for-wonderswan/bakusou-dekotora-densetsu-for-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: route leg (field 8), 1 to 0, only with a later build (not released yet). Give it as `--value` `0`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Race cargo parameter:** The race setup code takes the high byte of the selected cargo table word and stages it at RAM address 0x03E0. The save writer copies that byte to cartridge SRAM offset 0x0008. Two checksum-valid saves hold value 5 there.
One save records cargo kind 14 even though table row 14 supplies 10. A save can therefore show a cargo kind and a parameter that differ from that row. The selection at race setup remains unverified for that save.

## Save layout (33 fields, 14 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 8 | signature | Save signature, the letters DECOTORA. The loader rejects the save ("no save data") if any letter differs | ascii | confirmed |
| cartridge SRAM | 0008 | 1 | cargo race parameter | A per-cargo value copied from a ROM table at race setup: high byte of the first word of the cargo's 8-byte table row (5 for the empty load, 10 for shellfish); exact in-race effect not identified | u8 | likely |
| cartridge SRAM | 0009 | 1 | cargo condition | Cargo condition from 5 (pristine) down to 0; fixed at 5 when a run starts and lowered by one at random moments while driving | u8 | likely |
| cartridge SRAM | 000a | 1 | current town | Town the player is in now (0 = Tokyo, 1 = Shizuoka); printed in the hub greeting | u8 index | confirmed |
| cartridge SRAM | 000b | 1 | destination town | Final destination town of the current delivery (0 = Tokyo, 1 = Shizuoka); printed as where the truck is heading | u8 index | confirmed |
| cartridge SRAM | 000c | 1 | route length | Number of legs of the current delivery route | u8 | likely |
| cartridge SRAM | 000d | 1 | origin town | Town where the current delivery started (0 = Tokyo, 1 = Shizuoka) | u8 index | confirmed |
| cartridge SRAM | 000e | 1 | cargo kind of job | Cargo kind of the current delivery (0 = empty, 14 = shellfish) | u8 | confirmed |
| cartridge SRAM | 000f | 1 | route leg | Index of the route leg being driven; cleared on a new job, advanced per leg | u8 | confirmed |
| cartridge SRAM | 0010 | 21 | unknown 0010 | Zero in every save made so far | - | guessed |
| cartridge SRAM | 0025 | 1 | rival index (probable) | Selects an entry in a per-rival table used for the driving stage; cleared after a run | u8 | guessed |
| cartridge SRAM | 0026 | 34 | item flags | Bit flags, one bit per item or part (bit n of the block = item n, low bit first). A new game sets starter bits (0, 26, 47, 73, 89, 105, 121, 132, 143, 154, 165, 201, 242, 250) plus bits 243-249 during the intro; shop purchases set more bits; bit 0 is cleared after the first run | bitflags | likely |
| cartridge SRAM | 0048 | 4 | money (BP) | Money, shown as BP on screen | packed BCD, low byte first (8 digits) | confirmed |
| cartridge SRAM | 004c | 2 | unknown 004c | Zero in every save made so far | - | guessed |
| cartridge SRAM | 004e | 2 | route setup value | A 16-bit value stored while a route is set up; zero in every save so far | u16le | guessed |
| cartridge SRAM | 0050 | 4 | player name | Player name, 4 characters in the game's own character codes (0x42 = hiragana A, 0xa2 = katakana A; the rest of the table is unmapped) | game charset | confirmed |
| cartridge SRAM | 0054 | 8 | truck name | Truck name, 8 characters in the game's own character codes | game charset | confirmed |
| cartridge SRAM | 005c | 1 | race-result value | Value stored by the end-of-race code (24 after the observed lost race); later used as an index into a ROM table for result text | u8 | likely |
| cartridge SRAM | 005d | 1 | auto-save setting | Auto-save switch from the daily report menu: 0 = ON, 1 = OFF | u8 bool (bit 0) | confirmed |
| cartridge SRAM | 005e | 16 | job scratch | Zero in every save; scratch cleared at a fixed point of each job | - | guessed |
| cartridge SRAM | 006e | 1 | loaded cargo | Cargo currently loaded on the truck (0 = none, 8 = empty load, 14 = shellfish) | u8 | confirmed |
| cartridge SRAM | 006f | 1 | unknown 006f | Zero in every save made so far | - | guessed |
| cartridge SRAM | 0070 | 1 | unknown 0070 | 1 from the start of a new game; no writer found in the mapped ROM banks | - | guessed |
| cartridge SRAM | 0071 | 9 | unknown 0071 | Zero in every save made so far | - | guessed |
| cartridge SRAM | 007a | 1 | unknown 007a | 5 from the start of a new game; no writer found in the mapped ROM banks | - | guessed |
| cartridge SRAM | 007b | 5 | unknown 007b | Zero in every save made so far | - | guessed |
| cartridge SRAM | 0080 | 1 | cargo choice | Slot picked in the cargo list (0 = first) | u8 | likely |
| cartridge SRAM | 0081 | 1 | unknown 0081 | Zero in every save made so far | - | guessed |
| cartridge SRAM | 0082 | 1 | cargo kind | Kind of the picked cargo, looked up from the cargo table (0 = empty, 14 = shellfish) | u8 | confirmed |
| cartridge SRAM | 0083 | 5 | unknown 0083 | Zero in every save made so far | - | guessed |
| cartridge SRAM | 0088 | 32 | progress flags | Bit flags for story and event progress (bit n = flag n, low bit first). Many are set at a new game; observed changes: bit 203 when a job is taken, bit 1 after the first run, bit 202 after visiting the garage | bitflags | likely |
| cartridge SRAM | 00a8 | 2 | checksum | Sum of the 80 little-endian 16-bit words at 0008-00a7, kept to 16 bits. A wrong sum makes the game report no save data | u16le | confirmed |
| cartridge SRAM | 00aa | 32598 | unused | Never written; stays zero | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000 | 8 | sram_signature | code 2000:06ec writes, 2000:0745 compares; boot-time reads | 2000:06ca |
| SRAM window 0x10008 | 0xa0 | sram_save_block | code 2000:071c copy loop; diffs | 2000:06ca |
| SRAM window 0x100a8 | 2 | sram_checksum | code 2000:06dd sum, 2000:0794 compare; recomputed on 105 saves | 2000:06ca |

## Game code that changes saved values (32)

| Address | Name | Updates |
|---|---|---|
| 2000:06ca | sram_save_write | sram_signature, sram_save_block, sram_checksum |
| 2000:0735 | sram_save_load | save_block (only on match); ZF result |
| f000:c6cc | save_write_thunk | - |
| f000:c6db | save_load_thunk | - |
| f000:d6ff | new_game_save | sram |
| f000:d70d | autosave_if_enabled | sram |
| f000:d714 | save_now | sram |
| f000:d0ff | load_save | save_block |
| f000:e442 | title_continue | (save load or message) |
| f000:d65f | new_game_init | save_block |
| f000:d6c5 | enter_player_name | player_name |
| f000:d6e7 | enter_truck_name | truck_name |
| f000:d2fe | name_entry_ui | player_name/truck_name |
| f000:ddfe | daily_report_exit | autosave_off |
| f000:de15 | daily_report_save | sram |
| f000:e672 | end_of_race | race_result (0434),  race display,  sram |
| 2400:09b1 | starter_items | item_flags |
| 2400:0b94 | shop_grant | item_flags |
| f000:fbb0 | won_race_reward | item_flags |
| 2000:1fe9 | bcd_add | money_bp (or 0164 scratch via 1fee) |
| 2000:1fb0 | bcd_sub | money_bp (or 0164 scratch via 1fb5) |
| 2000:1e11 | delivery_arrival | money_bp, loaded_cargo, current_town |
| 2400:0680 | start_job_route | origin_town, job_cargo_kind, route_length, destination_town, route_leg, route_table_ptr |
| 2000:1e27 | pick_cargo | cargo_choice, loaded_cargo, cargo_kind |
| 2400:0789 | bit_index | - |
| f000:fb65 | cargo_param_thunk | (returns CX) |
| 2400:0b43 | cargo_stat_lookup | (returns CX) |
| 2000:8866 | race_setup_param | cargo_param (03e0) |
| 2000:8a2c | race_condition_init | cargo_condition |
| 2000:a1d8 | race_condition_tick | cargo_condition |
| 2000:884d | rival_lookup | (uses 03fd) |
| f000:c8cd | text_print | (screen) |
