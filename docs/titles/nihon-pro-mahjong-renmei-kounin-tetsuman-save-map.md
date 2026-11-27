---
id: nihon-pro-mahjong-renmei-kounin-tetsuman-save-map
title: "Nihon Pro Mahjong Renmei Kounin: Tetsuman — Save map"
sidebar_label: "Save map"
slug: /titles/nihon-pro-mahjong-renmei-kounin-tetsuman-save-map
---

# Nihon Pro Mahjong Renmei Kounin: Tetsuman: save map

Part of [Nihon Pro Mahjong Renmei Kounin: Tetsuman](/titles/nihon-pro-mahjong-renmei-kounin-tetsuman#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/nihon-pro-mahjong-renmei-kounin-tetsuman/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/nihon-pro-mahjong-renmei-kounin-tetsuman/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/nihon-pro-mahjong-renmei-kounin-tetsuman/nihon-pro-mahjong-renmei-kounin-tetsuman.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: opt_bgm (field 12), 1 to 0, only with a later build (not released yet) and `--all-copies`. Give it as `--value` `0`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (69 fields, 32 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x10 | unused head | Unused; always zero | - | confirmed |
| cartridge SRAM | 0x0010 | 0x1D4 | record copy A | Save record, copy A. Two copies (A at 0x0010, B at 0x01E4) are written in turn; the index at 0x0410 says which is newest. Rows below describe the layout at copy A offsets; copy B is identical at 0x01E4 | struct | confirmed |
| cartridge SRAM | 0x01E4 | 0x1D4 | record copy B | Save record, copy B (same layout as copy A) | struct | confirmed |
| cartridge SRAM | 0x03B8 | 0x58 | unused gap | Unused; always zero | - | confirmed |
| cartridge SRAM | 0x0410 | 0x6 | newest copy index | Which copy is newest, stored three times: 2 = copy A, 1 = copy B, 0 = no save. At power-on, if the first two disagree and the last two agree, the last two win | u16le x3 | confirmed |
| cartridge SRAM | 0x0416 | 0x4 | play counter | Running counter bumped every frame and used as random state; persists but is not save data | u32le | likely |
| cartridge SRAM | 0x041A | 0x1A7A | work memory 1 | Game working memory (data segment and stack live in battery memory); rewritten from the first frames of every session | - | likely |
| cartridge SRAM | 0x1E94 | 0x1D4 | working record | Live copy of the save record edited during play and copied to A/B on every save. At power-on its word sum must be zero or both copies are ignored and a new game starts | struct | confirmed |
| cartridge SRAM | 0x2068 | 0x5F98 | work memory 2 | Game working memory (name table, move log, buffers); not save data | - | likely |
| cartridge SRAM | 0x0010 | 0x8 | player name | Player name, up to 8 chars in game codes (あ = 0x90, ほ = 0x08, space = 0x01, 0x00 = unused); letters/digits A = 0x66 and up | game char codes | confirmed |
| cartridge SRAM | 0x0018 | 0x1 | player gender | Player gender: 0 = male, 1 = female; picks the player portrait | u8 | confirmed |
| cartridge SRAM | 0x0019 | 0x1 | menu flags | Bit per confirmed item of a 4-item master-match menu (bit set after choosing; exact menu unidentified) | bitflags | guessed |
| cartridge SRAM | 0x001A | 0x1 | opt bgm | Settings menu BGM: 1 = on, 0 = off | u8 | confirmed |
| cartridge SRAM | 0x001B | 0x1 | opt alarm | Settings menu alarm: 3 = auto, 1 = on, 0 = off; cycles 3->1->0->3 | u8 | confirmed |
| cartridge SRAM | 0x001C | 0x1 | opt tsumo | Settings menu self-drawn-win claim: 1 = auto, 0 = manual | u8 | confirmed |
| cartridge SRAM | 0x001D | 0x1 | opt after riichi | Settings menu discarding after riichi: 0 = manual, 1 = auto | u8 | confirmed |
| cartridge SRAM | 0x001E | 0x1 | opt warning | Settings menu warning: 3 = auto, 1 = on, 0 = off; cycles 3->1->0->3 | u8 | confirmed |
| cartridge SRAM | 0x001F | 0x1 | opt key layout | Settings menu key layout choice 0-3 (sub-screen) | u8 | likely |
| cartridge SRAM | 0x0020 | 0x1 | rule open tanyao | Rule 喰い断么 open tanyao (left column, row 1): 1 = allowed, 0 = not | u8 | confirmed |
| cartridge SRAM | 0x0021 | 0x1 | rule ura dora | Rule 裏ドラ ura dora (left, row 2): 1 = on, 0 = off | u8 | likely |
| cartridge SRAM | 0x0022 | 0x1 | rule kan dora | Rule 槓ドラ kan dora (left, row 3): 1 = on, 0 = off | u8 | likely |
| cartridge SRAM | 0x0023 | 0x1 | rule kan ura | Rule 槓ウラ kan ura dora (left, row 4): 1 = on, 0 = off | u8 | likely |
| cartridge SRAM | 0x0024 | 0x1 | rule double ron | Rule 二家和 double ron (left, row 5): 1 = allowed, 0 = not | u8 | likely |
| cartridge SRAM | 0x0025 | 0x1 | rule ippatsu | Rule 一発 ippatsu (left, row 6): 1 = on, 0 = off | u8 | likely |
| cartridge SRAM | 0x0026 | 0x1 | rule ippatsu loss | Rule 一発失効 when ippatsu is lost (left, row 7): 1 = 捨前 shown; other choice unplayed | u8 | likely |
| cartridge SRAM | 0x0027 | 0x1 | rule two han min | Rule 二飜縛り two-han minimum (left, row 8): 1 = on, 0 = off | u8 | likely |
| cartridge SRAM | 0x0028 | 0x1 | rule noten penalty | Rule 不聴罰符 no-ten penalty (right, row 1): 1 = on, 0 = off | u8 | confirmed |
| cartridge SRAM | 0x0029 | 0x1 | rule tsumo pinfu | Rule 自摸平和 tsumo pinfu (right, row 2): 1 = allowed, 0 = not | u8 | likely |
| cartridge SRAM | 0x002A | 0x1 | rule seven pairs | Rule 七対子 seven pairs fu (right, row 3): 0 = 25 fu shown; other choice unplayed | u8 | likely |
| cartridge SRAM | 0x002B | 0x1 | rule open pinfu | Rule 副露平和 open pinfu fu (right, row 4): 1 = 30 fu shown; other choice unplayed | u8 | likely |
| cartridge SRAM | 0x002C | 0x1 | rule ryanpeikou | Rule 二盃口 ryanpeikou (right, row 5): 1 = 3 han shown; other choice unplayed | u8 | likely |
| cartridge SRAM | 0x002D | 0x1 | rule consec triplets | Rule 三四連刻 consecutive triplets yaku (right, row 6): 0 = off, 1 = on | u8 | likely |
| cartridge SRAM | 0x002E | 0x1 | rule uma | Rule 馬 placement bonus (right, row 7): 4 choices 0-3, 1 = 5・10 shown; others unplayed | u8 | likely |
| cartridge SRAM | 0x002F | 0x1 | rule start points | Rule 持点 starting points (right, row 8): 4 choices 0-3, 0 = 25,000 shown; others unplayed | u8 | likely |
| cartridge SRAM | 0x0030 | 0x1C | suspend table | Master-match table snapshot for resume: round/hand counters plus four scores in units of 100 at +0x14; written only in master-match modes | u16le x14 | likely |
| cartridge SRAM | 0x004C | 0x4A | suspend context | Master-match progress snapshot for resume; first byte is the progress state (0 none, 1 run, 4 game on, 8 decided); rest is run context | struct | likely |
| cartridge SRAM | 0x0096 | 0x100 | suspend hand | Packed hand snapshot for resume: 4 setup bytes, 136-tile wall order, 1 packed byte, 115 packed move-log bytes | bytes | likely |
| cartridge SRAM | 0x0196 | 0x4 | mm opponents | Master-match seat opponents saved for resume | u8 x4 | likely |
| cartridge SRAM | 0x019A | 0x1 | mm tickets at start | Ticket count copied when a master-match run starts | u8 | likely |
| cartridge SRAM | 0x019B | 0x1 | tickets | Tickets shown on the main menu, 0-99 | u8 | confirmed |
| cartridge SRAM | 0x019C | 0x1 | master titles | Final master-match wins, 0-99 | u8 | likely |
| cartridge SRAM | 0x019D | 0x1 | leagues cleared | Leagues cleared, one bit per league (0x0F = all four) | bitflags | likely |
| cartridge SRAM | 0x019E | 0x1 | mm flags2 | Master-match bit flags (meaning unidentified) | bitflags | guessed |
| cartridge SRAM | 0x019F | 0x4 | mm per entry | Four per-entry bytes (meaning unidentified) | u8 x4 | guessed |
| cartridge SRAM | 0x01A3 | 0x1 | mm stage | Resume stage (0-3 leagues, 4 final; main menu branches on value &lt; 5) | u8 | likely |
| cartridge SRAM | 0x01A4 | 0x1 | mm state a | Result-flow state, set to 4 (meaning unidentified) | u8 | guessed |
| cartridge SRAM | 0x01A5 | 0x1 | mm state b | Countdown from 3 while rotating beaten opponents (exact meaning unidentified) | u8 | guessed |
| cartridge SRAM | 0x01A6 | 0x6 | opponent order | Upcoming pro opponents: shuffled 4-9 at new game, reset to 0-3 for the final, rotated as stages complete | u8 x6 | confirmed |
| cartridge SRAM | 0x01AC | 0x2 | player rating | Player strength 40-100, starts at 70; adjusted after master games and given to seats at game start | u16le | likely |
| cartridge SRAM | 0x01AE | 0x4 | league tries | Per-league challenge counts before the first title, shown as 挑戦 on records page 2 | u8 x4 | confirmed |
| cartridge SRAM | 0x01B2 | 0x8 | league clear games | Per-league games-played count at the time of clearing, shown on records page 2 once cleared | u16le x4 | likely |
| cartridge SRAM | 0x01BA | 0x2 | mm games | Master-match games completed; rating-formula input with games played | u16le | likely |
| cartridge SRAM | 0x01BC | 0x2 | stat games | Records: games played (半荘回数) | u16le | confirmed |
| cartridge SRAM | 0x01BE | 0x4 | stat points total | Records: score sum (半荘平均 base, signed) | s32le | confirmed |
| cartridge SRAM | 0x01C2 | 0x2 | stat riichi | Records: hands with riichi declared (立直率 base) | u16le | confirmed |
| cartridge SRAM | 0x01C4 | 0x2 | stat called | Records: open (called) hands (副露率 base) | u16le | confirmed |
| cartridge SRAM | 0x01C6 | 0x2 | stat hands | Records: hands played (rate divisor; no on-screen label) | u16le | likely |
| cartridge SRAM | 0x01C8 | 0x8 | stat places | Records: 1st/2nd/3rd/4th finishes (トップ率/2着率/3着率/ラス率 bases) | u16le x4 | confirmed |
| cartridge SRAM | 0x01D0 | 0x2 | stat wins | Records: player wins (和了率 base) | u16le | confirmed |
| cartridge SRAM | 0x01D2 | 0x2 | stat deal ins | Records: deal-ins (放銃率 base) | u16le | confirmed |
| cartridge SRAM | 0x01D4 | 0x4 | stat win points | Records: total points won (平均和了点 base) | u32le | confirmed |
| cartridge SRAM | 0x01D8 | 0x4 | stat deal in points | Records: total points paid on deal-ins (平均放銃点 base) | u32le | confirmed |
| cartridge SRAM | 0x01DC | 0x1 | stat best top streak | Records: longest 1st-place run (連続トップ) | u8 | confirmed |
| cartridge SRAM | 0x01DD | 0x1 | stat best no last streak | Records: longest run without last place (連続ラスなし) | u8 | confirmed |
| cartridge SRAM | 0x01DE | 0x1 | stat top streak | Records: current 1st-place run (no on-screen label) | u8 | likely |
| cartridge SRAM | 0x01DF | 0x1 | stat no last streak | Records: current run without last place (no on-screen label) | u8 | likely |
| cartridge SRAM | 0x01E0 | 0x2 | magic | Record marker 0x5200; a copy loads only when present | u16le | confirmed |
| cartridge SRAM | 0x01E2 | 0x2 | checksum | Checksum: minus the 16-bit sum of the other words, so all 0xEA record words add to 0 | u16le | confirmed |
| built-in EEPROM | 0x00 | 0x80 | unused ieep | Console memory not used by this game's save; identical in every played state | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| sram:0010-01E3 | 0x1d4 | save_copy_A | code 4800:1d51 block copy; played saves alternate A/B | 4800:1dcc |
| sram:01E4-03B7 | 0x1d4 | save_copy_B | code 4800:1d51; played saves; boot reads before first write | 4800:1dcc |
| sram:0410-0415 | 6 | save_newest_index | code 4800:1cbf vote, 4800:1dd5 write; flips on every played save | 4800:1dd5,4800:1c49,4800:1cf0 |

## Game code that changes saved values (21)

| Address | Name | Updates |
|---|---|---|
| 4800:1d51 | save_record | save_copy_A or save_copy_B,  save_newest_index,  work_trailer |
| 4800:1cbb | load_record | save_newest_index (repair/clear),  work_record |
| 4800:1c47 | new_game_defaults | work_record,  save_newest_index |
| 4800:19fb | title_main_flow | work_record via sub-calls |
| 4800:1779 | main_menu | (open/erase path) save_newest_index,  work_record |
| 4800:1de6 | enter_name_and_gender | work_name,  work_gender |
| 4800:1f07 | name_entry | work_name (8 codes) |
| 4800:1ee0 | name_charset_load | name_code_table |
| 4800:62ef | settings_menu | work_options rec+0x0a..0x0f |
| 4800:772d | rules_screen | 16 bytes at rules_edit_ptr |
| 4800:73fb | rules_defaults | 16 bytes at rules_edit_ptr |
| 4800:3a0d | stats_after_hand | stat_riichi/called/hands/wins/deal_ins/point sums |
| 4800:3bfa | stats_after_game | stat_games/places/points_total/streaks |
| 4800:443c | master_match_result | tickets/titles/leagues/rating/counters/opponents/stage bytes |
| 5000:3aa6 | pack_hand_snapshot | work_suspend_hand |
| 4800:2316 | records_screen | - |
| 4800:221f | records_average | - |
| 4800:2bab | free_match_setup | match_mode (=6),  rules_edit_ptr (=stack temp) |
| 4800:6ce2 | hand_end_flow | work_tickets (+bonus,  cap 99) |
| 4800:7c49 | portrait_loader | - |
| 4800:7fe1 | rng_mod | persistent_counter |
