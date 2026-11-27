---
id: romancing-saga-save-map
title: "Romancing SaGa — Save map"
sidebar_label: "Save map"
slug: /titles/romancing-saga-save-map
---

# Romancing SaGa: save map

Part of [Romancing SaGa](/titles/romancing-saga#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/romancing-saga/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/romancing-saga/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/romancing-saga/romancing-saga.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: map_state_e05 (field 48), 10 to 0, only with a later build (not released yet). Give it as `--value` `0`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (65 fields, 34 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x10 | unused head | Not used; stays zero | - | confirmed |
| cartridge SRAM | 0x0010 | 0x10 | signature | Text ROMASAGA-R-1.0.0; checked at power-on, and if it does not match the whole save area is wiped and re-formatted | ascii | confirmed |
| cartridge SRAM | 0x0020 | 0x1 | last slot | Number of the slot last saved or loaded (0-3); the save/load list opens with the cursor on it | u8 | confirmed |
| cartridge SRAM | 0x0021 | 0x1 | pad 21 | Filler, left as 0xCC by the format | - | confirmed |
| cartridge SRAM | 0x0022 | 0x2 | slot1 checksum | Check value of slot 1: 16-bit sum of all 0xEAC bytes of the slot | u16le | confirmed |
| cartridge SRAM | 0x0024 | 0x1 | slot1 used | 1 when slot 1 holds a save, 0 when empty | u8 | confirmed |
| cartridge SRAM | 0x0025 | 0x1 | pad 25 | Filler, 0xCC | - | confirmed |
| cartridge SRAM | 0x0026 | 0x2 | slot2 checksum | Check value of slot 2: 16-bit sum of all 0xEAC bytes of the slot | u16le | confirmed |
| cartridge SRAM | 0x0028 | 0x1 | slot2 used | 1 when slot 2 holds a save, 0 when empty | u8 | confirmed |
| cartridge SRAM | 0x0029 | 0x1 | pad 29 | Filler, 0xCC | - | confirmed |
| cartridge SRAM | 0x002a | 0x2 | slot3 checksum | Check value of slot 3: 16-bit sum of all 0xEAC bytes of the slot | u16le | confirmed |
| cartridge SRAM | 0x002c | 0x1 | slot3 used | 1 when slot 3 holds a save, 0 when empty | u8 | confirmed |
| cartridge SRAM | 0x002d | 0x1 | pad 2d | Filler, 0xCC | - | confirmed |
| cartridge SRAM | 0x002e | 0x2 | slot4 checksum | Check value of slot 4: 16-bit sum of all 0xEAC bytes of the slot | u16le | confirmed |
| cartridge SRAM | 0x0030 | 0x1 | slot4 used | 1 when slot 4 holds a save, 0 when empty | u8 | confirmed |
| cartridge SRAM | 0x0031 | 0x1 | pad 31 | Filler, 0xCC | - | confirmed |
| cartridge SRAM | 0x0032 | 0xe | pad 32 | Filler between the slot table and slot 1, 0xCC | - | confirmed |
| cartridge SRAM | 0x0040 | 0x3ab0 | slots | Four save slots of 0xEAC bytes; slot n (n=1..4) at 0x40 + (n-1)*0xEAC. Each slot is a straight copy of the game state block kept in work RAM at 0xC60E-0xD4B9. Rows below give the layout using slot 1 (add 0xEAC per further slot) | struct[4] | confirmed |
| cartridge SRAM | 0x0040 | 0x4 | y assign | Custom Y-button functions for Y1-Y4, values 1-8 (1 menu, 2 items, 3 save, 4 reorder, 5 settings, 6 status, 7 map display, 8 map move); used when the Y layout is custom; defaults 7,8,1,6 | u8[4] | confirmed |
| cartridge SRAM | 0x0044 | 0x6 | options b | Small per-index value table read/written by index (purpose not identified); all zero | u8[6] | guessed |
| cartridge SRAM | 0x004a | 0x1 | opt sound | Sound output: 0 stereo, 1 mono | u8 | confirmed |
| cartridge SRAM | 0x004b | 0x1 | opt b button | B-button walking speed: 0 normal, 1 fast | u8 | confirmed |
| cartridge SRAM | 0x004c | 0x1 | opt y layout | Y-button layout: 0 default assignments, 1 custom (the y_assign values) | u8 | confirmed |
| cartridge SRAM | 0x004d | 0x13 | unknown 0d | Not identified; all zero in every save | ? | guessed |
| cartridge SRAM | 0x0060 | 0x288 | party | Up to 6 party members, records of 0x6C bytes (member n at slot offset 0x20 + n*0x6C); unused records are zero. Record layout in the rows below (member 1) | struct[6] | confirmed |
| cartridge SRAM | 0x0060 | 0xa | m1 name | Character name, up to 8 letters in the game 1-byte character set, padded with 0xFF (roster copies from ROM show 00 00 in the last 2 bytes instead). Only 8 letters decoded so far (e.g. the hero reads fully); others show as placeholders | game charset | confirmed |
| cartridge SRAM | 0x006a | 0x1 | m1 char id | Character number (which character this record is); the load list draws the portrait from it | u8 | likely |
| cartridge SRAM | 0x006b | 0x1 | m1 flags b | Flag bits (0x00/0x40/0x80/0xC0 seen) | bitflags | guessed |
| cartridge SRAM | 0x006c | 0x2 | m1 flags | Status flag word; bit 0x4000 is shown as a marker in the load list | bitflags | likely |
| cartridge SRAM | 0x006e | 0x2 | m1 hp | Current HP | u16le | confirmed |
| cartridge SRAM | 0x0070 | 0x2 | m1 hp max | Maximum HP | u16le | confirmed |
| cartridge SRAM | 0x0072 | 0x4 | m1 unknown 12 | Not identified (small values, differ per character) | ? | guessed |
| cartridge SRAM | 0x0076 | 0x8 | m1 stats base | Eight base attributes in creation-screen order: strength, vitality, dexterity, agility, intelligence, spirit, love, charm | u8[8] | confirmed |
| cartridge SRAM | 0x007e | 0x8 | m1 stats cur | Eight current attributes (same order; restored from the base values) | u8[8] | likely |
| cartridge SRAM | 0x0086 | 0x1f | m1 unknown 26 | Not identified (zero for normal characters; the record holding character 28 carries data here) | ? | guessed |
| cartridge SRAM | 0x00a5 | 0x18 | m1 equipment | Equipment / carried items as item numbers (0xFFFF = empty); exact slot and count layout not identified | u16le[12] | guessed |
| cartridge SRAM | 0x00bd | 0x9 | m1 unknown 5d | Not identified: six 0xFF bytes, two zero bytes (10 10 / 0A 0A on two characters), one count-like byte | ? | guessed |
| cartridge SRAM | 0x00c6 | 0x6 | m1 tail 66 | Not identified per-character values (first 2 bytes vary, rest usually zero); cleared to 0 by the restore routine yet nonzero in saves | ? | guessed |
| cartridge SRAM | 0x02e8 | 0xa20 | roster | 24 records of the other characters, same 0x6C-byte layout as a party member (name, number, HP, attributes, equipment); index 19 is empty, index 18 holds character 28, indices 22-23 hold characters 29-30 | struct[24] | likely |
| cartridge SRAM | 0x0d08 | 0x6 | party order | Formation number of each party member (smallest free number given to a new member) | u8[6] | likely |
| cartridge SRAM | 0x0d0e | 0x2 | gold | Money, capped at 9999 | u16le | confirmed |
| cartridge SRAM | 0x0d10 | 0x1 | jewels | Jewels, capped at 199 | u8 | likely |
| cartridge SRAM | 0x0d11 | 0x2 | map id | Current map number; the load list turns it into the place name through a ROM table | u16le | confirmed |
| cartridge SRAM | 0x0d13 | 0x1 | pos x | Player map X position | u8 | likely |
| cartridge SRAM | 0x0d14 | 0x1 | pos y | Player map Y position | u8 | likely |
| cartridge SRAM | 0x0d15 | 0x10 | unknown cd5 | Not identified; zero | ? | guessed |
| cartridge SRAM | 0x0d25 | 0x80 | bag | Item bag: 64 item numbers (0xFFFF = empty) | u16le[64] | likely |
| cartridge SRAM | 0x0da5 | 0xa0 | event flags | Event / progress flag bits (bit 0x40 of slot offset 0xD7A is shown in the load list) | bitflags | likely |
| cartridge SRAM | 0x0e45 | 0x2 | map state e05 | Map state word copied from live memory | u16le | likely |
| cartridge SRAM | 0x0e47 | 0x2 | map state e07 | Two map state bytes copied from live memory | u8[2] | likely |
| cartridge SRAM | 0x0e49 | 0x1 | unknown e09 | Not identified | ? | guessed |
| cartridge SRAM | 0x0e4a | 0x1 | msg speed | Battle-message speed 0-9, default 5 | u8 | confirmed |
| cartridge SRAM | 0x0e4b | 0x4 | unknown e0b | Not identified | ? | guessed |
| cartridge SRAM | 0x0e4f | 0x5d | map objects | 31 map object records of 3 bytes (taken from the live object table, stride 0x7B, bytes +54/+56/+59) | u8[31][3] | likely |
| cartridge SRAM | 0x0eac | 0x1 | unknown e6c | Not identified | ? | guessed |
| cartridge SRAM | 0x0ead | 0x1 | facing | Player facing direction copied from live memory (value 145 in the saves; low bits may hold the direction) | u8 | likely |
| cartridge SRAM | 0x0eae | 0x17 | unknown e6e | Not identified | ? | guessed |
| cartridge SRAM | 0x0ec5 | 0x1 | party count | Number of party members (max 6) | u8 | confirmed |
| cartridge SRAM | 0x0ec6 | 0x4 | play time | Play time in frames (75 per second), capped at 26,999,999 (about 99:59:59) | u32le | confirmed |
| cartridge SRAM | 0x0eca | 0x1 | unknown e8a | Not identified | ? | guessed |
| cartridge SRAM | 0x0ecb | 0x1 | map state e8b | Map state byte copied from live memory | u8 | likely |
| cartridge SRAM | 0x0ecc | 0x1f | map object state | 31 bytes, one per map object (object table +5A) | u8[31] | likely |
| cartridge SRAM | 0x0eeb | 0x1 | unknown eab | Last byte of the slot; not identified | ? | guessed |
| cartridge SRAM | 0x3af0 | 0x510 | tail | Not part of the save; zero (the format stops at 0x3AEE) | - | confirmed |
| cartridge SRAM | 0x4000 | 0x4000 | work area | Not save data: the game uses this half of the cartridge RAM as extra working memory (map buffers etc.); it changes during play without saving and is never checksummed | - | confirmed |

## Saved fields (4)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10010 | 0x10 | sram_signature | code c000:1257 (check), c000:1296 (format); appears after formatting | c000:1296 |
| SRAM window 0x10020 | 1 | sram_last_slot | code c000:034f, c000:03f1, c000:0408; list reopens on last slot (observed) | c000:02d2,c000:036f |
| SRAM window 0x10022 | 0x10 | sram_slot_table | code c000:02d2 write, c000:12e7/c000:036f check; recomputed on 3 saved slots | c000:02d2,c000:135b,c000:1296 |
| SRAM window 0x10040 | 0x3ab0 | sram_slots | code c000:02d2 (rep movsb), c000:036f; RAM capture equals slot except play time | c000:02d2 |

## Game code that changes saved values (40)

| Address | Name | Updates |
|---|---|---|
| c000:02d2 | save_slot | sram_slots, sram_slot_table, sram_last_slot |
| c000:036f | load_slot | game_state, sram_last_slot |
| c000:1257 | boot_check_save | sram_slots, sram_slot_table, sram_signature |
| c000:12e7 | slot_sum_ok | - |
| c000:135b | erase_slot | sram_slots, sram_slot_table |
| c000:0428 | slot_summary | (out struct) |
| c000:0417 | slot_used | - |
| c000:0408 | last_slot | - |
| c000:0fa7 | slot_table_ptr | - |
| c000:05f2 | misc_ptr | - |
| c000:0595 | party_ptr | - |
| c000:05b4 | roster_ptr | - |
| c000:13b6 | roster_remap | - |
| c000:05ff | add_gold | gold |
| c000:0625 | add_party_member | party_count, party_order, party_records |
| c000:075f | copy_member | party_records |
| c000:0f3d | tick_play_time | play_time, play_time_last_tick |
| c000:0d2f | post_load_sync | load_mode_flag, play_time_last_tick |
| c000:0d16 | set_y_assign | y_assign |
| c000:0d4b | get_option_b | - |
| c000:0d63 | set_option_b | option_b_table |
| c000:0dab | set_sound | opt_sound, sound_mode_live |
| c000:0ddf | set_b_button | opt_b_button |
| c000:0e03 | set_y_layout | opt_y_layout |
| c000:0d7b | set_msg_speed | msg_speed |
| c000:11d4 | bag_init | bag |
| c000:11ee | bag_store | bag |
| c000:13c5 | restore_stats | stat_cur, tail_66 |
| e000:04e1 | store_map_state | saved_map_id, saved_pos, saved_facing, saved_map_* |
| e000:056a | restore_map_state | cur_map_id, cur_pos, facing, live map bytes |
| e000:08ca | map_place_index | - |
| c000:14a0 | banked_string | - |
| e000:6d37 | battle_reward | gold, jewels |
| f000:1cbc | frame_tick | frame_counter |
| a000:122c | menu_save_confirm | (via save_slot) |
| a000:0f99 | menu_load_confirm | (via load_slot) |
| a000:70f1 | fill_slot_summaries | (menu structs) |
| c000:0e27 | sound_play | (sound hw) |
| a000:02ba | menu_report | (menu state?) |
| 8000:26eb | map_enter_setup | (map runtime?) |
