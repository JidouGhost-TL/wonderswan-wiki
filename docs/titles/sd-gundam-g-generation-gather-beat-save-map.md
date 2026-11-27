---
id: sd-gundam-g-generation-gather-beat-save-map
title: "SD Gundam G Generation: Gather Beat — Save map"
sidebar_label: "Save map"
slug: /titles/sd-gundam-g-generation-gather-beat-save-map
---

# SD Gundam G Generation: Gather Beat: save map

Part of [SD Gundam G Generation: Gather Beat](/titles/sd-gundam-g-generation-gather-beat#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sd-gundam-g-generation-gather-beat/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sd-gundam-g-generation-gather-beat/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sd-gundam-g-generation-gather-beat/sd-gundam-g-generation-gather-beat.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Supply points, slot 1 (field 5), 0 to 34567, with Swankit v0.1.1. Give it as `--value` `34567`. Stay at or below 999999: v0.1.1 also accepts larger values. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (73 fields, 31 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x5000 | work area | Scratch memory the game uses while running (map, units, menus). Rebuilt while playing; not a save file, but every save file is copied from tables here. | mixed | confirmed |
| cartridge SRAM | 0x5000 | 0x2 | magic | Save file marker, the letters "GV". While a file is being written it holds "ST" and becomes "GV" only after the check value is stored, so a half-written file is ignored. Without it the slot shows NO DATA. | ascii | confirmed |
| cartridge SRAM | 0x5002 | 0x1 | stage | Current stage number; the load list prints the stage name from it (1 = STAGE01 Side 7). | u8 | confirmed |
| cartridge SRAM | 0x5003 | 0x1 | turn / file kind | Battle turn at the moment of saving (1-99). 0 means the file was saved between stages; such a file uses the short layout (two 0x800-byte copies) instead of the battle layout below. | u8 | confirmed |
| cartridge SRAM | 0x5004 | 0x2 | owned unit count | Number of entries used in the owned-unit table at 0x5B9C. | u16le | confirmed |
| cartridge SRAM | 0x5006 | 0x4 | supply points | Supply points (money); shown on the load list. Capped at 999,999. | u32le | confirmed |
| cartridge SRAM | 0x500A | 0x4 | stage bonus B | Second per-stage supply bonus, folded into the supply income at the end of a stage and cleared when a stage starts. Always 0 in saves seen. | u32le | likely |
| cartridge SRAM | 0x500E+0x00 | 0x1 | map unit: id | Unit id, the key into the game's unit lookup table. The ship/group key is 0x33; the rest are small ids. | u8 | confirmed |
| cartridge SRAM | 0x500E+0x01 | 0x1 | map unit: x | Map column of the unit. | u8 | confirmed |
| cartridge SRAM | 0x500E+0x02 | 0x1 | map unit: y | Map row of the unit (0xFF = not yet deployed). | u8 | confirmed |
| cartridge SRAM | 0x500E+0x03 | 0x1 | map unit: pilot | Pilot character id; matches the id in the character list for all four piloted units. The pilotless ship holds 0x04. | u8 | likely |
| cartridge SRAM | 0x500E+0x04 | 0x1 | map unit: field 04 | Unknown purpose. 0-4 on player units; 5 or 6 by enemy type. | u8 | unknown |
| cartridge SRAM | 0x500E+0x05 | 0x1 | map unit: field 05 | Unknown purpose (observed 1, 2, 4). | u8 | unknown |
| cartridge SRAM | 0x500E+0x06 | 0x1 | map unit: field 06 | Unknown purpose (observed 3, 4). | u8 | unknown |
| cartridge SRAM | 0x500E+0x07 | 0x1 | map unit: spawn flags | Flag bits from the spawn data (bit 7 and bit 6). Observed 0x00, 0x80, 0xC0. | bitflags | likely |
| cartridge SRAM | 0x500E+0x08 | 0x1 | map unit: field 08 | Unknown purpose. 1 on most units; rose to 3 then 2 on units that fought. | u8 | unknown |
| cartridge SRAM | 0x500E+0x09 | 0x1 | map unit: field 09 | Unknown purpose; always 0 observed. | u8 | unknown |
| cartridge SRAM | 0x500E+0x0A | 0x1 | map unit: link 0A | Unit link, probably the formation leader: usually the unit's own id; stacked enemies shared one id which moved to a survivor after a death; the ship holds group id 0x33. | u8 | guessed |
| cartridge SRAM | 0x500E+0x0B | 0x2 | map unit: fields 0B-0C | Unknown purpose; 0 except 06 08 on one damaged enemy. | bytes | unknown |
| cartridge SRAM | 0x500E+0x0D | 0x3 | map unit: reserved | Unknown purpose; always 0 observed. | zero | unknown |
| cartridge SRAM | 0x500E+0x10 | 0x4 | map unit: ammo | Remaining shots for the unit's four weapon slots. 0xFF = unlimited shots, 0x00 = no weapon. | u8[4] | confirmed |
| cartridge SRAM | 0x500E+0x14 | 0x2 | map unit: reserved | Unknown purpose; always 0 observed. | zero | unknown |
| cartridge SRAM | 0x500E+0x16 | 0x1 | map unit: field 16 | Unknown purpose; 0 except 1 on the unit that fought first (a later kill did not raise it). | u8 | unknown |
| cartridge SRAM | 0x500E+0x17 | 0x3 | map unit: reserved | Unknown purpose; always 0 observed. | zero | unknown |
| cartridge SRAM | 0x500E+0x1A | 0x1 | map unit: move range | Probably the unit's movement range: fixed per unit (players 7-10, enemies 5). | u8 | guessed |
| cartridge SRAM | 0x500E+0x1B | 0x2 | map unit: reserved | Unknown purpose; always 0 observed. | zero | unknown |
| cartridge SRAM | 0x500E+0x1D | 0x2 | map unit: HP | Current hit points. | u16le | confirmed |
| cartridge SRAM | 0x500E+0x1F | 0x2 | map unit: status flags | Bit 15 = free record; bit 14 = deployed; bit 12 is memory-only and cleared on save; bit 3 = destroyed; bit 1 = enemy side. Bits 0, 2, 6, 7, 13 meanings unidentified. | bitflags | likely |
| cartridge SRAM | 0x500E+0x21 | 0x2 | map unit: flags 2 | Unknown second flag word: bit 15 set for some unit types at spawn; bit 4 seen on units that fought, bit 5 on one enemy. | bitflags | unknown |
| cartridge SRAM | 0x500E+0x23 | 0x2 | map unit: last damage | Damage taken in the last battle (overwritten each fight, not a running total). | u16le | likely |
| cartridge SRAM | 0x500E+0x25 | 0x2 | map unit: field 25 | Unknown purpose; 0 except on three enemies (rose when one died). | u16le | unknown |
| cartridge SRAM | 0x500E+0x27 | 0x2 | map unit: field 27 | Unknown purpose; 0 except 103/264/265 on three enemies. | u16le | unknown |
| cartridge SRAM | 0x500E+0x29 | 0x1 | map unit: field 29 | Unknown purpose; 0 except 1 (4 after death) on three enemies. | u8 | unknown |
| cartridge SRAM | 0x500E+0x2A | 0x1 | map unit: reserved | Unknown purpose; always 0 observed. | zero | unknown |
| cartridge SRAM | 0x500E+0x2B | 0x2 | map unit: field 2B | Unknown purpose; 0 except 0x47 on one enemy. | u16le | unknown |
| cartridge SRAM | 0x500E+0x2D | 0x2 | map unit: reserved | Unknown purpose; always 0 observed. | zero | unknown |
| cartridge SRAM | 0x500E+0x2F | 0x2 | map unit: link index | Link to the unit's data: with kind 0 the entry number in the owned-unit table, with kind 1 the number of a fixed unit data record. | u16le | confirmed |
| cartridge SRAM | 0x500E+0x31 | 0x2 | map unit: link kind | 0 = player's own unit, 1 = fixed data unit. | u16le | confirmed |
| cartridge SRAM | 0x5B9C+0x0 | 0x1 | owned unit: kind | Unit kind id. | u8 | confirmed |
| cartridge SRAM | 0x5B9C+0x1 | 0x1 | owned unit: level | Unit level, 1 to 30. | u8 | confirmed |
| cartridge SRAM | 0x5B9C+0x2 | 0x1 | owned unit: pilot | Pilot index into the character list, 0xFF = no pilot. | u8 | confirmed |
| cartridge SRAM | 0x5B9C+0x3 | 0x1 | owned unit: status | Bit 7 = kept in reserve (pilot dropped); bit 6 = level counts as base plus the force average. Other bits 0 observed. | bitflags | confirmed |
| cartridge SRAM | 0x5B9C+0x4 | 0x4 | owned unit: experience | Experience points. | u32le | confirmed |
| cartridge SRAM | 0x5D9C | 0x2 | character count | Number of entries used in the character list at 0x5D9E. | u16le | confirmed |
| cartridge SRAM | 0x5D9E+0x0 | 0x1 | character: id | Character id from a fixed table. | u8 | confirmed |
| cartridge SRAM | 0x5D9E+0x1 | 0x1 | character: unit | Assigned owned-unit index, 0xFF = unassigned. | u8 | confirmed |
| cartridge SRAM | 0x5D9E+0x2 | 0x1 | character: group | Owning group id, 0xFF = none. | u8 | likely |
| cartridge SRAM | 0x5F1E+0x0 | 0x1 | group: id | Group id; the lookup key. | u8 | confirmed |
| cartridge SRAM | 0x5F1E+0x1 | 0x1 | group: field 01 | Unknown purpose; set to 4 once at new game. | u8 | unknown |
| cartridge SRAM | 0x5F1E+0x2 | 0x1 | group: members | Member count. | u8 | confirmed |
| cartridge SRAM | 0x5F1E+0x3 | 0x1 | group: ship | Mothership owned-unit index, 0xFF = none. | u8 | confirmed |
| cartridge SRAM | 0x5F1E+0x4 | 0x5 | group: member list | Member character indexes. | bytes | likely |
| cartridge SRAM | 0x5F42 | 0x2c | item stocks | Owned counts of 44 item types. Buying adds one (max about 9), selling removes one. All 0 in saves seen. | u8[44] | likely |
| cartridge SRAM | 0x5F6E | 0x60 | progress flags | Probably story/event flags (768 bits); one bit flipped after a story kill. One bit feeds the file summary. | bitflags | likely |
| cartridge SRAM | 0x5FCE | 0x1 | group count | Number of groups used at 0x5F1E (0-4). | u8 | confirmed |
| cartridge SRAM | 0x5FCF | 0x1 | map view X | Left edge of the visible part of the battle map. | u8 | likely |
| cartridge SRAM | 0x5FD0 | 0x1 | map view Y | Top edge of the visible part of the battle map. | u8 | likely |
| cartridge SRAM | 0x5FD1 | 0x1 | cursor X | Map cursor column. | u8 | likely |
| cartridge SRAM | 0x5FD2 | 0x1 | cursor Y | Map cursor row. | u8 | likely |
| cartridge SRAM | 0x5FD3 | 0x1 | list C count | Number of entries used in the list at 0x5FD4 (max 15). | u8 | likely |
| cartridge SRAM | 0x5FD4 | 0xf | list C | Up to 15 one-byte ids; buying a pilot removes one. Empty in all saves. Possibly the shop pilot roster. | u8[15] | guessed |
| cartridge SRAM | 0x5FE3 | 0x4 | stage earnings | Per-stage supply earnings, added to supply points at the end of a stage. Computed at map setup in versus-style play; always 0 in story play. | u32le | likely |
| cartridge SRAM | 0x5FE7 | 0x2 | force average level | Ceiling of the average level of deployed units. Used to set the level of new and extra units. | u16le | confirmed |
| cartridge SRAM | 0x5FE9 | 0x1 | cleared-game mark | Set when the game has been cleared and a new game started from cleared data; the load list shows an extra mark. | u8 | likely |
| cartridge SRAM | 0x5FEA | 0x1 | scenario mode | Mode byte: 0 story, 1 link battle, 2 forced for a special stage; when nonzero the load list shows a fixed title instead of the stage name. | u8 | likely |
| cartridge SRAM | 0x5FEB | 0x10 | entry name | Name-entry buffer (16 characters), default "##" when no name was entered. | bytes | likely |
| cartridge SRAM | 0x5FFB | 0x3 | unused | Not written; zero (the file is cleared before writing). | zero | confirmed |
| cartridge SRAM | 0x5FFE | 0x2 | check value | CRC-16 (reflected, start 0xFFFF, result inverted: CRC-16/X-25) over the 0xFFC bytes 0x5002-0x5FFD (the marker is not included). Bad value = NO DATA. | u16le | confirmed |
| cartridge SRAM | 0x6000 | 0x1000 | file 2 | Second save file, same layout as 0x5000-0x5FFF. | slot | confirmed |
| cartridge SRAM | 0x7000 | 0x1000 | file 3 | Third save file, same layout. | slot | confirmed |
| cartridge SRAM | +0x000 (turn 0 files) | 0x7fe | between-stage layout | When the turn byte is 0 the file holds the same values in a short layout without map units: header +0..+0xD, owned units +0x0E, characters +0x20E, groups +0x390, stocks +0x3B4, flags +0x3E0, group count +0x440, view/cursor +0x441..+0x444, list C +0x445, earnings +0x455, average +0x459, cleared +0x45B, mode +0x45C, name +0x45D. | records | likely |
| cartridge SRAM | +0x7FE (turn 0 files) | 0x2 | between-stage check value | CRC-16/X-25 over +0x002..+0x7FD of the short copy. The short copy is written twice, at +0x000 and +0x800; loading uses the second copy if the first fails its check. | u16le | likely |
| built-in EEPROM | 0x0000 | 0x80 | not used | The game does not save to the console's internal memory. | - | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x15000-15fff | 4096 | save_file_1 | save/load code 8000:bd26-8000:c61b; CRC recomputed on every valid file | 8000:bd26,8000:c00c |
| SRAM window 0x15ffe | 2 | save_crc16 | recomputed on all valid files; boot re-reads this range | 8000:bd26,8000:c00c |

## Game code that changes saved values (58)

| Address | Name | Updates |
|---|---|---|
| 8000:b19a | save_menu | picks a file,  confirms overwrite,  writes,  shows saved dialog |
| 8000:b0cc | save_menu_entry | work 0x1ae8=1,  runs save_menu |
| 8000:bcdd | save_write_file | chooses layout by battle_turn; turn 0 writes two short copies |
| 8000:bd26 | save_write_battle | save file 0x1000: clear,  magic ST,  header,  all blocks,  CRC,  magic GV |
| 8000:c00c | save_write_short | 0x800 short copy + CRC at +0x7fe |
| 7000:1b52 | crc16_x25 | returns CRC-16/X-25 of AX..AX+CX (table ROM 0x371b98) |
| 8000:b76e | save_load_file | dispatch by turn byte; short falls back to +0x800 copy |
| 8000:b7c3 | save_load_battle | restores battle fields,  index->pointer convert,  id lookup,  mode=2 if stage 0x1b |
| 8000:bab6 | save_load_short | restores short layout |
| 8000:c2d8 | save_file_summary | reads stage/turn/supply/mode/mark/flag-bit per file for the list |
| 8000:b4dd | save_list_draw_entry | prints stage name,  supply value,  turn / NO DATA / cleared mark |
| 8000:ae80 | load_menu | file select for continue / link |
| 8000:c41c | save_file_valid | magic + CRC check by layout |
| 8000:c61b | save_link_export | copies a valid file to SRAM 0x3000 (link menu) |
| 7000:041c | new_game_init | clears counts/supply/turn/stocks/groups; stage=1; ship unit; group 0x33 |
| 7000:0a0f | battle_turn_loop | battle_turn +1 (cap 99); also 7000:0b71,  7000:0c68 |
| a000:3ba3 | shop_menu | supply +/- price (cap 999999); units/pilots/items in/out |
| 7000:bb5d | owned_unit_alloc | owned_unit_count +1,  returns next 0x10f3a entry |
| 7000:bc32 | owned_unit_new | alloc + kind/level/pilot=FF/status/exp init |
| 7000:4b5e | group_add | group_count +1 (max 4),  fills 0x12c58 entry |
| 7000:4be1 | group_remove | removes group by id,  shifts table |
| 7000:de21 | char_add | character_count +1,  fills 0x11b1a entry from ROM table |
| 7000:df08 | char_remove_by_id | removes pilot by id (prefers unassigned) |
| 7000:df96 | char_remove_entry | removes pilot entry,  fixes unit/group links |
| 7000:e143 | stock_add | item stock +1 (cap 9) |
| 7000:e17d | listc_add | appends id (max 15) |
| 7000:e1aa | listc_remove | removes id (swap-with-last) |
| 7000:596b | map_spawn_table | spawns units from table,  adds per-unit value to 0x0408 |
| 7000:5672 | map_setup_mode2 | versus map setup; stage_earn=(sum+3)/4 |
| 7000:9d4d | unit_link_to_index | RAM pointer -> save index (fixed-unit path) |
| 7000:9d94 | unit_index_to_link | save index -> RAM pointer (fixed-unit path) |
| 7000:9c13 | stage_unit_table | stage -> fixed-unit table pointer (ROM bank) |
| 7000:9c56 | map_setup | clears occupancy,  avg_level,  mode dispatch,  places units |
| 7000:cd3f | flag_bit_test | bit N of flag block (summary uses bit 726) |
| 7000:05cc | stage_main | stage setup + main loop; clears listc/earn/bonus,  turn 1..0 |
| 4000:2e63 | title_menu | title screen paths incl. cleared-game mark set |
| 4000:3320 | link_battle_setup | link entry; scenario_mode=1 |
| 4000:3940 | stage_progress | stage progression (after link setup) |
| 7000:1a6b | far_copy_words | far word block copy |
| 7000:1a50 | far_copy_bytes | far byte block copy |
| 7000:1a98 | far_fill_words | far word block fill |
| 8000:b75a | stage_number_text | stage-number string for list row |
| a000:d44e | confirm_dialog | yes/no dialog,  nonzero = yes |
| 7000:27da | map_unit_spawn | fills a map record (pos/pilot/hp/ammo/flags/link),  maybe new group |
| 7000:2ec5 | map_record_alloc | first free record,  fill,  set id,  clear bit15 |
| 7000:5baf | links_reconcile | repairs pilot&lt;->unit and member&lt;->group links |
| 7000:b5bd | owned_ptr_to_index | owned entry pointer -> index (or FF) |
| 7000:bac6 | owned_find | free entry matching unit signature |
| 7000:2f4a | reinforce_level | new owned level = spec + avg_level |
| 7000:bcf8 | effective_level | level + avg_level when status bit6 (clamp 1-30) |
| a000:dfdf | avg_deployed_level | ceiling of average deployed-unit level |
| a000:f42f | results_screen_a | stage income incl. bonuses to supply (cap); exp shares to units |
| a000:f569 | results_screen_b | stage income incl. bonuses to supply (cap); exp shares to units |
| 7000:e1f5 | name_entry | name-entry screen for 0x1b04 buffer |
| 7000:029e | defaults_init | resets mode/stage/cleared/mark,  name "##",  view/cursor |
| 7000:bd42 | owned_set_level | owned+1 = clamp(value, 1, 30) |
| 7000:ba3f | owned_init_value | initial owned+4 from table by index |
| 7000:39c1 | listc_fill | adds an id to list C |
