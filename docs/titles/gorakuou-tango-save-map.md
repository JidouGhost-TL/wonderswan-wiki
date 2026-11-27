---
id: gorakuou-tango-save-map
title: "Gorakuou Tango! — Save map"
sidebar_label: "Save map"
slug: /titles/gorakuou-tango-save-map
---

# Gorakuou Tango!: save map

Part of [Gorakuou Tango!](/titles/gorakuou-tango#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


**Cartridge EEPROM records:** The 1,024-byte cartridge EEPROM holds three complete 272-byte records at byte offsets `0x000`, `0x140`, and `0x280`. Each starts with the little-endian marker `0x4454`. The original game wrote each record through its file erase menu and accepted the record written from blank EEPROM on a cold restart.
Separate tests with prepared records exercised the valid, bad-marker and bad-checksum paths. The meanings of the gameplay fields remain open.

## Saved fields (16)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0100-0101 | 2 | eep_000 | - | 6 |
| 0x0102-0103 | 2 | eep_002 | - | 4 |
| 0x0104-013f | 60 | eep_004 | - | 3 |
| 0x0140-0141 | 2 | eep_040 | - | 5 |
| 0x0142-0161 | 32 | eep_042 | - | 3 |
| 0x0162-0163 | 2 | eep_062 | - | 4 |
| 0x0164-0172 | 15 | eep_064 | - | 3 |
| 0x0174-01ae | 59 | eep_1b4 | - | 3 |
| 0x01b0-01f1 | 66 | eep_0b0 | - | 3 |
| 0x01f2-01f3 | 2 | eep_0f2 | - | 4 |
| 0x01f4-01f5 | 2 | eep_0f4 | - | 4 |
| 0x01f6-01ff | 10 | eep_0f6 | - | 3 |
| 0x0200-0201 | 2 | eep_100 | - | 5 |
| 0x0202-0203 | 2 | eep_102 | - | 3 |
| 0x0204-0205 | 2 | eep_104 | - | 3 |
| 0x0206-020e | 9 | eep_106 | - | 3 |

## Game code that changes saved values (12)

| Address | Name | Updates |
|---|---|---|
| 4000:0450 reset | reset | eep_000, eep_002, eep_004, eep_040, eep_042, eep_062, eep_064, eep_0b0, eep_0f2, eep_0f4, eep_0f6, eep_100, eep_102, eep_104, eep_106, eep_1b4 |
| 4000:04ed | set_eep_040_etc_const *(guessed)* | -, eep_040, eep_062, eep_100 |
| 4000:0515 | set_eep_000_const *(guessed)* | eep_000 |
| 4000:0523 | writes_8_vars_eep_002_etc *(guessed)* | eep_002, eep_004, eep_040, eep_042, eep_062, eep_064, eep_0b0, eep_1b4 |
| 4000:0535 | writes_7_vars_eep_0f2_etc *(guessed)* | eep_0f2, eep_0f4, eep_0f6, eep_100, eep_102, eep_104, eep_106 |
| 4000:0546 | write_eep_002 *(guessed)* | eep_002 |
| 4000:06cc | write_eep_0f2_etc *(guessed)* | eep_0f2, eep_0f4 |
| 4000:06ec | writes_17_vars_eep_000_etc *(guessed)* | -, eep_000, eep_002, eep_004, eep_040, eep_042, eep_062, eep_064, eep_0b0, eep_0f2, eep_0f4, eep_0f6, eep_100, eep_102, eep_104, eep_106, eep_1b4 |
| 4000:07a1 | copy_into_v07ad *(guessed)* | - |
| 4000:15ab | add_to_v0064 *(guessed)* | - |
| 4000:374a | copy_into_eep_000 *(guessed)* | eep_000 |
| 4000:46bc | set_eep_000_const *(guessed)* | eep_000 |
