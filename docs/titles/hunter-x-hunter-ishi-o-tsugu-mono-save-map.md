---
id: hunter-x-hunter-ishi-o-tsugu-mono-save-map
title: "Hunter × Hunter: Ishi o Tsugu Mono — Save map"
sidebar_label: "Save map"
slug: /titles/hunter-x-hunter-ishi-o-tsugu-mono-save-map
---

# Hunter × Hunter: Ishi o Tsugu Mono: save map

Part of [Hunter × Hunter: Ishi o Tsugu Mono](/titles/hunter-x-hunter-ishi-o-tsugu-mono#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Saved fields (25)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0580 | 1 | slotMarker | slot+1 (save routine 5000:46bf) | 5 |
| 0x0581 | 1 | location | current location L (event engine 5000:93e2; IshiScript: location tables indexed by [0581]) | 6 |
| 0x0582-0583 | 2 | days | days / points counter, cap 999 (file screen 5000:4562; event action 0A adds, condition 06 compares; 9000:0000 adds [0591]) | 6 |
| 0x0584-0585 | 2 | money | money, cap 49999 (actions 06/07; condition 04; file screen 5000:45E6; new game 5000 by 5000:49bd) | 9 |
| 0x0586 | 1 | partySize | party size (condition 00; new game 2) | 5 |
| 0x0587-058a | 4 | partySlot[4] | party member per slot (slot 0 = Gon; 0588..058a tested by condition 01; FF = empty) | 16 |
| 0x058b-058e | 4 | portrait[4] | party member portrait variant | 12 |
| 0x058f | 1 | slot4 | 4th party slot member, FF = empty (condition 02; 9000:0000) | 3 |
| 0x0590 | 1 | mobileState0590 | Cyber Mobile state (9000:0000 clamps to 0..2) | 6 |
| 0x0591-0592 | 2 | pendingDays | added to 0582 by 9000:0000, then set FFFF | 5 |
| 0x0593-0594 | 2 | fare | fare / cost compared with money (condition 03; 9000:0000 subtracts it from money) | 5 |
| 0x0595-0596 | 2 | locationWord | per-location word (table 6000:0E98 indexed by L; 5000:8000/93c1/aaf0) | 7 |
| 0x0597 | 1 | mapMode | field map mode 0..3 (5000:8000 switch; 5000:20b0) | 18 |
| 0x0598-05a1 | 10 | memberStat[10] | stat per roster member (condition 05 compares 0598[m-1]; 5000:3125 tests > 0xBF) | 5 |
| 0x05a2-05ab | 10 | list05a2[10] | 10-byte list cleared by action 0B (entries equal to arg := FF); FF-filled by the new game 5000:49bd | 4 |
| 0x05ac-05eb | 64 | statusTables | roster status tables (actions 08/09 via 5000:aa61/aa7c; base 05ac taken by 5000:49bd and 9000-segment routines); 05ad-05bb and 05bd-05eb only touched by block copies in the runs | 5 |
| 0x05ec-060b | 32 | itemBits | 256-bit item/event bit field (actions 01/02 GIVE/TAKE_ITEM via the bit routine 4000:04f9 with base 05ec; condition 08) | 2 |
| 0x060c-064b | 64 | mobileBits | 512-bit field of the Cyber Mobile routines (9000:1609/17d0/1a69/2c69, bit routine 4000:04f9 with base 060c) | 2 |
| 0x064c-06eb | 160 | mobileRecords[10] | 10 records of 16 bytes (FF-filled by 9000:257d; 9000:2480 counts entries != FF) | 3 |
| 0x06ec | 1 | placementCount | actor placement count (5000:89b8/93e2) | 5 |
| 0x06ed-072c | 64 | actorPlacement | roster actor placement/location bytes (IshiScript: placement list; 5000:aa95/ab59/ac91/ad53/b032 bases 06ed, 06fd, 070d, 071d) | 14 |
| 0x072d-073c | 16 | actorState | actor state per slot (action 03 SET_STATE: [072d + slot]; base 072d 5000:89b8/93e2/aa95) | 5 |
| 0x073d-0741 | 5 | sceneState | scene state (5000:280a/89b8/8cd1/a0e5/a196/a247) | 32 |
| 0x0742-0773 | 50 | partyField[10][5] | ten arrays of 5 entries (stride 5: 0742, 0747, 074c, 0751, 0756, 075b, 0760, 0765, 076a, 076f): party field state (5000:a2cb/b828/ad53/b5d9/b69c/aaf0; values look like screen x/y, animation frames and locations) | 118 |
| 0x0774-0775 | 2 | magic | AA55 (save routine 5000:46bf) | 4 |

## Game code that changes saved values (100)

| Address | Name | Updates |
|---|---|---|
| - | add_sub_txt_str_ptr *(guessed)* | -, txt_str_ptr |
| 4000:0000 reset | reset | -, actorPlacement, actorState, days, evop_amount, evop_record_ptr, fare, itemBits, list05a2[10], locationWord, magic, memberStat[10], menu_cursor, mobileBits, mobileRecords[10], mobileState0590, money, partyField105_w |
| 4000:1314 | set_bits_sys_frame_counter *(guessed)* | sys_frame_counter |
| 4000:134d | save_eeprom_write_block | - |
| 4000:13b3 | save_eeprom_read_block | -, save_preview_buffer |
| 4000:14b8 | add_to_sys_frame_counter *(guessed)* | sys_frame_counter |
| 4000:80f2 | txt_string_copy | mobileRecords[10] |
| 5000:0b30 | sys_title_credits | -, location_work, portrait4_work |
| 5000:20b0 | sys_prologue | partyField[10][5], portrait4_work |
| 5000:280a | sys_prologue_scene | partyField[10][5], sceneState |
| 5000:2e6f | sys_ending_scroll | portrait4_work |
| 5000:3c65 | save_load_screen | actorPlacement, actorState, days, fare, itemBits, list05a2[10], location, locationWord, magic, memberStat[10], menu_cursor, mobileBits, mobileRecords[10], mobileState0590, money, partyField[10][5], partySize, partySlo |
| 5000:3e2b | save_save_screen | menu_cursor |
| 5000:42bb | save_slot_select | menu_cursor |
| 5000:44af | save_file_show_place | portrait4_work |
| 5000:46bf | save_write_slot | magic, slotMarker |
| 5000:49bd | sys_new_game | days, fare, list05a2[10], location, locationWord, mapMode, memberStat[10], mobileState0590, money, partySize, partySlot[4], pendingDays, portrait[4], slot4, slotMarker, statusTables |
| 5000:8000 | map_field_main | evt_actor |
| 5000:888a | map_field_enter | mapMode, partyField[10][5] |
| 5000:8907 | map_field_init_player | mapMode, partyField[10][5] |
| 5000:89b8 | evt_placement_89b8 | actorState, partyField[10][5], placementCount, sceneState |
| 5000:8b53 | map_wait_key_interlude | mapMode, partyField105_work, partyField[10][5], sceneState, sceneState_work |
| 5000:8cd1 | evt_scene_state_8cd1 | mapMode, partyField105_work, partyField[10][5], sceneState |
| 5000:9124 | map_player_take_out_mobile | mapMode, partyField[10][5] |
| 5000:91cd | map_player_reset_pose | mapMode, partyField[10][5] |
| 5000:93d5 | evt_run_arrival | evt_actor |
| 5000:93e2 | evt_interpreter | actorState, days, evop_amount, evop_record_ptr, evt_actor, evt_party_slot_index, evt_transfer_location, list05a2[10], location, menu_cursor, money, portrait[4], txt_record_ptr |
| 5000:9ced | txt_print_record | txt_record_ptr |
| 5000:a0e5 | evt_portrait_layout_1_open | partyField105_work, partyField[10][5], sceneState, sceneState_work |
| 5000:a196 | evt_portrait_layout_2_open | partyField105_work, partyField[10][5], sceneState, sceneState_work |
| 5000:a247 | evt_portrait_layout_3_open | partyField105_work, sceneState, sceneState_work |
| 5000:a2cb | evt_portrait_layout_close | partyField[10][5], sceneState |
| 5000:a834 | evt_screen_close | partySlot[4] |
| 5000:a919 | evt_party_join | partyField105_work, partyField[10][5], partySize, partySlot[4], portrait[4], sceneState, sceneState_work |
| 5000:aa1c | evt_party_leave | partySize, partySlot[4], portrait[4] |
| 5000:aa42 | evt_party_portraits_reset | portrait[4] |
| 5000:aa61 | evt_status_a | memberStat[10] |
| 5000:aa7c | evt_status_b | memberStat[10] |
| 5000:aa95 | evt_placement_remove | actorPlacement, actorState, placementCount |
| 5000:aaf0 | map_location_word_aaf0 | locationWord, mapMode, partyField[10][5] |
| 5000:ab59 | evt_location_enter_placement | actorPlacement, placementCount |
| 5000:ac91 | evt_placement_ac91 | partyField[10][5], portrait4_work, sceneState |
| 5000:ad53 | evt_placement_ad53 | -, partyField105_work, partyField[10][5], portrait4_work, sceneState, sceneState_work |
| 5000:aeed | map_actor_face_player | actorPlacement, partyField[10][5] |
| 5000:b032 | evt_placement_b032 | -, portrait4_work |
| 5000:b0f3 | evt_gate_exit | portrait4_work |
| 5000:b15b | map_metatile | actorPlacement_work |
| 5000:b26e | map_metatile_b26e | -, partyField105_work, portrait4_work, sceneState_work |
| 5000:b3a4 | map_location_word_load | locationWord |
| 5000:b3bd | copy_into_sceneState *(guessed)* | sceneState |
| 5000:b57c | map_actor_animate | partyField[10][5] |
| 5000:b5d9 | map_npc_wander_step | actorPlacement, actorPlacement_work, partyField[10][5] |
| 5000:b69c | map_actor_move_step | actorPlacement, partyField[10][5] |
| 5000:b757 | map_actor_start_animation | partyField[10][5] |
| 5000:b828 | map_actor_move_by | partyField[10][5] |
| 5000:b861 | map_actor_draw | partyField[10][5] |
| 5000:b956 | txt_ctl_face_change | portrait4_work, portrait[4] |
| 5000:bb64 | menu_choice | evt_party_slot_index, menu_cursor, sceneState |
| 5000:bf45 | menu_cursor_auto_step | menu_cursor |
| 9000:0000 | mobile_travel_scene | days, fare, location, mobileState0590, money, pendingDays, slot4 |
| 9000:0420 | mobile_travel_anim | scratch_0802 |
| 9000:071f | mobile_travel_anim_init | scratch_0802 |
| 9000:077b | mobile_mail_send | -, mobileState0590_work |
| 9000:0c7c | mobile_mail_choose_recipient | scratch_0802 |
| 9000:0e2f | mobile_mail_no_recipient | scratch_0802 |
| 9000:1212 | mobile_mail_inbox | mobileState0590_work |
| 9000:1609 | mobile_mail_read | scratch_0802 |
| 9000:17d0 | mobile_mail_inbox_open | scratch_0802 |
| 9000:1c1d | mobile_top_menu | scratch_0802 |
| 9000:1eef | mobile_top_menu_anim | -, mobileState0590_work, scratch_0802 |
| 9000:201d | mobile_screen_state_clear | -, scratch_0802 |
| 9000:20c5 | mobile_keyword_search | -, scratch_0802 |
| 9000:2480 | mobile_records_count | - |
| 9000:25d4 | mobile_keyword_cursor_25d4 | scratch_0802 |
| 9000:2626 | mobile_keyword_cursor_2626 | scratch_0802 |
| 9000:265f | mobile_keyword_cursor_265f | scratch_0802 |
| 9000:2696 | mobile_keyword_cursor_2696 | scratch_0802 |
| 9000:2911 | mobile_keyword_compare | - |
| 9000:2c69 | mobile_record_apply_effects | money |
| 9000:2d64 | mobile_record_unlock | - |
| 9000:2dbd | mobile_link_screen | -, mobileState0590_work, scratch_0802 |
| 9000:3228 | mobile_link_group_move | scratch_0802 |
| 9000:3288 | mobile_link_list_refresh | mobileState0590_work, scratch_0802 |
| 9000:329d | mobile_link_cursor_move | mobileState0590_work, scratch_0802 |
| 9000:332c | mobile_link_button_move | - |
| 9000:351d | mobile_link_count_group | - |
| 9000:356c | mobile_link_list_draw | - |
| 9000:3b1a | mobile_travel_screen | mobileState0590_work, scratch_0802 |
| 9000:3fff | mobile_travel_reserve | fare, mobileState0590, pendingDays, slot4 |
| 9000:4266 | mobile_travel_next_dest | mobileState0590_work |
| 9000:42b4 | mobile_travel_prev_dest | mobileState0590_work |
| 9000:430e | mobile_travel_next_transport | mobileState0590_work |
| 9000:4343 | mobile_travel_prev_transport | mobileState0590_work |
| 9000:447b | mobile_travel_count_dests | scratch_0802 |
| 9000:44bf | mobile_travel_count_transports | scratch_0802 |
| 9000:4559 | mobile_travel_load_hub | - |
| 9000:49b8 | mobile_open_picture | scratch_0802 |
| 9000:4b75 | mobile_open_picture_anim | scratch_0802 |
| 9000:4c2b | mobile_close_picture | scratch_0802 |
| 9000:4de3 | mobile_close_picture_anim | scratch_0802 |
