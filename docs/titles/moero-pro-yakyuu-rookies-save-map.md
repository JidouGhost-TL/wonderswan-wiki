---
id: moero-pro-yakyuu-rookies-save-map
title: "Moero!! Pro Yakyuu Rookies — Save map"
sidebar_label: "Save map"
slug: /titles/moero-pro-yakyuu-rookies-save-map
---

# Moero!! Pro Yakyuu Rookies: save map

Part of [Moero!! Pro Yakyuu Rookies](/titles/moero-pro-yakyuu-rookies#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/moero-pro-yakyuu-rookies/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/moero-pro-yakyuu-rookies/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/moero-pro-yakyuu-rookies/moero-pro-yakyuu-rookies.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: wins (field 6), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (33 fields, 24 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 3 | scratch bytes | Work bytes outside the save slots; the first two are cleared when a new season starts, the third is never touched; always zero in saves | u8 | guessed |
| cartridge SRAM | 0003 | 280 | live stats, your team | Season statistics of your team, kept and updated directly in cartridge memory during play (35 records of 8 bytes, same layout as the saved copy). The save slot copies this live table; it is not itself a save | records | confirmed |
| cartridge SRAM | 011b | 280 | live stats, opponent | Season statistics of the opposing side, live copy (35 records of 8 bytes). Regenerated from the ROM roster when the opponent changes, otherwise carried over and updated during play | records | confirmed |
| cartridge SRAM | 0233 | 2 | slot 1 checksum | 16-bit sum of the 0x281 slot bytes that follow (0235-04b5). A slot counts as used only if this matches and is not zero | u16le | confirmed |
| cartridge SRAM | 0235 | 1 | team | Which of the 12 professional teams you manage (0 = Dragons shown as D, 1 = Giants, 2 = BayStars, 3 = Swallows, 4 = Carp, 5 = Tigers, 6 = Hawks, 7 = Lions, 8 = BlueWave, 9 = Marines, 10 = Fighters, 11 = Buffaloes) | u8 team index | likely |
| cartridge SRAM | 0236 | 1 | games played | Number of season games played; shown in the slot list as N games | u8 | confirmed |
| cartridge SRAM | 0237 | 1 | wins | Number of games won (shown after a game as N wins) | u8 | confirmed |
| cartridge SRAM | 0238 | 1 | reserved | Always zero; no code in the game ever sets it to anything else (only the season-start reset and the loader touch it) | u8 | confirmed |
| cartridge SRAM | 0239 | 1 | season day | Season day counter, 1 after the first game; advanced one per calendar day | u8 | confirmed |
| cartridge SRAM | 023a | 1 | same-opponent flag | 1 if the next scheduled game is against the same opponent (the series continues), 0 if the opponent changes; when 0 the opponent table and stamina are rebuilt on load instead of restored | u8 | confirmed |
| cartridge SRAM | 023b | 9 | batting order | Record number (0-24) of the player batting in each of the 9 batting slots; a pre-game snapshot, so a mid-game pitcher change can leave it one step behind | u8 x9 | likely |
| cartridge SRAM | 0244 | 17 | rest of roster | Record numbers of the remaining roster (bench players and pitchers, records 8-24); starts with the starting pitcher | u8 x17 | likely |
| cartridge SRAM | 0255 | 9 | fielding positions | Fielding position of each batting slot using the usual scorebook numbers (1 pitcher, 2 catcher, 3 first base ... 9 right field) | u8 x9 | confirmed |
| cartridge SRAM | 025e | 280 | saved stats, your team | Copy of the live stats of your team: 35 records of 8 bytes, records 0-24 batters, 25-34 pitchers | records | confirmed |
| cartridge SRAM | 025e+8n (n&lt;25) | 2 | batter: batting average | Batting average x1000, rounded down (hits x 1000 / at-bats), at most 1000, 0 with no at-bats | u16le | confirmed |
| cartridge SRAM | 025e+8n+2 (n&lt;25) | 2 | batter: at-bats | Times at bat | u16le | confirmed |
| cartridge SRAM | 025e+8n+4 (n&lt;25) | 2 | batter: hits | Hits | u16le | confirmed |
| cartridge SRAM | 025e+8n+6 (n&lt;25) | 2 | batter: home runs | Home runs | u16le | confirmed |
| cartridge SRAM | 025e+8n (n>=25) | 2 | pitcher: earned run average | ERA x100, rounded down (earned runs x 2700 / outs), at most 9999; 9999 when a pitcher appeared but recorded no out, 0 when never used | u16le | confirmed |
| cartridge SRAM | 025e+8n+2 (n>=25) | 2 | pitcher: outs recorded | Outs recorded (27 = a complete nine-inning game) | u16le | confirmed |
| cartridge SRAM | 025e+8n+4 (n>=25) | 2 | pitcher: earned runs | Earned runs allowed | u16le | confirmed |
| cartridge SRAM | 025e+8n+6 (n>=25) | 2 | pitcher: unused | Always written as 0 | u16le | confirmed |
| cartridge SRAM | 0376 | 280 | saved stats, opponent | Copy of the live opponent statistics (same record layout) | records | confirmed |
| cartridge SRAM | 048e | 20 | your pitchers condition | Condition value for each of your 10 pitchers (roster entries 8-17); refilled from the ROM roster, recovering a little each day, drained by pitching | u16le x10 | likely |
| cartridge SRAM | 04a2 | 20 | opponent pitchers condition | Condition value for each of the 10 opponent pitchers | u16le x10 | likely |
| cartridge SRAM | 04b6 | 381 | unused | Rest of the 0x400-byte slot; never written | - | confirmed |
| cartridge SRAM | 0633 | 643 | slot 2 | Second save slot, same layout as slot 1, 0x400 bytes later | as slot 1 | confirmed |
| cartridge SRAM | 0a33 | 643 | slot 3 | Third save slot, same layout, 0x800 bytes after slot 1 | as slot 1 | confirmed |
| cartridge SRAM | 0e33 | 35 | live lineup | Working copy of batting order, roster order and fielding positions (the source of the saved lineup bytes); snapshotted when leaving the pre-game screens | u8 x35 | confirmed |
| cartridge SRAM | 0e56 | 93 | cleared scratch | Cleared when a new season starts, never seen used afterwards | - | guessed |
| cartridge SRAM | 0fde | 1 | match scratch byte | Changes during matches only; not part of a save slot | u8 | guessed |
| cartridge SRAM | 10c1 | 54 | match scratch area | Changes during matches only (10c1-10f6); not part of a save slot | - | guessed |
| built-in EEPROM | 0000 | 128 | not used by the game save | Not changed by saving (identical before and after the save) | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10233 | 0x283 | sram_slot1 | code b000:dddf writes, c000:7c40/b000:e1fa check, b000:de6f loads; natural-save diffs; recomputed sum16; boot reads | b000:dddf |
| SRAM window 0x10633 | 0x283 | sram_slot2 | code 4000:2731 slot base 0233+slot*0x400; extra natural save into slot 2 verifies layout+checksum | b000:dddf |
| SRAM window 0x10a33 | 0x283 | sram_slot3 | same code as slot 2; empty in all saves | b000:dddf |

## Game code that changes saved values (40)

| Address | Name | Updates |
|---|---|---|
| b000:dddf | save_slot_write | SRAM slot (ES:SI = 0233 + cursor*0x400),  0x283 bytes + checksum |
| b000:de6f | save_slot_load | RAM 022a, 0301, 0304, 0305, 05f1, 03e8, 0232+1a, 03ac\|03b5+9; SRAM 0003+230; RAM 0408+14, 041c+14 |
| b000:e1fa | slot_checksum | AX = sum16 of slot+2..+0x282 |
| c000:7c40 | count_valid_slots | RAM 0172 = count of valid slots |
| 4000:2731 | save_screen_input | RAM 0708 cursor,  0709 confirm,  0700 mode; calls writer |
| 4000:286d | save_screen_overwrite | SRAM slot via writer; RAM 0700=0x53 |
| 4000:2c31 | load_handler | full load via b000:de6f; RAM 0700=0x5b |
| 4000:266e/28e6 | screen_slot_check | RAM 0173+slot = 1/0 per slot |
| b000:e20a | slot_display | screen row: team letter + games number |
| b000:ddb1 | lineup_to_sram | SRAM 0e33+23 lineup snapshot |
| b000:f19f | stats_batter_read | RAM 03f0-03f7 (avg, AB, H, HR) |
| b000:f1e7 | stats_batter_write | SRAM table record RAM 0403 |
| b000:f22f | stats_pitcher_read | RAM 03fd-0401 (ERA, outs, ER) |
| b000:f272 | stats_pitcher_write | SRAM record 0x11+0403 (+6 = 0) |
| b000:f373 | stats_word_read | AX = one record word (CX) |
| b000:f12f | avg_recompute | RAM 03f0 = AB?min(H*1000/AB, 1000):0 |
| b000:f167 | avg_recompute_other | companion recompute on side change |
| b000:f33c | new_season_clear | SRAM 0000-0001,  0003-0232,  0e33-0eb2; RAM 03e8=ff |
| b000:f3aa | pitcher_stamina_fill | RAM 0408+14 or 041c+14 by RAM 0430 |
| b000:f481 | stamina_recover | both staminas += max/divisor,  capped |
| b000:f2bc | same_opponent_check | RAM 03e8 = (next opp == 022b) |
| b000:df2a | opp_table_regen | SRAM 011b whole table (25+10 records) |
| b000:e1be | opp_games_count | RAM 03e9 = opponent played days |
| b000:df81 | synth_opp_batter | opp record 03ea = avg/AB/H/HR from ratings |
| b000:e086 | synth_opp_pitcher | opp record 0x11+03ea = ERA/outs/ER/0 |
| 4000:31d4 | schedule_advance | RAM 0301++,  022b,  022f,  0302/0303/030f; refresh; 03e8 |
| 4000:3164 | schedule_next_day | RAM 05f1++,  then same game setup as 31d4 |
| 8000:e198 | schedule_week_draw | schedule screen rows (7 days) |
| b000:d032 | run_scores | RAM 0204/0205 totals + 0212/021e inning cells |
| c000:37d3 | home_run_event | pitcher ER += runs; batter H++,  HR++; runs/scorebook |
| 4000:102a | next_batter_own | store batter,  024c++ (wrap 1-9),  load next + AB++ |
| 4000:10ee | charge_at_bat | RAM 03f2++ (at-bat) |
| 4000:105d | side_change | store opp batter + own pitcher,  load opp pitcher + next batter |
| b000:d31c | substitution | lineup slot = substitute; save/load batter lines; 024d/0271 |
| 4000:2e6b | win_compare | RAM 0304++ on win (no counter for ties/losses) |
| 4000:3bcf | season_reset_counts | RAM 0304=0305=0301=0 |
| 4000:3ce5 | season_reset_counts_b | RAM 0305=0301=0 (keeps wins) |
| f000:0178 | rand | AX/BX = random |
| f000:038a/03e4 | blit/wait | screen tile copy / frame wait |
| e000:42bc | play_sound | sound effect AX (0x4a win,  0x4e tie/lose,  ...) |
