---
id: digimon-tamers-battle-spirit-ver-1-5-save-map
title: "Digimon Tamers: Battle Spirit Ver. 1.5 — Save map"
sidebar_label: "Save map"
slug: /titles/digimon-tamers-battle-spirit-ver-1-5-save-map
---

# Digimon Tamers: Battle Spirit Ver. 1.5: save map

Part of [Digimon Tamers: Battle Spirit Ver. 1.5](/titles/digimon-tamers-battle-spirit-ver-1-5#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** Tested edit: cleared_mask (field 1), 0 to 15, only with a later build (not released yet). Give it as `--value` `15`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Saved fields (180)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x1004a-1004f | 6 | sram_004a | - | 4 |
| SRAM window 0x10050-10051 | 2 | sram_0050 | - | 3 |
| SRAM window 0x10052-10057 | 6 | sram_0052 | - | 27 |
| SRAM window 0x10058 | 1 | sram_0058 | - | 3 |
| SRAM window 0x10059 | 1 | sram_0059 | - | 3 |
| SRAM window 0x1005a | 1 | sram_005a | - | 3 |
| SRAM window 0x1005b | 1 | sram_005b | - | 4 |
| SRAM window 0x1005c-1005d | 2 | sram_005c | - | 5 |
| SRAM window 0x1005e-1005f | 2 | sram_005e | - | 1 |
| SRAM window 0x10060-10061 | 2 | sram_0060 | - | 1 |
| SRAM window 0x10062-10063 | 2 | sram_0062 | - | 2 |
| SRAM window 0x10064-10065 | 2 | sram_0064 | - | 1 |
| SRAM window 0x10066-10067 | 2 | sram_0066 | - | 3 |
| SRAM window 0x10068-10069 | 2 | sram_0068 | - | 5 |
| SRAM window 0x1006a-1008f | 38 | sram_006a | - | 13 |
| SRAM window 0x10090-10091 | 2 | sram_0090 | - | 6 |
| SRAM window 0x10092-10093 | 2 | sram_0092 | - | 6 |
| SRAM window 0x10094-10097 | 4 | sram_0094 | - | 1 |
| SRAM window 0x10098-10099 | 2 | sram_0098 | - | 2 |
| SRAM window 0x1009a-1009b | 2 | sram_009a | - | 1 |
| SRAM window 0x1009c | 1 | sram_009c | - | 1 |
| SRAM window 0x1009d-100af | 19 | sram_009d | - | 1 |
| SRAM window 0x100b0-100b1 | 2 | sram_00b0 | - | 2 |
| SRAM window 0x100b2-100c1 | 16 | sram_00b2 | - | 1 |
| SRAM window 0x100c2-100c3 | 2 | sram_00c2 | - | 4 |
| SRAM window 0x100c4-100c5 | 2 | sram_00c4 | - | 3 |
| SRAM window 0x100c6-100c7 | 2 | sram_00c6 | - | 4 |
| SRAM window 0x100c8-100c9 | 2 | sram_00c8 | - | 2 |
| SRAM window 0x100ca-1015d | 148 | sram_00ca | - | 1 |
| SRAM window 0x1015e | 1 | sram_015e | - | 1 |
| SRAM window 0x10170 | 1 | sram_0170 | - | 2 |
| SRAM window 0x10171-10173 | 3 | sram_0171 | - | 0 |
| SRAM window 0x10174-10175 | 2 | sram_0174 | - | 3 |
| SRAM window 0x10176-101b3 | 62 | sram_0176 | - | 14 |
| SRAM window 0x101ce-101cf | 2 | sram_01ce | - | 8 |
| SRAM window 0x101d0-101d1 | 2 | sram_01d0 | - | 8 |
| SRAM window 0x101d2-101d3 | 2 | sram_01d2 | - | 7 |
| SRAM window 0x101d4-101dd | 10 | sram_01d4 | - | 8 |
| SRAM window 0x101de-101df | 2 | sram_01de | - | 2 |
| SRAM window 0x101e0-101e1 | 2 | sram_01e0 | - | 2 |
| SRAM window 0x101e2-101e9 | 8 | sram_01e2 | - | 10 |
| SRAM window 0x101ea-101eb | 2 | sram_01ea | - | 14 |
| SRAM window 0x101ec-101ed | 2 | sram_01ec | - | 13 |
| SRAM window 0x101ee-1020d | 32 | sram_01ee | - | 46 |
| SRAM window 0x1020e-1020f | 2 | sram_020e | - | 5 |
| SRAM window 0x10210-10211 | 2 | sram_0210 | - | 5 |
| SRAM window 0x10212-10213 | 2 | sram_0212 | - | 4 |
| SRAM window 0x10214-1024d | 58 | sram_0214 | - | 87 |
| SRAM window 0x1024e-1024f | 2 | sram_024e | - | 1 |
| SRAM window 0x10250-10251 | 2 | sram_0250 | - | 1 |
| SRAM window 0x1028e-1028f | 2 | sram_028e | - | 1 |
| SRAM window 0x10290-10291 | 2 | sram_0290 | - | 1 |
| SRAM window 0x102ce-102cf | 2 | sram_02ce | - | 3 |
| SRAM window 0x102d0-102d1 | 2 | sram_02d0 | - | 4 |
| SRAM window 0x102d2-102d3 | 2 | sram_02d2 | - | 5 |
| SRAM window 0x102d4-102d5 | 2 | sram_02d4 | - | 5 |
| SRAM window 0x102d6-102d7 | 2 | sram_02d6 | - | 6 |
| SRAM window 0x102d8-102d9 | 2 | sram_02d8 | - | 4 |
| SRAM window 0x102da-1030f | 54 | sram_02da | - | 4 |
| SRAM window 0x10310-10311 | 2 | sram_0310 | - | 3 |
| SRAM window 0x10312-10313 | 2 | sram_0312 | - | 3 |
| SRAM window 0x10314-1032f | 28 | sram_0314 | - | 2 |
| SRAM window 0x10330-10331 | 2 | sram_0330 | - | 4 |
| SRAM window 0x10332-10333 | 2 | sram_0332 | - | 4 |
| SRAM window 0x10334-10335 | 2 | sram_0334 | - | 4 |
| SRAM window 0x10336-10337 | 2 | sram_0336 | - | 2 |
| SRAM window 0x10338-1034f | 24 | sram_0338 | - | 1 |
| SRAM window 0x10350-10351 | 2 | sram_0350 | - | 2 |
| SRAM window 0x10352-10353 | 2 | sram_0352 | - | 2 |
| SRAM window 0x10354-10355 | 2 | sram_0354 | - | 2 |
| SRAM window 0x10356-10357 | 2 | sram_0356 | - | 2 |
| SRAM window 0x10358-10359 | 2 | sram_0358 | - | 2 |
| SRAM window 0x1035a-1035b | 2 | sram_035a | - | 2 |
| SRAM window 0x1035c-1036f | 20 | sram_035c | - | 1 |
| SRAM window 0x10370 | 1 | sram_0370 | - | 2 |
| SRAM window 0x10371 | 1 | sram_0371 | - | 1 |
| SRAM window 0x10372-10373 | 2 | sram_0372 | - | 3 |
| SRAM window 0x10374-10375 | 2 | sram_0374 | - | 3 |
| SRAM window 0x10376-10377 | 2 | sram_0376 | - | 1 |
| SRAM window 0x10378-10379 | 2 | sram_0378 | - | 1 |
| SRAM window 0x1037a-1037b | 2 | sram_037a | - | 1 |
| SRAM window 0x1037c-1037d | 2 | sram_037c | - | 1 |
| SRAM window 0x1037e-1037f | 2 | sram_037e | - | 0 |
| SRAM window 0x10380-10381 | 2 | sram_0380 | - | 1 |
| SRAM window 0x1038a-103bd | 52 | sram_038a | - | 139 |
| SRAM window 0x103c6-103c7 | 2 | sram_03c6 | - | 2 |
| SRAM window 0x103c8-103c9 | 2 | sram_03c8 | - | 2 |
| SRAM window 0x103ca-103cb | 2 | sram_03ca | - | 4 |
| SRAM window 0x103cc | 1 | sram_03cc | - | 2 |
| SRAM window 0x103cd | 1 | sram_03cd | - | 6 |
| SRAM window 0x103ce-103cf | 2 | sram_03ce | - | 2 |
| SRAM window 0x103d0-103d1 | 2 | sram_03d0 | - | 1 |
| SRAM window 0x103d2-103d3 | 2 | sram_03d2 | - | 1 |
| SRAM window 0x103d4-103d5 | 2 | sram_03d4 | - | 9 |
| SRAM window 0x103d6-103d7 | 2 | sram_03d6 | - | 1 |
| SRAM window 0x103de-103df | 2 | sram_03de | - | 1 |
| SRAM window 0x103e0-103e1 | 2 | sram_03e0 | - | 1 |
| SRAM window 0x103e2-103e3 | 2 | sram_03e2 | - | 1 |
| SRAM window 0x103e4-103e5 | 2 | sram_03e4 | - | 3 |
| SRAM window 0x103e6-103e7 | 2 | sram_03e6 | - | 0 |
| SRAM window 0x103e8-103e9 | 2 | sram_03e8 | - | 8 |
| SRAM window 0x103ea-103eb | 2 | sram_03ea | - | 4 |
| SRAM window 0x103ec-104c6 | 219 | sram_03ec | - | 2 |
| SRAM window 0x104c7-104c8 | 2 | sram_04c7 | - | 2 |
| SRAM window 0x104c9-105e9 | 289 | sram_04c9 | - | 2 |
| SRAM window 0x1060c-10657 | 76 | sram_060c | - | 4 |
| SRAM window 0x10658 | 1 | sram_0658 | - | 4 |
| SRAM window 0x10659 | 1 | sram_0659 | - | 1 |
| SRAM window 0x1065a-1065b | 2 | sram_065a | - | 1 |
| SRAM window 0x1065c-1065d | 2 | sram_065c | - | 1 |
| SRAM window 0x1065e-1065f | 2 | sram_065e | - | 1 |
| SRAM window 0x10660-10661 | 2 | sram_0660 | - | 4 |
| SRAM window 0x10662-10663 | 2 | sram_0662 | - | 3 |
| SRAM window 0x10664-10665 | 2 | sram_0664 | - | 4 |
| SRAM window 0x10666-10667 | 2 | sram_0666 | - | 3 |
| SRAM window 0x10668-1066b | 4 | sram_0668 | - | 1 |
| SRAM window 0x1066c-1066d | 2 | sram_066c | - | 2 |
| SRAM window 0x1066e | 1 | sram_066e | - | 4 |
| SRAM window 0x1066f | 1 | sram_066f | - | 3 |
| SRAM window 0x10670-10683 | 20 | sram_0670 | - | 4 |
| SRAM window 0x1068c-10697 | 12 | sram_068c | - | 11 |
| SRAM window 0x10698-10699 | 2 | sram_0698 | - | 2 |
| SRAM window 0x1069a-1069b | 2 | sram_069a | - | 2 |
| SRAM window 0x1069c-1069d | 2 | sram_069c | - | 2 |
| SRAM window 0x1069e-1069f | 2 | sram_069e | - | 2 |
| SRAM window 0x106a0-106a1 | 2 | sram_06a0 | - | 3 |
| SRAM window 0x106a2-106b1 | 16 | sram_06a2 | - | 13 |
| SRAM window 0x106b2-106b3 | 2 | sram_06b2 | - | 1 |
| SRAM window 0x106b4-106b5 | 2 | sram_06b4 | - | 7 |
| SRAM window 0x106b6-106b7 | 2 | sram_06b6 | - | 1 |
| SRAM window 0x106b8-106b9 | 2 | sram_06b8 | - | 2 |
| SRAM window 0x106ba-106bb | 2 | sram_06ba | - | 3 |
| SRAM window 0x106bc-106bd | 2 | sram_06bc | - | 4 |
| SRAM window 0x106be-106bf | 2 | sram_06be | - | 4 |
| SRAM window 0x106c0-106c1 | 2 | sram_06c0 | - | 8 |
| SRAM window 0x106c2-106c3 | 2 | sram_06c2 | - | 4 |
| SRAM window 0x106c4-106c5 | 2 | sram_06c4 | - | 5 |
| SRAM window 0x106c6 | 1 | sram_06c6 | - | 2 |
| SRAM window 0x106c7-106c8 | 2 | sram_06c7 | - | 3 |
| SRAM window 0x106c9-106ca | 2 | sram_06c9 | - | 2 |
| SRAM window 0x106cb-106cc | 2 | sram_06cb | - | 2 |
| SRAM window 0x106cd-106ce | 2 | sram_06cd | - | 1 |
| SRAM window 0x106cf-106d0 | 2 | sram_06cf | - | 6 |
| SRAM window 0x106d1-106d2 | 2 | sram_06d1 | - | 1 |
| SRAM window 0x106d3-106d4 | 2 | sram_06d3 | - | 2 |
| SRAM window 0x106d5-106d6 | 2 | sram_06d5 | - | 2 |
| SRAM window 0x106d7-106d8 | 2 | sram_06d7 | - | 4 |
| SRAM window 0x106d9-106da | 2 | sram_06d9 | - | 6 |
| SRAM window 0x106db-106dc | 2 | sram_06db | - | 6 |
| SRAM window 0x106dd-106df | 3 | sram_06dd | - | 3 |
| SRAM window 0x106e0-106e1 | 2 | sram_06e0 | - | 4 |
| SRAM window 0x106e2-106e3 | 2 | sram_06e2 | - | 1 |
| SRAM window 0x106e4-106e5 | 2 | sram_06e4 | - | 1 |
| SRAM window 0x106e6-106e7 | 2 | sram_06e6 | - | 1 |
| SRAM window 0x106e8-106e9 | 2 | sram_06e8 | - | 1 |
| SRAM window 0x106ea-106eb | 2 | sram_06ea | - | 0 |
| SRAM window 0x106ec-106ed | 2 | sram_06ec | - | 3 |
| SRAM window 0x106ee-106ef | 2 | sram_06ee | - | 1 |
| SRAM window 0x106f0-106f1 | 2 | sram_06f0 | - | 3 |
| SRAM window 0x106f2-106f3 | 2 | sram_06f2 | - | 1 |
| SRAM window 0x106f4-106f5 | 2 | sram_06f4 | - | 2 |
| SRAM window 0x106f6-106f7 | 2 | sram_06f6 | - | 0 |
| SRAM window 0x106f8-106f9 | 2 | sram_06f8 | - | 2 |
| SRAM window 0x106fa-106fb | 2 | sram_06fa | - | 0 |
| SRAM window 0x106fc-106fd | 2 | sram_06fc | - | 1 |
| SRAM window 0x106fe-106ff | 2 | sram_06fe | - | 0 |
| SRAM window 0x10700-10701 | 2 | sram_0700 | - | 1 |
| SRAM window 0x10702-10703 | 2 | sram_0702 | - | 0 |
| SRAM window 0x10704-10705 | 2 | sram_0704 | - | 2 |
| SRAM window 0x10706-1070e | 9 | sram_0706 | - | 5 |
| SRAM window 0x1070f-10710 | 2 | sram_070f | - | 1 |
| SRAM window 0x10711-10712 | 2 | sram_0711 | - | 2 |
| SRAM window 0x10713-10714 | 2 | sram_0713 | - | 2 |
| SRAM window 0x10715-1071d | 9 | sram_0715 | - | 4 |
| SRAM window 0x10726-10727 | 2 | sram_0726 | - | 1 |
| SRAM window 0x10728-10729 | 2 | sram_0728 | - | 1 |
| SRAM window 0x1072a-1072b | 2 | sram_072a | - | 2 |
| SRAM window 0x10730-1073b | 12 | sram_0730 | - | 1 |
| SRAM window 0x1073c-1073d | 2 | sram_073c | - | 2 |
| SRAM window 0x1073e-10899 | 348 | sram_073e | - | 3 |

## Game code that changes saved values (179)

| Address | Name | Updates |
|---|---|---|
| - | writes_16_vars_sram_0052_etc *(guessed)* | -, scratch_f910, sram_0052, sram_00c2_work, sram_0170, sram_038a, sram_03d0_work, sram_03d4, sram_03e8, sram_066e, sram_066f, sram_06db, sram_06dd, sram_06ec, sram_06f4, sram_072a |
| 4000:0b5a | writes_14_vars_sram_0062_etc *(guessed)* | -, scratch_f910, sram_0062, sram_03cc, sram_03cd, sram_03ce, sram_03d0, sram_03d2, sram_03d4, sram_03d6, sram_03e2, sram_03e4, sram_03e8, sram_072a |
| 4000:0fba | write_sram_03de_etc *(guessed)* | sram_03de, sram_03e0 |
| 4000:10fa | sub_from_sram_03cd_etc *(guessed)* | -, scratch_f910, sram_03cd, sram_03ce |
| 4000:1316 | write_sram_01ea_etc *(guessed)* | sram_01ea, sram_01ec, sram_0372, sram_0374 |
| 4000:148b | write_sram_01ea_etc *(guessed)* | sram_01ea, sram_01ec, sram_0372, sram_0374 |
| 4000:160b | write_sram_01ea_etc *(guessed)* | -, sram_01ea, sram_01ec, sram_0372, sram_0374 |
| 4000:1f6e | write_sram_060c_etc *(guessed)* | sram_060c, sram_0658 |
| 4000:202a | writes_9_vars_sram_060c_etc *(guessed)* | -, sram_060c, sram_0658, sram_065a, sram_065c, sram_065e, sram_0668, sram_06e8, sram_0715 |
| 4000:211e | sub_from_sram_060c_etc *(guessed)* | -, sram_060c, sram_0658 |
| 4000:27fb | add_to_sram_03d0_work_etc *(guessed)* | scratch_f910, sram_03d0_work |
| 4000:2b88 | load_sram_00c2_work_etc_from_rom *(guessed)* | -, scratch_f910, sram_00c2_work, sram_00c6_work |
| 4000:32e4 | write_sram_03cc_etc *(guessed)* | sram_03cc, sram_0660, sram_0664 |
| 4000:33e0 | sub_from_sram_0660_etc *(guessed)* | -, sram_0660, sram_0662, sram_0664, sram_0666 |
| 4000:35da | set_sram_03d0_work_etc_const *(guessed)* | -, sram_00c2_work, sram_00c6_work, sram_03d0_work |
| 4000:38c4 | set_sram_066c_etc_const *(guessed)* | sram_066c, sram_066e, sram_066f |
| 4000:3930 | add_sub_sram_066e_etc *(guessed)* | -, sram_03d0_work, sram_066e, sram_066f, sram_0670 |
| 4000:3adb | write_sram_066e_etc *(guessed)* | -, sram_066e, sram_0670 |
| 4000:3b5c | add_to_sram_066c_etc *(guessed)* | sram_00c2_work, sram_066c |
| 4000:3fc0 | writes_10_vars_sram_06f8_etc *(guessed)* | -, sram_06f8, sram_06fc, sram_0700, sram_0704, sram_0706, sram_070f, sram_0711, sram_0713, sram_0715 |
| 4000:40e8 | add_to_sram_06f8_etc *(guessed)* | -, scratch_f910, sram_06f8, sram_0711 |
| 4000:54a9 | set_sram_06e0_const *(guessed)* | sram_06e0 |
| 4000:54c4 | set_vc0a0_const *(guessed)* | - |
| 4000:55a6 | add_sub_sram_03d0_work *(guessed)* | sram_03d0_work |
| 4000:583e | sub_from_vc058 *(guessed)* | - |
| 4000:5929 | set_bits_sram_03d4 *(guessed)* | sram_03d4 |
| 4000:7e72 | sub_from_vc058 *(guessed)* | - |
| 4000:8296 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 4000:a208 | copy_into_sram_00c2_work *(guessed)* | sram_00c2_work |
| 4000:be33 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 4000:c040 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 4000:cb58 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 4000:ce06 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 4000:d18d | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 4000:d2f0 | update_sram_038a_etc *(guessed)* | -, sram_038a, sram_038a_work |
| 4000:d346 | add_sub_sram_038a *(guessed)* | -, sram_038a |
| 4000:d3e4 | load_sram_038a_from_rom *(guessed)* | -, sram_038a |
| 4000:d4c7 | sub_from_sram_038a *(guessed)* | -, sram_038a |
| 4000:d66d | load_sram_038a_from_rom *(guessed)* | -, sram_038a |
| 4000:d73e | add_to_sram_038a *(guessed)* | -, sram_038a |
| 4000:d830 | clear_bits_sram_038a *(guessed)* | -, sram_038a |
| 4000:fc04 | writes_12_vars_sram_004a_etc *(guessed)* | sram_004a, sram_0050, sram_0052, sram_0058, sram_0059, sram_005a, sram_005b, sram_005c, sram_005e, sram_0066, sram_0068, sram_006a |
| 4000:fc81 | writes_9_vars_sram_0050_etc *(guessed)* | sram_0050, sram_0058, sram_0059, sram_005a, sram_005b, sram_005c, sram_0068, sram_006a, sram_0370 |
| 4000:fde3 | write_sram_004a_etc *(guessed)* | sram_004a, sram_0052 |
| 5000:0924 | set_sram_03d0_work_etc_const *(guessed)* | -, sram_00c2_work, sram_00c6_work, sram_03d0_work |
| 5000:0970 | write_vc00c *(guessed)* | - |
| 5000:0a22 | write_vc00c *(guessed)* | - |
| 5000:0b1f | copy_into_vc008 *(guessed)* | - |
| 5000:0bd5 | write_vc00c *(guessed)* | - |
| 5000:0dae | load_v0080_from_rom *(guessed)* | - |
| 5000:1ca5 | add_to_vf886 *(guessed)* | - |
| 5000:1cc4 | write_vf886 *(guessed)* | - |
| 5000:2132 | write_sram_060c_etc *(guessed)* | sram_060c, sram_0658, sram_0659, sram_0670 |
| 5000:23e4 | write_sram_0058_work *(guessed)* | sram_0058_work |
| 5000:24bb | write_scratch_f910 *(guessed)* | scratch_f910 |
| 5000:26bb | write_scratch_f910 *(guessed)* | scratch_f910 |
| 5000:2852 | write_scratch_f910 *(guessed)* | scratch_f910 |
| 5000:2f0c | writes_14_vars_sram_01ce_etc *(guessed)* | sram_01ce, sram_01d0, sram_01d2, sram_01d4, sram_01de, sram_01e0, sram_01e2, sram_01ea, sram_01ec, sram_01ee, sram_020e, sram_0210, sram_0212, sram_0214 |
| 5000:2f8c | write_sram_01d4_etc *(guessed)* | sram_01d4, sram_01ee, sram_0214 |
| 5000:3264 | write_sram_01ea_etc *(guessed)* | sram_01ea, sram_01ec, sram_0214 |
| 5000:3357 | add_sub_sram_01de_etc *(guessed)* | sram_01de, sram_01e0, sram_01e2, sram_01ee, sram_0214 |
| 5000:378f | write_sram_01ee_etc *(guessed)* | sram_01ee, sram_0214 |
| 5000:3935 | load_sram_01ee_etc_from_rom *(guessed)* | sram_01ee, sram_0214 |
| 5000:3b9e | set_sram_0730_etc_const *(guessed)* | sram_0730, sram_073c, sram_073e |
| 5000:4024 | add_to_sram_038a_work_etc *(guessed)* | -, sram_038a_work, sram_06b8_work |
| 5000:4165 | add_sub_v0690 *(guessed)* | - |
| 5000:45b8 | write_sram_038a_work *(guessed)* | -, sram_038a_work |
| 5000:50e2 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 5000:58c0 | writes_6_vars_sram_01ce_etc *(guessed)* | -, sram_0058_work, sram_01ce, sram_01d0, sram_01d2, sram_01ea |
| 5000:5cf7 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 5000:5db0 | set_sram_01ce_etc_const *(guessed)* | sram_01ce, sram_01d0, sram_01d2, sram_01ea, sram_01ec |
| 5000:605f | set_sram_01ce_etc_const *(guessed)* | sram_01ce, sram_01d0, sram_01d2, sram_01ea |
| 5000:a180 | set_sram_0052_const *(guessed)* | sram_0052 |
| 5000:a1fd | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 5000:a3dc | copy_into_scratch_fe04 *(guessed)* | scratch_fe04 |
| 5000:a62f | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 5000:ffd0 | set_scratch_f910_const *(guessed)* | -, scratch_f910 |
| 6000:06d2 | write_scratch_f910 *(guessed)* | -, scratch_f910 |
| 6000:0c05 | write_vc058 *(guessed)* | - |
| 6000:0e98 | writes_7_vars_sram_0090_work_etc *(guessed)* | -, sram_0090_work, sram_0092_work, sram_00c2_work, sram_00c4_work, sram_00c6_work, sram_00c8_work |
| 6000:0f2c | writes_9_vars_sram_0090_etc *(guessed)* | -, sram_0090, sram_0092, sram_0098, sram_00b0, sram_00c2, sram_00c4, sram_00c6, sram_00c8 |
| 6000:0ff1 | update_sram_0090_etc *(guessed)* | sram_0090, sram_0092, sram_00c2, sram_00c6 |
| 6000:101d | set_sram_0090_etc_const *(guessed)* | sram_0090, sram_0092, sram_00c6 |
| 6000:1031 | set_sram_0090_etc_const *(guessed)* | sram_0090, sram_0092, sram_00c2, sram_00c4 |
| 6000:104a | write_sram_00c2_work *(guessed)* | sram_00c2_work |
| 6000:17e7 | write_sram_00c2_work *(guessed)* | sram_00c2_work |
| 6000:38ec | writes_9_vars_sram_06e0_etc *(guessed)* | sram_06e0, sram_06e2, sram_06e4, sram_06e6, sram_06ec, sram_06ee, sram_06f0, sram_06f2, sram_06f4 |
| 6000:39df | set_sram_06e0_etc_const *(guessed)* | scratch_f910, sram_06e0 |
| 6000:3a1a | add_sub_vc6f0 *(guessed)* | - |
| 6000:3a88 | add_sub_vc6f0 *(guessed)* | - |
| 6000:3af6 | add_sub_sram_06e0_etc *(guessed)* | -, sram_06e0, sram_06f0 |
| 6000:3b64 | add_sub_vc6f0 *(guessed)* | - |
| 6000:3bd2 | add_sub_vc6f0 *(guessed)* | - |
| 6000:3c40 | add_sub_vc6f0 *(guessed)* | - |
| 6000:3cb8 | add_sub_vc6f0 *(guessed)* | - |
| 6000:3d26 | add_sub_vc6f0 *(guessed)* | - |
| 6000:3d94 | add_sub_vc6f0 *(guessed)* | - |
| 6000:3e02 | add_sub_vc6f0 *(guessed)* | - |
| 6000:68e0 | write_sram_00c2_work_etc *(guessed)* | sram_00c2_work, sram_00c6_work |
| 6000:6c4d | set_sram_0090_etc_const *(guessed)* | sram_0090, sram_0092 |
| 6000:7fc8 | set_sram_00c2_work_etc_const *(guessed)* | scratch_f910, sram_00c2_work |
| 6000:85ba | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 6000:863e | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 6000:8731 | set_sram_00c2_work_etc_const *(guessed)* | scratch_f910, sram_00c2_work, sram_00c6_work |
| 6000:895b | set_sram_00c2_work_etc_const *(guessed)* | sram_00c2_work, sram_00c6_work |
| 6000:8f88 | set_sram_01ea_etc_const *(guessed)* | sram_01ea, sram_01ec |
| 6000:9372 | writes_23_vars_sram_02ce_etc *(guessed)* | sram_02ce, sram_02d0, sram_02d2, sram_02d4, sram_02d6, sram_02d8, sram_02da, sram_0310, sram_0312, sram_0314, sram_0330, sram_0332, sram_0334, sram_0336, sram_0338, sram_0350, sram_0352, sram_0354, sram_0356, sram_0358,  |
| 6000:93c4 | set_sram_02ce_const *(guessed)* | sram_02ce |
| 6000:a8cc | writes_6_vars_sram_02d0_etc *(guessed)* | sram_02d0, sram_02d2, sram_02d4, sram_02d6, sram_0310, sram_0330 |
| 6000:a952 | add_to_sram_0174_etc *(guessed)* | sram_0174, sram_0176 |
| 6000:a9bc | copy_into_sram_0214 *(guessed)* | sram_0214 |
| 6000:b477 | update_sram_0376_etc *(guessed)* | sram_0376, sram_0378, sram_037a, sram_037c |
| 6000:b4a0 | set_sram_03d0_work_const *(guessed)* | sram_03d0_work |
| 6000:b5a1 | set_bits_sram_03d4_etc *(guessed)* | sram_03d4, sram_03e8, sram_03ea |
| 6000:b5f6 | sub_from_sram_03d4_etc *(guessed)* | sram_03d4, sram_03e8 |
| 6000:b6be | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 6000:b85b | set_sram_0660_etc_const *(guessed)* | sram_0660, sram_0662, sram_0664, sram_0666 |
| 6000:b8c3 | set_bits_sram_03d4_etc *(guessed)* | sram_03d4, sram_03e8, sram_03ea |
| 7000:1f00 | set_bits_sram_03d4_etc *(guessed)* | scratch_f910, sram_03d4 |
| 7000:2061 | update_sram_03e8_etc *(guessed)* | sram_03e8, sram_03ea, sram_03ec, sram_04c7, sram_04c9 |
| 7000:86c2 | load_sram_005a_etc_from_rom *(guessed)* | sram_005a, sram_005b, sram_005c, sram_0068, sram_073c |
| 7000:8750 | add_to_sram_006a_etc *(guessed)* | scratch_fe04, sram_0058_work, sram_006a |
| 7000:8952 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 7000:8a38 | set_sram_0332_etc_const *(guessed)* | scratch_f910, sram_0332, sram_0334 |
| 7000:8e7c | update_sram_0052_etc *(guessed)* | sram_0052, sram_0058, sram_0059, sram_0170 |
| 7000:9d01 | clear_bits_sram_0330_etc *(guessed)* | sram_0330, sram_0332, sram_0334 |
| 7000:cec4 | writes_14_vars_sram_01ce_etc *(guessed)* | sram_01ce, sram_01d0, sram_020e, sram_0210, sram_024e, sram_0250, sram_028e, sram_0290, sram_0330, sram_0332, sram_0334, sram_0336, sram_0370, sram_0380 |
| 7000:d9df | writes_6_vars_sram_01ce_etc *(guessed)* | sram_01ce, sram_01d0, sram_01d2, sram_020e, sram_0210, sram_0212 |
| 7000:db11 | writes_6_vars_sram_01ce_etc *(guessed)* | sram_01ce, sram_01d0, sram_01d2, sram_020e, sram_0210, sram_0212 |
| 7000:dbe6 | writes_6_vars_sram_01ce_etc *(guessed)* | sram_01ce, sram_01d0, sram_01d2, sram_020e, sram_0210, sram_0212 |
| 7000:df30 | write_sram_01ea_etc *(guessed)* | sram_01ea, sram_01ec |
| 7000:e24f | copy_into_sram_0214 *(guessed)* | sram_0214 |
| 7000:e2c0 | load_sram_0058_work_etc_from_rom *(guessed)* | scratch_fe04, sram_0058_work |
| 7000:e41d | update_sram_0058_work_etc *(guessed)* | scratch_fe04, sram_0058_work |
| 7000:e7c0 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 7000:ea80 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 7000:eb33 | set_scratch_fe04_const *(guessed)* | scratch_fe04 |
| 7000:ecbc | set_scratch_fe04_const *(guessed)* | scratch_fe04 |
| 7000:edda | set_sram_0052_etc_const *(guessed)* | scratch_fe04, sram_0052 |
| 7000:ffb0 | writes_6_vars_sram_0068_etc *(guessed)* | -, scratch_f910, sram_0058_work, sram_0068, sram_015e, sram_038a_work |
| 8000:03fc | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 8000:062b | writes_6_vars_sram_005c_etc *(guessed)* | scratch_f910, sram_005c, sram_0060, sram_0062, sram_0064, sram_006a |
| 8000:0a39 | set_bits_sram_0050_etc *(guessed)* | sram_0050, sram_0052, sram_0068, sram_006a |
| 8000:0c03 | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 8000:0cbe | set_scratch_f910_const *(guessed)* | scratch_f910 |
| 8000:0ef9 | update_sram_03d0_work_etc *(guessed)* | sram_00c2_work, sram_03d0_work |
| 8000:1a3f | write_sram_00c6_work *(guessed)* | sram_00c6_work |
| 8000:2b02 | writes_10_vars_sram_038a_etc *(guessed)* | -, sram_038a, sram_038a_work, sram_068c, sram_06a0, sram_06a2, sram_06c6, sram_06c7, sram_06c9, sram_06d1 |
| 8000:2d2e | add_sub_sram_038a *(guessed)* | -, sram_038a |
| 8000:2f99 | set_sram_038a_const *(guessed)* | -, sram_038a |
| 8000:2fba | set_bits_v03ae *(guessed)* | - |
| 8000:300e | set_clear_bits_sram_038a *(guessed)* | -, sram_038a |
| 8000:309e | add_to_sram_038a *(guessed)* | -, sram_038a |
| 8000:315c | set_clear_bits_sram_038a *(guessed)* | -, sram_038a |
| 8000:3488 | set_sram_0174_etc_const *(guessed)* | sram_0174, sram_0176 |
| 8000:3a9a | write_scratch_fe04 *(guessed)* | scratch_fe04 |
| 8000:3ae4 | write_scratch_fe04 *(guessed)* | scratch_fe04 |
| 8000:3b90 | write_scratch_fe04 *(guessed)* | scratch_fe04 |
| 8000:3c9e | write_scratch_fe04 *(guessed)* | scratch_fe04 |
| 8000:3eb0 | writes_19_vars_sram_06b2_etc *(guessed)* | sram_06b2, sram_06b4, sram_06b8, sram_06ba, sram_06bc, sram_06be, sram_06c0, sram_06c2, sram_06c4, sram_06c6, sram_06c7, sram_06cb, sram_06cd, sram_06cf, sram_06d3, sram_06d5, sram_06d7, sram_06d9, sram_06db |
| 8000:3f1b | writes_9_vars_sram_0698_etc *(guessed)* | -, sram_0698, sram_069a, sram_069c, sram_069e, sram_06a0, sram_06a2, sram_06b6, sram_06cb |
| 8000:40f6 | writes_15_vars_sram_038a_etc *(guessed)* | -, sram_038a, sram_038a_work, sram_06ba, sram_06bc, sram_06c0, sram_06c2, sram_06c4, sram_06cf, sram_06d3, sram_06d5, sram_06d7, sram_06d9, sram_06db, sram_06dd |
| 8000:43c3 | writes_9_vars_sram_038a_etc *(guessed)* | -, sram_038a, sram_06b4, sram_06b8, sram_06b8_work, sram_06ba, sram_06bc, sram_06be, sram_06c0 |
| 8000:4694 | set_clear_bits_sram_06b4 *(guessed)* | -, sram_06b4 |
| 8000:477a | sub_from_sram_06cf *(guessed)* | -, sram_06cf |
| 8000:5b86 | writes_6_vars_sram_0350_etc *(guessed)* | sram_0350, sram_0352, sram_0354, sram_0356, sram_0358, sram_035a |
| 8000:5bee | writes_10_vars_sram_02ce_etc *(guessed)* | sram_02ce, sram_02d0, sram_02d2, sram_02d4, sram_02d6, sram_02d8, sram_02da, sram_0310, sram_0312, sram_0314 |
| 8000:5e5b | load_vf92c_from_rom *(guessed)* | - |
| 8000:5f66 | add_to_vc064 *(guessed)* | - |
| 8000:5fe1 | clear_bits_sram_006a_work_etc *(guessed)* | -, sram_0066_work, sram_006a_work |
| 8000:60cf | writes_16_vars_sram_006a_etc *(guessed)* | -, sram_006a, sram_0090, sram_0092, sram_0094, sram_0098, sram_009a, sram_009c, sram_009d, sram_00b0, sram_00b2, sram_00c2, sram_00c4, sram_00c6, sram_00c8, sram_00ca |
| 8000:6190 | writes_6_vars_sram_03cd_etc *(guessed)* | sram_03cd, sram_03e8, sram_03ea, sram_03ec, sram_04c7, sram_04c9 |
| 8000:648c | set_clear_bits_sram_03cd_etc *(guessed)* | sram_03cd, sram_03e8 |
| 8000:6890 | set_scratch_fe04_const *(guessed)* | scratch_fe04 |
| 8000:69bf | update_sram_0052_etc *(guessed)* | scratch_fe04, sram_0052 |
| 8000:6ef0 | set_clear_bits_sram_03c6_etc *(guessed)* | sram_03c6, sram_03c8, sram_03ca |
| 8000:6f7f | set_clear_bits_sram_03c6_etc *(guessed)* | sram_03c6, sram_03c8, sram_03ca |
| 8000:7348 | write_scratch_f910 *(guessed)* | scratch_f910 |
| 8000:75a0 | update_sram_0726_etc *(guessed)* | sram_0726, sram_0728 |
