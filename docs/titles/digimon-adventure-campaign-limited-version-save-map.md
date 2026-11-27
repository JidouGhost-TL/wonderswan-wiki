---
id: digimon-adventure-campaign-limited-version-save-map
title: "Digimon Adventure (Campaign Limited Version) — Save map"
sidebar_label: "Save map"
slug: /titles/digimon-adventure-campaign-limited-version-save-map
---

# Digimon Adventure (Campaign Limited Version): save map

Part of [Digimon Adventure (Campaign Limited Version)](/titles/digimon-adventure-campaign-limited-version#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digimon-adventure-campaign-limited-version/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digimon-adventure-campaign-limited-version/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digimon-adventure-campaign-limited-version/digimon-adventure-campaign-limited-version.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (53 fields, 14 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 0x5fd7 | game work memory | Live game memory: the game runs out of the save chip, so everything below 5FD7 changes constantly while playing and is rebuilt at power-on; it is not the save | - | confirmed |
| cartridge SRAM | 5fd7 | 0x29 | work area below save | Not save data: rewritten at every power-on even with blank memory and never read back first (most likely the top of the game stack) | - | likely |
| cartridge SRAM | 6000 | 0x1 | copy 1 start marker | Start marker of the first save copy, always 02; a copy without it counts as empty | u8 const 0x02 | confirmed |
| cartridge SRAM | 6001 | 0x2 | copy 1 length | Length of the saved data block that follows, always 0B1F (2847 bytes) | u16le | confirmed |
| cartridge SRAM | 6003 | 0x10 | game tag | Fixed tag text "ﾓﾝﾓﾝﾃﾞｼﾞﾓﾝ V002" plus a zero byte (half-width katakana and ASCII) copied from the game ROM; a copy whose tag does not match is not loaded | Shift-JIS | confirmed |
| cartridge SRAM | 6013 | 0x1 | resume mode | Where Continue resumes: 0 = on the field map (normal save from the menu); 1 = inside a card-battle chapter (restarts from the chapter/stage numbers below); 2 = a second save path | u8 | likely |
| cartridge SRAM | 6014 | 0x4 | unknown 0a4c | Unknown 4-byte value (zero in the natural save; cleared at new game) | u32le? | guessed |
| cartridge SRAM | 6018 | 0x4 | battle counter | Counter that grows by 1 or 3 after card battles and is capped at 10000 (12 in the natural save); a story event resets it to 0 | u32le | likely |
| cartridge SRAM | 601c | 0x870 | Digimon list | 30 Digimon records of 72 bytes each (only the first is used in the natural save); per-record bytes below, shown for record 1 | 30 x 72-byte records | confirmed |
| cartridge SRAM | 601c | 0x1 | record: in use | 1 = this record holds a Digimon, 0 = empty | u8 | confirmed |
| cartridge SRAM | 601d | 0x1 | record: species | Species number of the Digimon (2 in the natural save) | u8 | confirmed |
| cartridge SRAM | 601e | 0x10 | record: bytes 02-11 | 16-byte block copied from a table in the game ROM when a story event gives a Digimon (probably its base data and name); byte 02 is FF in empty records | u8[16] | likely |
| cartridge SRAM | 602e | 0x12 | record: bytes 12-23 | Unknown Digimon data (probably stats) | unknown | guessed |
| cartridge SRAM | 6040 | 0x2 | record: walk counters | Two counters that rise together while walking on the map (1 to 5 between two saves made minutes apart) | u8 x2 | likely |
| cartridge SRAM | 6042 | 0x22 | record: bytes 26-47 | Unknown Digimon data; bytes 26, 2F and 30 are cleared at new game and byte 2F when a Digimon is given | unknown | guessed |
| cartridge SRAM | 688c | 0x20 | unknown list 2a68 | Unknown 32-byte list (02 then FF fill in the natural save; all FF at new game) | u8[32] | guessed |
| cartridge SRAM | 68ac | 0x1 | unknown count 2a90 | Unknown count-like byte (1 in the natural save; 0 at new game), probably the number of used entries of the previous list | u8 | guessed |
| cartridge SRAM | 68ad | 0x1 | Digimon count | Number of used records in the Digimon list (1) | u8 | confirmed |
| cartridge SRAM | 68ae | 0x3 | unknown 0a30 | Unknown 3 bytes (FF FF FF, the new-game value) | u8[3] | guessed |
| cartridge SRAM | 68b1 | 0x1 | unknown 0a34 | Unknown byte (0) | u8 | guessed |
| cartridge SRAM | 68b2 | 0x1 | unknown 0a2e | Unknown byte (0) | u8 | guessed |
| cartridge SRAM | 68b3 | 0x12 | event triggers | 18 event trigger flags; a value of 1 starts the matching story event once (the first is 1, set at new game) | u8[18] | likely |
| cartridge SRAM | 68c5 | 0x1 | Digimon capacity | How many Digimon the player may hold; 8 at new game, story events raise it by 2, 3 or 5 | u8 | likely |
| cartridge SRAM | 68c6 | 0x71 | species table | One byte per species (113): 2 = owned/registered. In this edition a new game already marks every species 2 (all 113 are 2 in the natural save) | u8[113] | likely |
| cartridge SRAM | 6937 | 0x49 | unknown table 13b2 | Unknown 73-byte table; a new game sets every entry to 2 in this edition (all 2 in the natural save) | u8[73] | guessed |
| cartridge SRAM | 6980 | 0x71 | per-species counters | One counter per species (113), raised by 1 after battles and capped at 100 (all zero in the natural save) | u8[113] | likely |
| cartridge SRAM | 69f1 | 0xd8 | unknown records 0950 | Unknown 216 bytes = 3 records of 72 bytes, same size as a Digimon record (all zero). Saved but never restored when loading. | 3 x 72 bytes | guessed |
| cartridge SRAM | 6ac9 | 0xb | unknown 0a36 | Unknown 11 bytes (zero) | u8[11] | guessed |
| cartridge SRAM | 6ad4 | 0x1 | map number | Map the player is on (4 = the island area in the natural save) | u8 | likely |
| cartridge SRAM | 6ad5 | 0x1 | player X | Player X position on the map (0x58 next to the terminal box) | u8 | confirmed |
| cartridge SRAM | 6ad6 | 0x1 | player Y | Player Y position on the map (0x48) | u8 | likely |
| cartridge SRAM | 6ad7 | 0x12 | order table 2864 | 18 bytes 00..11 (set in this order at new game); used as an index table by the field code | u8[18] | likely |
| cartridge SRAM | 6ae9 | 0x1 | unknown flag 2858 | Unknown flag (0); a story event sets it to 1 | u8 | guessed |
| cartridge SRAM | 6aea | 0xc | event done flags | 12 flags set to 1 when a story event has been played (all 0 in the natural save) | u8[12] | likely |
| cartridge SRAM | 6af6 | 0x1 | unknown flag 2958 | Unknown flag (0); set to 1 by one routine | u8 | guessed |
| cartridge SRAM | 6af7 | 0x14 | unknown 437c | Unknown 20 bytes (E8 E8 EA EA EA, then FF and 00 in the natural save); one routine scans it for FF | u8[20] | guessed |
| cartridge SRAM | 6b0b | 0x1 | unknown 2a10 | Unknown byte (0) | u8 | guessed |
| cartridge SRAM | 6b0c | 0x1 | story progress byte 29f4 | Unknown byte, 0x1E at new game; story events set it to 0x1F and 0x20 | u8 | guessed |
| cartridge SRAM | 6b0d | 0x1 | chapter number | Card-battle chapter number (0 in the natural save; menu choices set 1-17); Continue in resume mode 1 uses it with the next byte to pick the chapter | u8 | likely |
| cartridge SRAM | 6b0e | 0x1 | stage number | Stage within the chapter (0); checked together with the chapter number; a battle-time save stores it plus one | u8 | likely |
| cartridge SRAM | 6b0f | 0x6 | unknown 0946-094b | Three unknown 16-bit values (zero) | u16le x3 | guessed |
| cartridge SRAM | 6b15 | 0x6 | unknown 133a-133f | Three unknown 16-bit values (zero) | u16le x3 | guessed |
| cartridge SRAM | 6b1b | 0x3 | unknown 42f2 | Unknown 3 bytes (FF FF FF, the new-game value) | u8[3] | guessed |
| cartridge SRAM | 6b1e | 0x4 | unknown 287e | Unknown 32-bit value (zero; cleared at new game) | u32le? | guessed |
| cartridge SRAM | 6b22 | 0x1 | copy 1 end marker | End marker, always 03 | u8 const 0x03 | confirmed |
| cartridge SRAM | 6b23 | 0x2 | copy 1 checksum | CRC-16/KERMIT (reflected poly 0x1021, start 0) over the length field, data and end marker, stored low byte first | u16le | confirmed |
| cartridge SRAM | 6b25 | 0x4 | copy 1 padding | Unused gap between the copies (zero) | - | confirmed |
| cartridge SRAM | 6b29 | 0xb29 | copy 2 (backup) | Second identical copy with the same layout as 6000-6B28; written right after the first on every save; read only when the first copy is missing, damaged or has the wrong tag | same as copy 1 | confirmed |
| cartridge SRAM | 7652 | 0x1ae | gap after save | Unused by the save (zero) | - | likely |
| cartridge SRAM | 7800 | 0x10 | gift buffer | 16 bytes checked after loading: when they equal the game tag and there is room, the 72-byte Digimon record that follows at 7810 is added to the party, the game saves itself, and this tag is cleared (most likely a link/download gift) | u8[16] | likely |
| cartridge SRAM | 7810 | 0x48 | gift record | The Digimon record that goes with the gift buffer (zero in the natural save) | 72-byte record | likely |
| cartridge SRAM | 7858 | 0x7a8 | unused tail | Unused by the save (zero) | - | likely |
| built-in EEPROM | - | - | not used | This game does not use the console internal EEPROM | - | confirmed |

## Saved fields (4)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM:6000-6B28 | 0xB29 | save_copy1 | decompiled writer/save_game; CRC recomputed on every save | d000:5327 |
| SRAM:6B29-7651 | 0xB29 | save_copy2 | decompiled save_game writes both; load_game falls back; boot with good copy 1 never reads it | d000:5327 |
| SRAM:7800-780F | 16 | gift_tag | decompiled load_game tag compare + append + re-save + clear | (link/download source, not found in ROM code) |
| SRAM:7810-7857 | 72 | gift_record | decompiled load_game 0x48-byte copy into party | (link/download source, not found in ROM code) |

## Game code that changes saved values (21)

| Address | Name | Updates |
|---|---|---|
| d000:5513 | save_game | save_staging,  save_copy1,  save_copy2,  species_table |
| d000:5327 | write_save_copy | save_copy1/2 |
| d000:5474 | check_save_copy | (none: returns status) |
| d000:5410 | read_save_copy | save_staging |
| d000:5741 | load_game | all live save vars,  digimon_count,  gift_tag |
| d000:0580 | crc16_kermit | (none: returns BX) |
| d000:05ac | crc16_step | (none: returns BX) |
| d000:f318 | mark_owned_species | species_table |
| f000:fa14 | memcpy_bytes | destination bytes |
| d000:5e3c | title_menu | title_save_flag,  battle_state,  live vars after load |
| d000:2adb | main_state_machine | title/menu/battle state |
| d000:7065 | field_menu_handler | resume_mode,  chapter_number,  save copies |
| d000:a3a7 | special_save_mode2 | resume_mode,  save copies |
| f000:e733 | battle_mode_entry | resume_mode |
| f000:f62a | battle_stage_save | stage_number,  save copies |
| f000:38b8 | battle_flow_handler | save copies,  battle state |
| e000:c3d9 | battle_score_update | battle_counter |
| d000:95a7 | bump_species_counters | species_counters |
| d000:8d30 | story_event_handler | event_done,  digimon_list,  digimon_count,  digimon_capacity,  battle_counter,  map_number,  story_byte_29f4,  flag_2858 |
| d000:c52f | capacity_quest_handler | digimon_capacity |
| f000:d5ff | new_game_init | all live save vars |
