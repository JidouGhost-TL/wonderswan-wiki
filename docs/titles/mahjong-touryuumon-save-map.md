---
id: mahjong-touryuumon-save-map
title: "Mahjong Touryuumon — Save map"
sidebar_label: "Save map"
slug: /titles/mahjong-touryuumon-save-map
---

# Mahjong Touryuumon: save map

Part of [Mahjong Touryuumon](/titles/mahjong-touryuumon#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/mahjong-touryuumon/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/mahjong-touryuumon/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/mahjong-touryuumon/mahjong-touryuumon.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: p1_money (field 6), 0 to 100, only with a later build (not released yet). Give it as `--value` `100`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (61 fields, 50 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| SRAM | 7e00 | 2 | magic | Save marker, the two letters "MS". If missing at power-on the game formats the save area (writes the marker, default options and three empty player files). | ascii | confirmed |
| SRAM | 7e02 | 1 | opt bgm | Option: background music on/off (1 = on). | u8 0/1 | confirmed |
| SRAM | 7e03 | 1 | opt se | Option: sound effects on/off (1 = on). | u8 0/1 | confirmed |
| SRAM | 7e04 | 1 | opt match bgm | Option: in-match music track (0 = track 1, 1 = track 2, 2 = track 3). | u8 0..2 | confirmed |
| SRAM | 7e05 | 1 | header pad | Fourth header byte; default 0, no reader found. | u8 | unknown |
| SRAM | 7e06 | 12 | p1 name | Player file 1: player name, 6 characters of 2 bytes. Kana are 0xFF plus the half-width katakana byte (0xFFB1 etc.), shown as hiragana; unused characters are 0. | u16le x6 | confirmed |
| SRAM | 7e12 | 4 | p1 money | Player file 1: prize money in 万円; tournament winnings are added here, capped at 9999. | u32le | confirmed |
| SRAM | 7e16 | 2 | p1 games total | Player file 1: half-games (hanchan) started in any mode; capped at 9999. | u16le | confirmed |
| SRAM | 7e18 | 2 | p1 in use | Player file 1: 1 = file holds a player, 0 = empty (shown as NO DATA). | u16le 0/1 | confirmed |
| SRAM | 7e1a | 14 | p1 rules tournament | Player file 1: Tournament-mode rule set, same 14-byte layout as below; its first byte is 0, which locks it so the rule screen accepts no changes. | 14 x u8 | likely |
| SRAM | 7e28 | 1 | p1 rules free editable | Free-match rule set: 1 = player may change these rules. | u8 0/1 | likely |
| SRAM | 7e29 | 1 | p1 rules free kuitan | Free-match rule: open tanyao allowed. | u8 0/1 | confirmed |
| SRAM | 7e2a | 1 | p1 rules free sanrenkou | Free-match rule: three-consecutive-triplets yaku. | u8 0/1 | confirmed |
| SRAM | 7e2b | 1 | p1 rules free tsumo pinfu | Free-match rule: pinfu allowed on self-draw. | u8 0/1 | confirmed |
| SRAM | 7e2c | 1 | p1 rules free ippatsu | Free-match rule: ippatsu yaku. | u8 0/1 | confirmed |
| SRAM | 7e2d | 1 | p1 rules free south noten | Free-match rule: South-round noten: 0 = dealer passes, 1 = dealer stays. | u8 0/1 | confirmed |
| SRAM | 7e2e | 1 | p1 rules free dobon | Free-match rule: bust-out ends the game. | u8 0/1 | confirmed |
| SRAM | 7e2f | 1 | p1 rules free west round | Free-match rule: play on into the West round. | u8 0/1 | confirmed |
| SRAM | 7e30 | 1 | p1 rules free two han min | Free-match rule: two-han minimum. | u8 0/1 | confirmed |
| SRAM | 7e31 | 1 | p1 rules free ura dora | Free-match rule: ura dora. | u8 0/1 | confirmed |
| SRAM | 7e32 | 1 | p1 rules free kan ura | Free-match rule: kan ura dora. | u8 0/1 | confirmed |
| SRAM | 7e33 | 1 | p1 rules free uma | Free-match rule: placement bonus: 0 = none, 1 = 5-10, 2 = 1-2, 3 = 1-3. | u8 0..3 | confirmed |
| SRAM | 7e34 | 1 | p1 rules free start points | Free-match rule: starting points: 0 = 25000, 1 = 26000, 2 = 27000, 3 = 30000. | u8 0..3 | confirmed |
| SRAM | 7e35 | 1 | p1 rules free unused | Free-match rule set: last byte, always 0; the rule screen never shows it and match setup never reads it. | u8 | likely |
| SRAM | 7e36 | 14 | p1 rules set2 | Player file 1: rule set 2, same layout, selected by the menu code for another game mode. | 14 x u8 | guessed |
| SRAM | 7e44 | 14 | p1 rules versus | Player file 1: rule set for Versus (link) play, received from the opponent. | 14 x u8 | likely |
| SRAM | 7e52 | 2 | p1 rec free games | Free-match record: half-games played; capped at 999. | u16le | confirmed |
| SRAM | 7e54 | 2 | p1 rec free hands | Free-match record: hands (kyoku) played; capped at 999. | u16le | confirmed |
| SRAM | 7e56 | 1 | p1 rec free place1 | Free-match record: 1st-place finishes; capped at 99. | u8 | confirmed |
| SRAM | 7e57 | 1 | p1 rec free place2 | Free-match record: 2nd-place finishes; capped at 99. | u8 | confirmed |
| SRAM | 7e58 | 1 | p1 rec free place3 | Free-match record: 3rd-place finishes; capped at 99. | u8 | confirmed |
| SRAM | 7e59 | 1 | p1 rec free place4 | Free-match record: 4th-place finishes; capped at 99. | u8 | confirmed |
| SRAM | 7e5a | 2 | p1 rec free score total | Free-match record: sum of final scores in thousands of points (signed); average = this / half-games x 1000; upper clamp +9999, no lower clamp. | s16le | confirmed |
| SRAM | 7e5c | 2 | p1 rec free score best | Free-match record: best single half-game score in thousands; starts 0, only rises. | s16le | confirmed |
| SRAM | 7e5e | 2 | p1 rec free hands won | Free-match record: hands won by the player; win rate = this x 100 / hands played; capped at 999. | u16le | confirmed |
| SRAM | 7e60 | 1 | p1 rec free beat seat3 | Free-match record: half-games finishing above the opposite seat; capped at 99. | u8 | confirmed |
| SRAM | 7e61 | 1 | p1 rec free lost seat3 | Free-match record: half-games the opposite seat finished above; capped at 99. | u8 | confirmed |
| SRAM | 7e62 | 16 | p1 rec tournament | Player file 1: Tournament-mode record, same 16-byte layout as the free-match record. | 16 bytes | likely |
| SRAM | 7e72 | 16 | p1 rec versus | Player file 1: Versus-mode record against the current link opponent, same layout; cleared when a new opponent links. | 16 bytes | likely |
| SRAM | 7e82 | 16 | p1 rec versus total | Player file 1: Versus-mode lifetime totals, same layout; updated with the versus record but never cleared. | 16 bytes | likely |
| SRAM | 7e92 | 1 | p1 unlocks opponent9 | Opponent 9 unlocked (1) or not (0); set by winning tournament 5. | u8 0/1 | confirmed |
| SRAM | 7e93 | 1 | p1 unlocks opponent10 | Opponent 10 unlocked; set by winning tournament 2. | u8 0/1 | confirmed |
| SRAM | 7e94 | 1 | p1 unlocks opponent11 | Opponent 11 unlocked; set by winning tournament 2. | u8 0/1 | confirmed |
| SRAM | 7e95 | 1 | p1 unlocks opponent12 | Opponent 12 unlocked; set by winning tournament 2. | u8 0/1 | confirmed |
| SRAM | 7e96 | 1 | p1 unlocks opponent13 | Opponent 13 unlocked; set by winning tournament 0. | u8 0/1 | confirmed |
| SRAM | 7e97 | 1 | p1 unlocks opponent14 | Opponent 14 unlocked; set by winning tournament 0. | u8 0/1 | confirmed |
| SRAM | 7e98 | 1 | p1 unlocks opponent15 | Opponent 15 unlocked; set by winning tournament 0. | u8 0/1 | confirmed |
| SRAM | 7e99 | 1 | p1 unlocks opponent16 | Opponent 16 unlocked; set by winning tournament 1. | u8 0/1 | confirmed |
| SRAM | 7e9a | 1 | p1 unlocks opponent17 | Opponent 17 unlocked; set by winning tournament 1. | u8 0/1 | confirmed |
| SRAM | 7e9b | 1 | p1 unlocks opponent18 | Opponent 18 unlocked; set by winning tournament 1. | u8 0/1 | confirmed |
| SRAM | 7e9c | 1 | p1 unlocks opponent19 | Opponent 19 unlocked; set by winning tournament 1. | u8 0/1 | confirmed |
| SRAM | 7e9d | 1 | p1 unlocks opponent20 | Opponent 20 unlocked; set by winning tournament 3. | u8 0/1 | confirmed |
| SRAM | 7e9e | 1 | p1 unlocks opponent21 | Opponent 21 unlocked; set by winning tournament 3. | u8 0/1 | confirmed |
| SRAM | 7e9f | 1 | p1 unlocks opponent22 | Opponent 22 unlocked; set by winning tournament 3. | u8 0/1 | confirmed |
| SRAM | 7ea0 | 1 | p1 unlocks opponent23 | Opponent 23 unlocked; set by winning tournament 4. | u8 0/1 | confirmed |
| SRAM | 7ea1 | 1 | p1 unlocks opponent24 | Opponent 24 unlocked; set by winning tournament 4. | u8 0/1 | confirmed |
| SRAM | 7ea2 | 12 | p1 versus name | Player file 1: last Versus (link) opponent name, 6 characters, same encoding as the player name. | u16le x6 | likely |
| SRAM | 7eae | 168 | p2 file | Player file 2: same 168-byte layout as player file 1 (offset +0xA8). | as file 1 | confirmed |
| SRAM | 7f56 | 168 | p3 file | Player file 3: same layout as player file 1 (offset +0x150). | as file 1 | confirmed |
| SRAM | 7ffe | 2 | tail unused | Last 2 bytes of cartridge memory, not used. | - | unknown |
| SRAM | 0000 | 32256 | work area | Cartridge memory 0000-7DFF is working memory, not save data: rewritten at every power-on before being read. | - | confirmed |

## Saved fields (4)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x7e00-7e05 | 6 | save_header | code 4000:102c, 4000:f260; diff test saves | 4000:102c(format),4000:f260(option screen incl f2db toggles) |
| 0x7e06-7ead | 168 | player_file_1 | stride 0x7e06+file*0xA8 in all accessors; diffs test saves, test saves, test saves | 4000:0ff1,4000:f5e9,4000:dda9,4000:de36,4000:df4a,4000:55ef,4000:e92f,4000:ee0a |
| 0x7eae-7f55 | 168 | player_file_2 | stride code; 7ec0 read at boot | same as file 1 |
| 0x7f56-7ffd | 168 | player_file_3 | stride code; 7f68 read at boot | same as file 1 |

## Game code that changes saved values (31)

| Address | Name | Updates |
|---|---|---|
| 4000:8958 | boot_chain | (calls 4000:102c during power-on init) |
| 4000:102c | save_check_format | 7e00-7e05 header,  all 3 files via 4000:0ff1 |
| 4000:0ff1 | file_reset | player file N (168 bytes from template) |
| 4000:f5e9 | file_new_player | file+00 name,  +0c/+0e money=0,  +10 games=0,  +12 in_use=1 (after file_reset) |
| 4000:faeb | file_screen_init | cur_file=0; draws file screen |
| 4000:f938 | file_screen_draw | - |
| 4000:66a6 | name_entry_screen | ds:07b4 name buffer |
| 4000:02ec | menu_dispatch | (dispatches to 4000:f5e9 on new-player confirm) |
| 4000:f260 | options_init | 7e02&=1,  7e03&=1,  7e04%=3 (toggle writes at 4000:f2db inside) |
| 4000:00b9 | bgm_gate | - |
| 4000:00cd | se_gate | - |
| 4000:4df3 | tournament_menu_rules | cur_rule_set=0 |
| 4000:5eb8 | freematch_menu_rules | cur_rule_set=1 |
| 4000:2445 | ruleset2_menu | cur_rule_set=2 |
| 4000:e51e | rule_screen_draw_row | - |
| 4000:e92f | rule_edit_handler | current rule-set bytes 1-12 in place; link send staging |
| 4000:2467 | match_setup_rules_A | (match config from rules) |
| 4000:94e6 | match_setup_rules_B | (match config from rules) |
| 4000:6040 | freematch_opponent_select | (opponent picks; calls 4000:dda9 rec 0 at 4000:611d) |
| 4000:5b38 | opponent_draw | - |
| 4000:54be | tournament_start_site | record index 1 (gap code before 4000:54d2) |
| 4000:f020 | versus_start | record index 2; applies rules |
| 4000:dda9 | record_match_start | file+0x10 games_total (cap 9999); rec[n]+0 games (cap 999); rec3+0 if versus |
| 4000:97d0 | hand_end_trigger | (calls 4000:de36) |
| 4000:de36 | record_hand_end | rec[n]+2 hands,  rec[n]+0xC hands_won; rec3 same in versus |
| 4000:82a3 | match_end_trigger | (calls 4000:df4a) |
| 4000:df4a | record_match_end | rec[n]+8 total/+0xA best/+4..7 places/+0xE/F seat compare; rec3 same in versus modes |
| 4000:54d2 | tournament_bracket_update | ds:0x1418 bracket words |
| 4000:55ef | tournament_postmatch | file+0xC money (+prize,  clamp 9999); file+0x8C..0x9B unlock flags |
| 4000:ee0a | versus_link_setup | file rule set 3 (14 bytes),  rec2 cleared (16 bytes),  file+0x9C opponent name |
| 4000:d6b1 | record_screen_draw | - |
