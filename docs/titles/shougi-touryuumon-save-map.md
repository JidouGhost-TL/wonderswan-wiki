---
id: shougi-touryuumon-save-map
title: "Shougi Touryuumon — Save map"
sidebar_label: "Save map"
slug: /titles/shougi-touryuumon-save-map
---

# Shougi Touryuumon: save map

Part of [Shougi Touryuumon](/titles/shougi-touryuumon#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/shougi-touryuumon/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/shougi-touryuumon/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/shougi-touryuumon/shougi-touryuumon.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Standard shogi move count (field 15), 4 to 6, with Swankit v0.1.1. Give it as `--value` `6`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Continuing a standard game against the computer:** An edited cartridge save changed the displayed move count from 004 to 006 on the same board. After a pawn move and the computer’s reply, the game saved the new board and move count 008. Both returned when continuing from a fresh start. Skipping the pawn move confirmation kept the same board and 006. Restoring the original save brought back the 004 board.
Checked on one standard game against the computer.

## Save layout (26 fields, 9 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 7e00 | working memory | The running game's work area (stack top 7DE0, variables, live board). Battery-backed but not part of the save: at power-on nothing here is read before being rewritten | raw | confirmed |
| cartridge SRAM | 7e00 | 4 | signature | Save signature 'MS' 01 03, checked at power-on; a mismatch rewrites it, clears the saved-game flags and shows a 'save data initialised' message | ascii+u8 | confirmed |
| cartridge SRAM | 7e04 | 1 | reserved | Cleared together with the game flags when the save is initialised; never read by the game | u8 | likely |
| cartridge SRAM | 7e05 | 1 | standard shogi vs computer: game saved | 1 = an unfinished standard-shogi game against the computer is stored; the mode menu then enables 'continue'. Cleared when the game ends or 'start from the beginning' is chosen | u8 bool | confirmed |
| cartridge SRAM | 7e06 | 2 | standard shogi: computer level | Computer strength chosen in the match settings; 0 = beginner, higher = stronger | u16le | confirmed |
| cartridge SRAM | 7e08 | 1 | standard shogi: player moves first/second | 0 = the player moves first, 1 = the player moves second; decides which side the computer plays | u8 bool | confirmed |
| cartridge SRAM | 7e09 | 1 | standard shogi: time limit | Time limit setting: 0 and 1 = a per-move clock (reset after each move), 2 and 3 = a total clock (2 = half the time of 3), 4 = no limit | u8 enum | likely |
| cartridge SRAM | 7e0a | 1 | standard shogi: handicap | Handicap: 0 = even game, 1 = one lance removed, 2 = bishop removed, 3 = rook removed, 4 = rook and lance removed, 5 = rook and bishop removed, 6 = rook, bishop and both lances removed (pieces removed from the side at the bottom of the board) | u8 enum | likely |
| cartridge SRAM | 7e0b | 51 | standard shogi: board | 9x9 board, row by row from the top of the screen (index = row*9 + column, column 0 = left edge of the screen). 0 = empty; piece codes 1 king, 2 rook, 3 bishop, 4 gold, 5 silver, 6 knight, 7 lance, 8 pawn, 9 promoted rook, 10 promoted bishop, 11 promoted silver, 12 promoted knight, 13 promoted lance, 14 promoted pawn; positive = the side that starts at the bottom, negative (two's complement, e.g. F8 = -8) = the side at the top. 9D in the first cell means no board to resume | s8 grid | confirmed |
| cartridge SRAM | 7e5c | 9 | standard shogi: pieces in hand, bottom side | Captured pieces held by the side that started at the bottom, one count per piece code (index 2 = rooks ... 8 = pawns; indexes 0 and 1 unused) | u8 x9 | likely |
| cartridge SRAM | 7e65 | 9 | standard shogi: pieces in hand, top side | As 7E5C, for the side that started at the top | u8 x9 | likely |
| cartridge SRAM | 7e6e | 1 | standard shogi: side to move | 0 = bottom side to move, 1 = top side to move (saving happens only when it is the human player's turn) | u8 | likely |
| cartridge SRAM | 7e6f | 1 | standard shogi: bottom side controller | Who plays the bottom side: 0 = the player, 1 = the computer, 2 = link-cable opponent (link games are never saved) | u8 enum | confirmed |
| cartridge SRAM | 7e70 | 1 | standard shogi: top side controller | Who plays the top side, as 7E6F | u8 enum | confirmed |
| cartridge SRAM | 7e71 | 1 | standard shogi: board turned | 1 = the board is shown turned round (the player moves second and plays from the bottom of the screen), 0 = normal | u8 bool | likely |
| cartridge SRAM | 7e72 | 1 | standard shogi: reserved | Hole in the game state: low byte of game-object word +35, which no game logic ever touches; always 0 | u8 | likely |
| cartridge SRAM | 7e73 | 2 | standard shogi: move count | Number of moves played so far (shown as a count under the board) | u16le | confirmed |
| cartridge SRAM | 7e75 | 4 | standard shogi: clock | Remaining time on the clock in game ticks; FFFFFFFF = no time limit | u32le | likely |
| cartridge SRAM | 7e79 | 1 | second mode: game saved | 1 = an unfinished game of the second mode with a computer opponent (most likely the small-board variant) is stored | u8 bool | likely |
| cartridge SRAM | 7e7a | 73 | second mode: game | Same layout as 7E06-7E78 (settings, board, hands, turn, controllers, move count, clock) | as 7E06 | likely |
| cartridge SRAM | 7eed | 1 | winning-streak mode: in progress | Non-zero while a winning-streak run is in progress; 1 after a game position is stored, 2 set on the round result screen | u8 | likely |
| cartridge SRAM | 7eee | 1 | winning-streak mode: stage | Current stage in the winning-streak mode: bit 7 = flag, low bits = stage value 0-9 with wrap (9->flag-set, 0->9); shown on screen and lowered by one after a lost round | u8 count | likely |
| cartridge SRAM | 7eef | 73 | winning-streak mode: game | Same layout as 7E06-7E78; a 9D in the first board cell (7EF4) means between rounds, no board to resume | as 7E06 | likely |
| cartridge SRAM | 7f62 | 1 | fourth mode: game saved | 1 = an unfinished game of the fourth mode (most likely the tactics-study mode) is stored | u8 bool | likely |
| cartridge SRAM | 7f63 | 73 | fourth mode: game | Same layout as 7E06-7E78 | as 7E06 | likely |
| cartridge SRAM | 7fd6 | 2a | unused | Not referenced by the game; stays zero | - | likely |

## Saved fields (11)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x17e00 | 4 | save_signature | code 8000:0E44 write, 8000:0EDF check; first-boot write; power-on trace | 8000:0E44 |
| SRAM window 0x17e04 | 1 | save_reserved | code 8000:0E76 only; full-code sweep found no reader | 8000:0E76 |
| SRAM window 0x17e05 | 1 | slot0_saved | code; game-start write; verified continue on a real save | 8000:365F,8000:0E8A,8000:510C |
| SRAM window 0x17e06 | 115 | slot0_block | code 8000:362E/375A; game-start/move/take-back diffs; write-watch trace | 8000:362E |
| SRAM window 0x17e79 | 1 | slot1_saved | code; power-on menu read (read-only) | 8000:366A,8000:0E9E,8000:5113 |
| SRAM window 0x17e7a | 115 | slot1_block | code | 8000:362E |
| SRAM window 0x17eed | 1 | slot2_state | code; power-on menu read (read-only) | 8000:3675,8000:BD0C,8000:0EB2 |
| SRAM window 0x17eee | 1 | streak_stage | code INC/DEC/wrap/display/clear sites | 8000:5155,8000:729E-in-6e11,8000:BDCE,8000:BB58,8000:0EB2 |
| SRAM window 0x17eef | 115 | slot2_block | code | 8000:362E,8000:511A,8000:BDDE |
| SRAM window 0x17f62 | 1 | slot3_saved | code; power-on menu read (read-only) | 8000:3680,8000:0ECB,8000:5121 |
| SRAM window 0x17f63 | 115 | slot3_block | code | 8000:362E |

## Game code that changes saved values (29)

| Address | Name | Updates |
|---|---|---|
| 8000:362E | shogi_autosave | slot flag (17e05\|17e79\|17eed\|17f62)=1,  block +00..+72 |
| 8000:375A | shogi_resume_load | obj+24..28,  11de4 board,  11e54/11e66,  10910,  10912,  10918,  1091a,  1091c,  1091e/10920,  obj+35 |
| 8000:4587 | clock_and_save_on_turn | 1091e/10920 clock; calls 8000:362E |
| 8000:0E44 | save_sig_write | 17e00-17e03 |
| 8000:0EDF | save_sig_check | calls wipe (8000:0F19-0F32: 0E44,  0E76,  0E8A,  0E9E,  0EB2,  0ECB) |
| 8000:0E76 | save_clear_reserved | 17e04=0 |
| 8000:0E8A/0E9E/0EB2/0ECB | save_clear_flags | 17e05\|17e79\|17eed+17eee\|17f62=0 |
| 8000:0E90/0EA4/0EBD/0ED1 | save_test_flags | AX=FFFF empty / 0 set |
| 8000:50F2 | game_end_clear_slot | 17e05\|17e79\|17f62=0,  or 17ef4=9D; 17eee+1 (slot-3-completion branch) |
| 8000:C2A6 | new_game_clear_slot | slot flag=0 via 0E8A/0E9E/0EB2/0ECB |
| 8000:5352 | game_setup_from_settings | obj+24..28,  10918/1091a |
| 8000:6283 | game_setup_alt | obj+24..28 (defaults 0, 0, 4, 0 or tournament: time limit 3) |
| 8000:5237/8000:60EE | session_preload | call 8000:4587 |
| 8000:6062/8000:766F | ingame_tick | call 8000:591E/6E11 dispatchers |
| 8000:6E11/8000:591E | ingame_dispatch | 4587 tick/save,  50F2 on state 7,  362E after game end,  INC 17EEE on completion |
| 8000:89FE | flow_save | push 766f,  save via 8000:362E |
| 8000:9BE7/8000:C3C1 | load_menu | draw slot entries from flag tests |
| 8000:A64F | setup_menu | clear slots 0/1,  launch 6283/5352 |
| 8000:A2FA | slot_gate | AX=1 slot available / 0 not |
| 8000:BA03 | rank_screen | [SI+0x88]=17EEE&0x7F; reset 17EEE when >9 |
| 8000:BB58 | rank_adjust | 17EEE INC/DEC with wrap,  bit7 set/clear; 17eed=2; 17ef4 tombstones |
| 8000:8D09 | rank_match_setup | struct from 17EEE -> 6283 slot 2 |
| 8000:3C97 | result_screen | display 17EEE via digit-draw 8000:174A (mode-2 branch) |
| 8000:35E0 | far_memcpy | dst &lt;- src,  n bytes |
| 8000:DDCA | make_move | 11de4 board,  11e54/11e66 hands,  10912 |
| 8000:39B8 | turn_board_round | 11de4 board rotated,  1091c toggled |
| 8000:BD0C | streak_round_result | 17eed=2,  17eee-1,  17ef4=9D |
| 8000:0000 | reset_boot | SRAM init map,  stack,  main loop via 0233-dispatch |
| 8000:0233/01EF/026C | state_dispatch_push_pop | top-of-stack far call; push/pop |
