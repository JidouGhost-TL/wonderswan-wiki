---
id: arc-the-lad-kishin-fukkatsu-save-map
title: "Arc the Lad: Kishin Fukkatsu — Save map"
sidebar_label: "Save map"
slug: /titles/arc-the-lad-kishin-fukkatsu-save-map
---

# Arc the Lad: Kishin Fukkatsu: save map

Part of [Arc the Lad: Kishin Fukkatsu](/titles/arc-the-lad-kishin-fukkatsu#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/arc-the-lad-kishin-fukkatsu/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/arc-the-lad-kishin-fukkatsu/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/arc-the-lad-kishin-fukkatsu/arc-the-lad-kishin-fukkatsu.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: current music (field 5), byte[0]=0x0c to byte[0]=0x0d, only with a later build (not released yet). Give it as `--value` `[13,0]`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (66 fields, 25 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 16 | unused | Never written; zero in every save | - | likely |
| cartridge SRAM | 0010 | 16 | signature | Fixed text ' sweet-and-sour ' marking the memory as formatted. Checked at every power-on: missing means the whole 32 KB is cleared and the signature rewritten | ascii | confirmed |
| cartridge SRAM | 0020 | 8 | file 1 marker | Text 'CHONGARA' written when file 1 is saved; the file counts as present only if this marker and the checksum both match | ascii | confirmed |
| cartridge SRAM | 0028 | 2 | location | Map the party is on: high byte = area, low byte = room (0x0702 in the real save, the bedroom). The area picks the place name in the file list and field menu | le u16 | confirmed |
| cartridge SRAM | 002a | 2 | unknown (word after location) | Always 0; no code is known to read it | le u16 | unknown |
| cartridge SRAM | 002c | 2 | current music | Number of the music track now playing (0x0c in the real save); stored right before the music driver is restarted | le u16 | likely |
| cartridge SRAM | 002e | 96 | story flags (probably) | Nearly all zero; one byte (0x35 = f0) set in real saves. Probably story/event progress flags | bytes | guessed |
| cartridge SRAM | 008e | 9 | three 3-byte entries | Table of three 3-byte entries; the game searches the first byte of each for an id (0 = free). All zero in real saves | 3 x 3 bytes | likely |
| cartridge SRAM | 0097 | 4 | unknown | Zero in real saves | bytes | unknown |
| cartridge SRAM | 009b | 3 | unknown (ff ff ff) | 0xFFFF + 0xFF written at new game; no reader found | bytes | unknown |
| cartridge SRAM | 009e | 7 | unknown | Zero in real saves | bytes | unknown |
| cartridge SRAM | 00a5 | 1 | extra-block flag | When set, the 56-byte block at 055e-0595 is copied along with the file-list entry | u8 | likely |
| cartridge SRAM | 00a6 | 2 | timer step | Step subtracted from on-screen actor timers every tick (0x0100 default) | le u16 | likely |
| cartridge SRAM | 00a8 | 2 | window colour | Colour of message/menu windows as 12-bit colour (0x666 grey default); written into the palette whenever windows are drawn | le u16 0x0RGB | confirmed |
| cartridge SRAM | 00aa | 1 | flags | Bit flags; bit 2 switches menu behaviour (save menu and item list test it). 0 in real saves | bitflags | likely |
| cartridge SRAM | 00ab | 1 | display select (probably) | 7 at new game, 1 in the real save; read when drawing the party panels |  u8 | guessed |
| cartridge SRAM | 00ac | 6 | party | The three party slots, each a character record number 0-7 (0xFFFF = empty). Real save: one member. The list shows these characters' level/HP/MP | 3 x le u16 | confirmed |
| cartridge SRAM | 00b2 | 256 | item counts | Owned count (0-99) of each item id; adding caps at 99, removing at 0 also unlists the id. Real save: item 215 x2 (item 248 holds 215, above the cap, so high ids may be flags instead) | 256 x u8 | confirmed |
| cartridge SRAM | 01b2 | 238 | unknown | Zero in real saves; no code references found | bytes | unknown |
| cartridge SRAM | 02a0 | 2 | money high | High part of the money 0-9999; value = high*1000 + low, max 9,999,999 (0 in the real save) | le u16 | confirmed |
| cartridge SRAM | 02a2 | 2 | money low | Low part of the money 0-999 | le u16 | confirmed |
| cartridge SRAM | 02a4 | 1 | play time: hours | Hours of play time (list shows HH:MM) | u8 | confirmed |
| cartridge SRAM | 02a5 | 1 | play time: minutes | Minutes 0-59 | u8 | confirmed |
| cartridge SRAM | 02a6 | 1 | play time: seconds | Seconds 0-59 | u8 | confirmed |
| cartridge SRAM | 02a7 | 1 | play time: 1/76 s | Frame ticks within the second, 0-75 | u8 | confirmed |
| cartridge SRAM | 02a8 | 1 | party tile X | Party column on the map in 24-pixel tiles | u8 | confirmed |
| cartridge SRAM | 02a9 | 1 | party tile Y | Party row on the map in 24-pixel tiles | u8 | confirmed |
| cartridge SRAM | 02aa | 1 | unknown | Zero; no code references found | u8 | unknown |
| cartridge SRAM | 02ab | 1 | map-entry variant | Entry-spot variant 0-5 copied in when a map is entered; picks the spot on maps with several entries (written as a word, high byte overlaps record 0 byte +0) | u8 | likely |
| cartridge SRAM | 02ac | 688 | character records | Eight 86-byte records (0x56 each), character n at 02ac + n*0x56. Record 0 is the hero; the rest hold earlier companions. Rows below give offsets inside one record | 8 x 86 bytes | confirmed |
| cartridge SRAM | 02ac+n*56+00 | 1 | character: pad | 0 in all records (in record 0 also the high byte of the word at 02ab) | u8 | unknown |
| cartridge SRAM | 02ac+n*56+01 | 1 | character: level | Level shown in the file list and status | le u8 | confirmed |
| cartridge SRAM | 02ac+n*56+02 | 2 | character: unknown | 0 in all records | le u16 | unknown |
| cartridge SRAM | 02ac+n*56+04 | 2 | character: experience | Experience points; the status screen bars it against the next-level table | le u16 | confirmed |
| cartridge SRAM | 02ac+n*56+06 | 2 | character: max HP | Maximum HP (bar maximum; current HP below never exceeds it) | le u16 | confirmed |
| cartridge SRAM | 02ac+n*56+08 | 2 | character: max MP | Maximum MP (bar maximum) | le u16 | confirmed |
| cartridge SRAM | 02ac+n*56+0a | 2 | character: stat A | Base battle stat; displayed as base + bonus, clamped 0-999 | le u16 | likely |
| cartridge SRAM | 02ac+n*56+0c | 2 | character: stat B | Base battle stat; displayed as base + bonus, clamped 0-999 | le u16 | likely |
| cartridge SRAM | 02ac+n*56+0e | 1 | character: stat C | Base battle stat; displayed as base + bonus, clamped 0-99 | u8 | likely |
| cartridge SRAM | 02ac+n*56+0f | 2 | character: stat D | Base battle stat (high byte +10 is 0); displayed as base + bonus, clamped 0-999 | le u16 | likely |
| cartridge SRAM | 02ac+n*56+11 | 5 | character: unknown | Per-character bytes, no reader found | bytes | unknown |
| cartridge SRAM | 02ac+n*56+16 | 1 | character: unknown | 0x05 in every record | u8 | unknown |
| cartridge SRAM | 02ac+n*56+17 | 2 | character: HP | Current HP shown in the file list and status (34 for the hero) | le u16 | confirmed |
| cartridge SRAM | 02ac+n*56+19 | 2 | character: MP | Current MP shown in the file list and status (25 for the hero) | le u16 | confirmed |
| cartridge SRAM | 02ac+n*56+1b | 3 | character: equipment (probably) | Three icon ids drawn on the status page, probably equipped items | 3 x u8 | likely |
| cartridge SRAM | 02ac+n*56+1e | 2 | character: bonus A | Signed bonus added to stat A for display (can be negative) | le s16 | likely |
| cartridge SRAM | 02ac+n*56+20 | 2 | character: bonus B | Signed bonus added to stat B for display | le s16 | likely |
| cartridge SRAM | 02ac+n*56+22 | 1 | character: bonus C | Signed bonus added to stat C for display (one record holds -20) | s8 | likely |
| cartridge SRAM | 02ac+n*56+23 | 2 | character: bonus D | Signed bonus added to stat D for display | le s16 | likely |
| cartridge SRAM | 02ac+n*56+25 | 7 | character: unknown | Zero | bytes | unknown |
| cartridge SRAM | 02ac+n*56+2c | 1 | character: number | Equals the record number 0-7 | u8 | likely |
| cartridge SRAM | 02ac+n*56+2d | 13 | character: unknown | Zero | bytes | unknown |
| cartridge SRAM | 02ac+n*56+3a | 1 | character: number (copy) | Equals the record number | u8 | likely |
| cartridge SRAM | 02ac+n*56+3b | 6 | character: unknown | Zero | bytes | unknown |
| cartridge SRAM | 02ac+n*56+41 | 6 | character: unknown (ff x6) | 0xFF in every record | bytes | guessed |
| cartridge SRAM | 02ac+n*56+47 | 15 | character: unknown | Zero | bytes | unknown |
| cartridge SRAM | 055c | 2 | unknown | Zero | bytes | unknown |
| cartridge SRAM | 055e | 56 | extra block | 56-byte block copied with the file-list entry when the flag at 00a5 is set; zero in real saves | bytes | likely |
| cartridge SRAM | 0596 | 2 | file 1 checksum | 16-bit plain sum of bytes 0020-0595 (marker + data); recomputed 0x5b88 on the real save | le u16 | confirmed |
| cartridge SRAM | 0598 | 1400 | file 2 | Same layout as file 1 shifted by 0x578; marker 'DIECBECK' | as file 1 | confirmed |
| cartridge SRAM | 0b10 | 1400 | file 3 | Same layout as file 1 shifted by 0xaf0; marker 'TEO(^o^)' | as file 1 | confirmed |
| cartridge SRAM | 1088 | 1677 | suspend record | Marker '.SHANTE.' + 0x683 data bytes (the file data plus 0x115 more, RAM 0d6e-0e82) + 16-bit byte-sum at 1713. The title offers Continue when it verifies and no file does. No writer found in disassembled code | marker + data + sum16 | likely |
| cartridge SRAM | 1715 | 26827 | unused | Never written | - | likely |
| cartridge SRAM | 7fe0 | 16 | signature copy | Second copy of ' sweet-and-sour '. First copy good but this one bad stops the game at power-on | ascii | confirmed |
| cartridge SRAM | 7ff0 | 16 | unused | Never written | - | likely |
| built-in EEPROM | 0000 | 2048 | unused | Not used for saves: identical to blank in every save | - | likely |

## Saved fields (6)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10010-1001f | 16 | sram_signature | code f000:30d4; boot reads f000:30f7 | f000:313b |
| SRAM window 0x17fe0-17fef | 16 | sram_signature_copy | code f000:30d4; boot reads f000:3113 | f000:3150 |
| SRAM window 0x10020-10027 | 8 | sram_file1_marker | code f000:31a0; boot reads f000:31da | f000:322e |
| SRAM window 0x10028-10595 | 1390 | sram_file1_data | code f000:3283/f000:32b1 | f000:32b1 |
| SRAM window 0x10596-10597 | 2 | sram_file1_sum | code f000:32fa; recomputed on 3 real saves | f000:3255 |
| SRAM window 0x11088-11714 | 1677 | sram_suspend_slot | code f000:31a0 slot 3; title d000:6824 | (none found) |

## Game code that changes saved values (38)

| Address | Name | Updates |
|---|---|---|
| f000:30d4 | check_or_format_sram | sram_signature, sram_signature_copy, whole SRAM cleared |
| f000:31a0 | slot_op(BX slot 0-3, CX op: 0 verify,1 write marker,2 write sum,3 load to RAM 0800,4 save RAM 0800) | slot marker,  slot data,  slot sum,  RAM 0800.. |
| f000:32fa | byte_sum16(SI,CX)->BX | RAM BX |
| f000:316c | save_file(BL) | slot via ops 1, 4, 2 |
| f000:3185 | verify_and_load_slot(BL) | RAM 0800-0d6d (or 0e82) if verify passes |
| d000:6558 | title_boot | boot checks,  Load/Continue preselect |
| b000:498a | save_load_menu | slots via save_file/verify_and_load; 087d, 0d36, 11a0..11a6, 124a |
| b000:3773 | draw_file_list | 11a2 results, 11ee members, 3800 entries,  c000 backup |
| b000:4276 | draw_file_preview | preview panel; c000 backup |
| b000:433b | draw_party_panels | party member panels |
| d000:47e5 | set_location | RAM 0800 |
| d000:1134 | map_enter_entry | RAM 0a83 |
| b000:e12a | play_time_tick | RAM 0a7c-0a7f, 1249 |
| e000:2fbe | update_party_tile | RAM 0a80, 0a81, 0f45, 0f46 |
| f000:0c20 | new_game_init | 0800, 0802, 087e, 0880, 0882, 0883, 0884-0889, 0873, 0875, 0f81 + engine vecs |
| b000:41fa | new_game_from_menu | RAM 0800-0eff cleared + same defaults |
| 8000:bed2 | place_name_no | AX = place-name number |
| b000:0397 | item_get | AX = count:8\|id |
| b000:03a3 | item_add | RAM 088a+AL (cap 99),  category list |
| b000:040b | item_remove | RAM 088a+AL (floor 0),  category list |
| b000:059b | count_items_d7 | AX = sum over item ids d7-dc |
| b000:05c4 | count_items_e7 | AX = sum over item ids e7-ee |
| b000:e192 | money_add | RAM 0a78/0a7a (cap 9, 999, 999); 1 ok / 0 fail |
| b000:e208 | money_spend | RAM 0a78/0a7a; 1 ok / 0 if insufficient |
| b000:e26a | format_number | RAM 0f92 glyph buffer |
| f000:8c61 | music_start | RAM 0804,  music driver |
| 8000:b56e | draw_bar | VRAM bar tiles |
| 9000:baa1 | exp_table | AX = level-table pointer |
| b000:9d38 | status_screen | status screen |
| b000:9fe1 | stats_page | character stats page (bars + base+bonus stats) |
| b000:2722 | shop | buy/sell UI |
| b000:aceb | field_menu | field menu (time/items/party) |
| 8000:3748 | event_script | event/map script dispatcher |
| f000:755d | palette_set_WINDOW | window palette |
| f000:3496 | table_search_A | AX search result |
| f000:34b7 | table_search_B | AX search result |
| 5000:2247 | battle_write_76 | RAM 0e76 (suspend-only) |
| 5000:24ad | battle_write_77 | RAM 0e77 (suspend-only); reads party |
