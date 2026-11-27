---
id: ds-garage-21-koubo-game-tane-o-maku-tori-save-map
title: "D's Garage 21 Koubo Game: Tane o Maku Tori — Save map"
sidebar_label: "Save map"
slug: /titles/ds-garage-21-koubo-game-tane-o-maku-tori-save-map
---

# D's Garage 21 Koubo Game: Tane o Maku Tori: save map

Part of [D's Garage 21 Koubo Game: Tane o Maku Tori](/titles/ds-garage-21-koubo-game-tane-o-maku-tori#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Saved fields (11)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0262 | 1 | eep_000 | - | 3 |
| 0x0263-026e | 12 | eep_001 | - | 13 |
| 0x026f-0270 | 2 | eep_00d | - | 3 |
| 0x0271-0272 | 2 | eep_00f | - | 8 |
| 0x0273-027e | 12 | eep_011 | - | 12 |
| 0x027f-0280 | 2 | eep_01d | - | 4 |
| 0x0281-0282 | 2 | eep_01f | - | 4 |
| 0x0283-02de | 92 | eep_021 | - | 48 |
| 0x02df | 1 | eep_07d | - | 6 |
| 0x02e0 | 1 | eep_07e | - | 4 |
| 0x02e1 | 1 | eep_07f | - | 1 |

## Game code that changes saved values (84)

| Address | Name | Updates |
|---|---|---|
| 4000:3210 | set_eep_021_const *(guessed)* | -, eep_021 |
| 4000:321f | write_eep_011_etc *(guessed)* | eep_011, eep_01d, eep_01f, eep_021, eep_021_work |
| 4000:3381 | sub_from_v0071 *(guessed)* | - |
| 4000:342f | load_v006d_from_rom *(guessed)* | - |
| 4000:349a | add_to_v0071 *(guessed)* | - |
| 4000:3a47 | clear_bits_eep_07d_work_etc *(guessed)* | eep_00d_work, eep_00f_work, eep_07d_work |
| 4000:3ac2 | load_eep_000_etc_from_rom *(guessed)* | -, eep_000, eep_001, eep_021, eep_021_work |
| 4000:3c6c | set_eep_001_const *(guessed)* | eep_001 |
| 4000:3e2d | load_eep_001_etc_from_rom *(guessed)* | -, eep_001, eep_00f, eep_011 |
| 4000:3e50 | copy_into_eep_021 *(guessed)* | eep_021 |
| 4000:4025 | set_eep_011_work_const *(guessed)* | eep_011_work |
| 4000:4186 | add_to_eep_07d_work *(guessed)* | eep_07d_work |
| 4000:4202 | add_sub_eep_00d_work_etc *(guessed)* | eep_00d_work, eep_00f_work |
| 4000:43af | add_sub_eep_001_etc *(guessed)* | -, eep_001, eep_00f |
| 4000:44e9 | set_eep_001_etc_const *(guessed)* | -, eep_001, eep_00d, eep_00f, eep_011 |
| 4000:450b | load_eep_001_from_rom *(guessed)* | -, eep_001 |
| 4000:47dd | add_sub_v0061 *(guessed)* | - |
| 4000:48e2 | add_sub_eep_001_etc *(guessed)* | -, eep_001, eep_021 |
| 4000:498d | add_to_eep_021_work *(guessed)* | -, eep_021_work |
| 4000:4a29 | sub_from_eep_021_work *(guessed)* | -, eep_021_work |
| 4000:5730 | copy_into_v00aa *(guessed)* | - |
| 4000:5eb3 | set_v006d_const *(guessed)* | - |
| 4000:5f4a | set_v00b2_const *(guessed)* | - |
| 4000:60c0 | sub_from_eep_021 *(guessed)* | -, eep_021 |
| 4000:61dc | add_to_eep_021_etc *(guessed)* | -, eep_021, eep_07d, eep_07e |
| 4000:6236 | add_to_eep_021 *(guessed)* | -, eep_021 |
| 4000:625c | set_eep_021_const *(guessed)* | -, eep_021 |
| 4000:6268 | add_to_eep_021 *(guessed)* | -, eep_021 |
| 4000:6276 | set_eep_021_const *(guessed)* | -, eep_021 |
| 4000:6319 | add_to_eep_021 *(guessed)* | -, eep_021 |
| 4000:6327 | sub_from_eep_021_etc *(guessed)* | -, eep_021, eep_07d |
| 4000:63e9 | add_to_eep_021 *(guessed)* | -, eep_021 |
| 4000:63f7 | add_to_eep_021_etc *(guessed)* | -, eep_021, eep_07d, eep_07e |
| 4000:64b9 | add_to_eep_021 *(guessed)* | -, eep_021 |
| 4000:64e7 | add_to_eep_021 *(guessed)* | -, eep_021 |
| 4000:6530 | set_eep_021_const *(guessed)* | -, eep_021 |
| 4000:65a8 | add_to_v00b2 *(guessed)* | - |
| 4000:6604 | add_to_v00b2 *(guessed)* | - |
| 4000:662e | add_to_v00b2 *(guessed)* | - |
| 4000:66e1 | add_to_eep_021 *(guessed)* | -, eep_021 |
| 4000:6794 | add_to_eep_021 *(guessed)* | -, eep_021 |
| 4000:68ca | set_eep_021_const *(guessed)* | -, eep_021 |
| 4000:691d | set_v00b2_const *(guessed)* | - |
| 4000:6936 | set_eep_021_const *(guessed)* | eep_021 |
| 4000:6969 | set_v00b2_const *(guessed)* | - |
| 4000:69b0 | set_eep_011_work_const *(guessed)* | eep_011_work |
| 4000:6aeb | set_eep_011_work_const *(guessed)* | eep_011_work |
| 4000:6b3a | add_to_eep_011_work *(guessed)* | eep_011_work |
| 4000:6b96 | add_to_eep_011_work *(guessed)* | eep_011_work |
| 4000:6c0b | copy_into_eep_011_work *(guessed)* | eep_011_work |
| 4000:6d3b | set_eep_011_work_const *(guessed)* | eep_011_work |
| 4000:6f38 | sub_from_eep_00f_etc *(guessed)* | -, eep_00f, eep_011, eep_011_work |
| 4000:7039 | add_sub_eep_00f_etc *(guessed)* | -, eep_00f, eep_011 |
| 4000:70ae | set_eep_011_work_const *(guessed)* | eep_011_work |
| 4000:70f8 | sub_from_eep_011_work *(guessed)* | eep_011_work |
| 4000:7191 | set_eep_011_work_const *(guessed)* | eep_011_work |
| 4000:7213 | add_to_eep_011_work *(guessed)* | eep_011_work |
| 4000:7266 | add_sub_eep_011_work *(guessed)* | eep_011_work |
| 4000:72d5 | add_sub_eep_011_work *(guessed)* | eep_011_work |
| 4000:73af | set_eep_011_work_const *(guessed)* | eep_011_work |
| 4000:73e6 | sub_from_eep_011_work *(guessed)* | eep_011_work |
| 4000:7469 | sub_from_eep_011_work *(guessed)* | eep_011_work |
| 4000:76cb | copy_into_v0061 *(guessed)* | - |
| 4000:78f2 | update_eep_00d_work_etc *(guessed)* | eep_00d_work, eep_00f_work |
| 4000:7a53 | set_eep_00d_work_etc_const *(guessed)* | eep_00d_work, eep_00f_work |
| 4000:7ae4 | add_to_eep_011_work *(guessed)* | eep_011_work |
| 4000:7b07 | set_v006d_const *(guessed)* | - |
| 4000:7b83 | add_to_v006d *(guessed)* | - |
| 4000:7bf0 | add_sub_v006d *(guessed)* | - |
| 4000:7c5b | add_sub_v006d *(guessed)* | - |
| 4000:7d19 | add_sub_v006d *(guessed)* | - |
| 4000:7da0 | sub_from_v0079 *(guessed)* | - |
| 4000:7dd7 | add_to_v0079 *(guessed)* | - |
| 4000:7eb5 | set_eep_021_work_const *(guessed)* | -, eep_021_work |
| 4000:86e3 | set_eep_01d_etc_const *(guessed)* | eep_01d, eep_01f |
| 4000:873c | set_bits_eep_07d_etc *(guessed)* | eep_07d, eep_07d_work |
| 4000:8765 | copy_into_eep_07d_work *(guessed)* | eep_07d_work |
| 4000:877e | copy_into_eep_07d *(guessed)* | eep_07d |
| 4000:87ac | update_eep_00d_etc *(guessed)* | eep_00d, eep_00f |
| 4000:883e | writes_11_vars_eep_000_etc *(guessed)* | eep_000, eep_001, eep_00d, eep_00f, eep_011, eep_01d, eep_01f, eep_021, eep_07d, eep_07e, eep_07e_work |
| 4000:8a04 | update_eep_07e_etc *(guessed)* | eep_07e, eep_07f |
| 4000:8a4c | write_eep_000_etc *(guessed)* | eep_000, eep_07e_work |
| f000:01eb | write_eep_07d_work_etc *(guessed)* | -, eep_00d_work, eep_00f_work, eep_07d_work |
| f000:0571 | write_v0061 *(guessed)* | - |
