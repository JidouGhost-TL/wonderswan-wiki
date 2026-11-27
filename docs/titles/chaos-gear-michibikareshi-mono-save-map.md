---
id: chaos-gear-michibikareshi-mono-save-map
title: "Chaos Gear: Michibikareshi Mono — Save map"
sidebar_label: "Save map"
slug: /titles/chaos-gear-michibikareshi-mono-save-map
---

# Chaos Gear: Michibikareshi Mono: save map

Part of [Chaos Gear: Michibikareshi Mono](/titles/chaos-gear-michibikareshi-mono#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/chaos-gear-michibikareshi-mono/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/chaos-gear-michibikareshi-mono/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/chaos-gear-michibikareshi-mono/chaos-gear-michibikareshi-mono.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: phase (field 24), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (93 fields, 42 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x10 | magic | Save signature "CHAOS GEAR V1.00"; power-on wipes the save area when it mismatches | ascii | confirmed |
| cartridge SRAM | 0x0010 | 1 | save present | 1 once the game has saved, 0 in a fresh/wiped area | u8 | confirmed |
| cartridge SRAM | 0x0011 | 2 | army count | Number of army records in use (4 in the verified save) | u16le | confirmed |
| cartridge SRAM | 0x0013 | 0x954 | army records | 12 records of 199 bytes (0xC7), one per army/town on the campaign map; record n at 0x0013+n*0xC7 | struct[12] | confirmed |
| cartridge SRAM | 0x0013+n*0xC7 | 1 | army flags | Record flags. Bit 3 = skip in turn order; bits 0-1 = side (2 = player army, 3 = opponent army, 1 = town/neutral); bit 2 set on armies, clear on towns | bitflags | likely |
| cartridge SRAM | 0x0014+n*0xC7 | 2 | army x | Map X of the army, 0x180 units per tile | u16le | confirmed |
| cartridge SRAM | 0x0016+n*0xC7 | 2 | army y | Map Y of the army, 0x180 units per tile | u16le | confirmed |
| cartridge SRAM | 0x0018+n*0xC7 | 1 | army byte 05 | Unknown byte (0 in all records) | u8 | unknown |
| cartridge SRAM | 0x0019+n*0xC7 | 2 | army word 06 | Unknown word (0 in the player army, 0x190 in the enemy army; zeroed by the player-army init) | u16le | unknown |
| cartridge SRAM | 0x001B+n*0xC7 | 2 | army bytes 08 | Unknown (0) | u8[2] | unknown |
| cartridge SRAM | 0x001D+n*0xC7 | 1 | army byte 0A | Unknown init byte (1 in player army, 5 in enemy army) | u8 | unknown |
| cartridge SRAM | 0x001E+n*0xC7 | 1 | army byte 0B | Unknown init byte (5 in player army, 0 in enemy army) | u8 | unknown |
| cartridge SRAM | 0x001F+n*0xC7 | 6 | army reserved 0C | Reserved, zeroed when a player army is created | u8[6] | guessed |
| cartridge SRAM | 0x0025+n*0xC7 | 5 | army pos0 | Position slot 0: present flag + map x/y (mirrors the army position) | u8,u16le,u16le | confirmed |
| cartridge SRAM | 0x002A+n*0xC7 | 6 | army unknown 17 | Unknown 6 bytes (only +0x19 is 1, set at init) | u8[6] | unknown |
| cartridge SRAM | 0x0030+n*0xC7 | 4 | army hp0 | Leader strength pair, e.g. 50/50 and 70/70 (order of the two halves unknown) | u16le x2 | likely |
| cartridge SRAM | 0x0034+n*0xC7 | 6 | army unknown 21 | Unknown (0) | u8[6] | unknown |
| cartridge SRAM | 0x003A+n*0xC7 | 13 | army member0 | First unit member: present flag, unit id, HP pair, 6 tail bytes (player: id 0xEB, 50/50) | member13 | confirmed |
| cartridge SRAM | 0x0047+n*0xC7 | 5 | army pos1 | Position slot 1: present flag + map x/y | u8,u16le,u16le | confirmed |
| cartridge SRAM | 0x004C+n*0xC7 | 6 | army unknown 39 | Unknown 6 bytes | u8[6] | unknown |
| cartridge SRAM | 0x0052+n*0xC7 | 4 | army hp1 | Second leader strength pair (0 unless slot 1 is active; 320/320 in the enemy army) | u16le x2 | likely |
| cartridge SRAM | 0x0056+n*0xC7 | 6 | army unknown 43 | Unknown (0) | u8[6] | unknown |
| cartridge SRAM | 0x005C+n*0xC7 | 52 | army members1 4 | Four unit members, same 13-byte layout (enemy: 4x id 0xD7, 80/80; empty when slot 1 inactive) | member13[4] | likely |
| cartridge SRAM | 0x0090+n*0xC7 | 5 | army pos2 | Position slot 2: present flag + map x/y | u8,u16le,u16le | confirmed |
| cartridge SRAM | 0x0095+n*0xC7 | 6 | army unknown 82 | Unknown 6 bytes | u8[6] | unknown |
| cartridge SRAM | 0x009B+n*0xC7 | 4 | army hp2 | Third leader strength pair (0 unless slot 2 is active; 160/160 in the enemy army) | u16le x2 | likely |
| cartridge SRAM | 0x009F+n*0xC7 | 6 | army unknown 8C | Unknown (0) | u8[6] | unknown |
| cartridge SRAM | 0x00A5+n*0xC7 | 52 | army members5 8 | Four unit members, same 13-byte layout (enemy: 4x id 0xDA, 40/40; empty when slot 2 inactive) | member13[4] | likely |
| cartridge SRAM | 0x00D8+n*0xC7 | 1 | army link id | Linked entity id, 0 = none (the enemy army links 0x81, the table-B record on its tile) | u8 | likely |
| cartridge SRAM | 0x0013+member | 1 | member present | 1 = member slot filled | u8 | confirmed |
| cartridge SRAM | 0x0013+member | 2 | member unit id | Unit type id (0xEB/0xEF leaders, 0xD7/0xDA troops, 0x77/0x41 entity units) | u16le | confirmed |
| cartridge SRAM | 0x0013+member | 2 | member hp max | Maximum HP (the heal loop clamps to this) | u16le | likely |
| cartridge SRAM | 0x0013+member | 2 | member hp cur | Current HP (the heal loop grows this) | u16le | likely |
| cartridge SRAM | 0x0013+member | 6 | member tail | Unknown tail bytes (a counter at +3 of the tail: 10 for the starting unit, 2 for enemy troops) | u8[6] | unknown |
| cartridge SRAM | 0x0967 | 0xAC0 | table a | 32 records of 86 bytes (0x56); entity ids 0x01-0x3F index these (all empty in the verified save) | struct[32] | confirmed |
| cartridge SRAM | 0x1427 | 0xAC0 | table b | 32 records of 86 bytes; entity ids 0x81-0xBF index these (record 0 used in the verified save) | struct[32] | confirmed |
| cartridge SRAM | table+0 | 1 | entity flags | Record flags; bit 0 = record in use | bitflags | likely |
| cartridge SRAM | table+1 | 2 | entity x | Map X, 0x180 units per tile | u16le | confirmed |
| cartridge SRAM | table+3 | 2 | entity y | Map Y, 0x180 units per tile | u16le | confirmed |
| cartridge SRAM | table+5 | 1 | entity flags2 | Status bits (bit 3 and bits 0x23 tested during turn processing) | bitflags | likely |
| cartridge SRAM | table+6 | 1 | entity byte 06 | Unknown (3 in the used record) | u8 | unknown |
| cartridge SRAM | table+7 | 1 | entity member count | Number of filled unit members (3 in the used record) | u8 | confirmed |
| cartridge SRAM | table+8 | 1 | entity byte 08 | Unknown (2 in the used record) | u8 | unknown |
| cartridge SRAM | table+9 | 1 | entity byte 09 | Unknown (3 in the used record) | u8 | unknown |
| cartridge SRAM | table+0xA | 1 | entity counter 0A | Turn counter, raised to a maximum of 4 | u8 | likely |
| cartridge SRAM | table+0xB | 4 | entity words 0B | Two unknown words (50, 50 in the used record) | u16le x2 | unknown |
| cartridge SRAM | table+0xF | 2 | entity unknown 0F | Unknown (0) | u8[2] | unknown |
| cartridge SRAM | table+0x11 | 2 | entity status 11 | Status word; a nonzero value is handled during turn processing | u16le | likely |
| cartridge SRAM | table+0x13 | 2 | entity unknown 13 | Unknown (0) | u8[2] | unknown |
| cartridge SRAM | table+0x15 | 65 | entity members | Five unit members in the 13-byte layout (only the first member_count are used) | member13[5] | confirmed |
| cartridge SRAM | 0x1EE7 | 8 | flags 4ed7 | Eight flag bytes, all 1 (set when a new game starts; purpose unknown) | u8[8] | unknown |
| cartridge SRAM | 0x1EEF | 2 | player money | Player funds in G, capped at 9999 | u16le | confirmed |
| cartridge SRAM | 0x1EF1 | 1 | player counter 02 | Event counter, decremented by game code | u8 | likely |
| cartridge SRAM | 0x1EF2 | 1 | player counter 03 | Built/town counter (2 in the save; the town screen shows 2/50) | u8 | likely |
| cartridge SRAM | 0x1EF3 | 1 | player byte 04 | Unknown (0) | u8 | unknown |
| cartridge SRAM | 0x1EF4 | 634 | player tech | Per-side table starting with 3-byte entries (index*3); count and range unknown | u8[634] | likely |
| cartridge SRAM | 0x213C | 2 | player word 512C | Unknown word inside the player block tail (0xD7DE, written during the opening) | u16le | unknown |
| cartridge SRAM | 0x216E | 2 | opponent money | Opponent funds in G; set to 100 at chapter start, capped at 9999 | u16le | confirmed |
| cartridge SRAM | 0x2170 | 0x27D | opponent rest | Rest of the opponent side block, same layout as the player block (all zero) | unknown | unknown |
| cartridge SRAM | 0x23ED | 2 | chapter state word 53dd | Chapter progress word (1; cleared at chapter start) | u16le | likely |
| cartridge SRAM | 0x23EF | 2 | chapter state word 53df | Chapter flag word (0; cleared at chapter start) | u16le | likely |
| cartridge SRAM | 0x23F1 | 1 | chapter state byte 53e1 | Chapter flag byte (0; cleared at chapter start) | u8 | likely |
| cartridge SRAM | 0x23F2 | 2 | map size | Field map size minus one: width-1, height-1 (0x11, 0x0B = 18x12 tiles) | u8,u8 | likely |
| cartridge SRAM | 0x23F4 | 216 | map tiles | Field map terrain in chapter 1, one byte per tile row by row (18x12 = 216; longer in later chapters) | u8 grid | confirmed |
| cartridge SRAM | 0x24CC | 0x2D9 | reserved 24cc | Reserved (all zero in chapter 1 except byte_56c7; later chapters' larger maps may extend into it) | unknown | unknown |
| cartridge SRAM | 0x26D7 | 1 | byte 56c7 | Unknown byte (0x10, written during the opening) | u8 | unknown |
| cartridge SRAM | 0x27A5 | 1 | chapter | Current chapter 0-4 (game has 5 chapters; 0xFF = no game in progress) | u8 | confirmed |
| cartridge SRAM | 0x27A6 | 1 | flag 445 | Boot/menu flag: the boot code skips the load path when it is 1, then clears it; nothing sets it directly | u8 | guessed |
| cartridge SRAM | 0x27A7 | 1 | phase | Phase within the chapter (0-5); Continue resumes at this phase | u8 | confirmed |
| cartridge SRAM | 0x27A8 | 1 | param 447 | Last event choice/result id, from event scripts | u8 | likely |
| cartridge SRAM | 0x27A9 | 2 | income effect | Income effect id word: 0xB7 halves opponent income, 0xB9 halves both, 0xBE doubles player income (0xCA also checked) | u16le | confirmed |
| cartridge SRAM | 0x27AB | 2 | mode 44a | Mode word copied from another state word; nonzero selects a branch | u16le | likely |
| cartridge SRAM | 0x27AD | 2 | map width | Field map width in tiles (18; row stride of the tile grid) | u16le | confirmed |
| cartridge SRAM | 0x27AF | 2 | map height | Field map height in tiles (12) | u16le | confirmed |
| cartridge SRAM | 0x27B1 | 2 | scroll x | Map camera X, 0x180 units per tile | u16le | confirmed |
| cartridge SRAM | 0x27B3 | 2 | scroll y | Map camera Y, 0x180 units per tile | u16le | confirmed |
| cartridge SRAM | 0x27B5 | 2 | cell x | Map cell column of the camera (scroll X / 128) | u16le | likely |
| cartridge SRAM | 0x27B7 | 2 | cell y | Map cell row of the camera (scroll Y / 128) | u16le | confirmed |
| cartridge SRAM | 0x27B9 | 2 | bound x | Scroll clamp working value X | u16le | likely |
| cartridge SRAM | 0x27BB | 2 | bound y | Scroll clamp working value Y | u16le | likely |
| cartridge SRAM | 0x27BD | 2 | render cell x | Transient redraw scratch: cell column being drawn (scroll>>7 + offset); the value at save time is incidental (29) | u16le | confirmed |
| cartridge SRAM | 0x27BF | 2 | render cell y | Transient redraw scratch: cell row being drawn (20 in the save) | u16le | confirmed |
| cartridge SRAM | 0x27C1 | 2 | remain x | Remaining X scroll distance (one tile = 0x180, drained to 0) | u16le | confirmed |
| cartridge SRAM | 0x27C3 | 2 | remain y | Remaining Y scroll distance | u16le | confirmed |
| cartridge SRAM | 0x27C5 | 2 | cursor x | Field map cursor X, 0x180 units per tile | u16le | confirmed |
| cartridge SRAM | 0x27C7 | 2 | cursor y | Field map cursor Y, 0x180 units per tile | u16le | confirmed |
| cartridge SRAM | 0x27C9 | 2 | speed x | Horizontal scroll step per frame (0, +32 or -32) | u16le | confirmed |
| cartridge SRAM | 0x27CB | 2 | speed y | Vertical scroll step per frame | u16le | confirmed |
| cartridge SRAM | 0x27CD | 0x82F | unused tail | Unused, always zero, but included in the checksum | zero | confirmed |
| cartridge SRAM | 0x2FFC | 2 | unused gap | Unused, outside the checksum | zero | confirmed |
| cartridge SRAM | 0x2FFE | 2 | checksum | Checksum: 16-bit sum of words 0x0000-0x2FFB, rotated right by (low byte of the sum) bits | u16le | confirmed |
| cartridge SRAM | 0x3000 | 0x5000 | work area | Not part of the save: the live campaign copy (0x3001-0x5794 is what gets saved) plus scratch; 0x3000 is a live flag byte (bit 3 set by one save path, 0 in all observed states) | - | confirmed |
| built-in EEPROM | - | 128 | unused | The game never touches the internal EEPROM (identical bytes in every observed state) | - | confirmed |

## Saved fields (5)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 1000:0000-000f | 16 | sav_magic | code 5000:3180 writes, 5000:311a compares | 5000:3180 |
| 1000:0010 | 1 | sav_present | code 5000:3326 writes 1 | 5000:32fb |
| 1000:0011-27a4 | 10132 | sav_campaign | code 5000:32fb copies in, 5000:3373 copies out | 5000:32fb |
| 1000:27a5-27cc | 40 | sav_iram_state | code 5000:32fb/5000:3373 | 5000:32fb |
| 1000:2ffe | 2 | sav_checksum | code 5000:316e writes, 5000:3136 compares; recomputed on 110 images | 5000:316e |

## Game code that changes saved values (54)

| Address | Name | Updates |
|---|---|---|
| 5000:310c | save_boot_validate | sav_* via 5000:3180 on failure |
| 5000:311a | save_magic_check | - (carry = mismatch) |
| 5000:3136 | save_checksum_check | - (carry = mismatch) |
| 5000:314e | save_checksum_compute | CX = checksum |
| 5000:316e | save_checksum_store | sav_checksum |
| 5000:3180 | save_init_blank | 1000:0000-2ffd zeroed,  magic,  checksum |
| 5000:31a9 | work_clear_3001 | 1000:3001-4400 zeroed |
| 5000:31c1 | save_dialog_setup | dialog boxes |
| 5000:322d | show_save_prompt | dialog (Do you want to save?) |
| 5000:324c | show_saved_message | dialog (Saved.) |
| 5000:3273 | save_menu_prompt | sav_* via 5000:32fb |
| 5000:32b2 | save_menu_from_map | 1000:3000 bit 3,  sav_* via 5000:32fb |
| 5000:32fb | save_write | sav_campaign, sav_iram_state, sav_present, sav_checksum |
| 5000:3342 | save_wait_for_choice | - (waits) |
| 5000:3373 | save_load | work 1000:3001-5794,  0000:0444-046b |
| 4000:3459 | field_menu_save_a | sav_* via 5000:3273 |
| 4000:375e | field_menu_save_b | sav_* via 5000:3273 |
| 4000:e9fa | map_save_entry | sav_* via 5000:32b2 |
| 4000:df3e | save_link_mode_a | sav_* via 5000:32fb |
| 4000:dfe6 | save_link_mode_b | sav_* via 5000:32fb |
| 4000:aa66 | entity_lookup | ES:SI record pointer |
| 4000:aa14 | entity_find_at_cursor | AX = entity id or 0xffff |
| 4000:aa33 | table_scan | AX = id or 0xffff |
| 4000:2f7b | army_init_player | army record (flags, HP, member0, pos0) |
| 4000:2f22 | cursor_to_army | cursor_xy, scroll_xy |
| 4000:6f1a | turn_advance | army_index [0x3ba] |
| 4000:2be4 | funds_add | player_money/opponent_money (cap 9999) |
| 4000:2bb4 | funds_check | carry = cannot afford |
| 4000:2bd2 | funds_sub | side money |
| 4000:2c2b | income_scale | AX/BX amounts |
| 4000:2c4f | income_clear | [0x448], [0x44a] = 0 |
| 4000:b0b3 | income_totals | BP/BX per-side totals (cap 9999) |
| 5000:2059 | funds_event_add | player_money (cap 9999) |
| 5000:2091 | funds_clear | both money words = 0 |
| 5000:9bd0 | chapter_start_funds | player_money,  opponent_money=100,  chapter words |
| 5000:3e44 | map_setup | map_width, height, scroll, render_cell |
| 5000:390e | tile_read | AX = tile |
| 4000:055b | tile_write_town | tile 0x33 at x/y |
| 4000:2fe1 | tile_offset_of_army | SI = 0x53e4+offset |
| 4000:3008 | place_army_marker | tile 0x32 under army [0x3ba] |
| 5000:4fb4 | side_counter_dec | side+2 byte |
| 5000:4fe3 | member_heal | member hp_cur += DX (clamp max) |
| 4000:b926 | side_tech_check | - (branch) |
| 4000:376e | entity_counter_tick | entity+0x0a (saturate 4) |
| 5000:1ff6 | event_set_447_a | [0x447],  event flags |
| 5000:2012 | event_set_447_b | [0x447],  event flags |
| 4000:89b9 | mode_copy_40e | [0x44a] = [0x040e] |
| 4000:878a | mode_branch | - (branch) |
| 5000:3f36 | scroll_key | scroll_speed,  scroll_remain |
| 5000:40d2 | scroll_step | scroll, cursor, remain, speed |
| 5000:3950 | render_cell | render_cell scratch |
| 5000:39f8 | cell_y_track | cell_y ([0x456]) |
| 5000:a20a | fog_clear | fog buffer 1000:5b1d (0x288,  live-only) |
| 4000:4d50 | campaign_boot | chapter/phase flow |
