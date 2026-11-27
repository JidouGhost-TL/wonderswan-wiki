---
id: battle-spirit-digimon-frontier-save-map
title: "Battle Spirit: Digimon Frontier — Save map"
sidebar_label: "Save map"
slug: /titles/battle-spirit-digimon-frontier-save-map
---

# Battle Spirit: Digimon Frontier: save map

Part of [Battle Spirit: Digimon Frontier](/titles/battle-spirit-digimon-frontier#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/battle-spirit-digimon-frontier/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/battle-spirit-digimon-frontier/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/battle-spirit-digimon-frontier/battle-spirit-digimon-frontier.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Difficulty (field 17), Normal (1) to Hard (2), with Swankit v0.1.1. Give it as `--value` `2`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Saved match-time setting:** On the OPTION screen, a prepared save with the match-time choice changed from 90 to 120 seconds showed 120; an unedited save showed 90. A no-save start also showed 120 seconds by default, so the screen alone cannot distinguish the saved value from the default.
This checks two values on the OPTION screen only. It does not measure match duration or test other saved settings. The edited save is not included.

**Editing difficulty and saving match time:** An edited cartridge save changed difficulty from Normal to Hard. On OPTION, pressing Right on match time and leaving the menu saved 120 seconds and kept Hard. Both settings returned on a fresh start. Leaving OPTION without pressing Right kept 90 seconds and Hard. Restoring the original cartridge save brought back 90 seconds and Normal.
Checked on the Japanese revision 1.

## Save layout (26 fields, 12 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x000 | 120 | work area low | Working memory the game keeps in the cartridge RAM (menu state, current option values, battle bookkeeping). Rewritten during play, never read back at power-on; not part of the save | mixed | confirmed |
| cartridge SRAM | 0x05d | 1 | work difficulty | Working copy of the difficulty setting (loaded from the save at power-on, written back when leaving OPTION) | u8 | confirmed |
| cartridge SRAM | 0x05e | 2 | work match time | Working copy of the match time setting (same handling as above) | u16le | confirmed |
| cartridge SRAM | 0x066 | 1 | work unlock flags | Working copy of the unlock flags saved at 0x146 | u8 | likely |
| cartridge SRAM | 0x067 | 1 | work flags 8a | Working copy of the flags saved at 0x08A | u8 | likely |
| cartridge SRAM | 0x06a | 2 | work cleared mask | Working copy of the per-character mask saved at 0x088 | u16le | likely |
| cartridge SRAM | 0x078 | 16 | magic | Game ID text "DIMPS Ver0.72" padded with spaces. At power-on the first 8 bytes are compared with the copy in the cartridge program; on a mismatch the whole save is reset to defaults and written back | ASCII | confirmed |
| cartridge SRAM | 0x088 | 2 | cleared mask | Bit mask with one bit per player character; a bit is set when that character finishes the one-player mode. Two or more bits set, or all six set with a high enough score, unlock extras (flags at 0x146). Only the low 8 bits are kept | u16le bitflags | likely |
| cartridge SRAM | 0x08a | 2 | flags 8a | Small flag set (3 bits kept); each bit gates one unlock bit (an unlock bit is only added if the matching bit here is clear). Exact events unknown | u16le bitflags | likely |
| cartridge SRAM | 0x08c+8n | 1 | rank n flag | Ranking table entry n (n = 0..9), byte 0: copied from a character-select value when the score is recorded; exact meaning unknown. Entry 0 is masked with 1 on save, entries 1-9 with 0x0F in practice (register-reuse quirk) | u8 | likely |
| cartridge SRAM | 0x08d+8n | 1 | rank n kind | Ranking entry byte 1: the character used, 0-5 (values above 7 become 0) | u8 | confirmed |
| cartridge SRAM | 0x08e+8n | 4 | rank n name | Ranking entry name: 3 letters (bytes 0x20-0x5F or 0) and a zero byte; any invalid letter replaces the whole name with "DMP". Defaults KEN, RYO, LEE, then DMP for the other seven | ASCII | confirmed |
| cartridge SRAM | 0x092+8n | 2 | rank n score | Ranking entry score, 0-9999 (negatives become 200, larger values 9999). Kept sorted, highest first. Defaults 500, 400, 300, then 3 | u16le | confirmed |
| cartridge SRAM | 0x0dc | 2 | link dex count | Number of link-opponent records stored at 0x0DE (0-10). A nonzero value also switches the OPTION screen to alternate graphics, and count-1 (at most 4) picks an animation on another menu screen | u16le | likely |
| cartridge SRAM | 0x0de | 40 | link dex records | Ten link-opponent id pairs (2 x u16le each), deduplicated; only the first link_dex_count pairs are meaningful | 10 x (2 x u16le) | likely |
| cartridge SRAM | 0x106 | 24 | char records | Six per-character versus records (one per character, 4 bytes each): matches won, then matches played (capped at 999) | 6 x (2 x u16le) | likely |
| cartridge SRAM | 0x11e | 14 | unknown 11e | Unknown; zero in every played save and no code using it was found | - | guessed |
| cartridge SRAM | 0x126 | 4 | link data | Two 16-bit values copied from a match object when a countdown runs out, then saved at once. Cleared if the byte at 0x129 is nonzero when saving | 2 x u16le | likely |
| cartridge SRAM | 0x12a | 22 | level counters | Eleven counters, each 0-9. After a link battle a win adds one at the played level (carrying into the next counter at 10) and a loss removes one from the highest level held; the highest nonzero counter chooses an emblem drawn on the title screen | 11 x u16le | likely |
| cartridge SRAM | 0x140 | 2 | wins | Win total shown on the title screen as "000 WIN(S)", 0-999. This revision contains no code that ever increases it (exhaustive search), so it stays 0 | u16le | confirmed |
| cartridge SRAM | 0x142 | 2 | match time | Option match time: 0 = 90, 1 = 120 (default), 2 = 180. Out-of-range values are not clamped (dead check in the sanitize routine) | u16le | confirmed |
| cartridge SRAM | 0x144 | 1 | difficulty | Option difficulty: 0 = easy, 1 = normal (default), 2 = hard. Out-of-range values are not clamped (same dead check) | u8 | confirmed |
| cartridge SRAM | 0x145 | 1 | unknown 145 | Unknown; always zero | u8 | guessed |
| cartridge SRAM | 0x146 | 2 | unlock flags | Unlock flags (low byte used): bit 0 once two characters cleared, link records started, or a special event; bits 1-2 when all six cleared with score 800+ (depending on character group) or 5+ link records | u16le bitflags | likely |
| cartridge SRAM | 0x148 | 32440 | work area high | Working memory for battles and menus (not part of the save; never read at power-on) | mixed | confirmed |
| built-in EEPROM | 0x000 | 2048 | console profile | Not used by this game (identical from power-on in every state) | - | confirmed |

## Saved fields (1)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0f930 | 208 | save_block | code 4000:fc73 (REP MOVSB 0xD0 bytes, 0C00:3930) | 4000:fc73(load),4000:f97b(defaults),4000:fb1d(sanitize),4000:fd53(sort),5000:fed4,6000:c6b1,7000:adec |

## Game code that changes saved values (24)

| Address | Name | Updates |
|---|---|---|
| 4000:fc73 | save_block_io | SRAM 0x078-0x147 (save) or RAM 0xF930-0xF9FF (load) |
| 4000:fb1d | sanitize_save_block | RAM 0xF930 block fields |
| 4000:fd53 | sort_ranking | RAM 0xF944 ranking |
| 4000:f97b | load_or_reset_save | RAM 0xF930 block,  SRAM 0x078 |
| 8000:0134 | power_on_init | work SRAM 0x04a-0x070,  work option copies |
| 8000:01c9 | reset_match_work | work SRAM 0x58-0x5c, 0x68, 0x70, 0x72, 0x348 (zeroed) |
| 7000:2058 | option_screen_input | work SRAM option copies,  RAM 0x0114/0x0116 |
| 7000:21cd | option_screen_exit | work SRAM 0x05e/0x05d,  save |
| 6000:aea7 | record_character_clear | work SRAM 0x06a,  save |
| 6000:aefe | update_unlocks | work SRAM 0x066 |
| 6000:af8c | event_unlock_bit0 | work SRAM 0x066,  save |
| 6000:afcb | record_link_result | RAM link_dex + unlock work,  per-char counters,  save |
| 4000:fa94 | add_link_record | RAM 0xF994 count + 0xF996 records,  work SRAM 0x066 |
| 6000:c6b1 | update_char_records | RAM 0xF9BE per-char wins/matches,  save |
| 5000:fed4 | ranking_insert | RAM 0xF944 ranking (insert + shift) |
| 6000:e786 | link_countdown_tick | RAM 0xF9DE link_data,  save |
| 7000:adec | link_battle_result | RAM 0xF9E2 counters,  save |
| 7000:ae82 | counter_inc_carry | RAM 0xF9E2 counters |
| 7000:adb8 | highest_level | - |
| 4000:1c51 | link_match_setup | RAM 0x3774+,  calls 7000:adec |
| 7000:6125 | title_screen_stats | - |
| 7000:1d47 | option_graphics_gate | - |
| 7000:2f38 | menu_anim_select | - |
| 6000:28c3 | player_setup_confirm | work SRAM 0x058/0x059 |
