---
id: digimon-adventure-anode-tamer-save-map
title: "Digimon Adventure: Anode Tamer — Save map"
sidebar_label: "Save map"
slug: /titles/digimon-adventure-anode-tamer-save-map
---

# Digimon Adventure: Anode Tamer: save map

Part of [Digimon Adventure: Anode Tamer](/titles/digimon-adventure-anode-tamer#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digimon-adventure-anode-tamer/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digimon-adventure-anode-tamer/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digimon-adventure-anode-tamer/digimon-adventure-anode-tamer.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (63 fields, 26 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 0x6000 | game work memory | Everything below 0x5FD7 is live game memory (the game runs out of the save chip); the save is the framed copy at 0x6000 | - | confirmed |
| cartridge SRAM | 5fd7 | 0x29 | power-on work area | Not save data: written on every power-on even with blank memory and never read back before being rewritten; most likely the top of the game stack | - | likely |
| cartridge SRAM | 6000 | 0x1 | slot0 start marker | Start marker of the first save copy, always 02; a copy without it is treated as empty | u8 const 0x02 | confirmed |
| cartridge SRAM | 6001 | 0x2 | slot0 length | Length of the saved data block that follows (always 0B1F = 2847 bytes) | u16le | confirmed |
| cartridge SRAM | 6003 | 0x10 | game tag | Fixed game tag text "ﾓﾝﾓﾝﾃﾞｼﾞﾓﾝ V002" (half-width katakana + ASCII) copied from the ROM; loading rejects a copy whose tag does not match | half-width katakana + ASCII, NUL-padded | confirmed |
| cartridge SRAM | 6013 | 0x1 | resume mode | Where Continue resumes: 0 = on the field map (menu save), 1 = battle/arena path, 2 = special path | u8 | confirmed |
| cartridge SRAM | 6014 | 0x4 | money | Player funds | u32le | likely |
| cartridge SRAM | 6018 | 0x4 | battle points | Points earned in battles, capped at 10000, reset to 0 when consumed | u32le | likely |
| cartridge SRAM | 601c | 0x870 | Digimon list | 30 Digimon records of 0x48 bytes each (only the first is used in the natural save) | 30 x 72-byte records | confirmed |
| cartridge SRAM | 601c | 0x1 | record: in use | 1 = this record holds a Digimon, 0 = empty | u8 | confirmed |
| cartridge SRAM | 601d | 0x1 | record: species | Species number of the Digimon (2 = Agumon, shown on the status screen) | u8 | confirmed |
| cartridge SRAM | 601e | 0x10 | record: ROM block | 16 bytes copied from a per-gain ROM table (repeating value/FF pattern); probably the technique or move list | raw bytes | guessed |
| cartridge SRAM | 602e | 0x3 | record: stat bytes 0-2 | Three stat bytes from the species table (3, 0, 0); first may be level or MP-related | u8 x3 | guessed |
| cartridge SRAM | 6031 | 0x2 | record: DP | DP (health), 150 in the natural save | u16le | confirmed |
| cartridge SRAM | 6033 | 0x2 | record: AP | AP, 32 in the natural save | u16le | confirmed |
| cartridge SRAM | 6035 | 0x2 | record: PP or SP | One of PP/SP, value 7 (screen shows PP 7, SP 10; which offset is which is unresolved) | u16le | likely |
| cartridge SRAM | 6037 | 0x2 | record: SP or PP | The other of SP/PP, value 10 | u16le | likely |
| cartridge SRAM | 6039 | 0x2 | record: VP | VP, 24 in the natural save | u16le | confirmed |
| cartridge SRAM | 603b | 0x1 | record: stat byte 6 | Stat byte from the species table (value 3, possibly MP current) | u8 | guessed |
| cartridge SRAM | 603c | 0x1 | record: stat byte 7 | Stat byte from the species table (value 8) | u8 | guessed |
| cartridge SRAM | 603d | 0x3 | record: bytes 21-23 | Zeroed at creation, all zero in saves | u8[3] | guessed |
| cartridge SRAM | 6040 | 0x2 | record: step counters | Two counters that rise together while walking on the map (1, then 7, then 9 across three saves with walking between) | u8 x2 | likely |
| cartridge SRAM | 6042 | 0xd | record: bytes 26-46 | Zeroed at creation, all zero in saves | u8[13] | guessed |
| cartridge SRAM | 604b | 0x1 | record: rare flag | Rare-variant flag: set to 1 when the creation roll comes up rare, else 0 | u8 | likely |
| cartridge SRAM | 604c | 0x4 | record: event bytes | Event/state bytes, zero as created; field code writes +0x30=2/+0x31..32=0x708 on one path | u8[4] | guessed |
| cartridge SRAM | 6050 | 0x14 | record: empty slots | Ten FF/00 pairs as created; untouched in saves | u8[20] | guessed |
| cartridge SRAM | 688c | 0x20 | battle list | 32-byte indexed table, 0xFF-cleared; managed together with the count byte that follows | u8[32] | guessed |
| cartridge SRAM | 68ac | 0x1 | battle list count | Count/index into the 32-byte table (incremented/decremented, compared against 0x20) | u8 | likely |
| cartridge SRAM | 68ad | 0x1 | Digimon count | Number of used records in the Digimon list (1) | u8 | confirmed |
| cartridge SRAM | 68ae | 0x3 | unknown 0a30 | Unknown 3 bytes (FF FF FF), read by d000:ad37 | u8[3] | guessed |
| cartridge SRAM | 68b1 | 0x1 | unknown 0a34 | Battle/state byte, read by battle code and cleared by menu code (0) | u8 | guessed |
| cartridge SRAM | 68b2 | 0x1 | unknown 0a2e | Unknown byte (0); only saved, loaded and zeroed at new game | u8 | unknown |
| cartridge SRAM | 68b3 | 0x12 | event triggers | 18 event trigger flags; a value of 1 starts the matching story event once | u8[18] | confirmed |
| cartridge SRAM | 68c5 | 0x1 | Digimon capacity | How many Digimon the player may hold; story events raise it (8 in the natural save) | u8 | confirmed |
| cartridge SRAM | 68c6 | 0x71 | species table | One byte per species (113): 2 = owned, 1 = seen, 0 = unknown | u8[113] | confirmed |
| cartridge SRAM | 6937 | 0x49 | unknown 13b2 | 73-byte table written next to the species table (set to 2 where a species is registered); all zero | u8[73] | guessed |
| cartridge SRAM | 6980 | 0x71 | species counters | Per-species counter, incremented with a cap of 100 | u8[113] | likely |
| cartridge SRAM | 69f1 | 0xd8 | stale block 0950 | 216 bytes copied into the save but never copied back on load; only used live by field code | u8[216] | confirmed |
| cartridge SRAM | 6ac9 | 0xb | unknown 0a36 | Unknown 11 bytes (zero); only saved, loaded and zeroed at new game | u8[11] | unknown |
| cartridge SRAM | 6ad4 | 0x1 | map number | Current map id (4 = the desk island in the natural save) | u8 | confirmed |
| cartridge SRAM | 6ad5 | 0x1 | player X | Player X position on the map (0x58 at the desk) | u8 | confirmed |
| cartridge SRAM | 6ad6 | 0x1 | player Y | Player Y position on the map (0x48 at the desk) | u8 | confirmed |
| cartridge SRAM | 6ad7 | 0x12 | order table | 18-byte order table, identity 00..11 at new game, indexed by field code | u8[18] | likely |
| cartridge SRAM | 6ae9 | 0x1 | event flag 2858 | 0/1 event flag, set to 1 by story events | u8 | likely |
| cartridge SRAM | 6aea | 0xc | event done flags | 12 flags set to 1 when a story event has been played | u8[12] | confirmed |
| cartridge SRAM | 6af6 | 0x1 | event flag 2958 | 0/1 flag (set in one routine, tested in two) | u8 | likely |
| cartridge SRAM | 6af7 | 0x14 | unknown 4388 | Unknown 20 bytes (5F E3 3A then FF and 00), entries compared against 0xFF | u8[20] | guessed |
| cartridge SRAM | 6b0b | 0x1 | unknown 2a10 | Small counter (compared with 3, incremented in chapter code); 0 in save | u8 | guessed |
| cartridge SRAM | 6b0c | 0x1 | story step | Story progress id: 0x1e at new game, events advance it to 0x1f/0x20 | u8 | likely |
| cartridge SRAM | 6b0d | 0x1 | chapter | Chapter/area id (field menu sets 1..7 and more; battle resume compares 4/6/9/12/13 with stage) | u8 | likely |
| cartridge SRAM | 6b0e | 0x1 | stage | Stage/round id paired with chapter | u8 | likely |
| cartridge SRAM | 6b0f | 0x6 | unknown 0946 | Three unknown 16-bit values (zero) | u16le x3 | guessed |
| cartridge SRAM | 6b15 | 0x6 | unknown 133a | Three unknown 16-bit values (zero), same accessor pair as 0946 | u16le x3 | guessed |
| cartridge SRAM | 6b1b | 0x3 | unknown 4302 | Three counters, 0xFF at new game, decremented in list code | u8[3] | guessed |
| cartridge SRAM | 6b1e | 0x4 | unknown 287e | Two unknown 16-bit counters (incremented, thresholds 0x1170/0x117a) | u16le x2 | guessed |
| cartridge SRAM | 6b22 | 0x1 | slot0 end marker | End marker, always 03 | u8 const 0x03 | confirmed |
| cartridge SRAM | 6b23 | 0x2 | slot0 checksum | CRC-16/KERMIT residue (start 0) over the length field, data and end marker (slot bytes 1..0xB22), byte-swapped, stored high byte first | u16be of swapped value | confirmed |
| cartridge SRAM | 6b25 | 0x4 | slot0 padding | Unused gap between copies (zero) | - | confirmed |
| cartridge SRAM | 6b29 | 0xb29 | slot1 (backup copy) | Second identical copy with the same layout as the first; written right after the first on every save; read only when the first copy is missing, damaged or has the wrong tag | same as slot0 | confirmed |
| cartridge SRAM | 7652 | 0x1ae | gap after save | Unused by the save (zero) | - | likely |
| cartridge SRAM | 7800 | 0x10 | gift tag | 16-byte tag checked at load against the game tag; when it matches and there is room, the gift record below is appended to the Digimon list, the game saves itself, then this tag is cleared | u8[16] | confirmed |
| cartridge SRAM | 7810 | 0x48 | gift record | 72-byte Digimon record appended to the list when the gift tag matches (same layout as a list record) | same as record | confirmed |
| cartridge SRAM | 7858 | 0x7a8 | rest of chip | Unused by the save (zero) | - | likely |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x16000-16b28 | 2857 | save_copy0 | code d000:53eb; CRC recomputed | d000:53eb |
| SRAM window 0x16b29-17651 | 2857 | save_copy1 | code d000:53eb slot param 1; CRC recomputed | d000:53eb |

## Game code that changes saved values (42)

| Address | Name | Updates |
|---|---|---|
| d000:55d7 | save_game | save_staging, save_copy0, save_copy1 |
| d000:53eb | write_save_copy | save_copy0/1 |
| d000:5538 | check_save_copy | - |
| d000:54d4 | read_save_copy | save_staging |
| d000:5805 | load_game | all live save vars; digimon_count; gift_tag |
| d000:0580 | crc16_kermit | - |
| d000:05ac | crc16_step | - |
| f000:f216 | far_memcpy | - |
| f000:0ca9 | mark_owned_species | species_table |
| f000:c4e9 | record_init | one digimon record |
| d000:7129 | field_menu | resume_mode (=0),  chapter,  map,  px,  py |
| d000:a465 | special_save | resume_mode (=2) |
| d000:8df4 | story_events | event_done, capacity, count, battle_pts, px, py, story_id, digimon records |
| e000:c3d9 | battle_score | battle_pts |
| e000:0e22 | battle_main | battle_pts (=0),  list_4082 users |
| d000:5f00 | title_boot | mode_13fe,  title_state |
| d000:2aed | main_dispatch | mode dispatch |
| f000:3d8a | field_main | (save via save_game); record+0x30.. |
| f000:ee2c | link_state | stage (temp +1),  save_game |
| d000:6dc6 | field_sub | (resume_mode=0),  story via 8df4 |
| f000:ce01 | new_game_init | all live save vars (defaults) |
| f000:df35 | battle_enter | resume_mode (=1),  triggers |
| d000:966b | bump_species_cnt | species_cnt |
| d000:63e3 | register_species | species_table,  var_13b2,  species_cnt |
| f000:055c | list4082_find | - |
| f000:05f2 | list4082_op | list_4082,  list_4082_n |
| f000:065e | list4082_add | list_4082,  list_4082_n |
| d000:9a87 | party_check | (record_init via c4e9) |
| f000:bdfa | party_gain | (save vars) |
| d000:c5ed | chapter_shop | money,  capacity (+5),  var_2a10 |
| f000:a7eb | shop_calc | money |
| e000:e760 | seen_mark | species_table (seen=1) |
| e000:b25b | battle_calc | var_0a34 users,  tbl_0946/133a |
| f000:e6c9 | tbl946_write | tbl_0946,  tbl_133a |
| d000:9585 | unk4388_scan | - |
| f000:d754 | unk4388_scan2 | - |
| d000:ad37 | var0a30_reader | - |
| f000:5283 | var0a34_clear | var_0a34 (clears) |
| f000:8401 | dec_4302 | cnt_4302 |
| d000:9a2b | cnt287e_tick | cnt_287e |
| d000:afab | flag2958_set | flag_2958 |
| d000:8b21 | flag2958_test | - |
