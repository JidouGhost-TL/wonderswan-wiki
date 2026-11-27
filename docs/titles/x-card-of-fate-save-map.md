---
id: x-card-of-fate-save-map
title: "X: Card of Fate — Save map"
sidebar_label: "Save map"
slug: /titles/x-card-of-fate-save-map
---

# X: Card of Fate: save map

Part of [X: Card of Fate](/titles/x-card-of-fate#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/x-card-of-fate/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/x-card-of-fate/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/x-card-of-fate/x-card-of-fate.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: ward list row (field 3), 7 to 0, only with a later build (not released yet). Give it as `--value` `0`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (36 fields, 35 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0000 | 1 | current scene | Number of the game screen running when saved (10 = save screen). The loader overwrites it, so it only records where the save was made | u8 enum | confirmed |
| cartridge EEPROM | 0001 | 1 | return scene | Screen to continue on: after loading the game resumes here (4 = Tokyo ward map) | u8 enum | confirmed |
| cartridge EEPROM | 0002 | 1 | map page | Which half of the Tokyo map is shown: 0 = East Tokyo, 1 = West Tokyo (follows the selected ward) | u8 bool | confirmed |
| cartridge EEPROM | 0003 | 1 | ward list row | Cursor row (0-7) in the ward name list on the map screen | u8 | confirmed |
| cartridge EEPROM | 0004 | 1 | round finished | 0 while playing; 255 once every ward is finished. Loading a save with 255 clears it and starts the next round from the story screen | u8 (0/255) | likely |
| cartridge EEPROM | 0005 | 1 | selected ward | Ward under the map cursor, 0-22 (0-11 East: 0 Edogawa, 1 Katsushika, 2 Adachi, 3 Arakawa, 4 Sumida, 5 Koto, 6 Chuo, 7 Taito, 8 Kita, 9 Bunkyo, 10 Chiyoda, 11 Minato; 12-22 West: 12 Itabashi, ...); 255 after the round is finished | u8 | confirmed |
| cartridge EEPROM | 0006 | 23 | ward occupants | One byte per ward (same order as 0005). At a new game each ward gets a random value: 0-13 = one of the 14 story characters (each appears once), 14 or 15 = a generic opponent (gets a random battle deck instead of a saved one). 255 = ward finished (its event or battle done) | u8 x23 | confirmed |
| cartridge EEPROM | 001d | 1 | player character | Character being played, 0-13. Picks which deck below is used. Verified save = 1 (Subaru Sumeragi) | u8 | confirmed |
| cartridge EEPROM | 001e | 2 | maximum life | Player's maximum life points: set from the character's base value when the character is chosen (350 here), raised by 10 after a won battle | u16le | confirmed |
| cartridge EEPROM | 0020 | 2 | current life | Player's current life points. Loaded into battle as the current HP; refreshed from maximum after a win | u16le | confirmed |
| cartridge EEPROM | 0022 | 2 | characters completed | Bit n set = the game has been completed with character n (bits 0-13). Kept across new games | bitflags u16le | confirmed |
| cartridge EEPROM | 0024 | 6 | reserved | Unused; always zero. Carried along by whole-image copies but never read or written by game logic | zero bytes | confirmed |
| cartridge EEPROM | 002a | 2 | events seen | 16 flags for story events: the game picks a random event whose bit is clear and sets its bit | bitflags u16le | confirmed |
| cartridge EEPROM | 002c | 32 | card list of current character | 256 flags, bit n (byte n/8, bit n%8) set = card number n is in the current character's deck. Rebuilt from the deck whenever a card is added or a character starts | bitflags | confirmed |
| cartridge EEPROM | 004c | 140 | deck 0 | Card deck of character 0: 70 card slots of 2 bytes, kept sorted by card number, empty slots (0) at the end. Every character gets 54 cards at a new game (48 dealt + 6 from the console owner profile) | u16le x70 | confirmed |
| cartridge EEPROM | 00d8 | 140 | deck 1 | Card deck of character 1: 70 card slots of 2 bytes (same layout as deck 0); this is the played character's deck (LOAD screen shows Card 54) | u16le x70 | confirmed |
| cartridge EEPROM | 0164 | 140 | deck 2 | Card deck of character 2: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 01f0 | 140 | deck 3 | Card deck of character 3: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 027c | 140 | deck 4 | Card deck of character 4: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 0308 | 140 | deck 5 | Card deck of character 5: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 0394 | 140 | deck 6 | Card deck of character 6: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 0420 | 140 | deck 7 | Card deck of character 7: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 04ac | 140 | deck 8 | Card deck of character 8: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 0538 | 140 | deck 9 | Card deck of character 9: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 05c4 | 140 | deck 10 | Card deck of character 10: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 0650 | 140 | deck 11 | Card deck of character 11: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 06dc | 140 | deck 12 | Card deck of character 12: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 0768 | 140 | deck 13 | Card deck of character 13: 70 card slots of 2 bytes (same layout as deck 0) | u16le x70 | confirmed |
| cartridge EEPROM | 004c+2k | 2 | card slot: card number | Low byte of each slot: card number (0-255) | u8 | confirmed |
| cartridge EEPROM | 004d+2k | 1 | card slot: in-use bit | Top bit (0x80) of the high byte: slot holds a card. Slots without it count as empty | bit 7 | confirmed |
| cartridge EEPROM | 004d+2k | 1 | card slot: kind 0-5 | Bits 4-6 of the high byte: the card's kind (attribute), 0-5, drawn at random when the card is given. When two cards fuse in battle, the result kind comes from a 6x6 chart | 3-bit value | confirmed |
| cartridge EEPROM | 004d+2k | 1 | card slot: level | Low 4 bits of the high byte: card level 1-10. Dealt 10 for normal cards, 7 for the 6 profile cards; fusing two cards adds their levels (clamped 1-10); computer opponents' cards get random levels 1-10 | 4-bit value | confirmed |
| cartridge EEPROM | 07f4 | 2 | unused | Always 0; not even restored at power-on | zero bytes | confirmed |
| cartridge EEPROM | 07f6 | 8 | signature | The text 'C of F X'. Checked at power-on; if it does not match, the save is treated as empty | ascii | confirmed |
| cartridge EEPROM | 07fe | 2 | valid marker | Value 0x55AA (bytes AA 55). Checked at power-on before the signature | u16le | confirmed |
| built-in EEPROM | 0060 | 22 | console owner profile (not save data) | Owner name, birthday, sex and blood type from the console settings. The game only reads it, at a new game, to choose the 6 profile cards of each deck. The game never writes the internal memory | WonderSwan owner data | confirmed |

## Saved fields (17)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x2000 | 1 | scene | code reset 4000:0000 scene loop; 5000:7d31; diff map/savestate (prior name key_held disproven) | 5000:7d31,5000:7ebc,scene routines |
| 0x2001 | 1 | return_scene | code 5000:3e4e,5000:7137,5000:7d31,5000:7ebc (prior name key_held disproven) | 5000:3e4e,5000:7137,5000:7d31,5000:7ebc |
| 0x2002 | 1 | map_page_west | code 5000:3e8e,5000:4da8; save diff 0->1 (West screenshot) | 5000:3e8e,5000:4da8,5000:4ee2,5000:c0fe |
| 0x2003 | 1 | ward_list_row | save diffs 0->2,0->7; code 5000:4c14,5000:43a2 | 5000:43a2,5000:4c14,5000:c0fe |
| 0x2004 | 1 | round_finished | code 5000:3e8e,5000:7d31; 0 in all saves | 5000:3e8e,5000:7d31,5000:c0fe |
| 0x2005 | 1 | selected_ward | save diffs 1->3,1->11,1->13; code 5000:3e8e,5000:4c14 | 5000:3e8e,5000:43a2,5000:4c14,5000:c0fe |
| 0x2006-201c | 23 | ward_occupant[23] | code 5000:3d8a,5000:56f3,5000:56dd,5000:5702; save diff ward12 15->255 | 5000:3d8a,5000:56f3,5000:c0fe |
| 0x201d | 1 | player_character | code 5000:a440,b000:23bd; LOAD screen | 5000:7137 (from 0528),5000:21c4 (from 0507),5000:c0fe |
| 0x201e-201f | 2 | life_max | code b000:23bd (from 05ea), b000:0410 (+10); battle max loaded from it | b000:23bd,b000:0296 |
| 0x2020-2021 | 2 | life_current | code b000:23bd, b000:0416 (=201e after win); battle current loaded from it | b000:23bd,b000:0296 |
| 0x2022-2023 | 2 | characters_completed_bits | code 5000:3e1d/3df9 via 4000:0705, 5000:3e3a (mask 0x3fff) | 5000:3e1d,5000:1e9c,b000:23bd |
| 0x2024-2029 | 6 | reserved_zero | zero in 113 states; only writer is boot zero-fill 5000:1eb5; no other code refs | 5000:1e9c |
| 0x202a-202b | 2 | events_seen_bits | code b000:0000 (00c4-00e4); save diffs bits 14,2 | b000:0000 |
| 0x202c-204b | 32 | card_flags | code 4000:dd78; recomputed on 4 saves | 4000:dd78 |
| 0x204c-27f3 | 1960 | decks[14][70] | code b000:2160,5000:a440,b000:4e4f,b000:5480(writeback) | b000:2160,5000:a440,b000:4e4f,b000:5480 |
| 0x27f6-27fd | 8 | signature | code 5000:8cc5,5000:1e9c | 5000:8cc5,5000:8e4d |
| 0x27fe-27ff | 2 | valid_marker | code 5000:8cc5,5000:8c84 | 5000:8cc5,5000:8e4d |

## Game code that changes saved values (41)

| Address | Name | Updates |
|---|---|---|
| 4000:0000 | reset | scene |
| 4000:0705 | bit_op | bit array [0488] bit [048a] per op [0466] (0 set, 1 clear, 2 test) |
| 4000:20ce | read_input | input code |
| 4000:271e | rng_next | RNG value |
| 4000:327e | eeprom_write_words | EEPROM words |
| 4000:3340 | eeprom_read_words | RAM dst |
| 4000:3b96 | eeprom_read_one_word | 0442 |
| 4000:3c3c | eeprom_write_one_word | EEPROM |
| 4000:c000 | battle_card_screen | battle decks 2a00/2a9c,  fused card |
| 4000:dd78 | rebuild_card_flags | 202c-204b |
| 5000:1e9c | boot_save_check | 2022-27f3 (+sig) or zero-fill + fresh decks |
| 5000:3d8a | deal_ward_occupants | 2006-201c |
| 5000:3e1d | completion_set | 2022 bit [201d] |
| 5000:3e3a | completion_all_test | - |
| 5000:3e8e | map_scene | 2001, 2002, 2004, 2005, 2006[] via helpers |
| 5000:3df9 | completion_test | - |
| 5000:43a2 | map_list_draw | (via 51cf) |
| 5000:4c14 | map_input | 2003, 2005 |
| 5000:56dd | ward_is_unfinished | - |
| 5000:56f3 | ward_finish | 2006[2005] = 0xFF |
| 5000:5702 | any_ward_left | - |
| 5000:7137 | link_flow | 201d (temp),  decks via save |
| 5000:7d31 | load_scene | 2000-27ff, 2000, 2001, 2004 |
| 5000:7ebc | save_scene | 0517; triggers 8cc5 |
| 5000:8c84 | boot_eeprom_read | 3000-37ff, 0519 |
| 5000:8cc5 | save_write | EEPROM 000-7ff (or 02c-7f3), 27f6-27ff |
| 5000:8e4d | save_erase | EEPROM sig words |
| 5000:a440 | card_reward | deck [201d] slot,  flags |
| 5000:c0fe | new_game_clear_header | 201d, 2002-2005, 2006-201c |
| b000:0000 | event_driver | 202a bits,  story state |
| b000:0296 | battle_driver | 201e (+10),  2020 (=201e) on win |
| b000:2160 | deal_all_decks | 204c-27f3 |
| b000:231b | build_random_deck | battle area |
| b000:23bd | start_character | 201e, 2020, 2022-2075?, flags |
| b000:241f | char_table_read | 5 words at dst |
| b000:245d | battle_side_setup | 0566-0576 |
| b000:2595 | battle_setup | 05ec, 05ee &lt;- 2020, 201e; decks via 4ec9 |
| b000:4e30 | sort_deck_wrap | deck [param] |
| b000:4e4f | sort_count_deck | deck order,  count |
| b000:4ec9 | build_battle_deck | battle area 2a00/2a9c |
| b000:5480 | deck_writeback | deck [ch] 70 words |
