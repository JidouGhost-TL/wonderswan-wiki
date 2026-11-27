---
id: uchuu-senkan-yamato-save-map
title: "Uchuu Senkan Yamato — Save map"
sidebar_label: "Save map"
slug: /titles/uchuu-senkan-yamato-save-map
---

# Uchuu Senkan Yamato: save map

Part of [Uchuu Senkan Yamato](/titles/uchuu-senkan-yamato#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/uchuu-senkan-yamato/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/uchuu-senkan-yamato/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/uchuu-senkan-yamato/uchuu-senkan-yamato.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: f1_days_left (field 18), 369 to 0, only with a later build (not released yet). Give it as `--value` `0`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (51 fields, 22 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x10 | unused head | Unused; zero in every observed save, never read (boot reads start at 0x0010) | - | likely |
| cartridge SRAM | 0x0010 | 2 | file1 check | File 1 check word: low byte = XOR of the 0x1A3 bytes from 0x0012, high byte = 8-bit sum of the same bytes | u16le (xor8 \| sum8&lt;&lt;8) | confirmed |
| cartridge SRAM | 0x0012 | 6 | file1 magic | Signature "YAMATO"; a file counts as valid only when the check word and this text both match | ascii | confirmed |
| cartridge SRAM | 0x0018 | 1 | f1 unknown 18 | Unknown; zero in every observed save | u8 | guessed |
| cartridge SRAM | 0x0019 | 1 | f1 stage | Current stage number (1-based; 2 shows as STAGE 02-1); also selects the stage title on the Load screen | u8 | confirmed |
| cartridge SRAM | 0x001a | 1 | f1 stage part | Part within the stage (the "-1" of STAGE 02-1); reset to 1 on every stage change | u8 | likely |
| cartridge SRAM | 0x001b | 1 | f1 var 1b | Unknown live-state byte; always 0 when saved, used and zeroed by battle and stage code | u8 | guessed |
| cartridge SRAM | 0x001c | 1 | f1 var 1c | Unknown; 1 from early in a new game | u8 | guessed |
| cartridge SRAM | 0x001d | 2 | f1 turn | Battle turn number; shown on the battle screen as TURN nn | u16le | confirmed |
| cartridge SRAM | 0x001f | 1 | f1 battle phase | Side to move: 0 = enemy phase (moves first each turn), 1 = player phase | u8 enum | likely |
| cartridge SRAM | 0x0020 | 1 | f1 units active | Own units still in action, recounted over the 49 unit records | u8 | likely |
| cartridge SRAM | 0x0021 | 1 | f1 units start | Own units at battle start | u8 | likely |
| cartridge SRAM | 0x0022 | 1 | f1 units pct | Remaining force in percent: 100 * active / start | u8 | confirmed |
| cartridge SRAM | 0x0023 | 2 | f1 var 23 | Unknown 16-bit counter (set to 0x600 in one routine, incremented in another, snapshotted at stage transitions) | u16le | guessed |
| cartridge SRAM | 0x0025 | 1 | f1 var 25 | Unknown; 0x20 from game start | u8 | guessed |
| cartridge SRAM | 0x0026 | 1 | f1 var 26 | Unknown; 0x20 from game start | u8 | guessed |
| cartridge SRAM | 0x0027 | 2 | f1 day index a | Day-counter part A: per-stage base from ROM table c000:B96B[stage] (stage 2 = 6) | u16le | likely |
| cartridge SRAM | 0x0029 | 2 | f1 day index b | Day-counter part B: sum of per-flag day costs (ROM table c000:B94F) over set stage flags | u16le | likely |
| cartridge SRAM | 0x002b | 2 | f1 days left | Days left until Earth is destroyed (shown as "after 369 days" on the Load screen) | u16le | confirmed |
| cartridge SRAM | 0x002d | 2 | f1 year | Calendar year (2199) | u16le | confirmed |
| cartridge SRAM | 0x002f | 1 | f1 month | Calendar month (10) | u8 | confirmed |
| cartridge SRAM | 0x0030 | 1 | f1 day | Calendar day of month (3) | u8 | confirmed |
| cartridge SRAM | 0x0031 | 2 | f1 var 31 | Unknown mode/state word (takes values 0x12/0x25/0x4B in battle code incl. after suspending; 0 when saved) | u16le | guessed |
| cartridge SRAM | 0x0033 | 1 | f1 var 33 | Unknown small counter (0xFF at new game; set to 2/3/4 and incremented in stage code) | u8 | guessed |
| cartridge SRAM | 0x0034 | 0x91 | f1 unknown 34 | Unknown; zero in every observed save (upper part is scratch cleared at stage transitions) | - | guessed |
| cartridge SRAM | 0x00c5 | 0x20 | f1 stage flags | Per-stage flags: slot ROM-table c000:B8F0[stage] is set to 1; entry 1 is set from game start | u8 array | likely |
| cartridge SRAM | 0x00e5 | 1 | f1 cleared flag | Game-cleared flag: when set, the title and load menus offer extra entries and the 16 unlock flags are all set to 1 | u8 bool | likely |
| cartridge SRAM | 0x00e6 | 0x10 | f1 unlock flags | 16 unlock flags (entries 0, 1, 8 set at new game; all set once the game is cleared) | u8 array | likely |
| cartridge SRAM | 0x00f6 | 0x19 | f1 scratch f6 | Scratch snapshot area written at stage transitions (copies of the 0x23 counter, crew, a block-B slice, days left); zero in observed saves | - | guessed |
| cartridge SRAM | 0x010f | 2 | f1 settings copy | Copy of live bytes 0x13DD/0x13DE (both 1 from boot) taken at save time and restored on load; 0 in the second byte triggers extra init 4000:662D on load | u8,u8 | likely |
| cartridge SRAM | 0x0111 | 1 | f1 var 111 | Unknown; 0xFF from early in stage 1 | u8 | guessed |
| cartridge SRAM | 0x0112 | 2 | f1 materials | MATERIALS resource (shown on the Load screen; capped at 9999) | u16le | confirmed |
| cartridge SRAM | 0x0114 | 1 | f1 crew | CREW count (always 114 minus LOST; 114 at new game) | u8 | confirmed |
| cartridge SRAM | 0x0115 | 1 | f1 lost | LOST count (sum of the two loss counters at 0x116/0x117) | u8 | confirmed |
| cartridge SRAM | 0x0116 | 1 | f1 lost a | Loss counter A (raised/lowered by the crew-loss routines; added into LOST) | u8 | likely |
| cartridge SRAM | 0x0117 | 1 | f1 lost b | Loss counter B (raised in battle accounting; added into LOST) | u8 | likely |
| cartridge SRAM | 0x0118 | 0x18 | f1 unknown 118 | Unknown; zero (first byte is zeroed together with the loss counters) | - | guessed |
| cartridge SRAM | 0x0130 | 7 | f1 var 130 | Unknown 7-byte battle-results block (06 01 00 08 08 08 08 at new game; first byte is a counter) | u8 x7 | guessed |
| cartridge SRAM | 0x0137 | 0x66 | f1 unknown 137 | Unknown; zero in every observed save | - | guessed |
| cartridge SRAM | 0x019d | 0x16 | f1 ship slots | 22-entry table: battle unit number assigned to each ship, 0xFF = none | u8 array | likely |
| cartridge SRAM | 0x01b3 | 2 | f1 materials gain | Pending MATERIALS gain: added into MATERIALS (capped at 9999) by c000:433B, then cleared | u16le | likely |
| cartridge SRAM | 0x01b5 | 0x1a5 | file2 | File 2: same layout as File 1 (0x0010-0x01B4) shifted by 0x1A5; check word at 0x01B5, "YAMATO" at 0x01B7 | as File 1 | confirmed |
| cartridge SRAM | 0x035a | 0x1a5 | file1 backup | Backup copy of File 1, written right after it; used to restore File 1 at power-on if File 1 fails its check (both erased if both fail) | as File 1 | confirmed |
| cartridge SRAM | 0x04ff | 0x1a5 | file2 backup | Backup copy of File 2 (same rule) | as File 1 | confirmed |
| cartridge SRAM | 0x06a4 | 2 | suspend check | Suspend record check word: XOR8 \| SUM8&lt;&lt;8 over the 0xCEE bytes from 0x06A6 | u16le | confirmed |
| cartridge SRAM | 0x06a6 | 6 | suspend magic | Signature "YAMATO" of the suspend record; when valid the title offers resume | ascii | confirmed |
| cartridge SRAM | 0x06ac | 0xf9 | suspend main | Same main game block as File 1 0x0018-0x0110 | as File 1 | confirmed |
| cartridge SRAM | 0x07a5 | 0xa4 | suspend fleet | Same fleet block as File 1 0x0111-0x01B4 | as File 1 | confirmed |
| cartridge SRAM | 0x0849 | 0xb4b | suspend battle | Battle/map state at the moment of suspending (unit records etc.); internal layout not decoded | raw | confirmed |
| cartridge SRAM | 0x1394 | 0x6c6c | work memory | Not save data: the game uses the rest of the cartridge RAM as working memory (the live save blocks sit at 0x13DF/0x14D8/0x1697) | - | confirmed |
| built-in EEPROM | 0x0000 | 0x800 | ieep unused | Not used by this game: byte-identical in every observed state including power-on | - | confirmed |

## Saved fields (7)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-1000f | 0x10 | sram_unused_head | code+diff (boot reads start at 0x10) | - |
| SRAM window 0x10010-101b4 | 0x1a5 | sram_file1 | writer c000:CB3D; recomputed check; boot reads c000:CABD | c000:CB3D |
| SRAM window 0x101b5-10359 | 0x1a5 | sram_file2 | writer c000:CBCF; recomputed check on second-file save | c000:CB3D |
| SRAM window 0x1035a-104fe | 0x1a5 | sram_file1_backup | writer c000:CBB1; repair c000:CD4F | c000:CB3D,c000:CD4F |
| SRAM window 0x104ff-106a3 | 0x1a5 | sram_file2_backup | writer c000:CC2D; repair c000:CD4F | c000:CB3D,c000:CD4F |
| SRAM window 0x106a4-11393 | 0xcf0 | sram_suspend | writer c000:CE9C; recomputed check on suspend save | c000:CE9C |
| IEEP:0000-07FF | 0x800 | internal_eeprom | identical in all states incl. power-on | - |

## Game code that changes saved values (39)

| Address | Name | Updates |
|---|---|---|
| c000:CB3D | save_file_write | sram_file1\|sram_file2 (BL=0/1) and its backup |
| c000:CC4D | load_file | game_block_a, game_block_b, game_flag_13DD/13DE |
| c000:CA85 | file_check_calc (far entry) | AX |
| c000:CAA2 | file_check_calc_body | AX = xor8 \| sum8&lt;&lt;8 |
| c000:CAC6 | file_is_valid (CF=1 valid) | CF |
| c000:CCE5 | file_erase | file and its backup (BL=0/1) |
| c000:CD4F | power_on_check_repair | sram_file1/2 and backups |
| c000:CE02 | copy_file_to_backup | sram_file1_backup\|sram_file2_backup |
| c000:CE42 | suspend_check_calc | AX |
| c000:CE5A | suspend_is_valid | CF |
| c000:CE9C | suspend_write | sram_suspend |
| c000:CF2B | suspend_load | game_block_a, game_block_b, battle_state |
| d000:0822 | cleared_unlock_all | file 0xE6-0xF5 (+backup,  check) of each cleared file |
| d000:06C2 | title_menu_build | menu flags 1000:3CA7.. |
| 4000:84C6 | load_screen_fill (in larger routine) | screen |
| 6000:1DC0 | new_game_init | game_block_a, game_block_b defaults; ends calling B90C |
| c000:4195 | stage_advance_dispatch | stage_no (+part reset via 4327) |
| c000:4177 | mark_stage_flag | stage_flags |
| c000:B90C | recompute_days_and_calendar | days_left, date (via B917+B9A3) |
| c000:B917 | compute_day_index | day_index_a, day_index_b |
| c000:B9A3 | calendar_from_day | days_left, cal_year, cal_month, cal_day |
| c000:BA92 | count_active_units | units_active |
| c000:BAC4 | units_percent | units_pct |
| c000:C1EE | battle_setup_clear | battle_state cleared,  units_start=0 |
| 6000:2188 | battle_turn_init | battle_turn=1, battle_phase=0 |
| 6000:3272 | turn_advance (in 6000:326B region) | battle_turn+=1 when phase==0 |
| c000:C9EF | stage_transition_reset | part/turn/phase/13EA/scratch/stage_flags/roster reset; cleared=1; days recomputed |
| c000:4330 | clear_materials_gain | materials_gain=0 |
| c000:433B | apply_materials_gain | materials=min(materials+gain, 9999) |
| c000:4352 | crew_loss_add | lost_a+=1; lost=A+B; crew=114-lost |
| c000:4370 | crew_loss_remove | lost_a-=1; lost=A+B; crew=114-lost |
| 6000:3048 | materials_gain_add (label) | materials_gain+=BX |
| 6000:1261 | battle_loss_accounting (region 123B-127F) | lost_b+=1; lost=A+B; crew; 14DF |
| 6000:E399 | battle_result_transfer (region E399-E3DB) | materials,  var_14F7 block,  cleared_flag |
| 5000:D7D3 | save_confirm_event (label) | calls save_file_write |
| 4000:8B0A | load_confirm_event (label) | calls load_file (precheck 4000:8A95) |
| 6000:4ADA | suspend_event_call (label) | calls suspend_write |
| 4000:662D | extra_init_on_load | ? (runs when 13DE copy is 0) |
| 4000:41A0 | reset | whole boot incl. save repair |
