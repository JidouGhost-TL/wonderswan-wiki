---
id: wild-card-save-map
title: "Wild Card — Save map"
sidebar_label: "Save map"
slug: /titles/wild-card-save-map
---

# Wild Card: save map

Part of [Wild Card](/titles/wild-card#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/wild-card/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/wild-card/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/wild-card/wild-card.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: last_file (field 2), 1 to 2, only with a later build (not released yet). Give it as `--value` `2`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (52 fields, 26 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x10 | unused head | Not used; stays zero | - | confirmed |
| cartridge SRAM | 0x0010 | 0x10 | signature | Text WILDCARDSD927Ver. Checked at power-on; on mismatch the whole save memory is formatted (files and snapshot marked empty, album cleared) | ascii | confirmed |
| cartridge SRAM | 0x0020 | 0x2 | last file | Number of the file saved last (0 = file 1, 1 = file 2, 2 = file 3); read at power-on to preselect the file | u16le | confirmed |
| cartridge SRAM | 0x0022 | 0xE | unused sig pad | Zero padding written together with the signature | zero | confirmed |
| cartridge SRAM | 0x0030 | 0x10 | build date | Text 00/12/1916:14:36 (program build stamp), written with the signature; not checked | ascii | confirmed |
| cartridge SRAM | 0x0040 | 0x10 | unused hdr | Not used; stays zero | - | confirmed |
| cartridge SRAM | 0x0050 | 0x10 | file1 tag | THISAREAISUSED!! when the file holds a game, THISAREAISEMPTY! when empty. File 2 at 0x0E50 and file 3 at 0x1C50 share the layout (each file 0xE00 bytes) | ascii | confirmed |
| cartridge SRAM | 0x0060 | 0x100 | file1 progress block | Game progress variables (copy of RAM c400-c4ff): the name, level and deck size shown for the file on the file list derive from here, but individual bytes are unidentified; bytes at offsets 0x10-0x3D (stride 5) and 0x61-0x76 fill in as play progresses | raw copy | likely |
| cartridge SRAM | 0x0160 | 0x200 | file1 packed ca00 | Game state block from RAM ca00-cdff, stored two values per byte (each RAM byte keeps only its low 4 bits); only 3 of 512 values nonzero and unchanging in all saves | nibble pack: byte = RAM[2k]&0x0F \| (RAM[2k+1]&0x0F)&lt;&lt;4 | unknown |
| cartridge SRAM | 0x0360 | 0xA00 | file1 packed records | Twenty 0x80-byte records (RAM d300-e6ff, 0x100 values each, stored two values per byte); probably one stats record per character or card, fixed for a playthrough | nibble pack (as above), 20 x 0x80 | guessed |
| cartridge SRAM | 0x0D60 | 0x80 | file1 album flags | 1024 seen-flags for this file (RAM e700-e77f), highest bit first: bit n is byte n/8, mask 0x80>>(n%8). Setting a flag also sets the same bit in the shared album at 0x7F60 | bitflags (MSB first) | confirmed |
| cartridge SRAM | 0x0DE0 | 0x5 | file1 party ids | Five member slots (RAM e780-e784); 0xFF = empty. A fresh file holds one member (02 FF FF FF FF) | u8 x5 | likely |
| cartridge SRAM | 0x0DE5 | 0x5 | file1 second list | Second five-entry list (RAM e785-e789); 0xFF = empty | u8 x5 | guessed |
| cartridge SRAM | 0x0DEA | 0xA | file1 start table | Ten bytes (RAM e78a-e793) loaded from a ROM table when a new game starts; here 05 11 12 16 00 00 00 00 00 00 | raw | likely |
| cartridge SRAM | 0x0DF4 | 0x4 | file1 play time | Play time: frames (0-74), seconds, minutes, hours; stops at 99:59:59. Shown on the file list (00:00:42 here) | u8 x4 (frames, s, min, h) | confirmed |
| cartridge SRAM | 0x0DF8 | 0x2 | file1 var 0674 | Value from RAM 0674 (here 0x0184): set from ROM at new game, changed by a scene-table routine; 0xFFFF makes a scene/sound routine take its alternate path | u16le | guessed |
| cartridge SRAM | 0x0DFA | 0x4 | file1 var 06fc | Four bytes from RAM 06fc-06ff (here 13 00 00 00); the last three are cleared at new game | raw | guessed |
| cartridge SRAM | 0x0DFE | 0x42 | file1 unused | Not written by the save routine; stays zero (still inside the checksummed range) | zero | confirmed |
| cartridge SRAM | 0x0E40 | 0x8 | file1 unused tail | Not written, not checksummed; stays zero | zero | confirmed |
| cartridge SRAM | 0x0E48 | 0x2 | file1 check magic | Text CS marking a valid checksum | u16le 0x5343 | confirmed |
| cartridge SRAM | 0x0E4A | 0x6 | file1 checksum | Sum of the 0x6F8 little-endian 16-bit words at file offset +0x000..+0xDEF (tag included), kept as a 48-bit number: low word, carry word, carry-of-carry word | u16le x3 | confirmed |
| cartridge SRAM | 0x0E50 | 0xE00 | file2 | File 2, same layout as file 1 (base 0x0E50) | as file 1 | confirmed |
| cartridge SRAM | 0x1C50 | 0xE00 | file3 | File 3, same layout as file 1 (base 0x1C50); empty in all saves | as file 1 | confirmed |
| cartridge SRAM | 0x2A50 | 0x10 | suspend tag | Snapshot status: THISAREAISUSED!! = a suspended game exists (title menu shows Continue), THISAREAISEMPTY! = none. Written USED when the in-play menu opens; set back to EMPTY on resume and after Continue loads it; choosing Suspend keeps it | ascii | confirmed |
| cartridge SRAM | 0x2A60 | 0x200 | suspend 0600 | Snapshot of game variables (RAM 0600-07ff), including play time at SRAM 0x2AD0 and the snapshot request byte at 0x2B58 | raw copy | likely |
| cartridge SRAM | 0x2C60 | 0x14 | suspend 0980 | Snapshot of game variables (RAM 0980-0993) | raw copy | likely |
| cartridge SRAM | 0x2C74 | 0x100 | suspend 0800 | Snapshot of the screen object table (RAM 0800-08ff, 16 objects of 16 bytes) | raw copy | likely |
| cartridge SRAM | 0x2D74 | 0x80 | suspend 0a00 | Snapshot of effect/actor slots (RAM 0a00-0a7f, 8 records of 16 bytes) | raw copy | likely |
| cartridge SRAM | 0x2DF4 | 0x400 | suspend c000 | Snapshot of work area (RAM c000-c3ff) | raw copy | unknown |
| cartridge SRAM | 0x31F4 | 0x100 | suspend c400 | Snapshot of the game progress block (RAM c400-c4ff; same data as file offset 0x010) | raw copy | likely |
| cartridge SRAM | 0x32F4 | 0x100 | suspend c500 | Snapshot of battle/script work area (RAM c500-c5ff) | raw copy | unknown |
| cartridge SRAM | 0x33F4 | 0x200 | suspend c600 | Snapshot of work area (RAM c600-c9ff) | nibble pack: byte = RAM[2k]&0x0F \| (RAM[2k+1]&0x0F)&lt;&lt;4 | unknown |
| cartridge SRAM | 0x35F4 | 0x200 | suspend ca00 | Snapshot of game state block (RAM ca00-cdff; same data as file offset 0x110) | nibble pack (as above) | likely |
| cartridge SRAM | 0x37F4 | 0x280 | suspend ce00 | Snapshot of work area (RAM ce00-d2ff) | nibble pack (as above) | unknown |
| cartridge SRAM | 0x3A74 | 0xA00 | suspend d300 | Snapshot of the twenty stats records (RAM d300-e6ff; same data as file offset 0x310) | nibble pack (as above) | likely |
| cartridge SRAM | 0x4474 | 0x80 | suspend e700 | Snapshot of the seen-flags of the current game (RAM e700-e77f; same as file offset 0xD10) | raw copy | likely |
| cartridge SRAM | 0x44F4 | 0xA | suspend e780 | Snapshot of the two five-entry lists (RAM e780-e789; same as file offset 0xD90) | raw copy | likely |
| cartridge SRAM | 0x44FE | 0xA | suspend e78a | Snapshot of the start table (RAM e78a-e793; same as file offset 0xD9A) | raw copy | likely |
| cartridge SRAM | 0x4508 | 0x3400 | suspend 4600 | Snapshot of graphics tiles in video memory (RAM 4600-79ff) as shown at the moment of suspending | raw copy | likely |
| cartridge SRAM | 0x7908 | 0x400 | suspend ea00 | Snapshot of work area (RAM ea00-edff) | raw copy | unknown |
| cartridge SRAM | 0x7D08 | 0x200 | suspend fc00 | Snapshot of the colour palette work copy (RAM fc00-fdff, 12-bit colours) | raw copy | likely |
| cartridge SRAM | 0x2AD0 | 0x4 | suspend play time | Play time inside the snapshot (RAM 0670): frames, seconds, minutes, hours; a later snapshot shows a later time | u8 x4 | confirmed |
| cartridge SRAM | 0x2B58 | 0x2 | suspend request | Snapshot control bytes (RAM 06f8-06f9): 06f8 bit 0 requests a snapshot, bit 7 requests a load; 06f9 reports the result | u8 x2 | likely |
| cartridge SRAM | 0x7F08 | 0x38 | suspend unused | Not written by the snapshot; zero (inside the checksummed range) | zero | confirmed |
| cartridge SRAM | 0x7F40 | 0x8 | suspend unused tail | Not written, not checksummed; zero | zero | confirmed |
| cartridge SRAM | 0x7F48 | 0x2 | suspend check magic | Text CS marking a valid snapshot checksum | u16le 0x5343 | confirmed |
| cartridge SRAM | 0x7F4A | 0x6 | suspend checksum | Sum of the 0x2A78 little-endian 16-bit words at 0x2A50-0x7F3F (tag included) as a 48-bit number: low word, carry word, carry-of-carry word. Continue is offered only when this matches | u16le x3 | confirmed |
| cartridge SRAM | 0x7F50 | 0x10 | album tag | Text INITIALIZEDforGC; if missing, the album below is cleared and the tag rewritten | ascii | confirmed |
| cartridge SRAM | 0x7F60 | 0x80 | album flags | Shared album: 1024 seen-flags kept for all files (highest bit first, same numbering as the per-file flags). Not covered by any checksum | bitflags (MSB first) | confirmed |
| cartridge SRAM | 0x7FE0 | 0x10 | unused chk | Reserved for a memory self-test (text INITforCHK) that is switched off in this release; stays zero | - | confirmed |
| cartridge SRAM | 0x7FF0 | 0x10 | unused end | Not used; stays zero | - | confirmed |
| built-in EEPROM | 0x0000 | 0x800 | internal eeprom | Not used by this game (console data only; unchanged in every save) | - | confirmed |

## Saved fields (6)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10010 | 0x30 | sram_signature | code f000:0d7a writes/checks; boot read f000:0e72 | f000:0d7a |
| SRAM window 0x10020 | 2 | sram_last_file | code f000:0889 writes; diff file-1 save vs file-2 save | f000:0889 |
| SRAM window 0x10050 | 0x2a00 | sram_files | code f000:0889/08fe/0911 write, f000:081c/095a read; recomputed on all saves | f000:0889,f000:08fe,f000:0911,f000:0d7a |
| SRAM window 0x12a50 | 0x5500 | sram_suspend | code f000:09c2/0a37 write, f000:0af5/0b48 read; recomputed on all saves | f000:09c2,f000:0a37,f000:0de4,f000:0d7a |
| SRAM window 0x17f50 | 0x10 | sram_album_tag | code f000:0e04/0e27 | f000:0e27,f000:0d7a |
| SRAM window 0x17f60 | 0x80 | sram_album_flags | code f000:2c41 + opcode 0x53 set; f000:6c95 + opcode 0xac test; diffs while watching opening | f000:2c41,f000:2f09(op0x53),f000:0e27,f000:0d7a |

## Game code that changes saved values (41)

| Address | Name | Updates |
|---|---|---|
| f000:0889 | save_file | sram_files (base 0x50+file*0xE00),  sram_last_file |
| f000:081c | load_file | RAM c400, ca00, d300, e700, e780, e78a, 0670, 06fc (unpacking nibble pairs) |
| f000:08fe | write_used_tag | file tag |
| f000:0911 | file_checksum_write | file +0xDF8..+0xDFF |
| f000:095a | file_checksum_verify | CF (clear = loadable) |
| f000:09c2 | save_suspend | sram_suspend (tag + 17 RAM blocks + checksum) |
| f000:0a37 | suspend_checksum_write | SRAM 7f48-7f4f |
| f000:0af5 | suspend_checksum_verify | CF (clear = Continue allowed) |
| f000:0b48 | load_suspend | RAM (same 17 blocks,  unpacking 4-bit pairs),  display/scene re-init |
| f000:0de4 | clear_suspend_tag | SRAM 2a50 (EMPTY) |
| f000:0d7a | check_or_format_sram | signature,  all tags,  album clear; RAM 06de |
| f000:0e04 | check_album_tag | (album re-init if tag missing) |
| f000:0e27 | init_album | SRAM 7f50-7fdf |
| f000:0e58 | tag_is_used | CF (clear = tag is USED) |
| f000:2c41 | set_seen_flag | RAM e700 bit,  SRAM 7f60 bit |
| f000:2f09 | script_engine | various incl. c400 bytes (op 0x30/0x31),  seen flags (op 0x53),  suspend clear (op 0xa2) |
| f000:1e38 | tick_play_time | RAM 0670-0673 (75 Hz,  stops 99:59:59:74) |
| f000:1487 | new_game_init | RAM 0200-7dff zeroed,  game defaults,  play time zero |
| f000:152a | load_start_table | RAM e78a-e793 |
| f000:1f53 | new_game_vars | 0600-07FF/0A00/EA00 defaults,  0674 from ROM,  lists to 0xFF |
| f000:3df9 | suspend_dispatch | snapshot save or load per RAM 06f8 |
| f000:4436 | boot_save_check | title bitmask byte (bits 0-2 files,  bit 7 suspend) |
| f000:445d | title_slot_bit | one file bit in the title mask |
| f000:01f8 | main_loop_frame | everything (calls 3df9 each frame) |
| f000:0022 | boot_init | RAM init,  vectors,  timer,  SRAM format check |
| f000:227f | script_dispatch | script execution (computed CALL AX into handlers) |
| f000:454d | script_var_ptr | pointer c500 + script byte |
| f000:7e93 | menu_next_file | menu cursor [BX+0xD6] = next file mod 3 |
| f000:7ebb | menu_confirm_save | sram_files via f000:0889 (CX = [BX+0xD6]) |
| f000:828a | load_menu_confirm | RAM via f000:081c (CX = picked file) |
| f000:3c9e | menu_clear_suspend_wrap | SRAM 2a50 via f000:0de4 |
| f000:0cc4 | sram_test_disabled | SRAM 7fe0-7fef (never: ROM f000:ffe0=01) |
| f000:16d2 | scene_store_0674 | RAM 0674 + 0800-object slot |
| f000:056e | scene_gate | sound/scene steps or tile copy |
| f000:155c | build_party_objects | RAM 0800 objects |
| f000:207d | fill_e780 | RAM e780-e784 (0xFF at new game) |
| f000:2070 | clear_e785 | RAM e785-e789 = 0xFF |
| f000:2129 | find_list2 | index or 0xFF |
| f000:210f | find_party | index or 0xFF |
| f000:11d6 | touch_party | (subroutine 12a6 per member) |
| f000:6c95 | test_album_flag | ZF (test shared album bit) |
