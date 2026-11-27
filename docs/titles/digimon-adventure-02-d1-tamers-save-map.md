---
id: digimon-adventure-02-d1-tamers-save-map
title: "Digimon Adventure 02: D1 Tamers — Save map"
sidebar_label: "Save map"
slug: /titles/digimon-adventure-02-d1-tamers-save-map
---

# Digimon Adventure 02: D1 Tamers: save map

Part of [Digimon Adventure 02: D1 Tamers](/titles/digimon-adventure-02-d1-tamers#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digimon-adventure-02-d1-tamers/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digimon-adventure-02-d1-tamers/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digimon-adventure-02-d1-tamers/digimon-adventure-02-d1-tamers.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Player X position (field 62), 11 to 9 in both save copies, only with a later save definition (not released yet) and `--all-copies`. Give it as `--value` `9`. In Swankit v0.1.1, field 62 changes only the copy the game ignores when both copies are valid, so the edit has no effect. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (71 fields, 21 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 24576 | work memory | Working memory the game uses while running (not part of the save; rewritten at power-on and during play) | - | confirmed |
| cartridge SRAM | 0x6000 | 1 | start marker | Copy A start marker, always 2; the loader rejects the copy if it is not 2 | u8 | confirmed |
| cartridge SRAM | 0x6001 | 2 | body length | Length of the save body: 0x0903 (2307). The end marker sits at 0x003+length and the checksum right after it | u16le | confirmed |
| cartridge SRAM | 0x6003 | 16 | magic | "Game ID text ""デジアド02_V0001"" (half-width katakana) plus a zero byte, copied from the cartridge; loading compares all 16 bytes and treats a mismatch as a bad copy" | ASCII/JIS X 0201 | confirmed |
| cartridge SRAM | 0x6013 | 312 | party records | Three partner Digimon records of 104 (0x68) bytes each, in party slot order (layout in the rows below; record 2 at +0x68, record 3 at +0xD0) | 3 x 104-byte record | confirmed |
| cartridge SRAM | 0x6013 | 1 | rec in use | Record 1: Slot used flag (0 = empty slot; the party is packed so empty slots move to the end) | u8 | likely |
| cartridge SRAM | 0x6014 | 2 | rec species | Record 1: Digimon species number (new game creates 0xBE, 0xC5, 0x02 = ブイモン, ワームモン, アグモン) | u16le | confirmed |
| cartridge SRAM | 0x6016 | 6 | rec name | Record 1: Digimon name in the game's own text code, padded with 0xFF (99 5B 7C 87 = ブイモン, 85 AB 7A 7C 87 = ワームモン, 5A 8A 7C 87 = アグモン) | game text code, 0xFF-padded | confirmed |
| cartridge SRAM | 0x601c | 2 | rec hp | Record 1: H (hit points) current | u16le | confirmed |
| cartridge SRAM | 0x601e | 2 | rec hp max | Record 1: H maximum | u16le | confirmed |
| cartridge SRAM | 0x6020 | 2 | rec a | Record 1: A stat current (38 for ブイモン) | u16le | likely |
| cartridge SRAM | 0x6022 | 2 | rec a max | Record 1: A stat maximum | u16le | likely |
| cartridge SRAM | 0x6024 | 2 | rec p | Record 1: P stat current (14 for ブイモン) | u16le | likely |
| cartridge SRAM | 0x6026 | 2 | rec p max | Record 1: P stat maximum | u16le | likely |
| cartridge SRAM | 0x6028 | 1 | rec s | Record 1: S stat current (20 for ブイモン) | u8 | likely |
| cartridge SRAM | 0x6029 | 1 | rec s max | Record 1: S stat maximum | u8 | likely |
| cartridge SRAM | 0x602a | 2 | rec unknown 17 | Record 1: Two equal bytes (50/50, 45/45, 40/40); probably another current/maximum stat pair not shown on the status pages | u8 x2 | guessed |
| cartridge SRAM | 0x602c | 2 | rec d | Record 1: D (digi-points) current | u16le | confirmed |
| cartridge SRAM | 0x602e | 2 | rec d max | Record 1: D maximum | u16le | confirmed |
| cartridge SRAM | 0x6030 | 3 | rec unknown 1d | Record 1: Unknown (FF 00 00 in all three) | bytes | guessed |
| cartridge SRAM | 0x6033 | 1 | rec unknown 20 | Record 1: Set to 2 for each partner at new game | u8 | guessed |
| cartridge SRAM | 0x6034 | 2 | rec prev species | Record 1: Second species number: 0xBD for ブイモン, 0 for the others; set at new game (maybe the form it came from) | u16le | guessed |
| cartridge SRAM | 0x6036 | 2 | rec base species | Record 1: Third species number, equal to the starting species (0xBE, 0xC5, 0x02); set at new game (maybe the base/partner form) | u16le | guessed |
| cartridge SRAM | 0x6038 | 8 | rec list 25 | Record 1: Eight bytes, all 0xFF (empty list) | bytes | guessed |
| cartridge SRAM | 0x6040 | 16 | rec counters 2d | Record 1: Small counters/values (04/0E/08 at +0x2d, 1 at +0x31, 00-07 02 at +0x35, 1 at +0x39) | bytes | guessed |
| cartridge SRAM | 0x6050 | 16 | rec list 3d | Record 1: Sixteen bytes, all 0xFF (empty list) | bytes | guessed |
| cartridge SRAM | 0x6060 | 1 | rec unknown 4d | Record 1: Unknown (0) | u8 | guessed |
| cartridge SRAM | 0x6061 | 20 | rec list 4e | Record 1: Twenty bytes, all 0xFF (empty list) | bytes | guessed |
| cartridge SRAM | 0x6075 | 6 | rec tail | Record 1: Unknown (00 00 00 00 9D 00 in all three) | bytes | guessed |
| cartridge SRAM | 0x614b | 1 | party count | Number of Digimon in the party (3); a received Digimon is added only while it is below 3 | u8 | confirmed |
| cartridge SRAM | 0x614c | 238 | species bytes | One byte per Digimon species (238 species); new game clears all, a test setting sets all to 1 (maybe per-species unlock state) | u8 x238 | guessed |
| cartridge SRAM | 0x623a | 1 | buffer gap 1 | Not filled by the save routine (one byte between two copied blocks); holds whatever the save buffer had, and is covered by the checksum | - | confirmed |
| cartridge SRAM | 0x623b | 1 | started flag | Set to 1 when a new game starts | u8 | guessed |
| cartridge SRAM | 0x623c | 14 | unknown 3868 | Unknown bytes (first one cleared at new game) | bytes | guessed |
| cartridge SRAM | 0x624a | 60 | species seen bits | Seen/registered marks for the 238 species, 2 bits per species (bit 1 of each pair = registered); new game registers ブイモン, ワームモン, アグモン; party species are marked on every map load; the Digimon list is built from it | 2-bit flags x238 | confirmed |
| cartridge SRAM | 0x6286 | 9 | unknown 38b2 | Unknown bytes after the seen marks | bytes | guessed |
| cartridge SRAM | 0x628f | 4 | unknown 377c | Two words cleared at new game (possibly the BIT money, 0 in the item screen) | u16le x2 | guessed |
| cartridge SRAM | 0x6293 | 4 | unknown 3780 | Unknown | bytes | guessed |
| cartridge SRAM | 0x6297 | 6 | formation | Battle formation: for each of the 3 party slots a pair (cell number, Digimon slot) | u8 pairs x3 | confirmed |
| cartridge SRAM | 0x629d | 2 | unknown 378a | Unknown | bytes | guessed |
| cartridge SRAM | 0x629f | 66 | item list | Item list: up to 33 item numbers, 0 = empty; new game gives items 1 and 2 (D-3 and D-terminal in the item screen) | u16le x33 | likely |
| cartridge SRAM | 0x62e1 | 1 | item count | Number of items in the list (2) | u8 | likely |
| cartridge SRAM | 0x62e2 | 102 | list 37cf | Second list of 51 words cleared at new game | u16le x51 | guessed |
| cartridge SRAM | 0x6348 | 1 | unknown 3835 | Unknown | u8 | guessed |
| cartridge SRAM | 0x6349 | 1 | area select | Area/chapter selector; the map number is chosen from it (and from story progress) | u8 | likely |
| cartridge SRAM | 0x634a | 1 | map id | Current map number (4 in a test save) | u8 | likely |
| cartridge SRAM | 0x634b | 1 | room x | Room column on the current map (map table: map*35 + 8 + row*5 + column) | u8 | likely |
| cartridge SRAM | 0x634c | 1 | room y | Room row on the current map | u8 | likely |
| cartridge SRAM | 0x634d | 1 | player x | Player position X inside the room (16-wide grid) | u8 | likely |
| cartridge SRAM | 0x634e | 1 | player y | Player position Y inside the room | u8 | likely |
| cartridge SRAM | 0x634f | 17 | flags 383c | Single-byte flags/counters cleared or set at new game (0x383D, 0x383E, 0x3841, 0x3847, 0x3848, 0x3849, 0x384C) | bytes | guessed |
| cartridge SRAM | 0x6360 | 1 | story progress | Story progress counter; map choice compares it with 7, 0x16, 0x1A, 0x1F | u8 | likely |
| cartridge SRAM | 0x6361 | 11 | flags 384e | Bytes including 3 cleared at new game (0x3850-0x3852); a test save has 1 at 0x3855 and 0x3856 | bytes | guessed |
| cartridge SRAM | 0x636c | 6 | player name | Player (tamer) name in the game's own text code, padded with 0xFF; a test save holds the default name set at new game | game text code, 0xFF-padded | likely |
| cartridge SRAM | 0x6372 | 936 | stored records | Nine more 104-byte Digimon records (same size as the party records); new game clears the first byte of each (likely Digimon kept outside the party) | 9 x 104-byte record | guessed |
| cartridge SRAM | 0x671a | 104 | buffer gap 2 | Not filled by the save routine: room for a tenth 104-byte record that is never copied (only nine of the ten records cleared at new game are saved); covered by the checksum | - | confirmed |
| cartridge SRAM | 0x6782 | 16 | block 4894 head | 16 bytes set from the cartridge at new game (23 23 then zeros) | bytes | guessed |
| cartridge SRAM | 0x6792 | 1 | block 4894 mode | Cleared at new game | u8 | guessed |
| cartridge SRAM | 0x6793 | 9 | block 4894 slots | Nine slots, 0xFF = empty | bytes | likely |
| cartridge SRAM | 0x679c | 218 | block 4894 mid | Unknown, zero in a test save | bytes | guessed |
| cartridge SRAM | 0x6876 | 13 | default text 4988 | Text in the game's own code (12 characters + 0xFF) copied from the cartridge at new game | game text code | guessed |
| cartridge SRAM | 0x6883 | 115 | block 4894 tail | Unknown, zero in a test save | bytes | guessed |
| cartridge SRAM | 0x68f6 | 16 | block 390e | Sixteen bytes cleared at new game | bytes | guessed |
| cartridge SRAM | 0x6906 | 1 | end marker | Copy A end marker, always 3 | u8 | confirmed |
| cartridge SRAM | 0x6907 | 2 | checksum | CRC-16/KERMIT (reflected 0x1021, start 0, no final XOR) over bytes 0x6001-0x6906 (length, body and end marker), stored low byte first | u16le CRC | confirmed |
| cartridge SRAM | 0x6909 | 58 | gap a | Not written by the save | - | confirmed |
| cartridge SRAM | 0x6943 | 2371 | copy b | Second copy of the whole save, same layout as 0x6000-0x6942 (both copies are written on every save; at load a bad copy is rewritten from the good one) | copy | confirmed |
| cartridge SRAM | 0x7286 | 890 | unused 7286 | Not used by the save | - | likely |
| cartridge SRAM | 0x7600 | 136 | incoming record | Inbox for one Digimon record: 16-byte game ID at 0x7600 and again at 0x7678 with a 104-byte record at 0x7610; at load, if both IDs match and the party has fewer than 3, the record is added to the party, the game re-saves and the inbox is cleared | ID + 104-byte record | likely |
| cartridge SRAM | 0x7688 | 2424 | unused tail | Not used by the save | - | likely |
| built-in EEPROM | 0x000 | 2048 | console owner data | Console owner profile; not written by the game save | - | confirmed |

## Saved fields (1)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x12670 | 0x909 | save_buffer | code a000:adc1/abd5/aeca | a000:adc1,a000:abd5 |

## Game code that changes saved values (17)

| Address | Name | Updates |
|---|---|---|
| a000:adc1 | save_game | save_buffer 0x12670,  SRAM 0x6000-0x6908 and 0x6943-0x724b |
| a000:abd5 | save_frame_copy | SRAM copy n (0x6000+n*0x943): 02,  length,  body,  03,  CRC |
| a000:2169 | crc16_kermit_bytes | - |
| a000:ad22 | save_check_copy | - |
| a000:acbe | save_read_copy | save_buffer |
| a000:aeca | load_game | all saved working fields; repairs a bad copy; merges inbox 0x17600 into party and re-saves |
| d000:97b3 | title_check_save | title menu state |
| d000:987d | title_menu_select | - |
| d000:90a4 | load_and_build_lists | species list 0x10c0e/count 0x10c0c |
| c000:0398 | script_cmd_save | - |
| e000:9ba3 | new_game | started_flag |
| e000:9bb3 | new_game_init | party_records, party_count, species_bytes, player_name, block_390e, block_4894 |
| c000:1263 | new_game_init_progress | progress_block, flags_3868, stored_records |
| b000:3f09 | party_compact | party_records, formation |
| c000:137b | map_enter | species_seen_bits, map_id, player_y |
| c000:24a0 | pick_map | map_id |
| e000:1ece | init_block_4894 | block_4894 |
