---
id: taikyoku-igo-heisei-kiin-save-map
title: "Taikyoku Igo: Heisei Kiin — Save map"
sidebar_label: "Save map"
slug: /titles/taikyoku-igo-heisei-kiin-save-map
---

# Taikyoku Igo: Heisei Kiin: save map

Part of [Taikyoku Igo: Heisei Kiin](/titles/taikyoku-igo-heisei-kiin#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/taikyoku-igo-heisei-kiin/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/taikyoku-igo-heisei-kiin/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (131,072 bytes)](/saves/taikyoku-igo-heisei-kiin/taikyoku-igo-heisei-kiin.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Black's clock in the suspended game (field 33), 7 to 4507 ticks, with Swankit v0.1.1. Give it as `--value` `4507`. Continuing uses up the suspend save. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Re-saving a suspended match:** After editing Black’s clock in a suspended match, confirming Save and Quit made a new suspend save. The next start resumed the board with Black’s clock at 00:01:06. Starting again from the save after that resume, without suspending again, went to the tutorial. Skipping the Save and Quit confirmation did not create another suspend.

## Save layout (60 fields, 29 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x12 | init data a | Program data filled from the cartridge at a fresh start (no valid key); kept as-is when a suspended game is resumed | mixed | confirmed |
| cartridge SRAM | 0x0012 | 0x4 | random seed | Random number state used by the game (changes almost every frame); restored on resume | u32le | confirmed |
| cartridge SRAM | 0x0016 | 0x2 | unknown 0016 | Not decoded (read at power-on, zero in every save image) | u16le | guessed |
| cartridge SRAM | 0x0018 | 0x6 | display layers | Copy of which screen layers (background, foreground, sprites) are switched on, one word each | u16le[3] | confirmed |
| cartridge SRAM | 0x001e | 0x1c6 | init data b | Rest of the program data filled from the cartridge at a fresh start; not decoded field by field | mixed | likely |
| cartridge SRAM | 0x01e4 | 0x20 | resume key | Save marker: the Shift-JIS text for the Go keyword phrase. Written only by the save-and-quit menu command. At power-on it is compared with the copy in the cartridge program: if equal the game resumes from memory, otherwise all memory from 0x01E4 to 0xCAD3 is cleared and a new session starts. Either way it is overwritten with 0xFF right after the check, so a suspended game can be resumed once | sjis[32] | confirmed |
| cartridge SRAM | 0x0204 | 0x10 | reserved 0204 | Reserved; zero in every save image | - | likely |
| cartridge SRAM | 0x0214 | 0x2 | halted after save | 1 after save-and-quit: the main loop stops running the game so the player can switch off. Reset to 0 at every power-on | u16le | confirmed |
| cartridge SRAM | 0x0216 | 0x2 | resumed flag | 1 when this power-on found a valid key and is resuming; 0 for a new session (the value stored in the image is from the session that saved and is overwritten at boot) | u16le | confirmed |
| cartridge SRAM | 0x0218 | 0x112 | system area a | Not decoded: sound, timers and task bookkeeping | mixed | guessed |
| cartridge SRAM | 0x032a | 0x4 | frame counter | Frame counter increased by the vertical blank interrupt; used to time the main loop | u32le | confirmed |
| cartridge SRAM | 0x032e | 0x2 | tick counter | Second counter increased every interrupt | u16le | likely |
| cartridge SRAM | 0x0330 | 0x6e4 | system area b | Not decoded: display, input and task records of the running screens | mixed | guessed |
| cartridge SRAM | 0x0a14 | 0x18 | menu task | Record of the in-game function menu: +0 state word (0x0BC2 board cursor during play, 0x07D0 menu list open, 0x0A28 confirm dialog, 0x1B58 saved and halted), +6 active flag (1 while the menu runs), +0x12 menu flag (0 in game, 0xFFFF menu open, 0x0020 after save), +0x14 menu tag (3 while open), +0x16 cursor item (0-7, 5 = save-and-quit). This is why a resumed game reopens with the menu on screen | struct | confirmed |
| cartridge SRAM | 0x0a2c | 0xbd | unknown 0a2c | Not decoded; part of it differs between 9-line and 13-line games | mixed | guessed |
| cartridge SRAM | 0x0ae9 | 0x169 | board | The Go board as shown on screen: one byte per point, 0 empty, 1 black, 2 white, 0xFF off the board. Point (x, y) is at 0x0AE9 + 19*y + x with x = 0 the left column and y = 0 the bottom row as shown; rows are 19 bytes long whatever the board size, the unused part of each row and the unused rows are 0xFF | u8[19*19] | confirmed |
| cartridge SRAM | 0x0c52 | 0x3c | board guard | 59 bytes of 0xFF plus one zero byte; set when a game starts, zero before. Likely board-fill overflow or guard area | u8[60] | likely |
| cartridge SRAM | 0x0c8e | 0x169 | board copy 1 | Second copy of the board in the same layout and origin, but off-board bytes are 0x00 instead of 0xFF; stone bytes match the main board exactly | u8[361] | likely |
| cartridge SRAM | 0x0df7 | 0x9 | copy1 tail | Zero padding after the first board copy | - | likely |
| cartridge SRAM | 0x0e00 | 0x74e | unknown 0e00 | Not decoded (includes buffers for the link-cable game settings) | mixed | guessed |
| cartridge SRAM | 0x154e | 0x4 | size record ptr | Far pointer to the cartridge record for the chosen board size (offset 0x000C for 9 lines, 0x001E for 13 lines, segment 0xC1BE); word +8 of that record is the line count | u16le offset + u16le segment | confirmed |
| cartridge SRAM | 0x1552 | 0x2 | play mode | Play mode; 0 in every save made against the computer (another value is set by the title menu, probably the two-player link mode) | u16le | guessed |
| cartridge SRAM | 0x1554 | 0x2 | reserved 1554 | Reserved; zero in every save image | u16le | likely |
| cartridge SRAM | 0x1556 | 0x2 | music on | Background music switch from the settings screen (1 = on): when 0 the tune is not started | u16le | likely |
| cartridge SRAM | 0x1558 | 0x2 | sound effects on | Sound effect switch from the settings screen (1 = on) | u16le | likely |
| cartridge SRAM | 0x155a | 0x2 | black is computer | Who plays black: 0 = the player, 1 = the computer | u16le | confirmed |
| cartridge SRAM | 0x155c | 0x2 | com level | Computer strength, 0-3 shown as level 1-4 | u16le | confirmed |
| cartridge SRAM | 0x155e | 0x2 | board size index | Board size choice: 0 = 9 lines, 1 = 13 lines | u16le | confirmed |
| cartridge SRAM | 0x1560 | 0x2 | handicap index | Handicap choice 0-9: 0 = even game (komi 6), 1 = no komi, 2-9 = that many handicap stones | u16le | confirmed |
| cartridge SRAM | 0x1562 | 0x2 | setting 5 | Fifth setup value sent with the link-cable settings; default 10; meaning not decoded | u16le | guessed |
| cartridge SRAM | 0x1564 | 0x8 | music state | Current tune number, its length, a copy of the music switch and a countdown to restart it | u16le[4] | likely |
| cartridge SRAM | 0x156c | 0x2 | clock running | 1 while a player's clock is running, 0 when stopped (menus, end of game) | u16le | likely |
| cartridge SRAM | 0x156e | 0x2 | clock side | Whose clock is counting: 0 = black, 1 = white, 0xFFFF = none | u16le | confirmed |
| cartridge SRAM | 0x1570 | 0x4 | black time | Black's total thinking time in frames (about 75 per second), shown as hh:mm:ss | u32le | confirmed |
| cartridge SRAM | 0x1574 | 0x4 | white time | White's total thinking time in frames | u32le | confirmed |
| cartridge SRAM | 0x1578 | 0xc | anim channel a | Stone/blink animation channel: enable flag, two selectors, a toggle, a countdown from 150 frames that reloads, and a trigger flag. Idle (0) with the menu open, running during play | u16le[6] | likely |
| cartridge SRAM | 0x1584 | 0x6 | anim channel b | Second animation channel (enable, selector, 150-frame countdown); same code shape as channel A. Zero in every save image | u16le[3] | likely |
| cartridge SRAM | 0x158a | 0x2 | move count | Number of moves played (passes included, handicap stones excluded); the undo command takes 2 off | u16le | confirmed |
| cartridge SRAM | 0x158c | 0x1 | rec1 head | Record tag byte; zero | u8 | likely |
| cartridge SRAM | 0x158d | 0x169 | rec1 board | Board copy in the first game-record block, same layout and origin, but off-board bytes are 0x00; stone bytes match the main board | u8[361] | likely |
| cartridge SRAM | 0x16f6 | 0x3b | rec1 tail | Zero padding at the end of the first record block | - | likely |
| cartridge SRAM | 0x1731 | 0x1 | spare 1731 | Spare byte between the record blocks; zero | - | likely |
| cartridge SRAM | 0x1732 | 0x1 | rec2 head | Record tag byte; zero | u8 | likely |
| cartridge SRAM | 0x1733 | 0x169 | last move marker | Highlight board in the second game-record block, same 19-wide layout: after move N a single byte 100+N sits at the played point (even before the stone appears on the main board while the computer is moving), 0 elsewhere. At move 0 an even game is all zero; a handicap game shows the handicap stones as plain stones until the first move | u8[361] | confirmed |
| cartridge SRAM | 0x189c | 0x3b | rec2 tail | Zero padding at the end of the second record block | - | likely |
| cartridge SRAM | 0x18d7 | 0x1 | gap 18d7 | Zero padding byte | - | likely |
| cartridge SRAM | 0x18d8 | 0x2 | side to move | Colour to move: 1 = black, 2 = white | u16le | confirmed |
| cartridge SRAM | 0x18da | 0x4 | unknown 18da | Two words set to 2 and 1 at game start, 0 before; not decoded | u16le[2] | guessed |
| cartridge SRAM | 0x18de | 0x2 | board lines | Board size in lines (9 or 13), copied from the board size record | u16le | confirmed |
| cartridge SRAM | 0x18e0 | 0x2 | handicap stones | Number of handicap stones from the handicap table | u16le | confirmed |
| cartridge SRAM | 0x18e2 | 0x2 | komi | Komi in whole points from the handicap table (6 for an even game, 0 otherwise) | u16le | confirmed |
| cartridge SRAM | 0x18e4 | 0x14 | game counters | Ten words cleared at game start (one set to 1); probably captured-stone counts and pass/end flags; not separated | u16le[10] | guessed |
| cartridge SRAM | 0x18f8 | 0x1c | reserved 18f8 | Reserved; zero in every save image | - | likely |
| cartridge SRAM | 0x1914 | 0x2 | com random | Random number used by the computer player | u16le | confirmed |
| cartridge SRAM | 0x1916 | 0x2 | com random calls | Number of random draws since seeding | u16le | confirmed |
| cartridge SRAM | 0x1918 | 0xb1bc | work area | Large working area: search boards and lists of the computer player, move lists and display buffers (many board-shaped tables change after each move, including the computer's chosen point and +100 search marks). Not decoded field by field; the game needs all of it to resume | mixed | guessed |
| cartridge SRAM | 0xcad4 | 0x252c | unused | Not used; stays zero | - | confirmed |
| cartridge SRAM | 0xf000 | 0xae0 | stack | Processor stack area; contents are left over from the moment of saving and are not used on resume (the stack pointer is reset at power-on) | - | confirmed |
| cartridge SRAM | 0xfae0 | 0x10520 | unused high | Not used; stays zero (cartridge memory is 1 Mbit, the game only uses the first 64 KB window) | - | confirmed |
| built-in EEPROM | 0x0000 | 0x80 | not used | Not written by this game (only the console owner data is there); identical before and after saving | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x101e4 | 0x20 | sram_resume_key | code 8000:0122 write, 8000:002B compare, 8000:0038 wipe FF; present only in suspended-game images | 8000:0122,8000:0038 |
| SRAM window 0x10214 | 2 | halted_after_save | code 8C79:03EA, 8000:00CF, 8000:010F | 8C79:03EA,8000:00CF |
| SRAM window 0x10216 | 2 | resumed_flag | code 8000:00D5, 8C79:04B8 | 8000:00D5 |

## Game code that changes saved values (22)

| Address | Name | Updates |
|---|---|---|
| 8000:0000 | boot_check_resume | resumed_flag, halted_after_save, sram 0000-01E3 (init copy), sram 01E4-CAD3 (clear) |
| 8000:0122 | save_write_resume_key | sram_resume_key |
| 8000:E226 | lcg_multiply | rng temporaries |
| 8000:FE81 | search_mark_write | com_search_marks |
| 8026:01AC | vblank_counters | frame_counter, tick_counter |
| 82AA:0505 | main_rng_next | rng_seed |
| 82FE:028C | display_apply | disp_layer_shadow, display port |
| 8937:0010 | game_apply_defaults | black_is_com, com_level, board_size_idx, handicap_idx, setting_5, music_on, se_on, play_mode, size_record_ptr |
| 8937:023D | clock_tick | player_time[clock_side] |
| 8937:060B | clock_control | clock_running, clock_side |
| 8937:0633 | anim_tick_a | anim_a (timer,  toggle,  flag) |
| 8937:07DC | anim_start_a | anim_a |
| 8937:081E | anim_tick_b | anim_b |
| 8A24:01BA | apply_setup_settings | black_is_com, com_level, board_size_idx, handicap_idx, size_record_ptr |
| 8A24:038A | apply_link_settings | black_is_com, com_level, board_size_idx, handicap_idx, setting_5, size_record_ptr |
| 89DA:0002 | new_game_init | move_count, side_record_1, highlight_record, side_to_move, board_lines, handicap_stones, komi, game_counters |
| 8B26:02A5 | end_turn | move_count, turn record fields |
| 8B26:0B82 | board_buffers_init | board, board_copy_1, rec1_board, highlight_record pointers |
| 8C79:0122 | ingame_menu_task | menu_task, halted_after_save, sram_resume_key (via 8000:0122) |
| 8E32:0003 | com_move_dispatch | com_move_pos, com_search_marks |
| 8E32:0153 | com_rng_seed | com_rng, com_rng_count |
| 8E32:015D | com_rng_next | com_rng, com_rng_count |
