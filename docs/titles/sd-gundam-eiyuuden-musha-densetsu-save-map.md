---
id: sd-gundam-eiyuuden-musha-densetsu-save-map
title: "SD Gundam Eiyuuden: Musha Densetsu — Save map"
sidebar_label: "Save map"
slug: /titles/sd-gundam-eiyuuden-musha-densetsu-save-map
---

# SD Gundam Eiyuuden: Musha Densetsu: save map

Part of [SD Gundam Eiyuuden: Musha Densetsu](/titles/sd-gundam-eiyuuden-musha-densetsu#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sd-gundam-eiyuuden-musha-densetsu/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sd-gundam-eiyuuden-musha-densetsu/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sd-gundam-eiyuuden-musha-densetsu/sd-gundam-eiyuuden-musha-densetsu.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (58 fields, 22 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x06a0 | work memory low | Game working memory, not part of the save; changes during normal play | - | confirmed |
| cartridge SRAM | 0x06a0 | 0x0658 | live party block | Live party/unit data the game plays with; copied into the save record on saving, copied back on loading (same layout as rows at 0x111E) | struct | confirmed |
| cartridge SRAM | 0x0cf8 | 0x0001 | slot0 marker B | Start marker 'B' (0x42); cleared to 0 before writing and set last, so a cut-off save is detected | u8 const 0x42 | confirmed |
| cartridge SRAM | 0x0cf9 | 0x0424 | slot0 world block | Saved map and event state: copy of work memory 0x3980-0x3DA3 (rows below) | struct | confirmed |
| cartridge SRAM | 0x0cf9 | 0x0020 | obj x | Pixel X of each of 16 map characters (entry 0 = player) | u16le[16] | confirmed |
| cartridge SRAM | 0x0d19 | 0x0020 | obj y | Pixel Y of each of 16 map characters | u16le[16] | likely |
| cartridge SRAM | 0x0d39 | 0x0020 | obj x2 | Second X per character (movement target/shadow; entry 0 is what the map-draw path reads with the facing) | u16le[16] | likely |
| cartridge SRAM | 0x0d59 | 0x0020 | obj y2 | Second Y per character (mid-move snapshot; entries 1,2 differ from obj_y) | u16le[16] | likely |
| cartridge SRAM | 0x0d79 | 0x0020 | obj flags | Per-character flag word (values 2/3/7 seen) | u16le[16] bitflags | likely |
| cartridge SRAM | 0x0d99 | 0x0020 | obj sprite | Per-character appearance/sprite id (0x3C player, 0x53/0x4A/0x86...; 0 in unused slots 13/14) | u16le[16] | guessed |
| cartridge SRAM | 0x0db9 | 0x0020 | obj tile x | Tile column of each character (== pixel X / 16) | u16le[16] | confirmed |
| cartridge SRAM | 0x0dd9 | 0x0020 | obj tile y | Tile row of each character (== pixel Y / 16, following obj_y2) | u16le[16] | likely |
| cartridge SRAM | 0x0df9 | 0x0040 | obj aux | Per-character table, 0xFF where unused with two 4-zero gaps | bytes | unknown |
| cartridge SRAM | 0x0e39 | 0x0040 | unknown c | Mixed table: repeated pointer-ish words (0x3394 x2), small words (0x25/0x26 pattern) | bytes | unknown |
| cartridge SRAM | 0x0e79 | 0x0080 | zero pad | All zero in every save seen | - | unknown |
| cartridge SRAM | 0x0ef9 | 0x0020 | obj facing | Facing of each character (d-pad bit 1/2/4/8 -> facing 1/0/2/3; entry 0 = player; entry 15 = 6, special slot) | u16le[16] | confirmed |
| cartridge SRAM | 0x0f19 | 0x0020 | obj attr | Per-character attribute set by event commands | u16le[16] | guessed |
| cartridge SRAM | 0x0f39 | 0x0007 | unknown d | Unknown bytes (0C 2E 00 00 00 04 00 in a test save) | - | unknown |
| cartridge SRAM | 0x0f40 | 0x0001 | leader unit | Unit number of the party leader on the map (index into unit records; 6 = Musha Gundam) | u8 | likely |
| cartridge SRAM | 0x0f41 | 0x0140 | event state | Event/script progress: fields plus twelve 4-byte ROM script/data addresses (0x13AFF1, 0x13B255, 0x235125, 0x2351E7, 0x235247, 0x2351C5, 0x2351F8, 0x23B514, 0x2352E6, 0x13B2AB, 0x235142, 0x13B2AB) | mixed (u32le addrs) | guessed |
| cartridge SRAM | 0x1049 | 0x0001 | event cmd result | Event-command result byte (work 0x3CD0; values 0/1/2 written by cmd logic, 4 in a test save) | u8 | likely |
| cartridge SRAM | 0x104f | 0x0001 | event last dpad | Last-move raw d-pad bit (1/8/4 across test saves) | u8 | likely |
| cartridge SRAM | 0x1081 | 0x0091 | battle work | Battle/party bookkeeping, nearly all zero in saves: word at +0 (work 0x3D08) = battle counter, party-list copy at +9 (work 0x3D11), byte 0x0A at +0x1A (work 0x3D22) | mixed | guessed |
| cartridge SRAM | 0x1112 | 0x000b | world tail11 | Last 11 bytes of the world block (00 7B 00 FF FF FF 00 00 00 7B 00) | - | unknown |
| cartridge SRAM | 0x111d | 0x0001 | slot0 marker E | Middle marker 'E' (0x45) | u8 const 0x45 | confirmed |
| cartridge SRAM | 0x111e | 0x0658 | slot0 party block | Saved party and unit data: copy of work 0x06A0-0x0CF7 (rows below) | struct | confirmed |
| cartridge SRAM | 0x111e | 0x0001 | party count | Number of units in the party (2 in a test save) | u8 | likely |
| cartridge SRAM | 0x111f | 0x000b | party members | Unit numbers in party order, 0xFF = empty (6, 7 in a test save) | u8[11] | confirmed |
| cartridge SRAM | 0x112a | 0x000b | hdr pad1 | Zero padding (work 0x6AC-0x6B6) | - | unknown |
| cartridge SRAM | 0x1135 | 0x0002 | counter 6b7 | Script-set counter word (0 in all saves; also copied to status display var 0x231F) | u16le | guessed |
| cartridge SRAM | 0x1137 | 0x0007 | hdr pad2 | Zero padding (work 0x6B9-0x6BF) | - | unknown |
| cartridge SRAM | 0x113e | 0x0002 | val 6c0 | Unknown word, 0 in saves (written d000:9e25; read with val_6c2) | u16le | unknown |
| cartridge SRAM | 0x1140 | 0x0002 | val 6c2 | Unknown word, 1 in every save seen (only ever compared against 0) | u16le | unknown |
| cartridge SRAM | 0x1142 | 0x0002 | val 6c4 | Unknown word, 0 in saves (copied to work var 0x2FB4) | u16le | unknown |
| cartridge SRAM | 0x1144 | 0x0002 | val 6c6 | Unknown word, 0 in saves (low byte copied to 0x2F82) | u16le | unknown |
| cartridge SRAM | 0x1146 | 0x02d6 | unit records | 11 unit records of 0x42 bytes; unit n (1-11) at 0x1146 + (n-1)*0x42 (field rows below = offsets inside a record) | struct[11] | confirmed |
| cartridge SRAM | rec+0x00 | 0x0002 | unit type | Unit type/picture number from the join operand | u16le | guessed |
| cartridge SRAM | rec+0x02 | 0x0002 | unit hp | Current HP | u16le | confirmed |
| cartridge SRAM | rec+0x04 | 0x0002 | unit hp max | Maximum HP | u16le | confirmed |
| cartridge SRAM | rec+0x06 | 0x0002 | unit en | Current EN | u16le | confirmed |
| cartridge SRAM | rec+0x08 | 0x0002 | unit en max | Maximum EN | u16le | confirmed |
| cartridge SRAM | rec+0x0a | 0x0002 | unit level | Level (LV) | u16le | confirmed |
| cartridge SRAM | rec+0x0c | 0x0008 | unit stats | Four battle stats (swapped with an equipment-adjusted copy) | u16le[4] | likely |
| cartridge SRAM | rec+0x14 | 0x0002 | unit zero 14 | Set to 0 on join | u16le | guessed |
| cartridge SRAM | rec+0x16 | 0x0002 | unit exp | Experience (EX); on join set to level squared | u16le | confirmed |
| cartridge SRAM | rec+0x18 | 0x0002 | unit zero 18 | Set to 0 on join | u16le | guessed |
| cartridge SRAM | rec+0x1a | 0x0024 | unit equip | Four equipment descriptors of 9 bytes (slots at +0x1A/+0x23/+0x2C/+0x35); each copied from ROM item table f000:0x0B30 + item_id*9 | 9-byte records | likely |
| cartridge SRAM | rec+0x3e | 0x0002 | unit zero 3e | Always 0 | u16le | unknown |
| cartridge SRAM | rec+0x40 | 0x0002 | unit present | Recruited flag, set to 1 on join | u16le | likely |
| cartridge SRAM | 0x141c | 0x0004 | inv hdr | Count + tiny table header, probably items/equipment list (01 01 08 00 = work 0x99E-0x9A1) | mixed | guessed |
| cartridge SRAM | 0x1420 | 0x02f6 | gap zero | 752 zero bytes (work 0x9A2-0xC97); probably empty item/inventory storage or padding | - | unknown |
| cartridge SRAM | 0x1716 | 0x0030 | flags a | Bitflag bank A: 384 progress flags (work 0xC98-0xCC7), bit (id-1); a test save ids set: 12, 22, 131, 132, 145, 195, 219, 230 | bitflags | guessed |
| cartridge SRAM | 0x1746 | 0x0030 | flags b | Bitflag bank B: 384 flags (work 0xCC8-0xCF7), same content as bank A in every save (seen/confirmed pair or backup copy) | bitflags | guessed |
| cartridge SRAM | 0x1776 | 0x0001 | slot0 marker C | End marker 'C' (0x43) | u8 const 0x43 | confirmed |
| cartridge SRAM | 0x1777 | 0x0002 | slot0 checksum | Checksum: 16-bit sum of bytes 0x0CF9-0x111C and 0x111E-0x1775 (markers excluded) | u16le | confirmed |
| cartridge SRAM | 0x1779 | 0x0a81 | slot1 copy | Second copy of the whole record (same layout, +0xA81); written with identical content at each save | struct | confirmed |
| cartridge SRAM | 0x21fa | 0x5e06 | work memory high | Game working memory, includes live world block 0x3980-0x3DA3; not part of the save | - | confirmed |
| built-in EEPROM | 0x0000 | 0x0800 | system eeprom | Console owner data only; the game does not write it | - | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| ram:1000:0cf8 | 0xa81 | sram_save_copy0 | code d000:905b writer; recomputed sum16 test saves | d000:905b |
| ram:1000:1779 | 0xa81 | sram_save_copy1 | code base = copy# x 0xa81; diff test saves | d000:905b |

## Game code that changes saved values (26)

| Address | Name | Updates |
|---|---|---|
| d000:905b | evt_save_record | sram_save_copy0/1 (markers,  world+party blocks,  sum16) |
| d000:90f5 | evt_load_record | world_state,  party_block |
| d000:9136 | evt_verify_record | script flow (continue past operand vs jump to fail address) |
| d000:88dc | script_fetch_byte | script ptr ds:0x358/0x35a (+1); returns byte |
| d000:8910 | script_fetch_word | script ptr (+2); returns word |
| d000:839e | map_reload_after_load | map/sprite state |
| d000:a02f | evt_set_counter6b7 | counter_6b7 |
| d000:a1c5 | evt_unit_join | unit record: type,  hp,  hpmax,  en,  enmax,  level,  exp=level^2,  +0x14=0,  +0x18=0,  +0x40=1; 4 optional item words via f000:b98c |
| d000:a287 | evt_unit_retype_heal | unit type (script byte); hp=en refill from max |
| d000:a3a6 | evt_unit_heal2 | hp/en refill from max |
| d000:b3c9 | status_screen_load | 0x230f-0x2319 display copies + 0x231f aux |
| f000:87a7 | player_set_facing | obj_facing[0] + map redraw |
| f000:8782 | mapdraw_read_x2 | (display) |
| f000:8a45 | obj_set_facing | obj_facing[n] |
| f000:8a6c | obj_set_attr | obj_attr[n] |
| f000:8af0 | obj_clear_flags | obj_flags[n]=0 |
| f000:8b0c | obj_set_flag1 | obj_flags[n] bit 1 |
| f000:8b28 | obj_clear_flag1 | obj_flags[n] bit 1 |
| d000:1780 | unit_stats_swap | unit_stats (-equip-adjusted swap) |
| f000:b98c | item_grant_to_unit | unit_equip slots (via computed SRAM writes) |
| f000:b9b1 | item_desc_copy | scratch 0x67c2 (9 bytes) |
| f000:bd45 | flag_test_set | flags_a/flags_b bit (id-1) |
| d000:c868 | battle_tick | counter_3d08++ |
| d000:d647 | party_copy_to_battle | party_list_copy 0x3d11[bx] |
| d000:9d99 | evt_cmd_result | set evt_cmd_result 0x3cd0 (0/1/2) |
| d000:a4a1 | evt_dispatch | event-handler jump |
