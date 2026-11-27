---
id: sd-gundam-g-generation-gather-beat-2-save-map
title: "SD Gundam G Generation: Gather Beat 2 — Save map"
sidebar_label: "Save map"
slug: /titles/sd-gundam-g-generation-gather-beat-2-save-map
---

# SD Gundam G Generation: Gather Beat 2: save map

Part of [SD Gundam G Generation: Gather Beat 2](/titles/sd-gundam-g-generation-gather-beat-2#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sd-gundam-g-generation-gather-beat-2/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sd-gundam-g-generation-gather-beat-2/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sd-gundam-g-generation-gather-beat-2/sd-gundam-g-generation-gather-beat-2.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (34 fields, 15 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x3000 | work area | Scratch memory the game uses while running (map, units, menus). Rebuilt at power-on; not part of a save file, but the save copies several of its tables. | mixed | confirmed |
| cartridge SRAM | 0x3000 | 0x2 | magic | Save file marker, the letters "MT". A file without it shows NO DATA. | ascii | confirmed |
| cartridge SRAM | 0x3002 | 0x1 | format version | Always 4; files with another value are ignored. | u8 | confirmed |
| cartridge SRAM | 0x3003 | 0x1 | turn | Battle turn at the moment of saving (1-99). 0 means the file was saved between stages, outside a battle. | u8 | confirmed |
| cartridge SRAM | 0x3004 | 0x1 | settings | Two settings from the battle settings screen: bit 0 = attack-method confirmation (0 shows it, 1 skips it), bit 1 = battle messages (0 auto-advance, 1 manual). Default 0x01. | bitflags | confirmed |
| cartridge SRAM | 0x3005 | 0x1 | stage | Current stage number; the file screen prints the stage name from it (0 = Earth orbit, the first stage). | u8 | confirmed |
| cartridge SRAM | 0x3006 | 0x4 | play time | Total play time in frames (75 per second), shown as hours and minutes; stops at 27,000,000 (100 hours). | u32le | confirmed |
| cartridge SRAM | 0x300A | 0x320 | roster (80 x 10 bytes) | Unit roster: byte 1 = map-table slot (4 used entries point at the 4 map units), bytes 4-5 = map tile x/y, byte 9 = status flags, rest unit/pilot ids. Saved from the first 10 bytes of each 16-byte work entry. | records | likely |
| cartridge SRAM | 0x332A | 0xa00 | map units (80 x 32 bytes) | Table of up to 80 units on the battle map (side, kind, position, status flags), copied whole. Byte 4 holds the roster index (0x50+i), byte 0 the side/status. | records | likely |
| cartridge SRAM | 0x3D2A | 0x410 | unit index list (104 x 10 bytes) | 104 entries of 10 bytes linking roster slots to the unit table (byte 4 of each entry = map slot). Entries 80 and up mirror the deployed-unit table. | records | likely |
| cartridge SRAM | 0x413A | 0x168 | pool list (120 x 3 bytes) | 120 entries of 3 bytes (first 3 of each 4-byte work entry): an id plus two values; 0xFF = empty. The id feeds the between-stage shop price list. | records | likely |
| cartridge SRAM | 0x42A2 | 0x60 | teams (3 x 32 bytes) | Three team records of 32 bytes; each has its own number (or 0xFF if unused) and 5 member places (0xFF = empty). | records | likely |
| cartridge SRAM | 0x4302 | 0x28 | shop counts (40 bytes) | 40 one-byte owned counts that join the pool list in the between-stage shop price list. All set to 1 at new game; all 0 once the first battle starts. | u8[40] | likely |
| cartridge SRAM | 0x432A | 0x4 | supply points | Supply points (the money used between stages); shown on the file screen. A new campaign starts with 90000. | u32le | confirmed |
| cartridge SRAM | 0x432E | 0x66 | block D (51 x count/id) | 51 slots of (count, id) pairs: a zero count means free (id 0xFF). Four slots are in use in the natural save. | records | likely |
| cartridge SRAM | 0x4394 | 0x9 | block E (9 bytes) | Nine single-byte values from RAM 0x06FC and 0x06FE-0x0705 (0x06FD is skipped). Meaning not identified. | u8[9] | guessed |
| cartridge SRAM | 0x439D | 0x64 | progress flags | Story/event flags (800 bits), cleared at new game. Bit 7 of byte 0x1A marks a cleared game (mark on the file screen); bit 5 of byte 0x10 is also checked when picking files. | bitflags | likely |
| cartridge SRAM | 0x4401 | 0x8 | two battle totals | Two 32-bit battle tallies added to by event-script operations and shown on the stage-results screen; zeroed at battle start. | u32le x2 | likely |
| cartridge SRAM | 0x4409 | 0x9 | stage parameters (9 bytes) | Nine per-stage parameter bytes (one set per stage, e.g. music ids) copied from a ROM table by stage number. | bytes | likely |
| cartridge SRAM | 0x4412 | 0x100 | stage block | Stage-specific block whose source and length come from a pointer the stage script sets (RAM 0x1820); at most 256 bytes. Meaning not identified. | bytes | guessed |
| cartridge SRAM | 0x4512 | 0x2 | music track | 16-bit music/track id, played through the sound driver (starts at 0xFF at battle start; the natural save has 0x40). | u16le | likely |
| cartridge SRAM | 0x4514 | 0x1 | wave counter | Reinforcement-wave counter: +1 each time mid-battle reinforcements are placed (cap 99). The event picker reads it. | u8 | likely |
| cartridge SRAM | 0x4515 | 0x4 | score tally | 32-bit score tally: level-based amounts (0-9999 each) added during battle, read on the stage-results screen. | u32le | likely |
| cartridge SRAM | 0x4519 | 0x2 | unit level base | 16-bit base added to stage unit levels when units are placed; the loader clamps results to 1-30. | u16le | likely |
| cartridge SRAM | 0x451B | 0xb4 | battle unit list (up to 60 x 3 bytes) | Three bytes (bytes 2, 4, 5 of each 10-byte work entry) for each entry counted at 0x45CF; written only when the turn byte is not 0 (in battle). | records | likely |
| cartridge SRAM | 0x45CF | 0x1 | battle unit count | Number of entries used in the list at 0x451B (stage loader: units placed minus 80). | u8 | confirmed |
| cartridge SRAM | 0x45D0 | 0x1 | difficulty | Difficulty/mode; the file screen shows one of two labels from it (0 = Normal). Set to 1 when a new game is started from cleared data. | u8 | confirmed |
| cartridge SRAM | 0x45D1 | 0x1 | event pick | Scenario message id chosen by b000:1607 (0x1E, 0x21, a random 0x22-0x26, or default 0x8C). Exact meaning not identified. | u8 | guessed |
| cartridge SRAM | 0x45D2 | 0x2c | unused | Not written; zero (the whole file is cleared before writing). | zero | confirmed |
| cartridge SRAM | 0x45FE | 0x2 | check value | CRC-16 (reflected CCITT polynomial, start 0xFFFF, result inverted; same as CRC-16/X-25) over the 0x15FE bytes from the file start. Bad value = NO DATA. | u16le | confirmed |
| cartridge SRAM | 0x4600 | 0x1600 | file 2 (DATA2) | Second save file, same layout as 0x3000-0x45FF. Proven by a natural save to this slot (content equals a DATA1 save except play time and check value). | slot | confirmed |
| cartridge SRAM | 0x5C00 | 0x1600 | file 3 (DATA3) | Third save file, same layout. Empty in all saves so far. | slot | confirmed |
| cartridge SRAM | 0x7200 | 0xe00 | work area 2 | A few bytes change here during play (opening scenes); not part of any save file. | unknown | likely |
| built-in EEPROM | 0x0000 | 0x800 | not used | The game does not save to the console's internal memory. | - | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x13000-145ff | 5632 | save_file_1 | code d000:b6bc/b6ff; diff vs blank; CRC recomputed on 6 images | d000:b6bc,d000:b6ff |
| SRAM window 0x145fe | 2 | save_crc16 | recomputed on 4 distinct contents (6 images) | d000:b6bc |

## Game code that changes saved values (64)

| Address | Name | Updates |
|---|---|---|
| d000:b6bc | save_file_write | save_file (clear 0x1600),  save_crc16 |
| d000:b6ff | save_file_fill | save header,  all blocks |
| d000:bacf | save_roster_list | save+0x000a |
| d000:bc47 | save_pool_list | save+0x113a |
| d000:bd55 | save_block_e | save+0x1394 |
| d000:be48 | save_flags_and_stage_block | save+0x139d, save+0x1412 |
| d000:bed6 | save_block_f_and_value_g | save+0x1409, save+0x1512 |
| d000:bf58 | save_battle_units | save+0x151b |
| 8000:0114 | crc16_x25 | - |
| d000:b8bc | load_file_check | all RAM sources |
| d000:b919 | load_file_restore | inverse of d000:b6ff |
| d000:bb8b | load_roster_list | unit_roster |
| d000:bcce | load_pool_list | pool_list |
| d000:bdb9 | load_block_e | block_e |
| d000:be84 | load_flags_and_stage_block | progress_flags, stage block |
| d000:bf16 | load_block_f_and_value_g | stage_params, music_track |
| d000:bfe1 | load_battle_units | deployed_units |
| d000:c8f8 | check_magic_MT | - |
| d000:c919 | check_version_4 | - |
| d000:c93a | check_crc | - |
| d000:c96b | check_cleared_mark | - |
| d000:c990 | check_flag_or_cleared | - |
| d000:c9c8 | check_turn_zero | - |
| d000:c10b | any_valid_file | - |
| d000:c75d | file_screen_show_entry | - |
| d000:c1ff | file_menu | current_file |
| a000:c4e9 | battle_menu_save | save_file |
| 8000:0000 | far_memcpy | (save/load dest) |
| 8000:0038 | far_memset | (save/load dest) |
| 8000:8e45 | playtime_get | - |
| 8000:8e4d | playtime_set | play_time_frames |
| 8000:8e6a | playtime_hours | - |
| 8000:8ebd | playtime_minutes | - |
| b000:1548 | stage_block_save_copy | save+0x1412 |
| b000:1579 | stage_name_lookup | - |
| b000:1be4 | stage_data_pointers_setup | RAM 0x176e/0x1770 |
| 8000:04fd | frame_interrupt | play_time_frames |
| 8000:0e63 | battle_loop | battle_turn |
| 8000:0a57 | battle_start_init | settings_flags, stage_number, current_file, unit_level_base, music_track, difficulty_mode |
| 8000:0d07 | battle_tallies_zero | battle_totals, score_total |
| 8000:1175 | roster_active_unit_pick | - |
| 8000:1331 | blockD_find_free | - |
| 8000:1339 | blockD_add | block_d_slots |
| 8000:1360 | blockD_remove | block_d_slots |
| 8000:12bd | blockD_clear | block_d_slots |
| 7000:1a5e | new_campaign_setup | supply_points, team_records, shop_counts |
| 7000:2750 | new_game_start | progress_flags, stage_number, difficulty_mode |
| 7000:2671 | cleared_data_pick | - |
| 7000:4883 | spend_supply_points | supply_points |
| 7000:4e9c | earn_supply_points | supply_points |
| 7000:3c8c | shop_price_list_build | price_table, shop_id_list |
| 7000:f148 | stage_results_screen | - |
| b000:1e54 | stage_unit_setup | map_units, unit_index_list, battle_unit_count |
| b000:185c | battle_reinforcements_place | map_units, unit_index_list, wave_counter |
| b000:1607 | event_message_pick | event_pick |
| b000:1243 | stage_params_load | stage_params |
| b000:11c9 | music_track_select | music_track |
| b000:11ff | music_track_set | music_track |
| b000:6043 | scriptop_music_track_set | music_track |
| b000:6802 | scriptop_add_tally0 | battle_totals[0] |
| b000:6823 | scriptop_add_tally1 | battle_totals[1] |
| d000:b058 | score_amount_add | score_total |
| 4000:47fa | settings_screen | settings_flags |
| d000:d1d5 | roster_position_map_build | position_map |
