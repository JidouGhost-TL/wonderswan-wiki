---
id: rockman-exe-n1-battle-save-map
title: "Rockman EXE N1 Battle — Save map"
sidebar_label: "Save map"
slug: /titles/rockman-exe-n1-battle-save-map
---

# Rockman EXE N1 Battle: save map

Part of [Rockman EXE N1 Battle](/titles/rockman-exe-n1-battle#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/rockman-exe-n1-battle/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/rockman-exe-n1-battle/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/rockman-exe-n1-battle/rockman-exe-n1-battle.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: game save: block number (field 8), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Prepared money load results:** In prepared save copies with a valid primary checksum, stored money values 0x7FFF and 0x8000 reached the game's live money field during loading. The corresponding later screen captures displayed “276700Z” and “0Z”.
These tests covered loading and display only. They did not exercise a normal money-changing or saving action, or establish how the display formats these values.

## Save layout (58 fields, 21 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 4096 | unused | Never written by the game; zero in every save | - | confirmed |
| cartridge SRAM | 1000 | 1138 | game save, copy B | Second copy of the game save block (same layout as 2000-2471); written right after copy A and read only when copy A fails its check | block | confirmed |
| cartridge SRAM | 1472 | 2958 | unused | Never written; zero | - | confirmed |
| cartridge SRAM | 2000 | 4 | game save: signature | Letters INTI marking a valid block | ascii | confirmed |
| cartridge SRAM | 2004 | 2 | game save: checksum | 16-bit sum of all payload bytes (200c-2471) | u16le | confirmed |
| cartridge SRAM | 2006 | 2 | game save: payload length | Payload size in bytes, 0x0466; must equal the size the game asks for | u16le | confirmed |
| cartridge SRAM | 2008 | 1 | game save: format byte 1 | Always 01; checked on load | u8 | confirmed |
| cartridge SRAM | 2009 | 1 | game save: format byte 2 | Always 02; written but not checked | u8 | confirmed |
| cartridge SRAM | 200a | 1 | game save: block number | Which save block this is: 00 = game save, 01 = system data block | u8 | confirmed |
| cartridge SRAM | 200b | 1 | game save: valid flag | Always 01; checked on load | u8 | confirmed |
| cartridge SRAM | 200c | 1 | navi value | Value stored with the navi id below; 50 in the played save | u8 | guessed |
| cartridge SRAM | 200d | 1 | navi id | Id of the navi in use; ids 200 and up are navis (200 in the played save) | u8 | likely |
| cartridge SRAM | 200e | 12 | program deck slots | 12 deck slots; each holds the number of the folder entry placed there, FF = empty. Slot 0 is empty; slots 1 and 2 hold the two chips shown on the program deck screen | u8 x12 (FF empty) | confirmed |
| cartridge SRAM | 201a | 60 | chip folder | 30 entries of 2 bytes: chip id, then the deck slot that entry is placed in (FF = none). Empty entries are 00 FF. Played save: cannon, shotgun, cannon, shotgun, mini bomb, sword, recovery 50 (7 chips, as on screen) | u8 pairs x30 | confirmed |
| cartridge SRAM | 2056 | 2 | folder bytes | Cleared to 0 with the folder; 0 in all saves | u8 x2 | unknown |
| cartridge SRAM | 2058 | 1 | unknown | Cleared to 0 at new game | u8 | unknown |
| cartridge SRAM | 2059 | 1 | unknown | Zero in all saves | - | unknown |
| cartridge SRAM | 205a | 249 | chip collection | One byte per chip id 0-248: bit 7 = chip seen (counts toward the Data Library), bits 0-6 = number owned (max 9, max 1 for ids 200 and up). Played save: cannon(1) and shotgun(4) seen x2, mini bomb(16), sword(23), recovery 50(119) seen x1 | bitflags + u7 count | confirmed |
| cartridge SRAM | 2153 | 249 | pack list | Chip ids that have chips in the pack (not in the folder), in id order, rest FF; rebuilt from the pack counts. All FF in played saves (all chips are in the folder) | u8 list (FF end) | likely |
| cartridge SRAM | 224c | 249 | pack counts | Number of each chip id held in the pack | u8 x249 | likely |
| cartridge SRAM | 2345 | 14 | unknown | Zero in all saves; start of a record handled by the routines at 6264:1573-16c7 | - | unknown |
| cartridge SRAM | 2353 | 8 | navi stats record A | Four 16-bit values copied from a record when the game starts; played save = 39, 0, 0, 0 | u16le x4 | guessed |
| cartridge SRAM | 235b | 2 | record A end marker | 0x8000 = not set | u16le | likely |
| cartridge SRAM | 235d | 1 | unknown | Set to 0 at game start | u8 | unknown |
| cartridge SRAM | 235e | 1 | unknown | Set to 1 at game start | u8 | unknown |
| cartridge SRAM | 235f | 78 | unknown | Zero in all saves | - | unknown |
| cartridge SRAM | 23ad | 6 | list 1 | Six-entry list, FF = empty; holds 01 02 03 | u8 list (FF end) | likely |
| cartridge SRAM | 23b3 | 6 | list 2 | Six-entry list, FF = empty; holds 00 | u8 list (FF end) | likely |
| cartridge SRAM | 23b9 | 10 | navi stats record B | Five 16-bit values, 0x8000 = not set; played save = 39, 0, 0, 0, not set (same shape as record A) | u16le x5 | guessed |
| cartridge SRAM | 23c3 | 111 | unknown | Zero in all saves; nearby RAM 0c00:3733 is used as a structure pointer by 2000:c071 | - | unknown |
| cartridge SRAM | 2432 | 2 | best/worst values | Two tracked values: the first keeps the highest of one event value, the second the lowest of another; the second is compared against 29 and 19 for a tiered display | u8 x2 | likely |
| cartridge SRAM | 2434 | 1 | record counter | Counter, capped at 99 | u8 | likely |
| cartridge SRAM | 2435 | 1 | unknown | Zero in all saves | - | unknown |
| cartridge SRAM | 2436 | 4 | record counters | Two counters capped at 999 | u16le x2 | likely |
| cartridge SRAM | 243a | 4 | display bytes | Four bytes used for display: the first picks a glyph (one glyph when 0, else value+0x38); the second keeps the highest of an event value | u8 x4 | likely |
| cartridge SRAM | 243e | 4 | record counters | Four counters capped at 99 | u8 x4 | likely |
| cartridge SRAM | 2442 | 4 | record counters | Four counters capped at 99 | u8 x4 | likely |
| cartridge SRAM | 2446 | 16 | record counters | Eight counters capped at 999, added into the system data records | u16le x8 | likely |
| cartridge SRAM | 2456 | 8 | record totals | Four running totals capped at 9999 | u16le x4 | likely |
| cartridge SRAM | 245e | 2 | money | Money in hundreds of zenny: 30 = 3000z shown on the PET and save screens | u16le (x100 zenny) | confirmed |
| cartridge SRAM | 2460 | 2 | unknown | Played save = 39 (0x27) | u16le | unknown |
| cartridge SRAM | 2462 | 8 | unknown | Zero in all saves | - | unknown |
| cartridge SRAM | 246a | 2 | play time ticks | Play-time tick counter; at 2100 it resets and adds one minute | u16le | confirmed |
| cartridge SRAM | 246c | 2 | play time minutes | Play time in minutes, stops at 5999 (99:59) | u16le | likely |
| cartridge SRAM | 246e | 1 | message seen flag | Set to 1 after a one-time message (text 0x418) is shown | u8 bool | likely |
| cartridge SRAM | 246f | 3 | unknown | Zero in all saves | - | unknown |
| cartridge SRAM | 2472 | 9102 | unused | Never written; zero | - | confirmed |
| cartridge SRAM | 4800 | 3836 | system data, copy B | Second copy of the system data block (same layout as 5800-66fb) | block | confirmed |
| cartridge SRAM | 56fc | 260 | unused | Never written; zero | - | confirmed |
| cartridge SRAM | 5800 | 12 | system data: header | Same 12-byte header as the game save: INTI, checksum, length 0x0ef0, 01 02, block number 01, valid flag 01 | ascii+u16le+u8 | confirmed |
| cartridge SRAM | 580c | 128 | system data: records in use | Record numbers in use, in order (28 at first power-on: 7f down to 64), rest 00 | u8 x128 | likely |
| cartridge SRAM | 588c | 128 | system data: record pool | Pool of record numbers 00-7f; free numbers are taken from its end | u8 x128 | likely |
| cartridge SRAM | 590c | 1 | system data: records used | Number of records in use (0x1c = 28) | u8 | likely |
| cartridge SRAM | 590d | 1 | system data: pool size | Free record numbers left (0x64 = 100) | u8 | likely |
| cartridge SRAM | 590e | 3328 | system data: records | 128 records of 26 bytes; records 100-126 hold structured table data (constant words 003e/0017/001e, a descending id, 32c8, 10 data bytes), record 127 is FF-filled, the rest are zero | record x128 | likely |
| cartridge SRAM | 660e | 238 | system data: tail | Mostly FF with a copy of record 100 bytes 6-25 near the end (scratch copy?); unchanged in all saves | - | unknown |
| cartridge SRAM | 66fc | 6404 | unused | Never written; zero | - | confirmed |
| built-in EEPROM | 0000 | 2048 | internal EEPROM | Not used for game data: identical at power-on and after every save | - | confirmed |

## Saved fields (33)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0842-1730 | 3823 | sram_580c | earlier round (static reset init; kept); = system data block payload, see sys_records_* | 5 |
| 0x0842-08c1 | 128 | sys_records_in_use | code 3000:0c4f; played save | 3000:0c4f |
| 0x08c2-0941 | 128 | sys_record_pool | code 3000:0c15 | 3000:0c15 |
| 0x0942 | 1 | sys_records_used | code 3000:0bf6 | 3000:0bf6 |
| 0x0943 | 1 | sys_pool_size | code 3000:0bff,0c27 | 3000:0bff,3000:0c27 |
| 0x0944-1643 | 3328 | sys_records | code 3000:0c66 fill, 3000:0d55 loop | 3000:0c6e,3000:0c8f,3000:0bb9 loop |
| 0x1644-1731 | 232 | sys_tail | all saves identical | - |
| 0xf37c | 1 | navi_value | code 6264:07a3 store; default 60f8:0109 in runtime struct | 6264:07a3? |
| 0xf37d | 1 | navi_id | code 6264:0819 (ids >= 200); RAM watch: 6264:06e8 inits 0, later set to c8 | 6264:06e8,6264:0828 |
| 0xf37e-f389 | 12 | deck_slots | code 6264:071a; RAM watch swap writer 6264:0738 | 6264:06fa,6264:070b,6264:0713,6264:0738 |
| 0xf38a-f3c5 | 60 | chip_folder | code 6264:07c8; RAM watch swap writers 6264:0ab5/0ac6 | 6264:07ea,6264:07f9,6264:0aa0 area |
| 0xf3c6-f3c7 | 2 | folder_bytes | code 6264:080a/0812 | 6264:080a,6264:0812 |
| 0xf3c8 | 1 | unk_f3c8 | code 6264:14f8 | 6264:14f8 |
| 0xf3c9 | 1 | unk_f3c9 | zero in all saves; never written in watches | - |
| 0xf3ca-f4c2 | 249 | chip_collection | code 6264:016a/01da; RAM watch clear 6264:01b0 | 6264:01b0,6264:0184,6264:016a |
| 0xf4c3-f5bb | 249 | pack_list | code 6264:02ab; RAM watch fill 6264:003a | 6264:003a,6264:00c4,6264:0128 |
| 0xf5bc-f6b4 | 249 | pack_counts | code 6264:0267; RAM watch clear 6264:0280 | 6264:0280 |
| 0xf6c3-f6ce | 12 | navi_record_a | code 6264:15f3-165c | 6264:1602-165c |
| 0xf71d-f722 | 6 | list_1 | code 6264:1599 FF-fill, 6264:1661 append 1-3 | 6264:0004 via 1599,6264:0098 via 1661 |
| 0xf723-f728 | 6 | list_2 | code 6264:1599 FF-fill, one append of 0 | 6264:0004 via 1599,6264:0098 |
| 0xf729-f732 | 10 | navi_record_b | code 60f8:00c1-0100 via ptr RAM 0c00:2802; RAM watch | 60f8:00c1-0100 |
| 0xf7a2-f7a3 | 2 | maxmin_pair | code 3000:0960-0997 store, 3000:9ebe compare | 3000:0973,3000:0997 |
| 0xf7a4 | 1 | record_counter_99 | code 2000:fe8a | 2000:fe8a |
| 0xf7a6-f7a9 | 4 | record_counters_999 | code 3000:0761,3000:07a8 | 3000:0761,3000:07a8 |
| 0xf7aa-f7ad | 4 | display_bytes | code 3000:2b0f readers, 3000:6536 | 3000:6547 |
| 0xf7ae-f7b1 | 4 | record_counters_99a | code 3000:4b12-4b95 | 3000:4b12-4b95 |
| 0xf7b2-f7b5 | 4 | record_counters_99b | code 3000:684e-68d1 | 3000:684e-68d1 |
| 0xf7b6-f7c5 | 16 | record_counters_999x8 | code 3000:5a60-5cfd | 3000:5a60-5cfd |
| 0xf7c6-f7cd | 8 | record_totals_9999 | code 3000:650f-660a | 3000:650f-660a |
| 0xf7ce-f7cf | 2 | money_x100 | code 2000:960e (x100 display) | - |
| 0xf7da-f7db | 2 | playtime_ticks | code 2000:99ba; RAM watch writer 2997:004f | 2000:99ba |
| 0xf7dc-f7dd | 2 | playtime_minutes | code 2000:99de | 2000:99de,2000:9a02 |
| 0xf7de | 1 | msg_seen_flag | code 2000:cae7 | 2000:cae7 |

## Game code that changes saved values (43)

| Address | Name | Updates |
|---|---|---|
| - | write_sram_580c *(guessed)* | sram_580c |
| f000:f800 reset | reset | sram_580c |
| f000:f8a9 | set_sram_580c_const *(guessed)* | sram_580c |
| 2000:0ea2 (20cd:01d2) | save_block_start | save_job (0e5c..) |
| 2000:10dd (20cd:040d) | save_block_write_step | SRAM header+payload copy A then copy B |
| 2000:0cf3 (20cd:0023) | save_block_check | returns 1 if a copy is valid |
| 2000:0fb6 (20cd:02e6) | save_block_load_start | save_job |
| 2000:12ee (20cd:061e) | save_block_load_step | RAM payload from SRAM |
| 2000:0e22 (20cd:0152) | save_block_erase | SRAM header words of both copies set 0 |
| 205c:0041 (2000:0601) | sram_word_copy | (dst) far words |
| 3000:a9c4 | save_menu_save | game save block 0 |
| 2000:f2c7 | event_save_game | game save block 0 |
| 3000:3749 | event_save_game_2 | game save block 0 |
| 2000:9d03 | continue_check | title struct has_save flag |
| 2000:a1d6 | continue_load | RAM 0c00:337c |
| 3000:0bb9 | system_data_boot | RAM 0842-1730,  SRAM block 1 |
| 3000:0d74/0f0b | pool_take | one record + in_use/pool_size |
| 3000:4145,3000:46ac,3000:51d5 | system_data_save_sites | SRAM block 1 |
| 60f8:0014 | new_game_init | save_struct_ptr,  deck/folder/collection/pack/navi records |
| 6264:0004 | list_init_ff | list buffers |
| 6264:0098 | list_append | list buffer,  count |
| 6264:016a | chip_count_inc | chip_collection byte |
| 6264:01da | chip_add | chip_collection |
| 6264:02ab | pack_list_rebuild | pack_list |
| 6264:06e1 | deck_init | deck_slots,  navi_id |
| 6264:071a | deck_slot_set | deck_slots |
| 6264:07c8 | folder_init | chip_folder,  folder_bytes |
| 6264:0819 | navi_set | navi_id,  navi_value |
| 6264:0aa0 | folder_swap | chip_folder words,  deck_slots |
| 6264:1599 | navi_record_init | navi_record_a,  lists_1_2 |
| 2000:99b5 | playtime_tick | playtime_ticks,  playtime_minutes |
| 2000:960e | money_display | screen |
| 2000:cabc | onetime_message | msg_seen_flag,  screen |
| 2000:fe8a | record_counter_inc | record_counter_99 |
| 3000:0761/07a8 | record_counters_inc_999 | counters_999 |
| 3000:0960 | maxmin_track | maxmin_pair |
| 3000:2b0f | display_bytes_show | screen |
| 3000:349b | counters_to_sysrec | system records |
| 3000:4b12 | record_counters_inc_99a | counters_99a |
| 3000:684e | record_counters_inc_99b | counters_99b |
| 3000:5a60 | record_counters_inc_999x8 | counters_999x8 |
| 3000:650f | record_totals_add | totals_9999 |
| 3000:9ebe | tier_compare | screen |
