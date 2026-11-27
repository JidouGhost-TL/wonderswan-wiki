---
id: kurupara-save-map
title: "Kurupara — Save map"
sidebar_label: "Save map"
slug: /titles/kurupara-save-map
---

# Kurupara: save map

Part of [Kurupara](/titles/kurupara#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kurupara/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kurupara/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/kurupara/kurupara.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Problem progress (field 8), 2 to 1, with Swankit v0.1.1. Give it as `--value` `[1,0]`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Editing and resuming the problem collection:** An edited cartridge save opened Problem 1. Solving it advanced the game to Problem 2, which appeared again after a fresh start. Leaving out the final move kept the save at Problem 1. Restoring the original cartridge save also brought back Problem 2.
Checked on the Japanese revision 1 through Problem 2.

## Save layout (18 fields, 5 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| eeprom | 0x00 | 2 | magic | Save validity marker; must be 0x1911 or the game resets all saved data to defaults at boot | u16 little-endian | confirmed |
| eeprom | 0x02 | 2 | option value 0 | First saved option constant (default 16); recomputed from an options-menu setting | u16 little-endian | likely |
| eeprom | 0x04 | 2 | option value 1 | Second saved option constant (default 32) | u16 little-endian | likely |
| eeprom | 0x06 | 2 | option value 2 | Third saved option constant (default 64) | u16 little-endian | likely |
| eeprom | 0x08 | 2 | option value 3 | Fourth saved option constant (default 128) | u16 little-endian | likely |
| eeprom | 0x0A | 2 | option value 4 | Fifth saved option constant (default 2) | u16 little-endian | likely |
| eeprom | 0x0C | 1 | option cycle | Counter cycling 0-5 on a slow in-game timer; re-saved each step (purpose unknown) | u8 0-5 | likely |
| eeprom | 0x0D | 1 | option toggle | On/off option flag (default 1; exact option unknown) | u8 boolean | likely |
| eeprom | 0x0E | 2 | progress | Problem-collection progress: current problem number, 1 to 80 | u16 little-endian | confirmed |
| eeprom | 0x10 | 10 | high scores | Five high scores (defaults 200/150/100/50/30) | 5x u16 little-endian | likely |
| eeprom | 0x1A | 10 | score attributes | Two attribute bytes per high score (meaning unknown) | 5x (u8, u8) | unknown |
| eeprom | 0x24 | 2 | rank index | Rank-exam certificate: rank plate index 0-17 | u16 little-endian | likely |
| eeprom | 0x26 | 14 | rank stats | Rank-exam statistics block (semantics unknown; all zero in saves seen) | 7x u16 little-endian | unknown |
| eeprom | 0x34 | 10 | rank name | Rank-exam certificate holder name: 5 characters | 5x 2-byte Shift-JIS (byte-pair order) | confirmed |
| eeprom | 0x3E | 2 | rank field 1f | Rank-exam field (semantics unknown; always zero in saves seen) | u16 little-endian | unknown |
| eeprom | 0x40 | 2 | stage progress | Highest exam/chapter tier cleared, 0-3 | u16 little-endian | likely |
| eeprom | 0x42 | 4 | reserved | Always zero; cleared by erase, never assigned | u16 x2 | confirmed |
| eeprom | 0x46 | 1978 | unused | Never touched by the game | u16 x1001 | confirmed |

## Saved fields (16)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| Cartridge EEPROM offset 0x0x00 | 2 | save_magic | boot CMP 5000:0010; blank->defaults diff | save_boot_load_init (5000:0000) |
| Cartridge EEPROM offset 0x0x02 | 2 | save_opt0 | 5000:00AB/021B, 7000:26BA/2704/2690-loop | save_boot_load_init, options_recompute_save (7000:2690), options_reset (7000:B1F6) |
| Cartridge EEPROM offset 0x0x04 | 2 | save_opt1 | 5000:00B6/0226, 7000:26C5/270F | boot init, 7000:2690, 7000:B1F6 |
| Cartridge EEPROM offset 0x0x06 | 2 | save_opt2 | 5000:00C1/0231, 7000:26D0/271A | boot init, 7000:2690, 7000:B1F6 |
| Cartridge EEPROM offset 0x0x08 | 2 | save_opt3 | 5000:00CC/023C, 7000:26DB/2725 | boot init, 7000:2690, 7000:B1F6 |
| Cartridge EEPROM offset 0x0x0A | 2 | save_opt4 | 5000:00D7/0247, 7000:26E6/2730 | boot init, 7000:2690, 7000:B1F6 |
| Cartridge EEPROM offset 0x0x0C | 1 | save_opt_cycle | 7000:CDEC/CDF2 write; timer 7000:CDA7 | save_boot_load_init, word6_timer_tick (7000:CDA7), menu saver (7000:3E8F) |
| Cartridge EEPROM offset 0x0x0D | 1 | save_opt_toggle | 7000:3E9D toggle + 3EB4 write | save_boot_load_init, menu toggle saver (7000:3E9D-3EB4) |
| Cartridge EEPROM offset 0x0x0E | 2 | save_progress | 7000:9E1C INC + 9F12 write; s-diff 1->2; ramwatch writer 7000:9E20 | progress_autosave (7000:9DF0), newgame resets (7000:33C4/3425/348D), boot init |
| Cartridge EEPROM offset 0x0x10 | 10 | save_scores | 4000:C913/C98A pair; boot init/load; b063 reset | score_save (4000:C913), score_reset (7000:B063), boot init |
| Cartridge EEPROM offset 0x0x1A | 10 | save_score_attrs | preserved by all score routines | score_save, score_reset, boot init |
| Cartridge EEPROM offset 0x0x24 | 2 | save_rank_index | dispatchers 4000:5C46/7000:A652; boot CMP 5000:02F0 | boot init, rank_reset (7000:B13C), rank writers (5000:76BB/956D/99F9) |
| Cartridge EEPROM offset 0x0x26 | 14 | save_rank_stats | rank writer clusters; b13c reset | rank writers (5000:72xx-95xx), rank_reset, boot init |
| Cartridge EEPROM offset 0x0x34 | 10 | save_rank_name | 5000:9DDA loop; observed decode ああ+spaces | rank_name_save (5000:9DDA), rank_reset, boot init |
| Cartridge EEPROM offset 0x0x3E | 2 | save_rank_field_1f | boot CMP 5000:0305 | boot init, rank_reset |
| Cartridge EEPROM offset 0x0x40 | 2 | save_stage | handlers EB40/A0A0/A650; dispatcher 8950 | stageN_clear (7000:EB40, 6000:A0A0, 6000:A650), boot init |

## Game code that changes saved values (36)

| Address | Name | Updates |
|---|---|---|
| 5000:30A5 | eep_read_word | DX=EEPROM word |
| 5000:314B | eep_write_word | EEPROM word=BX, CX, DX |
| 5000:3049 | eep_unlock | EEPROM write-enable |
| 5000:9A9A | save_write_core | one EEPROM word (status AX) |
| 5000:9AC8 | save_read_core | *ES:SI=EEPROM word (status AX) |
| 5000:9A40 | eep_rd_imm | DX=EEPROM word |
| 5000:9A59 | eep_wr_imm | EEPROM word=DX |
| 5000:9A74 | eep_rd_buf | *ES:SI=EEPROM word |
| 5000:9A87 | eep_wr_buf | EEPROM word=*ES:SI |
| 5000:0000 | save_boot_load_init | all EEPROM words 0-0x20 + WRAM mirrors |
| 7000:9DF0 | progress_autosave | EEPROM word 7; [0x203A] INC/clamp80 |
| 7000:33C4 | newgame_reset_a | EEPROM word 7 = 1; [0x203A]=1 |
| 7000:3425 | newgame_reset_b | EEPROM word 7 = 1; [0x203A]=1 |
| 7000:348D | newgame_reset_c | EEPROM word 7 = 1; [0x203A]=1 |
| 7000:2690 | options_recompute_save | EEPROM words 1-5; [0x107D]+2i |
| 7000:26F9 | options_load | [0x107D/81/83/7F/85] |
| 4000:C913 | score_save | EEPROM words 8-11 |
| 4000:C98A | score_load | WRAM 0x105F block |
| 5000:9DDA | rank_name_save | EEPROM words 0x1A-1E (name) |
| 5000:99EC | rank_block_write | EEPROM words 0x12-0x26 (loop) |
| 7000:A652 | rank_plate_dispatch | display record for rank |
| 4000:5C46 | rank_plate_dispatch_menu | display record for rank |
| 7000:CDA7 | word6_timer_tick | [0xC92]/[0xC91]/[0x1087]; EEPROM word 6 |
| 7000:3E9D | menu_toggle_opt | word 6 hi flip + EEPROM word 6 |
| 7000:EB40 | stage0_clear | EEPROM word 0x20 = 1; [0x1089]=0 |
| 6000:A0A0 | stage1_clear | EEPROM word 0x20 = 2; [0x1089]=1 |
| 6000:A650 | stage2_clear | EEPROM word 0x20 = 3; [0x1089]=2 |
| 6000:8950 | stage_dispatch | branch on tier |
| 7000:B063 | score_reset | EEPROM words 8-11 = defaults |
| 7000:B13C | rank_reset | EEPROM words 0x12-0x1F = 0 |
| 7000:B1F6 | options_reset | EEPROM words 1-5 = defaults |
| 7000:B027 | reset_dispatch | jump to reset handler |
| 5000:AA30 | save_erase_menu | EEPROM words 0-0x22 = 0 |
| 4000:6588 | boot_erase_combo | EEPROM words 0-0x22 = 0 |
| 5000:2FDA | ieep_read_word | DX=IEEP word (internal EEPROM) |
| 5000:3007 | ieep_write_word | IEEP word (internal EEPROM) |
