---
id: namco-super-wars-save-map
title: "Namco Super Wars — Save map"
sidebar_label: "Save map"
slug: /titles/namco-super-wars-save-map
---

# Namco Super Wars: save map

Part of [Namco Super Wars](/titles/namco-super-wars#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Saved fields (71)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0f88 | 1 | save_0f88 | - | 7 |
| 0x0f89 | 1 | save_0f89 | - | 2 |
| 0x0f8a | 1 | save_0f8a | - | 4 |
| 0x0f8b | 1 | save_0f8b | - | 2 |
| 0x0f8c | 1 | save_0f8c | - | 4 |
| 0x0f8d | 1 | save_0f8d | - | 2 |
| 0x0f8e | 1 | save_0f8e | - | 4 |
| 0x0f8f | 1 | save_0f8f | - | 2 |
| 0x0f90 | 1 | save_0f90 | - | 4 |
| 0x0f91-0fb3 | 35 | save_gap0f91 | - | 9 |
| 0x0fb4-0fb5 | 2 | save_0fb4 | - | 10 |
| 0x0fb6-0fef | 58 | save_gap0fb6 | - | 5 |
| 0x0ff0-0ff1 | 2 | save_0ff0 | - | 6 |
| 0x0ff2-1067 | 118 | save_gap0ff2 | - | 7 |
| 0x1068-1069 | 2 | save_1068 | - | 10 |
| 0x106a-10a3 | 58 | save_gap106a | - | 6 |
| 0x10a4-10a5 | 2 | save_10a4 | - | 6 |
| 0x10a6-12bf | 538 | save_gap10a6 | - | 42 |
| 0x12c0 | 1 | save_12c0 | - | 3 |
| 0x12c1-1319 | 89 | save_gap12c1 | - | 5 |
| 0x131a | 1 | save_131a | - | 9 |
| 0x131b-139e | 132 | save_gap131b | - | 13 |
| 0x139f | 1 | save_139f | - | 4 |
| 0x13a0-13a1 | 2 | save_13a0 | - | 58 |
| 0x13a2 | 1 | save_13a2 | - | 4 |
| 0x13a3-13ae | 12 | save_gap13a3 | - | 16 |
| 0x13af | 1 | save_13af | - | 7 |
| 0x13b0 | 1 | save_13b0 | - | 9 |
| 0x13b1 | 1 | save_13b1 | - | 1 |
| 0x13b2 | 1 | save_13b2 | - | 3 |
| 0x13b3-13b4 | 2 | save_gap13b3 | - | 4 |
| 0x13b5 | 1 | save_13b5 | - | 8 |
| 0x13b6 | 1 | save_13b6 | - | 7 |
| 0x13b7-13b8 | 2 | save_gap13b7 | - | 6 |
| 0x13b9 | 1 | save_13b9 | - | 2 |
| 0x13ba | 1 | save_13ba | - | 7 |
| 0x13bb-13ea | 48 | save_gap13bb | - | 6 |
| 0x13eb-13ec | 2 | save_13eb | - | 6 |
| 0x13ed-1402 | 22 | save_gap13ed | - | 5 |
| 0x1403-1404 | 2 | save_1403 | - | 3 |
| 0x1405-1432 | 46 | save_gap1405 | - | 4 |
| 0x1433-1434 | 2 | save_1433 | - | 6 |
| 0x1435-144a | 22 | save_gap1435 | - | 5 |
| 0x144b-144c | 2 | save_144b | - | 3 |
| 0x144d-1582 | 310 | save_gap144d | - | 20 |
| 0x1583-1584 | 2 | save_1583 | - | 33 |
| 0x1585-166e | 234 | save_gap1585 | - | 27 |
| 0x166f-1670 | 2 | save_166f | - | 38 |
| 0x1671-17d0 | 352 | save_gap1671 | - | 31 |
| 0x17d1-17d2 | 2 | save_17d1 | - | 11 |
| 0x17d3-1846 | 116 | save_gap17d3 | - | 24 |
| 0x1847-1848 | 2 | save_1847 | - | 4 |
| 0x1849-18bc | 116 | save_gap1849 | - | 4 |
| 0x18bd | 1 | save_18bd | - | 11 |
| 0x18be-18f7 | 58 | save_gap18be | - | 12 |
| 0x18f8-18f9 | 2 | save_18f8 | - | 9 |
| 0x18fa-196d | 116 | save_gap18fa | - | 9 |
| 0x196e-196f | 2 | save_196e | - | 6 |
| 0x1970-19e3 | 116 | save_gap1970 | - | 6 |
| 0x19e4 | 1 | save_19e4 | - | 5 |
| 0x19e5-1a1e | 58 | save_gap19e5 | - | 6 |
| 0x1a1f | 1 | save_1a1f | - | 4 |
| 0x1a20-1a59 | 58 | save_gap1a20 | - | 5 |
| 0x1a5a | 1 | save_1a5a | - | 11 |
| 0x1a5b-1a94 | 58 | save_gap1a5b | - | 7 |
| 0x1a95 | 1 | save_1a95 | - | 6 |
| 0x1a96-1acf | 58 | save_gap1a96 | - | 4 |
| 0x1ad0 | 1 | save_1ad0 | - | 5 |
| 0x1ad1-1b0a | 58 | save_gap1ad1 | - | 3 |
| 0x1b0b | 1 | save_1b0b | - | 6 |
| 0x1b0c-1b45 | 58 | save_gap1b0c | - | 3 |

## Game code that changes saved values (93)

| Address | Name | Updates |
|---|---|---|
| - | writes_50_vars_save_gap0f91_etc *(guessed)* | -, save_0fb4, save_1068, save_131a, save_139f, save_13a0, save_13a2, save_13af, save_13b0, save_13b5, save_13b6, save_13b9, save_13ba, save_13eb, save_1403, save_1433, save_144b, save_1583, save_166f, save_17d1, save_18f |
| d000:0000 | writes_37_vars_save_0f88_etc *(guessed)* | -, save_0f88, save_0f8a, save_0f8c, save_0f8e, save_0f90, save_0fb4, save_0ff0, save_1068, save_10a4, save_12c0, save_131a, save_13a0, save_13a2, save_13b0, save_13b2, save_13b6, save_13ba, save_13eb, save_1403, save_143 |
| d000:00ef | set_v0f56_const *(guessed)* | - |
| d000:0130 | add_sub_save_166f *(guessed)* | -, save_166f |
| d000:0256 | set_save_13a0_const *(guessed)* | save_13a0 |
| d000:029e | update_save_0f90_etc *(guessed)* | save_0f90, save_139f, save_13a0, save_13a2 |
| d000:0786 | writes_11_vars_save_gap0f91_etc *(guessed)* | save_0fb4, save_0ff0, save_1068, save_10a4, save_12c0, save_gap0f91, save_gap0fb6, save_gap0ff2, save_gap106a, save_gap10a6, save_gap12c1 |
| d000:3d98 | writes_8_vars_save_0fb4_etc *(guessed)* | save_0fb4, save_0ff0, save_1068, save_10a4, save_gap0fb6, save_gap0ff2, save_gap106a, save_gap10a6 |
| d000:3ee2 | update_save_0fb4_etc *(guessed)* | save_0fb4, save_0ff0 |
| d000:3f0a | update_save_1068_etc *(guessed)* | save_1068, save_10a4 |
| d000:3f24 | add_to_save_gap10a6 *(guessed)* | save_gap10a6 |
| d000:3f48 | add_to_save_gap10a6 *(guessed)* | save_gap10a6 |
| d000:3f68 | add_to_save_gap10a6 *(guessed)* | save_gap10a6 |
| d000:3f88 | add_to_save_gap10a6 *(guessed)* | save_gap10a6 |
| d000:492e | load_save_139f_etc_from_rom *(guessed)* | save_139f, save_gap13a3 |
| d000:497e | load_save_0f90_from_rom *(guessed)* | save_0f90 |
| d000:4992 | set_save_gap10a6_const *(guessed)* | save_gap10a6 |
| d000:49ec | writes_7_vars_save_gap0f91_etc *(guessed)* | save_0fb4, save_0ff0, save_1068, save_10a4, save_gap0f91, save_gap0ff2, save_gap10a6 |
| d000:4abe | set_bits_save_gap131b *(guessed)* | save_gap131b |
| d000:4af8 | set_v0f5b_const *(guessed)* | - |
| d000:5512 | add_sub_save_13af_etc *(guessed)* | save_13af, save_13b0 |
| d000:55a2 | clear_bits_v0f5b *(guessed)* | - |
| d000:55d4 | clear_bits_v0f5b *(guessed)* | - |
| d000:5605 | add_sub_save_1583_etc *(guessed)* | save_1583, save_166f, save_gap1585, save_gap1671 |
| d000:566b | add_sub_save_1583_etc *(guessed)* | save_1583, save_166f |
| d000:57f4 | sub_from_save_1583_etc *(guessed)* | save_1583, save_166f, save_gap1585, save_gap1671 |
| d000:582e | sub_from_save_1583_etc *(guessed)* | save_1583, save_166f, save_gap1585, save_gap1671 |
| d000:589e | writes_6_vars_save_13af_etc *(guessed)* | save_13af, save_13b0, save_1583, save_166f, save_gap1585, save_gap1671 |
| d000:596f | writes_6_vars_save_13af_etc *(guessed)* | save_13af, save_13b0, save_1583, save_166f, save_gap1585, save_gap1671 |
| d000:5a32 | writes_10_vars_save_13b5_etc *(guessed)* | save_13b5, save_13b6, save_1a5a, save_1a95, save_1ad0, save_1b0b, save_gap1a5b, save_gap1a96, save_gap1ad1, save_gap1b0c |
| d000:5ace | add_to_save_1a95_etc *(guessed)* | save_1a95, save_gap1a96 |
| d000:5d80 | add_to_save_0fb4_etc *(guessed)* | save_0fb4, save_13eb |
| d000:5dfe | add_to_save_1068_etc *(guessed)* | save_1068, save_1433, save_gap106a, save_gap1435 |
| d000:71d6 | set_save_13a0_const *(guessed)* | save_13a0 |
| d000:71ec | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:72be | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:730a | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:731a | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7602 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7612 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7648 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7678 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:76ae | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:76de | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7782 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:77be | add_sub_save_139f_etc *(guessed)* | save_0f90_work, save_139f, save_13a0, save_166f |
| d000:7896 | add_to_save_13a0_etc *(guessed)* | -, save_13a0, save_1583 |
| d000:794a | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:795c | add_sub_save_13a0 *(guessed)* | save_13a0 |
| d000:797e | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:798e | add_sub_save_13a0 *(guessed)* | save_13a0 |
| d000:79dc | add_to_save_13a0_etc *(guessed)* | save_13a0, save_13af, save_13b0, save_13b1, save_13b2 |
| d000:7aea | add_to_save_13a0_etc *(guessed)* | save_13a0, save_13af, save_13b0 |
| d000:7b2c | writes_7_vars_save_13a0_etc *(guessed)* | save_13a0, save_13b5, save_13b6, save_13b9, save_13ba, save_1a5a, save_gap1a5b |
| d000:7ca0 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7d02 | add_to_save_13a0 *(guessed)* | -, save_13a0 |
| d000:7d6e | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7d78 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7d88 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7d92 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7d9c | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7de8 | add_to_save_13a0_etc *(guessed)* | save_13a0, save_1a5a |
| d000:7e70 | write_save_13a0 *(guessed)* | save_13a0 |
| d000:7e7c | add_to_save_13a0 *(guessed)* | -, save_13a0 |
| d000:7ece | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7f16 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7f46 | add_to_save_131a_etc *(guessed)* | save_131a, save_13a0, save_gap131b |
| d000:7f82 | add_sub_save_13a0 *(guessed)* | save_13a0 |
| d000:7fd8 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:7ff6 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:802a | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:805a | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:80e0 | sub_from_v0cb4 *(guessed)* | - |
| d000:8152 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:815c | add_sub_save_13a0_etc *(guessed)* | -, save_13a0, save_17d1 |
| d000:81d0 | add_to_save_13a0 *(guessed)* | save_13a0 |
| d000:81e2 | set_save_13a0_const *(guessed)* | save_13a0 |
| d000:81f2 | writes_8_vars_save_0f88_etc *(guessed)* | save_0f88, save_0f89, save_0f8a, save_0f8b, save_0f8c, save_0f8d, save_0f8e, save_0f8f |
| d000:82ac | set_v0f56_const *(guessed)* | - |
| d000:82d2 | writes_11_vars_save_0f88_etc *(guessed)* | -, save_0f88, save_0f89, save_0f8a, save_0f8b, save_0f8c, save_0f8d, save_0f8e, save_0f8f, save_1583, save_166f |
| e000:bd4a | writes_12_vars_save_1847_etc *(guessed)* | save_1847, save_18bd, save_18f8, save_196e, save_19e4, save_1a1f, save_gap1849, save_gap18be, save_gap18fa, save_gap1970, save_gap19e5, save_gap1a20 |
| e000:bd96 | writes_6_vars_save_1583_etc *(guessed)* | save_1583, save_166f, save_17d1, save_gap1585, save_gap1671, save_gap17d3 |
| e000:bdb2 | writes_8_vars_save_1847_etc *(guessed)* | save_1847, save_18bd, save_18f8, save_196e, save_gap1849, save_gap18be, save_gap18fa, save_gap1970 |
| e000:bdd8 | writes_8_vars_save_1847_etc *(guessed)* | save_1847, save_18bd, save_18f8, save_196e, save_gap1849, save_gap18be, save_gap18fa, save_gap1970 |
| e000:be10 | modify_save_18bd_etc *(guessed)* | save_18bd, save_gap18be |
| e000:be58 | writes_6_vars_save_1583_etc *(guessed)* | save_1583, save_166f, save_17d1, save_gap1585, save_gap1671, save_gap17d3 |
| f000:0000 reset | reset | -, save_0f88, save_0f8a, save_0f8c, save_0f8e, save_0f90, save_0fb4, save_0ff0, save_1068, save_10a4, save_12c0, save_131a, save_13a0, save_13a2, save_13b0, save_13b2, save_13b6, save_13ba, save_13eb, save_1403, save_143 |
| f000:0141 | load_save_gap10a6_from_rom *(guessed)* | save_gap10a6 |
| f000:0194 | set_save_gap0ff2_const *(guessed)* | save_gap0ff2 |
| f000:0aae | writes_6_vars_save_196e_etc *(guessed)* | save_196e, save_19e4, save_1a1f, save_gap1970, save_gap19e5, save_gap1a20 |
| f000:8600 | load_save_13a0_from_rom *(guessed)* | save_13a0 |
| f000:8770 | load_save_13a0_from_rom *(guessed)* | save_13a0 |
| f000:8828 | load_save_13a0_from_rom *(guessed)* | save_13a0 |
