---
id: sd-gundam-emotional-jam-save-map
title: "SD Gundam: Emotional Jam — Save map"
sidebar_label: "Save map"
slug: /titles/sd-gundam-emotional-jam-save-map
---

# SD Gundam: Emotional Jam: save map

Part of [SD Gundam: Emotional Jam](/titles/sd-gundam-emotional-jam#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sd-gundam-emotional-jam/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sd-gundam-emotional-jam/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sd-gundam-emotional-jam/sd-gundam-emotional-jam.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (51 fields, 19 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x1000 | live battle state | Live battle state while a map is played (turn counter, sides, unit table). Not itself the save: the save routine copies this whole block to 0x6200 and loading copies it back. | mixed | confirmed |
| cartridge SRAM | 0x1000 | 0x0800 | unknown | Unknown; zero in every save seen. | - | guessed |
| cartridge SRAM | 0x1800 | 0x0900 | live battle state 2 | Second live battle work block (enemy-phase AI/move data), copied to 0x7200 by the save routine and back on load. Empty before the first enemy phase, filled after it. | mixed | confirmed |
| cartridge SRAM | 0x2100 | 0x1700 | unknown | Unknown; zero in every save seen. | - | guessed |
| cartridge SRAM | 0x3800 | 0x18a6 | map work data | Map working data written when a scenario map is set up; not copied by the save routine (rebuilt when the battle is resumed). | bytes | likely |
| cartridge SRAM | 0x50a6 | 0x0dba | unknown | Unknown; zero in every save seen. | - | guessed |
| cartridge SRAM | 0x5e60 | 0x000a | resume magic | Resume-save marker, the text 'ｺﾝﾃｨﾆｭｰ･OK' (Continue OK). Written last by the save routine, so a save interrupted part-way is not offered. The title-screen Continue option checks these 10 bytes; if they do not match, Continue does nothing. | half-width katakana + ASCII (JIS X 0201) | confirmed |
| cartridge SRAM | 0x5e6a | 0x0006 | unused | Not written by the save routine; zero. | - | confirmed |
| cartridge SRAM | 0x5e70 | 0x0002 | resume screen | Game-state number to jump to after loading. Set to 2 when the map menu confirms an item, saved from work RAM 0x06F0, restored as the current game state on load. Value 2 in all natural saves. | u16le | confirmed |
| cartridge SRAM | 0x5e72 | 0x000e | unused | Not written by the save routine; zero. | - | confirmed |
| cartridge SRAM | 0x5e80 | 0x0002 | campaign misc 6c2 | Copy of work RAM 0x06C2-0x06C3; meaning unknown (zero in all saves). | u16le | guessed |
| cartridge SRAM | 0x5e82 | 0x0001 | game mode | Copy of work RAM 0x06C4: play mode selector (0 = story scenario path). | u8 | likely |
| cartridge SRAM | 0x5e83 | 0x0001 | game submode | Copy of work RAM 0x06C5: sub-mode used when mode is not 0. | u8 | guessed |
| cartridge SRAM | 0x5e84 | 0x0001 | scenario number | Copy of work RAM 0x06C6: current scenario number (0 = first scenario). Picks the turn limit and starting funds from ROM tables at scenario start. | u8 | confirmed |
| cartridge SRAM | 0x5e85 | 0x0001 | scenario phase | Copy of work RAM 0x06C7: scenario progress step (1 = before map, 2 = map in progress). | u8 | likely |
| cartridge SRAM | 0x5e86 | 0x0008 | campaign misc 6c8 | Copy of work RAM 0x06C8-0x06CF: small campaign counters (0x06CE is the index of the 17-entry record list at 0x7DB8); all zero here. | bytes | guessed |
| cartridge SRAM | 0x5e8e | 0x0002 | side enable 6d0 | Copy of work RAM 0x06D0-0x06D1: per-side enable flags tested by the income routine (byte [side] must be nonzero outside story mode). | bytes | likely |
| cartridge SRAM | 0x5e90 | 0x0002 | funds side0 | War funds (軍資金) of side 0 divided by 100: 20 = 2000, 30 = 3000, 40 = 4000 across three natural saves. Capped at 9999. | u16le (x100) | confirmed |
| cartridge SRAM | 0x5e92 | 0x0002 | funds side1 | War funds of side 1 divided by 100 (50 -> 60 -> 70 across three saves, same +10 income as side 0). Same per-side array as side 0, initialized from the same ROM table row. | u16le (x100) | likely |
| cartridge SRAM | 0x5e94 | 0x0002 | funds side2 | War funds of side 2 (third array slot). Zero; no third side on these maps. | u16le (x100) | likely |
| cartridge SRAM | 0x5e96 | 0x0008 | unknown 6d8 | Copy of work RAM 0x06D8-0x06DF: four words that change every round; word 0 always equals word 2 (8/8 then 56/56). Possibly cursor/camera positions. | u16le x4 | guessed |
| cartridge SRAM | 0x5e9e | 0x0010 | unknown 6e0 | Copy of work RAM 0x06E0-0x06EF; zero in all saves. | bytes | guessed |
| cartridge SRAM | 0x5eae | 0x0052 | unused | Not written by the save routine; zero. | - | confirmed |
| cartridge SRAM | 0x5f00 | 0x007e | table 700 | Copy of work RAM 0x0700-0x077D: an 8-entry table of 16-byte records searched by an id word at +8; zero in all saves. | 8 x 16-byte records | guessed |
| cartridge SRAM | 0x5f7e | 0x0082 | unused | Not written by the save routine; zero. | - | confirmed |
| cartridge SRAM | 0x6000 | 0x0180 | screen objects | Copy of work RAM 0x0C00-0x0D7F: on-screen object table, 24 sprite records of 16 bytes (screen coordinates, tile, attributes); the map cursor position word lives at +0x22. | 16-byte records | likely |
| cartridge SRAM | 0x6180 | 0x0004 | unknown 0d80 | Copy of work RAM 0x0D80-0x0D83; unknown. | bytes | guessed |
| cartridge SRAM | 0x6184 | 0x0070 | income structures | Copy of work RAM 0x0D84-0x0DF3: 7 income structures of 16 bytes. Byte +0 is the type ('+' pays 10 funds, '-' pays 5, 0 unused), byte +5 is the owner side, bytes +8..+11 index counters in live SRAM 0x01D7. In the natural saves each side owns one '+' structure, hence +10 funds per side per round. | 16-byte records | confirmed |
| cartridge SRAM | 0x61f4 | 0x000c | income record7 trunc | Eighth income structure WITHOUT its last 4 bytes: RAM 0x0E00-0x0E03 falls past the 0x200-byte copy window so it is never saved (type/owner/counters survive; only the unknown tail is lost). Quirk, harmless here since record 7 is unused. | 12 bytes | confirmed |
| cartridge SRAM | 0x6200 | 0x01fb | battle state head | Start of the copy of live battle block 0x0000-0x0FFF (offset 0x6200+x holds live byte x). All zero in every save seen. | bytes | guessed |
| cartridge SRAM | 0x63fb | 0x0001 | current side | Index of the side (army) whose turn it is. | u8 | likely |
| cartridge SRAM | 0x63fc | 0x0001 | side count | Number of sides taking turns on this map (2). | u8 | likely |
| cartridge SRAM | 0x63fd | 0x0004 | unknown | Unknown; zero. | - | guessed |
| cartridge SRAM | 0x6401 | 0x0001 | turns left | Turns remaining on this map (shown as ターン): 40, then 39, then 38 across three natural saves. | u8 | confirmed |
| cartridge SRAM | 0x6402 | 0x0013 | unknown | Unknown. | - | guessed |
| cartridge SRAM | 0x6415 | 0x0003 | side unit ranges | Unit-number boundary list: side n owns unit records from byte n up to byte n+1 (0x00,0x10,0x20 here: 16 units per side). | u8 list | likely |
| cartridge SRAM | 0x6418 | 0x00e8 | unknown | Unknown. | - | guessed |
| cartridge SRAM | 0x6500 | 0x0100 | campaign live mirror | Live SRAM 0x0300-0x03FF (also the source the between-scenario save snapshots to 0x7C00). All zero during battle in every save seen. | bytes | likely |
| cartridge SRAM | 0x6600 | 0x0200 | deploy list | Live 0x0400-0x05FF: list of 4-byte entries (unit-type word + 2 position bytes) filled from ROM data when the map is set up; also the source of the between-scenario word lists. | 4-byte records | likely |
| cartridge SRAM | 0x6800 | 0x0a00 | unit records | Live 0x0600-0x0FFF: unit records, 16 bytes each (160 slots). Byte +0 is 0 for deployed units and 1 for empty slots; byte +2 bit 7 is kept and the low bits (has-acted flags) are cleared for a side at its turn start; word +5 holds a value like 3000 or 2000 (likely hit points). | 16-byte records | likely |
| cartridge SRAM | 0x7200 | 0x0900 | battle state 2 | Copy of live block 0x1800-0x20FF (see above). Filled after an enemy phase. | bytes | confirmed |
| cartridge SRAM | 0x7b00 | 0x00ff | unused | Not written by either save routine; zero. | - | confirmed |
| cartridge SRAM | 0x7bff | 0x0001 | best scenario | Highest scenario number recorded in the between-scenario save. Read at power-on into RAM 0x07AC. | u8 | likely |
| cartridge SRAM | 0x7c00 | 0x0100 | campaign table | Between-scenario save: snapshot of live SRAM 0x0300-0x03FF. Zero here (no scenario finished yet). | bytes | likely |
| cartridge SRAM | 0x7d00 | 0x0001 | load scenario | Between-scenario save: scenario number to continue from; nonzero means a scenario save exists. | u8 | likely |
| cartridge SRAM | 0x7d01 | 0x00b4 | campaign words | Between-scenario save: 90 words copied from live SRAM 0x0405 stepping 4 bytes (the deploy-list area). | u16le x90 | likely |
| cartridge SRAM | 0x7db5 | 0x0003 | unlock flags | 17 on/off flags (bit n of byte n/8) gating the entries of a 17-item list menu. Set to 0x03 (first two on) when the memory is first formatted. | bitfield | confirmed |
| cartridge SRAM | 0x7db8 | 0x01c8 | entry records | 17 variable-length records (byte offsets 0x00..0x1C8 from a ROM table), one per list entry; filled from live SRAM 0x0405 words after a stage in non-story modes. Zero here. | u16le | likely |
| cartridge SRAM | 0x7f80 | 0x006c | unused | Not written; zero. | - | confirmed |
| cartridge SRAM | 0x7fec | 0x0014 | format signature | Format marker 'SDｶﾞﾝﾀﾞﾑ･ｴﾓｰｼｮﾅﾙｼﾞｬﾑ' (SD Gundam Emotional Jam). Checked at power-on; if it does not match, the whole 32 KB is cleared, the marker is written and the unlock flags reset to 0x03. | ASCII + half-width katakana (JIS X 0201) | confirmed |
| built-in EEPROM | 0x0000 | 0x0080 | not used | Not used by this game; byte-identical in blank and saved states (console data only). | - | confirmed |

## Saved fields (15)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x15e60 | 0xa | sram_resume_magic | code e000:cb8d; boot-time reads e000:cb02 | e000:cb17 |
| SRAM window 0x15e70 | 2 | sram_resume_state | code e000:cb25/e000:cbb9 | e000:cb17 |
| SRAM window 0x15e80 | 0x2e | sram_campaign_vars | code e000:cb2b/e000:cbc2 | e000:cb17 |
| SRAM window 0x15f00 | 0x7e | sram_table700 | code e000:cb3e | e000:cb17 |
| SRAM window 0x16000 | 0x200 | sram_screen_objects | code e000:cb51 | e000:cb17 |
| SRAM window 0x16184 | 0x70 | sram_income_structs | code f000:75f9 format; e000:cb51 bound | e000:cb17 |
| SRAM window 0x16200 | 0x1000 | sram_battle_copy | code e000:cb65; equality in settled saves | e000:cb17 |
| SRAM window 0x17200 | 0x900 | sram_battle_copy2 | code e000:cb78; diff empty vs filled | e000:cb17 |
| SRAM window 0x17bff | 1 | sram_best_scenario | code e000:ca68; 4000:c1f1 read | e000:ca68 |
| SRAM window 0x17c00 | 0x100 | sram_campaign_table | code e000:ca68/e000:cabf (both ES=SRAM) | e000:ca68 |
| SRAM window 0x17d00 | 1 | sram_load_scenario | code e000:ca68, f000:4a86 | e000:ca68 |
| SRAM window 0x17d01 | 0xb4 | sram_campaign_words | code e000:caa4 (ES=SRAM) | e000:caa4 |
| SRAM window 0x17db5 | 3 | sram_unlock_flags | code e000:c990, f000:2ffb from 4000:caa0 | e000:c960 |
| SRAM window 0x17db8 | 0x1c8 | sram_entry_records | code e000:c9c9/e000:c99b (source SRAM 0405) | e000:c9c9,e000:c99b |
| SRAM window 0x17fec | 0x14 | sram_format_signature | code e000:c920/e000:c960; only pre-format image lacks it | e000:c960 |

## Game code that changes saved values (30)

| Address | Name | Updates |
|---|---|---|
| e000:cb17 | save_battle_resume | sram 5e70, 5e80-5ead, 5f00-5f7d, 6000-61ff, 6200-71ff, 7200-7aff, 5e60 magic |
| e000:cbab | load_battle_resume | ram 0602, 06c2-06ef, 0700-077d, 0c00-0dff, SRAM 0000-0fff, 1800-20ff |
| e000:caed | check_resume_magic | CF (set = match) |
| f000:eb9c | map_menu_save_prompt | calls save_battle_resume on yes; ram 0602&lt;-06f2 |
| f000:8808 | map_menu_handler | ram 06f0=2,  06f2=0xc on item confirm; cursor 0c1e/0c12 |
| f000:4a13 | scenario_start_or_resume | ram 0684 flag -> load_battle_resume; 06c7=2, 0602=6 |
| f000:4a86 | scenario_load_or_new | calls load_between_scenarios if s:7d00 != 0 |
| e000:c920 | check_format_signature | calls format_sram on mismatch |
| e000:c960 | format_sram | SRAM 0000-7fff zero,  7fec signature,  7db5=3 |
| e000:ca68 | save_between_scenarios | sram 7bff(max), 7c00-7cff, 7d00 then caa4 words |
| e000:caa4 | save_campaign_words | sram 7d01-7db4 (90 words) |
| e000:cabf | load_between_scenarios | ram 06c6,  live SRAM 0300-03ff |
| e000:c9c9 | save_entry_record | sram 7db8+table[n] |
| e000:c99b | clear_entry_record | sram 7db8+table[n] zeroed |
| f000:7468 | init_turn_limit | SRAM 0201 (turns_left) |
| f000:7482 | init_side_funds | ram 06d2, 06d4, 06d6 (per-side funds) |
| f000:75f9 | grant_side_income | ram [side*2+06d2] += 10 ('+') or 5 ('-'),  clamp 9999 |
| f000:83f7 | end_of_side_turn | SRAM 01fb current_side,  0201 turns_left (dec),  unit +2 flags |
| f000:88d1 | turn_end_wrapper | ram 0602=10/0604=0,  or timeout path if carry |
| f000:2ffb | test_bit | CF |
| 4000:c473 | title_menu_handler | cursor 0568 (0-2),  Continue gating via check_resume_magic |
| 4000:fddc | set_resume_flag | ram 0684=1 |
| 4000:bf10 | title_init | clears SRAM 0400-05ff,  ram funds/mode vars,  sprite table |
| f000:448a | scenario_start_setup | ram 06c4=0, 0684=0, 06c7=1, 06c6&lt;-065a; calls 7468+7482 |
| f000:ed10 | stage_clear_handler | calls save_entry_record when 06c4!=0 and 06c5!=1 |
| 4000:caa0 | entry_list_menu | ram 0556[17] unlock mirror from SRAM 7db5 bits |
| 4000:db62 | record_manage_menu | clears one entry record on confirm |
| 4000:f340 | funds_commit_menu_a | ram 06d2 &lt;- 050c on A press |
| 4000:f579 | funds_commit_menu_b | ram 06d4 &lt;- 050e on A press |
| f000:2ddd | funds_indexed_store | ram [BX+06d2] &lt;- AX |
