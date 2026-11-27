---
id: fever-sankyo-koushiki-pachinko-simulation-for-wonderswan-save-map
title: "Fever: Sankyo Koushiki Pachinko Simulation for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/fever-sankyo-koushiki-pachinko-simulation-for-wonderswan-save-map
---

# Fever: Sankyo Koushiki Pachinko Simulation for WonderSwan: save map

Part of [Fever: Sankyo Koushiki Pachinko Simulation for WonderSwan](/titles/fever-sankyo-koushiki-pachinko-simulation-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** Tested edit: load_count (field 2), 8 to 9, only with a later build (not released yet). Give it as `--value` `9`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Saved fields (19)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x057a-0589 | 16 | r57a_gap057a | - | 12 |
| 0x058e-058f | 2 | var_058e | MOV BP,word ptr [0x58e] before JZ 0x4000:12eb at 4000:12b5 (target e0012 4000:12b7); MOV BP,word ptr [0x58e] before JZ 0x4000:11ff at 4000:11f2 (target e0008 4000:11f4) | 15 |
| 0x0590-0591 | 2 | var_0590 | MOV AX,[0x590] before JZ 0x4000:3609 at 4000:35fe (target e0050 4000:3600) | 13 |
| 0x0592-0593 | 2 | r58e_0592 | - | 20 |
| 0x0594-0595 | 2 | var_0594 | MOV AX,[0x594] before JZ 0x4000:2d80 at 4000:2d76 (target e0042 4000:2d78) | 27 |
| 0x0596-0597 | 2 | var_0596 | TEST word ptr [0x596],DX before JZ 0x4000:12eb at 4000:12b5 (target e0012 4000:12b7); TEST word ptr [0x596],DX before JZ 0x4000:11ff at 4000:11f2 (target e0008 4000:11f4) | 15 |
| 0x0598-0599 | 2 | var_0598 | TEST word ptr [0x598],DX before JZ 0x4000:1340 at 4000:12ef (target e0013 4000:12f1); TEST word ptr [0x598],DX before JZ 0x4000:121f at 4000:1203 (target e0009 4000:1205) | 12 |
| 0x059a-059b | 2 | var_059a | TEST word ptr [0x59a],DX before JZ 0x4000:11e7 at 4000:11d6 (target e0007 4000:11d8); TEST word ptr [0x59a],DX before JZ 0x4000:12aa at 4000:1299 (target e0011 4000:129b) | 11 |
| 0x059c-059d | 2 | var_059c | MOV AL,[0x59c] before JZ 0x4000:2b53 at 4000:2b44 (target e0041 4000:2b46); MOV AL,[0x59c] before JZ 0x4000:2e48 at 4000:2e13 (target e0048 4000:2e15); TEST word ptr [0x59c],0x800 before JNZ 0x4000:40c4 at 4000:40b8 (target e0068 4000:40c4); TEST word ptr [0x59c],0x800 before JNZ 0x4000:3ada at 4000:3ab7 (target e0058 4000:3ada) | 19 |
| 0x0a7c-0a7d | 2 | ra7c_0a7c | - | 11 |
| 0x0a7e-0a7f | 2 | ra7c_0a7e | - | 6 |
| 0x0a80-0a81 | 2 | ra7c_0a80 | - | 4 |
| 0x0a82 | 1 | ra7c_0a82 | - | 2 |
| 0x0a83 | 1 | ra7c_0a83 | - | 3 |
| 0x0a84 | 1 | ra7c_0a84 | - | 3 |
| 0x0a85 | 1 | ra7c_0a85 | - | 3 |
| 0x0a86 | 1 | ra7c_0a86 | - | 1 |
| 0x0a87 | 1 | ra7c_0a87 | - | 0 |
| 0x0a88-0a8b | 4 | ra7c_gap0a88 | - | 9 |

## Game code that changes saved values (51)

| Address | Name | Updates |
|---|---|---|
| 4000:0b56 | write_r57a_gap057a *(guessed)* | r57a_gap057a |
| 4000:0d94 | writes_10_vars_r57a_gap057a_etc *(guessed)* | r57a_gap057a, r58e_0592, var_058e, var_0590, var_0594, var_0594_work, var_0596, var_0598, var_059a, var_059c |
| 4000:0e2e | write_r57a_gap057a_etc *(guessed)* | r57a_gap057a, ra7c_0a7c |
| 4000:0e74 | add_to_r57a_gap057a *(guessed)* | r57a_gap057a |
| 4000:0eb2 | add_to_r57a_gap057a *(guessed)* | r57a_gap057a |
| 4000:0f5b | write_var_058e *(guessed)* | var_058e |
| 4000:11b7 | write_var_059c *(guessed)* | var_059c |
| 4000:127a | add_sub_var_0594_etc *(guessed)* | var_0594, var_059c |
| 4000:1ae5 | load_ra7c_0a7e_work_etc_from_rom *(guessed)* | ra7c_0a7e_work, ra7c_0a86_work |
| 4000:1bbf | write_ra7c_0a80_work *(guessed)* | ra7c_0a80_work |
| 4000:1c0b | write_ra7c_0a86_work *(guessed)* | ra7c_0a86_work |
| 4000:274a | write_var_0598 *(guessed)* | var_0598 |
| 4000:28c7 | write_var_058e_etc *(guessed)* | r58e_0592, var_058e, var_0590, var_0594, var_0596 |
| 4000:2950 | writes_8_vars_var_058e_etc *(guessed)* | r58e_0592, var_058e, var_0590, var_0594, var_0596, var_0598, var_059a, var_059c |
| 4000:2a41 | writes_9_vars_var_058e_etc *(guessed)* | r58e_0592, var_058e, var_0590, var_0594, var_0594_work, var_0596, var_0598, var_059a, var_059c |
| 4000:2d65 | set_var_059c_const *(guessed)* | var_059c |
| 4000:2dcc | read_input_into_var_0594_etc *(guessed)* | var_0594, var_0596, var_059c |
| 4000:2e0e | read_input_into_var_0594_etc *(guessed)* | var_0594, var_0596, var_059c |
| 4000:2e49 | sub_from_var_0594 *(guessed)* | var_0594 |
| 4000:2e6a | read_input_into_var_059c *(guessed)* | var_059c |
| 4000:35e3 | sub_from_var_058e_etc *(guessed)* | var_058e, var_0590 |
| 4000:37ec | writes_8_vars_var_058e_etc *(guessed)* | r58e_0592, var_058e, var_0590, var_0594, var_0596, var_0598, var_059a, var_059c |
| 4000:38a3 | writes_8_vars_var_058e_etc *(guessed)* | r58e_0592, var_058e, var_0590, var_0594, var_0596, var_0598, var_059a, var_059c |
| 4000:39ce | writes_8_vars_var_058e_etc *(guessed)* | r58e_0592, var_058e, var_0590, var_0594, var_0596, var_0598, var_059a, var_059c |
| 4000:3b1a | writes_8_vars_var_058e_etc *(guessed)* | r58e_0592, var_058e, var_0590, var_0594, var_0596, var_0598, var_059a, var_059c |
| 4000:3c5d | writes_8_vars_var_058e_etc *(guessed)* | r58e_0592, var_058e, var_0590, var_0594, var_0596, var_0598, var_059a, var_059c |
| 4000:3e10 | set_bits_ra7c_0a7e_etc *(guessed)* | ra7c_0a7e, ra7c_0a83, ra7c_0a84, ra7c_0a85, ra7c_gap0a88 |
| 4000:3e9b | set_ra7c_0a7e_etc_const *(guessed)* | ra7c_0a7e, ra7c_0a80, ra7c_0a82 |
| 4000:3ef9 | writes_8_vars_var_058e_etc *(guessed)* | r58e_0592, var_058e, var_0590, var_0594, var_0596, var_0598, var_059a, var_059c |
| 4000:4025 | writes_9_vars_var_058e_etc *(guessed)* | r58e_0592, ra7c_0a7c, var_058e, var_0590, var_0594, var_0596, var_0598, var_059a, var_059c |
| 4000:40ec | add_to_ra7c_0a7c_etc *(guessed)* | ra7c_0a7c, ra7c_0a80 |
| 4000:41e7 | set_bits_ra7c_0a7c *(guessed)* | ra7c_0a7c |
| 4000:4201 | update_ra7c_0a7e_work_etc *(guessed)* | ra7c_0a7e_work, ra7c_0a80_work |
| 4000:4259 | update_ra7c_0a7c_etc *(guessed)* | ra7c_0a7c, ra7c_0a7e, ra7c_0a80, ra7c_0a86 |
| 4000:42eb | write_ra7c_0a7c *(guessed)* | ra7c_0a7c |
| 4000:457d | write_ra7c_0a7e *(guessed)* | ra7c_0a7e |
| 4000:45af | set_bits_ra7c_0a7c *(guessed)* | ra7c_0a7c |
| 4000:45cc | set_bits_ra7c_0a7c *(guessed)* | ra7c_0a7c |
| 4000:45dd | write_ra7c_gap0a88 *(guessed)* | ra7c_gap0a88 |
| 4000:547a | set_bits_ra7c_0a7c *(guessed)* | ra7c_0a7c |
| 4000:59b2 | add_sub_ra7c_0a7e_etc *(guessed)* | ra7c_0a7e, ra7c_0a83, ra7c_0a84, ra7c_0a85, ra7c_gap0a88 |
| 4000:5d47 | add_to_ra7c_0a83_etc *(guessed)* | ra7c_0a83, ra7c_0a84, ra7c_0a85, ra7c_gap0a88 |
| 4000:5e61 | write_ra7c_gap0a88 *(guessed)* | ra7c_gap0a88 |
| 4000:60c9 | write_ra7c_0a80_etc *(guessed)* | ra7c_0a80, ra7c_0a82 |
| 4000:62a0 | set_v06a0_const *(guessed)* | - |
| 4000:62e4 | write_v06a0 *(guessed)* | - |
| 4000:65d7 | write_ra7c_0a7e_work *(guessed)* | ra7c_0a7e_work |
| 4000:6657 | write_ra7c_0a86_work *(guessed)* | ra7c_0a86_work |
| 4000:66b4 | write_ra7c_0a80_work *(guessed)* | ra7c_0a80_work |
| 4000:8690 | update_ra7c_0a7e_work_etc *(guessed)* | ra7c_0a7e_work, ra7c_0a80_work, ra7c_0a86_work |
| 4000:be31 | update_ra7c_0a7e_work_etc *(guessed)* | ra7c_0a7e_work, ra7c_0a80_work, ra7c_0a86_work |
