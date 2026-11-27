---
id: langrisser-millennium-ws-the-last-century-save-map
title: "Langrisser Millennium WS: The Last Century — Save map"
sidebar_label: "Save map"
slug: /titles/langrisser-millennium-ws-the-last-century-save-map
---

# Langrisser Millennium WS: The Last Century: save map

Part of [Langrisser Millennium WS: The Last Century](/titles/langrisser-millennium-ws-the-last-century#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/langrisser-millennium-ws-the-last-century/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/langrisser-millennium-ws-the-last-century/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/langrisser-millennium-ws-the-last-century/langrisser-millennium-ws-the-last-century.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (33 fields, 15 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 3314 | live game state | The game keeps its whole current state here while playing (the chip doubles as main memory). Saving copies these bytes as they are into a save slot; loading copies them back. Same layout as the slot rows below (offset 0000 here = offset 4004 in slot 1) | record (see 4004 rows) | confirmed |
| cartridge SRAM | 0cf2 | 13070 | work memory | Scratch memory and stack used while playing; never saved | - | confirmed |
| cartridge SRAM | 4000 | 4 | slot 1 signature | Text LANG, copied from the start of the program. A slot without it is shown as empty (no data) | ASCII | confirmed |
| cartridge SRAM | 4004 | 1 | scenario number | Scenario the save belongs to; the load list shows it as Scenario N continued. 1 on a new game | u8 | confirmed |
| cartridge SRAM | 4005 | 2 | turn counter | Battle turn number. Set to 0 when a scenario battle is set up, +1 each turn (2000 wraps to 1000). ffff = not set yet. On load, a non-zero value resumes the battle instead of the preparation menu | u16le | confirmed |
| cartridge SRAM | 4007 | 1 | option 1 | On/off setting from the options menu; picks a message/wait speed value (1 or 4) | u8 0/1 | likely |
| cartridge SRAM | 4008 | 1 | option 2 | On/off setting from the options menu; skips a display step when set (exact meaning not checked) | u8 0/1 | guessed |
| cartridge SRAM | 4009 | 1 | music off | Options menu: 1 = background music off | u8 bit0 | likely |
| cartridge SRAM | 400a | 2 | money | Money in units of 10 (100 = 1000P shown). Capped at 9999 | u16le x10 | confirmed |
| cartridge SRAM | 400c | 7 | hero creation result | Values set during the opening question sequence (observed 02 01 02 01 01 00 00); they also seed the hero record stats bytes +20/+21 | bytes | guessed |
| cartridge SRAM | 4013 | 1 | item count | Number of items held (max 64) | u8 | confirmed |
| cartridge SRAM | 4014 | 128 | item list | Items held, kept sorted by id; ffff = empty. 64 entries of 2 bytes: item id, then a second byte (ff when newly added; 01 seen on the held item, probably an owner/status value). Only entries with second byte ff can be removed | 64 x (u8 id, u8 sub) | likely |
| cartridge SRAM | 4094 | 128 | event flags | 1024 story/event flags, one bit each: flag n is bit (n mod 16) of the word at +((n/16)*2) | bitflags | confirmed |
| cartridge SRAM | 4114 | 224 | battle tally list | Up to 32 entries of 7 bytes, one per commander taking part: status flags, character id, defeat counter (starts 0), mercenary type, mercenary count, map-unit byte 1, sortie byte +1b | 7-byte entries | confirmed |
| cartridge SRAM | 41f4 | 1 | battle tally count | Number of entries in the battle tally list | u8 | confirmed |
| cartridge SRAM | 41f5 | 1276 | character roster | 22 character records of 58 bytes (id first: 1 Shion, 2 Tiana...; last slot empty). Same layout as the sortie table; records move between the two when commanders are placed | 22 x 58-byte records | likely |
| cartridge SRAM | 46f1 | 1 | sortie table: character id | First of 12 sortie records of 58 bytes: the commanders and guests of the current scenario. Byte 0 = character id (1 Shion, 2 Tiana, 3 Rukman in the verified save) | u8 | likely |
| cartridge SRAM | 46f4 | 1 | character record: class | Class id (record +3): 83 = Fighter, 86 = Royal Guard | u8 | likely |
| cartridge SRAM | 4701 | 1 | sortie record: mercenary type | Type of mercenary hired for this commander (record +16): 1 soldier (40P), 7 pike (60P) | u8 | confirmed |
| cartridge SRAM | 4702 | 1 | sortie record: mercenary count | Number of mercenaries hired for this commander (record +17) | u8 | confirmed |
| cartridge SRAM | 4703 | 2 | sortie record: unit pointer | Address of this commander's map unit in the unit table (record +18) | u16le | likely |
| cartridge SRAM | 4709 | 1 | character record: has item | Record +24: 1 on the commander holding the item, else 0 | u8 | likely |
| cartridge SRAM | 470d | 1 | sortie record: status flags | Record +28: bit 7 = record takes part in the battle | bitflags | likely |
| cartridge SRAM | 4715 | 1 | character record: level | Commander level (record +36); matches the commander screen | u8 | confirmed |
| cartridge SRAM | 4716 | 1 | character record: equipped item | Equipped item id (record +37), 0 = none | u8 | likely |
| cartridge SRAM | 46f2 | 57 | sortie record: other fields | Rest of each 58-byte record (+4..+15 stats/setup, +20..+23, +25..+27 stat bytes, +38..+57 unused zeros) not decoded | bytes | guessed |
| cartridge SRAM | 49a9 | 845 | map unit table | 65 map units of 13 bytes (commander and mercenary pieces; byte 1 is copied into the tally). Full layout not decoded | 13-byte entries | likely |
| cartridge SRAM | 4cf6 | 2 | slot 1 checksum | 16-bit sum of the 3314 data bytes 4004-4cf5 (signature not included) | u16le | confirmed |
| cartridge SRAM | 4cf8 | 1779 | slot 2 | Second save slot: LANG + first 1773 bytes of the game state (header, items, flags, tally, roster; no sortie or map units) + 16-bit sum. Written by a separate save routine; the screen that offers it was not reached (empty in all saves here) | record | likely |
| cartridge SRAM | 53eb | 1779 | slot 3 | Third save slot, same layout as slot 2 | record | likely |
| cartridge SRAM | 5ade | 6878 | backup copy | Second copy of 4000-5add (all three slots), written right after the first. At load, a slot whose sum fails is repaired from the other copy | copy | confirmed |
| cartridge SRAM | 75bc | 2628 | unused | Zero in every save seen | - | likely |
| built-in EEPROM | 0000 | 128 | unused | Not used by this game | - | likely |

## Saved fields (6)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x14000-14003 | 4 | sram_slot1_magic | code 4000:0095/0100; boot read trace pc 4000:010a | 4000:006f |
| SRAM window 0x14004-14cf5 | 3314 | sram_slot1_record | recomputed equal to 10000-10cf1 in every valid save | 4000:006f |
| SRAM window 0x14cf6-14cf7 | 2 | sram_slot1_sum | recomputed over 16 valid saves, all match | 4000:006f |
| SRAM window 0x14cf8-155ea | 1779 | sram_slot2 | code 4000:025b, e000:aeb6 | 4000:006f via e000:aeb6 |
| SRAM window 0x155eb-15add | 1779 | sram_slot3 | code 4000:026d, e000:aec0 | 4000:006f via e000:aeb6 |
| SRAM window 0x15ade-175bb | 6878 | sram_slots_mirror | code 4000:008c, 4000:00b4 | 4000:006f |

## Game code that changes saved values (29)

| Address | Name | Updates |
|---|---|---|
| 4000:006f | save_slot(di = slot offset 0/0cf8/13eb) | sram_slot1/2/3 + sram_slots_mirror (LANG,  data,  u16 sum) |
| 4000:0095 | write_one_copy | LANG + data + sum at 14000+di |
| 4000:00b4 | check_and_repair_slot | copies the good copy over the bad one (primary &lt;-> mirror) |
| 4000:0100 | check_copy | al = 0 valid / 1 invalid |
| 4000:0128 | load_slot(si = slot offset + 4) | game state 10000.. (cf2 or 6ed bytes) |
| 4000:025b | scan_slots | g_slot_invalid 18f3-18f5 |
| 4000:0277 | power_on_head | ds/ss/es/sp,  ff fill 0000-3fff,  options 0 |
| e000:b0fb | prep_menu_save | slot 1 via 4000:006f di=0; g_save_result |
| e000:aeb6 | small_save | slot 2 (cursor 1) or slot 3 via 4000:006f; then [0dad] from table |
| e000:b0be | load_selected | game state via 4000:0128; g_save_result |
| 4000:01ee | after_load_resume | chooses scene: battle if g_turn != 0 else prep menu |
| 4000:48f1 | new_game_init | item list ff,  item count 0,  scenario 1,  money 100 |
| 4000:25ba | money_add | g_money (cap 9999) |
| 4000:25cd | money_spend | g_money (floor 0) |
| 4000:3615 | turn_advance | g_turn +1 (wrap 7d0->3e8) |
| 4000:4d79 | battle_setup_zero | g_turn = 0 |
| 4000:6d1c | item_add_sorted | g_item_list,  g_item_count |
| 4000:6d54 | item_remove | g_item_list,  g_item_count |
| 4000:25f9 | flag_test | ax = bit set? |
| 4000:2601 | flag_set | g_event_flags |
| 4000:2609 | flag_flip | g_event_flags |
| 4000:2611 | flag_clear | g_event_flags |
| 4000:261c | flag_index | si/ax word+mask |
| 4000:6475 | build_battle_tally | g_battle_tally,  g_battle_tally_count |
| 4000:6495 | tally_add_one | one 7-byte tally entry |
| 4000:0cc7 | set_merc_count (script op) | g_sortie +11 |
| 4000:72cc | place_commander | g_sortie record (58-byte copy from roster) |
| 4000:7153 | clear_sortie | g_sortie (12 records),  g_battle_tally_count |
| 4000:08bf | set_scenario (script op) | g_scenario_no |
