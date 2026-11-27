---
id: final-fantasy-iv-save-map
title: "Final Fantasy IV — Save map"
sidebar_label: "Save map"
slug: /titles/final-fantasy-iv-save-map
---

# Final Fantasy IV: save map

Part of [Final Fantasy IV](/titles/final-fantasy-iv#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/final-fantasy-iv/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/final-fantasy-iv/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/final-fantasy-iv/final-fantasy-iv.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: play time hours (field 11), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (61 fields, 23 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 255 | work memory | Scratch memory the game changes constantly while playing; not save data | - | likely |
| cartridge SRAM | 00ff | 7937 | unused | Zero in every save seen | - | likely |
| cartridge SRAM | 2000 | 16 | signature 1 | Text FINAL FANTASY IV. If it or signature 2 is missing at power-on the whole chip is wiped to zero and both signatures plus a version tag are written again | ASCII | confirmed |
| cartridge SRAM | 2010 | 512 | palette backup | Copy of the colour palettes, taken when the field menu opens and put back when it closes. Not covered by the checksum | 512 bytes (256 x u16le colours) | confirmed |
| cartridge SRAM | 2210 | 64 | work memory | Small scratch area cleared and used by the game during play; not part of any save copy | - | likely |
| cartridge SRAM | 2250 | 2055 | save file 1 | Save file slot 1 (written at save points). Same layout as the 2055-byte game record described below for the suspend record | record (see 426c rows) | likely |
| cartridge SRAM | 2a57 | 2055 | save file 2 | Save file slot 2, same layout | record | likely |
| cartridge SRAM | 325e | 2055 | save file 3 | Save file slot 3, same layout | record | likely |
| cartridge SRAM | 3a65 | 2055 | save file 4 | Save file slot 4, same layout | record | likely |
| cartridge SRAM | 426c | 14096 | suspend record (whole) | The suspended game. Covers 426c-797b: the 2055-byte game record, then live field memory that the game keeps in the save chip, then a copy of field engine state. One checksum covers all of it | see rows below | confirmed |
| cartridge SRAM | 426c | 1 | play time minutes | Play time, minutes part (0-59) | u8 | confirmed |
| cartridge SRAM | 426d | 1 | play time hours | Play time, hours part (stops at 99) | u8 | confirmed |
| cartridge SRAM | 426e | 5 | party formation | Which character stands in each of the 5 battle positions (character number, or ff = empty). The save-file list shows the name, level and HP of the character in position 0 | u8 x5 | confirmed |
| cartridge SRAM | 4273 | 11 | game-start values | Values set when a new game starts (00 0c 00 0a 00 03 03 02 00 09 01); meaning not identified; byte +0xa is passed to a helper at load (2000:34c3) | bytes | guessed |
| cartridge SRAM | 427e | 828 | character records | 12 character records of 69 bytes each (one per playable character, by character number) | 12 x 69-byte records | confirmed |
| cartridge SRAM | 427e+n*45 | 2 | character current HP | Current HP | u16le | confirmed |
| cartridge SRAM | 427e+n*45+02 | 2 | character max HP | Maximum HP | u16le | confirmed |
| cartridge SRAM | 427e+n*45+04 | 4 | character MP | Current then maximum MP | u16le x2 | confirmed |
| cartridge SRAM | 427e+n*45+08 | 2 | character unknown | Two bytes, zero in every natural save | bytes | guessed |
| cartridge SRAM | 427e+n*45+0a | 1 | character number | The character this record belongs to (0-11) | u8 | confirmed |
| cartridge SRAM | 427e+n*45+0b | 1 | character level | Level | u8 | confirmed |
| cartridge SRAM | 427e+n*45+0c | 5 | character stats | Five base stats copied from the starting table | u8 x5 | likely |
| cartridge SRAM | 427e+n*45+11 | 17 | character battle values | Battle values filled in by the stat-calculation helpers (8000:7da0/7e79/437f); meaning not identified | bytes | guessed |
| cartridge SRAM | 427e+n*45+22 | 1 | character weapon select | Value 0/1/2: the battle code branches on it to pick which equipment word is the active weapon | u8 | likely |
| cartridge SRAM | 427e+n*45+23 | 10 | character equipment | Five equipment words copied from the starting table; the low byte of each is used as the item number by the battle code (item lookup and type checks) | u16le x5 | likely |
| cartridge SRAM | 427e+n*45+2d | 9 | character unknown | Zero in every natural save | bytes | guessed |
| cartridge SRAM | 427e+n*45+36 | 8 | character table words | Four words from a ROM table (one 8-byte row per character, written only if nonzero); meaning not identified | u16le x4 | guessed |
| cartridge SRAM | 427e+n*45+3e | 1 | character position | This character's battle position (index into the party formation) | u8 | likely |
| cartridge SRAM | 427e+n*45+3f | 4 | character experience | Experience points, capped at 9,999,999 | u32le | likely |
| cartridge SRAM | 427e+n*45+43 | 2 | character flags | Status bits; bit 0 cleared when the character leaves the party | bitflags | guessed |
| cartridge SRAM | 45ba | 104 | character names | 13 names of 8 bytes; each name is a font-page byte (02) then character codes, ended by ff. The code-to-glyph mapping is not decoded, so names are kept as raw codes | 8-byte strings, game font codes | confirmed |
| cartridge SRAM | 4622 | 1 | leader position | Which battle position is the party leader shown on the map | u8 | likely |
| cartridge SRAM | 4623 | 1 | leader character | Character number of the map leader | u8 | likely |
| cartridge SRAM | 4624 | 382 | spell lists | Lists of learned spells per spell set (lists of spell numbers, 0 = empty). Shows runs 01..18 and 19..35 in natural saves | u8 lists | guessed |
| cartridge SRAM | 47a2 | 256 | inventory | Item list, 128 entries of item number and count; new game puts fe/ff marker entries in the first two | (u8 item, u8 count) x128 | likely |
| cartridge SRAM | 48a2 | 2 | map number | Map the party is on | u16le | likely |
| cartridge SRAM | 48a4 | 2 | travel mode | How the party travels (new game = 1 walking; other values for vehicles). Reads 0 in the ship-interior suspends | u16le | guessed |
| cartridge SRAM | 48a6 | 2 | map position | Party x then y tile position on the map | u8 x2 | likely |
| cartridge SRAM | 48a8 | 18 | map return data | Values near the position that the field code reads and writes (previous map / vehicle positions); not identified | bytes | guessed |
| cartridge SRAM | 48ba | 1 | facing | Direction the leader faces | u8 | likely |
| cartridge SRAM | 48bb | 163 | other progress data | Remaining record bytes (counters, vehicle data, flags) not identified | - | guessed |
| cartridge SRAM | 495e | 1 | random seed | Index into the game's random number table; seeded from the frame counter at new game and at load | u8 | likely |
| cartridge SRAM | 495f | 4 | gil | Money, capped at 9,999,999 | u32le | confirmed |
| cartridge SRAM | 4963 | 272 | event flags | Story and event flags, one bit each, flag n at byte n/8 (runs to the end of the record) | bitflags | likely |
| cartridge SRAM | 4a73 | 8100 | current map tiles | Tile layers of the map the party is on. The game builds and changes them here in the save chip while playing (for example when a door or chest changes); not copied by the save routine but covered by the suspend checksum | tile bytes | likely |
| cartridge SRAM | 6a17 | 2 | system flags 1 | Copy of a game-wide flags word, put back on resume | u16le | confirmed |
| cartridge SRAM | 6a19 | 2 | system flags 2 | Copy of a second flags word, put back on resume | u16le | confirmed |
| cartridge SRAM | 6a1b | 8 | screen effect counters | Copy of small blink and colour counters. Written at suspend, but the resume code reads these bytes from main memory instead of the save chip, so they are not really restored | bytes | likely |
| cartridge SRAM | 6a23 | 2963 | field object backup | Copy of the field engine's object table (party sprite, people and objects on the map: position, facing), taken when the field menu opens and put back when it closes; included in the suspend checksum | object records of 64 bytes | confirmed |
| cartridge SRAM | 75b6 | 966 | field engine state | Copy of a field engine state block (RAM 2724-2ae9), written at suspend and copied back on resume; contents not identified | bytes | confirmed |
| cartridge SRAM | 797c | 16 | save file checksums | One checksum per save file (4 x 4 bytes): 32-bit sum of all 2055 bytes of that file. 00000000 = empty; set to ffffffff at power-on if it does not match | u32le x4 | confirmed |
| cartridge SRAM | 798c | 4 | suspend checksum | 32-bit sum of every byte 426c-797b. Zero = no suspended game; set to ffffffff at power-on if it does not match; cleared to zero when the game is resumed (one resume per suspend). Loading a file also clears it | u32le | confirmed |
| cartridge SRAM | 7990 | 1 | last save file | Number of the save file last written or loaded (0-3); not changed by suspend | u8 | likely |
| cartridge SRAM | 7991 | 17 | unknown | Zero in all states | - | guessed |
| cartridge SRAM | 79a2 | 1 | temporary copy flag | Set to 1 when the game makes a temporary copy of the record and field state into the suspend area without a checksum (restored by a later routine) | u8 | likely |
| cartridge SRAM | 79a3 | 1581 | unused | Zero in every save seen | - | likely |
| cartridge SRAM | 7fd0 | 5 | version tag | Text 0129 plus a zero byte, written when the chip is formatted; not checked | ASCII + zero byte | confirmed |
| cartridge SRAM | 7fd5 | 11 | unused | Zero | - | likely |
| cartridge SRAM | 7fe0 | 16 | signature 2 | Text 2001SQUARE/STING; checked together with signature 1 | ASCII | confirmed |
| cartridge SRAM | 7ff0 | 16 | unused | Zero | - | likely |
| built-in EEPROM | 0000 | 2048 | console internal memory | The console's own memory (owner name, birthday) is not used by the game: identical across boot and all suspends | - | confirmed |

## Saved fields (17)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x12000-1200f | 16 | sram_signature1 | code 2000:2f30/2f69; boot-time reads | 2000:2f69 |
| SRAM window 0x17fe0-17fef | 16 | sram_signature2 | code 2000:2f4a/2f82 | 2000:2f69 |
| SRAM window 0x17fd0-17fd4 | 5 | sram_version_tag | code 2000:2f92 | 2000:2f69 |
| SRAM window 0x12250-1426b | 8220 | sram_file_records | code 2000:33ed/3495/3249 | 2000:33ed |
| SRAM window 0x1426c-14a72 | 2055 | sram_suspend_record | code 2000:33ed slot 4; suspend diffs | 2000:33ed,2000:6fd6 |
| SRAM window 0x14a73-16a16 | 8100 | sram_map_tiles | code 7000:0362, 5000:2845 | 7000:0362,5000:2845 |
| SRAM window 0x16a17-16a1a | 4 | sram_susp_sysflags | code 2000:3447/344e, 4000:495a/4961 | 2000:33ed |
| SRAM window 0x16a1b-16a22 | 8 | sram_susp_fxcounters | code 2000:3455, 4000:4968 | 2000:33ed |
| SRAM window 0x16a23-175b5 | 2963 | sram_field_objects | code 4000:0559, 4000:05c1, 7000:0267 | 4000:0524 |
| SRAM window 0x175b6-1797b | 966 | sram_susp_field_state | code 2000:3438, 4000:4985 | 2000:33ed,2000:6fd6 |
| SRAM window 0x1797c-1798b | 16 | sram_file_sums | code 2000:3407, 2000:354b | 2000:33ed,2000:3540 |
| SRAM window 0x1798c-1798f | 4 | sram_suspend_sum | recomputed on 7 saves; code 2000:346e, 4000:49a2, 4000:440c | 2000:346e,2000:3540,4000:4948,4000:43fe |
| SRAM window 0x17990 | 1 | sram_last_file | code 2000:3420/34a0 | 2000:33ed,2000:3495 |
| SRAM window 0x179a2 | 1 | sram_tempcopy_flag | code 2000:6ff6/700a | 2000:6fd6 |
| SRAM window 0x12010-1220f | 512 | sram_palette_backup | code 4000:0568, 4000:05e9, 7000:6874/68e4 | 4000:0524,7000:686b |
| SRAM window 0x12210-1224f | 64 | sram_work_2210 | code 4000:0602 | field engine |
| SRAM window 0x10000-100fe | 255 | sram_work_lo | diffs | many |

## Game code that changes saved values (26)

| Address | Name | Updates |
|---|---|---|
| 2000:33ed | save_record(AL slot 0-3 file, 4 suspend) | sram_file_records/sram_suspend_record, sram_file_sums, sram_last_file; slot 4 also sram_susp_field_state, sram_susp_sysflags, sram_susp_fxcounters then 2000:346e |
| 2000:346e | suspend_checksum | sram_suspend_sum |
| 2000:2f30 | check_signatures_or_format | (on mismatch jumps to 2000:2f69) |
| 2000:2f69 | format_sram | whole SRAM zeroed,  signatures,  version tag |
| 2000:3540 | verify_checksums | sram_file_sums, sram_suspend_sum (set ffffffff when wrong) |
| 2000:34f2 | title_menu_slots | [02ff] count,  [02fe] bit0 files,  bit1 suspend |
| 2000:3495 | load_record(AL slot) | game_record 1c8b,  sram_last_file,  26b0/2703/2705/08e2,  2720/2722 |
| 4000:4948 | resume_suspend | 011a, 011c, 2706-270d (from main memory,  bug), 2724-2ae9, sram_suspend_sum=0 |
| 4000:43f6 | load_file_path | sram_suspend_sum=0,  rng_index+=frame counter |
| 2000:31cc | new_game_record | game_record defaults |
| 2000:3052 | build_characters | 12 char records: id,  level,  weapon sel,  HP/MP,  stats,  exp,  equip,  table words |
| 2000:3249 | file_list | (title screen text) |
| 4000:0524 | field_menu_open_stash | saved_map, saved_position, saved_facing, sram_field_objects, sram_palette_backup |
| 4000:05b6 | field_menu_close_restore | RAM 1000-1b92,  f000-f1ff,  leader,  2210 cleared |
| 5000:0174 | play_time_tick | play_minutes, play_hours |
| 2000:5621 | add_gil | gil |
| 2000:6fd6 | temp_copy_to_suspend_area | sram_suspend_record, sram_susp_field_state, sram_tempcopy_flag |
| 2000:7002 | temp_copy_restore | game_record, 2724-2ae9 |
| 2000:54eb | pick_leader | [2041] leader position (if empty),  returns char |
| 2000:55fa | party_remove | party_formation,  char +0x3e/+0x43 |
| 4000:9b19 | event_flag_set | event_flags bit |
| 4000:9b3d | event_flag_clear | event_flags bit |
| 4000:9b5e | event_flag_test | (script branch) |
| 2000:4f8a | rand_from_index | (random result) |
| 8000:88f2 | battle_weapon_pick | (active weapon choice) |
| 8000:86c2 | item_lookup | (item data pointer) |
