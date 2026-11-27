---
id: fire-pro-wrestling-for-wonderswan-save-map
title: "Fire Pro Wrestling for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/fire-pro-wrestling-for-wonderswan-save-map
---

# Fire Pro Wrestling for WonderSwan: save map

Part of [Fire Pro Wrestling for WonderSwan](/titles/fire-pro-wrestling-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Saved fields (34)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-1000a | 11 | dyn_10000 | - | 2 |
| SRAM window 0x10102-1016b | 106 | dyn_10102 | - | 107 |
| SRAM window 0x10170-10172 | 3 | dyn_10170 | - | 3 |
| SRAM window 0x10178-1017b | 4 | dyn_10178 | - | 3 |
| SRAM window 0x10189-10198 | 16 | dyn_10189 | - | 2 |
| SRAM window 0x1019e-101a9 | 12 | dyn_1019e | - | 2 |
| SRAM window 0x101b3-101be | 12 | dyn_101b3 | - | 2 |
| SRAM window 0x10280-10335 | 182 | dyn_10280 | - | 182 |
| SRAM window 0x10416-1041b | 6 | dyn_10416 | - | 6 |
| SRAM window 0x10600-10616 | 23 | dyn_10600 | - | 6 |
| SRAM window 0x1062c-10642 | 23 | dyn_1062c | - | 6 |
| SRAM window 0x10658-1066e | 23 | dyn_10658 | - | 8 |
| SRAM window 0x10684-1069a | 23 | dyn_10684 | - | 6 |
| SRAM window 0x106b0-106c6 | 23 | dyn_106b0 | - | 7 |
| SRAM window 0x106dc-106f0 | 21 | dyn_106dc | - | 8 |
| SRAM window 0x13000-13003 | 4 | dyn_13000 | - | 4 |
| SRAM window 0x13106-1317f | 122 | dyn_13106 | - | 5 |
| SRAM window 0x13188-131a1 | 26 | dyn_13188 | - | 4 |
| SRAM window 0x131aa-131c3 | 26 | dyn_131aa | - | 4 |
| SRAM window 0x131cc-131df | 20 | dyn_131cc | - | 4 |
| SRAM window 0x131ee-13201 | 20 | dyn_131ee | - | 4 |
| SRAM window 0x13210-13223 | 20 | dyn_13210 | - | 4 |
| SRAM window 0x13232-13243 | 18 | dyn_13232 | - | 4 |
| SRAM window 0x13254-13265 | 18 | dyn_13254 | - | 4 |
| SRAM window 0x13276-13287 | 18 | dyn_13276 | - | 4 |
| SRAM window 0x13298-132af | 24 | dyn_13298 | - | 4 |
| SRAM window 0x132ba-132d1 | 24 | dyn_132ba | - | 4 |
| SRAM window 0x132dc-132f3 | 24 | dyn_132dc | - | 4 |
| SRAM window 0x132fe-132ff | 2 | dyn_132fe | - | 2 |
| SRAM window 0x1342b-1342c | 2 | dyn_1342b | - | 2 |
| SRAM window 0x1363b-1363c | 2 | dyn_1363b | - | 2 |
| SRAM window 0x1371a-13730 | 23 | dyn_1371a | - | 12 |
| SRAM window 0x13746-1375c | 23 | dyn_13746 | - | 13 |
| SRAM window 0x13e00-13e08 | 9 | dyn_13e00 | - | 2 |

## Game code that changes saved values (94)

| Address | Name | Updates |
|---|---|---|
| - | add_to_dyn_106dc_etc *(guessed)* | -, dyn_10280_work, dyn_106dc |
| 8000:0029 | init_sram_state | dyn_10416, dyn_13000, dyn_132fe, dyn_1342b, dyn_1363b, dyn_13e00 |
| 8000:2194 | set_dyn_10280_work_const *(guessed)* | -, dyn_10280_work |
| 8000:223c | set_dyn_10280_work_const *(guessed)* | -, dyn_10280_work |
| 8000:53e0 | add_sub_scratch_005a_etc *(guessed)* | dyn_10280_work, scratch_005a |
| 8000:58b0 | sub_from_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:5a91 | modify_scratch_005a_etc *(guessed)* | -, dyn_10280_work, scratch_005a |
| 8000:5c1a | load_dyn_10280_work_from_rom *(guessed)* | -, dyn_10280_work |
| 8000:5c9d | load_dyn_10280_work_from_rom *(guessed)* | -, dyn_10280_work |
| 8000:5dc6 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:609c | add_to_scratch_005a_etc *(guessed)* | -, dyn_10280_work, scratch_005a |
| 8000:6614 | load_dyn_10280_work_from_rom *(guessed)* | -, dyn_10280_work |
| 8000:6928 | add_sub_scratch_005a_etc *(guessed)* | -, dyn_10280_work, scratch_005a |
| 8000:6e47 | sub_from_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:6f44 | add_to_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:6f5e | add_to_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:7673 | write_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:7768 | set_clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:78bf | set_clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:7ca1 | clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:7cc8 | clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:7cec | clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:7d2c | clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:7ef6 | clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:7f34 | set_clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:7feb | set_clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:804f | copy_into_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:81d9 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:827e | clear_bits_scratch_005a_etc *(guessed)* | dyn_10280_work, scratch_005a |
| 8000:83d6 | write_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:8878 | clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:88bd | clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:897d | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:8d41 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:985a | write_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:98aa | copy_into_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:98fb | sub_from_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:99a0 | add_to_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:9aaa | sub_from_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:9ba1 | sub_from_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:9c52 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:9c83 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:9cb4 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:9eda | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:a058 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:a0d6 | sub_from_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:a225 | sub_from_scratch_005a_etc *(guessed)* | -, dyn_10280_work, scratch_005a |
| 8000:ab4c | copy_into_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:ac11 | copy_into_v0048 *(guessed)* | - |
| 8000:ac54 | set_dyn_10280_work_const *(guessed)* | -, dyn_10280_work |
| 8000:ac84 | set_dyn_10280_work_const *(guessed)* | -, dyn_10280_work |
| 8000:aee4 | modify_dyn_10280_work *(guessed)* | -, dyn_10280_work |
| 8000:af64 | add_sub_dyn_10280_work *(guessed)* | -, dyn_10280_work |
| 8000:b143 | update_scratch_005a_etc *(guessed)* | -, dyn_10280_work, scratch_005a |
| 8000:b301 | update_scratch_005a_etc *(guessed)* | -, dyn_10280_work, scratch_005a |
| 8000:b43d | modify_v0053 *(guessed)* | - |
| 8000:b4d0 | write_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:c623 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:c6b3 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:c6f7 | add_to_scratch_005a_etc *(guessed)* | dyn_10280_work, scratch_005a |
| 8000:c9d4 | clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:ca8b | clear_bits_dyn_10280_work *(guessed)* | dyn_10280_work |
| 8000:cb93 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:cc3d | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:ce48 | set_dyn_10280_work_const *(guessed)* | dyn_10280_work |
| 8000:cf4b | sub_from_scratch_005a_etc *(guessed)* | -, dyn_10280_work, scratch_005a |
| 8000:f305 | load_dyn_10189_from_rom *(guessed)* | dyn_10189 |
| 8000:f336 | load_dyn_1019e_from_rom *(guessed)* | dyn_1019e |
| 8000:f367 | load_dyn_101b3_from_rom *(guessed)* | dyn_101b3 |
| 8000:f3fe | writes_7_vars_dyn_10102_etc *(guessed)* | -, dyn_10102, dyn_10170, dyn_10178, dyn_10280, dyn_10280_work, scratch_005a |
| 8000:fd3a | copy_into_dyn_10280_work *(guessed)* | dyn_10280_work |
| 9000:084a | copy_into_v011c *(guessed)* | - |
| 9000:3f70 | writes_12_vars_dyn_13106_etc *(guessed)* | dyn_13106, dyn_13188, dyn_131aa, dyn_131cc, dyn_131ee, dyn_13210, dyn_13232, dyn_13254, dyn_13276, dyn_13298, dyn_132ba, dyn_132dc |
| 9000:4126 | set_dyn_106dc_const *(guessed)* | -, dyn_106dc |
| 9000:4a40 | load_dyn_106dc_from_rom *(guessed)* | dyn_106dc |
| 9000:4b5c | set_v0f75_const *(guessed)* | - |
| 9000:4b6c | add_sub_v0f75 *(guessed)* | - |
| 9000:4df0 | set_dyn_106dc_const *(guessed)* | dyn_106dc |
| e000:0000 | load_v0058_from_rom *(guessed)* | - |
| e000:002b | load_v0040_from_rom *(guessed)* | - |
| e000:003b | load_v0053_from_rom *(guessed)* | - |
| e000:0057 | load_v004c_from_rom *(guessed)* | - |
| e000:00e1 | write_dyn_10280_work *(guessed)* | -, dyn_10280_work |
| f000:0000 reset | reset | -, dyn_10000, dyn_10102, dyn_10170, dyn_10178, dyn_10189, dyn_1019e, dyn_101b3, dyn_10280, dyn_10280_work, dyn_10416, dyn_10600, dyn_1062c, dyn_10658, dyn_10684, dyn_106b0, dyn_106dc, dyn_13000, dyn_13106, dyn_13188, dyn |
| f000:0155 | add_to_v0115 *(guessed)* | - |
| f000:03c1 | set_v0040_const *(guessed)* | - |
| f000:0512 | set_bits_v0115 *(guessed)* | - |
| f000:0530 | set_bits_v0115 *(guessed)* | - |
| f000:0df0 | copy_into_v011c *(guessed)* | - |
| f000:0e16 | copy_into_v011c *(guessed)* | - |
| f000:6290 | copy_into_v0fd4 *(guessed)* | - |
| f000:629a | writes_8_vars_dyn_10600_etc *(guessed)* | -, dyn_10600, dyn_1062c, dyn_10658, dyn_10684, dyn_106b0, dyn_1371a, dyn_13746 |
| f000:6854 | modify_dyn_10600_etc *(guessed)* | dyn_10600, dyn_1062c, dyn_10658, dyn_10684, dyn_106b0 |
| f000:6932 | sub_from_dyn_10658_etc *(guessed)* | dyn_10658, dyn_106b0 |
