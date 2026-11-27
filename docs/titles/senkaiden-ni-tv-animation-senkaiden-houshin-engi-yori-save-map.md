---
id: senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori-save-map
title: "Senkaiden Ni: TV Animation Senkaiden Houshin Engi Yori — Save map"
sidebar_label: "Save map"
slug: /titles/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori-save-map
---

# Senkaiden Ni: TV Animation Senkaiden Houshin Engi Yori: save map

Part of [Senkaiden Ni: TV Animation Senkaiden Houshin Engi Yori](/titles/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori.sram), [console's built-in EEPROM (2,048 bytes)](/saves/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: map id (field 17), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (63 fields, 36 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 15 | live magic | Same 15-byte marker as the saved copy, written into the live area just before every save (taken from ROM) | ascii+bytes | confirmed |
| cartridge SRAM | 0000 | 9984 | live game area (not the save itself) | Battery memory 0000-26FF is the game's working memory for the whole adventure (flags, money, items, characters, map). It is NOT the save: the game copies it to 5900 when you save and copies it back on Continue. Field meanings below are given at saved-copy offsets (live offset = saved offset - 5900) | - | confirmed |
| cartridge SRAM | 2700 | 12800 | work memory (not saved) | Scratch memory used during play (screen and window state, sound, input); changes every frame, never copied into the save. Cleared together with everything else at power-on when there is no valid save | - | confirmed |
| cartridge SRAM | 2E10 | 4 | name-check counter | Small record (AC, counter, flag, XOR check) that the game updates at power-on after comparing the console owner's name with a list of 8 names in ROM; lives in work memory, so it only survives while a valid save keeps the memory from being cleared | u8 x4 | likely |
| cartridge SRAM | 5900 | 15 | save magic | Fixed marker "000925190422" + 00 FF 00 (looks like a build date 2000-09-25 19:04:22). A save counts only if this matches and the checksum matches; otherwise all 32 KB are cleared at power-on | ascii+bytes | confirmed |
| cartridge SRAM | 590F | 33 | zero padding | Always zero in every save image | - | confirmed |
| cartridge SRAM | 5930 | 4096 | story flags | Event/story flags, one bit each: flag n is bit (n AND 7) of byte 5930 + n/8 (32768 flags). Set, cleared and tested by event scripts. In the early natural save flags 10, 20, 100 and 102 are set | bitflags | confirmed |
| cartridge SRAM | 6930 | 3 | money | Money shown in the field menu; reduced by price x quantity when buying | u24le | likely |
| cartridge SRAM | 6933 | 3 | reward total | 24-bit total that grows after battles/events by an amount the battle code leaves in console memory, capped at 300000; 500 in the natural saves (set during the opening events) | u24le | guessed |
| cartridge SRAM | 6936 | 48 | inventory item ids | Item numbers of the normal inventory (ids below 5B), 0 = empty slot; all empty in the natural saves | u8 x48 | confirmed |
| cartridge SRAM | 6966 | 48 | inventory counts | How many of each item in the slot above | u8 x48 | confirmed |
| cartridge SRAM | 6996 | 24 | key item ids | Item numbers of important items (ids 5B and up), 0 = empty | u8 x24 | confirmed |
| cartridge SRAM | 69AE | 24 | key item counts | Count for each important item slot | u8 x24 | confirmed |
| cartridge SRAM | 69C6 | 1342 | character records | 22 records of 61 bytes, one per character id 1-22 (record = 69C6 + (id-1) x 61). Pre-filled from a ROM table at new game, then initialised field by field | struct x22 | confirmed |
| cartridge SRAM | 69C6+r | 1 | record: id | Character number (1-22) | u8 | confirmed |
| cartridge SRAM | 69C7+r | 1 | record: table byte 1 | Small value from the ROM table (0-4), never written by the init routine | - | guessed |
| cartridge SRAM | 69C8+r | 1 | record: table byte 2 | From the ROM table, always 0 | - | guessed |
| cartridge SRAM | 69C9+r | 1 | record: two nibbles | High and low nibble from two table values (likely class/element and type) | nibbles | guessed |
| cartridge SRAM | 69CA+r | 1 | record: level | Level (the hero's record holds 1, shown as LV 1 in the field menu) | u8 | likely |
| cartridge SRAM | 69CB+r | 1 | record: table byte 5 | From the ROM table, always 0, never written by the init routine | - | guessed |
| cartridge SRAM | 69CC+r | 2 | record: experience? | 16-bit value from the table (500 for the hero, 0 for others; same number as the reward total) | u16le | guessed |
| cartridge SRAM | 69CE+r | 2 | record: current HP | Current hit points (hero: 430) | u16le | confirmed |
| cartridge SRAM | 69D0+r | 2 | record: current EP | Current energy points (hero: 38) | u16le | confirmed |
| cartridge SRAM | 69D2+r | 2 | record: max HP | Maximum hit points | u16le | confirmed |
| cartridge SRAM | 69D4+r | 2 | record: max EP | Maximum energy points | u16le | confirmed |
| cartridge SRAM | 69D6+r | 7 | record: stats | Seven one-byte values from the character table (+10..+16), most likely the battle stats shown under ability | u8 x7 | likely |
| cartridge SRAM | 69DD+r | 1 | record: cleared byte | Cleared to 0 at init, stays 0 | u8 | guessed |
| cartridge SRAM | 69DE+r | 1 | record: skill count | Number of nonzero skills in the list below | u8 | confirmed |
| cartridge SRAM | 69DF+r | 36 | record: skills | 9 entries of 4 bytes: 16-bit skill number + 2 bytes that stay 0 | u16le+2 x9 | likely |
| cartridge SRAM | 6F04 | 128 | zero padding | Always zero in every save image | - | confirmed |
| cartridge SRAM | 6F84 | 1 | new-game marker | Set to 4 when a new game starts; purpose not known | u8 | guessed |
| cartridge SRAM | 6F85 | 1 | zero | Always zero | - | confirmed |
| cartridge SRAM | 6F86 | 2 | map id | Current map: 0000 corridor/temple areas, 0100 town area, 0280 first room | u16le | likely |
| cartridge SRAM | 6F88 | 1 | position X | Hero tile X; +2 walking right 6 steps, -3 walking left 6 steps | u8 | likely |
| cartridge SRAM | 6F89 | 1 | position Y | Hero tile Y; -2 walking up 6 steps | u8 | likely |
| cartridge SRAM | 6F8A | 1 | camera X | Camera/scroll tile X, follows the hero (clamped per map) | u8 | likely |
| cartridge SRAM | 6F8B | 1 | camera Y | Camera/scroll tile Y, follows the hero | u8 | likely |
| cartridge SRAM | 6F8C | 2 | zero | Always zero | - | confirmed |
| cartridge SRAM | 6F8E | 2 | step counter | Changes on every step (animation/step counter); loading a save clears the low 2 bits of the high byte | u16le | likely |
| cartridge SRAM | 6F90 | 1 | zero | Always zero | - | confirmed |
| cartridge SRAM | 6F91 | 1 | room-load flag | 0xFE once right after the first room loads, else 0 | - | guessed |
| cartridge SRAM | 6F92 | 2 | constant 0x08E7 | Fixed value once play starts (0 before); purpose not known | u16le | guessed |
| cartridge SRAM | 6F94 | 2 | zero | Always zero | - | confirmed |
| cartridge SRAM | 6F96 | 1 | field byte | Set to 0 together with the word below | - | guessed |
| cartridge SRAM | 6F97 | 1 | zero | Always zero | - | confirmed |
| cartridge SRAM | 6F98 | 2 | field word 100 | Always 100 during play | u16le | guessed |
| cartridge SRAM | 6F9A | 2 | field word 1000 | Always 1000 during play | u16le | guessed |
| cartridge SRAM | 6F9C | 1 | zero | Always zero | - | confirmed |
| cartridge SRAM | 6F9D | 1 | map flag | 1 only while on map 0100, else 0 | - | guessed |
| cartridge SRAM | 6F9E | 2802 | current map data | Data of the map you are standing on (attribute bytes, then 16-bit tile entries); rebuilt whenever the map changes and restored as is on Continue. Attribute bit 7 marks visited tiles | u8 / u16le | likely |
| cartridge SRAM | 7A90 | 1231 | console memory snapshot | Copy of console internal memory 00D0-059E (the running game's own variables: party, menu state, play counters) taken at the moment of saving and copied back on Continue | bytes | confirmed |
| cartridge SRAM | 7F5F | 2 | ROM bank numbers | The two ROM bank registers in use when saving (E4 and EF), restored on Continue | u8 x2 | confirmed |
| cartridge SRAM | 7F61 | 157 | zero padding | Always zero in every save image | - | confirmed |
| cartridge SRAM | 7FFE | 2 | checksum | Checksum over 5900-7FFD: start with two zero bytes A (low) and B (high); for each byte: B = 2xB, A = A + byte, B = B + A (all 8-bit). Stored as A, B. Recomputed on three distinct saves; all match | u16le | confirmed |
| built-in EEPROM | 0000 | 7 | shared-record order | Recency list for the 7 shared records the console's internal memory holds for linked games (0 = most recently written). After saving, record 1 is 0 and the others 6 | u8 x7 | confirmed |
| built-in EEPROM | 0007 | 5 | reserved | Zero | - | guessed |
| built-in EEPROM | 000C | 2 | shared record 1: game key | Key 6 = this game's link record | u16le | confirmed |
| built-in EEPROM | 000E | 3 | shared record 1: progress flags | Bit list written on every save for other games to read: bits 0-21 = story flags 9001-9022 | bitflags | confirmed |
| built-in EEPROM | 0011 | 1 | shared record 1: reserved | Always 0 (no flag writes target this byte) | - | confirmed |
| built-in EEPROM | 0012 | 1 | shared record 1: progress bits | Byte 4: bits 0-3 = owning items 70, 72, 6F, 71, bits 4-6 = story flags 8050-8052, bit 7 = story flag 8000 | bitflags | confirmed |
| built-in EEPROM | 0013 | 3 | shared record 1: reserved | Always 0 | - | confirmed |
| built-in EEPROM | 0016 | 1 | shared record 1: version | Always 8 | u8 | confirmed |
| built-in EEPROM | 0017 | 1 | shared record 1: check | XOR of the 9 bytes before it | u8 | confirmed |

## Saved fields (17)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x15900-1590e | 15 | save_magic | code 6000:41cb; boot-time reads 6000:41eb | 6000:4175 (copy of live 10000) |
| SRAM window 0x1590f-1592f | 33 | save_pad_590f | survey all saves | 6000:4175 |
| SRAM window 0x15930-1692f | 4096 | save_flags | code 6000:4175 copy; diff at save step | 6000:4175 |
| SRAM window 0x16930-16932 | 3 | save_money | code copy | 6000:4175 |
| SRAM window 0x16933-16935 | 3 | save_reward_total | code copy | 6000:4175 |
| SRAM window 0x16936-169c5 | 144 | save_items | code copy | 6000:4175 |
| SRAM window 0x169c6-16f03 | 1342 | save_char_records | code copy | 6000:4175 |
| SRAM window 0x16f04-16f85 | 130 | save_pad_zero | survey all saves | 6000:4175 |
| SRAM window 0x16f86-16f9d | 24 | save_field_pos | code copy; position diffs | 6000:4175 |
| SRAM window 0x16f9e-17a8f | 2802 | save_map | code copy; map-change diffs | 6000:4175 |
| SRAM window 0x17a90-17f5e | 1231 | save_iram_image | code 6000:4333 then copy | 6000:4175 |
| SRAM window 0x17f5f-17f60 | 2 | save_rom_banks | code 6000:434d | 6000:434f |
| SRAM window 0x17f61-17ffd | 157 | save_pad_tail | survey all saves | 6000:4175 |
| SRAM window 0x17ffe-17fff | 2 | save_checksum | code; recomputed 3 distinct saves | 6000:4189 |
| i0000-i0006 | 7 | ieep_link_order | code F000:01d9; diff at save step | F000:01d9 |
| i0007-i000b | 5 | ieep_reserved | survey | - |
| i000c-i0017 | 12 | ieep_link_record_1 | code F000:02fc; diff at save step | F000:02fc (via 3000:587e fn 0x0b) |

## Game code that changes saved values (37)

| Address | Name | Updates |
|---|---|---|
| 6000:4145 | save_game | live_magic,  sram 2190-2660,  save image 15900-17ffd,  save_checksum,  internal EEPROM link record |
| 6000:4333 | stash_iram_to_sram | sram 12190-1265e,  1265f-12660 |
| 6000:4354 | restore_iram_from_sram | iram 000d0-0059e,  ports c2/c3 |
| 6000:419e | load_game | live SRAM 10000-126ff,  iram via 6000:4354,  168f bits |
| 6000:41cb | check_save (ZF=valid) | - |
| 6000:0e2c | power_on_init | clears all 32 KB SRAM if check_save fails |
| 5000:074e | title_screen | menu with Continue when save valid,  else straight to new game |
| 5000:08aa | continue_handler | loads save on Continue menu choice |
| 5000:28bd | menu_record_direct | calls save_game (no previous save path) |
| 5000:2926 | menu_record_overwrite | calls save_game (after overwrite confirm) |
| 6000:52b1 | scripted_save | loads save,  sets flags 2, 4/5, 6 and key item 70,  saves again,  reboots |
| 6000:4110 | new_game_format | clears 32 KB,  6000:7280,  6000:1906,  writes live_magic |
| 6000:7280 | new_game_reset | clears 0010-002f,  flags 0030-102f,  items; copies 22 character records from ROM ds:16d0; 1684=4 |
| 6000:1906 | init_char_records | char_records fields,  money=0,  reward_total=0 |
| 6000:71c4 | char_record_ptr(id) | - |
| 6000:71f6 | flag_test | - |
| 6000:720e | flag_set | story_flags |
| 6000:721c | flag_clear | story_flags |
| 6000:723a | flag_addr | - |
| 5000:afea | item_count | - |
| 5000:b01c | item_find_free | - |
| 5000:affb | (same function as 5000:afea) | - |
| 5000:b017 | keyitem_count_read | - |
| 5000:b048 | item_add | inventory/key_items |
| 5000:c3bb | buy_items | money -= price*qty,  inventory |
| 5000:c420 | afford_check | - |
| 5000:c94e | money_display | - |
| 6000:1723 | after_battle_writeback | inventory from iram 08b2,  reward_total += iram 079e (cap 300000) |
| 6000:1616 | field_char_scan | - |
| 6000:e7ac | record_writer | char_records |
| 3000:02ae (bank EF) | build_link_record | iram 1fc0-1fc9 |
| 3000:5848 (bank EF) | read_link_record | ES:DI stored record |
| 3000:587e (bank EF) | write_link_record | record byte8=8,  byte9=xor; internal EEPROM key 6 if changed |
| 3000:038c (bank EF) | link_after_load | 168f &= 0xfc |
| 3000:039c (bank EF) | field_vars_init | 1696=0,  1698=100 |
| F000:0020 | ieep_shared_lib | internal EEPROM words 0-0x3f (fn 0x01 owner name,  0x0a read record,  0x0b write record,  LRU of 7 keyed records) |
| 3000:58d0 (bank EF) | owner_name_check | sram 12e10-12e13 |
