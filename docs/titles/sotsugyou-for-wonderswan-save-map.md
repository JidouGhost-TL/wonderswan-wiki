---
id: sotsugyou-for-wonderswan-save-map
title: "Sotsugyou for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/sotsugyou-for-wonderswan-save-map
---

# Sotsugyou for WonderSwan: save map

Part of [Sotsugyou for WonderSwan](/titles/sotsugyou-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sotsugyou-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sotsugyou-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sotsugyou-for-wonderswan/sotsugyou-for-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (76 fields, 45 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x2 | live checksum | Check word of the live game state, recomputed just before the state is copied to a slot | u16le | confirmed |
| cartridge SRAM | 0x0002 | 0xA | signature | ASCII text "Graduation". Checked at every power-on: if missing, the whole 32 KB is erased. Also written when a new game starts | ascii | confirmed |
| cartridge SRAM | 0x000C | 0x563 | live state | Live game state used while playing (same layout as a slot from +0x00C). Cleared when a new game starts; overwritten when a slot is loaded; not resumed by itself at power-on, so only the four slots are real saves | struct | confirmed |
| cartridge SRAM | 0x056E | 0x5 | unused gap | Not used; stays zero (first byte is the last checksum byte, always 0) | - | confirmed |
| cartridge SRAM | 0x0573 | 0x56E | slot 1 | Save slot 1 of 4. Slot n (1-4) starts at 0x0573 + (n-1)*0x800 and is a byte-for-byte copy of live state 0x0000-0x056D. Rows below give offsets for slot 1; add 0x800 per further slot | struct[4] | confirmed |
| cartridge SRAM | 0x0AE1 | 0x292 | unused after slot 1 | Gap after each slot (slot end to next slot start); never written, stays zero. Same gap after slots 2-4 | - | confirmed |
| cartridge SRAM | 0x0D73 | 0x56E | slot 2 | Save slot 2 (same layout as slot 1) | struct | confirmed |
| cartridge SRAM | 0x1573 | 0x56E | slot 3 | Save slot 3 (same layout as slot 1) | struct | confirmed |
| cartridge SRAM | 0x1D73 | 0x56E | slot 4 | Save slot 4 (same layout); ends at 0x22E0 | struct | likely |
| cartridge SRAM | 0x0573 | 0x2 | slot checksum | Slot check value: 1 + the sum of the bytes from slot+0x002 up to slot+0x56E (0x56D bytes; the last byte lies just past the slot copy and is always 0), kept to 16 bits. A slot whose value does not match is listed as unused | u16le | confirmed |
| cartridge SRAM | 0x0575 | 0xA | slot signature | Copy of the "Graduation" text (not checked on load) | ascii | confirmed |
| cartridge SRAM | 0x057F | 0x180 | slot people | Six person records of 0x40 bytes: record 0 = the teacher (player) at slot+0x00C, records 1-5 = the five students at slot+0x04C + (k-1)*0x40. Rows below give each field at record offsets +field; same layout in every record | struct[6] | confirmed |
| cartridge SRAM | 0x057F | 0x2 | person flags | Status bit flags for this person (bit 0 set / bit 1 cleared by the daily routine, bit 5 cleared when an event ends, bit 7 skips the daily cycle) (record r at slot+0x00C+r*0x40, field +0x00) | bitflags | likely |
| cartridge SRAM | 0x0581 | 0x2 | person basic | Basic study score x10; screen shows value/10 (record r at slot+0x00C+r*0x40, field +0x02) | u16le | confirmed |
| cartridge SRAM | 0x0583 | 0x2 | person applied | Applied study score x10 (record r at slot+0x00C+r*0x40, field +0x04) | u16le | confirmed |
| cartridge SRAM | 0x0585 | 0x2 | person memory | Memory score x10 (record r at slot+0x00C+r*0x40, field +0x06) | u16le | confirmed |
| cartridge SRAM | 0x0587 | 0x2 | person languages | Languages score x10 (record r at slot+0x00C+r*0x40, field +0x08) | u16le | confirmed |
| cartridge SRAM | 0x0589 | 0x2 | person popularity | Popularity (record r at slot+0x00C+r*0x40, field +0x0A) | u16le | confirmed |
| cartridge SRAM | 0x058B | 0x2 | person refinement | Refinement x10 (record r at slot+0x00C+r*0x40, field +0x0C) | u16le | confirmed |
| cartridge SRAM | 0x058D | 0x2 | person stamina | Stamina; students x10, teacher as shown (record r at slot+0x00C+r*0x40, field +0x0E) | u16le | confirmed |
| cartridge SRAM | 0x058F | 0x2 | person hp | HP (strength left); goes down with activities (record r at slot+0x00C+r*0x40, field +0x10) | u16le | confirmed |
| cartridge SRAM | 0x0591 | 0x2 | person charm | Charm; students x10, teacher as shown (record r at slot+0x00C+r*0x40, field +0x12) | u16le | confirmed |
| cartridge SRAM | 0x0593 | 0x2 | person hidden a | Hidden stat (starts 20-90 per student, changes in play). Compared against 80/90 for event checks and squared into the daily random-event chance (record r at slot+0x00C+r*0x40, field +0x14) | u16le | likely |
| cartridge SRAM | 0x0595 | 0x2 | person hidden b | Hidden stat (starts 20-60 per student, changes in play). Checked against 80 for event checks (record r at slot+0x00C+r*0x40, field +0x16) | u16le | likely |
| cartridge SRAM | 0x0597 | 0x2 | person partner a | Partner student number 1-5 (0 = none); constant per student (4,1,2,5,3). Used as a schedule-table index when checking activities (record r at slot+0x00C+r*0x40, field +0x18) | u16le | likely |
| cartridge SRAM | 0x0599 | 0x2 | person partner b | Second partner student number; always 0 in observed saves but read as a schedule-table index the same way (record r at slot+0x00C+r*0x40, field +0x1A) | u16le | likely |
| cartridge SRAM | 0x059B | 0x2 | person cycle strength | Per-student constant used by the 29-day cycle: subtracted from the condition value near the end of the cycle and added back twice at its start (record r at slot+0x00C+r*0x40, field +0x1C) | u16le | likely |
| cartridge SRAM | 0x059D | 0x2 | person student no | Student number 1-5 (0 for the teacher); used as an index into the schedule table; never changes (record r at slot+0x00C+r*0x40, field +0x1E) | u16le | confirmed |
| cartridge SRAM | 0x059F | 0x2 | person cycle day | 29-day cycle countdown; reset to 29 when it reaches 0 (record r at slot+0x00C+r*0x40, field +0x20) | u16le | confirmed |
| cartridge SRAM | 0x05A1 | 0x2 | person rating | Rating. For the teacher record it is the class total: the sum of the five students ratings, capped at 999 (record r at slot+0x00C+r*0x40, field +0x22) | u16le | confirmed |
| cartridge SRAM | 0x05A3 | 0x2 | person rest timer | Rest/recovery countdown: set to 10 plus a random 0-31, then counts down to 0 (record r at slot+0x00C+r*0x40, field +0x24) | u16le | likely |
| cartridge SRAM | 0x05A5 | 0x2 | person condition | Condition value moved by the 29-day cycle and by events (for example +5, reset to 51 or 0); screen label not identified (record r at slot+0x00C+r*0x40, field +0x26) | u16le | likely |
| cartridge SRAM | 0x05A7 | 0x2 | person event id | Pending event id (0 = none). When its timer runs out the event message plays and rating drops by 10 (record r at slot+0x00C+r*0x40, field +0x28) | u16le | likely |
| cartridge SRAM | 0x05A9 | 0x2 | person event timer | Event countdown, set to 60 and ticking down; the pending event fires at 0 (record r at slot+0x00C+r*0x40, field +0x2A) | u16le | likely |
| cartridge SRAM | 0x05AB | 0x2 | person activity count | Activity attempt counter, raised once per activity check (in the teacher record it holds the focused student number instead) (record r at slot+0x00C+r*0x40, field +0x2C) | u16le | likely |
| cartridge SRAM | 0x05AD | 0x2 | person activity result | Activity check result: 1 = waiting, 0 = match/ok, 2 = mismatch (record r at slot+0x00C+r*0x40, field +0x2E) | u16le | likely |
| cartridge SRAM | 0x05AF | 0x2 | person activity | Current activity code, low byte; compared against the schedule entries (record r at slot+0x00C+r*0x40, field +0x30) | u16le | likely |
| cartridge SRAM | 0x05B1 | 0x2 | person reserved 32 | Always 0; no code reads or writes it (record r at slot+0x00C+r*0x40, field +0x32) | u16le | likely |
| cartridge SRAM | 0x05B3 | 0x2 | person contest points | Contest/exam points: +10 on one outcome, -10 on the other (record r at slot+0x00C+r*0x40, field +0x34) | u16le | likely |
| cartridge SRAM | 0x05B5 | 0x2 | person round score | Round score computed as activity/2 minus a random 0-63, minimum 0 (record r at slot+0x00C+r*0x40, field +0x36) | u16le | likely |
| cartridge SRAM | 0x05B7 | 0x2 | person money | Teacher only: money left. On the 1st of every month wealth is added to it (record r at slot+0x00C+r*0x40, field +0x38) | u16le | confirmed |
| cartridge SRAM | 0x05B9 | 0x2 | person intellect | Teacher only: intellect (record r at slot+0x00C+r*0x40, field +0x3A) | u16le | confirmed |
| cartridge SRAM | 0x05BB | 0x2 | person wealth | Teacher only: wealth (monthly income added to money) (record r at slot+0x00C+r*0x40, field +0x3C) | u16le | confirmed |
| cartridge SRAM | 0x05BD | 0x2 | person persuasion | Teacher only: persuasion (record r at slot+0x00C+r*0x40, field +0x3E) | u16le | confirmed |
| cartridge SRAM | 0x06FF | 0x180 | slot people before | Copy of the six person records taken at the start of the current period; the status panel compares current values against it to show how much each value changed | struct[6] | confirmed |
| cartridge SRAM | 0x087F | 0xC | slot record table | Six offsets of the person records (0x000C,0x004C,...,0x014C); constant | u16le[6] | confirmed |
| cartridge SRAM | 0x088B | 0x1 | slot day | Day of month of the current date | u8 | confirmed |
| cartridge SRAM | 0x088C | 0x1 | slot month | Month of the current date (game starts April 8) | u8 | confirmed |
| cartridge SRAM | 0x088D | 0x2 | slot weekday | Day of week, 0 = Sunday | u16le | confirmed |
| cartridge SRAM | 0x088F | 0x1 | slot event today | School event code for today from the calendar table (0 = ordinary day) | u8 | confirmed |
| cartridge SRAM | 0x0890 | 0x1 | slot event tomorrow | Event code for tomorrow | u8 | confirmed |
| cartridge SRAM | 0x0891 | 0x1 | slot event day after | Event code for the day after tomorrow | u8 | confirmed |
| cartridge SRAM | 0x0892 | 0x1 | slot cursor index | Menu cursor position; reused as the student loop index 1-5 while days are processed | u8 | confirmed |
| cartridge SRAM | 0x0893 | 0x1 | slot selected student | Selected student / event target (values 0-2 observed); read together with the student index | u8 | likely |
| cartridge SRAM | 0x0894 | 0x7 | slot unused 321 | Unknown; zero in all observed states | - | guessed |
| cartridge SRAM | 0x089B | 0x2 | slot day step | Counter of steps processed in the current schedule run; reset when a new schedule run starts | u16le | likely |
| cartridge SRAM | 0x089D | 0xF | slot schedule | Schedule codes being planned (15 bytes = 5 students x 3) | u8[15] | likely |
| cartridge SRAM | 0x08AC | 0x2 | slot schedule ptr | Pointer to the current entry in the schedule (0x032A-0x0339) | u16le | confirmed |
| cartridge SRAM | 0x08AE | 0xF | slot schedule confirmed | Second copy of the schedule codes (confirmed schedule) | u8[15] | guessed |
| cartridge SRAM | 0x08BD | 0x2 | slot music | Background music number to play for the main screen | u16le | likely |
| cartridge SRAM | 0x08BF | 0x1 | slot random index | Random-number position; advanced every frame and on every random draw | u8 | confirmed |
| cartridge SRAM | 0x08C0 | 0x2 | slot teacher type | Teacher type chosen at the start (1 = rich type); shown on the save/load list | u16le | confirmed |
| cartridge SRAM | 0x08C2 | 0x2 | slot const 5 | Always 5 (set together with the next word at game start); meaning unknown | u16le | guessed |
| cartridge SRAM | 0x08C4 | 0x2 | slot const 4 | Always 4; meaning unknown | u16le | guessed |
| cartridge SRAM | 0x08C6 | 0x5 | slot student marks | One byte per student, cleared at the start of a run and copied to working memory | u8[5] | likely |
| cartridge SRAM | 0x08CB | 0x1 | slot flag 358 | Flag byte, always 0 observed | u8 | guessed |
| cartridge SRAM | 0x08CC | 0x2 | slot scene | Current scene/mode number (compared with 3; saved and restored around events) | u16le | guessed |
| cartridge SRAM | 0x08CE | 0x2 | slot play number | Playthrough number shown as "N回目" on the save/load list; copied from the new-game counter when a game starts | u16le | confirmed |
| cartridge SRAM | 0x08D0 | 0x211 | slot unused tail | Rest of the slot; always zero (part of the copied block) | - | confirmed |
| cartridge SRAM | 0x22E1 | 0x292 | unused after slots | Not used (after slot 4 up to the collection flags); stays zero | - | confirmed |
| cartridge SRAM | 0x2573 | 0x1 | boot flags | Working flags, reset at every power-on; not save data | u8 | confirmed |
| cartridge SRAM | 0x2574 | 0x1F | gallery flags | Collection unlock flags kept across all games and slots (four pages). Bits are set during play and shown by a picture/collection screen | bitflags | likely |
| cartridge SRAM | 0x2593 | 0x2 | newgame counter | Number of games started; incremented at every new game and copied into the slot as the playthrough number | u16le | confirmed |
| cartridge SRAM | 0x2595 | 0xC | sound scratch | Six words preserved across sound-effect calls; always 0 in saves | u16le[6] | likely |
| cartridge SRAM | 0x25A1 | 0x5A5F | working memory | Working memory used while running (changes every frame); not save data, though it is only cleared by the full erase | - | likely |
| console EEPROM | 0x00 | 0x80 | unused ieep | The console internal EEPROM is not used by this game; identical in every observed state | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10573-12ae0 | 0x56e*4 | sram_slots | code f000:1832; natural saves in slots 1/2/3; recomputed checksum on 4 images | f000:1832 |
| SRAM window 0x12574 | 0x1f | collection_flags | code f000:40dc-414e (set), f000:3ab7-3b5b (show); decomp set_gallery_flag | f000:40dc,f000:40fa,f000:4117,f000:4126 |
| SRAM window 0x12595 | 12 | sound_scratch | code f000:82a9; always 0; decomp | f000:82a9 |

## Game code that changes saved values (40)

| Address | Name | Updates |
|---|---|---|
| f000:1832 | save_slot | sram_slots, live_checksum |
| f000:185e | load_slot | live state 0x0000-0x056d |
| f000:188b | slot_checksum | - |
| f000:4ae7 | slot_valid | - |
| f000:4971 | draw_slot_list | - |
| f000:10b8 | system_menu_save | sram_slots |
| f000:18a7 | new_game_init | live state 0x000c-0x056e,  0x0002 signature,  date,  record table |
| f000:1945 | boot_init | whole SRAM (erase),  0x2573 |
| f000:1a56 | boot_sig_check | (erase all),  0x2573,  0x2b8d |
| f000:0638 | snapshot_records | person_records_before |
| f000:52eb | status_panel | teacher_rating |
| f000:11ff | monthly_income | teacher_money |
| f000:00a7 | start_new_game_counter | newgame_counter, play_number |
| f000:4d66 | set_teacher_type | teacher_type |
| f000:0611 | event_of_day | event_today |
| f000:116c | event_lookahead | event_tomorrow, event_day_after |
| f000:25a8 | rng_draw | rng_index |
| f000:26f1 | rng_advance_frame | rng_index |
| f000:696d | day_advance | date, weekday, cycle_day, condition |
| f000:6a1c | record_of_student | si |
| f000:672c | activity_check | activity_count, activity_result, activity |
| f000:0727 | pending_event_check | event_id, event_timer, rating |
| f000:1530 | contest_round | round_score, contest_points, activity_result |
| f000:0552 | event_condition_up | condition (+5) |
| f000:0d00 | event_condition_reset | condition (=51),  flags bit5 |
| f000:02c6 | set_const_5_4 | const_5_4 |
| f000:1635 | set_scene | scene_no |
| f000:46de | scene_branch3 | - |
| f000:1269 | set_flag_358 | flag_358 |
| f000:09d2 | test_flag_358 | - |
| f000:0950 | schedule_reset | day_step |
| f000:0964 | schedule_plan | schedule, schedule_ptr |
| f000:0999 | schedule_confirm | schedule_confirmed |
| f000:1215 | clear_student_marks | student_marks |
| f000:11e3 | use_student_marks | (work 0x26a9) |
| f000:0506 | play_music_no | - |
| f000:40dc | set_gallery_flag | collection_flags |
| f000:3ab7 | draw_gallery | - |
| f000:82a9 | preserve_sound_state | sound_scratch, sound work |
| f000:0069 | title_menu | - |
