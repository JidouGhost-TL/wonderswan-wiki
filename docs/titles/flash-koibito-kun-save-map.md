---
id: flash-koibito-kun-save-map
title: "Flash Koibito-kun — Save map"
sidebar_label: "Save map"
slug: /titles/flash-koibito-kun-save-map
---

# Flash Koibito-kun: save map

Part of [Flash Koibito-kun](/titles/flash-koibito-kun#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/flash-koibito-kun/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/flash-koibito-kun/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/flash-koibito-kun/flash-koibito-kun.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: last chosen hero (field 5), 1 to 2, only with a later build (not released yet). Give it as `--value` `2`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (17 fields, 11 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0000 | 16 | best rank per stage (boy) | Best clear rank ever earned on each stage (index 0-15) as the boy: 0 = never cleared, 1-3 = clear rank in hearts; a new result is kept only when higher than the stored one | u8 x16 | likely |
| cartridge EEPROM | 0010 | 16 | best rank per stage (girl) | Same table for the girl (stage number + 0x10) | u8 x16 | likely |
| cartridge EEPROM | 0020 | 16 | unused | Never read or written; always zero | - | confirmed |
| cartridge EEPROM | 0030 | 2 | stages reached (boy) | Bit n set = stage n has started as the boy (set when the stage starts, not when cleared); bit 0 opens the first picture panel on the DATA screen | u16le bitflags | confirmed |
| cartridge EEPROM | 0032 | 2 | stages reached (girl) | Same bit set for the girl | u16le bitflags | confirmed |
| cartridge EEPROM | 0034 | 2 | last chosen hero | Which hero was picked on the title screen: 1 = boy, 2 = girl, 0 = none (the opening story plays). Picks which half of the save is loaded and continued | u16le | confirmed |
| cartridge EEPROM | 0036 | 2 | flag word (boy) | Loaded at power-on for the boy; bit 1 picks an alternate result row once every stage rank is 3, otherwise unused. Nothing in the game ever writes it, so it is always 0 in practice | u16le | likely |
| cartridge EEPROM | 0038 | 2 | flag word (girl) | Same flag word for the girl | u16le | likely |
| cartridge EEPROM | 003a | 2 | demo number | Which of the 10 attract demos plays next (0-9, wraps); advanced each time the title screen sits idle long enough (1500 frames) to start a demo | u16le | confirmed |
| cartridge EEPROM | 003c | 4 | unused | Never read or written; always zero | - | confirmed |
| cartridge EEPROM | 0040 | 216 | stage records (boy) | 27 records of 8 bytes (only indices 0-15 reachable, 0-14 in normal play): elapsed stage time as a 32-bit frame count, then the 32-bit packed-BCD score. The record is replaced only when the new score beats the stored one | u32le frames + u32 packed BCD, x27 | likely |
| cartridge EEPROM | 0074 | 2 | (inside boy stage-6 record) also RNG seed | The loader also reads the word at 0074 (low word of boy stage 6's stored score) and doubles its low byte into the random-number seed; very likely the game meant byte 0x3a (the demo number) but used the word index as a byte offset | u16le, low byte used | confirmed |
| cartridge EEPROM | 0118 | 216 | stage records (girl) | Same 27 records for the girl | u32le frames + u32 packed BCD, x27 | likely |
| cartridge EEPROM | 01f0 | 16 | unused | Never read or written, but inside the checksummed range; always zero | - | confirmed |
| cartridge EEPROM | 0200 | 2 | checksum | 16-bit sum (mod 0x10000) of the 256 little-endian words at 0000-01FF. If it mismatches at power-on, the whole game area (0000-0201) is erased | u16le sum16 | confirmed |
| cartridge EEPROM | 0202 | 1534 | unused | Never touched by the game; always zero | - | confirmed |
| built-in EEPROM | 0000 | 2048 | console memory, not this game's save | The console's own memory. The game can read console word 0x1ba as a hero override (always 0 here, so the save wins) and has a writer for console words 0x140-0x17f, but nothing there ever changes in play | - | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (32)

| Address | Name | Updates |
|---|---|---|
| 4000:05c3 | eeprom_read_word | DX = cart EEPROM word BX (CX=5: 16Kbit) |
| 4000:0669 | eeprom_write_word | cart EEPROM word BX = DX (CX=5) |
| 4000:0567 | eeprom_write_enable | cart EEPROM write-enable latch |
| 4000:cc65 | save_write | byte/word at byte offset + checksum word 0x100 (delta) |
| 4000:ccbf | checksum_recompute | save word 0x100 |
| 4000:cceb | checksum_check | (none; calls erase-all on mismatch) |
| 4000:ca1e | save_erase_all | save words 0x000-0x100 = 0 |
| 4000:cbc7 | save_erase_character | active half (best 8w,  mask,  extra,  27 records) + word 0x1a = 0 |
| 4000:caef | save_load_boot | RAM 00a6/00a9/00ab/00ad-00cc/00cd/00cf/00df-01b6/05b0 |
| 4000:ca3d | save_load_after_pick | RAM 00a9-01b6 (no RNG reseed) |
| 4000:0b67 | game_main_scene | save 0034,  0030/0032 via cc65; triggers cbc7/ca3d/demo |
| 5000:2ce4 | stage_result_save | save best byte + 4 record words (if beaten) |
| 4000:0807 | demo_start | save 003a (+1 mod 10); RAM 00a0-05cf = demo script |
| 4000:0525 | console_write_word | internal EEPROM word 0x140+n |
| 4000:04f8 | console_read_word | DX = internal EEPROM word BX+0x180 |
| 4000:0255 | service_dispatch | AX = service AX result (0-11) |
| 4000:02cb | console_hero_override | AL = low byte of console word 0x1ba |
| 5000:201b | continue_stage | AL = stage to play (0-15) |
| 5000:2087 | best_get | AX = best rank for stage (0xffff if >15) |
| 5000:a2a3 | score_compare | AX = 1/0/-1 (new vs stored u32) |
| 5000:9aed | all_perfect | AX = 1 iff best[0..14] all == 3 |
| 4000:d013 | rng_step | RAM 05b0 = 05b0*5+11 |
| 4000:967f | score_add_bcd | RAM 00db += args (packed BCD,  sat 09999999) |
| 4000:072e | input_poll | RAM 01ba held,  01bc edge,  01be prev |
| 4000:8e7d | stage_tally | RAM 0462 = 1-3 hearts; then 2ce4 saves |
| 4000:3945 | gameplay_tick | RAM 00d3/00d5 timer+1 (sat),  RNG step,  scoring |
| 4000:afda | data_screen_draw | DATA panels/values on screen |
| 5000:0000 | data_screen_main | DATA screen flow; sets stage from cursor |
| 5000:2dd4 | result_fanfare | result presentation rows |
| 4000:282a | stage_tally_display | score/time tally values on screen |
| 4000:00f4 | reinit | save check + load + continue stage (no erase path) |
| 4000:0000 | reset | boot: enable/input/erase?/check/load/stage/loop |
