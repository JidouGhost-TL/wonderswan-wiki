---
id: shaman-king-asu-e-no-ishi-save-map
title: "Shaman King: Asu e no Ishi — Save map"
sidebar_label: "Save map"
slug: /titles/shaman-king-asu-e-no-ishi-save-map
---

# Shaman King: Asu e no Ishi: save map

Part of [Shaman King: Asu e no Ishi](/titles/shaman-king-asu-e-no-ishi#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/shaman-king-asu-e-no-ishi/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/shaman-king-asu-e-no-ishi/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/shaman-king-asu-e-no-ishi/shaman-king-asu-e-no-ishi.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: carryover_flag (field 7), 0 to 65535, only with a later build (not released yet). Give it as `--value` `65535`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (58 fields, 27 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x10 | unused head | Not used; stays zero | - | confirmed |
| cartridge SRAM | 0x0010 | 0x10 | signature | Text '- Shaman King !-' copied from the start of the game program; checked at power-on, and the whole save area is wiped and re-formatted if it does not match | ascii | confirmed |
| cartridge SRAM | 0x0020 | 0x99c | slots | Two save slots (record 1, record 2) of 0x99C bytes: slot 1 at 0x0020, slot 2 at 0x09BC. Each is 0x998 bytes of data, 2 pad bytes, then its 16-bit check value. Rows below give slot 1 offsets; add 0x099C for slot 2 | struct[2] | confirmed |
| cartridge SRAM | 0x0020 | 0x1 | save no | Save number shown as the small digit at the lower right of the slot in the save/load list; taken from the running save counter each time you save | u8 | confirmed |
| cartridge SRAM | 0x0021 | 0x1 | scene | Story scene number 1-44; selects the slot-list title from the game's scene-title table (entry 1 = chapter 1 'first battle'); set by the story script | u8 | likely |
| cartridge SRAM | 0x0022 | 0x2 | hdr flags | Unknown flags; bits are OR-accumulated during play and the word is read by menu code | u16le | guessed |
| cartridge SRAM | 0x0024 | 0x2 | hdr script | Unknown script-set value (script argument lands in its high byte); menu/display code tests it for zero to pick alternate graphics | u16le | guessed |
| cartridge SRAM | 0x0026 | 0x2 | carryover flag | Set to FFFF when the game is finished; then loading the slot offers a new game keeping every ability except special moves. Reset to 0 when the slot is loaded | u16le | likely |
| cartridge SRAM | 0x0028 | 0x6 | members | Characters who have joined, by character id (1 = Yoh), kept sorted; FF = free entry | u8[6] | likely |
| cartridge SRAM | 0x002e | 0x4 | members pad | Filler after the member list; FF from a new game | u8[4] | confirmed |
| cartridge SRAM | 0x0032 | 0x4 | unknown hdr 12 | Unknown; zero in every save seen; no readers found | - | guessed |
| cartridge SRAM | 0x0036 | 0x2 | event counter | Event counter: raised by 1 by a map tile event, capped at 999; purpose (steps? pickups?) unknown | u16le | likely |
| cartridge SRAM | 0x0038 | 0x2c | collection | A 22-entry collection of obtained ids, 0x00FF = empty; low byte holds id plus an 0x80 flag (compared masked to 7 bits), high byte unknown. Linked to the per-character slot at record +0x34; the KIND collected is unknown (all empty so far) | u16le[22] | likely |
| cartridge SRAM | 0x0064 | 0x170 | party | Four party positions of 0x5C bytes, each a copy of a character record (layout as the roster rows below). A slot counts as used when a position id byte is outside \{0,FF\}. Rebuilt from the roster before every save | struct[4] | confirmed |
| cartridge SRAM | 0x01d4 | 0x284 | roster | Seven character records of 0x5C bytes (characters 1-7, Yoh first). At scene 1 they still equal the built-in starting table | struct[7] | confirmed |
| cartridge SRAM | 0x01d4 | 0x1 | roster[n] number | Character number 1-7 (record n at slot+0x1B4+n*0x5C) | u8 | confirmed |
| cartridge SRAM | 0x01d4 | 0x1 | roster[n] id | Character id used by the member list and slot portraits (Yoh = 1; others 3,5,7,9,0B,0C); FF marks an empty party position | u8 | confirmed |
| cartridge SRAM | 0x01d6 | 0x1 | roster[n] flags | Bit 0x80 = character is in the active party (Yoh set, others clear); other bits unknown | bitflags | confirmed |
| cartridge SRAM | 0x01d7 | 0x1 | roster[n] element | Main element: 0 wood, 1 fire, 2 earth, 3 metal, 4 water (Yoh = 0, shown as wood) | u8 | likely |
| cartridge SRAM | 0x01d8 | 0x2 | roster[n] smp | SMP (power points) shown on map and menu; Yoh = 270 | u16le | confirmed |
| cartridge SRAM | 0x01da | 0x2 | roster[n] unknown 06 | Unknown; 0 for all characters; read together with SMP by map-event code | u16le | guessed |
| cartridge SRAM | 0x01dc | 0x2 | roster[n] waza | Technique stat; Yoh = 70 | u16le | confirmed |
| cartridge SRAM | 0x01de | 0x2 | roster[n] tai | Body stat; Yoh = 60 | u16le | confirmed |
| cartridge SRAM | 0x01e0 | 0x2 | roster[n] kokoro | Mind stat; Yoh = 85 | u16le | confirmed |
| cartridge SRAM | 0x01e2 | 0x2 | roster[n] gp | Guardian-spirit GP (Yoh's spirit); Yoh = 410 | u16le | confirmed |
| cartridge SRAM | 0x01e4 | 0x2 | roster[n] class | Shaman class (Yoh = 9, shown as rank 8; others 8); exact value-to-rank mapping unknown | u16le | likely |
| cartridge SRAM | 0x01e6 | 0xa | roster[n] element levels | Element levels wood/fire/earth/metal/water, signed; Yoh = 1,-3,0,-3,-3 | s16le[5] | confirmed |
| cartridge SRAM | 0x01f0 | 0x18 | roster[n] base copy | Second copy of +0x04..+0x1B (SMP, stats, GP, class, element levels); equal to the first copy in every record seen, probably base values before equipment or effects | struct | likely |
| cartridge SRAM | 0x0208 | 0x1 | roster[n] collect id | Collection id linked to the 22-entry list (FF = none); the game finds a character by it and looks it up in the list | u8 | likely |
| cartridge SRAM | 0x0209 | 0x1 | roster[n] skill count | Number of special-move ids in the list below (5 or 6) | u8 | likely |
| cartridge SRAM | 0x020a | 0x20 | roster[n] skills | Special-move ids (a word each), FFFF = empty; dropped when carrying over into a new game | u16le[16] | likely |
| cartridge SRAM | 0x022a | 0x1 | roster[n] unknown 56 | Unknown; 5 for every character; kept on carry-over | u8 | guessed |
| cartridge SRAM | 0x022b | 0x3 | roster[n] unknown 57 | Unknown; zero | - | guessed |
| cartridge SRAM | 0x022e | 0x2 | roster[n] coord | Map/object coordinate pair consumed by the map setup code; zero in every save | u8[2] | guessed |
| cartridge SRAM | 0x0458 | 0x70 | world state | Script/global state variables other than characters; mostly zero at scene 1 (a few nonzero cells, see sub-rows). Not restored by a carry-over load | bytes | guessed |
| cartridge SRAM | 0x0460 | 0x2 | world e88 script | Script counter cell (raised/lowered/tested against small constants by story-script code) | u16le | likely |
| cartridge SRAM | 0x0471 | 0x2 | world e99 script | Script value cell (set to 0/3/31 by init/script code, read into script arithmetic) | u16le | guessed |
| cartridge SRAM | 0x04b2 | 0x2 | world eda cleared flags | Cleared-game copy of the place flags, stamped at carry-over load and tested by place-flag checks | u16le | likely |
| cartridge SRAM | 0x04c8 | 0x18 | hdr copy | Second copy of slot bytes +0x00..+0x17 (the saved RAM block runs on into the header area); always equal to them | bytes | confirmed |
| cartridge SRAM | 0x04e0 | 0x2 | map | Current map/area number (1 in the saves seen); set by the story script | u16le | confirmed |
| cartridge SRAM | 0x04e2 | 0x1 | leader id | Map leader character id selecting the walking sprite (1 = Yoh) | u8 | likely |
| cartridge SRAM | 0x04e3 | 0x1 | leader hi | High byte of the above; never written, always 0 | u8 | confirmed |
| cartridge SRAM | 0x04e4 | 0x2 | pos x | Player position on the map, horizontal (range 0x18-0xE8) | u16le | confirmed |
| cartridge SRAM | 0x04e6 | 0x2 | pos y | Player position on the map, vertical (range 0x18-0x5C) | u16le | confirmed |
| cartridge SRAM | 0x04e8 | 0x2 | unknown 4c8 | Unknown; zeroed at new game; no other writers found | - | guessed |
| cartridge SRAM | 0x04ea | 0x1 | obj id | Current object/leader id stamped from the character record at map setup; read by map-event code | u8 | likely |
| cartridge SRAM | 0x04eb | 0x1 | obj slot | Map object-table slot index (selects an 8-byte entry); 0 in saves | u8 | likely |
| cartridge SRAM | 0x04ec | 0x2 | place flags | Bit flags (one per place/event), set by the story script; copied to the cleared-game cell on carry-over | bitflags16 | likely |
| cartridge SRAM | 0x04ee | 0x2 | map event flags | Map event flags: bit 7 = fresh-map marker (set at new game, cleared on first event check); bits 0-4 OR-set by map events (all five set unlocks a bonus path) | bitflags16 | likely |
| cartridge SRAM | 0x04f0 | 0x4c8 | flags area | Story/event flags area; all zero at scene 1. Carried over into a new game | bytes | guessed |
| cartridge SRAM | 0x09b8 | 0x2 | slot pad | Not written by the save routine; stays FF | - | confirmed |
| cartridge SRAM | 0x09ba | 0x2 | slot check | Check value of the slot: for the 0x4CD little-endian words w[i] of the slot data, sum of (w[i] + i) mod 0x10000. A slot whose check fails is erased at power-on | u16le | confirmed |
| cartridge SRAM | 0x1358 | 0x2 | total check | Check value over both slots including their check values (0x0020-0x1357, 0x99C words), same algorithm; mismatch at power-on is detected | u16le | confirmed |
| cartridge SRAM | 0x135a | 0xc8 | counters | 200 one-byte script-event counters kept outside the save slots (saved immediately, shared by both slots, not covered by any check value): a script call adds 1, another branches on zero/nonzero. All zero in the saves seen; per-counter meanings unknown | u8[200] | likely |
| cartridge SRAM | 0x1422 | 0x2 | save counter | Running count of saves made on this cartridge (both slots); its low byte becomes the slot's save number | u16le | confirmed |
| cartridge SRAM | 0x1424 | 0x8d0 | unused ff | Filled with FF when the cartridge memory is formatted; no other use found | - | likely |
| cartridge SRAM | 0x1cf4 | 0x630c | unused tail | Not used; stays zero | - | confirmed |
| built-in EEPROM | 0x0000 | 0x800 | not used | The console's internal EEPROM is not used by this game's saves | - | confirmed |

## Saved fields (26)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0ef0 | 1 | save_number | code 4000:01da (from save_counter low byte); diff 1/2/3/4 | 4000:01da;4000:02cd(load) |
| 0x0ef1 | 1 | scene_no | code 4000:8390 (script setter from DL); screenshot scene-1 title; ROM table | 4000:8390;4000:02cd(load) |
| 0x0ef2 | 2 | hdr_flags | code 4000:8734 (OR in), reads 4000:860e/86b8/c593,5000:b0b7; 0 in saves | 4000:8734 |
| 0x0ef4 | 2 | hdr_script | code 4000:83b4 (setter), tests 4000:90fc/9331/9380/950a; 0 in saves | 4000:83b4 |
| 0x0ef6 | 2 | carryover_flag | code 5000:a914, 4000:b4be, 4000:b650; text 4000:be7e; 0 in saves | 5000:a914(FFFF);4000:b4be(0);4000:b650(0);4000:060c(SRAM direct) |
| 0x0ef8 | 6 | member_list | code 4000:7856/788c, 4000:7dc0/7ccc, 4000:8852 | 4000:788c;4000:7ce0;4000:7ce2;4000:8852-8858 |
| 0x0efe | 4 | member_list_pad | code 4000:885e/8862 | 4000:885e;4000:8862 |
| 0x0f02 | 4 | - | diff | 4000:02cd(load) |
| 0x0f06 | 2 | event_counter | code 4000:8828 (new game 0), 4000:4a39-4a45 (++ clamp 999); 0 in saves | 4000:8828;4000:4a39 |
| 0x0f08 | 44 | collection | code 4000:8832 (new game), 7b04/7ca6/cc6c/7db1 (ops); linked from record+0x34 | 4000:8832;4000:7b3b/7b46(remove);4000:02cd(load) |
| 0x0f34 | 368 | party_positions | code 4000:ca9a/cac3 (from roster via 77b5), 4000:771f/8b84 (id=FF) | 4000:cac3;4000:771f;4000:8b84;4000:02cd(load) |
| 0x10a4 | 644 | roster | code 4000:880b (new game from ROM b000:6dde); status screen values | 4000:8815(ROM table);4000:02cd(load);4000:0306(carry-over) |
| 0x0e80 | 112 | world_state | code 4000:0255/02cf; carry-over skips it | 4000:02cf(load);script/code per cell |
| 0x053a | 2 | map_number | code 5000:992d (script), 4000:3fbf (start 1), 4000:443e (map table index) | 5000:992d;4000:3fbf |
| 0x053c | 1 | leader_id | code 4000:4284 (roster scan), 4000:42eb/43d8 (to sprite call), 4000:3fc4 (start 1) | 4000:3fc4 |
| 0x053e | 2 | map_x | diff moves; code 4000:4373/4391 (d-pad), 5000:9943 (script) | 4000:3fc9;4000:4373;4000:4391;5000:9943 |
| 0x0540 | 2 | map_y | diff moves; code 4000:43ae/43cb, 5000:9946 | 4000:3fcf;4000:43ae;4000:43cb;5000:9946 |
| 0x0542 | 2 | - | code 4000:3fda/3fdf (new game 0); no other writers | 4000:3fda;4000:3fdf |
| 0x0544 | 1 | obj_id | code 4000:4682 (stamp from record); 0 in saves | 4000:4682 |
| 0x0545 | 1 | obj_slot | code 4000:4654 (0 at map setup); index arith 466d/48a9/4f29 | 4000:4654 |
| 0x0546 | 2 | place_flags | code 4000:50ac, 4000:5040, 4000:3fe4, 4000:046a; 0 in saves | 4000:50ac;4000:3fe4 |
| 0x0548 | 2 | map_event_flags | code 4000:3fea (0x80), 4621/478f/4797 (bit7), 4b07/4b1d (bits 0-4) | 4000:3fea;4000:4797(clear b7);4000:4b07 |
| 0x054a | 1224 | flags_area | code 4000:026d/02e7/045e; diffs all zero | 4000:02e7(load);4000:045e(carry-over) |
| 0x0a20 | 200 | counters | code 4000:8396/83a2 (+1), 5000:bc04 (branch reader), 4000:0482/04a4, 4000:8823 (new game zero) | 4000:83a2;4000:8823;4000:04bc(load) |
| 10a4+0x34 | 1 | record_collect_id | code 4000:7c60/7c6c (find owner), 4000:d180 (lookup); FF in saves | (carry-over keeps; adder TBD) |
| 10a4+0x5a | 2 | - | code 4000:4685/468e; diffs | - |

## Game code that changes saved values (57)

| Address | Name | Updates |
|---|---|---|
| 4000:0010 | check_signature | CF (0 match) |
| 4000:003e | format_or_erase_slot | SRAM 0x20-0x1cf3 (FF),  0x135a-0x1421 (0),  signature,  save_counter=0; AL=1/2 erases one slot (FF,  slot+6=0) |
| 4000:00b8 | erase_slot1 | SRAM slot 1 (FF,  +6=0) |
| 4000:00c8 | erase_slot2 | SRAM slot 2 (FF,  +6=0) |
| 4000:00d8 | fill_ff | CX words of 0xFFFF at ES:DI; returns AX=0 |
| 4000:00e2 | verify_checks | CF (0 all match) |
| 4000:012e | store_checks | SRAM 0x9ba,  0x1356,  0x1358 |
| 4000:017e | sum_slot1 | AX=sum,  DI=0x9ba,  CF=match |
| 4000:018a | sum_slot2 | AX=sum,  DI=0x1356,  CF=match |
| 4000:0196 | sum_total | AX=sum,  DI=0x1358,  CF=match |
| 4000:01a2 | check_sum | AX=sum,  DI=past-range,  CF=match |
| 4000:01c2 | save_game | save_number(RAM 0ef0),  save_counter(SRAM 1422) |
| 4000:01ea | copy_ram_to_slot | SRAM slot (0x998 bytes) |
| 4000:0286 | load_slot | RAM 0ef0,  0e80,  053a,  0542,  054a; returns save counter |
| 4000:0306 | load_slot_carryover | RAM header,  3 party ids,  7 records minus GP/class/skills,  0542,  054a,  0eda&lt;-0546 |
| 4000:0482 | save_counters | SRAM 0x135a-0x1421 |
| 4000:04a4 | load_counters | RAM 0a20-0ae7 |
| 4000:04c6 | slot_summary | caller buffer ES:DI (3 ids,  0,  save#+scene) |
| 4000:0512 | slot_used | CF (0 used) |
| 4000:05d0 | get_carryover_flag | AX=slot+6,  CF (0 nonzero) |
| 4000:060c | set_carryover_flag | SRAM slot+6,  checks |
| 4000:06a0 | reset_clear_ram | RAM 0100-2dff = 0 |
| 5000:0018 | clear_ram_from_052c | RAM 052c-2dff = 0 |
| 4000:7712 | clear_party_and_members | party ids=FF,  roster 0x80 bits off |
| 4000:77b5 | char_record_addr | AX=record addr |
| 4000:7856 | add_member | member_list (0ef8-0efd) |
| 4000:7c60 | find_owner_by_collect | AX=char id or 0 |
| 4000:7ca6 | collection_find | AX 0/-1 |
| 4000:7b04 | collection_remove | collection (compacted) |
| 4000:7ccc | sort_bytes | member_list |
| 4000:7db1 | collection_sort | collection |
| 4000:87f0 | new_game_init | roster(ROM b000:6dde),  counters=0,  0f06=0,  collect=00FF,  members=FF |
| 4000:838e | set_scene | scene_no (0ef1) |
| 4000:8396 | bump_counter | counters[DL] |
| 4000:83b4 | set_ef4 | hdr_script (0ef4) |
| 4000:8b76 | rebuild_party_for_save | party ids then full rebuild |
| 4000:ca9a | build_party | party_positions (0f34+) |
| 4000:3fb0 | new_game_map_init | map=1,  leader=1,  pos=(0x80, 0x48),  0542/3=0,  place=0,  evflags=0x80,  0e97/0e99=0 |
| 5000:9923 | script_set_map | map_number (053a) |
| 5000:9933 | script_warp | map_x,  map_y (053e/0540) |
| 5000:a90b | game_clear_mark | carryover_flag=FFFF (RAM and current SRAM slot) |
| 5000:0bce | power_on_sram_check | RAM c04a/c065 (save-exists flags); erases bad slots |
| 5000:0d77 | title_branch_by_saves | title flow |
| 5000:0db4 | carryover_boot_check | RAM c065 bit 1 |
| 5000:b654 | power_on_counters | RAM 0a20 (+ other init) |
| 5000:bc04 | counter_branch | script path |
| 4000:b824 | save_menu_record | slot via save_game; menu state |
| 4000:ba1c | slot_list_portraits | slot list display |
| 4000:430e | map_movement | map_x/map_y (053e/0540),  facing (0534) |
| 4000:50ac | set_place_flag | place_flags \|= mask |
| 4000:5040 | test_place_flag | place_flags; map marker tables |
| 4000:4a39 | (event) bump_event_counter | event_counter (0f06),  max 999 |
| 4000:4b07 | (event) set_map_event_bit | map_event_flags \|= 1&lt;&lt;(n-1) |
| 4000:466d | map_setup_objects | obj_id (0544),  0xe10 table,  df0/df1 |
| 4000:443e | map_table_index | SI=map data ptr |
| 4000:cc6c | collection_count | AH=count |
| 4000:d180 | member_collect_display | menu display |
