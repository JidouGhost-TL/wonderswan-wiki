---
id: digital-monster-d-project-save-map
title: "Digital Monster: D-Project — Save map"
sidebar_label: "Save map"
slug: /titles/digital-monster-d-project-save-map
---

# Digital Monster: D-Project: save map

Part of [Digital Monster: D-Project](/titles/digital-monster-d-project#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digital-monster-d-project/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digital-monster-d-project/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digital-monster-d-project/digital-monster-d-project.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: time of day (field 6), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (48 fields, 31 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| built-in EEPROM | 0000 | 2048 | console settings | Not used by this game: unchanged in every state (console owner data only) | - | confirmed |
| cartridge SRAM | 0000 | 15120 | work memory | Scratch space the game uses while running (map, picture and text buffers). Not part of the save: after loading, the game writes these bytes before it ever reads them; with no valid save the whole chip is wiped to zero | - | confirmed |
| cartridge SRAM | 3b10 | 16 | signature 1 | Text "DEGITAL MONSTER " (spelled this way). Checked at power-on; if it does not match, the game treats the memory as empty and starts fresh | ASCII const | confirmed |
| cartridge SRAM | 3b20 | 1 | clock hour | In-game clock hour (0-23); a new game starts at 9 (in play kept at work address 1fa4) | u8 | confirmed |
| cartridge SRAM | 3b21 | 1 | clock minute | In-game clock minute (0-59) (work 1fa5) | u8 | confirmed |
| cartridge SRAM | 3b22 | 1 | clock ticks | Sub-minute counter; one game minute passes when it reaches 50, 25 or 5 depending on the clock speed setting (work 1fa6) | u8 | confirmed |
| cartridge SRAM | 3b23 | 1 | time of day | Time-of-day phase worked out from the clock hour: hours 05-10 give 0 (morning), 11-15 give 1 (midday), 16-18 give 2 (evening), all other hours give 3 (night). Recomputed only while the area number is 1-4; a change triggers a scene update (work 1fa7) | u8 | confirmed |
| cartridge SRAM | 3b24 | 1 | clock speed | Clock speed setting 0-2 (0 slowest, 2 fastest), cycled by an option; picks 50/25/5 ticks per game minute (work 1fa8) | u8 | confirmed |
| cartridge SRAM | 3b25 | 2 | current area | Number of the area (room/map) the player is in when saving; 5 = the player's bedroom, 6 = the new-game start area. Copied from the live area number at save time and put back on load (work 1fa9 &lt;- 0c7a) | u16le | confirmed |
| cartridge SRAM | 3b27 | 2 | return x | Player x position remembered while in the first areas (area number below 5); a return point (work 1fab) | u16le | likely |
| cartridge SRAM | 3b29 | 2 | return y | Player y position for the return point (work 1fad) | u16le | likely |
| cartridge SRAM | 3b2b | 1 | return facing | Player facing for the return point (work 1faf) | u8 | likely |
| cartridge SRAM | 3b2c | 17 | player name | Player name in Shift-JIS (2 bytes per character), ended by a 00 byte; a new game fills in "PLAYER" in full-width letters (13 bytes from ROM). Room for 8 characters plus the terminator. The natural save holds "あ" (one character) (work 1fb0) | sjis, 00-terminated | likely |
| cartridge SRAM | 3b3d | 2 | player x | Player x position in the area, in pixels (work 1fc1) | u16le | confirmed |
| cartridge SRAM | 3b3f | 2 | player y | Player y position in the area, in pixels (work 1fc3) | u16le | confirmed |
| cartridge SRAM | 3b41 | 1 | player facing | Direction the player faces: 0 = up, 2 = right, 4 = down, 6 = left (new game 4) (work 1fc5) | u8 | confirmed |
| cartridge SRAM | 3b42 | 2 | partner 1 | Which Digimon slot is the first partner following the player: the work address of its record (1fcc = slot 1), 0 = none (work 1fc6) | u16le pointer | confirmed |
| cartridge SRAM | 3b44 | 2 | partner 2 | Second partner slot pointer, 0 = none (work 1fc8) | u16le pointer | confirmed |
| cartridge SRAM | 3b46 | 2 | partner 3 | Third partner slot pointer, 0 = none (work 1fca) | u16le pointer | confirmed |
| cartridge SRAM | 3b48 | 1 | Digimon slot 1: kind | Kind of Digimon in this slot; ff = empty slot. Natural save = 15 hex (the Botamon seen in dialogue) (work 1fcc) | u8 (ff empty) | confirmed |
| cartridge SRAM | 3b49 | 16 | Digimon slot 1: name | Digimon nickname, 8 characters Shift-JIS; natural save "ボタモンあああ２" (matches the name shown in dialogue) | sjis x8 | confirmed |
| cartridge SRAM | 3b59 | 1 | Digimon slot 1: name end | 00 after the name | u8 | likely |
| cartridge SRAM | 3b5a | 41 | Digimon slot 1: stats block | Digimon values (levels, health, attack/defense/speed and similar; the status screen shows HP/POW/DEF/SPD). Exact byte meanings not mapped. In the natural save the bytes at +0x1b-1d and +0x24-26 hold the same triple (0b 08 0a) and +0x22/23 hold 16 16 (possibly current/max health) | mixed | guessed |
| cartridge SRAM | 3b83 | 1 | Digimon slot 1: growing value | Value raised by the amount at +0x3c (capped at 99) when a timer entry for this Digimon runs out | u8 | likely |
| cartridge SRAM | 3b84 | 1 | Digimon slot 1: growth step | Amount added to +0x3b when the timer runs out | u8 | likely |
| cartridge SRAM | 3b85 | 18 | Digimon slot 1: more values | Unmapped Digimon values (natural save: 09 00 14 07 07 07 07 2f 04 04 00 00 00 00 00 02 00 00) | mixed | guessed |
| cartridge SRAM | 3b97 | 2 | Digimon slot 1: object link | Work-memory address of the on-screen object for this Digimon; only meaningful while running (saved as is) | u16le pointer | likely |
| cartridge SRAM | 3b99 | 11 | Digimon slot 1: tail | Unmapped, all 00 in every save seen; the byte at +0x55 is cleared when a Digimon is removed (8000:058a) | - | guessed |
| cartridge SRAM | 3ba4 | 92 | Digimon slot 2 | Same 92-byte layout as slot 1; first byte ff = empty. Empty in all saves seen | record | confirmed |
| cartridge SRAM | 3c00 | 92 | Digimon slot 3 | Same 92-byte layout as slot 1; first byte ff = empty. Empty in all saves seen | record | confirmed |
| cartridge SRAM | 3c5c | 92 | Digimon slot 4 | Same 92-byte layout as slot 1; first byte ff = empty. Empty in all saves seen | record | confirmed |
| cartridge SRAM | 3cb8 | 92 | Digimon slot 5 | Same 92-byte layout as slot 1; first byte ff = empty. Empty in all saves seen | record | confirmed |
| cartridge SRAM | 3d14 | 92 | Digimon slot 6 | Same 92-byte layout as slot 1; first byte ff = empty. Empty in all saves seen | record | confirmed |
| cartridge SRAM | 3d70 | 92 | Digimon slot 7 | Same 92-byte layout as slot 1; first byte ff = empty. Empty in all saves seen | record | confirmed |
| cartridge SRAM | 3dcc | 92 | Digimon slot 8 | Same 92-byte layout as slot 1; first byte ff = empty. Empty in all saves seen | record | confirmed |
| cartridge SRAM | 3e28 | 168 | Digimon timers | 24 entries of 7 bytes: countdown byte (+2), state word (+3), and the work address of a Digimon record (+5); the first two bytes are never referenced by the timer code. When the countdown ends, that Digimon's +0x3b value grows. All 00 in saves seen | 7-byte x 24 | likely |
| cartridge SRAM | 3ed0 | 72 | item list | 36 two-byte entries (item number, count); empty = 00. Food to give to Digimon is kept here (the give menu uses the item number and finds the first kept Digimon) | u8 pair x36 | likely |
| cartridge SRAM | 3f18 | 1 | streak counter | Counter raised by 1 (up to 99) after a result with a success flag, reset to 0 otherwise, then the game saves at once (no save when already at 99); likely a win streak | u8 | likely |
| cartridge SRAM | 3f19 | 2 | grid counter | Task progress: cells still remaining of 450, drawn filled on a 28-wide grid display and counted down one per step | u16le | likely |
| cartridge SRAM | 3f1b | 88 | event flags | 704 one-bit story/event flags (flag n = bit n%8 of byte n/8). Talking through the partner tutorial set flag 0x130 | bitflags | confirmed |
| cartridge SRAM | 3f73 | 9 | unknown tail | Last record bytes before the check value; 00 in all saves seen | - | guessed |
| cartridge SRAM | 3f7c | 4 | check value | 32-bit sum of the 1116 record bytes 3b20-3f7b; 0 means no save | u32le sum | confirmed |
| cartridge SRAM | 3f80 | 10 | signature 2 | Text "SRAM 0628" + 00; checked after the record check passes | ASCII const | confirmed |
| cartridge SRAM | 3f8a | 12406 | work memory | Scratch space, not part of the save (same evidence as 0000) | - | confirmed |
| cartridge SRAM | 7000 | 1116 | backup record | Second copy of the record (same layout as 3b20-3f7b), written together with the main copy. Used only if the main copy fails its check: then it is copied back over the main copy | same as 3b20 | confirmed |
| cartridge SRAM | 745c | 4 | backup check value | 32-bit sum of 7000-745b, same rule as 3f7c | u32le sum | confirmed |
| cartridge SRAM | 7460 | 2960 | work memory | Not part of the save; never seen written | - | likely |
| cartridge SRAM | 7ff0 | 16 | signature 3 | Text "2002BANDAI/STING"; checked at power-on with signature 1 | ASCII const | confirmed |

## Saved fields (7)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x13b20-13f7b | 0x45c | sram_save_main | code 9000:7b5d writes, 2000:0a1e sums, 2000:0a65/9000:901a/2000:9280 copy back; recomputed sum on 42 images | 9000:7b49 |
| SRAM window 0x13f7c-13f7f | 4 | sram_save_sum | code 9000:7b81; recomputed on 42 images | 9000:7b49,2000:0ac0 |
| SRAM window 0x17000-1745b | 0x45c | sram_save_backup | code 9000:7b68; natural saves identical | 9000:7b49 |
| SRAM window 0x1745c-1745f | 4 | sram_backup_sum | code 9000:7b8a | 9000:7b49 |
| SRAM window 0x13b10-13b1f | 16 | sram_sig_name | code 2000:09d7/0ad9, ROM 2000:0b3d | 2000:0ad9 |
| SRAM window 0x13f80-13f89 | 10 | sram_sig_ver | code 2000:0a38/0afe, ROM 2000:0b5d | 2000:0afe |
| SRAM window 0x17ff0-17fff | 16 | sram_sig_maker | code 2000:09f0/0aed, ROM 2000:0b4d | 2000:0aed |

## Game code that changes saved values (27)

| Address | Name | Updates |
|---|---|---|
| 9000:7b38 | save_menu_save | save_image.saved_area,  sram_save_main,  sram_save_backup |
| 9000:7b49 | save_write_both | sram_save_main,  sram_save_backup,  sram_save_sum,  sram_backup_sum |
| 2000:09d2 | boot_check_load | save_image (from main or restored backup),  cur_area; on failure wipes sram 0000-7fff,  writes signatures,  marks 8 slots empty |
| 2000:901a | title_dispatcher | save_image,  state vector 1f44,  cur_area |
| 2000:9280 | load_continue | save_image,  cur_area,  state vector |
| 2000:9b4d | new_game_init | save_image (cleared),  clock 9:00,  cur_area 6,  player x 120 y 224 facing 4,  name "PLAYER",  grid_counter 450 |
| 2000:027a | clock_tick | clock_ticks,  clock_minute,  clock_hour |
| 2000:031b | timer_tick | object flag bit,  timer countdowns/state,  digimon +0x3b |
| 2000:0368 | phase_changed | scene on phase change |
| 7000:02e7 | area_scene_and_phase | day_phase 1fa7,  scene params |
| 7000:0059 | save_return_point | return_point |
| 4000:7085 | digimon_swap_and_save | digimon slot [1f9f] &lt;-> record at 2400,  then save |
| 6000:5a8e | wake_in_bedroom_and_save | clock 9:00,  saved_area 5,  player pos 200, 192 facing 4,  then save |
| c000:3428 | streak_update_and_save | streak_count 239c |
| 5000:1231 | set_event_flag | event_flags 239f |
| 5000:1224 | clear_event_flags | event_flags 239f (zeroed) |
| 8000:056d | remove_digimon | digimon_slots,  party_ptrs,  timer ptrs |
| 9000:7e06 | fix_timer_pointers | digimon_timers |
| 9000:7d62 | compact_slots | digimon_slots (move + clear + ff) |
| 4000:1598 | shift_partners_up | party_ptrs (drop first partner) |
| 4000:15cf | spawn_player_objects | object_table 1b20 |
| 4000:0ea4 | cycle_clock_speed | clock_speed 1fa8 |
| 2000:3a79 | area_entry_setup | item_list,  player_pos,  area objects |
| 9000:08f6 | use_slot_name_as_text | text pointer 0776 |
| 9000:7efb | give_item_to_first | item use state |
| 7000:13bb | draw_grid_cells | screen buffer |
| 7000:143b | task_step | grid_counter (decrement) |
