---
id: memories-off-festa-save-map
title: "Memories Off Festa — Save map"
sidebar_label: "Save map"
slug: /titles/memories-off-festa-save-map
---

# Memories Off Festa: save map

Part of [Memories Off Festa](/titles/memories-off-festa#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/memories-off-festa/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/memories-off-festa/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/memories-off-festa/memories-off-festa.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (25 fields, 20 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 32 | unused | Never written; zero in every save examined. | - | confirmed |
| cartridge SRAM | 0x0020 | 1 | progress sum | Check byte 1 of the story block: 8-bit sum of the 5 bytes at 0x22-0x26. | u8 | confirmed |
| cartridge SRAM | 0x0021 | 1 | progress xor | Check byte 2 of the story block: XOR of the 5 bytes at 0x22-0x26. | u8 | confirmed |
| cartridge SRAM | 0x0022 | 1 | story chapter | Story progress: chapter the game resumes at with Continue (0 = no story; routes run 9-12 chapters, e.g. Ayaka's route runs 1-10). | u8 | confirmed |
| cartridge SRAM | 0x0023 | 1 | match adjust | Loss counter for story branching: starts at 10 every route, +1 after each lost card match; each route's ending picks one of four epilogues from it (below 11 / 14 / 17). | u8 | likely |
| cartridge SRAM | 0x0024 | 1 | heroine | Heroine of this story (1-based select position; 2 = Ayaka). Routes: 1,2 (Ayaka),3,4,5,6,7,8 each jump to their own chapter table. | u8 | confirmed |
| cartridge SRAM | 0x0025 | 1 | story flag | One route's mid-story marker: 0 in chapter 1-3 saves of the third route, 1 afterwards; tested once after that route's chapter-6 match. Always 1 where tested, so likely a leftover. | u8 | likely |
| cartridge SRAM | 0x0026 | 1 | last match result | Result of the last card match: 1 = won, 0 = lost or no match yet. | u8 | confirmed |
| cartridge SRAM | 0x0027 | 89 | unused | Never written; zero. | - | confirmed |
| cartridge SRAM | 0x0080 | 2 | progress backup check | Sum and XOR check bytes of the backup story copy (same rule as 0x20-0x21). | u8,u8 | confirmed |
| cartridge SRAM | 0x0082 | 5 | progress backup | Backup copy of 0x22-0x26, written right after the main copy; read only when the main copy fails its check. | bytes | confirmed |
| cartridge SRAM | 0x0087 | 121 | unused | Never written; zero. | - | confirmed |
| cartridge SRAM | 0x0100 | 1 | collection sum | Check byte 1 of the collection block: 8-bit sum of the 68 bytes at 0x102-0x145. | u8 | confirmed |
| cartridge SRAM | 0x0101 | 1 | collection xor | Check byte 2 of the collection block: XOR of the 68 bytes at 0x102-0x145. | u8 | confirmed |
| cartridge SRAM | 0x0102 | 8 | heroine clear | One flag per heroine route (8 entries, 0/1): route finished. The second entry became 1 at Ayaka's ending. | u8 x8 | likely |
| cartridge SRAM | 0x010a | 27 | yaku record | 27 hand-collection entries (0-3, 0 = not earned), one per special hand; shown with rank on two record screens. Never earned in our play: all 0 in every save. | u8 x27 | guessed |
| cartridge SRAM | 0x0125 | 1 | last heroine | Heroine picked most recently (same numbering as 0x24); kept outside the story so it survives a new game. | u8 | confirmed |
| cartridge SRAM | 0x0126 | 32 | album flags | 32 picture-unlocked flags for the Album (0 = locked, 1 = seen); each set by one story scene and saved at once. | u8 x32 (0/1) | likely |
| cartridge SRAM | 0x0146 | 186 | unused | Never written; zero. | - | confirmed |
| cartridge SRAM | 0x0200 | 2 | collection backup check | Sum and XOR check bytes of the backup collection block. | u8,u8 | confirmed |
| cartridge SRAM | 0x0202 | 68 | collection backup | Backup copy of 0x102-0x145; read only when the main copy fails its check (if both fail the block is treated as empty). | bytes | confirmed |
| cartridge SRAM | 0x0246 | 3772 | unused | Never written; zero. | - | confirmed |
| cartridge SRAM | 0x1102 | 2 | scratch hand check | Not save data: the card hand-checking routine writes its loop counter here on every pass (last value 0x1b); never read back. | u16le | confirmed |
| cartridge SRAM | 0x1104 | 28412 | unused | Never written; zero. | - | confirmed |
| built-in EEPROM | 0x0000 | 2048 | not used | Internal EEPROM holds only console data; the game never changes it. | - | confirmed |

## Saved fields (10)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x2b10 | 1 | story_chapter | ~80 chapter-start scripts set 1..12 then CALL save-all (ROM 0x1c8190); 0 at new game (ROM 0x1c08b5) and by erase menu (ROM 0x1c1bac); diff 01->0a; resume dispatch per-arc switch (e.g. ROM 0x1c1da0) | script assign via f000:1b3e; load copy f000:2896 |
| 0x2b11 | 1 | match_adjust | set 10 beside each route start (8 sites); +1/-1 by post-match routine ROM 0x1c82df (called after every match, 41 sites); ending branches &lt;11/&lt;14/&lt;17 (e.g. ROM 0x1c7b2c); diff stays 0x0a | script assign via f000:1b3e |
| 0x2b12 | 1 | story_heroine | set once: [2412]+1 at heroine confirm (ROM 0x1c08ad); diff 02 (Ayaka), extra save 06 | script assign via f000:1b3e; load copy f000:2896 |
| 0x2b13 | 1 | story_flag | set 0 at arc3 ch1 (ROM 0x1cee4f), 1 after arc3 ch3 save (ROM 0x1d0504); tested once (ROM 0x1d24cb: ==1 jumps to late-ch9 script); 0 in all our saves | script assign via f000:1b3e |
| 0x2b14 | 1 | last_match_result | ROM 0x1c8190 copies [2417] before save; ROM 0x1c81fc copies back after load; diff 00->01 at first won match | script assign via f000:1b3e |
| 0x2b3a-2b41 | 8 | heroine_clear[8] | set to 1 by one ending script each (ROM 0x1e81ff,0x1c7b27,0x1d5bd3,0x1ce83c,0x1dbe99,0x1e0f82,0x1ec194,0x1ef612); toggled (^=1) by records-menu stanzas (ROM 0x1b83fe..0x1b8459); loader rejects >3; diff a test save; values 2-3 never written | script assign via f000:1b3e |
| 0x2b42-2b5c | 27 | yaku_record[27] | reads: record screens ROM 0x1c1491.. (with text ids) and 0x1bb4d4..; cleared ROM 0x1c1c9c; all 0 in 290+ saves; NO direct writer in ROM; candidates: indirect store ROM 0x1bab0c (saves collection right after, decoded flows hit clear flags) or native card code | unknown (see REPORT) |
| 0x2b5d | 1 | last_heroine | ROM 0x1c0516 (=[2b12] on Continue), 0x1c0671/0x1c082e (=[2412]+1 on select), 0 init (ROM 0x1bfd58); each followed by collection save; diff 02, extra save 06 | script assign via f000:1b3e |
| 0x2b5e-2b7d | 32 | album_flags[32] | 32 set-to-1 sites covering 31 flags (flag 15/SRAM 0x135 unsettable, flag 7 shared by 2 arcs), each followed by collection-only save; loader accepts 0/1 only; diff a test save | script assign via f000:1b3e |
| 0x2b3a-2b7d | 68 | sram_0102 | superseded | 3 |

## Game code that changes saved values (22)

| Address | Name | Updates |
|---|---|---|
| f000:2813 | script_op27_block_copy | SRAM story/collection blocks + backups (mode 10),  RAM 0x2b10/0x2b3a (mode 11),  [0x241d] |
| f000:19e2 | script_run | script state (runs opcodes until yield/return) |
| f000:1abc | script_store_var | script vars 0x2400-0x2bff incl. all save fields |
| f000:1b94 | script_read_operand | (si advance; returns value in ax) |
| f000:1cee | script_eval_expr_unsigned | - |
| f000:1db4 | script_eval_expr_signed | - |
| f000:1eb2 | script_op03_jump_if_true | script position (es:si) or skip |
| f000:1e42 | script_op00_call | script call stack (depth [bx+1],  frames) + position |
| f000:1e9e | script_op02_goto | script position |
| f000:1ed6 | script_op04_switch | script position |
| f000:1efd | script_op05_wait | script sleep counter [bx+0x2c] |
| f000:0053 | hw_boot_init | RAM clear (0x0500-,  task area,  0x2400-0x2bff incl. save vars); task 0 = script_run @ ROM 0x1b8000 |
| f000:2ac2 | op32_handler | (various; includes script-var writes) |
| f000:1470 | hand_check_loop | SRAM 0x1102 scratch (loop index 0..0x1b) |
| ROM 0x1c8190 | save_all | SRAM 0x20/0x80 (story) + 0x100/0x200 (collection) |
| ROM 0x1c8203 | save_collection | SRAM 0x100/0x200 |
| ROM 0x1c81c8 | load_story | RAM 0x2b10-0x2b14,  [0x2417]; also CALLs load_collection |
| ROM 0x1c821f | load_collection | RAM 0x2b3a-0x2b7d (+validity scan) |
| ROM 0x1c82df | post_match_adjust | RAM 0x2b11 ([2b11]) |
| ROM 0x1c04fd | continue_load | (all of load_story) + [0x2b5d] |
| ROM 0x1c0307 | story_menu_switch | script position (menu dispatch) |
| ROM 0x1c1b9d | erase_menu_save | SRAM via save_all and/or save_collection |
