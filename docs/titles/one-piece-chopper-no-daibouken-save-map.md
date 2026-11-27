---
id: one-piece-chopper-no-daibouken-save-map
title: "One Piece: Chopper no Daibouken — Save map"
sidebar_label: "Save map"
slug: /titles/one-piece-chopper-no-daibouken-save-map
---

# One Piece: Chopper no Daibouken: save map

Part of [One Piece: Chopper no Daibouken](/titles/one-piece-chopper-no-daibouken#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/one-piece-chopper-no-daibouken/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/one-piece-chopper-no-daibouken/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/one-piece-chopper-no-daibouken/one-piece-chopper-no-daibouken.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (73 fields, 23 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x10 | unused head | Not used; stays zero | - | confirmed |
| cartridge SRAM | 0x0010 | 0x6b7 | slots 0 2 | Three player save files (files 1-3 on the load screen), 0x23D bytes each at 0x0010, 0x024D, 0x048A; same record layout as below. Empty (all zero) in the verified save | struct[3] | confirmed |
| cartridge SRAM | 0x06c7 | 0x23d | slot 3 suspend | Suspend file. The rows below give the record layout using this copy | struct | confirmed |
| cartridge SRAM | 0x0904 | 0x23d | slot 4 checkpoint | Automatic checkpoint record, rewritten by the game itself at story events and area changes. Never shown to the player; suspend copies it into slot 3 | struct | confirmed |
| cartridge SRAM | 0x0b41 | 0xb31 | backups | Backup copy of slots 0-4 (slot n at 0x0B41 + n*0x23D). Written right after the main copy; read only if the main copy fails its check | struct[5] | confirmed |
| cartridge SRAM | 0x1672 | 0x2 | last slot | Number of the slot written most recently (0-4). Used at power-on to preload the last file when files 1-3 exist | u16le | confirmed |
| cartridge SRAM | 0x1674 | 0x698c | unused tail | Not used; stays zero | - | confirmed |
| cartridge SRAM | 0x06c7 | 0x20 | rec+0x000 magic | Text "WscActRpgChopperAdventure2003^^;" marks a valid record; written last, so an interrupted save stays invalid | ascii | confirmed |
| cartridge SRAM | 0x06e7 | 0x2 | rec+0x020 checksum | 16-bit sum of the record bytes from rec+0x22 to rec+0x23C (0x21B bytes) | u16le | confirmed |
| cartridge SRAM | 0x06e9 | 0x4 | rec+0x022 play time | Play time in frames (75 per second), capped just under 99:59:59; 14952 frames = 3 min 19 s | u32le | confirmed |
| cartridge SRAM | 0x06ed | 0x1 | rec+0x026 file icons | Six progress marks on the file screen: chapter-table row bits (chapters 0-10), one more mark lighting up as the story advances; exact pictures not identified | bitflags | likely |
| cartridge SRAM | 0x06ee | 0x1 | rec+0x027 level copy | Chopper level, copy for the file screen | u8 | confirmed |
| cartridge SRAM | 0x06ef | 0x2 | rec+0x028 hp copy | Current HP, copy for the file screen | u16le | confirmed |
| cartridge SRAM | 0x06f1 | 0x2 | rec+0x02a max hp copy | Maximum HP, copy for the file screen | u16le | confirmed |
| cartridge SRAM | 0x06f3 | 0x4 | rec+0x02c money copy | Money (berries), copy for the file screen | u32le | confirmed |
| cartridge SRAM | 0x06f7 | 0x2 | rec+0x030 base max hp | Base maximum HP: grown at level-up (cap 9999) and copied to max HP by the stat recalc | u16le | confirmed |
| cartridge SRAM | 0x06f9 | 0x1 | rec+0x032 level | Chopper level (cap 99) | u8 | confirmed |
| cartridge SRAM | 0x06fa | 0x3 | rec+0x033 trained stats | Trained stamina, strength, speed (体力, 筋力, 速さ); raised at level-up within caps | u8 x3 | likely |
| cartridge SRAM | 0x06fd | 0x2 | rec+0x036 status flags | Status bits; bit 0 set/cleared by one routine | bitflags | guessed |
| cartridge SRAM | 0x06ff | 0x2 | rec+0x038 hp | Current HP | u16le | confirmed |
| cartridge SRAM | 0x0701 | 0x2 | rec+0x03a counters a | Two counter bytes, cleared at new game | bytes | guessed |
| cartridge SRAM | 0x0703 | 0x1 | rec+0x03c form mode | Battle-form index selecting a stat multiplier in the recalc | u8 | likely |
| cartridge SRAM | 0x0704 | 0x1 | rec+0x03d counter 43d | One counter byte, cleared at new game | u8 | guessed |
| cartridge SRAM | 0x0705 | 0x4 | rec+0x03e counters b | Two counter words, cleared at new game | u16le x2 | guessed |
| cartridge SRAM | 0x0709 | 0x2 | rec+0x042 form enable | Nonzero enables the form stat multiplier | u16le | likely |
| cartridge SRAM | 0x070b | 0x2 | rec+0x044 counter 444 | One counter word, cleared at new game | u16le | guessed |
| cartridge SRAM | 0x070d | 0x2 | rec+0x046 max hp | Maximum HP (recomputed from base max HP) | u16le | confirmed |
| cartridge SRAM | 0x070f | 0x3 | rec+0x048 effective stats | Effective stamina, strength, speed = trained stats plus equipment/food bonuses, recomputed | u8 x3 | likely |
| cartridge SRAM | 0x0712 | 0x1 | rec+0x04b rp | RP gauge, 0-100 | u8 | confirmed |
| cartridge SRAM | 0x0713 | 0x2 | rec+0x04c exp | Experience points; next level at level*20+100, then reset | u16le | confirmed |
| cartridge SRAM | 0x0715 | 0x4 | rec+0x04e money | Money (berries) | u32le | confirmed |
| cartridge SRAM | 0x0719 | 0x4 | rec+0x052 words 452 | Two words cleared at new game; meaning not identified | u16le x2 | unknown |
| cartridge SRAM | 0x071d | 0x60 | rec+0x056 items | 32 item entries of 3 bytes: item id (0xFF = empty), count, 1 byte not set by the game | struct[32] | likely |
| cartridge SRAM | 0x077d | 0x2 | rec+0x0b6 item count | Cleared at new game; probably the number of items held | u16le | guessed |
| cartridge SRAM | 0x077f | 0xc | rec+0x0b8 equipment | Twelve bytes set to 0xFF (empty) at new game, in groups of 4,4,4; probably equipped items | u8 x12 | guessed |
| cartridge SRAM | 0x078b | 0x2 | rec+0x0c4 pad 4c4 | Word cleared at new game; no code reference found | u16le | unknown |
| cartridge SRAM | 0x078d | 0x1 | rec+0x0c6 bonus stamina value | Stamina bonus added to effective stats when its flag is set | u8 | likely |
| cartridge SRAM | 0x078e | 0x1 | rec+0x0c7 unk 4c7 | Byte cleared at new game; meaning not identified | u8 | unknown |
| cartridge SRAM | 0x078f | 0x2 | rec+0x0c8 bonus stamina flag | Nonzero applies the stamina bonus | u16le | likely |
| cartridge SRAM | 0x0791 | 0x1 | rec+0x0ca bonus strength value | Strength bonus added to effective stats when its flag is set | u8 | likely |
| cartridge SRAM | 0x0792 | 0x1 | rec+0x0cb unk 4cb | Byte cleared at new game; meaning not identified | u8 | unknown |
| cartridge SRAM | 0x0793 | 0x2 | rec+0x0cc bonus strength flag | Nonzero applies the strength bonus | u16le | likely |
| cartridge SRAM | 0x0795 | 0x1 | rec+0x0ce bonus speed value | Speed bonus added to effective stats when its flag is set | u8 | likely |
| cartridge SRAM | 0x0796 | 0x1 | rec+0x0cf unk 4cf | Byte cleared at new game; meaning not identified | u8 | unknown |
| cartridge SRAM | 0x0797 | 0x2 | rec+0x0d0 bonus speed flag | Nonzero applies the speed bonus | u16le | likely |
| cartridge SRAM | 0x0799 | 0x2 | rec+0x0d2 bonus 3 flags | Bits 0/1/2 add +3 to effective stamina/strength/speed; cleared on floor changes | bitflags | likely |
| cartridge SRAM | 0x079b | 0x4 | rec+0x0d4 unk 4d4 | Two words cleared at new game; meaning not identified | u16le x2 | unknown |
| cartridge SRAM | 0x079f | 0x2 | rec+0x0d8 bonus indexed flag | Nonzero adds +1 to one effective stat picked by the target byte | u16le | likely |
| cartridge SRAM | 0x07a1 | 0x4 | rec+0x0da unk 4da | Two words cleared at new game; meaning not identified | u16le x2 | unknown |
| cartridge SRAM | 0x07a5 | 0x2 | rec+0x0de bonus5 stamina flag | Nonzero adds +5 to effective stamina | u16le | likely |
| cartridge SRAM | 0x07a7 | 0x2 | rec+0x0e0 bonus5 strength flag | Nonzero adds +5 to effective strength | u16le | likely |
| cartridge SRAM | 0x07a9 | 0x2 | rec+0x0e2 bonus5 speed flag | Nonzero adds +5 to effective speed | u16le | likely |
| cartridge SRAM | 0x07ab | 0x4 | rec+0x0e4 unk 4e4 | Two words cleared at new game; meaning not identified | u16le x2 | unknown |
| cartridge SRAM | 0x07af | 0x2 | rec+0x0e8 scale34 flag | Nonzero scales all effective stats to 3/4 | u16le | likely |
| cartridge SRAM | 0x07b1 | 0x1 | rec+0x0ea bonus indexed target | Which effective stat the indexed +1 hits (0-2) | u8 | likely |
| cartridge SRAM | 0x07b2 | 0x2 | rec+0x0eb descend flags | Floor-change flags: bit 1 blocks the automatic step down; high nibble picks the entry direction in one area | bitflags | likely |
| cartridge SRAM | 0x07b4 | 0x1 | rec+0x0ed resume marker | Resume marker, 0xFF; on loading a suspend file it is copied (FF to 0) into a work variable | u8 | likely |
| cartridge SRAM | 0x07b5 | 0x1 | rec+0x0ee pad 4ee | Not set by the game (left-over memory value) | - | guessed |
| cartridge SRAM | 0x07b6 | 0x2 | rec+0x0ef area | Current area number (0 = the starting grassland) | u16le | likely |
| cartridge SRAM | 0x07b8 | 0x2 | rec+0x0f1 floor | Current floor number (2 = second floor) | u16le | likely |
| cartridge SRAM | 0x07ba | 0x1 | rec+0x0f3 entry dir | Entry direction, 0-3, picked when stepping to a new floor | u8 | likely |
| cartridge SRAM | 0x07bb | 0x3 | rec+0x0f4 unk 4f4 | Three bytes set to 0xFF at new game; meaning not identified | u8 x3 | guessed |
| cartridge SRAM | 0x07be | 0x4 | rec+0x0f7 unk 4f7 | Two words cleared at new game; meaning not identified | u16le x2 | unknown |
| cartridge SRAM | 0x07c2 | 0x2c | rec+0x0fb unk 4fb | 44 bytes cleared at new game; meaning not identified | bytes | unknown |
| cartridge SRAM | 0x07ee | 0x4 | rec+0x127 play time2 | Play time in frames (same value as the header copy) | u32le | confirmed |
| cartridge SRAM | 0x07f2 | 0xc8 | rec+0x12b storage | 100 entries of 2 bytes (id 0xFF = empty, count); probably item storage | struct[100] | guessed |
| cartridge SRAM | 0x08ba | 0x4 | rec+0x1f3 unk 5f3 | Two words cleared at new game; meaning not identified | u16le x2 | unknown |
| cartridge SRAM | 0x08be | 0x4 | rec+0x1f7 pad 5f7 | Not set by the game (left-over memory value 0xAD) | - | guessed |
| cartridge SRAM | 0x08c2 | 0x20 | rec+0x1fb event flags | 256 story event flags, one bit each (flags 102-104 set here, one of them during the checkpoint story scene) | bitflags | likely |
| cartridge SRAM | 0x08e2 | 0x2 | rec+0x21b story word | Story progress word; 1 here | u16le | guessed |
| cartridge SRAM | 0x08e4 | 0x2 | rec+0x21d chapter | Story chapter number 0-10, picks the file-screen marks row | u16le | likely |
| cartridge SRAM | 0x08e6 | 0x1c | rec+0x21f story vars | Other story variables (one set to 1 by the checkpoint story scene) | bytes | guessed |
| cartridge SRAM | 0x0902 | 0x2 | rec+0x23b text speed | Message speed setting (0 slow, 1 normal, 2 fast) | u16le | confirmed |

## Saved fields (5)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10010-106c6 | 0x6b7 | sram_slots_0_2 | code a000:0088 via slot table a000:0020; file list a000:02e6; empty in verified save | a000:00c0 |
| SRAM window 0x106c7-10903 | 0x23d | sram_slot3_suspend | code a000:4740; written by suspend-yes; recomputed sum 0xb0b3 | a000:00c0 |
| SRAM window 0x10904-10b40 | 0x23d | sram_slot4_checkpoint | code 9000:0a02,f000:5077; written during story scene; recomputed sum | a000:00c0 |
| SRAM window 0x10b41-11671 | 0xb31 | sram_slot_backups | code a000:0088 (second call); identical to main | a000:00c0 |
| SRAM window 0x11672 | 2 | sram_last_slot | code a000:031f writes, a000:0337 reads; checkpoint image 4, suspend image 3 | a000:031f |

## Game code that changes saved values (41)

| Address | Name | Updates |
|---|---|---|
| a000:0088 | save_slot | sram_slots_*, sram_slot_backups, sram_last_slot |
| a000:0048 | copy_ram_to_sram | one record region |
| a000:0068 | copy_sram_to_ram | RAM region |
| a000:00c0 | pack_record | one SRAM record |
| a000:0138 | pack_file_header | rec+0x22..0x2f |
| a000:0230 | record_sum16 | - |
| a000:0244 | check_magic | - |
| a000:0176 | load_slot | RAM blocks |
| a000:01ba | unpack_record | ram 0430-05fa, 03e0-041f, 03dc |
| a000:0260 | read_file_header | caller buffer (14 bytes) |
| a000:02aa | read_record_header | caller buffer (14 bytes) |
| a000:02e6 | list_files | file-screen info for slots 0-2 |
| a000:031f | store_last_slot | sram_last_slot |
| a000:0337 | read_last_slot | - |
| a000:0346 | clear_slot | rec+0x0f of main and backup |
| a000:0375 | invalidate_record | rec+0x0f |
| a000:46fd | settings_store_text_speed | ram_text_speed |
| a000:472f | suspend_command | sram_slot3_suspend |
| a000:4789 | save_menu_command | sram_slots_0_2 |
| a000:4791 | save_slot_call | (same as a000:0088) |
| 9000:0a00 | checkpoint_on_map_change_a | sram_slot4_checkpoint |
| f000:5020 | checkpoint_on_map_change_b | sram_slot4_checkpoint; ram 04d2, 04f1, 04f3, 04eb |
| e000:0000 | map_loader | loaded map |
| f000:8714 | title_save_probe | menu flags (1 files,  2 suspend) |
| f000:6a8a | resume_suspend | ram 0430-05fa (via load 3),  ram 0420 |
| f000:5cf0 | new_game_init | ram 03dc, 03e0-042f, 04ed-0526, 0527, 052b, 05f3 |
| a000:8ad0 | new_player_init | ram 0430-04c3 |
| f000:5db9 | storage_init_loop | ram 052b-05f2 |
| f000:8bfb | play_timer_tick | ram_play_frames |
| f000:6556 | file_icon_bits | header rec+0x26 |
| f000:3a26 | test_flag | - |
| a000:92ae | exp_needed | - |
| a000:92c2 | exp_add | ram_exp; (level-up) |
| a000:92f7 | level_up | ram 0430, 0432, 0433-0435 |
| f000:39e8 | advance_rng | ram_rng_state |
| a000:91cf | hp_add | ram_hp |
| a000:91ec | hp_sub | ram_hp |
| a000:9203 | rp_add | ram_rp |
| a000:921b | rp_sub | ram_rp |
| a000:9231 | rp_zero | ram_rp |
| a000:8f1d | recalc_stats | ram_max_hp,  ram_effective_stats |
