---
id: tenori-on-save-map
title: "Tenori-on — Save map"
sidebar_label: "Save map"
slug: /titles/tenori-on-save-map
---

# Tenori-on: save map

Part of [Tenori-on](/titles/tenori-on#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/tenori-on/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/tenori-on/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (262,144 bytes)](/saves/tenori-on/tenori-on.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (17 fields, 10 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x00000 | 0x3520 | pattern file | The save file: 50 pattern slots (FILE NO. 01-50), 0x110 bytes each; slot n (n=0..49, shown as FILE NO. n+1) starts at 0x0000 + n*0x110. Stored as a named file ("tenoridata") by the cartridge's built-in file system; the rows below give the slot layout, identical for every slot | struct[50] | confirmed |
| cartridge SRAM | 0x0000+n*0x110 | 0x100 | note grid | The 16x16 note grid of one saved pattern. Byte (column*16 + row): column = time step 0-15 left to right, row 0-15 top to bottom (top = highest note). 01 = no note, 02 = note on; at most 3 notes per column | u8[16][16], 01/02 | confirmed |
| cartridge SRAM | 0x0100+n*0x110 | 1 | octave | Octave shift of the saved pattern, stored as shift+2: 00=-2 octaves, 01=-1, 02=normal, 03=+1, 04=+2 | u8 (value-2 = signed octave) | confirmed |
| cartridge SRAM | 0x0101+n*0x110 | 0xF | slot padding | Unused tail of each slot; always zero. Zeroed when the file is created, never given a value afterwards | zero | confirmed |
| cartridge SRAM | 0x03520 | 0x1CAE0 | unused low | Not used: rest of the first two 64 KB SRAM banks stays zero | - | confirmed |
| cartridge SRAM | 0x20000 | 0x10000 | program memory | Working memory of the running program (third SRAM bank). Not part of the save: rebuilt at every power-on. Holds the in-memory copy of the save file at 0x260A0 and the one-slot write buffer at 0x25F90 | - | confirmed |
| cartridge SRAM | 0x306F2 | 0x10 | dir name | File-system directory entry of the save file: file name "tenoridata" | ascii, zero padded | confirmed |
| cartridge SRAM | 0x30702 | 0x18 | dir info | Directory entry: file description "テノリオンデータ" (Tenori-on data) | sjis, zero padded | confirmed |
| cartridge SRAM | 0x3071A | 4 | dir location | Directory entry: where the file's data starts (0 = start of SRAM) | u32le | likely |
| cartridge SRAM | 0x3071E | 4 | dir length | Directory entry: file length 0x3520 = 13600 bytes (50 slots x 0x110) | u32le | confirmed |
| cartridge SRAM | 0x30722 | 2 | dir blocks | Directory entry: file size in 128-byte blocks (0x6B = 107) | u16le | likely |
| cartridge SRAM | 0x30724 | 2 | dir mode | Directory entry: access mode 0x0006 (read + write) | u16le bitflags | guessed |
| cartridge SRAM | 0x30726 | 4 | dir time | Directory entry: file time stamp (set when the file is first created; not changed by later saves) | u32le packed date/time | likely |
| cartridge SRAM | 0x3072A | 8 | dir misc | Directory entry: two more fields, 00000000 and FFFFFFFF | u32le x2 | guessed |
| cartridge SRAM | 0x30000 | 0x10000 | system area | Rest of the fourth SRAM bank: data of the cartridge's built-in operating system (file directory, system state). Created at first power-on; not game save data except the directory entry above | - | likely |
| cartridge SRAM | 0x3FFEC | 4 | system signature | System marker "SD" 00 81 near the end of SRAM, read first at power-on; probably tells the system the SRAM is already formatted | bytes | guessed |
| built-in EEPROM | 0x00 | 0x80 | - | Not used by the game's save: unchanged by saving | - | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| sram:00000-0351f | 0x3520 | sram_tenoridata | code 8000:4697 (write slot), 8000:4505 (undo write), 8000:4139 (create + 50 empty slots, boot load); save diffs into slots 2, 3, 4; boot read of all 13600 bytes | 8000:4697,8000:4505,8000:4139 |
| sram:306f2-30731 | 0x40 | sram_dir_tenoridata | byte dump every image; boot reads 8000:0f9d/0fa0/2a08 | 8000:701c (create, via system call) |

## Game code that changes saved values (16)

| Address | Name | Updates |
|---|---|---|
| 8000:4697 | save_slot_to_disk | sram_tenoridata (slot cae4),  slot_write_buf,  slot_write_buf_octave |
| 8000:4612 | save_slot_to_memory | file_image[slot] |
| 8000:4505 | undo_save_to_disk | file_image[slot],  sram_tenoridata (slot),  slot_write_buf |
| 8000:4139 | open_or_create_save_file | file_image,  sram_tenoridata,  sram_dir_tenoridata |
| 8000:4496 | backup_slot | undo_grid,  undo_octave (stored byte,  +2 form) |
| 8000:43be | backup_layer | undo_grid,  undo_octave (raw signed value) |
| 8000:4429 | undo_load | layer_grids_live[cur_layer],  layer_octave |
| 8000:4820 | load_slot_into_layer | layer_grids_live[cur_layer],  layer_grid_nowplaying,  column_counts,  layer_octave (= byte-2) |
| 8000:4773 | load_slot_preview | layer_grid_preview,  column_counts |
| 8000:62a4 | input_handler | layer grids (A toggles note),  cursor_col/row,  cur_layer,  prev_layer,  file_no,  menu_item,  menu_open,  undo_kind,  clear_done,  menu_task |
| 8000:6120 | b_combo_handler | layer_octave (B+UP/DOWN,  clamp -2..+2),  tempo 1000:5e86 (B+LEFT/RIGHT 6..0x1c,  not saved),  layer copy via 8000:4316 (B+Y1..Y4) |
| 8000:6a55 | main_loop_play | menu_task dispatch (runs save_slot_to_disk); play_pos/tick; sounds+paints notes |
| 8000:4316 | copy_layer | layer_grids_live[cur_layer],  column_counts,  layer_octave |
| 8000:6fcd | mul | returns a*b |
| 8000:5f1a | clear_layer (inferred) | layer_grids_live[cur_layer] (emptied) |
| 8000:7559/725c/701c/7211/7310/75d4/6fdd | sys_stat/open/create/seek/read/write/close | - |
