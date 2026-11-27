---
id: fishing-freaks-bass-rise-for-wonderswan-save-map
title: "Fishing Freaks: Bass Rise for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/fishing-freaks-bass-rise-for-wonderswan-save-map
---

# Fishing Freaks: Bass Rise for WonderSwan: save map

Part of [Fishing Freaks: Bass Rise for WonderSwan](/titles/fishing-freaks-bass-rise-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/fishing-freaks-bass-rise-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/fishing-freaks-bass-rise-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/fishing-freaks-bass-rise-for-wonderswan/fishing-freaks-bass-rise-for-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (57 fields, 29 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| SRAM | 0000 | 0x4e5c | work memory | Game working memory kept in cartridge RAM (screen, sprite, menu and play state). Not part of the save record. Wiped to zero at power-on when no valid save is found. | - | confirmed |
| SRAM | 4e5c | 0x8 | magic | Save signature text BASSSAVE. Checked at power-on. | ascii | confirmed |
| SRAM | 4e64 | 0x1 | copy A status | 1 = valid save. 0 = erased. 2 = written only if leftover register garbage is nonzero (never seen in normal play); a copy with 2 fails its own check value and is never loaded. | u8 | confirmed |
| SRAM | 4e65 | 0xa | player name | Name typed at New Game, up to 5 full-width characters, 2 bytes each. Unused positions hold the blank mark (81 51). | sjis | confirmed |
| SRAM | 4e6f | 0x1 | name tail | Always 0x00; the end mark 0x0E is written right after the last character inside the 10 bytes above. | u8 | confirmed |
| SRAM | 4e70 | 0x1 | box setting | Set to 3 at New Game; no other code touches it. | u8 | guessed |
| SRAM | 4e71 | 0x30 | tackle box lures | One byte per tackle box slot: which lure is in it (0-15); FF = empty slot. | u8[48] | confirmed |
| SRAM | 4ea1 | 0x30 | tackle box colors | Parallel per-slot byte for the same 48 slots: lure color (0-7); FF = empty. | u8[48] | confirmed |
| SRAM | 4ed1 | 0x10 | owned lure colors | One bitmask byte per lure: bit i = color i owned. The color picker only accepts owned colors; winning a contest unlocks one more. | u8[16] | confirmed |
| SRAM | 4ee1 | 0x4 | rod flags | Four tackle-availability flags, all 1. | u8[4] | likely |
| SRAM | 4ee5 | 0x1 | unknown flag | Zero in both natural saves; bit 0 selects between two graphics tables on a drawing routine. | u8 | guessed |
| SRAM | 4ee6 | 0x1 | equipped rod | Selected rod/tackle index (0 = POWER LIGHT on the tackle screen). | u8 | confirmed |
| SRAM | 4ee7 | 0x1 | equipped lure | Lure id the rod is rigged with. | u8 | confirmed |
| SRAM | 4ee8 | 0x1 | equipped color | Color id the rod is rigged with. | u8 | confirmed |
| SRAM | 4ee9 | 0x1 | lure rig | Extra rig/option for lures that need one (0-4); 0 = none. | u8 | likely |
| SRAM | 4eea | 0x1 | box cursor mode | Lure-box screen entry mode (left over from the last box screen). | u8 | confirmed |
| SRAM | 4eeb | 0x1 | box cursor slot | Last selected tackle box slot. | u8 | confirmed |
| SRAM | 4eec | 0x1 | box counter | Add/remove counter: 1 at New Game, +1 per added lure (even when overwriting a filled slot), -1 per removal; can drift from the true filled count. | u8 | confirmed |
| SRAM | 4eed | 0x4 | unknown | Zero in both natural saves; no code references it. | - | likely |
| SRAM | 4ef1 | 0x1 | mode flags | Game mode bits: 0x80 tournament, 0x40 lecture, 0x20 contest, low 2 bits contest division. Picks which catch-record size value ranks the lists. | bitflags | confirmed |
| SRAM | 4ef2 | 0x1 | contest day | Day index inside a multi-day contest (0-2; tournament uses 3-5). | u8 | confirmed |
| SRAM | 4ef3 | 0x1 | contest wins | Championship bits, one per division, set when a contest is won. | u8 | likely |
| SRAM | 4ef4 | 0x1 | contest in progress | 1 when saved between days of a multi-day contest, 0 after the final results. | u8 | confirmed |
| SRAM | 4ef5 | 0x1 | bonus flag | Always 1: set at New Game and never cleared, which disables a 10%-chance bonus event while fishing. | u8 | likely |
| SRAM | 4ef6 | 0x1 | day value | Contest day number (tournament: a random 0-3); stored into each catch record. | u8 | likely |
| SRAM | 4ef7 | 0x1 | start hour | Outing start hour: 6, 10 or 16. | u8 | confirmed |
| SRAM | 4ef8 | 0x1 | unknown | Only ever written as 0. | u8 | likely |
| SRAM | 4ef9 | 0x1 | weather | Weather for the outing: 0-2 (1 = cloudy, shown as the map icon in both natural saves). | u8 | likely |
| SRAM | 4efa | 0x1 | map point | Selected fishing point on the lake map. | u8 | likely |
| SRAM | 4efb | 0x1 | map index | Lake index 0-4 (0 = wild pond; free and lecture outings always use 0). | u8 | likely |
| SRAM | 4efc | 0x1 | time slot | Time of day 0/1/2 (morning/midday/evening), matching start hour 6/10/16. | u8 | confirmed |
| SRAM | 4efd | 0x2 | best-5 total | 16-bit sum of the first size value over the 5 best catches. | u16le | confirmed |
| SRAM | 4eff | 0x2 | contest total | 16-bit running contest total across days. | u16le | likely |
| SRAM | 4f01 | 0x1 | catch count | Catches this outing (incremented when a catch qualifies for a record list). | u8 | confirmed |
| SRAM | 4f02 | 0x2 | tournament total | 16-bit tournament running total. | u16le | likely |
| SRAM | 4f04 | 0x1 | unknown | Always 0x0E (the same value the game uses as a text end mark). | u8 | guessed |
| SRAM | 4f05 | 0x1 | unknown | Zero in both natural saves. | u8 | guessed |
| SRAM | 4f06 | 0x9 | unknown | Zero in both natural saves; no code references it. | - | likely |
| SRAM | 4f0f | 0x2 | score baseline | 16-bit tournament baseline, constant 700, shown on the tournament results screen. | u16le | confirmed |
| SRAM | 4f11 | 0x2 | tournament cumulative | 16-bit cumulative tournament total. | u16le | likely |
| SRAM | 4f13 | 0x1 | unknown | Zero in both natural saves; no code references it. | - | likely |
| SRAM | 4f14 | 0x14 | standings buffer | 10 words copied to the results screen; exact entries unknown. | u16le[10] | guessed |
| SRAM | 4f28 | 0x28 | results table | 20 words copied to the results screen; exact entries unknown. | u16le[20] | guessed |
| SRAM | 4f50 | 0x2 | unknown | Zero in both natural saves; no code references it. | - | likely |
| SRAM | 4f52 | 0x2 | tournament phase | 16-bit phase marker (6 during the tournament day, 5 after). | u16le | likely |
| SRAM | 4f54 | 0x1 | won flag | 1 = the contest/tournament was won. | u8 | likely |
| SRAM | 4f55 | 0x1 | unlocked lure | Lure index whose color was just unlocked (0xFF = none). | u8 | likely |
| SRAM | 4f56 | 0x2 | unknown | Zero in both natural saves; no code references it. | - | likely |
| SRAM | 4f58 | 0x4 | animation state | Sprite animation timers left over from the screen shown when saving. No game meaning. | u8[4] | confirmed |
| SRAM | 4f5c | 0xf0 | catch records | 20 records of 12 bytes, sorted best first. Record: +0 fish kind (1-6+, low 4 bits), +1 mode-flags copy, +2/+4 two 16-bit size values (ranking keys), +6 lure id, +7 lure color, +8 map, +9 day, +10 time period (0/1/2), +11 weather. Empty (all zero) in both natural saves. | 12-byte records | likely |
| SRAM | 504c | 0x3c | best catches | 5 records of the same 12-byte form, sorted best first. Empty in both natural saves. | 12-byte records | likely |
| SRAM | 5088 | 0x1 | copy A check value | XOR of the status byte and all 0x223 data bytes of copy A. | xor8 | confirmed |
| SRAM | 5089 | 0x1 | copy B status | Same as copy A status. | u8 | confirmed |
| SRAM | 508a | 0x223 | copy B data | Exact copy of copy A data, same layout shifted by 0x225. | as copy A | confirmed |
| SRAM | 52ad | 0x1 | copy B check value | XOR over copy B, same rule as copy A. | xor8 | confirmed |
| SRAM | 52ae | 0x2d52 | work memory | More working memory; not part of the save record. | - | confirmed |
| built-in EEPROM | 0000 | 0x80 | not used | Console owner data only; the game never writes it. | - | confirmed |

## Saved fields (7)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x14e5c | 8 | save_magic | code 4000:edb5 writes, 4000:ed67 compares vs ROM 4000:edad | 4000:edb5 |
| SRAM window 0x14e64 | 1 | save_status_A | code 4000:edb5/4000:ed50; both natural saves = 1 | 4000:edb5,4000:ed50 |
| SRAM window 0x14e65 | 0x223 | save_copy_A | code 4000:efcf; appears at the save step | 4000:efcf |
| SRAM window 0x15088 | 1 | save_xor_A | code 4000:efcf; recomputed on both natural saves | 4000:efcf |
| SRAM window 0x15089 | 1 | save_status_B | code 4000:edb5; both natural saves = 1 | 4000:edb5,4000:ed50 |
| SRAM window 0x1508a | 0x223 | save_copy_B | code 4000:efcf; identical to A in both natural saves | 4000:efcf |
| SRAM window 0x152ad | 1 | save_xor_B | code 4000:efcf; recomputed on both natural saves | 4000:efcf |

## Game code that changes saved values (72)

| Address | Name | Updates |
|---|---|---|
| 4000:edb5 | save_game | save_magic, save_status_A, save_status_B (+ all data via efcf) |
| 4000:efcf | write_save_copies | save_copy_A, save_copy_B, save_xor_A, save_xor_B |
| 4000:ed67 | save_present | - |
| 4000:eeb8 | check_save_copies | - |
| 4000:ee08 | load_game | RAM via ef43 (always copy B: AX clobbered at ef52) |
| 4000:ef43 | unpack_save_copy | player_name, tackle box, play state, catch_records, best_catches |
| 4000:ed50 | erase_save | save_status_A, save_status_B = 0,  then new-game init |
| 4000:0000 | reset | power_on |
| 4000:0134 | main_flow | everything (drives all screens,  all 4 save sites) |
| 4000:c77e | title_menu | return code to main flow (0 load/menu,  1 name entry,  2 lure manual) |
| 4000:c97d | mode_menu | mode_flags \|= 0x40 for lecture; returns 0-3 |
| 4000:ca2b | free_rule_menu | mode_flags via cb04 (free/contest rule pick) |
| 4000:cb04 | contest_setup | mode_flags &= ~0x40,  \|= 0x20/0x21/0x22 |
| 4000:d458 | new_game_init | play state defaults,  name empty mark |
| 4000:93da | init_tackle_box | whole box block: slots,  owned table,  count=1,  49db=1 |
| 4000:cd86 | name_entry | player_name |
| 4000:cf3a | name_store_char | player_name[kana] |
| 4000:8615 | box_screen | box_cursor_mode, box_cursor_slot |
| 4000:85a0 | box_add_loop | box_slot_lure, box_slot_color, box_count |
| 4000:8c33 | lure_color_picker | return (lure, color) or cancel |
| 4000:9100 | collect_lures | caller buffer (nonzero table indices) |
| 4000:9640 | equip_select | equipped_rod, equipped_lure, equipped_color, equipped_rig |
| 4000:8b80 | re_rig | equipped_lure, equipped_color, equipped_rig |
| 4000:939b | box_remove | box_slot_lure, box_slot_color, box_count |
| 4000:9700 | rod_picker | rod choice (returns AL) |
| 4000:9af0 | rig_picker | rig choice (returns AL) |
| 4000:b240 | outing_briefing | 49dc/49e1/49e2 = 0,  then briefing pages |
| 4000:9f07 | location_confirm | conditions via b2c6 |
| 4000:b2c6 | free_conditions | 49df (weather RNG),  49dd (hour from slot) |
| 4000:d2a0 | contest_day_setup | conditions via d4cd,  briefing via d303 |
| 4000:d4cd | random_conditions | 49e1/49df/49e2/49dd/49dc,  flags low bits (tournament) |
| 4000:d303 | briefing_screen | - |
| 4000:9fd8 | point_picker | 49e0 (selected point) |
| 4000:9ed0 | map_menu | return 0 fish / 1 end outing |
| 4000:9f2e | map_menu_driver | menu code 0-3 |
| 4000:2a90 | fishing_session | return 0 done / 2bf7 result |
| 4000:2bf7 | bite_loop | return 0/1 |
| 4000:2cb6 | fish_sim | return phase 0-4 |
| 4000:af5d | build_catch_record | current_catch (all 12 bytes) |
| 4000:b08e | judge_catch | record lists (via e145),  49e7 |
| f000:e103 | clear_current_catch | current_catch = 0 |
| f000:e145 | sort_records | catch_records or best_catches (insertion sort,  descending) |
| f000:e06f | init_records | catch_records = 0 |
| f000:e0b9 | init_best | best_catches = 0 |
| 4000:b810 | contest_day_results | 49e7 = 0,  results screens |
| 4000:bb4b | contest_final | 4a3a won flag,  color unlock via bdb7 |
| f000:e585 | win_test | 4a3a candidate |
| 4000:d55b | contest_tally | 49d9 win bits,  4a3a |
| 4000:bdb7 | unlock_color | owned_colors bit,  4a3b pick |
| 4000:de55 | tournament_briefing | 49d8 = division+3,  49e2 from hour,  49e7 = 0 |
| 4000:d892 | tournament_entry | 49e7/49e8/4a38 etc. |
| 4000:dabd | tournament_after | 4a38 = 5 |
| 4000:ddf3 | tournament_exit | - |
| f000:e240 | contest_totals_clear | 49e5/49f7/4a0e+ = 0 |
| f000:e648 | contest_totals_add | 49e5 += DX,  49f7 += DX |
| f000:de30 | sum_best5 | 49e3 = sum of size1 over best-5 |
| f000:e272 | results_builder | display buffers 4c9f+ |
| 4000:dbd3 | results_reader | - |
| f000:e738 | record_compare | - |
| 4000:aa6a | catch_browser | return selection |
| f000:db67 | draw_page20 | display buffer |
| f000:dae0 | draw_page5 | display buffer |
| f000:dc09 | sprite_setup | sprite regs |
| 4000:ea4d | catch_certificate | certificate buffer 4e2a+ (10-char code) |
| 4000:a6f0 | weighin_screen | - |
| 4000:df2f | anim_tick | anim_state |
| 4000:df83 | anim_draw | anim_state |
| 4000:46d6 | fishing_bonus_gate | - |
| 4000:9934 | gfx_table_pick | graphics regs |
| 4000:1540 | sound_flag | returns input |
| 4000:0489 | input_poll | 0006/0007 input bytes |
| 4000:0c14 | rng | return random DX:AX |
