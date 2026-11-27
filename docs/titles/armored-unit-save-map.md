---
id: armored-unit-save-map
title: "Armored Unit — Save map"
sidebar_label: "Save map"
slug: /titles/armored-unit-save-map
---

# Armored Unit: save map

Part of [Armored Unit](/titles/armored-unit#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/armored-unit/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/armored-unit/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/armored-unit/armored-unit.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Music (BGM) (field 3), on (1) to off (0), with Swankit v0.1.1. Give it as `--value` `[0]`. Restore from your backup: reversing the edit after the game has saved again does not undo the game's other changes. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (72 fields, 70 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 7680 | work memory | Game working memory (map, battle and screen state). Rebuilt at power-on; not part of the save (no byte here is read before the game rewrites it) | - | confirmed |
| cartridge SRAM | 1e00 | 2 | signature | Save signature, the letters MS | ascii | confirmed |
| cartridge SRAM | 1e02 | 2 | signature version | Second half of the signature, bytes 01 03; any mismatch in the 4 signature bytes makes the game wipe and rebuild the whole save block | u8 x2 | confirmed |
| cartridge SRAM | 1e04 | 1 | BGM on | BGM/music switch (1 = on, 0 = off); music calls are skipped when 0 | u8 bool | confirmed |
| cartridge SRAM | 1e05 | 1 | sound effects on | Sound effect switch (1 = on, 0 = off) | u8 bool | confirmed |
| cartridge SRAM | 1e06 | 1 | ending seen | Set to 1 after the story ending; lets the mode menu cursor reach extra entries | u8 bool | likely |
| cartridge SRAM | 1e07 | 1 | game mode | Mode last chosen on the mode menu: 0 story, 1 trial, 2 duel, 3 options, 4 extra options page (after the ending) | u8 enum | confirmed |
| cartridge SRAM | 1e08 | 1 | last battle won | 1 after a stage is cleared, 0 when a stage starts, is lost, or a mode is picked | u8 bool | confirmed |
| cartridge SRAM | 1e09 | 1 | current stage / result | Stage being played (0-15); 0x10 = all 16 cleared, 0x13 = game over (0x11/0x12 handled at boot but never written) | u8 | confirmed |
| cartridge SRAM | 1e0a | 1 | active file | Number of the save file in use (1-8; 9 while duelling with the guest record); 0 before any file is made | u8 | confirmed |
| cartridge SRAM | 1e0b | 42 | unit unlock flags | One byte per unit type 0-41: bit 7 set = type can be picked on the unit screen (others show as X). Types 0-7, 13, 14 open from the start; beating story stages 4/8/12/16 opens types 8/9/10/11 and the ending opens 12 | bitflags (bit7) | confirmed |
| cartridge SRAM | 1e35 | 7 | unknown | No reader or writer found; zero in the template and in all 219 saves | - | unknown |
| cartridge SRAM | 1e3c | 29 | opponent record | Record 0: the current stage opponent, same layout as a file record; rebuilt from ROM tables when a stage starts (TP and stage bytes set to FF, second-round byte untouched); in duel mode the link foe overwrites type/HP/ENG | record | confirmed |
| cartridge SRAM | 1e59 | 1 | file 1 type | Unit type 0-41 (FF = empty file); also picks the names shown (type 0 = KNIGHT, pilot SHUNER) | u8 (FF empty) | confirmed |
| cartridge SRAM | 1e5a | 1 | file 1 second round | 0 = first round of 16 stages, 1 = second round with harder opponents; flips when stage 16 has a mark (marks then reset) | u8 bool | confirmed |
| cartridge SRAM | 1e5b | 1 | file 1 HP | Hit points | u8 | confirmed |
| cartridge SRAM | 1e5c | 1 | file 1 ENG | Energy | u8 | confirmed |
| cartridge SRAM | 1e5d | 1 | file 1 TP | Upgrade points (TP); the stage mark earned is added on clear, capped at 99 | u8 | confirmed |
| cartridge SRAM | 1e5e | 8 | file 1 equipment | 8 equipment slots, one item id each (FF empty): 00 MOVE, 01 SONOR, 04 VULCAN, 0A STUN-G | u8 x8 (FF empty) | confirmed |
| cartridge SRAM | 1e66 | 16 | file 1 stage marks | 16 bytes, one per stage: best mark 0-4 (0 = not cleared; kept only if better than before). Rank: clean win 4 (fast) / 3 (slow), costly win 2 / 1; fast means a battle counter under 64 | u8 x16 (0-4) | confirmed |
| cartridge SRAM | 1e76 | 1 | file 2 type | Unit type 0-41 (FF = empty file); also picks the names shown | u8 (FF empty) | confirmed |
| cartridge SRAM | 1e77 | 1 | file 2 second round | 0 = first round of 16 stages, 1 = second round with harder opponents | u8 bool | confirmed |
| cartridge SRAM | 1e78 | 1 | file 2 HP | Hit points | u8 | confirmed |
| cartridge SRAM | 1e79 | 1 | file 2 ENG | Energy | u8 | confirmed |
| cartridge SRAM | 1e7a | 1 | file 2 TP | Upgrade points (TP); the stage mark earned is added on clear, capped at 99 | u8 | confirmed |
| cartridge SRAM | 1e7b | 8 | file 2 equipment | 8 equipment slots, one item id each (FF empty) | u8 x8 (FF empty) | confirmed |
| cartridge SRAM | 1e83 | 16 | file 2 stage marks | 16 bytes, one per stage: best mark 0-4 (0 = not cleared) | u8 x16 (0-4) | confirmed |
| cartridge SRAM | 1e93 | 1 | file 3 type | Unit type 0-41 (FF = empty file); also picks the names shown | u8 (FF empty) | confirmed |
| cartridge SRAM | 1e94 | 1 | file 3 second round | 0 = first round of 16 stages, 1 = second round with harder opponents | u8 bool | confirmed |
| cartridge SRAM | 1e95 | 1 | file 3 HP | Hit points | u8 | confirmed |
| cartridge SRAM | 1e96 | 1 | file 3 ENG | Energy | u8 | confirmed |
| cartridge SRAM | 1e97 | 1 | file 3 TP | Upgrade points (TP); the stage mark earned is added on clear, capped at 99 | u8 | confirmed |
| cartridge SRAM | 1e98 | 8 | file 3 equipment | 8 equipment slots, one item id each (FF empty) | u8 x8 (FF empty) | confirmed |
| cartridge SRAM | 1ea0 | 16 | file 3 stage marks | 16 bytes, one per stage: best mark 0-4 (0 = not cleared) | u8 x16 (0-4) | confirmed |
| cartridge SRAM | 1eb0 | 1 | file 4 type | Unit type 0-41 (FF = empty file); also picks the names shown | u8 (FF empty) | confirmed |
| cartridge SRAM | 1eb1 | 1 | file 4 second round | 0 = first round of 16 stages, 1 = second round with harder opponents | u8 bool | confirmed |
| cartridge SRAM | 1eb2 | 1 | file 4 HP | Hit points | u8 | confirmed |
| cartridge SRAM | 1eb3 | 1 | file 4 ENG | Energy | u8 | confirmed |
| cartridge SRAM | 1eb4 | 1 | file 4 TP | Upgrade points (TP); the stage mark earned is added on clear, capped at 99 | u8 | confirmed |
| cartridge SRAM | 1eb5 | 8 | file 4 equipment | 8 equipment slots, one item id each (FF empty) | u8 x8 (FF empty) | confirmed |
| cartridge SRAM | 1ebd | 16 | file 4 stage marks | 16 bytes, one per stage: best mark 0-4 (0 = not cleared) | u8 x16 (0-4) | confirmed |
| cartridge SRAM | 1ecd | 1 | file 5 type | Unit type 0-41 (FF = empty file); also picks the names shown | u8 (FF empty) | confirmed |
| cartridge SRAM | 1ece | 1 | file 5 second round | 0 = first round of 16 stages, 1 = second round with harder opponents | u8 bool | confirmed |
| cartridge SRAM | 1ecf | 1 | file 5 HP | Hit points | u8 | confirmed |
| cartridge SRAM | 1ed0 | 1 | file 5 ENG | Energy | u8 | confirmed |
| cartridge SRAM | 1ed1 | 1 | file 5 TP | Upgrade points (TP); the stage mark earned is added on clear, capped at 99 | u8 | confirmed |
| cartridge SRAM | 1ed2 | 8 | file 5 equipment | 8 equipment slots, one item id each (FF empty) | u8 x8 (FF empty) | confirmed |
| cartridge SRAM | 1eda | 16 | file 5 stage marks | 16 bytes, one per stage: best mark 0-4 (0 = not cleared) | u8 x16 (0-4) | confirmed |
| cartridge SRAM | 1eea | 1 | file 6 type | Unit type 0-41 (FF = empty file); also picks the names shown | u8 (FF empty) | confirmed |
| cartridge SRAM | 1eeb | 1 | file 6 second round | 0 = first round of 16 stages, 1 = second round with harder opponents | u8 bool | confirmed |
| cartridge SRAM | 1eec | 1 | file 6 HP | Hit points | u8 | confirmed |
| cartridge SRAM | 1eed | 1 | file 6 ENG | Energy | u8 | confirmed |
| cartridge SRAM | 1eee | 1 | file 6 TP | Upgrade points (TP); the stage mark earned is added on clear, capped at 99 | u8 | confirmed |
| cartridge SRAM | 1eef | 8 | file 6 equipment | 8 equipment slots, one item id each (FF empty) | u8 x8 (FF empty) | confirmed |
| cartridge SRAM | 1ef7 | 16 | file 6 stage marks | 16 bytes, one per stage: best mark 0-4 (0 = not cleared) | u8 x16 (0-4) | confirmed |
| cartridge SRAM | 1f07 | 1 | file 7 type | Unit type 0-41 (FF = empty file); also picks the names shown | u8 (FF empty) | confirmed |
| cartridge SRAM | 1f08 | 1 | file 7 second round | 0 = first round of 16 stages, 1 = second round with harder opponents | u8 bool | confirmed |
| cartridge SRAM | 1f09 | 1 | file 7 HP | Hit points | u8 | confirmed |
| cartridge SRAM | 1f0a | 1 | file 7 ENG | Energy | u8 | confirmed |
| cartridge SRAM | 1f0b | 1 | file 7 TP | Upgrade points (TP); the stage mark earned is added on clear, capped at 99 | u8 | confirmed |
| cartridge SRAM | 1f0c | 8 | file 7 equipment | 8 equipment slots, one item id each (FF empty) | u8 x8 (FF empty) | confirmed |
| cartridge SRAM | 1f14 | 16 | file 7 stage marks | 16 bytes, one per stage: best mark 0-4 (0 = not cleared) | u8 x16 (0-4) | confirmed |
| cartridge SRAM | 1f24 | 1 | file 8 type | Unit type 0-41 (FF = empty file); also picks the names shown | u8 (FF empty) | confirmed |
| cartridge SRAM | 1f25 | 1 | file 8 second round | 0 = first round of 16 stages, 1 = second round with harder opponents | u8 bool | confirmed |
| cartridge SRAM | 1f26 | 1 | file 8 HP | Hit points | u8 | confirmed |
| cartridge SRAM | 1f27 | 1 | file 8 ENG | Energy | u8 | confirmed |
| cartridge SRAM | 1f28 | 1 | file 8 TP | Upgrade points (TP); the stage mark earned is added on clear, capped at 99 | u8 | confirmed |
| cartridge SRAM | 1f29 | 8 | file 8 equipment | 8 equipment slots, one item id each (FF empty) | u8 x8 (FF empty) | confirmed |
| cartridge SRAM | 1f31 | 16 | file 8 stage marks | 16 bytes, one per stage: best mark 0-4 (0 = not cleared) | u8 x16 (0-4) | confirmed |
| cartridge SRAM | 1f41 | 29 | duel guest record | Record 9: the duel-mode guest unit, same layout as a file record; written when picking a unit for a duel | record | confirmed |
| cartridge SRAM | 1f5e | 162 | unused | Not touched by the game; zero in all saves | - | confirmed |
| cartridge SRAM | 2000 | 24576 | beyond cartridge SRAM | Outside the 8 KiB SRAM; the rest of the save file is padding | - | confirmed |

## Saved fields (13)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x11e00-11e03 | 4 | save_signature | code 9000:17b6 compare with ROM e42f:0000; valid in 218/219 saves | 9000:1783 |
| SRAM window 0x11e04 | 1 | opt_bgm_on | code 8000:008f gate; option row 0; play toggle flips only this byte | 8000:a696 (8000:ab09 on, 8000:abff off) |
| SRAM window 0x11e05 | 1 | opt_se_on | code 8000:009f gate; option row 1; play toggle flips only this byte | 8000:a696 (8000:aa98 on, 8000:ab92 off) |
| SRAM window 0x11e06 | 1 | ending_seen | code 9000:1657 sets 1; 8000:a5cc menu limit | 9000:1657 |
| SRAM window 0x11e07 | 1 | game_mode | code 8000:a101; play writes 3 on entering options | 8000:9fb9 (site 8000:a101), 8000:b134 (sites 8000:b2fc,b3e5) |
| SRAM window 0x11e08 | 1 | last_battle_won | code 8000:5223 set, 8000:d846/5010/a104 clear | 8000:4a18 (sites 8000:5223,8000:5010), 8000:d82a (site 8000:d846), 8000:9fb9 (site 8000:a104), 9000:01bd, 9000:1636, 8000:b305, 8000:b3ed |
| SRAM window 0x11e09 | 1 | cur_stage_or_result | code 8000:d843, 8000:500b; play GAME OVER 00->13 | 8000:d82a (site 8000:d843), 8000:4a18 (site 8000:500b), 9000:01b8, 9000:1631 |
| SRAM window 0x11e0a | 1 | active_file | code 8000:ca2d; play 00->01 on file creation | 8000:c874 (sites 8000:ca04,8000:ca2d,8000:cc26,8000:cdfb,8000:ce3d) |
| SRAM window 0x11e0b-11e34 | 42 | unit_unlock_flags | code 8000:bed3 base, 8000:518c/9000:162c set | 8000:4a18 (site 8000:518c), 9000:162c, 9000:1783 |
| SRAM window 0x11e35-11e3b | 7 | save_reserved | zero in template and all 219 saves; no code reference | 9000:1783 (template copy) |
| SRAM window 0x11e3c-11e58 | 29 | opponent_record | code 8000:d82a rebuild; play fill on stage start | 8000:d82a, 8000:cf48 (duel link), 9000:1783 |
| SRAM window 0x11e59-11f40 | 232 | file_records | code 8000:c874 creation; play type-0 and type-1 files | 8000:c874 (create/erase), 8000:4a18 (stage clear), 8000:b5ec (round flip) |
| SRAM window 0x11f41-11f5d | 29 | duel_guest_record | code 8000:c874 duel path via 8000:b6d1 (= 9) | 8000:c874, 9000:1783 |

## Game code that changes saved values (27)

| Address | Name | Updates |
|---|---|---|
| 9000:1783 | save_format_from_template | 1e00-1f5d (0x15e bytes) |
| 9000:17b6 | save_check_signature | calls 9000:1783 + message on mismatch |
| 8000:02db | boot_dispatcher | (spawns handlers) |
| 8000:c874 | unit_select_handler | 1e0a,  record[n] type/round/HP/ENG/TP/equip/marks; erase to FF; duel slot 9 |
| 8000:ca30 | new_file_write_record (site) | record[n] full 29 bytes + 1e0a |
| 8000:d82a | stage_start_set_opponent | 1e09,  1e08,  record 0 (1e3c-1e58) |
| 8000:4a18 | battle_end | 1e09=13/1e08=0 on loss; mark,  TP,  unlock,  1e08=1 on story clear |
| 8000:b5ec | file_pass_clamp_and_round_flip | record[1..8] marks clamp 4; +1 round flag |
| 8000:b67e | find_file_by_type | - |
| 8000:b6ab | find_free_file | - |
| 8000:b6d1 | duel_slot | returns 9 |
| 8000:cf48 | duel_link_opponent | record 0 type/HP/ENG |
| 8000:ceec | duel_file_setup | 1e0a-related duel state |
| 9000:1735 | furthest_stage_of_file | - |
| 9000:1620 | ending_unlock | 1e0b[type=12] bit7,  1e09=10,  1e08=1 |
| 9000:1657 | ending_seen_set | 1e06=1 |
| 9000:0192 | all_clear_detector | 1e09=10,  1e08=0 when all 16 cleared |
| 9000:00ee | boot_result_dispatch | - |
| 8000:008f | bgm_gate | - |
| 8000:009f | se_gate | - |
| 8000:a696 | options_handler | 1e04,  1e05 |
| 8000:9fb9 | mode_menu_handler | 1e07,  1e08=0 |
| 8000:bece | unit_row_draw | - |
| 8000:c070 | unit_detail_draw | - |
| 8000:ffc8 | stage_select_setup | (menu struct) |
| 9000:00d3 | boot_music_select | - |
| 8000:3e2a | dead_format_stub | (would call 9000:1783) |
