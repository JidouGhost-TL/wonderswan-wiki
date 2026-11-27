---
id: last-alive-save-map
title: "Last Alive — Save map"
sidebar_label: "Save map"
slug: /titles/last-alive-save-map
---

# Last Alive: save map

Part of [Last Alive](/titles/last-alive#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/last-alive/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/last-alive/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/last-alive/last-alive.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: bookmarked chapter (field 3), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (39 fields, 17 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 2 | magic word 1 | Fixed marker (value 0xDCA5) showing the save area is set up | u16le const | confirmed |
| cartridge EEPROM | 0x002 | 2 | magic word 2 | Second fixed marker (value 0x97FC) | u16le const | confirmed |
| cartridge EEPROM | 0x004 | 1 | bookmark present | 1 once the player used the in-game bookmark; makes the title screen offer Continue | u8 flag | confirmed |
| cartridge EEPROM | 0x005 | 2 | bookmarked chapter | Chapter (story part) the bookmark returns to; 0 in saves seen; value 14 skips saving | u16le | likely |
| cartridge EEPROM | 0x007 | 2 | bookmarked scene | Scene number inside the chapter where reading resumes; the bookmark keeps the start of the scene, not the exact text page | u16le | confirmed |
| cartridge EEPROM | 0x009 | 1 | text speed | Text speed setting: 0 fastest, 1 fast, 2 normal, 3 slow; default 2 | u8 | confirmed |
| cartridge EEPROM | 0x00a | 1 | hint system | Hint system setting: 0 ON, 1 OFF; default 1 | u8 | confirmed |
| cartridge EEPROM | 0x00b | 3 | unused | No code reads or writes these bytes; always 0 | zero | likely |
| cartridge EEPROM | 0x00e | 2 | checksum (group 0) | Sum of the seven 16-bit words before it (bytes 0x000-0x00D); every 16-byte group ends with such a word | u16le sum16 | confirmed |
| cartridge EEPROM | 0x010 | 2 | background picture | Picture number of the full-screen background at the bookmarked scene start; 0xFFFF = none | u16le | likely |
| cartridge EEPROM | 0x012 | 2 | image layer picture | Picture number of an extra image layer; 0xFFFF = none | u16le | likely |
| cartridge EEPROM | 0x014 | 2 | image layer setting | Setting that goes with the image layer picture | u16le | likely |
| cartridge EEPROM | 0x016 | 2 | character picture 1 | Picture number shown in character position 1; 0xFFFF = none | u16le | likely |
| cartridge EEPROM | 0x018 | 2 | character picture 1 position | Position value for character picture 1 | u16le | likely |
| cartridge EEPROM | 0x01a | 2 | character picture 2 | Picture number shown in character position 2; 0xFFFF = none | u16le | likely |
| cartridge EEPROM | 0x01c | 2 | character picture 2 position | Position value for character picture 2 | u16le | likely |
| cartridge EEPROM | 0x01e | 2 | checksum (group 1) | Sum of words 0x010-0x01C | u16le sum16 | confirmed |
| cartridge EEPROM | 0x020 | 14 | story variables 0-6 | Seven 16-bit story variables used by the script (set, add, test); variable 0 rises as the story advances | u16le x7 | likely |
| cartridge EEPROM | 0x02e | 2 | checksum (group 2) | Sum of words 0x020-0x02C | u16le sum16 | confirmed |
| cartridge EEPROM | 0x030 | 14 | story variables 7-13 | Seven more 16-bit story variables; all 0 in saves seen | u16le x7 | likely |
| cartridge EEPROM | 0x03e | 2 | checksum (group 3) | Sum of words 0x030-0x03C | u16le sum16 | confirmed |
| cartridge EEPROM | 0x040 | 4 | story variables 14-15 | Two more 16-bit story variables; 0 in saves seen | u16le x2 | likely |
| cartridge EEPROM | 0x044 | 10 | story variables 16-20 (route marks) | Five 16-bit story variables the title screen reads to choose menu entries and cursor (values 0, 1, 2 tested; 2 looks like route finished); all 0 in saves seen | u16le x5 | likely |
| cartridge EEPROM | 0x04e | 2 | checksum (group 4) | Sum of words 0x040-0x04C | u16le sum16 | confirmed |
| cartridge EEPROM | 0x050 | 2 | extra screen effect | Position of an extra screen-drawing routine replayed after loading; 0xFFFF = none | u16le | guessed |
| cartridge EEPROM | 0x052 | 1 | display speed value | Speed value passed to the text drawer in one display mode; set to 3 when a new game starts | u8 | guessed |
| cartridge EEPROM | 0x053 | 1 | bookmark written | Set to 1 by the bookmark command together with 0x004; nothing reads it back | u8 flag | likely |
| cartridge EEPROM | 0x054 | 2 | overlay picture count | How many entries of the overlay picture list (0x130) are in use, 0-8 | u16le | likely |
| cartridge EEPROM | 0x056 | 8 | unknown | No code references found; 0 in all saves | - | guessed |
| cartridge EEPROM | 0x05e | 2 | checksum (group 5) | Sum of words 0x050-0x05C | u16le sum16 | confirmed |
| cartridge EEPROM | 0x060 | 204 | scene log | Byte list of the scenes read so far, used by the look-back feature; checksum words at 0x06E, 0x07E, ... are skipped; a chapter change is recorded as FF, chapter, chapter, FF | u8 list | likely |
| cartridge EEPROM | 0x12c | 2 | scene log length | Number of bytes used in the scene log, counting the skipped checksum slots | u16le | likely |
| cartridge EEPROM | 0x12e | 2 | checksum (group 18) | Sum of words 0x120-0x12C | u16le sum16 | confirmed |
| cartridge EEPROM | 0x130 | 72 | overlay picture list | Up to 8 entries of 4 words (picture, x, y, flags) layered over the background; checksum slots split entries 1, 3, 5, 7 | u16le entries | likely |
| cartridge EEPROM | 0x178 | 136 | unknown (reserved) | 0 in every save seen; code reads single bytes here to preset story variables when a route starts, but no writer was found | - | guessed |
| cartridge EEPROM | 0x00e+0x10*n | 2 | checksum words | Every 16-byte group in 0x000-0x1FF ends with a 16-bit sum of its first seven words (32 groups) | u16le sum16 | confirmed |
| cartridge EEPROM | 0x200 | 512 | backup copy | Exact second copy of 0x000-0x1FF, written right after the first; used when the first copy fails its check early in the block | copy | confirmed |
| cartridge EEPROM | 0x400 | 1024 | unused | Never written; all 0 | - | confirmed |
| built-in EEPROM | 0x000 | 2048 | not used by the game | The console's own data only; the game never changes it | - | confirmed |

## Saved fields (38)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0b59-0b5a | 2 | eep_01a | - | 4 |
| 0x0b5b-0b5c | 2 | eep_01b | - | 2 |
| 0x0b5d-0b5e | 2 | sum_slot_01d | RAM copy only receives the stored group-1 sum on load (4000:9173); writer computes it (4000:909f); earlier row named it a save field | 0 |
| 0x0b5f-0b60 | 2 | eep_01f | - | 11 |
| 0x0b61-0b62 | 2 | eep_021 | - | 9 |
| 0x0b63-0b64 | 2 | eep_023 | - | 8 |
| 0x0b65-0b66 | 2 | eep_025 | - | 9 |
| 0x0b67-0b68 | 2 | eep_027 | - | 9 |
| 0x0b69-0b6a | 2 | eep_029 | - | 9 |
| 0x0b6b-0b6c | 2 | eep_02b | - | 9 |
| 0x0b6d-0b6e | 2 | sum_slot_02d | group-2 sum slot (4000:909f/4000:9173); skipped by variable handler 4000:3636; earlier row named it a save field | 0 |
| 0x0b6f-0b70 | 2 | eep_02f | - | 10 |
| 0x0bb3-0bcc | 26 | eep_074 | - | 1 |
| 0x0c09-0c18 | 16 | eep_0ca | - | 1 |
| 0x0cc3 | 1 | eep_184 | - | 1 |
| 0x0cc4 | 1 | eep_184 | - | 1 |
| 0x0cc5-0cce | 10 | eep_185 | - | 1 |
| 0x0ccf | 1 | eep_18f | - | 1 |
| 0x0cd0-0cd3 | 4 | eep_190 | - | 1 |
| 0x0cd4 | 1 | eep_194 | - | 1 |
| 0x0cd5-0cdc | 8 | eep_195 | - | 1 |
| 0x0d19-0d34 | 28 | eep_1da | - | 1 |
| 0x0b46-0b47 | 2 | cur_scene | live scene; set from branch/choice tables at 4000:391c/4000:3b6c via 4000:379e (RAM watch: 0b46&lt;-4 by 4000:37e2 at scene change); bookmark copies 0a9b at 4000:c8b0; scene-3 vs scene-4 diff | 10 |
| 0x0b44-0b45 | 2 | cur_chapter | live chapter; bookmark copies menu snapshot 0a97 at 4000:c8a8 (RAM watch); 4000:379e advances (wraps 16); loaded to 0a97 at 4000:cf3c | 8 |
| 0x0b48 | 1 | text_speed | menu 4000:c860 (Y2/Y4), cancel restore 4000:494d from 0a79; init 2 at 4000:8e80; diff test saves | 3 |
| 0x0b8f-0b90 | 2 | screen_effect_saved | copied from 0af1 by 4000:92dc | 3 |
| 0x0b3f-0b42 | 4 | save_magic | 0xDCA5,0x97FC written by 4000:8e66, checked 4000:9225 | 1 |
| 0x0b43 | 1 | bookmark_flag | const 1 at 4000:c8b8 before save (RAM watch saw the write live); read title menu 4000:cf7c,4000:d3af | 1 |
| 0x0b49 | 1 | hint_on_off | menu 4000:c860, cancel restore 4000:4951 from 0a7b; init 1 at 4000:8e7a; diff test saves | 3 |
| 0x0b4d-0b4e | 2 | sum_accum | 4000:909f accumulates the group sum here (RAM watch saw clears during bookmark); loader stores the group-0 sum here | 1 |
| 0x0b4f-0b5c | 14 | scene_screen_state | copied from 0ae3-0aef at scene start by 4000:92dc; scene-3 vs scene-4 diff (bg 0x45->0x4a, layer 3->none) | 2 |
| 0x0b5f-0b8e | 48 | story_vars | script variables 0-20 via 4000:3636 (sum slots 0b6d,0b7d skipped); presets 4000:9345 family; 0b83-0b8b tested by title menu 4000:cf39; var0 1->2 across scenes | 5 |
| 0x0b91 | 1 | display_speed_val | const 3 at new game 4000:d4a3,4000:daaf,4000:db13; read 4000:28df | 3 |
| 0x0b92 | 1 | bookmark_written | const 1 at 4000:c8be (RAM watch); no reader found | 1 |
| 0x0b93-0b94 | 2 | overlay_count_saved | copied from 0b3b by 4000:92dc | 1 |
| 0x0b9f-0c6a | 204 | scene_log | appended by 4000:4c10 (scene from 0b46, chapter marks from 0b44/0a97); scene-4 bookmark extends log by one byte | 1 |
| 0x0c6b-0c6c | 2 | scene_log_len | 4000:4c10 increments (skipping sum slots), 4000:3c34/4000:2992 decrement, 4000:3e2c restores from 0a9d; grows 3->4 in scene-4 bookmark | 4 |
| 0x0c6f-0cb6 | 72 | overlay_list_saved | copied from 0af3-0b3a by 4000:92dc | 1 |

## Game code that changes saved values (96)

| Address | Name | Updates |
|---|---|---|
| - | writes_8_vars_eep_01a_work_etc *(guessed)* | -, eep_01a_work, eep_01b_work, scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45, scratch_0d67 |
| 4000:0000 reset | reset | -, scratch_0449, scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45, scratch_0d67 |
| 4000:02e7 | set_scratch_0449_const *(guessed)* | -, scratch_0449 |
| 4000:04d4 | set_scratch_0449_const *(guessed)* | scratch_0449 |
| 4000:0642 | load_v0d69_from_rom *(guessed)* | - |
| 4000:0681 | load_v0d69_from_rom *(guessed)* | - |
| 4000:2164 | update_scratch_0d3f *(guessed)* | -, scratch_0d3f |
| 4000:218d | write_scratch_0d67 *(guessed)* | scratch_0d67 |
| 4000:2250 | modify_v097a *(guessed)* | - |
| 4000:226f | set_v098e_const *(guessed)* | - |
| 4000:22c3 | update_scratch_0d67 *(guessed)* | -, scratch_0d67 |
| 4000:231b | write_scratch_0d67 *(guessed)* | scratch_0d67 |
| 4000:23eb | add_to_scratch_0d67_etc *(guessed)* | -, scratch_0d45, scratch_0d67 |
| 4000:2992 | update_scratch_0d67 *(guessed)* | -, scratch_0d67 |
| 4000:2a6b | add_to_scratch_0d67_etc *(guessed)* | -, scratch_0d3f, scratch_0d45, scratch_0d67 |
| 4000:3636 | script_variable_op | 0b5f-0b8e |
| 4000:379e | scene_advance | 0b44, 0b46 |
| 4000:380d | add_to_v0994 *(guessed)* | - |
| 4000:3850 | copy_into_v0a38 *(guessed)* | - |
| 4000:38da | copy_into_v0a38 *(guessed)* | - |
| 4000:391c | branch_to_scene | 0b46 |
| 4000:3a1c | writes_6_vars_scratch_0d3f_etc *(guessed)* | -, scratch_0a75, scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45 |
| 4000:3b6c | choice_to_scene | 0b46 |
| 4000:3bd0 | update_scratch_0d3f_etc *(guessed)* | scratch_0a75, scratch_0d3f, scratch_0d41 |
| 4000:3c34 | add_sub_scratch_0d67_etc *(guessed)* | scratch_0a75, scratch_0d3f, scratch_0d41, scratch_0d67 |
| 4000:3e02 | update_scratch_0d3f_etc *(guessed)* | scratch_0d3f, scratch_0d41, scratch_0d43 |
| 4000:3e2c | writes_7_vars_scratch_0d67_etc *(guessed)* | -, scratch_0a75, scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45, scratch_0d67 |
| 4000:437d | add_sub_scratch_0d67_etc *(guessed)* | -, scratch_0d43, scratch_0d45, scratch_0d67 |
| 4000:44c0 | writes_6_vars_scratch_0d67_etc *(guessed)* | -, scratch_0d41, scratch_0d43, scratch_0d45, scratch_0d55, scratch_0d67 |
| 4000:481a | writes_7_vars_scratch_0d3f_etc *(guessed)* | -, scratch_0449, scratch_0a75, scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45 |
| 4000:4975 | set_scratch_0449_const *(guessed)* | scratch_0449 |
| 4000:4997 | set_scratch_0449_const *(guessed)* | scratch_0449 |
| 4000:49f4 | set_scratch_0449_const *(guessed)* | -, scratch_0449 |
| 4000:4a19 | update_scratch_0d3f_etc *(guessed)* | scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45 |
| 4000:4ac3 | screen_restore | - |
| 4000:4bce | position_snapshot | 0a97, 0a99, 0a9b, 0a9d |
| 4000:4c10 | scene_log_append | 0b9f-0c6a, 0c6b |
| 4000:4dd0 | add_sub_scratch_0d67_etc *(guessed)* | -, scratch_0d55, scratch_0d67 |
| 4000:58f2 | add_sub_scratch_0d55 *(guessed)* | -, scratch_0d55 |
| 4000:5a4b | add_to_scratch_0d55 *(guessed)* | -, scratch_0d55 |
| 4000:5bc1 | add_to_scratch_0d55 *(guessed)* | scratch_0d55 |
| 4000:5cb6 | add_to_scratch_0d55 *(guessed)* | -, scratch_0d55 |
| 4000:5e31 | copy_into_v0d53 *(guessed)* | - |
| 4000:5f18 | set_scratch_0d55_const *(guessed)* | scratch_0d55 |
| 4000:5fea | writes_6_vars_scratch_0d3f_etc *(guessed)* | -, scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45, scratch_0d55 |
| 4000:6758 | set_v0a34_const *(guessed)* | - |
| 4000:67c2 | set_scratch_0d45_const *(guessed)* | scratch_0d45 |
| 4000:67fe | add_sub_v0a34 *(guessed)* | - |
| 4000:6880 | load_scratch_0d67_from_rom *(guessed)* | -, scratch_0d67 |
| 4000:68d6 | set_clear_bits_scratch_0d45_etc *(guessed)* | -, scratch_0d45, scratch_0d55 |
| 4000:6a5c | add_to_v04b0 *(guessed)* | - |
| 4000:6c83 | add_to_v0d57 *(guessed)* | - |
| 4000:70bf | add_sub_scratch_0d55 *(guessed)* | -, scratch_0d55 |
| 4000:73bf | add_to_scratch_0d55 *(guessed)* | -, scratch_0d55 |
| 4000:751b | set_clear_bits_scratch_0d67_etc *(guessed)* | -, scratch_0d45, scratch_0d55, scratch_0d67 |
| 4000:771a | write_vc020 *(guessed)* | - |
| 4000:7942 | add_sub_scratch_0d55 *(guessed)* | -, scratch_0d55 |
| 4000:7bfa | add_to_scratch_0d55 *(guessed)* | scratch_0d55 |
| 4000:834d | write_scratch_0d67 *(guessed)* | scratch_0d67 |
| 4000:88b7 | write_scratch_0d67_etc *(guessed)* | scratch_0d43, scratch_0d67 |
| 4000:8930 | set_scratch_0d41_const *(guessed)* | scratch_0d41 |
| 4000:894f | set_scratch_0d43_const *(guessed)* | scratch_0d43 |
| 4000:89ce | set_scratch_0d41_const *(guessed)* | scratch_0d41 |
| 4000:8e66 | save_image_init | RAM 0b3f-0d3e, 0ae3-0af1 |
| 4000:8ee5 | story_vars_clear | 0b5f-0b82, 0c6b |
| 4000:8f0d | screen_state_clear | 0b4f-0b5a, 0b8f, 0b93, 0c6b, 0ae3-0af1 |
| 4000:909f | eeprom_save_write | EEPROM 0x000-0x3ff (both copies) |
| 4000:9138 | eeprom_write_word | EEPROM word |
| 4000:9173 | eeprom_save_load | RAM 0b3f-0d3e, 0b3d, 0ae3-0b3c |
| 4000:92ba | eeprom_read_word | 0d67 |
| 4000:92dc | scene_screen_snapshot | 0b4f-0b5c, 0b8f, 0b93, 0c6f-0cb6 |
| 4000:9345 | route_var_preset_0 | 0b5f-0b6b (vars 0-6), 0b6f-0b81 zeroed |
| 4000:943f | route_var_preset_1 | 0b5f-0b6b (vars 0-6), 0b6f-0b81 zeroed |
| 4000:9542 | route_var_preset_2 | 0b5f-0b6b (vars 0-6), 0b6f-0b81 zeroed |
| 4000:9645 | route_var_preset_3 | 0b5f-0b6b (vars 0-6), 0b6f-0b81 zeroed |
| 4000:9810 | display_command | 0ae3-0b3c |
| 4000:c68e | update_scratch_0d3f *(guessed)* | -, scratch_0d3f |
| 4000:c69f | load_scratch_0d67_from_rom *(guessed)* | -, scratch_0d67 |
| 4000:c6f5 | update_scratch_0d3f_etc *(guessed)* | scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45 |
| 4000:c71d | writes_7_vars_scratch_0d67_etc *(guessed)* | -, scratch_0449, scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45, scratch_0d67 |
| 4000:c7a0 | write_scratch_0d55 *(guessed)* | -, scratch_0d55 |
| 4000:c81b | write_scratch_0d67_etc *(guessed)* | -, scratch_0d55, scratch_0d67 |
| 4000:c860 | options_menu | 0b43, 0b44, 0b46, 0b48, 0b49, 0b92 |
| 4000:ca6c | modify_scratch_0d55 *(guessed)* | scratch_0d55 |
| 4000:cabe | set_scratch_0d3f_etc_const *(guessed)* | -, scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45 |
| 4000:cd8a | write_scratch_0d67_etc *(guessed)* | -, scratch_0449, scratch_0d43, scratch_0d67 |
| 4000:ceb7 | set_scratch_0449_const *(guessed)* | -, scratch_0449 |
| 4000:cee8 | set_scratch_0449_const *(guessed)* | -, scratch_0449 |
| 4000:cf19 | set_v0d6b_const *(guessed)* | - |
| 4000:cf39 | title_slot_menu | 0a97, 0a9b, 0a75 |
| 4000:d790 | set_scratch_0449_const *(guessed)* | scratch_0449 |
| 4000:d83e | set_scratch_0449_etc_const *(guessed)* | -, scratch_0449, scratch_0a75 |
| 4000:da6a | set_scratch_0a75_const *(guessed)* | -, scratch_0a75 |
| 4000:dae7 | set_scratch_0a75_const *(guessed)* | -, scratch_0a75 |
| 4000:db4b | update_scratch_0d3f_etc *(guessed)* | -, scratch_0d3f, scratch_0d41, scratch_0d43, scratch_0d45 |
| 4000:8f67 | eeprom_write_enable | - |
