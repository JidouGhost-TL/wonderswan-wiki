---
id: hunter-x-hunter-sorezore-no-ketsui-save-map
title: "Hunter × Hunter: Sorezore no Ketsui — Save map"
sidebar_label: "Save map"
slug: /titles/hunter-x-hunter-sorezore-no-ketsui-save-map
---

# Hunter × Hunter: Sorezore no Ketsui: save map

Part of [Hunter × Hunter: Sorezore no Ketsui](/titles/hunter-x-hunter-sorezore-no-ketsui#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/hunter-x-hunter-sorezore-no-ketsui/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/hunter-x-hunter-sorezore-no-ketsui/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/hunter-x-hunter-sorezore-no-ketsui/hunter-x-hunter-sorezore-no-ketsui.eeprom), [console's built-in EEPROM (2,048 bytes)](/saves/hunter-x-hunter-sorezore-no-ketsui/hunter-x-hunter-sorezore-no-ketsui.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (43 fields, 28 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM 16Kbit | 0x000 | 0xCA | slot 0 (AUTO SAVE) | auto-save file, rewritten without a message at each story step and on the area map; the 202-byte block layout below (offsets relative to the slot start) | block | confirmed |
| cartridge EEPROM 16Kbit | 0x0CA | 0xCA | slot 1 (FILE I) | manual save file 1; same layout | block | confirmed |
| cartridge EEPROM 16Kbit | 0x194 | 0xCA | slot 2 (FILE II) | manual save file 2; same layout | block | confirmed |
| cartridge EEPROM 16Kbit | 0x25E | 0xCA | slot 3 (FILE III) | manual save file 3; same layout | block | likely |
| cartridge EEPROM 16Kbit | 0x328 | 0x4D8 | unused | never written by the game | zero | confirmed |
| cartridge EEPROM 16Kbit | slot+0x00 | 1 | slot marker | slot number + 1 (1 auto, 2-4 files); 0 = empty/deleted. A slot is valid only if this matches its position and the magic is AA55. It also tells the story engine to redraw the saved scene after loading | u8 | confirmed |
| cartridge EEPROM 16Kbit | slot+0x01 | 1 | game state | main game mode at save time (4 = story scene, 5 = area map, 0x0C = save menu) | u8 | confirmed |
| cartridge EEPROM 16Kbit | slot+0x02 | 1 | previous game state | game mode before the current one; the story engine only auto-saves when it is 4 or 5 | u8 | confirmed |
| cartridge EEPROM 16Kbit | slot+0x03 | 1 | route | current character pair 0-3 (0 = Gon & Killua) | u8 | confirmed |
| cartridge EEPROM 16Kbit | slot+0x04 | 4 | chapter per route | chapter reached on each route, 0-based (0 = chapter 1) | 4 x u8 | confirmed |
| cartridge EEPROM 16Kbit | slot+0x08 | 4 | level per route | Nen level of each route's character (new game 1,1,1,15); also mirrored into the console's shared record | 4 x u8 | confirmed |
| cartridge EEPROM 16Kbit | slot+0x0C | 8 | HP per route | hit points of each route's character (new game 20,20,20,300) | 4 x u16le | confirmed |
| cartridge EEPROM 16Kbit | slot+0x14 | 8 | third stat per route | unnamed per-route stat stored x100 (new game 0,0,0,10000); a universal maximum is not established; tested by story condition kind 4 | 4 x u16le | likely |
| cartridge EEPROM 16Kbit | slot+0x1C | 1 | scene kind | kind of the current scene from the chapter table (0-6) | u8 | likely |
| cartridge EEPROM 16Kbit | slot+0x1D | 1 | area index | current area entry in the chapter's area table | u8 | likely |
| cartridge EEPROM 16Kbit | slot+0x1E | 1 | visited areas | one bit per area entry of the current area map | bitflags | likely |
| cartridge EEPROM 16Kbit | slot+0x1F | 1 | unknown | only copied by save/load/new game; no other reader or writer found | u8 | guessed |
| cartridge EEPROM 16Kbit | slot+0x20 | 2 | story script segment | segment of the story script being run; FFFF on the area map | u16le | confirmed |
| cartridge EEPROM 16Kbit | slot+0x22 | 2 | story script position | pointer to the current story script node; FFFF on the area map | u16le | confirmed |
| cartridge EEPROM 16Kbit | slot+0x24 | 2 | node argument | first word of the current script node (FFFF/FFFE = end markers) | u16le | confirmed |
| cartridge EEPROM 16Kbit | slot+0x26 | 2 | text record | pointer to the node's text, handed to the text printer | u16le | confirmed |
| cartridge EEPROM 16Kbit | slot+0x28 | 1 | condition result | result of the last choice/condition opcode | u8 | likely |
| cartridge EEPROM 16Kbit | slot+0x29 | 1 | condition value | compare value of the last condition opcode | u8 | likely |
| cartridge EEPROM 16Kbit | slot+0x2A | 2 | unknown | written only together with the condition value; no reader found | u16le | guessed |
| cartridge EEPROM 16Kbit | slot+0x2C | 2 | strip picture | id of the picture strip shown in the scene (FFFF = none); used to redraw the scene after loading | u16le | likely |
| cartridge EEPROM 16Kbit | slot+0x2E | 2 | background picture | id of the full-screen background picture (FFFF = none) | u16le | confirmed |
| cartridge EEPROM 16Kbit | slot+0x30 | 2 | left portrait | character portrait on the left (FFFF = none) | u16le | confirmed |
| cartridge EEPROM 16Kbit | slot+0x32 | 2 | right portrait | character portrait on the right (FFFF = none) | u16le | confirmed |
| cartridge EEPROM 16Kbit | slot+0x34 | 1 | music | id of the music playing, restarted after loading (FF = none) | u8 | confirmed |
| cartridge EEPROM 16Kbit | slot+0x35 | 1 | last sound effect | id of the last sound effect requested | u8 | likely |
| cartridge EEPROM 16Kbit | slot+0x36 | 16 | story flags B | 128 story flags (glossary entries etc.), tested by story condition kind 1 | bitflags | confirmed |
| cartridge EEPROM 16Kbit | slot+0x46 | 128 | story flags A | 1024 story flags, 256 per route (route r uses bytes 0x46+0x20*r..), tested by story condition kind 0 | bitflags | confirmed |
| cartridge EEPROM 16Kbit | slot+0xC6 | 1 | cleared routes | bit (1&lt;&lt;route) per finished route; also kept in the console's shared record | bitflags | likely |
| cartridge EEPROM 16Kbit | slot+0xC7 | 1 | option toggle | option menu switch (XOR 1) | u8 | likely |
| cartridge EEPROM 16Kbit | slot+0xC8 | 2 | magic | AA55 when the slot holds a save (bytes 55 AA); 0 after delete | u16le | confirmed |
| console built-in EEPROM | 0x00 | 7 | shared-record rank table | recency rank per record slot 1-7 of the console-wide game registry (shared with other games on the console) | 7 x u8 | likely |
| console built-in EEPROM | 0x07 | 5 | unknown | not written by this game | - | guessed |
| console built-in EEPROM | 0x0C | 2 | registry key | record key 0x8001 = this game's record | u16le | confirmed |
| console built-in EEPROM | 0x0E | 1 | registry game id | 0x0F identifies this game's record | u8 | confirmed |
| console built-in EEPROM | 0x0F | 1 | registry cleared routes | copy of the cleared-routes bits; read back into the game at power-on, and read by the sequel to unlock bonuses | bitflags | confirmed |
| console built-in EEPROM | 0x10 | 4 | registry levels | copy of the four route levels (slot+0x08); restored into the game at power-on | 4 x u8 | confirmed |
| console built-in EEPROM | 0x14 | 4 | registry spare | always zero | 4 x u8 | confirmed |
| console built-in EEPROM | 0x60 | 0x10 | console owner data | owner name/birthday set on the console; read, not written by this game | - | confirmed |

## Saved fields (30)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0512 | 1 | slotMarker | slot+1 written by the save routine 5000:672f/5000:7117 (layout marker); 4000:4102/5000:2be9 test it \| saveformat 2026-10-08: confirmed by natural saves a test save (slot0=01) and a test save (slot2=03); 5000:70bc rejects slot unless marker-1==slot | 11 |
| 0x0513 | 1 | gameState | main state machine: 5000:0000 switches on 0..8 (W 5000:0000, many state routines) | 35 |
| 0x0514 | 1 | previousState | copied from 0513 by 5000:0262/1599/2223/224d/2be9/2c46/4e17; 5000:3c45 restores it | 12 |
| 0x0515 | 1 | route | current route 0-3 (route-clear writer 5000:860F; index for the per-route arrays in 4000:43df, 5000:224d) | 5 |
| 0x0516-0519 | 4 | chapter[route] | chapter per route: 5000:224d increments [0516+route]; 5000:24e5 indexes the chapter table with it; reset by 5000:8351 \| saveformat 2026-10-08: load screen 5000:6d66 draws chapter card from [buf+4+route], 0 shown as chapter 1 | 15 |
| 0x051a-051d | 4 | nenLevel[route] | Nen level per route character (event COND 2 reads [051a+route]); new game 1,1,1,15 (5000:8351) \| saveformat 2026-10-08: load screen LV from [buf+8+route] ; synced with console registry record 8001 by 5000:8592 | 14 |
| 0x051e-0525 | 8 | hp[route] | HP per route character, words (COND 3); new game 20,20,20,300 (5000:8351) \| saveformat 2026-10-08: load screen HP from word [buf+0xC+2*route] | 14 |
| 0x0526-052d | 8 | statC[route] | unnamed stat x100, &lt;= 9999, words (COND 4); new game 0,0,0,10000 (5000:8351) | 12 |
| 0x052e | 1 | sceneKind | scene kind from the chapter table byte +2 (5000:24e5); 5000:2c46 switches on 0..6 | 6 |
| 0x052f | 1 | areaIndex | area index from the chapter table byte +3 (5000:24e5); indexes the table at CS:00DC (5000:2da1, 355b) | 2 |
| 0x0530 | 1 | areaVisitedBits | bit per area entry, set in 5000:2da1 after the flag test on each of 6 entries | 6 |
| 0x0531 | 1 | unused0531 | only the save/load/init block copies touch it | 0 |
| 0x0532-0533 | 2 | eventSeg | event VM segment (SEG; 4000:4102 VM, set by 5000:2223/2be9) | 8 |
| 0x0534-0535 | 2 | eventNode | event VM node pointer (4000:4102 advances it; 43df/451a/7e0d/9661 set it) | 15 |
| 0x0536-0537 | 2 | eventArg | current node argument (4000:4102) | 3 |
| 0x0538-0539 | 2 | textRecord | current text record pointer, passed to the text interpreter 4000:a36a (4000:4281/4297/43df/451a) | 3 |
| 0x053a | 1 | condResult | condition result byte (4000:43df: bRam053a = value &lt; [053b]) | 13 |
| 0x053b | 1 | condValue | condition compare value (4000:43df) | 1 |
| 0x053c-053d | 2 | unused053c | only block copies | 3 |
| 0x053e-053f | 2 | scenePortraitL | scene layer state copied from 05dc by the VM ops (4000:4102/451a/7e0d/9661); redraw 4000:b226 (FFFF = none) \| saveformat 2026-10-08: the name is misleading: holds the copy of 05dc = picture strip id (layer 1 gfx_scene_strip_id) | 7 |
| 0x0540-0541 | 2 | scenePortraitR | copied from 05de; redraw 4000:b226 \| saveformat 2026-10-08: copy of 05de = full-screen background picture id; test save: 000A town street | 7 |
| 0x0542-0543 | 2 | sceneBackground | copied from 05e0; redraw 4000:b226 \| saveformat 2026-10-08: copy of 05e0 = left portrait; 0006 while Gon is shown (test saves), FFFF hidden | 7 |
| 0x0544-0545 | 2 | sceneSprite | copied from 05e2; 4000:b226 calls 4000:ba27 with it \| saveformat 2026-10-08: copy of 05e2 = right portrait | 7 |
| 0x0546 | 1 | sceneMusic | copied from 043a (current music id); 4000:b226 replays it when != FF | 7 |
| 0x0547 | 1 | sceneMusic2 | copied from 043b; set FF by 5000:77c1 \| saveformat 2026-10-08: copy of 043b = last sound effect id, not a second music id | 5 |
| 0x0548-0557 | 16 | flagsB | event flag bank B, 128 bits (COND 1; bit ops via 4000:0636 with base 0548; events use indices &lt;= 127) | 4 |
| 0x0558-05d7 | 128 | flagsA[route] | event flag bank A, 4 x 256 bits = one 1024-bit field (COND 0, base 0558; events use indices &lt;= 1011); route r = bits r*256.. (5000:8351 clears 0x20 bytes at 0558+0x20*r on a new route) | 5 |
| 0x05d8 | 1 | routesCleared | bit 1&lt;&lt;route (5000:8623); sent to the console registry; 5000:26a1/7276/7f5d test == 0F (all four) | 8 |
| 0x05d9 | 1 | optionToggle | toggled by the options menu 5000:7503 (XOR 1); tested by 4000:836d and 5000:7f1d | 2 |
| 0x05da-05db | 2 | magic | AA55 written by the save routine 5000:7117 (layout magic) \| saveformat 2026-10-08: checked by 5000:70bc (== AA55); zeroed by delete 5000:683e; only validity check, no checksum | 5 |

## Game code that changes saved values (199)

| Address | Name | Updates |
|---|---|---|
| - | write_block_0440_etc *(guessed)* | block_0440(contains io_bank_rom0_stack), res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:0000 reset | sys_reset | gameState, sys_frame_counter |
| 4000:0047 | sys_init_system | gfx_palette_addr, gfx_sprite_table_addr |
| 4000:0161 | sys_clear_ram | -, areaVisitedBits, battle_side, block_0440(contains io_bank_rom0_stack), block_06a0(contains menu_glossary_button), chapter[route], condResult, eventArg, eventNode, eventSeg, flagsA[route], flagsB, gfx_mod_entry |
| 4000:0213 | snd_init_hw | snd_current_music, snd_current_sfx |
| 4000:02e1 | io_lcd_set_map_base | gfx_scr1_map_addr, gfx_scr2_map_addr |
| 4000:0365 | io_bank_push_rom0 | block_0440(contains io_bank_rom0_stack) |
| 4000:0395 | io_bank_pop_rom0 | block_0440(contains io_bank_rom0_stack) |
| 4000:0420 | io_lcd_set_orientation_icon | lib_scratch |
| 4000:0443 | io_lcd_ctrl_set_bits | lib_scratch |
| 4000:0451 | io_lcd_ctrl_clear_bits | lib_scratch |
| 4000:04ea | res_ram_fill | flagsA[route], flagsB, lib_scratch |
| 4000:0531 | res_ram_load | -, hproute_work, nenLevelroute_work, txt_code |
| 4000:0636 | evt_flag_bit_op | -, block_0440(contains io_bank_rom0_stack), flagsA[route], flagsB, lib_scratch |
| 4000:0724 | sys_number_to_digits | -, block_0440(contains io_bank_rom0_stack), block_06a0(contains menu_glossary_button), lib_scratch, nenLevelroute_work, save_preview_buf, sys_number_value |
| 4000:094c | res_set_target_addr | gfx_palette_addr, gfx_scr1_map_addr, gfx_scr2_map_addr, gfx_sprite_table_addr |
| 4000:09c4 | res_vram_load | -, block_0440(contains io_bank_rom0_stack), lib_scratch, res_param_src_off, res_ram_src_off |
| 4000:0d29 | gfx_spr_rect_modify | -, block_0440(contains io_bank_rom0_stack), gfx_mod_entry, lib_scratch |
| 4000:1242 | gfx_map_rect_modify | -, block_0440(contains io_bank_rom0_stack), gfx_mod_entry, lib_scratch |
| 4000:171d | gfx_spr_map_cells_convert | -, block_0440(contains io_bank_rom0_stack), gfx_mod_entry, lib_scratch |
| 4000:1a65 | gfx_scroll_to_map_cell | lib_scratch |
| 4000:1ad6 | io_lcd_set_back_color | -, block_0440(contains io_bank_rom0_stack), lib_scratch |
| 4000:1b1c | gfx_pal_fade | -, block_0440(contains io_bank_rom0_stack), lib_scratch |
| 4000:1d75 | gfx_pal_shadow_copy | -, block_0440(contains io_bank_rom0_stack), lib_scratch |
| 4000:1f12 | input_wait_key | -, block_0440(contains io_bank_rom0_stack), lib_scratch |
| 4000:2027 | sys_random | lib_scratch, sys_frame_counter |
| 4000:2060 | save_eeprom_write_block | - |
| 4000:2120 | save_eeprom_read_block | -, nenLevelroute_work, save_preview_buf |
| 4000:2220 | copy_into_irq_scratch_save *(guessed)* | irq_scratch_save |
| 4000:22cd | writes_13_vars_lib_scratch_etc *(guessed)* | -, block_0440(contains io_bank_rom0_stack), gfx_mod_entry, gfx_mod_first_sprite, gfx_mod_palette, gfx_mod_tile, lib_scratch, res_param_count, res_param_src_off, res_ram_src_off, scratch_046e, sys_frame_counter, s |
| 4000:23ea | write_snd_current_music_etc *(guessed)* | snd_current_music, snd_current_sfx |
| 4000:2453 | set_snd_current_music_const *(guessed)* | snd_current_music |
| 4000:250a | save_ieep_get_owner_name | save_preview_buf |
| 4000:2611 | sdk_ieep_registry_update_rank | nenLevelroute_work, save_preview_buf |
| 4000:4000 | gfx_clear_screen | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:4102 | evt_vm_run | eventArg, eventNode, menu_cursor, sceneBackground, sceneMusic, sceneMusic2, scenePortraitL, scenePortraitR, sceneSprite, slotMarker, textRecord |
| 4000:4297 | evt_op_choice | condResult, eventNode |
| 4000:42f2 | evt_choice_menu | menu_cursor, menu_glossary_count |
| 4000:439e | evt_choice_cursor_draw | gfx_mod_first_sprite, res_param_count |
| 4000:43df | evt_op_cond | -, condResult, condValue, eventNode, unused053c |
| 4000:451a | evt_op_scene | -, condResult, eventNode, sceneBackground, sceneMusic, sceneMusic2, scenePortraitL, scenePortraitR, sceneSprite |
| 4000:45dd | evt_scene_fight_run | -, battle_aura_player, battle_result, battle_side |
| 4000:479f | battle_load_fighters | -, hproute_work, nenLevelroute_work |
| 4000:481f | battle_load_fighter_record | res_ram_src_off |
| 4000:48b1 | battle_store_player_stats | hp[route], nenLevel[route] |
| 4000:48f1 | battle_player_command | -, battle_aura_player, menu_cursor |
| 4000:518e | battle_nen_technique | - |
| 4000:5241 | battle_nen_technique_find | - |
| 4000:5292 | battle_execute_turn | -, battle_side |
| 4000:5486 | battle_turn_order | save_preview_buf |
| 4000:553a | battle_do_command | -, battle_result |
| 4000:58b3 | battle_cmd_charge | battle_aura_player |
| 4000:5f90 | battle_attack_hit | -, battle_side |
| 4000:60ec | battle_hit_animation | -, hproute_work |
| 4000:621a | battle_check_ko | battle_result |
| 4000:6269 | battle_apply_heal | -, hproute_work |
| 4000:645b | battle_portrait_variant | - |
| 4000:64b6 | battle_pick_technique_effect | res_ram_src_off |
| 4000:67f7 | battle_calc_damage | - |
| 4000:6bb8 | battle_range_marker_move | -, gfx_mod_first_sprite, res_param_count |
| 4000:6cf0 | battle_init | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:73c8 | battle_clear_command_bar | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:7429 | battle_draw_command_blank | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:745a | battle_draw_status | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:7602 | battle_intro_effect_blink | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:7685 | battle_intro_effect_show | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:7720 | battle_intro_effect_clear | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:77aa | battle_alloc_indicator_show | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:7877 | battle_alloc_indicator_hide | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:7936 | battle_draw_command_fighter | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:7a5a | battle_draw_command_sprites | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:7a93 | battle_draw_command_default | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:7b22 | battle_hp_count_animate | - |
| 4000:7b99 | battle_draw_hp | -, nenLevelroute_work, res_param_count, res_param_dest, res_param_src_off, save_preview_buf, scratch_046e, sys_number_value |
| 4000:7cc9 | battle_aura_gauge_animate | - |
| 4000:7d07 | battle_draw_aura_gauge | -, nenLevelroute_work, res_param_count, res_param_dest, res_param_src_off, save_preview_buf, scratch_046e |
| 4000:7d64 | battle_level_gauge_animate | - |
| 4000:7da2 | battle_draw_level_gauge | -, nenLevelroute_work, res_param_count, res_param_dest, res_param_src_off, save_preview_buf, scratch_046e |
| 4000:7e0d | evt_op_nen_training | condResult, eventNode, sceneBackground, sceneMusic, sceneMusic2, scenePortraitL, scenePortraitR, sceneSprite |
| 4000:7ec9 | mini_nen_run | mini_nen_timer |
| 4000:88a3 | mini_nen_tick | mini_nen_timer |
| 4000:88ce | mini_nen_draw_timer | -, sys_number_value |
| 4000:961b | mini_nen_draw_gauge | gfx_mod_first_sprite |
| 4000:9661 | evt_op_minigame | condResult, eventNode, sceneBackground, sceneMusic, sceneMusic2, scenePortraitL, scenePortraitR, sceneSprite |
| 4000:9719 | mini_password_screen | menu_cursor |
| 4000:9a4c | mini_password_input | menu_cursor |
| 4000:9dae | mini_password_check | txt_next, txt_ptr |
| 4000:9e22 | mini_password_cursor_draw | gfx_mod_palette |
| 4000:9e54 | mini_password_cursor_clear | gfx_mod_palette |
| 4000:9e86 | mini_password_cursor_store | gfx_mod_palette |
| 4000:9eb8 | mini_password_caret_show | gfx_mod_first_sprite |
| 4000:9ee8 | mini_password_caret_hide | gfx_mod_first_sprite |
| 4000:a36a | txt_interpreter | -, hp[route], nenLevel[route], res_ram_src_off, statC[route], sys_number_value, txt_code, txt_next, txt_ptr |
| 4000:abad | txt_window_open | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:acb9 | txt_window_clear_tiles | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:acf8 | txt_window_clear_map | res_param_count, res_param_dest, res_param_src_off, res_ram_src_off, scratch_046e |
| 4000:addd | add_to_res_ram_src_off_etc *(guessed)* | res_ram_src_off, txt_ptr |
| 4000:ae12 | txt_put_glyph | res_ram_src_off |
| 4000:aea7 | txt_glyph_fetch | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:af18 | txt_glyph_map_write | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:b024 | txt_wait_icon_show | gfx_mod_first_sprite, res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:b13c | txt_wait_icon_hide | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:b1b2 | txt_wait_icon_animate | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:b358 | gfx_scene_strip_show | gfx_scene_strip_id |
| 4000:b388 | gfx_scene_strip_hide | gfx_scene_strip_id |
| 4000:b3c6 | gfx_scene_strip_load | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:b48e | gfx_scene_strip_clear | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:b4ee | gfx_scene_bg_show | gfx_scene_bg_id |
| 4000:b60c | gfx_scene_bg_hide | gfx_scene_bg_id |
| 4000:b6fb | gfx_scene_bg_load | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:b84d | gfx_scene_bg_clear | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:b939 | gfx_scene_bg_palette_cycle | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:ba27 | gfx_portrait_show | -, gfx_mod_first_sprite, gfx_portrait_slot0, gfx_portrait_slot1, res_param_count, res_ram_src_off |
| 4000:bfd3 | gfx_portrait_hide | -, gfx_mod_first_sprite, gfx_portrait_slot0, gfx_portrait_slot1, res_param_count, res_ram_src_off |
| 4000:c460 | gfx_portrait_load | gfx_mod_palette, gfx_mod_tile, res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:c5bf | gfx_portrait_clear_tiles | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:c6ec | gfx_portrait_clear_maps | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:c702 | gfx_spr_clear_portrait_sprites | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:c731 | gfx_portrait_to_sprites | gfx_mod_first_sprite, res_param_count, res_param_dest, scratch_046e |
| 4000:c826 | gfx_screen_flash | - |
| 4000:c980 | gfx_screen_shake | -, gfx_mod_first_sprite, res_param_count, res_ram_src_off |
| 4000:cd77 | battle_show_attack_effect | -, gfx_mod_first_sprite |
| 4000:cf51 | battle_nen_level_display | gfx_mod_first_sprite, res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:d01b | battle_nen_level_clear | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 4000:d078 | battle_nen_level_blink | gfx_mod_first_sprite, res_param_count |
| 5000:0262 | sys_state_intro | gameState, gfx_mod_first_sprite, previousState, res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:1599 | sys_state_title | gameState, gfx_mod_first_sprite, menu_cursor, previousState, res_param_count, res_param_dest, res_param_src_off, route, scratch_046e |
| 5000:1e8a | menu_title_draw_items | gfx_mod_first_sprite, res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:1f9a | menu_title_blink_item | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:21a0 | menu_title_blink_prompt | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:2223 | evt_run_opening | eventNode, eventSeg, gameState, previousState |
| 5000:224d | sys_chapter_advance | chapter[route], gameState, previousState, res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:247a | sys_chapter_cleared_test | - |
| 5000:24e5 | sys_chapter_table_lookup | areaIndex, areaVisitedBits, sceneKind |
| 5000:252c | menu_route_select_load_gfx | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:26a1 | menu_route_select | -, chapter[route], res_param_count, res_param_dest, res_param_src_off, route, routesCleared, scratch_046e |
| 5000:290a | menu_route_draw_chapter | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:297e | menu_route_clear_chapter | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:29dd | menu_route_draw_title | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:2b1f | menu_route_draw_card_icon | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:2b50 | gfx_pal6_cycle_load_2b50 | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:2be9 | evt_run_chapter | eventNode, eventSeg, gameState, previousState |
| 5000:2c46 | sys_scene_kind_dispatch | areaVisitedBits, eventNode, eventSeg, gameState, menu_cursor, previousState, slotMarker |
| 5000:2da1 | map_area_update | -, areaVisitedBits, save_preview_buf |
| 5000:2e06 | map_area_screen_draw | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:317f | map_area_draw_entry | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:320a | map_area_select | -, menu_cursor, res_param_count, res_param_dest, res_param_src_off, sceneKind, scratch_046e |
| 5000:355b | map_area_table_read | eventNode, eventSeg |
| 5000:3593 | gfx_pal6_cycle_load_3593 | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:3620 | gfx_pal6_cycle | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:383e | map_area_route_anim | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:3c45 | sys_state_glossary | block_06a0(contains menu_glossary_button), gameState, res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:3e5f | menu_glossary | -, block_06a0(contains menu_glossary_button), menu_cursor |
| 5000:425d | menu_glossary_collect | -, menu_glossary_count, nenLevelroute_work, save_preview_buf |
| 5000:42c1 | menu_vlist_tab_select | gfx_mod_palette, res_param_count, res_param_dest, scratch_046e |
| 5000:42f1 | menu_vlist_tab_deselect | gfx_mod_palette, res_param_count, res_param_dest, scratch_046e |
| 5000:43dd | menu_vlist_cursor_place | gfx_mod_first_sprite |
| 5000:440c | menu_vlist_column_select | gfx_mod_palette |
| 5000:443c | menu_vlist_column_deselect | gfx_mod_palette |
| 5000:446c | menu_glossary_entry_view | -, block_06a0(contains menu_glossary_button) |
| 5000:46a8 | menu_list_selected_entry | - |
| 5000:46c8 | menu_text_print | block_06a0(contains menu_glossary_button) |
| 5000:473c | menu_glossary_draw_level_hp | -, hproute_work, nenLevelroute_work, sys_number_value |
| 5000:4a10 | menu_list_button_draw_on | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:4afa | menu_list_button_draw_off | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:4b56 | gfx_orientation_prompt | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:4c8c | gfx_orientation_prompt_anim | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:4e17 | evt_run_route_ending | eventNode, eventSeg, gameState, previousState |
| 5000:4e4c | sys_ending_sequence | gameState, previousState |
| 5000:5fd9 | gfx_staff_roll | - |
| 5000:6444 | evt_run_omake | eventNode, eventSeg, gameState |
| 5000:6469 | sys_state_save_prompt | gameState, previousState |
| 5000:672f | save_file_menu | areaVisitedBits, chapter[route], condResult, eventArg, eventNode, eventSeg, flagsA[route], flagsB, gameState, hp[route], magic, menu_cursor, nenLevel[route], previousState, res_param_count, res_param_dest, res_param_ |
| 5000:68cc | save_menu_save | gameState, menu_cursor, res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:697b | save_menu_draw | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:6a06 | save_slot_select | menu_cursor |
| 5000:6ad7 | save_file_screen_header | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:6d66 | save_file_draw_preview | -, block_06a0(contains menu_glossary_button), res_param_count, res_param_dest, res_param_src_off, scratch_046e, sys_number_value |
| 5000:700d | save_slot_draw_label | res_param_count, res_param_dest, res_param_src_off, scratch_046e |
| 5000:7117 | save_write_slot | magic, res_param_count, res_param_dest, res_param_src_off, scratch_046e, slotMarker |
| 5000:7223 | sys_state_options | gameState |
| 5000:7276 | menu_options_main | -, nenLevelroute_work, save_preview_buf |
| 5000:7415 | menu_sound_test | snd_test_se |
| 5000:7503 | menu_options | optionToggle |
| 5000:7553 | menu_debug_flags_b_edit | -, menu_debug_flag_b_index |
| 5000:7637 | menu_debug_flags_a_edit | -, menu_debug_flag_a_index |
| 5000:77c1 | menu_debug_scene_viewer_loop | -, battle_aura_player, block_06a0(contains menu_glossary_button), hproute_work, nenLevelroute_work, sceneBackground, sceneMusic, sceneMusic2, scenePortraitL, scenePortraitR, sceneSprite |
| 5000:7e7d | menu_sound_test_draw_bgm | sys_number_value |
| 5000:7ecc | menu_sound_test_draw_se | sys_number_value |
| 5000:8015 | menu_debug_flags_b_draw | -, sys_number_value |
| 5000:80b5 | menu_debug_flags_a_draw | -, sys_number_value |
| 5000:8155 | gfx_digits_to_tiles | -, nenLevelroute_work, save_preview_buf |
| 5000:8321 | sys_init_boot_vars | menu_debug_flag_a_index, menu_debug_flag_b_index, optionToggle, routesCleared, snd_test_se |
| 5000:8351 | sys_new_game_init | -, chapter[route], hp[route], nenLevel[route], routesCleared, statC[route] |
| 5000:8565 | sys_scene_state_reset | areaIndex, areaVisitedBits, gfx_portrait_slot0, gfx_portrait_slot1, gfx_scene_bg_id, gfx_scene_strip_id, sceneKind, slotMarker |
| 5000:8592 | save_ieep_sync_route_record | -, nenLevel[route], nenLevelroute_work, routesCleared, save_preview_buf |
| 5000:8623 | save_route_clear_write | -, block_06a0(contains menu_glossary_button), nenLevelroute_work, routesCleared, save_preview_buf |
| 5000:70bc | save_slot_check | save_preview_buf, 0708 |
| 5000:2c46 (site 2c66-2c7c) | sys_scene_kind_dispatch (auto-save on area map) | eventNode, eventSeg, slotMarker |
