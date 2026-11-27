---
id: front-mission-save-map
title: "Front Mission — Save map"
sidebar_label: "Save map"
slug: /titles/front-mission-save-map
---

# Front Mission: save map

Part of [Front Mission](/titles/front-mission#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/front-mission/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/front-mission/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/front-mission/front-mission.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: suspend: turn number (field 3), 4 to 0, only with a later build (not released yet). Give it as `--value` `0`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (40 fields, 24 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 16674 | work memory | Battle, map and menu scratch: mech work table, name buffer, inventory counts, map buffers. Not save data: wiped when play returns to the title, and the save routines copy out only the parts they keep | - | confirmed |
| cartridge SRAM | 4122 | 968 | occupancy scratch | Tile occupancy map used only during battle: tile row*width+col holds unit index\|0x80. Zero at the title; never saved | u8 per tile | confirmed |
| cartridge SRAM | 4cea | 3008 | suspend: battle units | 32 battle units of 94 bytes (player + enemy mechs on the map), copied whole and restored on CONTINUE. Not checksummed | 32 x 94-byte records | confirmed |
| cartridge SRAM | 4cea+n*5e+00 | 1 | suspend: unit present | 0x00 = active unit (plotted on the map), 0xff = empty/inactive slot | u8 | confirmed |
| cartridge SRAM | 4cea+n*5e+01 | 2 | suspend: unit map column/row | Map coordinates of the unit | u8 x2 | confirmed |
| cartridge SRAM | 4cea+n*5e+03 | 1 | suspend: unit move byte A | Changes when the unit moves (facing or sub-position) | u8 | guessed |
| cartridge SRAM | 4cea+n*5e+05 | 1 | suspend: unit move byte B | Changes when the unit moves | u8 | guessed |
| cartridge SRAM | 4cea+n*5e+20 | 1 | suspend: unit link byte | Recomputed from mech data every time a suspend is resumed (halved when the status word is -1); empty slots flip ff to 00 through one resume cycle | u8 | confirmed |
| cartridge SRAM | 4cea+n*5e+23 | 1 | suspend: unit action flag | Player unit flag 1->0 after its side acted | u8 | guessed |
| cartridge SRAM | 4cea+n*5e+34 | 2 | suspend: unit status word | -1 for empty/inactive units | s16le | likely |
| cartridge SRAM | 4cea+n*5e+rest | 78 | suspend: unit remaining bytes | Per-unit battle state not yet identified | raw | unknown |
| cartridge SRAM | 58aa | 2 | suspend: turn number | Current battle turn | u16le | confirmed |
| cartridge SRAM | 58ac | 4 | suspend: battle view state | Four battle state bytes; the last two are set to 5 and 6 at battle start | u8 x4 | guessed |
| cartridge SRAM | 58b0 | 2 | suspend: map dimensions | Map width and height in tiles (30x24 in the first battle); the resume code also seeds the initial view origin from them (2*W-26, 2*H-17) | u8 x2 | confirmed |
| cartridge SRAM | 58b2 | 64 | suspend: extra table copy | Copy of the 64-byte block at 7e4e; all zero in every save | raw | confirmed |
| cartridge SRAM | record+000 | 2 | record checksum | 16-bit sum of the 0x39f little-endian words that follow (record bytes +2..+0x73f). A bad sum marks the slot empty at power-on | u16le sum16 | confirmed |
| cartridge SRAM | record+002 | 4 | money | Credits, capped at 0xffffff | u32le | confirmed |
| cartridge SRAM | record+006 | 16 | hero name | Hero name as entered (Roid in the saves), shown in the LOAD GAME list | ASCII, NUL padded | confirmed |
| cartridge SRAM | record+016 | 12 | progress flags | Six story/progress flag words; a new game sets the first to 0x20; low bits clear at mission end and on load | u16le x6 bitflags | likely |
| cartridge SRAM | record+022 | 30 | turns per mission | Turns each finished mission took (0xff if 256+) | u8 x30 | likely |
| cartridge SRAM | record+040 | 1 | mission number | Current mission from 0; plus 1 it forms the high byte of the slot-used word | u8 | confirmed |
| cartridge SRAM | record+041 | 1 | mission part | Sub-stage within the mission; selects the area value | u8 | likely |
| cartridge SRAM | record+042 | 17 | mission setup block | 17 bytes from RAM 0x1602, written by mission setup code, unchanged across battle turns; purpose unknown | raw | unknown |
| cartridge SRAM | record+053 | 456 | mech records | 19 mech records of 24 bytes: id word, slot number 1-19, a word, 11 body bytes, 8 equipment bytes (packed from the 26-byte work table; work bytes +0x0d..+0x0e are dropped) | packed records | confirmed |
| cartridge SRAM | record+21b | 171 | mech names | Mech names in 9-byte slots ended with @ (Shrike, Raioh, ...). Only 18 default names exist; the 10-letter Supply Car overflows slot 17 into slot 18 | ASCII @-terminated | confirmed |
| cartridge SRAM | record+2c6 | 306 | pilot records | 18 pilot records of 17 bytes (pilots 1-18): present-flag word, second id word, 5 attribute bytes, four experience words. Only the flag's nonzero-ness and the bytes from +0x11 on survive loading; the rest is refilled from ROM | u16,u16,u8 x5,u16 x4 | confirmed |
| cartridge SRAM | record+3f8 | 486 | parts inventory | One count byte per stored part, in item order skipping ROM-excluded parts (486 of 862 items). All zero in the saves | u8 per stored item | confirmed |
| cartridge SRAM | record+5de | 1 | area value | Area value for the current mission part; also the low byte of the slot-used word | u8 | likely |
| cartridge SRAM | record+5df | 84 | three-word table | 14 rows of three 16-bit words (RAM 0x1941/0x195f/0x197d arrays). Row 0 is written into pilot 1 on load; purpose unknown | u16le x3 x14 | unknown |
| cartridge SRAM | record+633 | 269 | record padding | Zero fill to the 0x740-byte record end | - | confirmed |
| cartridge SRAM | 7d32 | 8 | format signature | 22 22 55 55 88 88 aa aa. Missing on first save clears 0x58f2-0x7d31 and resets the slot table | u16le x4 | confirmed |
| cartridge SRAM | 7d3a | 10 | slot-used words | One word per record (slots 1-4, then suspend): 0 = empty, else (mission+1)*256 + area. The suspend word clears on resume, so a suspend works once | u16le x5 | confirmed |
| cartridge SRAM | 7d44 | 4 | slot level | Level shown per LOAD GAME slot (copy of 7d48 at save time) | u8 x4 | likely |
| cartridge SRAM | 7d48 | 1 | last computed level | Level of the last saved pilot slot (a save-loop quirk: recomputed per pilot, last one wins; 1 with a small party) | u8 | confirmed |
| cartridge SRAM | 7d49 | 259 | unused gap | Zero | - | likely |
| cartridge SRAM | 7e4c | 1 | title menu mode | 0 = no save, 1 = slots exist, 2 = suspend exists | u8 | confirmed |
| cartridge SRAM | 7e4d | 1 | last slot | Last used LOAD GAME slot 0-3 (menu cursor) | u8 | confirmed |
| cartridge SRAM | 7e4e | 64 | extra table | Copied into every suspend; no other writer exists in the code; always zero. Effectively unused; purpose unknown | raw | unknown |
| cartridge SRAM | 7e8e | 370 | unused tail | Zero | - | likely |
| console EEPROM | 0000 | 2048 | not used | The game never touches the console EEPROM | - | confirmed |

## Saved fields (10)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| sram:75f2-7d31 | 1856 | sram_suspend_record | code f000:acfe/f000:b03d; checksum proof over 28 images | f000:acfe |
| sram:rec+000 | 2 | sram_record_sum | code f000:ad61 write, f000:acc9/f000:b069 check; recomputed | f000:acfe |
| sram:4cea-58a9 | 3008 | sram_suspend_units | code f000:b2f5/f000:b37e; move diffs; occupancy cross-check 8/8 | f000:b2f5 |
| sram:58aa-58b1 | 8 | sram_suspend_head | code f000:b2f5/f000:b37e; turn 4->5 diff | f000:b2f5 |
| sram:58b2-58f1 | 64 | sram_suspend_extra | code f000:b2f5/f000:b37e; always zero | f000:b2f5 |
| sram:7d32-7d39 | 8 | sram_signature | code f000:ad94; first-save diff | f000:ad94 |
| sram:7d3a-7d43 | 10 | sram_slot_used | code f000:acfe,f000:ab30,f000:b415; resume diffs | f000:acfe,f000:ad94,f000:ab30,f000:b415 |
| sram:7d44-7d48 | 5 | sram_slot_level | code f000:af14,f000:acfe,f000:53b7 | f000:af14,f000:acfe |
| sram:7e4c | 1 | sram_menu_mode | code f000:ab30; mode diffs | f000:ab30,f000:acfe,f000:ad94 |
| sram:7e4d | 1 | sram_last_slot | code f000:acfe,f000:ab30 | f000:acfe,f000:ab30,f000:ad94 |

## Game code that changes saved values (46)

| Address | Name | Updates |
|---|---|---|
| f000:acfe | save_record | sram record slot AL (0-3,  4=suspend),  used word,  menu mode/last slot,  level copy |
| f000:ad94 | format_save_area | signature,  58f2-7d31 clear,  slot table + menu reset |
| f000:afb3 | ser_money_name | record +02..+15 |
| f000:ae28 | ser_progress | record +16..+52 |
| f000:ae73 | ser_mechs | record +53..+2c5 |
| f000:af14 | ser_pilots | record +2c6..+3f7,  sram 7d48 |
| f000:af86 | ser_inventory | record +3f8..,  486 bytes |
| f000:afe6 | ser_area_table | record tail area + 14x3 words |
| f000:b2f5 | save_suspend | record 4 + units/state/dims/extra |
| f000:b37e | load_suspend | RAM units/state/dims/view,  SRAM 7e4e; then b03d(4) |
| f000:b03d | load_record | RAM via b24b, b0c2, b10d, b1ae, b215, b27e |
| f000:ab30 | check_slots_at_boot | used words (bad->0),  menu mode,  last slot clamp |
| f000:acc9 | verify_record_sum | DX result (0 ok) |
| f000:ac4e | build_load_list | RAM 0a00 list (used,  level,  name per slot 0-3) |
| f000:b415 | after_load_fixup | clears 7d42 if suspend; 15ca; 15d8 bit1 |
| f000:b453 | restore_pilot_defaults | pilot +00..+10 from ROM e000:0020 |
| f000:b02b | inventory_saved_p | DX filter result |
| f000:0388 | item_entry_lookup | ES:BP item entry |
| f000:9bf1 | mission_end_bookkeeping | 15e4[mission]=turn,  15d8&=~3,  15c7++ |
| f000:4b03 | money_add | money 1929 cap 0xffffff |
| f000:4b2f | money_sub | money 1929 floor 0 |
| f000:53b7 | pilot_level | AL level |
| f000:2510 | exp_level_lookup | AL level |
| f000:5513 | set_area_value | 15d5 |
| f000:5cb5 | new_game_progress_init | 15c7/15c8=0,  15e4=0,  15d8=0x20 |
| f000:5387 | pilot_record_lookup | AX record addr or 0 |
| f000:4bcb | unit_post_restore | unit+0x20 from mech+5 (halve if +0x34==-1); mech sync |
| f000:4bfd | unit_plot_map | SRAM 4122 occupancy tile=unit\|0x80 |
| f000:4c3f | unit_spawn | new unit record (present 0,  coords,  zero state) |
| f000:4800 | unit_sync_mech | mech work record from unit battle bytes |
| f000:00f5 | far_save_record | -> acfe |
| f000:00f9 | far_load_record | -> b03d |
| f000:00fd | far_save_suspend | -> b2f5 |
| f000:0101 | far_load_continue | -> b37e |
| f000:b0c2 | load_progress | RAM 15d8/15e4/15c7/15c8/1602 |
| f000:b10d | load_mechs | SRAM 2fd0/31d8 |
| f000:b1ae | load_pilots | RAM 1696 pilots 1..18 + b453 refill |
| f000:b215 | load_inventory | SRAM 3283 (cleared first) |
| f000:b24b | load_money_name | RAM 1929/192d |
| f000:b27e | load_area_table | RAM 15d5/1941/195f/197d + b2c9 |
| f000:b2c9 | apply_first_row_table | pilot1 +2/+4 from 195f[0]/197d[0] |
| 8000:54c8 | map_setup_dims | 1613/1614 from ROM per-map table + view seed |
| f000:4044 | script_set_dims | 1613/1614 from mission script + view seed |
| f000:2f04 | map_area | AX = width*height |
| e000:27b6 | default_mech_names | SRAM 31d8: 18 default names from ROM |
| e000:2812 | setup_1602_block | RAM 1602 block (mission-indexed dispatch) |
