---
id: kakutou-ryouri-densetsu-bistro-recipe-wonder-battle-hen-save-map
title: "Kakutou Ryouri Densetsu Bistro Recipe: Wonder Battle Hen — Save map"
sidebar_label: "Save map"
slug: /titles/kakutou-ryouri-densetsu-bistro-recipe-wonder-battle-hen-save-map
---

# Kakutou Ryouri Densetsu Bistro Recipe: Wonder Battle Hen: save map

Part of [Kakutou Ryouri Densetsu Bistro Recipe: Wonder Battle Hen](/titles/kakutou-ryouri-densetsu-bistro-recipe-wonder-battle-hen#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kakutou-ryouri-densetsu-bistro-recipe-wonder-battle-hen/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kakutou-ryouri-densetsu-bistro-recipe-wonder-battle-hen/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/kakutou-ryouri-densetsu-bistro-recipe-wonder-battle-hen/kakutou-ryouri-densetsu-bistro-recipe-wonder-battle-hen.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (42 fields, 21 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x800 | save slot | The one save slot (2 KB). Saving copies the whole working copy at 0x0800-0x0FFF here; loading copies 0x0000-0x06EB back. The rows below are offsets inside this slot; the same layout applies to the working copy at +0x800 | struct | confirmed |
| cartridge SRAM | 0x0000 | 0xc0 | event flags | Story/event flags, one bit each: flag n is bit (n mod 8) of byte n/8. The title screen tests flag 0x1D1 (byte 0x3A) in the saved slot; a new game starts with bytes 0x30-0x4A, 0x60, 0x80, 0xA0 already set | bitflags | likely |
| cartridge SRAM | 0x00c0 | 1 | playtime ticks | Play time, fraction of a second: counts 0-75 once per screen refresh (76 per second) | u8 | confirmed |
| cartridge SRAM | 0x00c1 | 1 | playtime seconds | Play time seconds 0-59 (6 in the save, shown 00:02:06) | u8 | confirmed |
| cartridge SRAM | 0x00c2 | 1 | playtime minutes | Play time minutes 0-59 | u8 | confirmed |
| cartridge SRAM | 0x00c3 | 1 | playtime hours | Play time hours, freezes at 99:59:59 | u8 | confirmed |
| cartridge SRAM | 0x00c4 | 8 | reserved 00c4 | Unknown; zero in every recorded save and no code references it | - | guessed |
| cartridge SRAM | 0x00cc | 2 | map | Map the player is on (0x1B in the save). The load box turns it into the place name shown as the save location (here Yamato plaza) | u16le | confirmed |
| cartridge SRAM | 0x00ce | 2 | player x | Player position across the map, in pixels (sprite X + 4) | u16le | confirmed |
| cartridge SRAM | 0x00d0 | 2 | player y | Player position down the map, in pixels (sprite Y + 8) | u16le | confirmed |
| cartridge SRAM | 0x00d2 | 2 | player pose | Player facing/animation value, copied from the player sprite | u16le | likely |
| cartridge SRAM | 0x00d4 | 0x78 | map characters | Other characters on the current map: 15 entries of 8 bytes (X, Y, facing/animation, state word), so people stand where they were when the game is loaded | struct[15] of 4 x u16le | likely |
| cartridge SRAM | 0x014c | 8 | reserved 014c | Unknown; zero in every recorded save and no code references it | - | guessed |
| cartridge SRAM | 0x0154 | 6 | player name | Player name, 6 characters in the game's kana code (hiragana 0x01=あ..0x2E=ん, katakana 0x38=ア..0x65=ン, small kana, voiced rows, 0xC7=ー, 0xFF=blank). Save: ゼンああきき, shown on the load box | text (game code) | confirmed |
| cartridge SRAM | 0x015a | 1 | unk 015a | A map-setup selector picked from a ROM table when the player is placed (1 in the save); exact purpose unknown | u8 | likely |
| cartridge SRAM | 0x015b | 1 | item kinds | How many different items are held (max 40) | u8 | likely |
| cartridge SRAM | 0x015c | 0x50 | items | Item list, 40 entries of 2 bytes: item number, count (up to 4). Numbers are 1-based indexes into the ROM name table (15=egg, 53=rice, 62=ketchup, 67=salt here, matching the 4 rows on the item screen) | struct[40] of u8,u8 | confirmed |
| cartridge SRAM | 0x01ac | 1 | blank cards | Blank cards held (5 in the save, as shown in the field menu). One is spent when a new Foodon joins | u8 | confirmed |
| cartridge SRAM | 0x01ad | 1 | foodon count | Number of Foodon (cooking monsters) with the player; shown on the load box (2) | u8 | confirmed |
| cartridge SRAM | 0x01ae | 2 | money | Cash held (0 in the save, shown as 0 in the field menu), capped at 9999 | u16le | confirmed |
| cartridge SRAM | 0x01b0 | 2 | id number | Number minted when a new game starts and copied into +0x08 of the starting Foodon records; 0 in this save | u16le | likely |
| cartridge SRAM | 0x01b2 | 0x32 | collection | Sorted list of up to 50 entry numbers (1-63), one byte each, 0 = empty; 1 entry (number 1) from the start. What the entries stand for is unknown | u8[50] | guessed |
| cartridge SRAM | 0x01e4 | 8 | reserved 01e4 | Unknown; zero in this save but compared against battle scratch memory by code | - | guessed |
| cartridge SRAM | 0x01ec | 0x1e0 | foodon party | Foodon records, 15 of 0x20 bytes; a record is in use when byte +0x10 is not 0. Rows below give the record layout | struct[15] | confirmed |
| cartridge SRAM | 0x01ec | 8 | foodon cook | +0x00 Name of the cook who made this Foodon: the player's name, 0xFF-padded to 8 | text (game code) | confirmed |
| cartridge SRAM | 0x01f4 | 2 | foodon id | +0x08 Copy of the per-game number at 0x01B0 | u16le | likely |
| cartridge SRAM | 0x01f6 | 6 | foodon name | +0x0A Foodon name, 6 characters (record 1: オムレッサー, record 2: チャーマン) | text (game code) | confirmed |
| cartridge SRAM | 0x01fc | 1 | foodon kind | +0x10 Foodon kind number (2 and 1 here); 0 = record empty | u8 | likely |
| cartridge SRAM | 0x01fd | 1 | foodon unk 11 | +0x11 unknown (0) | - | guessed |
| cartridge SRAM | 0x01fe | 2 | foodon fp | +0x12 FP (60 in both records; status screen FP 60) | u16le | likely |
| cartridge SRAM | 0x01ff | 3 | foodon moves | +0x14..+0x16 Move ids, three slots, 0 = empty (record 1: move 6 only; the move screen shows that move plus two blank rows). Id 6 is the 6th ROM move name | u8[3] | likely |
| cartridge SRAM | 0x0203 | 1 | foodon evade | +0x17 evade stat (43) | u8 | likely |
| cartridge SRAM | 0x0204 | 1 | foodon luck | +0x18 luck stat (51) | u8 | likely |
| cartridge SRAM | 0x0205 | 1 | foodon defence | +0x19 defence stat (22) | u8 | likely |
| cartridge SRAM | 0x0206 | 1 | foodon level | +0x1A Level (1) | u8 | likely |
| cartridge SRAM | 0x0207 | 5 | foodon unk 1b | +0x1B..+0x1F unknown (differs per record; experience and flavour fields are probably here) | - | guessed |
| cartridge SRAM | 0x03cc | 0x320 | foodon kept | A second list of 25 Foodon records (same layout); the load box shows how many are in use in brackets after the Foodon count (0 in the save) | struct[25] | likely |
| cartridge SRAM | 0x06ec | 0x112 | format mark | Format mark: 137 words counting up 0, 1, 2 ... 0x88. A save is accepted only if this pattern is present and the check word matches (blank memory passes the sum but fails the mark) | u16le[137] | confirmed |
| cartridge SRAM | 0x07fe | 2 | checksum | Check word: 16-bit sum of the 1023 words at 0x0000-0x07FD | u16le sum16 | confirmed |
| cartridge SRAM | 0x0800 | 0x800 | working copy | The game keeps its current state here (same layout as the slot) and changes it while playing; it is not the save. A new game fills it from a ROM template; loading copies the slot here | struct | confirmed |
| cartridge SRAM | 0x1000 | 0x7000 | work memory | Scratch memory (for example list building at 0x1800); not part of the save | - | confirmed |
| built-in EEPROM | 0x000 | 0x80 | not used | The console's own memory is not changed by saving | - | confirmed |

## Saved fields (1)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-107ff | 0x800 | sram_save_slot | code 4000:07FC (copy), 4000:076F (check); recomputed sum16 on all saves; slot-only diffs at saves | 4000:07C6 |

## Game code that changes saved values (23)

| Address | Name | Updates |
|---|---|---|
| 4000:07C6 | save_commit | sram_save_slot, sram_live_mark, sram_live_check, clock_run (temporarily) |
| 4000:076F | check_save | - |
| 4000:07AA | load_copy | sram 0800-0eeb |
| 4000:0156 | new_game_init | sram 0800-0fff |
| 4000:BE92 | pack_position | sram_map_pos, sram 08d4-094b, player_pose, player_x, player_y |
| 4000:BF0B | unpack_map_sprites | map_sprites |
| 4000:01AB | refresh_interrupt_playtime | sram_playtime |
| 4000:08C4 | flag_op_live | sram_event_flags |
| 4000:08B0 | flag_test_saved | - |
| 4000:7A5E | field_menu_save | - |
| 4000:0B8F | event_cmd_save | - |
| 4000:0BB0 | money_give | sram_money |
| 4000:0BD7 | money_take | sram_money, event_flags[0x51] |
| 5000:7E82 | load_restore_position | cur_map, player_x, player_y, player_pose |
| 5000:8040 | load_screen | - |
| 4000:1147 | collection_add | sram_collection |
| 4000:E6E5 | item_add | sram_items, sram_item_kinds |
| 4000:E918 | item_use | sram_items, sram_item_kinds |
| 4000:1380 | event_cmd_blank_cards | sram_blank_cards |
| 4000:9762 | foodon_join | sram_foodon_party, sram_foodon_count, sram_blank_cards |
| 4000:06F7 | list_items | scratch 0x1800 |
| 4000:0749 | list_collection | scratch 0x1800 |
| 4000:0F65 | pick_015a | sram_015a |
