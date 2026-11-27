---
id: gomoku-narabe-and-reversi-touryuumon-save-map
title: "Gomoku Narabe & Reversi Touryuumon — Save map"
sidebar_label: "Save map"
slug: /titles/gomoku-narabe-and-reversi-touryuumon-save-map
---

# Gomoku Narabe & Reversi Touryuumon: save map

Part of [Gomoku Narabe & Reversi Touryuumon](/titles/gomoku-narabe-and-reversi-touryuumon#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/gomoku-narabe-and-reversi-touryuumon/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/gomoku-narabe-and-reversi-touryuumon/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/gomoku-narabe-and-reversi-touryuumon/gomoku-narabe-and-reversi-touryuumon.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: background music (field 1), 1 to 0, only with a later build (not released yet). Give it as `--value` `[0]`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (30 fields, 25 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 7d00 | working memory | The running game's work area (stack, variables, boards being played, AI tables). Battery-backed but not save data: nothing here is read back before being rewritten at power-on | raw | confirmed |
| cartridge SRAM | 7d00 | 4 | signature | Save signature 'MS' 01 03, checked at power-on; mismatch wipes the save area and shows a 'save data initialised' message | ascii+u8 | confirmed |
| cartridge SRAM | 7d04 | 1 | background music | Effective BGM setting: 1=ON, 0=OFF (options screen stores menu choice inverted; defaults writer stores 1 when options unconfirmed) | u8 bool | confirmed |
| cartridge SRAM | 7d05 | 1 | sound effects | Effective SE setting: 1=ON, 0=OFF | u8 bool | confirmed |
| cartridge SRAM | 7d06 | 1 | cursor style | Board cursor: 0=frame, 1=arrow, 2=hand | u8 enum | confirmed |
| cartridge SRAM | 7d07 | 1 | options saved | 1 once the option screen has been confirmed; while 0 the game uses/rewrites defaults | u8 bool | confirmed |
| cartridge SRAM | 7d08 | 1 | gomoku free match: game saved | 1 = unfinished gomoku free match vs COM stored (menu offers start over / continue); cleared when that game ends | u8 bool | confirmed |
| cartridge SRAM | 7d09 | 1 | gomoku free match: level | COM strength: 0=beginner, 1=intermediate, 2=advanced | u8 enum | confirmed |
| cartridge SRAM | 7d0a | 1 | gomoku free match: side to move | 1=black, 0=white; always equals player colour (save happens on player's turn) | u8 | confirmed |
| cartridge SRAM | 7d0b | 1 | gomoku free match: player colour | 1=player has black, 0=player has white | u8 bool | confirmed |
| cartridge SRAM | 7d0c | 1 | gomoku free match: rule set | 1=plain gomoku, 2=renju | u8 enum | confirmed |
| cartridge SRAM | 7d0d | e1 | gomoku free match: board | 15x15 row-major (idx=row*15+col): 0=empty, 1=black, 2=white, shown as-is; first cell 3 = no resumable board | u8 grid | confirmed |
| cartridge SRAM | 7dee | 1 | reversi free match: game saved | 1 = unfinished reversi free match vs COM stored; cleared when that game ends | u8 bool | confirmed |
| cartridge SRAM | 7def | 1 | reversi free match: level | COM strength: 0=beginner, 1=intermediate, 2=advanced | u8 enum | confirmed |
| cartridge SRAM | 7df0 | 1 | reversi free match: side to move | 0=black, 1=white (OPPOSITE polarity to gomoku); always equals player colour | u8 | confirmed |
| cartridge SRAM | 7df1 | 1 | reversi free match: player colour | 0=player has black, 1=player has white | u8 | confirmed |
| cartridge SRAM | 7df2 | 40 | reversi free match: board | 8x8 in work-board order (idx=work_row*8+work_col): 0=empty, 2=black, 1=white (INVERTED vs gomoku); screen shows it TRANSPOSED (screen row = work col); first cell 3 = no resumable board | u8 grid | confirmed |
| cartridge SRAM | 7e32 | 1 | gomoku tournament: in progress | 1 = gomoku tournament started and continuable | u8 bool | confirmed |
| cartridge SRAM | 7e33 | 1 | gomoku tournament: level | COM strength of current round | u8 enum | confirmed |
| cartridge SRAM | 7e34 | 1 | gomoku tournament: side to move | As 7D0A for the tournament round | u8 | confirmed |
| cartridge SRAM | 7e35 | 1 | gomoku tournament: player colour | As 7D0B; random each round | u8 bool | confirmed |
| cartridge SRAM | 7e36 | 1 | gomoku tournament: rule set | Always 2 (renju) in the tournament | u8 enum | confirmed |
| cartridge SRAM | 7e37 | e1 | gomoku tournament: board | 15x15 current round, as 7D0D; first cell 3 = between rounds (leftover stones may follow) | u8 grid | confirmed |
| cartridge SRAM | 7f18 | 1 | gomoku tournament: rounds won | Rounds won; reset on new tournament | u8 count | likely |
| cartridge SRAM | 7f19 | 1 | reversi tournament: in progress | 1 = reversi tournament started and continuable | u8 bool | confirmed |
| cartridge SRAM | 7f1a | 3 | reversi tournament: header | Level, side to move, player colour of current round, as 7DEF-7DF1 | u8 x3 | likely |
| cartridge SRAM | 7f1d | 40 | reversi tournament: board | 8x8 current round, as 7DF2; first cell 3 = between rounds | u8 grid | likely |
| cartridge SRAM | 7f5d | 1 | reversi tournament: rounds won | Reversi tournament rounds won | u8 count | likely |
| cartridge SRAM | 7f5e | a2 | unused | Not referenced; zero in all 115 tree saves | - | likely |
| built-in EEPROM | 0000 | 80 | console owner data | The console's own owner profile; this game never writes it | raw | confirmed |

## Saved fields (19)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x17d00 | 4 | save_signature | code 8000:0743 write, 8000:0802 check, ROM a29b:000E bytes 4D 53 01 03; boot-time reads a test save | 8000:0743 |
| SRAM window 0x17d04 | 1 | opt_bgm_on | code 8000:B129, 8000:008F, 8000:5248; shot a test save; diff test saves | 8000:AD3E,8000:5241 |
| SRAM window 0x17d05 | 1 | opt_se_on | code 8000:B130, 8000:009F; diff test saves | 8000:AD3E,8000:5241 |
| SRAM window 0x17d06 | 1 | opt_cursor_style | code 8000:B121, 8000:6266 branches; diff test saves; shot a test save | 8000:AD3E,8000:5241 |
| SRAM window 0x17d07 | 1 | opt_saved | code 8000:B133, 8000:077B/0775; diff test saves | 8000:AD3E,8000:0775 |
| SRAM window 0x17d08 | 1 | gomoku_free_saved | code 8000:609F/60F4/078F; diffs test saves, test saves, test saves | 8000:6005,8000:60A9,8000:0789 |
| SRAM window 0x17d09 | 4 | gomoku_free_header | code 8000:606E-6082, 8000:61A0-61BC; test save: 00 01 01 01 | 8000:6005 |
| SRAM window 0x17d0d | 225 | gomoku_free_board | code 8000:6034-6068, 8000:6162-619D; diffs test saves, a test save pixel check | 8000:6005 |
| SRAM window 0x17dee | 1 | reversi_free_saved | code 8000:7A5C/7AB1/07A3; diff test saves | 8000:79C7,8000:7A66,8000:079D |
| SRAM window 0x17def | 3 | reversi_free_header | code 8000:7A31-7A3F, 8000:7B56-7B6A; test save: 00 00 00 | 8000:79C7 |
| SRAM window 0x17df2 | 64 | reversi_free_board | code 8000:79F2-7A2E, 8000:7B15-7B53; a test save save==work RAM, transpose to screen | 8000:79C7 |
| SRAM window 0x17e32 | 1 | gomoku_tour_active | code 8000:B51C/6098/07BC/5878; diff test saves | 8000:B47B,8000:6005,8000:07B1,8000:5A0D |
| SRAM window 0x17e33 | 4 | gomoku_tour_header | code 8000:606E-6082 tournament branch; test save: 00 00 00 02, test save: 00 01 01 02 | 8000:6005 |
| SRAM window 0x17e37 | 225 | gomoku_tour_board | code 8000:6034-6068, 8000:60EE/B50D/5878/613F; diffs test saves-a test save | 8000:6005,8000:60A9,8000:B47B |
| SRAM window 0x17f18 | 1 | gomoku_tour_wins | code 8000:7798 inc, 8000:B503/6C3A show; always 0 in tree | 8000:754D,8000:B47B,8000:07B1,8000:5A0D,8000:B735 |
| SRAM window 0x17f19 | 1 | reversi_tour_active | code 8000:B549/7A55/07D5/590D; never played | 8000:B47B,8000:79C7,8000:07CA,8000:5A0D |
| SRAM window 0x17f1a | 3 | reversi_tour_header | code 8000:7A31-7A3F tournament branch; never played | 8000:79C7 |
| SRAM window 0x17f1d | 64 | reversi_tour_board | code 8000:79F2-7A2E, 8000:7AAB/B53A/5914/7AFB; never played | 8000:79C7,8000:7A66,8000:B47B |
| SRAM window 0x17f5d | 1 | reversi_tour_wins | code 8000:99C7 inc, 8000:B530/8C53 show; always 0 in tree | 8000:99C7,8000:B47B,8000:07CA,8000:5A0D,8000:B73D |

## Game code that changes saved values (23)

| Address | Name | Updates |
|---|---|---|
| 8000:6005 | gomoku_autosave | 17d08\|17e32,  17d09-17d0c\|17e33-17e36,  17d0d+225\|17e37+225 |
| 8000:60A9 | gomoku_game_over_clear | 17d08=0 (free) or 17e37=3 (tournament) |
| 8000:60FB | gomoku_resume_load | work board 12788,  obj+0A/15/17,  132d8 |
| 8000:79C7 | reversi_autosave | 17dee\|17f19,  17def-17df1\|17f1a-17f1c,  17df2+64\|17f1d+64 |
| 8000:7A66 | reversi_game_over_clear | 17dee=0 or 17f1d=3 |
| 8000:7AB8 | reversi_resume_load | work board 1115c,  1067e,  obj+0A/15 |
| 8000:0743 | save_write_signature | 17d00-17d03 |
| 8000:0802 | save_check_signature | (wipe via 8000:07E3 on mismatch) |
| 8000:07E3 | save_wipe | 17d00-17d03,  17d07,  17d08,  17dee,  17e32,  17f18,  17f19,  17f5d |
| 8000:0775..8000:07D5 | flag_helpers | clear/check one flag each |
| 8000:008F | bgm_gate | (plays BGM unless muted) |
| 8000:009F | se_gate | (plays SE unless muted) |
| 8000:AD3E | options_screen | 17d04-17d07 |
| 8000:5241 | options_defaults | 17d04-17d06 = 1, 1, 0 when 17d07==0 |
| 8000:B47B | tournament_start | 17e32,  17e37,  17f18 / 17f19,  17f1d,  17f5d |
| 8000:5A0D | menu_tournament_entry | 17e32+17f18=0 or 17f19+17f5d=0 (fresh start) |
| 8000:69A6 | gomoku_setup | obj+0A/17,  132d8 |
| 8000:8948 | reversi_setup | obj+0A/15,  1067e=0,  handicap DX |
| 8000:6CBD | place_stone_gomoku | work board 12788 cell obj+19 = 1/2 |
| 8000:754D | gomoku_game_loop | calls autosave (7694) / game-over (7770); 17f18 inc |
| 8000:9200s | reversi_game_loop | calls autosave (9253) / game-over (999F); 17f5d inc |
| 8000:8E8C | reversi_flip_all | work board 1115c 1&lt;->2 |
| 8000:45A2 | sound_stub_430 | wipe via 8000:07E3 |
