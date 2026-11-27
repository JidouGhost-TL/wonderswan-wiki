---
id: kinnikuman-nisei-dream-tag-match-save-map
title: "Kinnikuman Nisei: Dream Tag Match — Save map"
sidebar_label: "Save map"
slug: /titles/kinnikuman-nisei-dream-tag-match-save-map
---

# Kinnikuman Nisei: Dream Tag Match: save map

Part of [Kinnikuman Nisei: Dream Tag Match](/titles/kinnikuman-nisei-dream-tag-match#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kinnikuman-nisei-dream-tag-match/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kinnikuman-nisei-dream-tag-match/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (128 bytes)](/saves/kinnikuman-nisei-dream-tag-match/kinnikuman-nisei-dream-tag-match.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: AUTO SAVE option (field 4), OFF (0) to ON (2), with Swankit v0.1.1. Give it as `--value` `[2]`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (24 fields, 12 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0000 | 4 | unused | Never read or written by the game (save transfers start at byte 0004); zero in every save | - | confirmed |
| cartridge EEPROM | 0004 | 32 | signature | Save signature, the text KINNIKUMAN TAG VERSION 000000001; rewritten on every save. If it does not match at power-on, the save is ignored and defaults are used | ascii | confirmed |
| cartridge EEPROM | 0024 | 1 | unlock flags | Unlock and clear marks. Bit 7 = story mode cleared (all 13 stages). Bits 6..0 = tag match course cleared with player wrestler 0..6 (bit 6 = wrestler 0 ... bit 0 = wrestler 6); bit 0 is also set after 10 link-battle wins. With all 8 bits set the title menu gains an extra item. Bit 7 also reveals a second option line | bitflags | confirmed |
| cartridge EEPROM | 0025 | 1 | unlock flags high byte | High byte of the unlock word; written but masked off when the save is loaded (always 0 in practice) | u8 | likely |
| cartridge EEPROM | 0026 | 1 | auto save (bit 1) | Option AUTO SAVE: bit 1 set = ON (default), clear = OFF. When OFF, story and tag match progress is not updated (only unlocks, options and the link record are stored) | bitflags | confirmed |
| cartridge EEPROM | 0026 | 1 | bonus option (bit 0) | A second ON/OFF option line that appears only after the story is cleared; bonus random mode: when ON, in-match slots are randomized instead of fixed | bitflags | likely |
| cartridge EEPROM | 0027 | 1 | options high byte | Unused high byte of the options word | u8 | likely |
| cartridge EEPROM | 0028 | 1 | story continue stage | Story mode: stage number to resume at with CONTINUE (0 = first stage). Stored after each stage win or loss | u8 | confirmed |
| cartridge EEPROM | 0029 | 1 | tag match number | Tag match course: number of the next match to fight (0-9) | u8 | confirmed |
| cartridge EEPROM | 002a | 1 | tag match course length | Tag match course: number of matches in the course (always 10) | u8 | confirmed |
| cartridge EEPROM | 002b | 1 | tag match variation | Tag match course: match modifier 0-4 that steps up after every match won and wraps; value 2 changes tag-partner logic and value 4 changes a random branch in battle code | u8 | likely |
| cartridge EEPROM | 002c | 1 | player wrestler 1 | Tag match course: first wrestler of the player's team (id 0-6) | u8 id | likely |
| cartridge EEPROM | 002d | 1 | player wrestler 2 | Tag match course: second wrestler of the player's team (id 0-6) | u8 id | likely |
| cartridge EEPROM | 002e | 1 | opponent wrestler 1 | Tag match course: first wrestler of the current opponent team (foe ids run 0-13 per the story table) | u8 id | likely |
| cartridge EEPROM | 002f | 1 | opponent wrestler 2 | Tag match course: second wrestler of the current opponent team | u8 id | likely |
| cartridge EEPROM | 0030 | 20 | beaten teams | Tag match course: the two wrestlers of each opponent team already beaten, 2 bytes per match, 10 matches | u8 id x2 x10 | likely |
| cartridge EEPROM | 0044 | 1 | story continue flag (bit 0) | Set = story mode offers CONTINUE; cleared when the story is finished | bitflags | confirmed |
| cartridge EEPROM | 0044 | 1 | tag continue flag (bit 1) | Set = tag match mode offers CONTINUE; cleared when the 10-match course is finished | bitflags | confirmed |
| cartridge EEPROM | 0045 | 1 | continue flags high byte | Unused | u8 | likely |
| cartridge EEPROM | 0046 | 2 | link battle wins | Link (two-player cable) battle record: wins, counts up to 999; shown on the link battle screen | u16le | likely |
| cartridge EEPROM | 0048 | 2 | link battle losses | Link battle record: losses, counts up to 999 | u16le | likely |
| cartridge EEPROM | 004a | 2 | checksum | 16-bit sum of the 19 little-endian words at 0024-0049; mismatch at power-on means the save is ignored | u16le sum16 | confirmed |
| cartridge EEPROM | 004c | 52 | unused | Never read or written (save transfers end at byte 004b); zero in every save | - | confirmed |
| built-in EEPROM | 0000 | 2048 | not used | The console's own memory is not used by this game; identical in every save | - | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (15)

| Address | Name | Updates |
|---|---|---|
| F000:1e17 | save_write | EEPROM 0004-004b; 0534, 0538-0553, 0554, 055a |
| F000:1db4 | save_load | 0514-055b; 0566; or defaults via F000:1d27 |
| F000:1d27 | save_defaults | 0534-055a in RAM (0536=2 auto save on,  rest 0),  0566=0 |
| F000:1d10 | save_sum16 | ax |
| F000:0762 | eeprom_write_word | cart EEPROM word bx |
| F000:06bc | eeprom_read_word | dx |
| F000:0660 | eeprom_write_enable | cart EEPROM control |
| D000:4036 | match_end_progress | 0570, 0571, 0566, 058a, 050c, 056a; calls save_write |
| D000:19aa | continue_restore | 0570, 056f, 058a, 06aa+8/9, 06bc+8/9, 0571 |
| D000:1c47 | option_autosave | 0536 bit1; calls save_write on confirm (D000:1c8a); B restores 0e48 |
| D000:1d62 | option_bonus | 0536 bit0; calls save_write on confirm (D000:1da5); mirrors 0536->056c |
| D000:3b25 | link_record | 0556, 0558, 0560, 0562, 0566 bit0; calls save_write (D000:3bdc) |
| D000:1529 | tag_course_init | 0570=0, 056f=10, 056a |
| D000:150e | story_stage_setup | 050c=5, 06bc+8 |
| D000:23a8 | team_init | 06aa, 06bc records (sides,  pointers) |
