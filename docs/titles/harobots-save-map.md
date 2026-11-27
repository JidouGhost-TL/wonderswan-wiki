---
id: harobots-save-map
title: "Harobots — Save map"
sidebar_label: "Save map"
slug: /titles/harobots-save-map
---

# Harobots: save map

Part of [Harobots](/titles/harobots#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x102a5-102a6 | 2 | sram_02a5 | - | 3 |
| SRAM window 0x102a7-103c4 | 286 | sram_02a7 | - | 3 |

## Game code that changes saved values (7)

| Address | Name | Updates |
|---|---|---|
| 4000:0967 | write_v06a6 *(guessed)* | - |
| 4000:0986 | write_v06a6 *(guessed)* | - |
| 4000:0c44 | add_sub_v06a6 *(guessed)* | - |
| 4000:2183 | write_v06a6 *(guessed)* | - |
| 4000:4d4b | set_sram_02a5_etc_const *(guessed)* | sram_02a5, sram_02a7 |
| 4000:4d63 | add_to_sram_02a5_etc *(guessed)* | sram_02a5, sram_02a7 |
| 4000:59e0 | copy_into_v06a6 *(guessed)* | - |
