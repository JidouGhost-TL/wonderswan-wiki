---
id: kidou-senshi-gundam-vol-2-jaburo-save-map
title: "Kidou Senshi Gundam Vol. 2: Jaburo — Save map"
sidebar_label: "Save map"
slug: /titles/kidou-senshi-gundam-vol-2-jaburo-save-map
---

# Kidou Senshi Gundam Vol. 2: Jaburo: save map

Part of [Kidou Senshi Gundam Vol. 2: Jaburo](/titles/kidou-senshi-gundam-vol-2-jaburo#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kidou-senshi-gundam-vol-2-jaburo/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kidou-senshi-gundam-vol-2-jaburo/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/kidou-senshi-gundam-vol-2-jaburo/kidou-senshi-gundam-vol-2-jaburo.sram), [console's built-in EEPROM (2,048 bytes)](/saves/kidou-senshi-gundam-vol-2-jaburo/kidou-senshi-gundam-vol-2-jaburo.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: current episode (field 3), 16 to 17, only with a later build (not released yet). Give it as `--value` `17`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (23 fields, 21 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 32 | unused | Always zero; kept across power-on but never read or written by the game | - | confirmed |
| cartridge SRAM | 0020 | 16 | signature | Save signature, the text Gundam2_0716_00 plus a zero byte. The first 15 bytes are compared with a ROM template at every power-on; any mismatch wipes the whole save area | ascii | confirmed |
| cartridge SRAM | 0030 | 1 | record in use | 1 while the main record holds a game; the title menu then starts with the cursor on Load | u8 bool | confirmed |
| cartridge SRAM | 0031 | 1 | current episode | Episode number the game resumes at (this volume covers 16-30); loading rejects values outside 13-30 | u8 | confirmed |
| cartridge SRAM | 0032 | 1 | furthest episode | Furthest episode reached (12 = none yet, 31 = finished episode 30); loading accepts 12 or 16-31 | u8 | confirmed |
| cartridge SRAM | 0033 | 1 | last mission result | Number of the last mission-ending branch taken (0-15); selects the post-episode handler and story scripts | u8 | confirmed |
| cartridge SRAM | 0034 | 1 | previous-volume bonus | 1 when clear data from Vol. 1 was found in console shared memory at boot; also set by the game-clear save | u8 bool | confirmed |
| cartridge SRAM | 0035 | 1 | menu selection | Episode-menu selection index copied at menu confirm; restored to the menu when loading | u8 | likely |
| cartridge SRAM | 0036 | 1 | game cleared | 1 once the final episode has been finished; read back by the story scripts | u8 bool | confirmed |
| cartridge SRAM | 0037 | 1 | clear data exported | 1 when the clear record was written to console shared memory for the next volume | u8 bool | confirmed |
| cartridge SRAM | 0038 | 2 | score A, this episode | Battle score of attack type 0 earned this episode: target value per hit plus 50 per kill, with a 1.0x-2.0x catch-up bonus while behind score B; capped at 9999 | u16le | confirmed |
| cartridge SRAM | 003A | 2 | score A, total | Running total of score A, committed at each episode end, capped at 9999; loading rejects totals above 9999 | u16le | confirmed |
| cartridge SRAM | 003C | 2 | score B, this episode | Battle score of attack type 1 earned this episode (mirror of A) | u16le | confirmed |
| cartridge SRAM | 003E | 2 | score B, total | Running total of score B, capped at 9999 | u16le | confirmed |
| cartridge SRAM | 0040 | 2 | score C, this episode | Battle score earned only when the attacker flag is clear (rare: 1 point in episode 16) | u16le | confirmed |
| cartridge SRAM | 0042 | 2 | score C, total | Running total of score C, capped at 9999 | u16le | confirmed |
| cartridge SRAM | 0044 | 2 | crew trust | Crew trust gauge 0-100: starts at 50, +30 per kill capped at 100, also set by battle and story events; 80+ at a mission end sets a bonus story flag | u16le | confirmed |
| cartridge SRAM | 0046 | 185 | story flags | One byte per story flag (0 or 1), flag n at 0046+n; set at mission ends and story/battle events (13/14/22 by the episode-16 result-0 handler, 21 mid-battle; 23 needs trust 80+) | u8 x185 | confirmed |
| cartridge SRAM | 00FF | 207 | backup record | Exact copy of the main record 0030-00FE, refreshed after every save; a main record that fails the load checks is restored from here | same as 0030 | confirmed |
| cartridge SRAM | 01CE | 207 | second record | Same layout as the main record; the save/load routines accept it but no game code calls them with it, and it stayed empty in all observed play | same as 0030 | confirmed |
| cartridge SRAM | 029D | 16 | unused | Always zero; kept across power-on but never written | - | confirmed |
| cartridge SRAM | 02AD | 32083 | work memory | The game's working memory (its data segment lives in cartridge memory). Cleared at every power-on, so not part of the save | - | confirmed |
| shared memory | 8-byte record | 8 | cross-volume record | Record exchanged between volumes in console shared memory (key 0x8000) at game clear: previous volume's scores A/B/C divided by 100 (previous byte 0 also grants the Vol. 1 bonus), then this volume's scores A/B/C divided by 100 (at least 1) and an all-episodes flag | u8 x8 | likely |

## Saved fields (4)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10020 | 16 | sram_signature | boot check b63c:01ca; boot-time reads b63c:01f0 | b63c:01ca (copy from ROM 4000:0000) |
| SRAM window 0x10030 | 0xcf | sram_record_main | save_record faad:0059; diff at first save; boot-time reads faad:0243+ | faad:0059, faad:030e (repair) |
| SRAM window 0x100ff | 0xcf | sram_record_backup | backup faad:0204; byte-equal in all 59 valid saves | faad:0204 |
| SRAM window 0x101ce | 0xcf | sram_record_second | save/load slot arg; only slot-0 callers; all zero | faad:0059 (slot 1, uncalled) |

## Game code that changes saved values (32)

| Address | Name | Updates |
|---|---|---|
| faad:0059 | save_record | sram_record_main (or second slot),  sram_record_backup,  shared_record_buf (clear path) |
| faad:0204 | save_record_backup_tail | sram_record_backup |
| faad:021c | load_record_and_check | work 1105-1109,  110f,  0cf4-0d01,  14bb-1573 |
| faad:030e | load_with_repair | sram_record_main (restore or clear) |
| faad:0006 | read_shared_record | shared_record_buf 278e,  1108,  1110,  1576 |
| b63c:01ca | boot_sig_check | sram 0000-7fff (wipe or partial clear) |
| fa57:0428 | title_menu | menu state 51cc+,  cursor 51d7,  selection 5221 |
| b5f7:0431 | far_copy | dst block |
| fd20:0004 | far_memcpy | dst block |
| fd24:000e | far_memset | dst block |
| b400:19b6 | shared_mem_read | AX status; buffer via service |
| b400:19da | shared_mem_write | AX status; console shared memory |
| b63c:039b | game_init | 0cf4-0d01,  1105-1109 (defaults or loaded) |
| b63c:043e | set_story_flag | story_flags[14bb+n]=1; 1111=0 |
| b63c:0678 | update_furthest | furthest 1106; 1112 (progress); 1114 (final-active) |
| b63c:0776 | mission_end_0 | 1107=0; flags 13, 14, 22 (+23 if trust>=80); furthest via 0678 |
| b63c:0b96 | episode_end | 1107=15; totals commit; 110e; 1576 via all-clear check |
| b63c:04b6 | episode_start_reset | 1400/1401,  1576,  110e/1111/1112/1114,  02d3,  episode scores = 0 |
| b63c:049d | result_message | message box; advance |
| b63c:0614 | commit_scores | totals 0cf6/0cfa/0cfe |
| b724:0860 | add_capped | AX = a+b>c ? d : a+b (min(sum, cap)) |
| f791:1acc | episode_clear_check | 1574/500c (set),  1575/500d (required) |
| c3e7:16ff | all_clear_check | AL = 0xff iff all episodes complete |
| c000:08ac | trust_add | trust 0d00 = min(+30,  100); kills 02d3+1 (cap 999) |
| c000:08ee | add_points | episode score by kind (cap 9999) |
| c000:0f70 | award_path_1 | via add_points/trust_add (forwards caller args) |
| c000:246b | award_path_2 | via add_points kind 0/1 + kind 2 + kill bonus |
| lin f4b31 | battle_setup | battle work vars (4cdc+); masks |
| f791:25f4 | episode_menu | menu state; 1105 (episode),  1109 (selection) |
| fbf0:070e | save_prompt | end-of-episode states; calls save_record(0) on Yes |
| b63c:0c50 | boot_flow | messages; shared read; menu dispatch |
| c000:56ad | script_engine | story/script effects incl. trust set,  flag reads |
