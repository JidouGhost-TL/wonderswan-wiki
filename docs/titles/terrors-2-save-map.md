---
id: terrors-2-save-map
title: "Terrors 2 — Save map"
sidebar_label: "Save map"
slug: /titles/terrors-2-save-map
---

# Terrors 2: save map

Part of [Terrors 2](/titles/terrors-2#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/terrors-2/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/terrors-2/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/terrors-2/terrors-2.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: chapter (field 2), 0 to 12, only with a later build (not released yet). Give it as `--value` `12`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (38 fields, 24 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 0x4 | magic | Save signature F1 A1 12 5F; the game ignores the save unless it is present | u16le x2 (0xA1F1,0x5F12) | confirmed |
| cartridge EEPROM | 0x004 | 0x1 | bookmark present | 1 once a bookmark has been made; makes the title menu show the continue option with the cursor already on it | u8 | confirmed |
| cartridge EEPROM | 0x005 | 0x2 | chapter | Story chapter (script block 0-13) of the bookmarked page; the four title-menu stories start at chapters 0, 3, 9 and 12 | u16le | confirmed |
| cartridge EEPROM | 0x007 | 0x2 | scene | Scene number inside the chapter of the bookmarked page | u16le | confirmed |
| cartridge EEPROM | 0x009 | 0x1 | text speed | Text speed option, 0-3 (0 fastest, 2 normal, 3 slow) | u8 | confirmed |
| cartridge EEPROM | 0x00A | 0x1 | one hand mode | One-hand mode option: 0 = on, 1 = off (default 1) | u8 | confirmed |
| cartridge EEPROM | 0x00B | 0x1 | extra menu unlocked | When 1 the title menu shows an extra selectable story item instead of a locked one | u8 flag | likely |
| cartridge EEPROM | 0x00C | 0x2 | reserved 00c | Unused padding, 0 in every bookmark | u16le | likely |
| cartridge EEPROM | 0x00E | 0x2 | check group 00 | Check word for bytes 0x00-0x0D | u16le sum of the 7 data words | confirmed |
| cartridge EEPROM | 0x010 | 0x2 | background picture | Background photo shown at the bookmark (FFFF = none); redrawn on resume | u16le id | confirmed |
| cartridge EEPROM | 0x012 | 0x4 | picture layer 1 | First extra picture layer at the bookmark: picture id (FFFF = none) plus a parameter | u16le id, u16le param | likely |
| cartridge EEPROM | 0x016 | 0x4 | picture layer 2 | Second extra picture layer: picture id (FFFF = none) plus a parameter | u16le id, u16le param | likely |
| cartridge EEPROM | 0x01A | 0x4 | picture layer 3 | Third extra picture layer: picture id (FFFF = none) plus a parameter | u16le id, u16le param | likely |
| cartridge EEPROM | 0x01E | 0x2 | check group 01 | Check word for bytes 0x10-0x1D | u16le sum | confirmed |
| cartridge EEPROM | 0x020 | 0xE | story vars 0 6 | Story variables 0-6 (counters/flags the script adds to, subtracts from, assigns and tests); cleared when a new story starts | u16le x7 | confirmed |
| cartridge EEPROM | 0x02E | 0x2 | check group 02 | Check word for bytes 0x20-0x2D | u16le sum | confirmed |
| cartridge EEPROM | 0x030 | 0xE | story vars 7 13 | Story variables 7-13; cleared when a new story starts | u16le x7 | confirmed |
| cartridge EEPROM | 0x03E | 0x2 | check group 03 | Check word for bytes 0x30-0x3D | u16le sum | confirmed |
| cartridge EEPROM | 0x040 | 0x4 | story vars 14 15 | Story variables 14-15; cleared at a new story; variable 15 is set from a slow system timer each time a story is started or resumed | u16le x2 | likely |
| cartridge EEPROM | 0x044 | 0xA | story vars 16 20 | Story variables 16-20; NOT cleared by a new story, so they carry over between playthroughs; variables 17, 18, 19 bias how variables 0-2 are tested in the first, second and third story | u16le x5 | likely |
| cartridge EEPROM | 0x04E | 0x2 | check group 04 | Check word for bytes 0x40-0x4D | u16le sum | confirmed |
| cartridge EEPROM | 0x050 | 0x2 | resume script | Script routine to rerun when the bookmark is resumed (FFFF = none) | u16le code address | likely |
| cartridge EEPROM | 0x052 | 0x1 | text delay base | Base character delay (always 3); combined with the text speed into the actual typing delay | u8 | confirmed |
| cartridge EEPROM | 0x053 | 0x1 | bookmarked once | Set to 1 by every bookmark | u8 flag | likely |
| cartridge EEPROM | 0x054 | 0x2 | sprite count | Number of overlay/sprite records in use at the bookmark (0-8) | u16le | likely |
| cartridge EEPROM | 0x056 | 0x8 | reserved 056 | Unused padding, 0 in every bookmark | 8 bytes | likely |
| cartridge EEPROM | 0x05E | 0x2 | check group 05 | Check word for bytes 0x50-0x5D | u16le sum | confirmed |
| cartridge EEPROM | 0x060 | 0xC0 | scene history | Read-back log of visited scenes, one byte per scene (14 data bytes per 16-byte group; the 2 check bytes of each group are skipped). The log is used to step back to earlier pages | u8 per entry | confirmed |
| cartridge EEPROM | 0x120 | 0xC | history tail | Last 12 history bytes (entries 192-203); still zero in every bookmark seen | bytes | confirmed |
| cartridge EEPROM | 0x12C | 0x2 | history length | Write position in the scene history (raw bytes including skipped check slots) | u16le | confirmed |
| cartridge EEPROM | 0x12E | 0x2 | check group 12 | Check word for bytes 0x120-0x12D (it only equals the history length while the history tail is zero) | u16le sum | confirmed |
| cartridge EEPROM | 0x130 | 0x40 | sprite data | Picture-overlay records, 4 words each (draw arguments: id, mode, position, flags); only the first sprite_count are live, the rest is leftover | u16le x4 per record, check words skipped | likely |
| cartridge EEPROM | 0x170 | 0x8 | sprite tail | Last 4 overlay data words (record 7) | u16le x4 | likely |
| cartridge EEPROM | 0x178 | 0x6 | reserved 178 | Unused trailing padding, 0 in every bookmark | 6 bytes | likely |
| cartridge EEPROM | 0x17E | 0x2 | check group 17 | Check word for bytes 0x170-0x17D | u16le sum | confirmed |
| cartridge EEPROM | 0x180 | 0x180 | backup copy | Second, identical copy of bytes 0x000-0x17F with its own check words; read only when the first copy fails a check in bytes 0x000-0x14F | same as first copy | confirmed |
| cartridge EEPROM | 0x300 | 0x500 | unused | Not used (zero in every bookmark) | - | confirmed |
| built-in EEPROM | 0x000 | 0x800 | not used | The game does not use the console internal memory for its save | - | confirmed |

## Saved fields (28)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0bb6-0d35 | 384 | save_image | code 4000:8f18/8fec | 4000:8fec,4000:8e06 |
| 0x0bb6 | 4 | save_magic | code 4000:8e06,4000:909e | 4000:8e06 |
| 0x0bba | 1 | bookmark_present | code 4000:d2e2, diff blank vs bookmark | 4000:d294 |
| 0x0bbb | 2 | cur_chapter | code | 4000:d294,4000:e1aa,4000:390d,4000:3fa3,4000:21e7,4000:49cd |
| 0x0bbd | 2 | cur_scene | code; diff across bookmarks | 4000:d294,4000:390d,4000:3a8b,4000:3cdb,4000:3fa3,4000:49cd,4000:e1aa |
| 0x0bbf | 1 | opt_text_speed | code 4000:d294; diff across option-change bookmarks | 4000:d294,4000:8e06,4000:49cd |
| 0x0bc0 | 1 | opt_one_hand | code 4000:d294; diff across option-change bookmarks | 4000:d294,4000:8e06,4000:49cd |
| 0x0bc1 | 1 | extra_menu_unlocked | code 4000:d813; full-program scan: no writer | (none in ROM; zeroed by 4000:8e06) |
| 0x0bc2 | 2 | reserved_00c | no code reference in full-program scan; 0 in all saves | 4000:8e06 (zero) |
| 0x0bc4 | 2 | writer_sum_scratch | code 4000:8f18 (resets to 0 per group) | 4000:8f18 |
| 0x0bc6 | 2 | save_bg_picture | code 4000:9155 | 4000:9155,4000:8e06,4000:8ead |
| 0x0bc8 | 12 | save_picture_layers | code 4000:9155 | 4000:9155,4000:8e06,4000:8ead |
| 0x0bd6 | 14 | story_vars_a | code 4000:3670; diff while reading on | 4000:3670,4000:8e85 |
| 0x0be6 | 14 | story_vars_b | code 4000:3670 | 4000:3670,4000:8e85 |
| 0x0bf6 | 14 | story_vars_c | code 4000:3670,4000:e20b,4000:db76 | 4000:3670,4000:8e85,4000:e1aa,4000:d949 |
| 0x0bfc | 2 | story_var_17 | code 4000:3670 test path | 4000:3670 |
| 0x0bfe | 2 | story_var_18 | code 4000:3670 test path | 4000:3670 |
| 0x0c00 | 2 | story_var_19 | code 4000:3670 test path | 4000:3670 |
| 0x0c06 | 2 | save_resume_script | code 4000:9155 | 4000:9155,4000:8e06,4000:8ead |
| 0x0c08 | 1 | text_delay_base | code 4000:e1ed set, 4000:2853 use, 4000:2884 timing | 4000:e1aa |
| 0x0c09 | 1 | bookmarked_once | code 4000:d2e8 | 4000:d294 |
| 0x0c0a | 2 | save_sprite_count | code 4000:91af | 4000:9155,4000:8ead |
| 0x0c0c | 8 | reserved_056 | no code reference in full-program scan; 0 in all saves | 4000:8e06 (zero) |
| 0x0c16 | 204 | scene_history | code 4000:4e5c; diff across bookmarks | 4000:4e5c |
| 0x0ce2 | 2 | history_pos | code; diff | 4000:4e5c,4000:3fa3,4000:2906,4000:3da3,4000:8e85,4000:8ead |
| 0x0ce4 | 2 | check_slot_12 | no direct reference (writer computes, append skips); recomputed | (checksum) |
| 0x0ce6 | 72 | save_sprite_records | code 4000:9155 | 4000:9155 |
| 0x0d2e | 6 | reserved_178 | no code reference in full-program scan; 0 in all saves | 4000:8e06 (zero) |

## Game code that changes saved values (33)

| Address | Name | Updates |
|---|---|---|
| 4000:0468 | boot_entry | (eeprom enable,  load,  title) |
| 4000:8f18 | eeprom_save_write | EEPROM 0x000-0x2ff |
| 4000:8fb1 | eeprom_write_word | EEPROM word |
| 4000:8f06 | eeprom_write_enable | EEPROM control |
| 4000:8fec | eeprom_save_load | save_image 0bb6,  0bb4,  0b5a-0b68,  0b6a,  0bb2 |
| 4000:9133 | eeprom_read_word | 0d5e |
| 4000:8e06 | save_image_init | save_image (zero,  defaults,  magic) |
| 4000:8e85 | new_story_clear_vars | 0bd6-0bf9,  0ce2 |
| 4000:8ead | new_story_clear_pictures | 0ce2, 0c0a, 0bc6-0bd0, 0c06, 0b5a-0b68 |
| 4000:e1aa | start_new_story | 0bbb, 0bbd, 0c08, 0bf8 |
| 4000:d294 | pause_menu_bookmark | 0bba, 0bbb, 0bbd, 0c09, 0bbf, 0bc0 then calls 8f18 |
| 4000:9155 | pictures_to_save_image | 0bc6-0bd2, 0c06, 0ce6, 0c0a |
| 4000:4e1a | snapshot_shown_page | 0b0e, 0b10, 0b12, 0b14 |
| 4000:4e5c | history_append | 0c16[], 0ce2 |
| 4000:3670 | script_var_op | 0bd6[], 0be6[], 0bf6[] |
| 4000:386a | script_var_alu | 0d60 |
| 4000:390d | goto_scene | 0bbd, 0bbb |
| 4000:3fa3 | history_step_back | 0bbb, 0bbd, 0ce2 |
| 4000:91da | script_picture_ops | 0b5a, 0b5c-0b66, 0b68, 0b6a[], 0bb2 |
| 4000:69a0 | picture_draw_dispatch | screen |
| 4000:4c8d | resume_redraw | screen |
| 4000:4bc7 | clear_picture_layers | screen |
| 4000:d76f | title_menu_build | 0aec, 0af6, 0af8 |
| 4000:d949 | title_menu | 0b0e, 0b12, 0bf8 |
| 4000:225a | story_entry | 0bbb, 0bbd, history or redraw |
| 4000:237f | text_engine | 0aad char, 0x974 delay via 2884 |
| 4000:2884 | text_timing_apply | 0x974 delay, 0x972 state |
| 4000:0785 | sys_timer_tick | 0aa5, 0aa7 |
| 4000:e47f | sys_value_load | 0aa5, 0aa7 |
| 4000:21e7 | chapter_table_load | 0bbb (clamp), 096e |
| 4000:49cd | pause_menu_host | 0bbf, 0bc0 (via d294) |
| 4000:e22d | menu_row_draw | screen |
| 4000:02c5 | boot_init | 0aa5 (=0) and more |
