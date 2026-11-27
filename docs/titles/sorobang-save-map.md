---
id: sorobang-save-map
title: "Sorobang — Save map"
sidebar_label: "Save map"
slug: /titles/sorobang-save-map
---

# Sorobang: save map

Part of [Sorobang](/titles/sorobang#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sorobang/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sorobang/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sorobang/sorobang.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (15 fields, 15 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| sram | 0x0000 | 16 | unused0 | Unused, always zero | - | confirmed |
| sram | 0x0010 | 6 | magic | Save signature "SHIINA" | ASCII | confirmed |
| sram | 0x0016 | 280 | rank tables | 4 top-5 ranking tables x 5 entries x 14 bytes: table 0 time attack, tables 1-3 endless easy/normal/hard | entry struct: u8 new-flag, u8 level (0-based), u32 score LE, 3x u16 initials, u16 reserved | confirmed |
| sram | 0x012E | 1 | controls | Control type: 0 = A type, 1 = B type | u8 enum 0-1 (max from ROM row table 4000:3B9C) | confirmed |
| sram | 0x012F | 1 | block type | Block set: 0-13 shown as A-N | u8 enum 0-13 (max 0x0D from ROM row table) | confirmed |
| sram | 0x0130 | 1 | difficulty | Game level: 0 easy, 1 normal, 2 hard; endless colour count is difficulty+2; selects endless ranking table | u8 enum 0-2 (max from ROM row table) | confirmed |
| sram | 0x0131 | 1 | sound select | Endless background music: 0-14, default 8 | u8 enum 0-14 (max 0x0E from ROM row table) | confirmed |
| sram | 0x0132 | 1 | sound test | Sound test: 0-30 | u8 enum 0-30 (max 0x1E from ROM row table) | confirmed |
| sram | 0x0133 | 2 | bgm off | Offset of the selected BGM routine | u16 LE far-pointer offset into segment 0x6000 | confirmed |
| sram | 0x0135 | 2 | bgm seg | Segment of the selected BGM routine | u16 LE, always 0x6000 | confirmed |
| sram | 0x0137 | 2 | checksum | Checksum over 0x0010-0x0136 | u16 LE plain byte sum | confirmed |
| sram | 0x0139 | 16 | unused1 | Unused, always zero | - | confirmed |
| sram | 0x0149 | 1 | last mode | Last mode-select cursor: 0 time attack, 1 endless, 2 ranking, 3 versus, 4 option; restored when re-entering mode select, cleared at boot, not checksummed | u8 enum 0-4 | confirmed |
| sram | 0x014A | 32490 | unused2 | Unused, always zero | - | confirmed |
| ieep | 0x0000 | 2048 | n/a | Console internal EEPROM holds no game data for this title | - | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (24)

| Address | Name | Updates |
|---|---|---|
| 4000:3903 | Save_BootInit | SRAM all: clear 0x149; on checksum/CX!=0 or magic mismatch wipe 32 KiB,  write magic/defaults/records,  recompute checksum via 39EE |
| 4000:39EE | Save_ChecksumWrite | SRAM 0x137-0x138 = sum(SRAM 0x10-0x136) |
| 4000:3A15 | Save_ChecksumVerify | returns CX = 0 match / 1 mismatch; on mismatch calls banked func 0x68 (6000:6B34) |
| 4000:3C22 | Option_EditRow | SRAM 0x12E-0x132 directly (wrap by per-row max); SRAM 0x133/0x135 BGM ptr from ROM table; BGM preview play |
| 4000:3B41 | Option_RowNav | option cursor row 0-5 (wrap),  row label fetch |
| 4000:3CFA | Option_DrawBlockPreview | redraws block-type preview chips from difficulty+block type |
| 4000:121A | Option_MainLoop | drives 3B41 + 39EE every frame; EXIT (row 5 + confirm) leaves to mode select |
| 4000:3A41 | Sound_ApplySettings | applies SRAM 0x131/0x132 to sound engine via 4000:37D9 |
| 4000:0E7C | ModeSelect_Main | SRAM 0x149 = cursor on confirm; RAM_202 cursor; dispatches mode setup |
| 4000:0A6F | Title_MenuHandler | SRAM 0x130 = RAM_216 + 39EE when menu bits set; forces save reset if RAM_260 == 0xAA0 |
| 4000:92F8 | Rank_TryInsert | RAM_1090 = rank or 0; on qualify calls 4000:9345 + 39EE |
| 4000:9345 | Rank_InsertEntry | SRAM record at table bottom (flag=1,  score,  level,  0xF9 initials+reserved),  bubbles up to rank |
| 4000:95C3 | Rank_WriteInitial | SRAM name code (rank,  initial#) = CX |
| 4000:94D2 | NameEntry_Input | RAM_084D/084E grid chars,  RAM_1091 index |
| 4000:93D9 | Rank_ClearNewFlag | clears new-flag bit0 of the marked entry |
| 4000:95F4 | Name_DrawCurrent | draws the 3 name codes of the new entry |
| 4000:12CC | BGM_StartSelected | calls the SRAM BGM pointer (SRAM 0x133:0x135) after ~30 frames |
| 4000:1316 | Endless_Setup | RAM_16 = SRAM_130,  RAM_17 = SRAM_12F,  starts block setup |
| 4000:17AB | Endless_PostGameSetup | RAM_1E = SRAM_130 + 1 (or from RAM_1F); ranking display setup |
| 4000:14FD | Endless_GameOverRank | rank check with AL = difficulty+1 (tables 1-3) |
| 4000:1D72 | TimeAttack_GameOverRank | rank check with AL = 0 (table 0) |
| 4000:2C7D | Endless_ClearRank | rank check with AL = difficulty+1 (RAM_38 clear path) |
| 4000:182D | NameEntry_Loop | drives 4000:94D2 + 39EE every frame; index 3 finishes |
| 6000:6B34 | Thunk_IndexedFunc0x68 | banked-dispatcher call with AX = 0x68 (exact effect unresolved; runs on checksum mismatch before defaults rewrite) |
