---
id: macross-true-love-song-save-map
title: "Macross: True Love Song — Save map"
sidebar_label: "Save map"
slug: /titles/macross-true-love-song-save-map
---

# Macross: True Love Song: save map

Part of [Macross: True Love Song](/titles/macross-true-love-song#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/macross-true-love-song/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/macross-true-love-song/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/macross-true-love-song/macross-true-love-song.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (73 fields, 20 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x400 | slot1 | Save slot 1: a copy of the game's 256 story variables (16-bit each); only the first 0x200 bytes are used | block | confirmed |
| cartridge SRAM | slot+0x000 | 0x8 | unknown | Story variables 0-3; zero in every save (game memory 0x0200) | u16le x4 | guessed |
| cartridge SRAM | slot+0x008 | 0x2 | fighter | Fighter skill level shown on the schedule screen (0-99) (game memory 0x0208) | u16le | confirmed |
| cartridge SRAM | slot+0x00A | 0x2 | gerwalk | Gerwalk skill level (0-99) (game memory 0x020A) | u16le | confirmed |
| cartridge SRAM | slot+0x00C | 0x2 | battroid | Battroid skill level (0-99) (game memory 0x020C) | u16le | confirmed |
| cartridge SRAM | slot+0x00E | 0x2 | unknown | Story variable 7; zero in every save (game memory 0x020E) | u16le | guessed |
| cartridge SRAM | slot+0x010 | 0xe | schedule | The week's schedule, one activity per day Sunday to Saturday: 1 = F1 training, 7 = patrol, 0x0E = rest; other codes not seen except 0x06 once. With 0 HP the next day is forced to rest (game memory 0x0210) | u16le x7 | confirmed |
| cartridge SRAM | slot+0x01E | 0x2 | day | Current day of the month, counted from 0 (0 = the 1st) (game memory 0x021E) | u16le | confirmed |
| cartridge SRAM | slot+0x020 | 0x2 | month | Current month, counted from 0 (6 = July, 7 = August) (game memory 0x0220) | u16le | confirmed |
| cartridge SRAM | slot+0x022 | 0x6 | mission rank x3 | Three copies of 3 x mission level (see 0x09E); zero in every save (game memory 0x0222) | u16le x3 | likely |
| cartridge SRAM | slot+0x028 | 0x8 | mission list a | Four entries picked from a mission table at random (0xFF = none) (game memory 0x0228) | u16le x4 | likely |
| cartridge SRAM | slot+0x030 | 0x6 | unknown | Story variables 24-26 (values 4,1,2 in every save) (game memory 0x0230) | u16le x3 | guessed |
| cartridge SRAM | slot+0x036 | 0x8 | mission list b | Second set of four entries from the same mission table record (game memory 0x0236) | u16le x4 | likely |
| cartridge SRAM | slot+0x03E | 0x12 | unknown | Story variables 31-39; zero in every save (game memory 0x023E) | u16le x9 | guessed |
| cartridge SRAM | slot+0x050 | 0x2 | script flag | Flag set and cleared by the story script while it runs; zero in saves (game memory 0x0250) | u16le | guessed |
| cartridge SRAM | slot+0x052 | 0x2 | popularity | Popularity shown on the schedule screen (0-9999) (game memory 0x0252) | u16le | confirmed |
| cartridge SRAM | slot+0x054 | 0x2 | wait counter | Counter that goes up by one every frame the story waits for a button (a rough play-time count) (game memory 0x0254) | u16le | likely |
| cartridge SRAM | slot+0x056 | 0x1a | unknown | Story variables 43-55; zero in every save (game memory 0x0256) | u16le x13 | guessed |
| cartridge SRAM | slot+0x070 | 0x2 | mission flow state | Mission-flow state: 1 = no mission offered, 0 = continue, 3 = missions still left (game memory 0x0270) | u16le | likely |
| cartridge SRAM | slot+0x072 | 0x2 | unknown | Story variable 57; zero in every save (game memory 0x0272) | u16le | guessed |
| cartridge SRAM | slot+0x074 | 0x2 | week of month | Week number inside the month, from the calendar table (0-4) (game memory 0x0274) | u16le | likely |
| cartridge SRAM | slot+0x076 | 0x2 | last choice | Last menu choice + 1 (zero in every save) (game memory 0x0276) | u16le | guessed |
| cartridge SRAM | slot+0x078 | 0x1 | day copy | Copy of the day field (slot+0x01E), set by the story script (game memory 0x0278) | u8 | likely |
| cartridge SRAM | slot+0x079 | 0x1 | month copy | Copy of the month field (slot+0x020), set by the story script (game memory 0x0279) | u8 | likely |
| cartridge SRAM | slot+0x07A | 0x2 | unknown | Story variable 61; zero in every save (game memory 0x027A) | u16le | guessed |
| cartridge SRAM | slot+0x07C | 0x2 | choice 1to4 | Value 1-4 set by a four-way story choice (3 in every save) (game memory 0x027C) | u16le | guessed |
| cartridge SRAM | slot+0x07E | 0x2 | unknown points | Rising story value (20 to 66 over the saves), meaning unknown (game memory 0x027E) | u16le | guessed |
| cartridge SRAM | slot+0x080 | 0x2 | unknown | Story variable 64 (20 in every save) (game memory 0x0280) | u16le | guessed |
| cartridge SRAM | slot+0x082 | 0x2 | unknown | Story variable 65 (15 in every save) (game memory 0x0282) | u16le | guessed |
| cartridge SRAM | slot+0x084 | 0x2 | unknown | Story variable 66 (1 in weeks 0-3, 2 after) (game memory 0x0284) | u16le | guessed |
| cartridge SRAM | slot+0x086 | 0x2 | unknown | Story variable 67 (1 in every save) (game memory 0x0286) | u16le | guessed |
| cartridge SRAM | slot+0x088 | 0x2 | unknown | Story variable 68 (1 in every save) (game memory 0x0288) | u16le | guessed |
| cartridge SRAM | slot+0x08A | 0x2 | unknown | Story variable 69, varies 1-4 (game memory 0x028A) | u16le | guessed |
| cartridge SRAM | slot+0x08C | 0x4 | unknown | Story variables 70-71; zero in every save (game memory 0x028C) | u16le x2 | guessed |
| cartridge SRAM | slot+0x090 | 0x2 | hp max | Maximum HP (limit 990) (game memory 0x0290) | u16le | confirmed |
| cartridge SRAM | slot+0x092 | 0x2 | hp | Current HP (0 to maximum); at 0 the next day becomes rest (game memory 0x0292) | u16le | confirmed |
| cartridge SRAM | slot+0x094 | 0x4 | unknown | Story variables 74-75; zero in every save (0x096 cleared at new game) (game memory 0x0294) | u16le x2 | guessed |
| cartridge SRAM | slot+0x098 | 0x2 | unknown activity | Holds an activity code (1 or 0x0E), equal to Saturday's schedule entry in every save (game memory 0x0298) | u16le | guessed |
| cartridge SRAM | slot+0x09A | 0x2 | weekday | Day of the week being played, 0 = Sunday to 7 = week finished (game memory 0x029A) | u16le | likely |
| cartridge SRAM | slot+0x09C | 0x2 | week | Week counter from the start (0 = first week); also copied to the slot header byte (game memory 0x029C) | u16le | confirmed |
| cartridge SRAM | slot+0x09E | 0x2 | mission level | Index that picks mission tables (zero in every save) (game memory 0x029E) | u16le | likely |
| cartridge SRAM | slot+0x0A0 | 0x2 | unknown | Story variable 80; zero in every save (game memory 0x02A0) | u16le | guessed |
| cartridge SRAM | slot+0x0A2 | 0x2 | mission score | Mission score accumulator: cleared when no mission is offered, then points added per mission (game memory 0x02A2) | u16le | likely |
| cartridge SRAM | slot+0x0A4 | 0x2 | mission count | Missions offered (non-empty entries of mission list A at setup) (game memory 0x02A4) | u16le | likely |
| cartridge SRAM | slot+0x0A6 | 0x2 | mission count x25 | 25 x mission count (game memory 0x02A6) | u16le | confirmed |
| cartridge SRAM | slot+0x0A8 | 0x2 | mission left | Mission entries still left (starts at the count, counts down) (game memory 0x02A8) | u16le | likely |
| cartridge SRAM | slot+0x0AA | 0x2 | unknown | Story variable 85; zero in every save (game memory 0x02AA) | u16le | guessed |
| cartridge SRAM | slot+0x0AC | 0x2 | unknown | Story variable 86, changes from save to save (19 to 61) (game memory 0x02AC) | u16le | guessed |
| cartridge SRAM | slot+0x0AE | 0x2 | new week flag | Set to 1 when a new week starts (game memory 0x02AE) | u16le | likely |
| cartridge SRAM | slot+0x0B0 | 0x2 | week start day | First day of the current week, counted from 0 (the schedule screen shows this + 1 to + 7) (game memory 0x02B0) | u16le | confirmed |
| cartridge SRAM | slot+0x0B2 | 0x2 | week start month | Month of the first day of the current week, counted from 0 (game memory 0x02B2) | u16le | confirmed |
| cartridge SRAM | slot+0x0B4 | 0x2 | unknown | Story variable 90 (12 in every save) (game memory 0x02B4) | u16le | guessed |
| cartridge SRAM | slot+0x0B6 | 0x142 | unknown | Story variables 91-251; zero in every save (game memory 0x02B6) | u16le x161 | guessed |
| cartridge SRAM | slot+0x1F8 | 0x2 | unknown | Story variable 252 (0 in weeks 0-3, 0x9100 after) (game memory 0x03F8) | u16le | guessed |
| cartridge SRAM | slot+0x1FA | 0x2 | unknown | Story variable 253 (0x7A once, 0x7E in five weeks, 0x9100 once, 0x62 once), meaning unknown (game memory 0x03FA) | u16le | guessed |
| cartridge SRAM | slot+0x1FC | 0x2 | unknown | Story variable 254 (0x5209, once 0x5202) (game memory 0x03FC) | u16le | guessed |
| cartridge SRAM | slot+0x1FE | 0x2 | unknown | Story variable 255 (0x015E in every save) (game memory 0x03FE) | u16le | guessed |
| cartridge SRAM | slot+0x200 | 0x200 | unused | Second half of the slot, never written | - | confirmed |
| cartridge SRAM | 0x0400 | 0x400 | slot2 | Save slot 2, same layout as slot 1 | block | likely |
| cartridge SRAM | 0x0800 | 0x400 | slot3 | Save slot 3, same layout as slot 1 | block | likely |
| cartridge SRAM | 0x0C00 | 0x400 | slot4 | Save slot 4, same layout as slot 1 | block | likely |
| cartridge SRAM | 0x1000 | 0x400 | slot5 | Save slot 5, same layout as slot 1 | block | likely |
| cartridge SRAM | 0x1400 | 0x8 | signature | Format mark 17 0B 0D 1D 19 1D 03 01. Checked at power-on; if it does not match, all of 0x0000-0x17FF is cleared, the mark is written and all 5 slots are marked empty | bytes | confirmed |
| cartridge SRAM | 0x1408 | 0x8 | unknown | Never written (zero) | - | confirmed |
| cartridge SRAM | 0x1410 | 0x1 | slot1 header | Slot 1 in-use byte: 0x63 = empty, otherwise the week number of the save (0 = first week). The load/save list shows the week's date range from a ROM table indexed by this byte (week 7 = August 16 to August 22) | u8 | confirmed |
| cartridge SRAM | 0x1411 | 0xf | unknown | Rest of the slot 1 header row, never written | - | confirmed |
| cartridge SRAM | 0x1420 | 0x1 | slot2 header | Slot 2 in-use byte (as slot 1 header) | u8 | likely |
| cartridge SRAM | 0x1430 | 0x1 | slot3 header | Slot 3 in-use byte | u8 | likely |
| cartridge SRAM | 0x1440 | 0x1 | slot4 header | Slot 4 in-use byte | u8 | likely |
| cartridge SRAM | 0x1450 | 0x1 | slot5 header | Slot 5 in-use byte | u8 | likely |
| cartridge SRAM | 0x1460 | 0x3a0 | unknown | Unused (cleared by the format routine) | - | likely |
| cartridge SRAM | 0x1800 | 0x6800 | battle work | Not part of the save: scratch area the game uses during battles (filled from ROM), not read back at power-on | - | likely |
| built-in EEPROM | 0x00 | 0x80 | unused | Console owner data only; the game never reads or writes it | - | confirmed |

## Saved fields (46)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0200-03ff | 512 | story_vars | code 4000:14cc/1493; week-7 save equals RAM right after saving | script ops 4000:1ed0.. (var n = 0200+2n), 4000:1493 (load) |
| 0x0208 | 2 | v_fighter | schedule screen; code 4000:16bc | story script |
| 0x020a | 2 | v_gerwalk | schedule screen; code 4000:16db | story script |
| 0x020c | 2 | v_battroid | schedule screen; code 4000:16fa | story script |
| 0x0210 | 14 | v_schedule | schedule screen + RAM match; code 4000:3ca3 | schedule screen, 4000:21bb, 4000:3c94 |
| 0x021e | 2 | v_day | code 4000:2186; diff steps +7/week | 4000:2186 (from month-length table ROM A000:0070) |
| 0x0220 | 2 | v_month | code 4000:219c/23ac | 4000:219c, 4000:23ac (ROM A000:week*4 byte 1) |
| 0x0222 | 6 | v_mission_rank_x3 | code 4000:27f2; zero in all saves | 4000:27f2 (from 029e) |
| 0x0228 | 8 | v_mission_a | code 4000:21ce | 4000:2208 (ROM D000:0740 table, random 4000:03c0) |
| 0x0230 | 6 | v_unk_0230 | identical in all 8 weekly saves | story script |
| 0x0236 | 8 | v_mission_b | code 4000:2227 | 4000:2227 |
| 0x0250 | 2 | v_script_flag | code 4000:1a85, 1b6f, 1c51 | story engine |
| 0x0252 | 2 | v_popularity | schedule screen; code 4000:169d | story script; clamp 4000:16a8/16b6 |
| 0x0254 | 2 | v_wait_counter | code 4000:1a7c etc. | 4000:1a7c,1b0f,1c00,1d50,2409 |
| 0x0270 | 2 | v_mission_state | code 4000:2e3c writes, 4000:24da reads; 1 then 0 in saves | 4000:2e3c (from 052e/054e/02a8) |
| 0x0274 | 2 | v_week_of_month | code 4000:23a0 | 4000:1464, 4000:2377, 4000:23a0 (ROM A000:week*4 byte 0) |
| 0x0276 | 2 | v_last_choice | code 4000:41d1/41ee | story engine |
| 0x0278 | 1 | v_day_copy | code: script-set; equals 021e in all 8 saves | story script (untraced) |
| 0x0279 | 1 | v_month_copy | code: script-set; equals 0220 in all 8 saves | story script (untraced) |
| 0x027c | 2 | v_choice_1to4 | code 4000:25e0-2604 | story engine |
| 0x027e | 2 | v_unk_027e | diffs over 8 weekly saves | story script (untraced) |
| 0x0280 | 2 | v_unk_0280 | identical in all 8 weekly saves | story script (untraced) |
| 0x0282 | 2 | v_unk_0282 | identical in all 8 weekly saves | story script (untraced) |
| 0x0284 | 2 | v_unk_0284 | diffs over 8 weekly saves | story script (untraced) |
| 0x0286 | 2 | v_unk_0286 | identical in all 8 weekly saves | story script (untraced) |
| 0x0288 | 2 | v_unk_0288 | identical in all 8 weekly saves | story script (untraced) |
| 0x028a | 2 | v_unk_028a | diffs over 8 weekly saves | story script (untraced) |
| 0x0290 | 2 | v_hp_max | schedule screen; code 4000:166b | story script; clamp 4000:1678/1688 |
| 0x0292 | 2 | v_hp | schedule screen; code 4000:165a | story script; clamp 4000:1665/1699 |
| 0x0298 | 2 | v_unk_activity | diffs over 8 weekly saves | story script (untraced) |
| 0x029a | 2 | v_weekday | code 4000:21a0/23b8 | 4000:23b8, story script (route: e2 4d = var 0x4d++) |
| 0x029c | 2 | v_week | code 4000:2387, 4000:8a25; diff 0..7 | 4000:2387 |
| 0x029e | 2 | v_mission_level | code 4000:21f2/27ea/4da3 | story script |
| 0x02a2 | 2 | v_mission_score | code 4000:2e56 (=0), 2e72-2e79 (+=056a) | 4000:2e3c (from 056a) |
| 0x02a4 | 2 | v_mission_count | code 4000:2238 | 4000:2238 |
| 0x02a6 | 2 | v_mission_count_x25 | code 4000:2248 | 4000:2248 |
| 0x02a8 | 2 | v_mission_left | code 4000:223c/2e7c | 4000:223c, 4000:27bd, 4000:2e7c |
| 0x02ac | 2 | v_unk_02ac | diffs over 8 weekly saves | story script (untraced) |
| 0x02ae | 2 | v_new_week_flag | code 4000:2371 | 4000:2371 |
| 0x02b0 | 2 | v_week_start_day | code 4000:237b/3a72 | 4000:2384 |
| 0x02b2 | 2 | v_week_start_month | code 4000:23a9 | 4000:23a9 (ROM A000:week*4 byte 1) |
| 0x02b4 | 2 | v_unk_02b4 | identical in all 8 weekly saves | story script (untraced) |
| 0x03f8 | 2 | v_unk_03f8 | diffs over 8 weekly saves | story script (untraced) |
| 0x03fa | 2 | v_unk_03fa | diffs over 8 weekly saves | story script (untraced) |
| 0x03fc | 2 | v_unk_03fc | diffs over 8 weekly saves | story script (untraced) |
| 0x03fe | 2 | v_unk_03fe | identical in all 8 weekly saves | story script (untraced) |

## Game code that changes saved values (24)

| Address | Name | Updates |
|---|---|---|
| 4000:0000 | reset | engine boot |
| 4000:03c0 | random_mod | returns frame counter % modulus |
| 4000:1337 | sram_check_signature | - |
| 4000:1370 | sram_format | SRAM 0000-17ff cleared,  1400-1407 signature,  1410/1420/1430/1440/1450 = 0x63 |
| 4000:136c | sram_erase_all | as 4000:1370 |
| 4000:1510 | boot_init | RAM 0200-05ff = 0,  defaults,  sig check |
| 4000:13bc | new_game_init | 0274=1,  0210-021c=0,  engine state 04xx/05xx |
| 4000:14cc | save_copy_slot | SRAM slot*0x400 + 0x000-0x1ff |
| 4000:1493 | load_copy_slot | RAM 0200-03ff |
| 4000:8a10 | save_commit | calls 4000:14cc then SRAM 1410+slot*0x10 = low byte of 029c |
| 4000:88b6 | save_screen | 043c (slot),  state 0404 |
| 4000:7aff | title_menu_continue_gate | 0416,  0418 |
| 4000:8361 | continue_slot_pick | 043c (slot) |
| 4000:8aef | slot_list_draw | screen (5 slot rows) |
| 4000:8d1f | slot_list_label | screen |
| 4000:164c | clamp_stats | 0292&lt;=0290&lt;=990,  0252&lt;=9999,  0208/020a/020c&lt;=99 |
| 4000:2186 | script_op_next_day | 021e,  0220,  schedule entry -> 0e when HP=0 |
| 4000:2371 | script_op_next_week | 02ae=1,  0274,  02b0 (+7),  029c (+1),  02b2,  0220,  0428,  029a=0 |
| 4000:21ce | script_op_mission_setup | 0228-022e,  0236-023c,  02a4,  02a8,  02a6 |
| 4000:26a6 | script_op_save_trigger | runs 8870 setup then save screen 88b6 |
| 4000:27e7 | mission_rank_store | 0222/0224/0226 = 3 x mission level |
| 4000:2e3c | mission_resolve | 0270 (1/0/3),  02a2 (=0 or +=056a),  02a8 (dec) |
| 4000:3a98 | schedule_screen_draw | screen |
| 4000:3b45 | wrap_day | wrapped day value |
