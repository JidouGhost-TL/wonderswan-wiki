---
id: makaimura-for-wonderswan-save-map
title: "Makaimura for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/makaimura-for-wonderswan-save-map
---

# Makaimura for WonderSwan: save map

Part of [Makaimura for WonderSwan](/titles/makaimura-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/makaimura-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/makaimura-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/makaimura-for-wonderswan/makaimura-for-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Option level (field 7), 1 to 2, with Swankit v0.1.1. Give it as `--value` `2`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (78 fields, 35 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| SRAM | 0x0000 | 9 | signature | Fixed text "MAKAIMURA"; if it does not match at power-on the game writes it and wipes all progress and records | tile codes (A=0x0B ... Z=0x24) | confirmed |
| SRAM | 0x0009 | 1 | practice active | 1 while a stage is played from the LIBRARY practice mode; the real progress below is then restored on return | u8 flag | confirmed |
| SRAM | 0x000A | 2 | practice backup area | Area number held aside during LIBRARY practice (valid 0..17) | u16le | confirmed |
| SRAM | 0x000C | 1 | practice backup map | Map number held aside during LIBRARY practice (copied back to the current map) | u8 | confirmed |
| SRAM | 0x000D | 1 | practice backup section | Map section held aside during LIBRARY practice (copied back to the current section) | u8 | confirmed |
| SRAM | 0x000E | 1 | current map | Current stage map number (0x0A for the first stage of a new game; higher values for later maps) | u8 | likely |
| SRAM | 0x000F | 1 | current section | Section within the current map (reset to 0 at each map start) | u8 | likely |
| SRAM | 0x0010 | 1 | option level | OPTION LEVEL: 0 EASY, 1 NORMAL (default), 2 HARD | u8 | confirmed |
| SRAM | 0x0011 | 1 | option players | OPTION PLAYER: lives at the start of a game (default 3); the game starts with this minus 1 in reserve | u8 | confirmed |
| SRAM | 0x0012 | 1 | option buttons | OPTION BUTTON CONFIG: 0 = jump A / shot B, 1 = swapped | u8 | confirmed |
| SRAM | 0x0013 | 1 | unknown | Cleared when the save is created; no reader found | u8 | guessed |
| SRAM | 0x0014 | 2 | checkpoint weapon | Weapon Arthur holds at the last checkpoint (low byte 0..7; 6 is the weapon needed for the true final area) | u16le (low byte used) | likely |
| SRAM | 0x0016 | 2 | checkpoint area | Area reached at the last checkpoint (0..17); CONTINUE restarts here | u16le | confirmed |
| SRAM | 0x0018 | 1 | score resume flag | 1 = set when an area starts, 0 = cleared when a life is lost; when 1 the checkpoint score is restored too | u8 flag | confirmed |
| SRAM | 0x0019 | 2 | checkpoint score | Score at the last checkpoint (0..9999 in the stored unit) | u16le | confirmed |
| SRAM | 0x001B | 1 | checkpoint lives | Lives in reserve at the last checkpoint (0..8) | u8 | confirmed |
| SRAM | 0x001C+7n | 1 | demon book seen | Monster book (LIBRARY): entry n has been met (n = 0..41; entry 0 = Zombie) | u8 flag | confirmed |
| SRAM | 0x001D+7n | 2 | demon book unknown | Monster book entry n: word with no writer found | u16le | guessed |
| SRAM | 0x001F+7n | 2 | demon book count shown | Monster book entry n: the tally printed on the book page | u16le, stops at 0xFFFF | likely |
| SRAM | 0x0021+7n | 2 | demon book count b | Monster book entry n: second per-monster tally (also read by the book page) | u16le, stops at 0xFFFF | likely |
| SRAM | 0x0142 | 8 | unknown | Tail of the monster-book area cleared at creation (entries 42-43), never written otherwise | - | confirmed |
| SRAM | 0x014A+3n | 1 | item book seen | Item book (LIBRARY): item n has been found (n = 0..21; entry 0 = Lance, set at NEW GAME) | u8 flag | confirmed |
| SRAM | 0x014B+3n | 2 | item book count | Item book entry n: times picked up | u16le, stops at 0xFFFF | likely |
| SRAM | 0x018C | 1 | unknown | Padding between the item table and the hit counter; an entry 22 here would overlap the hit counter | - | likely |
| SRAM | 0x018D | 2 | times hit | Times Arthur was hit (not shown in the LIBRARY) | u16le, stops at 0xFFFF | confirmed |
| SRAM | 0x018F | 2 | deaths | Arthur record: deaths | u16le | confirmed |
| SRAM | 0x0191 | 2 | jumps | Arthur record: jumps | u16le | confirmed |
| SRAM | 0x0193 | 2 | crouches | Arthur record: crouches | u16le | confirmed |
| SRAM | 0x0195 | 2 | ladder climbs | Arthur record: ladder climbs | u16le | likely |
| SRAM | 0x0197 | 2 | walks | Arthur record: times walked | u16le | confirmed |
| SRAM | 0x0199 | 2 | armor lost count | Arthur record: times reduced to underwear (armour lost) | u16le | confirmed |
| SRAM | 0x019B | 3 | underwear time | Arthur record: total time in underwear (seconds, minutes, hours) | 3 x u8 (s,m,h) | confirmed |
| SRAM | 0x019E | 2 | baby count | Arthur record: times turned into a baby | u16le | likely |
| SRAM | 0x01A0 | 3 | baby time | Arthur record: time as a baby (s,m,h) | 3 x u8 | likely |
| SRAM | 0x01A3 | 2 | old man count | Arthur record: times turned into an old man | u16le | likely |
| SRAM | 0x01A5 | 3 | old man time | Arthur record: time as an old man (s,m,h) | 3 x u8 | likely |
| SRAM | 0x01A8 | 2 | woman count | Arthur record: times turned into a woman | u16le | likely |
| SRAM | 0x01AA | 3 | woman time | Arthur record: time as a woman (s,m,h), counted in place | 3 x u8 | likely |
| SRAM | 0x01AD | 50 | tips unlocked | TIPS book: one byte per tip, 1 = unlocked | 50 x u8 flags | likely |
| SRAM | 0x01DF | 1 | play time s | System record: total play time seconds | u8 | confirmed |
| SRAM | 0x01E0 | 1 | play time m | System record: total play time minutes | u8 | confirmed |
| SRAM | 0x01E1 | 2 | play time h | System record: play time hours (shown capped at 99h59m) | u16le | likely |
| SRAM | 0x01E3 | 2 | new game count | System record: NEW GAME count; 0 means no game was ever started and CONTINUE acts as NEW GAME | u16le, stops at 0xFFFF | confirmed |
| SRAM | 0x01E5 | 2 | high score | System record: HI-SCORE (best score, stored 0..9999, shown times 100: "000000") | u16le | confirmed |
| SRAM | 0x01E7 | 2 | continue count | System record: CONTINUE count (menu CONTINUE and continue after game over) | u16le, stops at 0xFFFF | confirmed |
| SRAM | 0x01E9 | 16 | stage best times | System record: fastest clear time per stage, 8 entries of (minutes, seconds): STAGE1, STAGE2, STAGE3A, STAGE3B, STAGE4, STAGE5, then two more rows | u8 min, u8 s | likely |
| SRAM | 0x01F9 | 1 | tip counter a | Hidden counter; at 10 it unlocks a tip | u8 | likely |
| SRAM | 0x01FA | 1 | tip counter b | Hidden counter; at 100 it unlocks a tip (also logs item book entry 20) | u8 | likely |
| SRAM | 0x01FB | 7 | zone counters | One counter per area group; grows while jumping inside that group's zone, resets outside; at 10 a tip for that area unlocks | 7 x u8 | likely |
| SRAM | 0x0202 | 1 | hit this area | 1 once Arthur was hit in this area (a flag, reset at each area start) | u8 flag | confirmed |
| SRAM | 0x0203 | 1 | true final reached | 1 after the last boss is beaten holding weapon 6 (sent to the true final area) | u8 flag | likely |
| SRAM | 0x0204 | 1 | unknown | No writer found | - | guessed |
| SRAM | 0x0205 | 1 | no weapon change | 1 until Arthur's weapon changes; gates two tip bits | u8 flag | likely |
| SRAM | 0x0206 | 6 | unknown | No writer found | - | guessed |
| SRAM | 0x020C | 1 | game start counter | Count of game starts (NEW GAME + CONTINUE); at 250 a tip unlocks | u8 | confirmed |
| SRAM | 0x020D | 3 | old man timer | Running time as an old man (s,m,h), copied to the record on leaving the game | 3 x u8 | likely |
| SRAM | 0x0210 | 1 | unknown | No writer found | - | guessed |
| SRAM | 0x0211 | 3 | baby timer | Running time as a baby (s,m,h), copied to the record | 3 x u8 | likely |
| SRAM | 0x0214 | 1 | unknown | No writer found | - | guessed |
| SRAM | 0x0215 | 3 | underwear timer | Running time in underwear (s,m,h), copied to the record | 3 x u8 | confirmed |
| SRAM | 0x0218 | 1 | unknown | No writer found | - | guessed |
| SRAM | 0x0219 | 1 | play timer s | Running play time seconds; advances by 2 per tick (a quirk: the code increments it twice) | u8 | confirmed |
| SRAM | 0x021A | 1 | play timer m | Running play time minutes, copied to the record | u8 | confirmed |
| SRAM | 0x021B | 2 | play timer h | Running play time hours, copied to the record | u16le | likely |
| SRAM | 0x021D | 3 | unknown | No writer found | - | guessed |
| SRAM | 0x0220 | 1 | tip counter c | Hidden counter; at 10 it unlocks a tip | u8 | likely |
| SRAM | 0x0221 | 3 | unknown | No writer found | - | guessed |
| SRAM | 0x0224 | 6 | tip counters d | Six hidden counters (one per kind of event); at 30 each unlocks a tip | 6 x u8 | likely |
| SRAM | 0x022A | 7 | tips pending bits | Tips earned during play, one bit each; turned into the TIPS flags when leaving the game | bitflags | likely |
| SRAM | 0x0231 | 12 | owner name | Copy of the console owner's name from the handheld's own settings memory | tile codes, 0 padded | confirmed |
| SRAM | 0x023D | 6 | owner profile | Copy of the console owner's birthday and profile from the handheld's settings | bytes | likely |
| SRAM | 0x0243 | 1 | game clear state | Set when the last boss is beaten: 1 = sent to the start / true final area, 2 = sent back to area 15 | u8 | likely |
| SRAM | 0x0244 | 1 | stage record mask | One bit per stage whose clear time is still to be recorded in this run; FF at NEW GAME | bitflags | likely |
| SRAM | 0x0245 | 2 | sprite text count | Work buffer: number of sprites drawing the current on-screen text | u16le | likely |
| SRAM | 0x0247 | 60 | sprite text list | Work buffer: the text sprites, 4 bytes each (tile, attributes, y, x); not progress | 15 x 4 bytes | likely |
| SRAM | 0x0283 | 2 | unknown | Wiped at creation; never written otherwise | - | likely |
| SRAM | 0x0285 | 0x7D7B | unused | Never written (zero in every save) | - | confirmed |
| IEEP | 0x0060 | 12 | console owner name | Handheld settings (owner name); the game only reads it, never writes it | tile codes | confirmed |

## Saved fields (70)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-10008 | 9 | signature | code 4000:093b; diff boot->a test save | 1 |
| SRAM window 0x10009 | 1 | practice_active | code d000:112a/d000:1153/d000:11ba | 2 |
| SRAM window 0x1000a-1000b | 2 | practice_backup_area | code d000:112a, 4000:053f | 2 |
| SRAM window 0x1000c | 1 | practice_backup_map | code d000:112a/1153 | 1 |
| SRAM window 0x1000d | 1 | practice_backup_section | code d000:112a/1153 | 1 |
| SRAM window 0x1000e | 1 | current_map | code 4000:05be, 4000:6be3..; diff new game 0x00->0x0A | 3 |
| SRAM window 0x1000f | 1 | current_section | code 4000:6b90.., d000:112a/1153 | 4 |
| SRAM window 0x10010 | 1 | option_level | diff LEVEL change; code 4000:1279 | 1 |
| SRAM window 0x10011 | 1 | option_players | diff PLAYER change; code 4000:07ab/05be/1279 | 1 |
| SRAM window 0x10012 | 1 | option_buttons | diff button swap; code 4000:06f6 | 1 |
| SRAM window 0x10013 | 1 | sram_0013 | code 4000:07ab clears | 1 |
| SRAM window 0x10014-10015 | 2 | checkpoint_weapon | code 4000:e422, 4000:053f | 2 |
| SRAM window 0x10016-10017 | 2 | checkpoint_area | code 4000:e422, d000:1194, 9000:1194, 4000:053f, d000:11ba; verified CONTINUE resumes | 3 |
| SRAM window 0x10018 | 1 | score_resume_flag | diffs on death + area start; code 4000:6b78, 4000:83fe, 4000:8ca5, d000:11ba | 3 |
| SRAM window 0x10019-1001a | 2 | checkpoint_score | code 4000:e422, d000:1194, d000:11ba, 4000:e45b zeroes | 3 |
| SRAM window 0x1001b | 1 | checkpoint_lives | diff OPTION change; code 4000:e422, d000:1194, 4000:0653, 4000:1279, 4000:e45b | 5 |
| SRAM window 0x1001c-10141 | 294 | demon_book | diff entry 0 at first Zombie; code d000:0407/0431/044c; screen lists Zombie; page 4000:33f2 prints count_shown | 4 |
| SRAM window 0x10142-10149 | 8 | book_tail | code 4000:075f clears 44 entries; writers limited to n&lt;42; zero everywhere | 1 |
| SRAM window 0x1014a-1018b | 66 | item_book | diff entry 0 at NEW GAME; code d000:054e/05a4; screen Lance | 3 |
| SRAM window 0x1018c | 1 | sram_018c | zero everywhere | 1 |
| SRAM window 0x1018d-1018e | 2 | times_hit | code 4000:84e2; diffs on hits | 1 |
| SRAM window 0x1018f-10190 | 2 | deaths | screen 33; diff +1 on death | 2 |
| SRAM window 0x10191-10192 | 2 | jumps | screen 156; diff on jumps | 1 |
| SRAM window 0x10193-10194 | 2 | crouches | screen 1; diff on crouch | 1 |
| SRAM window 0x10195-10196 | 2 | ladder_climbs | screen order; code 4000:7f71 | 1 |
| SRAM window 0x10197-10198 | 2 | walks | screen 77; code 4000:86e5 | 1 |
| SRAM window 0x10199-1019a | 2 | armor_lost_count | screen 33; code 4000:84e2; diff on armored hit | 1 |
| SRAM window 0x1019b-1019d | 3 | underwear_time | screen 00h02m; diff on leaving game; code d000:0fab | 1 |
| SRAM window 0x1019e-1019f | 2 | baby_count | screen order; debug fill 4000:3efe | 1 |
| SRAM window 0x101a0-101a2 | 3 | baby_time | code d000:0fab | 1 |
| SRAM window 0x101a3-101a4 | 2 | old_man_count | screen order | 1 |
| SRAM window 0x101a5-101a7 | 3 | old_man_time | code d000:0fab | 1 |
| SRAM window 0x101a8-101a9 | 2 | woman_count | screen order | 1 |
| SRAM window 0x101aa-101ac | 3 | woman_time | code 4000:b0a4 | 1 |
| SRAM window 0x101ad-101de | 50 | tips_unlocked | code d000:0fab disasm 49 calls, 4000:5283 direct | 2 |
| SRAM window 0x101df | 1 | play_time_s | screen; diff on leaving game | 1 |
| SRAM window 0x101e0 | 1 | play_time_m | screen | 1 |
| SRAM window 0x101e1-101e2 | 2 | play_time_h | code d000:0fab | 1 |
| SRAM window 0x101e3-101e4 | 2 | new_game_count | screen 1; diff; code 4000:0f3f, 4000:0e7e | 1 |
| SRAM window 0x101e5-101e6 | 2 | high_score | code 4000:e66b, d000:0fab; screen 000000; 4000:40d9 format 3 | 2 |
| SRAM window 0x101e7-101e8 | 2 | continue_count | screen 10; diff +1 on CONTINUE | 2 |
| SRAM window 0x101e9-101f8 | 16 | stage_best_times | code 4000:40d9 items 6..13, 4000:b56f | 1 |
| SRAM window 0x101f9 | 1 | tip_counter_a | code 6000:c857 | 1 |
| SRAM window 0x101fa | 1 | tip_counter_b | code 6000:c86f | 1 |
| SRAM window 0x101fb-10201 | 7 | zone_counters | code 4000:a06d (7 counters match 7 area groups) | 1 |
| SRAM window 0x10202 | 1 | hit_this_area | diffs 0->1 on hit, 1->0 at area start; code 4000:84e2 set, 4000:6996 clear, 4000:b680 test | 2 |
| SRAM window 0x10203 | 1 | true_final_reached | code 4000:e2e9 | 1 |
| SRAM window 0x10204 | 1 | sram_0204 | zero everywhere | 1 |
| SRAM window 0x10205 | 1 | no_weapon_change | code 4000:05be set, 4000:b7bf clear, 4000:b796 test; diff at NEW GAME | 2 |
| SRAM window 0x10206-1020b | 6 | sram_0206 | zero everywhere | 1 |
| SRAM window 0x1020c | 1 | game_start_counter | diffs +1; code 6000:cc0d | 1 |
| SRAM window 0x1020d-1020f | 3 | old_man_timer | code 4000:b0a4 (form 4), d000:0fab | 1 |
| SRAM window 0x10210 | 1 | sram_0210 | zero everywhere | 1 |
| SRAM window 0x10211-10213 | 3 | baby_timer | code 4000:b0a4 (form 3), d000:0fab | 1 |
| SRAM window 0x10214 | 1 | sram_0214 | zero everywhere | 1 |
| SRAM window 0x10215-10217 | 3 | underwear_timer | diffs; code 4000:b0a4 (form 1), d000:0fab | 1 |
| SRAM window 0x10218 | 1 | sram_0218 | zero everywhere | 1 |
| SRAM window 0x10219 | 1 | play_timer_s | diffs +2/tick; code 4000:b0a4 disasm b0d8/b0dd | 1 |
| SRAM window 0x1021a | 1 | play_timer_m | diff rollover; code 4000:b0a4 | 1 |
| SRAM window 0x1021b-1021c | 2 | play_timer_h | code 4000:b0a4 roll into high byte, d000:0fab word copy | 1 |
| SRAM window 0x1021d-1021f | 3 | sram_021d | zero everywhere | 1 |
| SRAM window 0x10220 | 1 | tip_counter_c | code 6000:cc25 | 1 |
| SRAM window 0x10221-10223 | 3 | sram_0221 | zero everywhere | 1 |
| SRAM window 0x10224-10229 | 6 | tip_counters_d | code 6000:c732 | 1 |
| SRAM window 0x1022a-10230 | 7 | tips_pending_bits | code setters; d000:0fab unpack disasm | 8 |
| SRAM window 0x10231-1023c | 12 | owner_name | diff boot->a test save; byte-equal to IEEP 0x60; code 4000:08f2 | 1 |
| SRAM window 0x1023d-10242 | 6 | owner_profile | code 4000:08f2 | 1 |
| SRAM window 0x10243 | 1 | game_clear_state | code 4000:e2e9, 4000:05be | 2 |
| SRAM window 0x10244 | 1 | stage_record_mask | diff 0->FF; code 4000:05be, 4000:e361 | 2 |
| SRAM window 0x10245-10284 | 64 | sprite_text_buffer | diff filled at game over; code d000:1279 | 1 |

## Game code that changes saved values (70)

| Address | Name | Updates |
|---|---|---|
| 4000:0490 | boot | sram_0000(sig), all via callees |
| 4000:053f | load_or_wipe_save | sram_0009..0019 wipes / ram_1b74, ram_1a1e loads |
| 4000:05be | new_game_init | sram_000e, 000f, 0014, 0205, 0243, 0244; ram_1b74, 1e2a, 1e90, 1a1e |
| 4000:0653 | continue_init | ram_1b74, 1e90, 1e2a, 1a1f |
| 4000:06f6 | apply_button_config | button masks |
| 4000:075f | wipe_demon_book | sram_001c..014f (44x7) |
| 4000:078a | wipe_item_book | sram_014a..018e (23x3) |
| 4000:07ab | wipe_records | sram_0009..0019, 018d..01ac, 01ad..01de, 01df..0284; OPTION defaults |
| 4000:08f2 | copy_owner_info | sram_0231..0242 |
| 4000:093b | check_signature | sram_0000..0008 (on mismatch); ram_1e87 |
| 4000:0990 | return_to_menu | via d000:1153 + d000:0fa7 |
| 4000:0b7c | game_over_flow | via d000:0fa7 |
| 4000:0e7e | menu_continue | sram_01e7 (+1 sat) or NEW GAME path |
| 4000:0f09 | gameover_continue | sram_01e7 (+1 sat) |
| 4000:0f3f | menu_new_game | sram_01e3 (+1 sat) |
| 4000:1279 | option_apply | sram_001b; LEVEL label |
| 4000:1890 | practice_setup | ram_1b74; via d000:112a |
| 4000:3efe | debug_fill_arthur | sram_018f..01ac test values |
| 4000:40d9 | records_screen_item | fetch+format one system-record row |
| 4000:4088 | system_records_page1 | items 0-5 via 4000:40d9 |
| 4000:42fa | debug_fill_system | sram_01e0..01ea test values |
| 4000:51a0 | tip_unlock_event | via 4000:5283 |
| 4000:5283 | tip_unlock_direct | one sram_01ad flag + one sram_022a bit |
| 4000:6996 | area_start_reset_hits | sram_0202 = 0 |
| 4000:6b78 | area_start | sram_0018 = 1 |
| 4000:7f57 | count_crouch | sram_0193 +1 sat |
| 4000:7f71 | count_ladder | sram_0195 +1 sat |
| 4000:83fe | player_death_a | sram_018f +1,  sram_0018 = 0; ram lives -1 |
| 4000:84e2 | count_hit | sram_018d +1,  sram_0202 = 1,  sram_0199 +1 (armored) |
| 4000:86e5 | count_walk | sram_0197 +1 sat |
| 4000:8ca5 | player_death_b | sram_018f +1,  sram_0018 = 0; ram lives -1 |
| 4000:a06d | count_jump | sram_0191 +1; zone counter +1/reset; area tip bits |
| 4000:b0a4 | tick_timers | sram_0219(+2!), 021a, 021b,  form timers,  tip bits |
| 4000:b56f | record_stage_time | sram_01e9 slot (min, sec) if faster |
| 4000:b680 | nohit_tip_bit | sram_022b \|= 2 |
| 4000:b796 | weapon_tip_bits | sram_022b \|= 8/0x20 |
| 4000:b7bf | clear_no_weapon_change | sram_0205 = 0 on weapon change |
| 4000:deda | route_add_area | ram_1b74 |
| 4000:e151 | area_step | ram_1b74 |
| 4000:e2e9 | end_of_game_route | ram_1b74; sram_0203, 0243 |
| 4000:e361 | stage_clear_record | via 4000:b56f + 4000:e422 |
| 4000:e422 | save_checkpoint | sram_0014, 0016, 0019, 001b |
| 4000:e45b | game_over_reset | sram_001b, 0019 = 0; ram_1e90 = 0 |
| 4000:e66b | update_high_score | sram_01e5 = max |
| 6000:c732 | tip_event_kind | sram_0224..0229 +1; tip bits at 30 |
| 6000:c857 | tip_counter_a | sram_01f9 +1; 022A.0 at 10 |
| 6000:c86f | tip_counter_b | sram_01fa +1; 022A.1 at 100; item 20 |
| 6000:cc0d | count_game_start | sram_020c +1; 022D.6 at 250 |
| 6000:cc25 | tip_counter_c | sram_0220 +1; 022F.1 at 10 |
| 9000:1194 | scroll_checkpoint_save | sram_0016; via 4000:e422 |
| 9000:1208 | scroll_step | ram_1b74 +1 |
| 9000:1248 | scroll_step | ram_1b74 +1 |
| a000:102e | add_score | ram_1e90 += AX; ram_1e2a +1 at thresholds |
| a000:8370 | route_split_save | ram_1b74; via 4000:e422 |
| d000:03f6 | demon_mark_if_valid | via d000:0407 if n&lt;0x2A |
| d000:0407 | demon_book_mark | sram_001c+n*7 = 1 |
| d000:0420 | demon_count_a_if_valid | via d000:0431 if n&lt;0x2A |
| d000:0431 | demon_book_count_a | entry+3 +1 sat |
| d000:044c | demon_book_count_b | entry+5 +1 sat |
| d000:0473 | item_pickup_wrap | via d000:054e |
| d000:054e | item_book_pickup | sram_014a+n*3 seen+count; 0x0183 if n==6 |
| d000:05a4 | item_book_mark | sram_014a+n*3 seen; 0x0183 if n==6 |
| d000:0fa7 | commit_wrap | via d000:0fab |
| d000:0fab | commit_records | sram_019b, 01a0, 01a5, 01df, 01e1, 01ad, 01e5 |
| d000:111d | tip_bit_unpack1 | *DI = AL&1,  AL>>=1,  DI++ |
| d000:112a | practice_enter | sram_0009, 000a, 000c, 000d, 000f |
| d000:1153 | practice_leave | sram_0009, 000e, 000f; ram_1b74, 1e30 |
| d000:1194 | save_checkpoint_b | sram_0016, 0019, 001b |
| d000:11ba | load_checkpoint | ram_1b74, 1e90, 1e2a |
| d000:1279 | build_text_sprites | sram_0245+ count+entries |
