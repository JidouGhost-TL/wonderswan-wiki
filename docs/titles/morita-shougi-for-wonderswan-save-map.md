---
id: morita-shougi-for-wonderswan-save-map
title: "Morita Shougi for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/morita-shougi-for-wonderswan-save-map
---

# Morita Shougi for WonderSwan: save map

Part of [Morita Shougi for WonderSwan](/titles/morita-shougi-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Saved fields (13)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-10060 | 97 | sram_0000 | - | 13 |
| SRAM window 0x10061 | 1 | sram_0061 | - | 2 |
| SRAM window 0x10062-10063 | 2 | sram_0062 | - | 1 |
| SRAM window 0x10064 | 1 | sram_0064 | - | 1 |
| SRAM window 0x10065-1006f | 11 | sram_0065 | - | 14 |
| SRAM window 0x102d0 | 1 | sram_02d0 | - | 1 |
| SRAM window 0x102d1-10330 | 96 | sram_02d1 | - | 2 |
| SRAM window 0x10331-10332 | 2 | sram_0331 | - | 1 |
| SRAM window 0x10333-10334 | 2 | sram_0333 | - | 2 |
| SRAM window 0x1036a-1041a | 177 | sram_036a | - | 4 |
| SRAM window 0x10446-10455 | 16 | sram_0446 | - | 10 |
| SRAM window 0x104ce-11957 | 5258 | sram_04ce | - | 2 |
| SRAM window 0x11ae8-17e87 | 25504 | sram_1ae8 | - | 107 |

## Game code that changes saved values (59)

| Address | Name | Updates |
|---|---|---|
| - | write_sram_1ae8 *(guessed)* | sram_1ae8 |
| c000:0000 | set_sram_0446_work_etc_const *(guessed)* | -, sram_0065_work, sram_0333_work, sram_0446_work |
| c000:011b | load_sram_0446_work_from_rom *(guessed)* | sram_0446_work |
| c000:01a6 | sub_from_sram_0446_work *(guessed)* | -, sram_0446_work |
| c000:0315 | set_sram_0446_work_const *(guessed)* | sram_0446_work |
| c000:0423 | load_sram_0333_work_from_rom *(guessed)* | -, sram_0333_work |
| c000:0764 | set_bits_sram_0062_etc *(guessed)* | sram_0062, sram_0064, sram_0065 |
| c000:1169 | write_sram_0000_etc *(guessed)* | sram_0000, sram_0065 |
| c000:118e | write_sram_0000_etc *(guessed)* | sram_0000, sram_0065 |
| c000:121e | sub_from_sram_0065 *(guessed)* | sram_0065 |
| c000:1440 | load_sram_0000_from_rom *(guessed)* | sram_0000 |
| c000:14a5 | load_sram_0065_work_from_rom *(guessed)* | -, sram_0065_work |
| c000:14d8 | modify_sram_0065_etc *(guessed)* | -, sram_0065, sram_0065_work |
| c000:1862 | add_sub_sram_0065_work *(guessed)* | sram_0065_work |
| c000:19e5 | set_sram_0061_const *(guessed)* | sram_0061 |
| c000:1ce0 | load_sram_0331_etc_from_rom *(guessed)* | sram_0331, sram_036a, sram_0446, sram_04ce, sram_1ae8 |
| c000:1d0c | update_sram_02d0_etc *(guessed)* | sram_02d0, sram_02d1 |
| c000:1d45 | copy_into_sram_0333 *(guessed)* | sram_0333 |
| c000:1d56 | copy_into_sram_0333 *(guessed)* | sram_0333 |
| c000:2050 | set_sram_0061_const *(guessed)* | sram_0061 |
| d000:0610 | update_sram_04ce_etc *(guessed)* | sram_04ce, sram_1ae8 |
| d000:06ae | sub_from_sram_1ae8 *(guessed)* | -, sram_1ae8 |
| d000:079f | update_sram_036a_etc *(guessed)* | -, sram_036a, sram_0446, sram_1ae8 |
| d000:07f1 | copy_into_sram_0446_work *(guessed)* | sram_0446_work |
| d000:085c | sub_from_sram_036a_etc *(guessed)* | -, sram_036a, sram_0446, sram_0446_work, sram_1ae8 |
| d000:08cb | write_v2bb6 *(guessed)* | - |
| d000:092a | write_v2bb6 *(guessed)* | - |
| d000:0980 | set_sram_1ae8_const *(guessed)* | -, sram_1ae8 |
| d000:09a5 | add_to_v2bba *(guessed)* | - |
| d000:09ce | write_sram_0333_work *(guessed)* | sram_0333_work |
| d000:09ff | write_sram_0333_work *(guessed)* | sram_0333_work |
| d000:0a30 | write_sram_0333_work *(guessed)* | sram_0333_work |
| d000:0a59 | write_sram_0333_work *(guessed)* | sram_0333_work |
| d000:0a82 | write_sram_0333_work *(guessed)* | sram_0333_work |
| d000:0aa8 | write_sram_0333_work *(guessed)* | sram_0333_work |
| d000:1477 | add_to_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:1549 | add_to_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:161b | add_to_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:1679 | add_to_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:16d7 | add_to_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:173d | add_to_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:1a58 | set_sram_1ae8_const *(guessed)* | sram_1ae8 |
| d000:1dae | copy_into_sram_0333_work *(guessed)* | sram_0333_work |
| d000:1e07 | copy_into_sram_0333_work *(guessed)* | sram_0333_work |
| d000:2526 | set_sram_1ae8_const *(guessed)* | sram_1ae8 |
| d000:2a17 | sub_from_v2060 *(guessed)* | - |
| d000:2a9c | sub_from_v2060 *(guessed)* | - |
| d000:3ad9 | sub_from_sram_1ae8_etc *(guessed)* | -, sram_0333_work, sram_1ae8 |
| d000:4822 | sub_from_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:5524 | sub_from_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:71bf | sub_from_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:848c | sub_from_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:9066 | sub_from_sram_0333_work *(guessed)* | -, sram_0333_work |
| d000:9c14 | sub_from_v2060 *(guessed)* | - |
| d000:ac37 | sub_from_v2060 *(guessed)* | - |
| d000:bc75 | sub_from_v2060 *(guessed)* | - |
| d000:cbb9 | sub_from_v2060 *(guessed)* | - |
| d000:e610 | sub_from_v2060 *(guessed)* | - |
| d000:fa8a | sub_from_v2060 *(guessed)* | - |
