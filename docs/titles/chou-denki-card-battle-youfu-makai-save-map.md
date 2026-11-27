---
id: chou-denki-card-battle-youfu-makai-save-map
title: "Chou Denki Card Battle: Youfu Makai — Save map"
sidebar_label: "Save map"
slug: /titles/chou-denki-card-battle-youfu-makai-save-map
---

# Chou Denki Card Battle: Youfu Makai: save map

Part of [Chou Denki Card Battle: Youfu Makai](/titles/chou-denki-card-battle-youfu-makai#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Saved fields (16)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0100-0101 | 2 | st0100_0100 | - | 154 |
| 0x0102-0103 | 2 | st0100_0102 | - | 34 |
| 0x0104-0105 | 2 | st0100_0104 | - | 4 |
| 0x0106-0107 | 2 | st0100_0106 | - | 3 |
| 0x0108-0114 | 13 | st0100_gap0108 | - | 14 |
| 0x0115 | 1 | st0100_0115 | - | 1 |
| 0x0116 | 1 | st0100_0116 | - | 6 |
| 0x0117 | 1 | st0100_0117 | - | 2 |
| 0x0118-0119 | 2 | st0100_gap0118 | - | 2 |
| 0x011a-011b | 2 | key_held | button-reading code | 6 |
| 0x011c | 1 | key_pressed | button-reading code | 3 |
| 0x011d-011e | 2 | st0100_011d | button-reading code | 5 |
| 0x011f | 1 | st0100_011f | - | 1 |
| 0x1000-1001 | 2 | st1000_gap1000 | - | 0 |
| 0x1006-1007 | 2 | st1006_gap1006 | - | 0 |
| 0x100c-100d | 2 | st100c_gap100c | - | 0 |

## Game code that changes saved values (21)

| Address | Name | Updates |
|---|---|---|
| - | writes_12_vars_st0100_0100_etc *(guessed)* | -, key_held, key_pressed, st0100_0100, st0100_0102, st0100_0104, st0100_0106, st0100_0116, st0100_0117, st0100_011d, st0100_gap0108, st0100_gap0118 |
| ROM 0x204cb | write_v012a *(guessed)* | - |
| ROM 0x20923 | add_to_st0100_0100_work *(guessed)* | st0100_0100_work |
| ROM 0x217af | update_st0100_0100_etc *(guessed)* | -, st0100_0100, st0100_0102 |
| ROM 0x21b68 | write_st0100_0100_etc *(guessed)* | st0100_0100, st0100_0102, st0100_0104, st0100_0106 |
| ROM 0x26850 | write_key_held *(guessed)* | key_held |
| ROM 0x26990 | write_v00fa *(guessed)* | - |
| ROM 0x2815f | write_st0100_0100 *(guessed)* | st0100_0100 |
| ROM 0x281ce | write_st0100_0100 *(guessed)* | st0100_0100 |
| ROM 0x2ab40 | update_st0100_0100_work *(guessed)* | -, st0100_0100_work |
| ROM 0x2abf6 | modify_st0100_0102_work *(guessed)* | st0100_0102_work |
| ROM 0x2af67 | load_from_save *(guessed)* | st0100_0100_work |
| ROM 0x2b0b4 | update_st0100_0100_etc *(guessed)* | st0100_0100, st0100_0100_work, st0100_0102 |
| ROM 0x2b5c1 | read_input_into_st0100_011d_etc *(guessed)* | st0100_011d, st0100_011f |
| ROM 0x2b905 | write_st0100_0115 *(guessed)* | st0100_0115 |
| ROM 0x2b95e | add_to_st0100_0116_etc *(guessed)* | st0100_0116, st0100_0117 |
| ROM 0x2be66 | set_v00fa_const *(guessed)* | - |
| ROM 0x2bef0 | set_v012a_const *(guessed)* | - |
| ROM 0x2bfbf | add_sub_st0100_0100_etc *(guessed)* | -, scratch_c147, st0100_0100, st0100_0102 |
| ROM 0x2c813 | add_to_v012a *(guessed)* | - |
| ROM 0x2c939 | write_v00fa *(guessed)* | - |
