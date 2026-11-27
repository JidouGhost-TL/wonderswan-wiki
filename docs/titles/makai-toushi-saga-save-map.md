---
id: makai-toushi-saga-save-map
title: "Makai Toushi SaGa — Save map"
sidebar_label: "Save map"
slug: /titles/makai-toushi-saga-save-map
---

# Makai Toushi SaGa: save map

Part of [Makai Toushi SaGa](/titles/makai-toushi-saga#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/makai-toushi-saga/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/makai-toushi-saga/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/makai-toushi-saga/makai-toushi-saga.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: max_floor (field 25), 1 to 15, only with a later build (not released yet). Give it as `--value` `15`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (46 fields, 23 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x3100 | work area | Not save data: scratch map and screen data rewritten during play, never read before written | u8 bytes | confirmed |
| cartridge SRAM | 0x3100 | 0x200 | unused gap | Not used; stays zero | u8 bytes | confirmed |
| cartridge SRAM | 0x3300 | 0x1 | last file | Number of the file saved or loaded last (0-2 = file 1-3); file menus open with the cursor on it; reset to 0 when no file is valid | u8 | confirmed |
| cartridge SRAM | 0x3301 | 0xcb1 | files | Three save files of 0x43B bytes, file n (1-3) at 0x3301 + (n-1)*0x43B: a 0x439-byte copy of game RAM 0xD000-0xD438 plus a 16-bit checksum; rows below use file 1 positions | struct[3] | confirmed |
| cartridge SRAM | 0x3301 | 0x1 | m1 status | Member 1 status: 0xFF = empty place; bit 0 = fallen (revivable); bit 1 = second inactive state; bits 2-3 = alternate portrait (ailment); 0 = normal | u8 bitflags | likely |
| cartridge SRAM | 0x3302 | 0x4 | m1 name | Member 1 name, 4 characters shown on the file list and status screen; verified codes 0x00 = hiragana A, 0xD9 = blank | game text codes | confirmed |
| cartridge SRAM | 0x3306 | 0x1 | m1 type | Member 1 race/monster type number (0xB1 = starting human male); picks stats row, type name and portrait | u8 | likely |
| cartridge SRAM | 0x3307 | 0x2 | m1 hp | Member 1 current HP | u16le | confirmed |
| cartridge SRAM | 0x3309 | 0x2 | m1 max hp | Member 1 maximum HP | u16le | confirmed |
| cartridge SRAM | 0x330b | 0x1 | m1 hearts | Member 1 hearts: low 4 bits = remaining lives; high 4 bits = race flags from the type table (0x80 default, 0x40 or 0x20); revive keeps flags, decrements count | u8 (0xF0 flags + count) | confirmed |
| cartridge SRAM | 0x330c | 0x4 | m1 abilities | Member 1 four ability values from the type table, displayed in this order on the status screen | u8 x4 | likely |
| cartridge SRAM | 0x3310 | 0x10 | m1 items | Member 1 eight item places of (item number, uses left); 0xFE uses = unlimited; FF FF = empty | 8 x (u8 id, u8 uses) | confirmed |
| cartridge SRAM | 0x3320 | 0x1f | m2 | Party member 2, same 0x1F-byte layout as member 1; first byte 0xFF when empty | struct | confirmed |
| cartridge SRAM | 0x333f | 0x1f | m3 | Party member 3, same 0x1F-byte layout as member 1; first byte 0xFF when empty | struct | confirmed |
| cartridge SRAM | 0x335e | 0x1f | m4 | Party member 4, same 0x1F-byte layout as member 1; first byte 0xFF when empty | struct | confirmed |
| cartridge SRAM | 0x337d | 0x10 | bag | Shared bag: eight item places of (item number, uses); FF FF = empty | 8 x (u8 id, u8 uses) | likely |
| cartridge SRAM | 0x338d | 0x12 | key items | Nine key ("important things") items of (item number, uses); second byte 0xFF = empty | 9 x (u8 id, u8 uses) | likely |
| cartridge SRAM | 0x339f | 0x4 | unknown 9e | Unknown; zero in every save and never read or written by any code; most likely unused padding | u8 x4 | guessed |
| cartridge SRAM | 0x33a3 | 0x4 | money | Money, capped at 999999 | u32le | confirmed |
| cartridge SRAM | 0x33a7 | 0x8 | progress nibbles | Sixteen 4-bit progress counters, counter i in byte i/2 (even i = high half) | 16 x u4 | likely |
| cartridge SRAM | 0x33af | 0x1 | event bits ae | One-time event bits; set when the event runs so it never repeats | bitflags | confirmed |
| cartridge SRAM | 0x33b0 | 0xc | vehicles | Three parked-transport records of (map, x, y, reserved 0); dismounting stores the current position here | map,x,y,0 x3 | likely |
| cartridge SRAM | 0x33bc | 0x1b | event flags | Story event flags, one bit each: flag k = byte k/8, bit k mod 8 (216 flags) | bitflags | likely |
| cartridge SRAM | 0x33d7 | 0x1 | riding | Which parked record is ridden: 0 = on foot, 1-3 | u8 | likely |
| cartridge SRAM | 0x33d8 | 0x3 | return point | Pre-warp position (map, x, y): saved before every warp, restored when leaving through an exit | map,x,y | likely |
| cartridge SRAM | 0x33db | 0x1 | max floor | Highest tower floor reached ("Nth floor reached" line) | u8 | confirmed |
| cartridge SRAM | 0x33dc | 0x1 | current floor | Tower floor the party stands on ("now on floor N" line) | u8 | confirmed |
| cartridge SRAM | 0x33dd | 0x3 | position | Current position (map, x, y) | map,x,y | likely |
| cartridge SRAM | 0x33e0 | 0x4 | play time | Play time in screen frames (75 per second), shown as hours:minutes (frames/4500, clamped to 99:59) | u32le | confirmed |
| cartridge SRAM | 0x33e4 | 0x1 | leader | Party member (0-3) shown on the file list: portrait, name, HP, hearts | u8 | confirmed |
| cartridge SRAM | 0x33e5 | 0x1 | carry over | 0xFF when saved for a carry-over run; loading it starts a new game that keeps the clear mark, settings, monster book and trailing unknown bytes | u8 (0 / 0xFF) | likely |
| cartridge SRAM | 0x33e6 | 0x1 | clear mark | Nonzero draws an extra mark by the file and survives carry-over loading | u8 | likely |
| cartridge SRAM | 0x33e7 | 0x1 | msg speed | Message speed: each text character waits value+1 ticks; settings show value+1 | u8 | confirmed |
| cartridge SRAM | 0x33e8 | 0x1 | option switches | On/off settings, one bit each (bits 0-3 on the settings screen, bit 4 used by field/battle code); default 0x1F | bitflags | likely |
| cartridge SRAM | 0x33e9 | 0x4 | y buttons | Y1-Y4 button assignments (defaults 3,1,8,2) | u8 x4 | likely |
| cartridge SRAM | 0x33ed | 0x13 | monster book | Monster book: one bit per type 0-149, set when a member becomes that type | 150 bits | likely |
| cartridge SRAM | 0x3400 | 0x6 | unknown ff | Unknown; zero in every save, no code references, but kept with the settings and book across carry-over loading | u8 x6 | guessed |
| cartridge SRAM | 0x3406 | 0xcc | m1 history | Party place 1 type-change record: entry count (max 999), next ring position (99 down to 0, wraps), 100 type numbers, 100 bytes stored with them | u16le, u16le, u8 x100, u8 x100 | likely |
| cartridge SRAM | 0x34d2 | 0xcc | m2 history | Party place 2 type-change record, same layout as place 1 | struct | likely |
| cartridge SRAM | 0x359e | 0xcc | m3 history | Party place 3 type-change record, same layout as place 1 | struct | likely |
| cartridge SRAM | 0x366a | 0xcc | m4 history | Party place 4 type-change record, same layout as place 1 | struct | likely |
| cartridge SRAM | 0x3736 | 0x2 | magic | Marker bytes 1B E4; a file without them counts as empty or broken | bytes | confirmed |
| cartridge SRAM | 0x3738 | 0x2 | pad 437 | First byte: zeroed padding, never used. Second byte: never initialized or written; raw RAM saved as-is (0 in every save seen) | u8 x2 | guessed |
| cartridge SRAM | 0x373a | 0x2 | checksum | Checksum: 16-bit sum of the 0x439 body bytes; erased files store sum+1 so the check fails | u16le | confirmed |
| cartridge SRAM | 0x3fb2 | 0xcb1 | backup files | Second copy of each file at file + 0xCB1, written together with the first; the loader falls back to it only when the first fails | struct[3] | confirmed |
| cartridge SRAM | 0x4c63 | 0x339d | unused tail | Not used; stays zero | u8 bytes | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x13300 | 0x1 | sram_last_file | code 4000:6A0C/6B04/6B18; natural saves show 0,1,2 | 4000:6A0C,4000:6B18,4000:6ACE |
| SRAM window 0x13301 | 0xcb1 | sram_files | code 4000:6A0C/69A4; checksums recomputed on all valid copies | 4000:6A48,4000:6A62 |
| SRAM window 0x13fb2 | 0xcb1 | sram_files_copy2 | code 4000:6A0C/69A4; identical to primaries in all saves | 4000:6A48,4000:6A96 |

## Game code that changes saved values (57)

| Address | Name | Updates |
|---|---|---|
| 4000:6A0C | save_file | sram_last_file, sram_files, sram_files_copy2, save_marker |
| 4000:6A48 | copy_and_sum | sram_files |
| 4000:69A4 | read_file | load_buffer |
| 4000:69E1 | copy_check_file | load_buffer |
| 4000:6A62 | erase_file_copy1 | sram_files |
| 4000:6A96 | erase_file_copy2 | sram_files_copy2 |
| 4000:6ACE | any_file_valid | sram_last_file |
| 4000:6B04 | get_last_file | - |
| 4000:6B18 | set_last_file | sram_last_file |
| 4000:6102 | save_menu_confirm | carry_over, via save_file all save fields |
| 4000:5FFD | file_menu | move |
| 4000:7854 | load_file | party_members..save_marker (RAM 0xD000) |
| 4000:66C6 | draw_file_entry | - |
| 4000:6913 | draw_portrait | - |
| 4000:106D | new_game_init | all saved RAM |
| 4000:114E | frame_interrupt | play_frames |
| 4000:11F8 | member_join | party_members |
| 4000:B21A | member_create | party_members |
| 4000:14C1 | status_screen | - |
| 4000:12F6 | type_name | - |
| 4000:5EB7 | add_type_history | monster_book, member_history |
| 4000:5E8D | reset_history | member_history |
| 4000:5F89 | swap_history | member_history |
| 4000:5EF9 | book_set | monster_book |
| 4000:5F29 | book_test | - |
| 4000:7722 | default_settings | settings |
| 4000:737C | draw_settings | - |
| 4000:75ED | draw_y_buttons | - |
| 4000:0956 | print_text | - |
| 4000:1F5A | show_time | - |
| 4000:80CB | time_convert | - |
| 4000:2BFC | draw_bag | - |
| 4000:2C8A | draw_key_items | - |
| 5000:8092 | give_key_item | key_items |
| 5000:7D76 | find_item | - |
| 4000:84FD | nibble_get | - |
| 5000:7E03 | nibble_get_far | - |
| 5000:4971 | nibble_set | progress_nibbles |
| 5000:7E1E | nibble_set_far | progress_nibbles |
| 5000:7DD1 | event_test | - |
| 5000:7DEA | event_set | event_flags |
| 5000:B900 | one_shot_event | event_bits_ae, progress_nibbles |
| C000:3A90 | script_event_op | event_bits_ae |
| 5000:84E2 | mount_dismount | place_records, riding |
| 5000:848A | leave_spot | place_records, riding |
| 5000:82FF | warp_door | position, return_point |
| 5000:8391 | warp_map_exit | position, return_point |
| 5000:BB52 | warp_tower | position, place_records |
| 5000:1334 | enter_map | floors, current_floor |
| 6000:38F5 | add_money | money |
| 4000:9690 | revive_member | money, party_members |
| 4000:9C62 | set_max_money | money |
| 4000:4CB1 | reorder_sync | leader |
| 4000:4CF9 | party_reorder | party_members, member_history |
| 4000:7B09 | load_menu_aux | - |
| 4000:8295 | item_desc_target | - |
| 4000:83CA | item_use_gate | - |
