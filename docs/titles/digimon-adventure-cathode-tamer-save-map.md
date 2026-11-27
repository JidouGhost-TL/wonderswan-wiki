---
id: digimon-adventure-cathode-tamer-save-map
title: "Digimon Adventure: Cathode Tamer — Save map"
sidebar_label: "Save map"
slug: /titles/digimon-adventure-cathode-tamer-save-map
---

# Digimon Adventure: Cathode Tamer: save map

Part of [Digimon Adventure: Cathode Tamer](/titles/digimon-adventure-cathode-tamer#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digimon-adventure-cathode-tamer/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digimon-adventure-cathode-tamer/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digimon-adventure-cathode-tamer/digimon-adventure-cathode-tamer.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (52 fields, 24 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 0x5fd7 | game work memory | Everything below 5FD7 is the game's live working memory (the game runs out of the save chip); it is not the save | - | confirmed |
| cartridge SRAM | 5fd7 | 0x29 | stack top | Not save data: written on every power-on even with blank memory and never read back first; the top of the game stack | - | likely |
| cartridge SRAM | 6000 | 0x1 | copy 1 start marker | Start marker of the first save copy, always 02; a copy without it is treated as empty | u8 const 0x02 | confirmed |
| cartridge SRAM | 6001 | 0x2 | copy 1 length | Length of the saved data block that follows (always 0B1F = 2847 bytes) | u16le | confirmed |
| cartridge SRAM | 6003 | 0x10 | game tag | Fixed game tag 'ﾓﾝﾓﾝﾃﾞｼﾞﾓﾝ V002' (half-width katakana + ASCII + zero byte) copied from game data; loading rejects a copy whose tag does not match | JIS X 0201 katakana/ASCII | confirmed |
| cartridge SRAM | 6013 | 0x1 | resume mode | How Continue resumes: 0 after a normal save at the terminal, 1 on the resume-setup path, 2 on the special-save path | u8 | confirmed |
| cartridge SRAM | 6014 | 0x4 | money | Money, 0 to 99999999; 0 in observed saves | u32le | likely |
| cartridge SRAM | 6018 | 0x4 | battle points | Battle score, capped at 10000; 11 in the natural save | u32le | confirmed |
| cartridge SRAM | 601c | 0x870 | Digimon list | 30 Digimon records of 0x48 bytes each; only the first is used in observed saves; per-record rows below are record offsets in hex | 30 x 72-byte records | confirmed |
| cartridge SRAM | 601c | 0x1 | record: in use | 1 = this record holds a Digimon, 0 = empty | u8 | confirmed |
| cartridge SRAM | 601d | 0x1 | record: species | Species number (2 in observed saves); the matching species-table entry is 2 = owned | u8 | confirmed |
| cartridge SRAM | 601e | 0x10 | record: creation block | Fixed 16-byte block copied from game data when a Digimon is created (base stats or default moves; exact split open) | u8[16] | likely |
| cartridge SRAM | 602e | 0x12 | record: data A | Unknown 18 bytes of per-Digimon data | unknown | guessed |
| cartridge SRAM | 6040 | 0x2 | record: step counters | Two identical step counters; the only save bytes that changed between two saves of one game (1 -> 5) besides the checksum | u8 x2 | confirmed |
| cartridge SRAM | 6042 | 0x22 | record: data B | Unknown 34 bytes of per-Digimon data | unknown | guessed |
| cartridge SRAM | 688c | 0x20 | sorted id list | 32-slot id list kept sorted ascending, 0xFF past the count; browsed as a menu; seeded with 2, story adds 0 and 1 (entry meaning open) | u8[32] | likely |
| cartridge SRAM | 68ac | 0x1 | id-list count | Entries used in the sorted id list (max 32); 1 in observed saves | u8 | confirmed |
| cartridge SRAM | 68ad | 0x1 | Digimon count | Number of used records in the Digimon list, max 30; 1 in observed saves | u8 | confirmed |
| cartridge SRAM | 68ae | 0x3 | battle-party picks | Three current battle-party picks (Digimon indexes, FF = empty); FF FF FF when none chosen | u8[3] | likely |
| cartridge SRAM | 68b1 | 0x1 | picks made | Battle-party picks made so far, 0 to 3; 0 when none chosen | u8 | likely |
| cartridge SRAM | 68b2 | 0x1 | unknown | Unknown byte (0) | u8 | unknown |
| cartridge SRAM | 68b3 | 0x12 | event triggers | 18 event trigger bytes; 1 runs the matching story event; first is 1 in observed saves | u8[18] | confirmed |
| cartridge SRAM | 68c5 | 0x1 | Digimon capacity | How many Digimon the player may hold; 8 at new game, story and shop raise it by 2, 3 or 5 | u8 | confirmed |
| cartridge SRAM | 68c6 | 0x71 | species table | One byte per species (113): 2 = owned, 1 = seen, 0 = unmet | u8[113] | confirmed |
| cartridge SRAM | 6937 | 0x49 | unknown | Unknown 73 bytes (all zero) | u8[73] | unknown |
| cartridge SRAM | 6980 | 0x71 | per-species table | Unknown 113 bytes, one per species like the species table (all zero) | u8[113] | guessed |
| cartridge SRAM | 69f1 | 0xd8 | battle-party slots | Three 72-byte battle-party slots (flag byte each at stride 0x48); all zero outside battle | 3 x 72 bytes | likely |
| cartridge SRAM | 6ac9 | 0xb | unknown | Unknown 11 bytes (zero) | u8[11] | unknown |
| cartridge SRAM | 6ad4 | 0x1 | map number | Map the player is on (4 = the terminal platform area; 0 at new game; field code handles 0 to 10+) | u8 | confirmed |
| cartridge SRAM | 6ad5 | 0x1 | player X | Player X pixel position (0x58 at the terminal) | u8 | confirmed |
| cartridge SRAM | 6ad6 | 0x1 | player Y | Player Y pixel position (0x48 at the terminal) | u8 | confirmed |
| cartridge SRAM | 6ad7 | 0x12 | event table | 18 per-trigger event ids; identity 0..17 at new game, story setup overwrites slots with 0x10..0x1c | u8[18] | likely |
| cartridge SRAM | 6ae9 | 0x1 | story flag | Story flag: 0 at new game, set to 1 by story events | u8 | likely |
| cartridge SRAM | 6aea | 0xc | events done | 12 flags, set to 1 once each story event has played | u8[12] | confirmed |
| cartridge SRAM | 6af6 | 0x1 | event flag | Event flag 0/1, consumed by story setup | u8 | likely |
| cartridge SRAM | 6af7 | 0x14 | unknown | Unknown 20 bytes (5F E3 3A then FF and 00 fill); written during the intro | u8[20] | unknown |
| cartridge SRAM | 6b0b | 0x1 | shop level | Shop upgrade count, 0 to 3 | u8 | likely |
| cartridge SRAM | 6b0c | 0x1 | story id | Story progress id: 0x1E at new game, 0x1F/0x20 set by story events | u8 | likely |
| cartridge SRAM | 6b0d | 0x1 | stage cursor | Stage cursor 0..17; also selects the trigger slot on resume | u8 | likely |
| cartridge SRAM | 6b0e | 0x1 | sub cursor | Sub-menu cursor 0..N-1; part of the resume context | u8 | likely |
| cartridge SRAM | 6b0f | 0x6 | unknown | Three unknown 16-bit values (zero) | u16le x3 | unknown |
| cartridge SRAM | 6b15 | 0x6 | unknown | Three unknown 16-bit values (zero) | u16le x3 | unknown |
| cartridge SRAM | 6b1b | 0x3 | locked party picks | Locked copy of the battle-party picks (FF = empty) | u8[3] | likely |
| cartridge SRAM | 6b1e | 0x4 | play counter | 32-bit counter, advanced while trigger 13 is set (always 0 in saves) | u32le | likely |
| cartridge SRAM | 6b22 | 0x1 | copy 1 end marker | End marker, always 03 | u8 const 0x03 | confirmed |
| cartridge SRAM | 6b23 | 0x2 | copy 1 checksum | CRC-16/KERMIT (start 0) over the length field, data and end marker, stored low byte first | u16le | confirmed |
| cartridge SRAM | 6b25 | 0x4 | padding | Unused gap between the two copies (zero) | - | confirmed |
| cartridge SRAM | 6b29 | 0xb29 | copy 2 (backup) | Second identical copy with the same layout, written right after the first on every save; read only when the first copy is missing, damaged or has the wrong tag | same as copy 1 | confirmed |
| cartridge SRAM | 7652 | 0x1ae | gap after save | Unused by the save (zero) | - | likely |
| cartridge SRAM | 7800 | 0x10 | gift tag check | 16 bytes compared against the game tag when loading; on a match (and room) one gift Digimon is added, the game re-saves, and the box is cleared (likely a link-cable gift) | u8[16] | likely |
| cartridge SRAM | 7810 | 0x48 | gift record | 72-byte Digimon record copied into the list when the gift tag matches | same as a Digimon record | likely |
| built-in EEPROM | 0000 | 0x80 | not used by this save | The console's internal memory is not changed by saving | - | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x16000-16b28 | 2857 | save_copy0 | code d000:5327 writes + re-validates; CRC recomputed on all saves | d000:5327 |
| SRAM window 0x16b29-17651 | 2857 | save_copy1 | code d000:5327 with index 1 (base + 0xB29); tried second by d000:5741 | d000:5327 |

## Game code that changes saved values (37)

| Address | Name | Updates |
|---|---|---|
| d000:5513 | save_game | save_staging, save_copy0, save_copy1 |
| d000:5327 | write_save_copy | save_copy0/1 (one) |
| d000:5474 | check_save_copy | - (returns 0/1/2/3) |
| d000:5410 | read_save_copy | save_staging |
| d000:5741 | load_game | all live save vars (+gift count) |
| d000:0580 | crc16_kermit | - (returns CRC) |
| f000:fa0a | far_memcpy | dst |
| d000:f30f | refresh_species_table | species_seen |
| d000:705c | field_main | resume_mode, map, x, y, stage_cursor |
| d000:6cfe | field_resume | resume_mode(=0 clear), x/y snap |
| d000:82d2 | field_movement | player_x, player_y, step counters |
| d000:8d27 | story_event_handler | events_done, count, capacity, battle=0, map, x, y, story_id, id_list |
| d000:8a54 | event_setup | event_ids |
| d000:9964 | play_counter_tick | play_counter, timer_flag |
| d000:a39e | special_save | (live scratch), resume_mode=2, save |
| d000:5e3c | title_menu | (menu state), load trigger |
| d000:2adb | main_dispatcher | (boot/menu state) |
| e000:c3d9 | battle_score | battle_points |
| e000:0e22 | battle_setup | battle_points(=0), id_list(remove) |
| e000:a665 | stage_select_menu | stage_cursor, sub_cursor |
| f000:d5f5 | new_game_init | all saved vars (defaults) |
| d000:ea23 | first_digimon_create | digimon_list[0], count=1 |
| f000:ccdd | digimon_create | digimon_list[slot] |
| d000:ef5c | digimon_release | digimon_list, count(--) |
| d000:99c0 | roster_prune | digimon_list, count |
| f000:38b8 | roster_menu_and_save | count, battle_slots?, save |
| f000:4db1 | party_pick_menu | party_pick, picks_made |
| f000:4fd2 | party_pick_confirm | party_lock |
| d000:c526 | shop | money, capacity(+5), shop_level, story? |
| f000:afdf | money_handler | money, id_list(remove) |
| f000:e729 | resume_setup | resume_mode(=1 path), id_list |
| f000:f620 | flag_save | sub_cursor(+1/-1), save |
| d000:ecc4 | id_list_append | id_list, id_count |
| d000:ebc2 | id_list_sort | id_list |
| d000:ec58 | id_list_remove | id_list, id_count |
| f000:a998 | id_list_menu | (menu cursors) |
| d000:aee4 | flag_2958_set | flag_2958(=1) |
