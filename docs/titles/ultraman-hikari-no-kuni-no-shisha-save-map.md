---
id: ultraman-hikari-no-kuni-no-shisha-save-map
title: "Ultraman: Hikari no Kuni no Shisha — Save map"
sidebar_label: "Save map"
slug: /titles/ultraman-hikari-no-kuni-no-shisha-save-map
---

# Ultraman: Hikari no Kuni no Shisha: save map

Part of [Ultraman: Hikari no Kuni no Shisha](/titles/ultraman-hikari-no-kuni-no-shisha#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/ultraman-hikari-no-kuni-no-shisha/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/ultraman-hikari-no-kuni-no-shisha/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/ultraman-hikari-no-kuni-no-shisha/ultraman-hikari-no-kuni-no-shisha.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (29 fields, 24 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| sram | 0x0000 | 16482 | unknown (not save data) | Working memory used by the game while running; it also keeps its working copies of the saved records here (settings 0x4027, story 0x4031, training 0x4052). Not read back as a save. | - | confirmed |
| sram | 0x4062 | 2 | settings block checksum | Check value of the 10 setting bytes: low byte is the 8-bit sum, high byte is the XOR of all bytes | u16le (sum8 \| xor8&lt;&lt;8) | confirmed |
| sram | 0x4064 | 2 | settings block marker | Fixed letters 'UM'; a copy counts as present only when these match | ascii | confirmed |
| sram | 0x4066 | 1 | right button upper action | Which action the upper-right button does: 0 = punch, 1 = kick | u8 (0/1) | confirmed |
| sram | 0x4067 | 1 | right button lower action | Which action the lower-right button does: 0 = punch, 1 = kick | u8 (0/1) | confirmed |
| sram | 0x4068 | 4 | upper-left button group | Special-move buttons by default (values 2,3,4,5); the menu row special&lt;->move swaps this group with 0x406C | u8 x4 | confirmed |
| sram | 0x406C | 4 | lower-left button group | Move buttons by default (values 6,7,8,9); swapped with 0x4068 by the same menu row | u8 x4 | confirmed |
| sram | 0x4070 | 14 | settings block copy | Second copy of 0x4062-0x406F (checksum, marker, data); if one copy is damaged the game restores it from the other | same as 0x4062 | confirmed |
| sram | 0x407E | 2 | story block checksum | Check value of the 33 story bytes 0x4082-0x40A2: low byte is the 8-bit sum, high byte is the XOR | u16le (sum8 \| xor8&lt;&lt;8) | confirmed |
| sram | 0x4080 | 2 | story block marker | Fixed letters 'UM' | ascii | confirmed |
| sram | 0x4082 | 1 | play level setting | Play level chosen in Option > Play Level: 0 = Kids, 1 = Normal, 2 = Hard. A new story game starts at this level | u8 | confirmed |
| sram | 0x4083 | 1 | saved story play level | Play level of the story run that was saved, same 0/1/2 coding; restored on Continue | u8 | confirmed |
| sram | 0x4084 | 1 | story continue stage | Stage the story continues from; 0 means no story save, so Continue is not offered | u8 | confirmed |
| sram | 0x4085 | 1 | game cleared flag | Set to 1 once the story has been finished (on any level except Kids) | u8 (0/1) | likely |
| sram | 0x4086 | 15 | stages reached | One flag per stage (byte 0 = stage 0 ... byte 14); 1 means the stage was reached/opened. Stages 0 and 1 start opened | u8 flags x15 | confirmed |
| sram | 0x4095 | 14 | per-stage event flags | One flag per stage (byte 0 = stage 0 ... byte 13); 1 means the stage scene was already shown, so it is skipped on replay | u8 flags x14 | confirmed |
| sram | 0x40A3 | 37 | story block copy | Second copy of 0x407E-0x40A2 | same as 0x407E | confirmed |
| sram | 0x40C8 | 2 | training slot 1 checksum | Check value of the 16 slot bytes: low byte is the 8-bit sum, high byte is the XOR | u16le (sum8 \| xor8&lt;&lt;8) | confirmed |
| sram | 0x40CA | 2 | training slot 1 marker | 'UM' when the slot holds data; an empty slot shows NO DATA | ascii | confirmed |
| sram | 0x40CC | 1 | training slot 1 character | Which character is being trained (0 = Ultraman) | u8 | likely |
| sram | 0x40CD | 5 | training slot 1 skill levels | Levels of Punch, Kick, Defence, Special, Energy in that order; all start at 1 | u8 x5 | confirmed |
| sram | 0x40D2 | 10 | training slot 1 experience | Experience points of Punch, Kick, Defence, Special, Energy in that order | u16le x5 | confirmed |
| sram | 0x40DC | 20 | training slot 1 copy | Second copy of 0x40C8-0x40DB | same as 0x40C8 | confirmed |
| sram | 0x40F0 | 20 | training slot 2 | Same layout as training slot 1 (checksum, 'UM', character, 5 levels, 5 experience values) | as slot 1 | confirmed |
| sram | 0x4104 | 20 | training slot 2 copy | Second copy of 0x40F0-0x4103 | as slot 1 | confirmed |
| sram | 0x4118 | 20 | training slot 3 | Same layout as training slot 1 | as slot 1 | likely |
| sram | 0x412C | 20 | training slot 3 copy | Second copy of 0x4118-0x412B | as slot 1 | likely |
| sram | 0x4140 | 16064 | unknown (not save data) | Working memory used while the game runs | - | likely |
| ieep | 0x0000 | 2048 | unknown (not used by the game) | Console's own internal memory; this game does not save here | - | confirmed |

## Saved fields (10)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x14062-1406f | 14 | sav_settings_a | code e000:0fa9 writes hdr+data; e000:0f1b validates; a test save ck 012d both copies | e000:0fa9 via e000:112a |
| SRAM window 0x14070-1407d | 14 | sav_settings_b | code e000:0f93 second call; e000:0f1b repair copy; identical in every state | e000:0fa9 via e000:112a; e000:0f1b repair |
| SRAM window 0x1407e-140a2 | 37 | sav_story_a | code e000:10d3 -> 0f93(0x21, 4031 -> 407e); test saves/a test save diff | e000:0fa9 via e000:10d3 |
| SRAM window 0x140a3-140c7 | 37 | sav_story_b | code e000:0f93; identical in every state | e000:0fa9 via e000:10d3; e000:0f1b repair |
| SRAM window 0x140c8-140db | 20 | sav_train_slot1_a | code e000:1185 slot table (param 0 -> 40c8); never filled in play | e000:0fa9 via e000:1185 |
| SRAM window 0x140dc-140ef | 20 | sav_train_slot1_b | code e000:0f93 | e000:0fa9 via e000:1185; e000:0f1b repair |
| SRAM window 0x140f0-14103 | 20 | sav_train_slot2_a | code e000:1185 (param 1 -> 40f0); diff test saves (1915,'UM',char 0,lv 1x5,exp 0,0,20,0,0) | e000:0fa9 via e000:1185 |
| SRAM window 0x14104-14117 | 20 | sav_train_slot2_b | diff a test save (+0x14 copy) | e000:0fa9 via e000:1185; e000:0f1b repair |
| SRAM window 0x14118-1412b | 20 | sav_train_slot3_a | code e000:1185 slot table (param 2 -> 4118); never filled in play | e000:0fa9 via e000:1185 |
| SRAM window 0x1412c-1413f | 20 | sav_train_slot3_b | code e000:0f93 | e000:0fa9 via e000:1185; e000:0f1b repair |

## Game code that changes saved values (45)

| Address | Name | Updates |
|---|---|---|
| e000:0f00 | save_checksum | ax |
| e000:0f1b | save_block_validate_repair | block A/B |
| e000:0f6d | save_block_check | CF |
| e000:0f93 | save_block_write_both | block A and B |
| e000:0fa9 | save_block_write | block hdr+data |
| e000:0fd5 | save_block_load | RAM dest |
| e000:0fea | save_block_erase_both | block headers |
| e000:1000 | save_block_erase_one | one block header |
| e000:101a | story_validate | CF |
| e000:102a | story_reset_defaults | 4031 (=1),  via 1040 |
| e000:1040 | story_new_defaults | 4032-4051 then save |
| e000:10d3 | story_save | sram 407e/40a3 |
| e000:10e8 | story_load | 4031-4051 |
| e000:10fd | settings_validate | CF |
| e000:110d | settings_default | 4027-4030 then save |
| e000:112a | settings_save | sram 4062/4070 |
| e000:113f | settings_load | 4027-4030 |
| e000:1154 | train_slot_validate | CF |
| e000:1185 | train_slot_save | sram slot |
| e000:11b9 | train_slot_load | 4052-4061 |
| e000:11ed | train_slot_erase | slot headers |
| e000:1220 | save_boot_load | 4027-4051 |
| e000:1408 | story_continue | 400f, 4010 |
| e000:13c8 | story_new_game | 400f=1, 4010 |
| e000:9379 | story_gameover_save | 4035[stage], 4033, 4032, 4034, 4043 then save |
| e000:d6e1 | option_play_level_set | 4031 then save |
| e000:d418 | title_menu_state_machine | menu state,  400f/4010/4011/4013,  saves |
| d000:7628(bank1d) | story_ending_record | 4033=13, 4042, 4034, 4043 then save |
| d000:7670(bank1d) | story_save_trampoline | sram 407e/40a3 |
| d000:7e73(bank1d) | stage_event_flag_set | 4044[stage], 4140, 4141 |
| d000:ac7c(bank1d) | story_unlock_all | 4035-4043 then save |
| e000:a1bb | story_complete_record_dead | (would set 4031/4033/4034/all reached + save) |
| e000:8a37 | button_setup_menu | 4027-4028,  5f10,  save |
| e000:9831 | story_delete_menu | save via 1040,  menu state |
| e000:6c0f | stage_scene_gate | scene played or skipped |
| d000:dbfa(bank1d) | train_save_menu | sram slot,  5e54 copy,  slot flags |
| d000:d060(bank1d) | train_save_menu_2 | sram slot,  slot flags |
| d000:dd66(bank1d) | train_erase_menu | slot headers,  5e54 |
| d000:ca40(bank1d) | train_slot_select_init | menu state |
| d000:ef92(bank1d) | stage_launcher | 400f, 4014, 4017, 4019, 401a, 4025 |
| e000:9164 | gameover_menu | both choices -> 9379 save; 400f=0x0d retry |
| e000:ce7e | option_menu_helper | 5e9a cursor |
| e000:cad0 | menu_cursor_write | 5e9a=1 + menu state |
| e000:9c98 | train_record_init | 4052-4061,  5e54-5e63 |
| e000:9d33 | train_record_use | 4003-4008, 4010, 4013 |
