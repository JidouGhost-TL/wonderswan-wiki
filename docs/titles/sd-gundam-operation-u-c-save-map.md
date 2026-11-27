---
id: sd-gundam-operation-u-c-save-map
title: "SD Gundam: Operation U.C. — Save map"
sidebar_label: "Save map"
slug: /titles/sd-gundam-operation-u-c-save-map
---

# SD Gundam: Operation U.C.: save map

Part of [SD Gundam: Operation U.C.](/titles/sd-gundam-operation-u-c#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sd-gundam-operation-u-c/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sd-gundam-operation-u-c/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sd-gundam-operation-u-c/sd-gundam-operation-u-c.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: resume.scenario (field 3), 1 to 10, only with a later build (not released yet). Give it as `--value` `10`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (25 fields, 18 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x1010 | unused | Not used by the game; stays zero | - | confirmed |
| cartridge SRAM | 0x1010 | 0x2 | resume checksum | Checksum of the resume record: 16-bit sum of the 15 little-endian words at record bytes 0x02-0x1F | u16le | confirmed |
| cartridge SRAM | 0x1012 | 0x10 | resume magic | Record signature text "SD_GUNDAM_UC G0 "; a copy whose signature does not match is rejected | ascii | confirmed |
| cartridge SRAM | 0x1022 | 0x1 | resume scenario | Which story is in progress (0 = Mobile Suit Gundam story, 1 = Zeta Gundam story; other values are the other menu stories) | u8 | confirmed |
| cartridge SRAM | 0x1023 | 0x1 | resume chapter | Chapter reached within the story (counts up from 0) | u8 | confirmed |
| cartridge SRAM | 0x1024 | 0x1 | resume step | Position in the chapter's stage list where play resumes (index of the next stage/scene in the chapter's sequence) | u8 | confirmed |
| cartridge SRAM | 0x1025 | 0x1 | resume lives | Lives left when the save was made (3 at the start of a story, one lost per destroyed player suit) | u8 | confirmed |
| cartridge SRAM | 0x1026 | 0x3 | resume unused1 | Not written by the save routine (left from the work buffer); zero in every save seen | - | likely |
| cartridge SRAM | 0x1029 | 0x2 | resume suit | Mobile suit the player is piloting (0 = Gundam, 9 = Zeta Gundam; changes when the story switches suit) | u16le | confirmed |
| cartridge SRAM | 0x102B | 0x5 | resume unused2 | Unused padding, zero; covered by the checksum | - | likely |
| cartridge SRAM | 0x1030 | 0x1 | resume pad | Last byte of the 33-byte record slot; never written (the copy moves 16 words) | - | confirmed |
| cartridge SRAM | 0x1031 | 0x21 | resume copy2 | Second identical copy of the resume record (same layout as 0x1010) | as 0x1010 | confirmed |
| cartridge SRAM | 0x1052 | 0x21 | resume copy3 | Third identical copy of the resume record; on load the copies are voted and a damaged first copy is repaired from the others | as 0x1010 | confirmed |
| cartridge SRAM | 0x1073 | 0x18D | unused | Not used; zero | - | confirmed |
| cartridge SRAM | 0x1200 | 0x63 | unknown (second resume record "SD GUNDAM UC G1 ") | Reserved for a second resume record with signature "SD_GUNDAM_UC G1 "; the game has the table entry but never saves or loads it | - | likely |
| cartridge SRAM | 0x1263 | 0x19D | unused | Not used; zero | - | confirmed |
| cartridge SRAM | 0x1400 | 0x2 | system checksum | Checksum of the system record: 16-bit sum of the 26 little-endian words at record bytes 0x02-0x35 | u16le | likely |
| cartridge SRAM | 0x1402 | 0x10 | system magic | Record signature text "SD_GUNDAM_UC SYS" | ascii | confirmed |
| cartridge SRAM | 0x1412 | 0x10 | system block a | 16 bytes of game-wide progress kept across stories (meaning not yet identified; no direct readers found) | bytes | guessed |
| cartridge SRAM | 0x1422 | 0x4 | system unlocks | Game-wide unlock flags: each bit makes an extra entry appear in the mode/story menus (bits 0x0100,0x0200,0x0400,0x0800,0x1000,0x2000 of the first word, bits 0x40/0x80 of byte 2, 0x01/0x02/0x04/0x08 of byte 3, 0x01 of byte 4) | bitflags | likely |
| cartridge SRAM | 0x1426 | 0x10 | system block b | 16 more bytes of game-wide progress (meaning not yet identified; no direct readers found) | bytes | guessed |
| cartridge SRAM | 0x1436 | 0x36 | system copy2 | Second copy of the system record | as 0x1400 | confirmed |
| cartridge SRAM | 0x146C | 0x36 | system copy3 | Third copy of the system record | as 0x1400 | confirmed |
| cartridge SRAM | 0x14A2 | 0x6B5E | unused | Not used; zero | - | confirmed |
| built-in EEPROM | 0x0000 | 0x800 | unused | The game does not change the console's internal memory | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x11010-11072 | 0x63 | sram_resume | code 2000:1a21 writes, 2000:1ac7 reads; recomputed sum16; diff test saves | 2000:1a21 |
| SRAM window 0x11200-11262 | 0x63 | sram_resume_g1 | descriptor ROM 2000:1a11; no callers with record 1 | - |
| SRAM window 0x11400-114a1 | 0xa2 | sram_system | code 2000:1961 -> 2000:1a21; 2000:19c5 -> 2000:1ac7 | 2000:1a21 |

## Game code that changes saved values (13)

| Address | Name | Updates |
|---|---|---|
| 2000:18c7 | pack_and_save_resume | resume_buf, sram_resume |
| 2000:1a21 | write_record_x3 | sram_resume, sram_system |
| 2000:1ac7 | load_record_x3_vote | resume_buf, system_buf |
| 2000:1915 | load_resume | continue_flags, scenario_id, chapter, stage_step, lives, player_suit |
| 2000:1951 | load_resume_check | continue_flags |
| 2000:1961 | pack_and_save_system | system_buf, sram_system |
| 2000:19c5 | load_system | sys_block_a, sys_unlocks, sys_block_b |
| 2000:1cb6 | record_sum16 | AX |
| 2000:1cca | record_signature_check | CF |
| 2000:1cf5 | clear_record | sram records,  RAM buffers |
| 2000:1367 | new_story_init | chapter, stage_step, lives |
| 2000:4ef3 | stage_list_step | stage_step, chapter, player_suit |
| 2000:8eb3 | player_loss | lives |
