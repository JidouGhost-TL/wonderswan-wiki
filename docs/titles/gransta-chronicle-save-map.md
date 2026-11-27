---
id: gransta-chronicle-save-map
title: "Gransta Chronicle — Save map"
sidebar_label: "Save map"
slug: /titles/gransta-chronicle-save-map
---

# Gransta Chronicle: save map

Part of [Gransta Chronicle](/titles/gransta-chronicle#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/gransta-chronicle/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/gransta-chronicle/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/gransta-chronicle/gransta-chronicle.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (63 fields, 28 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 20000 | live game memory (not save data) | The first 20000 bytes of the cartridge memory are the game's working memory while playing; the save is a copy of parts of it kept further up. Changes every frame; not read as a save at power-on | raw | confirmed |
| cartridge SRAM | 4e20 | 2 | save marker | 0x0100 when a save exists, 0 on blank memory. Checked at the title screen to decide whether CONTINUE can be chosen | u16le | confirmed |
| cartridge SRAM | 4e22 | 2 | field snapshot: header word | First word of the field snapshot (0 in tested saves) | u16le | guessed |
| cartridge SRAM | 4e24 | 2 | field snapshot: map data segment | Same value as the event-script data segment kept in the event block (0xAD63 in tested saves); the data area of the current map | u16le | guessed |
| cartridge SRAM | 4e26 | 4 | field snapshot: current field handler | Far code address of the routine that runs the current field screen (E000:2A84 in tested saves), resumed after loading | far ptr (off,seg) | likely |
| cartridge SRAM | 4e2a | 8 | field snapshot: unknown 0008 | Unknown words | u16le x4 | guessed |
| cartridge SRAM | 4e32 | 174 | field snapshot: field variables | Small variables of the field screen (mode, counters, timers). Event scripts can address this area. Word at +0x0A (offset 0x001A) counts frames; word at +0x10 (0x0020) is the field mode (set to 4 after saving) | u16le words | likely |
| cartridge SRAM | 4ee0 | 86 | field snapshot: player figure | First entry of the figure table: the player character on the map. Bytes +2..+9 hold the on-screen box (left, top, right, bottom as 16-bit numbers); they change when the player walks | record (u16le fields) | likely |
| cartridge SRAM | 4f36 | 2494 | field snapshot: other figures | Entries 2-30 of the figure table (people, effects and objects on the current map), 0x56 bytes each | 29 x 0x56-byte records | likely |
| cartridge SRAM | 58f4 | 2 | field snapshot: unknown 0AD2 | Unknown word between the figure table and the next table | u16le | guessed |
| cartridge SRAM | 58f6 | 1402 | field snapshot: table at 0AD4 | Field table addressed by event scripts (contents not decoded) | raw | guessed |
| cartridge SRAM | 5e70 | 1322 | field snapshot: table at 104E | Field table addressed by event scripts (contents not decoded) | raw | guessed |
| cartridge SRAM | 639a | 992 | field snapshot: table at 1578 | Field table addressed by event scripts (contents not decoded) | raw | guessed |
| cartridge SRAM | 677a | 882 | field snapshot: table at 1958 | Field table addressed by event scripts (contents not decoded) | raw | guessed |
| cartridge SRAM | 6aec | 294 | field snapshot: scroll and screen state | Map scroll position and screen layer state; changes when the player walks to another part of the town | u16le words | guessed |
| cartridge SRAM | 6c12 | 36 | field snapshot: overlap with event block | The last 36 bytes of the field snapshot are the first 36 bytes of the event block (same memory, saved twice). On loading the event block is copied after the field snapshot, so the event block copy wins | raw | confirmed |
| cartridge SRAM | 6c36 | 2 | field snapshot checksum | 16-bit sum of the 7700 snapshot bytes (4E22-6C35) plus 0xFF | u16le | confirmed |
| cartridge SRAM | 6c38 | 2 | event: script data segment | Segment of the event-script data of the current map (0xAD63 in tested saves) | u16le | confirmed |
| cartridge SRAM | 6c3a | 2 | event: script entry number | Word taken from the script header when a script starts (0x00C3 in tested saves) | u16le | likely |
| cartridge SRAM | 6c3c | 2 | event: script position | Offset of the running event script inside its data (0x07EE in tested saves) | u16le | likely |
| cartridge SRAM | 6c3e | 2 | event: script scratch value | Temporary value used by event-script commands (1 in tested saves) | u16le | likely |
| cartridge SRAM | 6c40 | 1024 | event flags and variables | 512 story variables (16-bit each) used by event scripts: what has happened in the story. All zero this early in the game | u16le x512 | likely |
| cartridge SRAM | 7040 | 20 | event: local variables | 10 short-lived event-script variables (16-bit), cleared when a script starts | u16le x10 | likely |
| cartridge SRAM | 7054 | 8 | event: unknown 220C | Unknown | raw | guessed |
| cartridge SRAM | 705c | 124 | event: script work area | Area cleared when an event script starts; purpose not decoded | raw | guessed |
| cartridge SRAM | 70d8 | 16 | event: unknown 2290 | Unknown tail of the event block | raw | guessed |
| cartridge SRAM | 70e8 | 2 | event block checksum | 16-bit sum of the 1200 event bytes (6C38-70E7) plus 0xFF | u16le | confirmed |
| cartridge SRAM | 70ea | 2 | restart counter | Counts restarts of the story through the game's own restart routine (0 in tested saves) | u16le | likely |
| cartridge SRAM | 70ec | 2 | party size | Number of characters in the party (1 in tested saves, at most 5) | u16le | confirmed |
| cartridge SRAM | 70ee | 2 | party member 1: character number | Which character this is (1 = the hero). The creation routine picks starting values and gear from it | u16le | confirmed |
| cartridge SRAM | 70f0 | 32 | party member 1: name | Character name typed on the name screen, up to 32 bytes, zero-padded. Kana take two bytes (first byte 0xAA), letters and the space one byte (ASCII). Test name: two kana, d, space, five kana | game text codes | confirmed |
| cartridge SRAM | 7110 | 2 | party member 1: hero flag | 2 = main character: kept in the party even at 0 HP, while others are dropped (e000:1E2C). From the character table | u16le | likely |
| cartridge SRAM | 7112 | 2 | party member 1: unknown 24 | Unknown (0 for the hero). From the character table; no reader found | u16le | guessed |
| cartridge SRAM | 7114 | 2 | party member 1: level | Character level, 1 to 99 | u16le | confirmed |
| cartridge SRAM | 7116 | 4 | party member 1: experience | Experience points towards the next level (0 for the hero at the start) | u32le | confirmed |
| cartridge SRAM | 711a | 4 | party member 1: experience for next level | Experience needed to reach the next level (100 at level 1), from a table in the program | u32le | confirmed |
| cartridge SRAM | 711e | 2 | party member 1: unknown 30 | Unknown (4 for the hero). From the character table; no reader found | u16le | guessed |
| cartridge SRAM | 7120 | 2 | party member 1: unknown 32 | Unknown (0 for the hero). From the character table; no reader found | u16le | guessed |
| cartridge SRAM | 7122 | 8 | party member 1: base battle stats | Four base stats (30, 25, 10, 10 for the hero). Raised with bonus stat points and by gear; gear requirements are checked against them; they feed the derived battle stats | u16le x4 | confirmed |
| cartridge SRAM | 712a | 2 | party member 1: HP | Current hit points (90 at the start) | u16le | confirmed |
| cartridge SRAM | 712c | 2 | party member 1: max HP | Maximum hit points (90 at the start) | u16le | confirmed |
| cartridge SRAM | 712e | 2 | party member 1: MP | Current magic points (35 at the start); spell costs are taken from it | u16le | confirmed |
| cartridge SRAM | 7130 | 2 | party member 1: max MP | Maximum magic points (35 at the start) | u16le | confirmed |
| cartridge SRAM | 7132 | 10 | party member 1: derived battle stats | Five battle stats recomputed from the base stats, the level, gear and magic (each at most 999); read by the battle damage code. Zero before the first battle | u16le x5 | confirmed |
| cartridge SRAM | 713c | 8 | party member 1: derived affinity values | Four derived values (5, 5, 55, 5 for the hero), recomputed from the level, gear and magic and kept between -99 and +80 | u16le x4 | confirmed |
| cartridge SRAM | 7144 | 2 | party member 1: weapon attribute | Low byte = kind of the equipped weapon (must match the spell school for magic bonuses); bit 8 = the weapon's stat requirement is not met. Set when gear is put on, cleared when taken off | u16le | likely |
| cartridge SRAM | 7146 | 2 | party member 1: proficiency bitmask | Bit (n-1) allows weapon class n (hero 0x0D23: classes 1, 2, 6, 9, 10, 12). From the character table | u16le | likely |
| cartridge SRAM | 7148 | 16 | party member 1: equipment | Eight equipped item numbers (0 = empty slot), 16-bit each. Slots 1-6 also grant the item's stat bonuses | u16le x8 | confirmed |
| cartridge SRAM | 7158 | 20 | party member 1: derived magic values | Ten magic values recomputed from gear and magic (each at most 999). Zero before the first battle | u16le x10 | confirmed |
| cartridge SRAM | 716c | 32 | party member 1: magic list | Up to 16 magic numbers the character knows (ten at the start: 1,3,5,7,23,20,32,9,41,52) | u16le x16 | confirmed |
| cartridge SRAM | 718c | 32 | party member 1: magic mastery | One mastery word per magic slot (0 = cannot use yet, 1..20). Multiplies magic bonuses and MP discounts | u16le x16 | confirmed |
| cartridge SRAM | 71ac | 2 | party member 1: bonus magic points | Unspent magic points (3 for the hero); spent to raise magic mastery | u16le | confirmed |
| cartridge SRAM | 71ae | 2 | party member 1: bonus stat points | Unspent stat points (10 for the hero); each raises one base stat by 1 | u16le | confirmed |
| cartridge SRAM | 71b0 | 32 | party member 1: graphics name | Name of the character's graphics set as plain text (the hero: hr_fighter01) | ASCII, zero-padded | confirmed |
| cartridge SRAM | 71d0 | 904 | party members 2-5 | Four more party records, 0xE2 bytes each, same layout as member 1 (empty in tested saves) | 4 x 0xE2-byte records | likely |
| cartridge SRAM | 7558 | 2 | stored character count | Number of characters held in the second character list (at most 10); also exchanged over the link cable | u16le | likely |
| cartridge SRAM | 755a | 2260 | stored characters | Second character list: 10 records of 0xE2 bytes in the party-record layout (empty in tested saves) | 10 x 0xE2-byte records | likely |
| cartridge SRAM | 7e2e | 2 | money | Money. A new game starts with 300; gains are capped at 65535 and spending stops at 0 | u16le | confirmed |
| cartridge SRAM | 7e30 | 2 | item count | Number of entries in the item list (0 in tested saves, at most 60) | u16le | likely |
| cartridge SRAM | 7e32 | 120 | item list | Up to 60 item numbers (16-bit each) | u16le x60 | likely |
| cartridge SRAM | 7eaa | 80 | unknown 4C40 | Unknown tail of the party block (zero in tested saves) | raw | guessed |
| cartridge SRAM | 7efa | 2 | party block checksum | 16-bit sum of the 3600 party bytes (70EA-7EF9) plus 0xFF | u16le | confirmed |
| cartridge SRAM | 7efc | 260 | unused | Not used by the save (zero) | - | likely |

## Saved fields (7)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x14e20 | 2 | sram_save_marker | code e000:0FCA/0FE8 | e000:0FC3 |
| SRAM window 0x14e22-16c35 | 7700 | sram_save_field_snapshot | code e000:1106-110A; boot trace e000:1133 | e000:10F8 |
| SRAM window 0x16c36 | 2 | sram_save_field_sum | code e000:111B; recomputed on 29 valid saves | e000:10F8 |
| SRAM window 0x16c38-170e7 | 1200 | sram_save_event_block | code e000:2AC6-2ACA; boot trace e000:2AF3 | e000:2AB8 |
| SRAM window 0x170e8 | 2 | sram_save_event_sum | code e000:2ADB; recomputed on 29 valid saves | e000:2AB8 |
| SRAM window 0x170ea-17ef9 | 3600 | sram_save_party_block | code e000:F98E-F992; boot trace e000:F9BB | e000:F980 |
| SRAM window 0x17efa | 2 | sram_save_party_sum | code e000:F9A3; recomputed on 29 valid saves | e000:F980 |

## Game code that changes saved values (41)

| Address | Name | Updates |
|---|---|---|
| e000:0FC3 | save_game | sram_save_marker, sram_save_field_snapshot, sram_save_event_block, sram_save_party_block + sums |
| e000:10F8 | save_field_block | sram 4E22-6C37 |
| e000:2AB8 | save_event_block | sram 6C38-70E9 |
| e000:F980 | save_party_block | sram 70EA-7EFB |
| e000:0FE2 | save_exists | - |
| e000:0FA7 | load_game | work 0000-229F,  3E80-4C8F |
| e000:1121 | check_field_block | - |
| e000:2AE1 | check_event_block | - |
| e000:F9A9 | check_party_block | - |
| e000:10CE | load_field_block | work 0000-1E13 |
| e000:2A8E | load_event_block | work 1DF0-229F |
| e000:F956 | load_party_block | work 3E80-4C8F |
| e000:5EFF | start_menu | work_menu_cursor; triggers save_game |
| e000:F9D9 | new_game_party_setup | work_restart_count, work_party_count, work_stock_*, work_money(=300), party record 1 |
| e000:FB1A | add_party_member | work_party_count,  work_party_records |
| e000:FADF | add_stock_member | work_stock_count,  work_stock_records |
| e000:FC02 | heal_party | record+0x3C, +0x40 |
| e000:6C51 | money_gain_and_save | work_money |
| e000:6C7E | money_spend_and_save | work_money |
| e000:6B09 | shop_transaction | work_money_gain/cost,  work_money |
| e000:1037 | restart_story | work_event_vars (clear),  work_restart_count++ |
| e000:2B44 | start_event_script | work_script_seg/entry/ptr,  clears script locals and 2214 area |
| e000:FC8B | add_item | work_item_list,  work_item_count |
| e000:FC2F | find_magic_user | magic search result |
| f000:F266 | link_exchange | work_stock_records,  work 4BC4 block (via f000:21D4 copies) |
| d000:0902 | char_create | one 0xE2 record (all base fields,  level 1,  bonuses) |
| d000:0BFA | char_level_up | level,  max HP/MP,  exp/next,  bonus points |
| d000:0BC0 | char_apply_level_ups | level-ups until exp &lt; next or 99 |
| d000:11CE | char_derive_stats | record+0x44..+0x54, +0x6A..+0x7C |
| d000:12E5 | magic_mp_cost | MP cost (return value) |
| d000:13CF | magic_passive_bonus | record+0x44..+0x54, +0x6A/+0x6C |
| d000:0F05 | equip_item | record+0x5A..+0x68 (slot = item id) |
| d000:0FB6 | equip_apply | record stats (derived/base/HP/MP/secondary/magic/weapon) |
| d000:10D8 | equip_remove | record stats (subtract),  weapon attr = 0 |
| d000:0D38 | can_equip | slot number or -1 (return value) |
| d000:086C | char_table_lookup | ES:SI = char table entry |
| d000:1D8A | item_table_lookup | ES:BX = item table entry |
| d000:0815 | rand_range | random in [lo, hi] (return value) |
| e000:6EA0 | exp_award | work_p1_exp (+ level-ups via d000:0BC0) |
| f000:41AD | battle_damage_a | battle damage uses |
| f000:5DE7 | battle_magic | battle magic uses |
