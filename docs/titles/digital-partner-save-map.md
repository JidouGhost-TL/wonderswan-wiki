---
id: digital-partner-save-map
title: "Digital Partner — Save map"
sidebar_label: "Save map"
slug: /titles/digital-partner-save-map
---

# Digital Partner: save map

Part of [Digital Partner](/titles/digital-partner#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digital-partner/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digital-partner/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digital-partner/digital-partner.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (58 fields, 10 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 16 | unused 0000 | Unused; zero (cleared when a new game starts) | - | guessed |
| cartridge SRAM | 0x0010 | 16830 | character lists | Eleven queues, one per character (record order as at 0x6019), each 170 entries of 9 bytes. Entry byte 0 is the type (0xFF = empty), byte 8 counts down on every shift (0xFF = stays), bytes 1-7 are unknown. Written straight to the cart memory, not covered by the check sum. All empty in the verified save | table (11 x 170 x 9 bytes) | likely |
| cartridge SRAM | 0x41CE | 7730 | unused 41ce | Unused; zero | - | guessed |
| cartridge SRAM | 0x6000 | 16 | magic | Save marker: the text -DIGITALPARTNER- (also stored in the game program). If it is missing the game treats the cart as having no save | ascii | confirmed |
| cartridge SRAM | 0x6010 | 1 | player gender | Player choice made at the start: 0 or 1. The default comes from the console owner profile (1 when the owner is registered as female) and left/right flips it before confirming | u8 | likely |
| cartridge SRAM | 0x6011 | 8 | player name | Name entered at the start, padded with 0xFF (character set not decoded) | game character codes, FF padded | likely |
| cartridge SRAM | 0x6019 | 1 | char[0] flags | Status bits of the character: bit0 = belongs to the waiting group (set for records 7-11 from a fixed table, kept across days), bit1 = joined the player, bit2 = while set the game skips autosaving; 0xFF = no character (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | bitflags | likely |
| cartridge SRAM | 0x601a | 1 | char[0] character id | Which character this record is (fixed per record: 00, 04, 08, 0C, 10, 14, 18, 1D, 20, 23, 26) (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x601b | 1 | char[0] daily value a | Daily value: set to 5 each morning, cleared to 0 when the character joins, drifts back toward 5 while waiting (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x601c | 1 | char[0] level points | Points toward a bonus of +1 to +9 (thresholds every 25 past 25); reset each morning; shown on the status screen (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x601d | 1 | char[0] list count | Number of used entries (0-170) in this character queue at 0x0010; shown on the status screen (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x601e | 1 | char[0] album bits | Bit flags; bits 0-2 of records 1-7 unlock entries in the album flags at 0x7810 via a fixed table (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | bitflags | likely |
| cartridge SRAM | 0x601f | 1 | char[0] daily value b | Reset to 0 each morning; no other use found (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | guessed |
| cartridge SRAM | 0x6020 | 1 | char[0] stat a | Value shown on the status screen; reset each morning (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x6021 | 1 | char[0] stat b | Value shown on the status screen; reset each morning (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x6022 | 1 | char[0] order | Order/slot number 0-10 from a fixed table; renumbered when a character joins; 0xFF = none (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x6023 | 1 | char[0] init 10 | Set to 10 at new game and kept across days; meaning not found (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | guessed |
| cartridge SRAM | 0x6024 | 1 | char[0] daily value c | Reset to 0 each morning; no other use found (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | guessed |
| cartridge SRAM | 0x6025 | 1 | char[0] wait seconds | Seconds counter (0-59, wraps) advanced for waiting-group characters that have not joined (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | confirmed |
| cartridge SRAM | 0x6026 | 1 | char[0] wait cycle | Cycle counter 10 down to 0, one step per wait_seconds wrap, then back to 10 (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x6027 | 1 | char[0] with seconds a | Seconds counter (0-59) advanced while the character is with the player; each wrap drops the countdown below by 1 (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x6028 | 1 | char[0] with countdown | Counts down by 1 per with_seconds_a wrap while the character is with the player (stops at 0) (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x6029 | 1 | char[0] with seconds b | Seconds counter (0-59) advanced while the character is with the player; each wrap adds a minute below (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u8 | likely |
| cartridge SRAM | 0x602a | 2 | char[0] with minutes | Minutes this character has spent with the player (stops at 65535); reset each morning (record 1 of 11; records are 19 bytes at 0x6019 + 19*n) | u16le | likely |
| cartridge SRAM | 0x602c | 19 | char[1] | Character record 2 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x603f | 19 | char[2] | Character record 3 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x6052 | 19 | char[3] | Character record 4 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x6065 | 19 | char[4] | Character record 5 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x6078 | 19 | char[5] | Character record 6 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x608b | 19 | char[6] | Character record 7 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x609e | 19 | char[7] | Character record 8 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x60b1 | 19 | char[8] | Character record 9 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x60c4 | 19 | char[9] | Character record 10 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x60d7 | 19 | char[10] | Character record 11 of 11, same 19-byte layout as record 1 at 0x6019 | struct (19 bytes) | likely |
| cartridge SRAM | 0x60EA | 1 | clock flags | Day clock flags: bit0 = clock running, bit7 = the day has ended (on the next continue a new day starts at 8:00) | bitflags | confirmed |
| cartridge SRAM | 0x60EB | 1 | clock frames | Frames left in the current second (75 down to 0) | u8 | confirmed |
| cartridge SRAM | 0x60EC | 1 | clock seconds | Seconds left in the current minute (59 down to 0) | u8 | confirmed |
| cartridge SRAM | 0x60ED | 2 | clock minutes left | Minutes left in the day, starts at 480 and counts down; shown as the clock (479 = 07:59 in the verified save) | u16le | confirmed |
| cartridge SRAM | 0x60EF | 2 | clock minutes played | Minutes played in the current day | u16le | confirmed |
| cartridge SRAM | 0x60F1 | 2 | event flags | One bit per event, set the first time it happens | bitflags u16le | likely |
| cartridge SRAM | 0x60F3 | 1 | counter a | Progress counter: counts up, and at 20 moves character record 5 into the waiting group | u8 | likely |
| cartridge SRAM | 0x60F4 | 1 | counter b | Progress counter raised by an event scene; past 9, character record 6 moves into the waiting group | u8 | likely |
| cartridge SRAM | 0x60F5 | 1 | option | A player setting: low 7 bits = 0-4 (default 2) changed with left/right, bit7 = an on/off switch; used as (value+1)*2 downstream | u8 + bit7 | likely |
| cartridge SRAM | 0x60F6 | 2 | partners with player | Record numbers (0-10) of the two characters currently with the player; 0xFF = empty slot | 2 x u8 | likely |
| cartridge SRAM | 0x60F8 | 22 | items | Up to 11 items: pairs of (item number, count 1-99), kept sorted by item number with empties last; FF FF = empty | 11 x (u8,u8) | likely |
| cartridge SRAM | 0x610E | 2 | unknown 610e | Filled with FF together with the items at new game; no use found | - | guessed |
| cartridge SRAM | 0x6110 | 70 | name history | History of up to 10 recently entered names (7 bytes each, 0xFF ends a name), most recent first; offered as presets on the name screen; empty in the verified save | 10 x 7 bytes, game character codes | likely |
| cartridge SRAM | 0x6156 | 2 | checksum | Check value: 16-bit sum of all bytes from 0x6000 to 0x6155 | u16le | confirmed |
| cartridge SRAM | 0x6158 | 680 | unused 6158 | Zero; not part of the save | - | guessed |
| cartridge SRAM | 0x6400 | 268 | work sprites | Working memory the game uses for screen object tables while playing; not save data (changes on almost every step) | - | likely |
| cartridge SRAM | 0x650C | 55 | work random | Random number generator state (55 shuffled bytes), reseeded at new game; not save data | - | confirmed |
| cartridge SRAM | 0x6543 | 1 | work random extra | Extra generator byte (frame-counter seed), regenerated with the state above; not save data | - | likely |
| cartridge SRAM | 0x6544 | 2 | work random pos | Generator position 1-55; not save data | u16le | likely |
| cartridge SRAM | 0x6546 | 4794 | work other | Further working memory (0x6546 on, 0x7000-0x770F used while playing); not save data | - | guessed |
| cartridge SRAM | 0x7800 | 16 | magic2 | Second marker -DIGITALPARTNER-; written at power-on when missing, and not erased by starting a new game | ascii | confirmed |
| cartridge SRAM | 0x7810 | 72 | album flags | 72 one-byte unlock flags (1 = unlocked) that survive starting a new game; all 0 in the verified save | 72 x u8 | likely |
| cartridge SRAM | 0x7858 | 2 | unknown 7858 | Set to 0 together with the second marker; no other use found | u16le | guessed |
| cartridge SRAM | 0x785A | 1958 | unused 785a | Unused; zero | - | guessed |

## Saved fields (26)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0100-0245 | 326 | save_image | code 4000:0331-0346 (save), 4000:036D-037C (load) | 4000:0367 |
| 0x0100 | 1 | sv_gender | code 4000:203F/2046 (from owner profile), 4000:230A (toggle) | 4000:2027,4000:230A |
| 0x0101-0108 | 8 | sv_name | code 4000:2228 | 4000:221C |
| 0x0109-01D9 | 209 | sv_chars | code 4000:0D20 init, 4000:0D75 new day | 4000:0D20,4000:0D75,4000:0F7F,4000:0FF9,4000:1055,4000:106A,4000:107C,F000:7271,F000:7289 |
| 0x01DA | 1 | sv_clock_flags | code 4000:00DF,4000:1A87 site,4000:1AE7 site,4000:26CF site | 4000:0380,4000:185E,4000:25B0 (site 26CF),4000:1F54,4000:1A87 site,4000:1E65 site,4000:353B site,4000:3735 site,4000:3FD4 site |
| 0x01DB | 1 | sv_clock_frames | code 4000:00DF; diffs | 4000:00DF |
| 0x01DC | 1 | sv_clock_seconds | code 4000:00DF; diffs | 4000:00DF |
| 0x01DD-01DE | 2 | sv_minutes_left | code 4000:00DF; diffs 480->479; clock screenshots | 4000:00DF,4000:0380,4000:185E,4000:9733 site |
| 0x01DF-01E0 | 2 | sv_minutes_played | code 4000:00DF; diffs 0->1 | 4000:00DF,4000:185E |
| 0x01E1-01E2 | 2 | sv_event_flags | code 4000:0F97 | 4000:0F97 |
| 0x01E3 | 1 | sv_counter_a | code F000:7271; 0 in all saves | F000:7271 |
| 0x01E4 | 1 | sv_counter_b | code 4000:6CC4 site (inc), F000:7289 (compare); 0 in all saves | 4000:6CC4 site |
| 0x01E5 | 1 | sv_option | code 4000:1F54 | 4000:0380,4000:1F54 |
| 0x01E6-01E7 | 2 | sv_partners | code 4000:5226 site, 4000:107C | 4000:0380,4000:185E,4000:5232 site,4000:9927 site |
| 0x01E8-01FD | 22 | sv_items | code 4000:11DB,4000:1215 site,4000:122E | 4000:0380,4000:11DB,4000:1215 site,4000:122E,4000:9E3D site |
| 0x01FE-01FF | 2 | sv_unknown_610e | code 4000:0380 fills 01E8-01FF as one block | 4000:0380 |
| 0x0200-0245 | 70 | sv_name_history | code 4000:9377 (prepend+dedup), 4000:8D8C (preset pick); all FF in all saves | 4000:0380,4000:9377 |
| 0x05E5 | 1 | option_level | code 4000:12CE site | 4000:12CE site |
| 0x05F1-05F9 | 9 | list_push_buf | code 4000:BFCD | 4000:BFCD |
| 0x07F9-0801 | 9 | list_shift_buf | code 4000:B30D | 4000:B23A |
| SRAM 0010-41CD | 16830 | char_lists | code 4000:A550,4000:B23A/B260/B30D/BE33/BFCD | 4000:A550,4000:B260,4000:B30D |
| SRAM 7810-7857 | 72 | album_flags | code 4000:2E23 site, 4000:3495, 4000:3362 site | 4000:0421,4000:2E23 site,4000:3495 |
| SRAM 6C44-6C8A | 71 | name_history_work | code 4000:9377 | 4000:9377 |
| SRAM window 0x10000-101D9 | 474 | sram_0000 | superseded by char_lists | 2 |
| SRAM window 0x101DA-101E7 | 14 | sram_01da..sram_01e6 | code 4000:03A1-03A5 sets DS=ES=0 | - |
| SRAM window 0x10D81 | 1 | sram_0d81 | code 4000:0294-02BE; boot reads 4000:02C2 | - |

## Game code that changes saved values (50)

| Address | Name | Updates |
|---|---|---|
| 4000:031D | save_write | SRAM 6010-6155,  6156 |
| 4000:0367 | save_load | RAM 0100-0245 |
| 4000:02DF | save_check | carry flag |
| 4000:0380 | new_game_format | SRAM 0000-77FF cleared,  magic 6000,  RAM 01DA-0245 defaults; calls 0D20,  A550,  031D,  0290 |
| 4000:A550 | char_lists_clear | SRAM 0010-41CD = FF |
| 4000:0421 | format_marker2 | SRAM 7800-7859 when marker missing |
| 4000:0290 | rng_seed | SRAM 650C-6544 |
| 4000:0266 | rng_regen | SRAM 650D-6543 |
| 4000:022F | rng_next | draw result + SRAM 6544 pos |
| 4000:0D20 | init_char_records | RAM 0109-01D9 |
| 4000:0D75 | new_day_records | RAM 0109-01D9 daily fields |
| 4000:185E | continue_game | loads save; if day ended resets clock (01DA-01E7) and saves |
| 4000:1661 | title_flow | zeroes RAM 0100-0245,  checks save,  runs title menu |
| 4000:00DF | vblank_clock | RAM 01DB, 01DC, 01DD, 01DF, 04E7, 0D80-0D9B |
| 4000:01EC | main_loop_iter | frame wait,  calls 107C |
| 4000:25B0 | day_end_event | RAM 01DA=80,  save (sites 26C9/26CF/26D4 inside) |
| 4000:0F1D | record_lookup | SI = 0x109+AL*0x13,  carry |
| 4000:0F7F | list_counts_recount | record +4 of all 11 |
| 4000:0F97 | event_flag_test_set | RAM 01E1 |
| 4000:0FAE | level_bonus | bonus +0..+9 |
| 4000:0FF9 | character_join | record +0, +2, +9 |
| 4000:1055 | list_count_inc | record +4 |
| 4000:106A | list_count_dec | record +4 |
| 4000:107C | tick_character_timers | record +0C, +0D, +02, +0E, +0F, +10, +11 |
| 4000:11DB | item_add | RAM 01E8-01FD |
| 4000:1215 | item_use | RAM 01E8-01FD |
| 4000:122E | item_sort | RAM 01E8-01FD |
| 4000:1AF3 | status_screen | screen |
| 4000:1F54 | option_menu_input | RAM 01E5,  01DA bit0 |
| 4000:12CE | option_consume | RAM 05E5 = (opt+1)*2 |
| 4000:2027 | new_game_intro_flow | RAM 0100 default,  calls 0380 at end |
| 4000:221C | name_confirm | RAM 0101-0108 |
| 4000:230A | gender_select_input | RAM 0100 (toggle) |
| 4000:3495 | album_sync_from_records | SRAM 7810-7857 |
| 4000:2E23 | album_flag_set | SRAM 7810-7857 |
| 4000:3362 | album_flag_read | screen |
| 4000:B260 | char_list_write | SRAM 0010 + c*1530 + n*9 (9 bytes) |
| 4000:B23A | char_list_read | RAM staging |
| 4000:B30D | char_list_shift | one SRAM char queue |
| 4000:BE33 | char_list_count | count result |
| 4000:BFCD | char_list_push | RAM 05F1 staging + SRAM queue |
| 4000:9377 | name_history_prepend | RAM 0200-0245 (via SRAM 6C44 work) |
| 4000:8D8C | name_preset_select | RAM 0DCA |
| F000:7271 | counter_a_tick | RAM 01E3,  record 4 flags |
| F000:7289 | counter_b_check | record 5 flags |
| 4000:6CC4 | counter_b_inc | RAM 01E4,  mode=0x0A |
| 4000:5226 | partners_update | RAM 01E6-01E7 |
| 4000:0F98 | FIRSTPASS-0F98-superseded | - |
| 4000:0FF8 | FIRSTPASS-0FF8-superseded | - |
| 4000:B285 | FIRSTPASS-B285-superseded | - |
