---
id: digimon-adventure-02-tag-tamers-save-map
title: "Digimon Adventure 02: Tag Tamers — Save map"
sidebar_label: "Save map"
slug: /titles/digimon-adventure-02-tag-tamers-save-map
---

# Digimon Adventure 02: Tag Tamers: save map

Part of [Digimon Adventure 02: Tag Tamers](/titles/digimon-adventure-02-tag-tamers#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digimon-adventure-02-tag-tamers/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digimon-adventure-02-tag-tamers/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digimon-adventure-02-tag-tamers/digimon-adventure-02-tag-tamers.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (86 fields, 50 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 0x6000 | game work memory | Live game variables live in the cartridge chip below the save area; not part of the save itself | - | confirmed |
| cartridge SRAM | 6000 | 0x1 | copy 0 start marker | Start marker of the first save copy; always 02, a copy without it counts as empty | u8 const 0x02 | confirmed |
| cartridge SRAM | 6001 | 0x2 | copy 0 length | Length of the data block that follows: always 0FA7 (4007 bytes) | u16le | confirmed |
| cartridge SRAM | 6003 | 0x10 | game tag | Fixed tag "ﾃﾞｼﾞｱﾄﾞ02_V0001" copied from the ROM; loading rejects a copy whose tag differs | half-width katakana + ASCII, NUL padded | confirmed |
| cartridge SRAM | 6013 | 0x1 | active tamer | Which tamer is currently played: 0 = Ryo, 1 = Ken | u8 | confirmed |
| cartridge SRAM | 6014 | 0x13b | Ryo Digimon party | 3 Digimon records of 105 bytes for Ryo; first holds Veemon, others empty | 3 x 105-byte records | confirmed |
| cartridge SRAM | 6014 | 0x1 | record: in use | 1 = slot holds a Digimon, 0 = empty | u8 | confirmed |
| cartridge SRAM | 6015 | 0x1 | record: species | Species number (BE Veemon, C5 Wormmon); also stored at record +0x23 | u8 | confirmed |
| cartridge SRAM | 6016 | 0x1 | record: byte 2 | Unknown; 0 in every save | u8 | unknown |
| cartridge SRAM | 6017 | 0x6 | record: name | Digimon name in game kana codes, FF terminated | game charset, FF end | confirmed |
| cartridge SRAM | 601d | 0x8 | record: stat pairs 1 | Four 16-bit current/maximum pairs (0120/0120, 0020/0020); first pair behaves like hit points | u16le x4 | likely |
| cartridge SRAM | 6025 | 0xc | record: stat block 2 | More current/maximum pairs (000E, 14, species-based 32/2D, 0058) | mixed | likely |
| cartridge SRAM | 6031 | 0x1 | record: byte 1D | Always FF; set for every slot when a new game starts | u8 | confirmed |
| cartridge SRAM | 6032 | 0x2 | record: flags | Flag word; bit 0x2000 set for the starting partners | u16le bitflags | confirmed |
| cartridge SRAM | 6034 | 0x1 | record: byte 20 | Set to 2 for the starting partners | u8 | guessed |
| cartridge SRAM | 6035 | 0x4 | record: species words | Two 16-bit values (00BD+00BE Veemon, 0000+00C5 Wormmon); first is likely the previous species | u16le x2 | likely |
| cartridge SRAM | 6039 | 0x42 | record: bytes 25-66 | Growth data: small values 0-3 then FF fill; likely learned moves or growth flags | u8[] | likely |
| cartridge SRAM | 607b | 0x2 | record: step counter | +1 per field step while the Digimon is in the active party, capped at 0x2D0 | u16le | confirmed |
| cartridge SRAM | 614f | 0x13b | Ken Digimon party | 3 Digimon records of 105 bytes for Ken; first holds Wormmon, others empty | 3 x 105-byte records | confirmed |
| cartridge SRAM | 614f | 0x1 | record: in use | 1 = slot holds a Digimon, 0 = empty | u8 | confirmed |
| cartridge SRAM | 6150 | 0x1 | record: species | Species number (BE Veemon, C5 Wormmon); also stored at record +0x23 | u8 | confirmed |
| cartridge SRAM | 6151 | 0x1 | record: byte 2 | Unknown; 0 in every save | u8 | unknown |
| cartridge SRAM | 6152 | 0x6 | record: name | Digimon name in game kana codes, FF terminated | game charset, FF end | confirmed |
| cartridge SRAM | 6153 | 0x8 | record: stat pairs 1 | Four 16-bit current/maximum pairs; first pair behaves like hit points | u16le x4 | likely |
| cartridge SRAM | 6160 | 0xc | record: stat block 2 | More current/maximum pairs (species-based pair 32/2D) | mixed | likely |
| cartridge SRAM | 616c | 0x1 | record: byte 1D | Always FF; set for every slot when a new game starts | u8 | confirmed |
| cartridge SRAM | 616d | 0x2 | record: flags | Flag word; bit 0x2000 set for the starting partners | u16le bitflags | confirmed |
| cartridge SRAM | 616f | 0x1 | record: byte 20 | Set to 2 for the starting partners | u8 | guessed |
| cartridge SRAM | 6170 | 0x4 | record: species words | Two 16-bit values; first is likely the previous species | u16le x2 | likely |
| cartridge SRAM | 6174 | 0x42 | record: bytes 25-66 | Growth data; likely learned moves or growth flags | u8[] | likely |
| cartridge SRAM | 61b6 | 0x2 | record: step counter | +1 per field step while the Digimon is in the active party, capped at 0x2D0 | u16le | confirmed |
| cartridge SRAM | 628a | 0x1 | Ryo party count | Number of Digimon in Ryo's party (1 in all saves) | u8 | confirmed |
| cartridge SRAM | 628b | 0x1 | Ken party count | Number of Digimon in Ken's party (1 in all saves) | u8 | confirmed |
| cartridge SRAM | 628c | 0xe5 | Ryo species table | One byte per Digimon species (229); all 0 in saves; a debug switch fills it with 1 | u8[229] | likely |
| cartridge SRAM | 6371 | 0xe5 | Ken species table | Same 229-byte species table for Ken | u8[229] | likely |
| cartridge SRAM | 6456 | 0x2 | unknown 09ba | Two bytes, always 0; only the save/load code touches them | u8 x2 | unknown |
| cartridge SRAM | 6458 | 0x1 | game started flag | Set to 1 when a new game begins | u8 | confirmed |
| cartridge SRAM | 6459 | 0x207 | Digimon exchange area | Server-terminal area: count byte, three 3-byte entries (FFFF = empty), three 105-byte Digimon records | mixed | likely |
| cartridge SRAM | 6459 | 0x1 | exchange: count | Entry count, 0 in all saves | u8 | likely |
| cartridge SRAM | 645a | 0x9 | exchange: bytes 1-9 | Unknown; 0 in all saves | u8[] | unknown |
| cartridge SRAM | 6463 | 0x9 | exchange: 3 entries | Three 3-byte entries (16-bit id + byte), FFFF = empty | u16le+u8 | confirmed |
| cartridge SRAM | 646c | 0x3 | exchange: bytes 13-15 | Unknown; 0 in all saves | u8[] | unknown |
| cartridge SRAM | 646f | 0x13b | exchange: 3 records | Three 105-byte Digimon records, empty | mixed | likely |
| cartridge SRAM | 65aa | 0xb6 | exchange: tail | Unknown; 0 except the flag byte below | u8[] | unknown |
| cartridge SRAM | 664a | 0x1 | exchange: flag byte | Bit 0x20 set when a new game starts; likely unlock/progress flags | u8 bitflags | likely |
| cartridge SRAM | 6660 | 0x8b | Ryo record | 139-byte record for Ryo | record | confirmed |
| cartridge SRAM | 6660 | 0x4 | tamer: two words | Two 16-bit values, cleared at new game, 0 in saves; possibly money/points | u16le x2 | guessed |
| cartridge SRAM | 6664 | 0x4 | tamer: bytes 4-7 | Unknown; 0 in all saves | u8[4] | unknown |
| cartridge SRAM | 6668 | 0x63 | tamer: item bag | 33 item slots of 3 bytes: item number (FFFF = empty) and count | 33 x (u16le item, u8 count) | confirmed |
| cartridge SRAM | 66cb | 0x6 | tamer: party order | 3 pairs (0, slot): order of the party slots | u8 pairs | confirmed |
| cartridge SRAM | 66d1 | 0x2 | tamer: bytes 71-72 | Unknown; 0 in all saves | u8 x2 | unknown |
| cartridge SRAM | 66d3 | 0x4 | tamer: area and maps | Area, map, sub-map, zone bytes (Ryo starts 02 0E 02 03) | u8[4] | confirmed |
| cartridge SRAM | 66d7 | 0x1 | tamer: X | Tile X position | u8 | confirmed |
| cartridge SRAM | 66d8 | 0x1 | tamer: Y | Tile Y position | u8 | confirmed |
| cartridge SRAM | 66d9 | 0x1 | tamer: byte 79 | Unknown; 0 in all saves | u8 | unknown |
| cartridge SRAM | 66da | 0x1 | tamer: facing | Facing: 0 north, 1 east, 2 south, 3 west | u8 | confirmed |
| cartridge SRAM | 66db | 0x1 | tamer: moving | 1 while stepping, 0 at rest (0 in every save) | u8 | confirmed |
| cartridge SRAM | 66dc | 0x9 | tamer: bytes 7C-84 | Unknown; 0 in all saves | u8[9] | unknown |
| cartridge SRAM | 66e5 | 0x6 | tamer: name | Tamer name in game kana codes, FF terminated | game charset, FF end | confirmed |
| cartridge SRAM | 66eb | 0x8b | Ken record | 139-byte record for Ken | record | confirmed |
| cartridge SRAM | 66eb | 0x4 | tamer: two words | Two 16-bit values, cleared at new game, 0 in saves; possibly money/points | u16le x2 | guessed |
| cartridge SRAM | 66ef | 0x4 | tamer: bytes 4-7 | Unknown; 0 in all saves | u8[4] | unknown |
| cartridge SRAM | 66f3 | 0x63 | tamer: item bag | 33 item slots of 3 bytes: item number (FFFF = empty) and count | 33 x (u16le item, u8 count) | confirmed |
| cartridge SRAM | 6756 | 0x6 | tamer: party order | 3 pairs (0, slot): order of the party slots | u8 pairs | confirmed |
| cartridge SRAM | 675c | 0x2 | tamer: bytes 71-72 | Unknown; 0 in all saves | u8 x2 | unknown |
| cartridge SRAM | 675e | 0x4 | tamer: area and maps | Area, map, sub-map, zone bytes (Ken starts 05 0F 01 02) | u8[4] | confirmed |
| cartridge SRAM | 6762 | 0x1 | tamer: X | Tile X position | u8 | confirmed |
| cartridge SRAM | 6763 | 0x1 | tamer: Y | Tile Y position | u8 | confirmed |
| cartridge SRAM | 6764 | 0x1 | tamer: byte 79 | Unknown; 0 in all saves | u8 | unknown |
| cartridge SRAM | 6765 | 0x1 | tamer: facing | Facing: 0 north, 1 east, 2 south, 3 west | u8 | confirmed |
| cartridge SRAM | 6766 | 0x1 | tamer: moving | 1 while stepping, 0 at rest | u8 | confirmed |
| cartridge SRAM | 6767 | 0x9 | tamer: bytes 7C-84 | Unknown; 0 in all saves | u8[9] | unknown |
| cartridge SRAM | 6770 | 0x6 | tamer: name | Tamer name in game kana codes, FF terminated | game charset, FF end | confirmed |
| cartridge SRAM | 6776 | 0x3b1 | Ryo Digimon storage | 9 Digimon records of 105 bytes, all empty; kept-monster storage | 9 x 105-byte records | likely |
| cartridge SRAM | 6b27 | 0x69 | never-filled gap | 105 bytes the packer skips between the two storage blocks (stale buffer, zero) | - | confirmed |
| cartridge SRAM | 6b90 | 0x3b1 | Ken Digimon storage | 9 Digimon records of 105 bytes, all empty | 9 x 105-byte records | likely |
| cartridge SRAM | 6f41 | 0x69 | never-filled tail | Last 105 bytes of the data block the packer never fills (zero) | - | confirmed |
| cartridge SRAM | 6faa | 0x1 | copy 0 end marker | End marker; always 03 | u8 const 0x03 | confirmed |
| cartridge SRAM | 6fab | 0x2 | copy 0 checksum | CRC-16/KERMIT over length + data + end marker, high result byte first | u16 | confirmed |
| cartridge SRAM | 6fad | 0x3a | copy 0 padding | Unused zero space after the copy | - | likely |
| cartridge SRAM | 6fe7 | 0x1 | copy 1 start marker | Start marker of the backup copy; always 02 | u8 const 0x02 | confirmed |
| cartridge SRAM | 6fe8 | 0x2 | copy 1 length | Length of the data block: always 0FA7 | u16le | confirmed |
| cartridge SRAM | 6fea | 0xfa7 | copy 1 data | Same data block as copy 0 (all fields above apply at +0xFE7) | same as copy 0 | confirmed |
| cartridge SRAM | 7f91 | 0x1 | copy 1 end marker | End marker; always 03 | u8 const 0x03 | confirmed |
| cartridge SRAM | 7f92 | 0x2 | copy 1 checksum | CRC-16/KERMIT over length + data + end marker, high result byte first | u16 | confirmed |
| cartridge SRAM | 7f94 | 0x6c | copy 1 padding | Unused zero space after the copy | - | likely |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x16000-16fe6 | 4071 | save_copy0 | writer/checker code; CRC recomputed | d000:7d79 |
| SRAM window 0x16fe7-17fcd | 4071 | save_copy1 | writer DL=1; copies byte-identical | d000:7d79 |

## Game code that changes saved values (16)

| Address | Name | Updates |
|---|---|---|
| d000:7f65 | save_game | save_staging, save_copy0, save_copy1 |
| d000:7d79 | write_save_copy | save_copy0/1 |
| d000:7ec6 | check_save_copy | (return code) |
| d000:7e62 | read_save_copy | save_staging |
| d000:80b2 | load_game | live vars |
| d000:04d8 | crc16 | (return BX) |
| d000:0504 | crc16_step | (return BX) |
| d000:7b88 | new_game | game_started, live vars |
| d000:7b98 | new_game_init | party, species, counts, names, var_0938 |
| e000:74e3 | init_tamers | tamer records, exchange, storage, var_0938 |
| d000:f254 | field_step_tick | steps words |
| e000:972e | field_step_apply | X, Y, moving |
| e000:9e08 | field_tile_event | X, Y, area, map, moving |
| d000:dfb0 | party_compact_count | party slots, order, 0D3E/0D3F |
| 6000:f91f | far_memcpy | dst |
| b000:a49d | encounter_roll | - |
