---
id: sangokushi-ii-for-wonderswan-save-map
title: "Sangokushi II for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/sangokushi-ii-for-wonderswan-save-map
---

# Sangokushi II for WonderSwan: save map

Part of [Sangokushi II for WonderSwan](/titles/sangokushi-ii-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sangokushi-ii-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sangokushi-ii-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sangokushi-ii-for-wonderswan/sangokushi-ii-for-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: hdr_players (field 6), 1 to 2, only with a later build (not released yet). Give it as `--value` `2`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (78 fields, 36 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x478 | work scratch | Working memory the game uses while running (screen and menu buffers, counters). Not part of a save slot | - | confirmed |
| cartridge SRAM | 0x0478 | 0x1BCA | live game state | The game keeps its current game state here in cart memory. Saving copies exactly these 0x1BCA bytes into a slot, loading copies a slot back here. Field layout is the same as the slot data rows below (slot offset = this offset + 0x22A0 for slot 1) | struct | confirmed |
| cartridge SRAM | 0x2042 | 0x6CE | work scratch 2 | More working memory (name buffers, lists of pointers rebuilt at run time). Not saved | - | confirmed |
| cartridge SRAM | 0x2710 | 0x56B6 | slots | Three save slots of 0x1BD2 bytes: slot 1 at 0x2710, slot 2 at 0x42E2, slot 3 at 0x5EB4. Rows below give slot 1; the same layout applies to every slot | struct[3] | confirmed |
| cartridge SRAM | 0x2710 | 0x2 | hdr year | Year shown in the save/load list (copy of the game year) | u16le | confirmed |
| cartridge SRAM | 0x2712 | 0x1 | hdr month | Month shown in the list, stored 0-11 (shown +1) | u8 | confirmed |
| cartridge SRAM | 0x2713 | 0x1 | hdr players | "Number of human-controlled rulers; the list adds ""and N others"" when more than one" | u8 | confirmed |
| cartridge SRAM | 0x2714 | 0x2 | hdr ruler person | Person number of the current ruler, used to print the ruler name in the list | u16le | confirmed |
| cartridge SRAM | 0x2716 | 0x2 | checksum | 16-bit sum of the 0x1BCA data bytes of the slot (slot+8 .. slot+0x1BD1). Checked when loading; on mismatch the game warns the record may be broken and offers to load anyway, or erases the signature | u16le sum16 | confirmed |
| cartridge SRAM | 0x2718 | 0x1BCA | slot data | Copy of the live game state 0x0478..0x2041 | struct | confirmed |
| cartridge SRAM | 0x2718 | 0x4 | unknown 0478 | Unknown (reset to 0 at new game) | u8 x4 | guessed |
| cartridge SRAM | 0x271C | 0x2 | year | Current game year (game starts at 188 and the first turn advances to 189) | u16le | confirmed |
| cartridge SRAM | 0x271E | 0x1 | month | Current month, 0-11 (shown +1) | u8 | confirmed |
| cartridge SRAM | 0x271F | 0x1 | unknown 047f | Unknown | - | guessed |
| cartridge SRAM | 0x2720 | 0x1 | unknown 0480 | Unknown; set to 15 at new game (possibly number of rulers) | u8 | guessed |
| cartridge SRAM | 0x2721 | 0x1 | unknown 0481 | Unknown | - | guessed |
| cartridge SRAM | 0x2722 | 0x10 | ruler table 0482 | Sixteen per-ruler bytes copied from a table in the cartridge at new game; meaning unknown | u8[16] | guessed |
| cartridge SRAM | 0x2732 | 0x4 | officer ptr 0492 | Pointer to an officer record (meaning unknown) | far pointer | guessed |
| cartridge SRAM | 0x2736 | 0x10 | human flags | One byte per ruler: nonzero when that ruler is played by a person | u8[16] | likely |
| cartridge SRAM | 0x2746 | 0x44 | ruler order | List of 17 pointers to ruler records (probably the turn order) | far pointer[17] | guessed |
| cartridge SRAM | 0x278A | 0x1 | unknown 04ea | Unknown (probably position in the turn order) | u8 | guessed |
| cartridge SRAM | 0x278B | 0x1 | unknown 04eb | Unknown | - | guessed |
| cartridge SRAM | 0x278C | 0x4 | current ruler | Pointer to the ruler record whose turn it is | far pointer | confirmed |
| cartridge SRAM | 0x2790 | 0x4 | officer ptr 04f0 | Pointer to an officer record | far pointer | guessed |
| cartridge SRAM | 0x2794 | 0x1 | unknown 04f4 | Unknown; low 6 bits are used as a province number by a province screen | u8 | guessed |
| cartridge SRAM | 0x2795 | 0x1 | unknown 04f5 | Unknown | - | guessed |
| cartridge SRAM | 0x2796 | 0x4 | province ptr 04f6 | Pointer to a province record (probably the province in focus) | far pointer | guessed |
| cartridge SRAM | 0x279A | 0x1 | unknown 04fa | Unknown | u8 | guessed |
| cartridge SRAM | 0x279B | 0x1 | unknown 04fb | Unknown | - | guessed |
| cartridge SRAM | 0x279C | 0x9 | unknown 04fc | Unknown (set to FF at new game) | u8[9] | guessed |
| cartridge SRAM | 0x27A5 | 0x1 | unknown 0505 | Unknown | - | guessed |
| cartridge SRAM | 0x27A6 | 0x9 | unknown 0506 | Unknown (set to FF at new game) | u8[9] | guessed |
| cartridge SRAM | 0x27AF | 0x1 | unknown 050f | Unknown | - | guessed |
| cartridge SRAM | 0x27B0 | 0x4 | settings 0510 | Option bytes set at new game (1 and 0x5F); meaning unknown | u8 | guessed |
| cartridge SRAM | 0x27B4 | 0x1 | speed | "Message speed setting (shown as ""speed"" in the options menu)" | u8 | likely |
| cartridge SRAM | 0x27B5 | 0xB | unknown 0515 | Unknown option/state bytes | - | guessed |
| cartridge SRAM | 0x27C0 | 0x2 | unknown 0520 | Unknown | u8 | guessed |
| cartridge SRAM | 0x27C2 | 0x1351 | officers | 215 officer records of 23 (0x17) bytes; officer n at this offset + n*0x17 | struct[215] | confirmed |
| cartridge SRAM | 0x27C2 | 0x4 | off next | Link to the next officer in the same list (province list), 0 = end of list | far pointer | likely |
| cartridge SRAM | 0x27C6 | 0x2 | off unknown 04 | Unknown (0 or 1) | u16le | guessed |
| cartridge SRAM | 0x27C8 | 0x1 | off int | Intelligence | u8 | confirmed |
| cartridge SRAM | 0x27C9 | 0x1 | off war | War ability | u8 | confirmed |
| cartridge SRAM | 0x27CA | 0x1 | off charm | Charm | u8 | confirmed |
| cartridge SRAM | 0x27CB | 0x1 | off force | Which ruler this officer serves (ruler number, FF = none) | u8 | likely |
| cartridge SRAM | 0x27CC | 0x1 | off loyalty | Loyalty (FF for rulers, shown as ---) | u8 | confirmed |
| cartridge SRAM | 0x27CD | 0x1 | off service | Years in service | u8 | confirmed |
| cartridge SRAM | 0x27CE | 0x2 | off unknown 0c | Unknown (FFFF in a test save) | u16le | guessed |
| cartridge SRAM | 0x27D0 | 0x2 | off soldiers | Number of soldiers | u16le | confirmed |
| cartridge SRAM | 0x27D2 | 0x2 | off unknown 10 | Unknown (probably weapons, used for the arms value) | u16le | guessed |
| cartridge SRAM | 0x27D4 | 0x1 | off training | Training | u8 | confirmed |
| cartridge SRAM | 0x27D5 | 0x2 | off unknown 13 | Unknown | - | guessed |
| cartridge SRAM | 0x27D7 | 0x2 | off person | Person number: picks the name, face and birth year from the cartridge | u16le | confirmed |
| cartridge SRAM | 0x3B14 | 0x280 | rulers | 16 ruler records of 40 (0x28) bytes; ruler n at this offset + n*0x28 | struct[16] | confirmed |
| cartridge SRAM | 0x3B14 | 0x4 | rul officer | Pointer to the ruler officer record | far pointer | confirmed |
| cartridge SRAM | 0x3B18 | 0x4 | rul province | Pointer to the first province of this ruler (head of the province list) | far pointer | likely |
| cartridge SRAM | 0x3B1C | 0x4 | rul officer 2 | Pointer to a second officer (meaning unknown, maybe an advisor) | far pointer | guessed |
| cartridge SRAM | 0x3B20 | 0x1 | rul trust | Trust (shown as trust on the province screen) | u8 | confirmed |
| cartridge SRAM | 0x3B21 | 0x7 | rul unknown 0d | Unknown | - | guessed |
| cartridge SRAM | 0x3B28 | 0x10 | rul relations | 16 per-ruler bytes, start at 50 (probably relations with each ruler) | u8[16] | guessed |
| cartridge SRAM | 0x3B38 | 0x4 | rul unknown 24 | Unknown (FF) | - | guessed |
| cartridge SRAM | 0x3D94 | 0x549 | provinces | 41 province records of 33 (0x21) bytes; province n (1-41) at this offset + (n-1)*0x21 | struct[41] | confirmed |
| cartridge SRAM | 0x3D94 | 0x4 | prov next | Link to the next province of the same ruler | far pointer | likely |
| cartridge SRAM | 0x3D98 | 0x4 | prov officers | First officer stationed here (head of the officer list) | far pointer | likely |
| cartridge SRAM | 0x3D9C | 0x4 | prov ptr 08 | Pointer read by the province screen (meaning unknown) | far pointer | guessed |
| cartridge SRAM | 0x3DA0 | 0x4 | prov officers 2 | Second officer list (probably officers without a lord) | far pointer | guessed |
| cartridge SRAM | 0x3DA4 | 0x2 | prov gold | Gold | u16le | confirmed |
| cartridge SRAM | 0x3DA6 | 0x2 | prov food | Food | u16le | confirmed |
| cartridge SRAM | 0x3DA8 | 0x2 | prov population | Population | u16le | confirmed |
| cartridge SRAM | 0x3DAA | 0x1 | prov owner | Owning ruler number (FF = nobody) | u8 | likely |
| cartridge SRAM | 0x3DAB | 0x5 | prov unknown 17 | Unknown flag bytes | - | guessed |
| cartridge SRAM | 0x3DB0 | 0x1 | prov land | Land value | u8 | confirmed |
| cartridge SRAM | 0x3DB1 | 0x1 | prov people loyalty | Loyalty of the people | u8 | confirmed |
| cartridge SRAM | 0x3DB2 | 0x1 | prov flood | Flood control | u8 | confirmed |
| cartridge SRAM | 0x3DB3 | 0x1 | prov horses | Horses | u8 | confirmed |
| cartridge SRAM | 0x3DB4 | 0x1 | prov rice rate | Rice market rate | u8 | confirmed |
| cartridge SRAM | 0x42DD | 0x1 | unknown 203d | Unknown, one byte after the province table | - | guessed |
| cartridge SRAM | 0x42DE | 0x4 | signature | Text KOEI. A slot counts as used only when this matches; when the player refuses to load a slot with a bad checksum it is overwritten with NULL | ascii | confirmed |
| cartridge SRAM | 0x7A86 | 0x57A | work scratch 3 | Working memory after the third slot (input/random counters etc.). Not saved | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10478-12041 | 0x1bca | live_game_state | code a9e1:0346, bbfd:011a; diff a test save | new game 8000:7ef0.., month tick b000:0dfc, all game logic |
| SRAM window 0x12716 | 2 | slot1_checksum | code a9e1:02a5, bbfd:00c0; recomputed test saves | a9e1:0346 |
| SRAM window 0x12710 | 0x56b6 | slots | code a9e1:00bc, bbfd:0000; diff test saves | a9e1:0346 (via be61:0032 copy), a9e1:02e2 |

## Game code that changes saved values (15)

| Address | Name | Updates |
|---|---|---|
| a9e1:00bc | slot_header_ptr | - |
| a9e1:00f6 | slot_data_ptr | - |
| a9e1:0130 | slot_has_signature | - |
| a9e1:01c2 | draw_slot_line | - |
| a9e1:02a5 | slot_sum16 | - |
| a9e1:02e2 | write_slot_header | slot header +0/+2/+3/+4 |
| a9e1:0346 | save_to_slot | live 0x203E (KOEI),  slot n data,  checksum,  header |
| a9e1:03cd | save_menu | - |
| bbfd:00c0 | verify_slot_sum | - |
| bbfd:011a | load_slot | live 0x0478+0x1BCA |
| bbfd:0078 | erase_slot_signature | slot+0x1BCE = NULL |
| bbfd:017d | load_menu | - |
| be61:0032 | far_copy | dest |
| b000:0dd1 | month_tick | 0x047E month,  0x047C year |
| 8000:7ef0 | new_game_init (region) | whole live state cleared/initialised |
