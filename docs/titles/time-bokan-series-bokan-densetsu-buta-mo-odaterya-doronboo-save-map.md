---
id: time-bokan-series-bokan-densetsu-buta-mo-odaterya-doronboo-save-map
title: "Time Bokan Series: Bokan Densetsu: Buta mo Odaterya Doronboo — Save map"
sidebar_label: "Save map"
slug: /titles/time-bokan-series-bokan-densetsu-buta-mo-odaterya-doronboo-save-map
---

# Time Bokan Series: Bokan Densetsu: Buta mo Odaterya Doronboo: save map

Part of [Time Bokan Series: Bokan Densetsu: Buta mo Odaterya Doronboo](/titles/time-bokan-series-bokan-densetsu-buta-mo-odaterya-doronboo#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/time-bokan-series-bokan-densetsu-buta-mo-odaterya-doronboo/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/time-bokan-series-bokan-densetsu-buta-mo-odaterya-doronboo/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/time-bokan-series-bokan-densetsu-buta-mo-odaterya-doronboo/time-bokan-series-bokan-densetsu-buta-mo-odaterya-doronboo.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: current episode (field 1), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (51 fields, 28 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 29696 | work memory | Game working memory (maps, battle, screen). Rebuilt at power-on; not save | - | confirmed |
| cartridge SRAM | 7400 | 1 | current episode | Episode 0..12 (title Continue shows +1 as 1话..13话) | u8 | confirmed |
| cartridge SRAM | 7401 | 1 | state flags | Bit1 set blocks Continue; bit0 tested at title | bitflags | likely |
| cartridge SRAM | 7402 | 2 | map number | Map/area of start point (0x10); Continue needs >0x0c; >=0xfb special | u16le | confirmed |
| cartridge SRAM | 7404 | 2 | player X | Leader X px at start point (160) | u16le | confirmed |
| cartridge SRAM | 7406 | 2 | player Y | Leader Y px at start point (64) | u16le | confirmed |
| cartridge SRAM | 7408 | 1 | movement flags | Bit0 Y-8, bit1 Y+8, bit2 X-8, bit3 X+8 step offset; bit4 aligned | bitflags | likely |
| cartridge SRAM | 7409 | 2 | unknown | Always 0 | - | unknown |
| cartridge SRAM | 740b | 1 | leader facing | Direction leader faces (1 after warp) | u8 | confirmed |
| cartridge SRAM | 740c | 1 | unknown | Always 0 | - | unknown |
| cartridge SRAM | 740d | 1 | unknown | Always 3 | - | unknown |
| cartridge SRAM | 740e | 10 | unknown | Ten spaces (0x20); maybe a name buffer | - | unknown |
| cartridge SRAM | 7418 | 10 | unknown | Ten bytes of 01 | - | unknown |
| cartridge SRAM | 7422 | 4 | party facing | Facing of each of 4 walking party members | u8 x4 | confirmed |
| cartridge SRAM | 7426 | 16 | party positions | X,Y of each of 4 party members (u16 pairs) | u16le x8 | confirmed |
| cartridge SRAM | 7436 | 1 | unknown | 0 | - | unknown |
| cartridge SRAM | 7437 | 2 | camera X | Screen scroll X applied on load | u16le | likely |
| cartridge SRAM | 7439 | 2 | camera Y | Screen scroll Y applied on load | u16le | likely |
| cartridge SRAM | 743b | 1 | warp pending flag | Bit0 set when just placed by warp; cleared in player save | bitflags | likely |
| cartridge SRAM | 743c | 5 | unknown | 0 in all saves | - | unknown |
| cartridge SRAM | 7441 | 1 | episodes cleared | Count 0..13; picks table entry | u8 | confirmed |
| cartridge SRAM | 7442 | 1 | unknown | 01 in all saves | - | unknown |
| cartridge SRAM | 7443 | 8 | section signature | Fixed text 99/12/21 from ROM 2000:de28 | ascii | confirmed |
| cartridge SRAM | 744b | 2 | header checksum | sum16 of 7400-744a | u16le | confirmed |
| cartridge SRAM | 744d | 4 | mecha tune levels | Per-stat tune levels [0..2] + [3] total tune count (cap 99); HP=35+5*[3]+parts, stats=3+bonus+parts | u8 x4 | confirmed |
| cartridge SRAM | 7451 | 2 | points | Tune-up points (80); +=(bonus[3]-1)*20+40 per tune-up, spent by scripts | u16le | likely |
| cartridge SRAM | 7453 | 2 | money | Money (1000, cap 0xffff); shop buy subtracts, sell/reward adds | u16le | confirmed |
| cartridge SRAM | 7455 | 1 | item count | Items carried 0..32 | u8 | confirmed |
| cartridge SRAM | 7456 | 32 | item list | Item IDs 1-based, 0=empty (11 types, prices ROM 0xde12); id&lt;6 vs >5 categories | u8 x32 | likely |
| cartridge SRAM | 7476 | 1 | win counter A | Outcome counter, cap 99 | u8 | confirmed |
| cartridge SRAM | 7477 | 1 | win counter B | Outcome counter, cap 99 | u8 | confirmed |
| cartridge SRAM | 7478 | 1 | unknown | Always 0 | - | unknown |
| cartridge SRAM | 7479 | 1 | unknown | Always 1 | - | unknown |
| cartridge SRAM | 747a | 1 | unknown | Always 0 | - | unknown |
| cartridge SRAM | 747b | 8 | section signature | Fixed text 99/12/21 | ascii | confirmed |
| cartridge SRAM | 7483 | 2 | section 2 checksum | sum16 of 744d-7482 | u16le | confirmed |
| cartridge SRAM | 7485 | 1 | parts count | Mecha parts owned 0..128 (1) | u8 | confirmed |
| cartridge SRAM | 7486 | 1024 | parts list | 128 x 8B: [0] bit7=fitted + number low, [1] number high, [2] mecha bits7-6 \| mid bits5-3 \| slot bits2-0, [3..7] five signed stat deltas | 8B records | likely |
| cartridge SRAM | 7886 | 1 | selected mecha | Mecha in use 0..2 | u8 | confirmed |
| cartridge SRAM | 7887 | 1 | selected record byte 0 | Copy of selected record byte +0 (08); bit index for tail bitfield | u8 | confirmed |
| cartridge SRAM | 7888 | 2 | selected record pointer | Seg-0x10 offset of selected record (1f8a/1fe3/203c, table ROM 0xc6cf) | u16le | confirmed |
| cartridge SRAM | 788a | 89 | mecha 1 record | +0 id 08, +1 08, +2..+a five u16 stats (4), +c u16 (4, fixed), +e u16 stat (4), +10 HP, +12 SP, +14 maxHP, +16 maxSP, +18..+53 60 fitted refs, +54..+58 name codes | record | likely |
| cartridge SRAM | 78e3 | 89 | mecha 2 record | Same layout as mecha 1 | record | likely |
| cartridge SRAM | 793c | 89 | mecha 3 record | Same layout as mecha 1 | record | likely |
| cartridge SRAM | 7995 | 15 | tail bit flags | Bit flags (bit 8 = byte+6 bit0 set here by 2000:ba9e from sel_copy=8); other bits unknown | bitflags | likely |
| cartridge SRAM | 79a4 | 8 | section signature | Fixed text 99/12/21 | ascii | confirmed |
| cartridge SRAM | 79ac | 2 | section 3 checksum | sum16 of 7485-79ab | u16le | confirmed |
| cartridge SRAM | 79ae | 82 | unused | Always 0 | - | confirmed |
| cartridge SRAM | 7a00 | 1454 | start point copy | Same 0x5ae layout as 7400; full write at episode start; player-save header bytes 0,2-3a copied from here | same as 7400 | confirmed |
| cartridge SRAM | 7fae | 82 | unused | Always 0 | - | confirmed |
| built-in EEPROM | 0000 | 128 | not used | Console memory only; game stores nothing here | - | confirmed |

## Saved fields (44)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x01c00 | 1 | cur_episode | code 2000:4937/ca6d/eba9; title 1话 | 2000:4937,2000:ca6d/ca71,2000:dfd9 load,2000:e092 startpt |
| 0x01c01 | 1 | save_state_flags | code 2000:dee8/eba9/de7f; diff | script generic set,2000:dfd9 load |
| 0x01c02 | 2 | cur_map | code 2000:3495/deff/4a97/df93 | 2000:3495 warp operand |
| 0x01c04 | 2 | player_x | code 2000:34a2/43b2/2dc8/4b7e | 2000:34a2 warp tile&lt;&lt;cl,2000:43b2 party0 |
| 0x01c06 | 2 | player_y | code 2000:34ac/43ac/2dce/4b8d | 2000:34ac warp,2000:43ac party0 |
| 0x01c08 | 1 | move_flags | code 2000:2dc8/2e6a/335c | 2000:2e6a OR bits,2000:2dc8 bit4 |
| 0x01c09 | 2 | unk_7409 | no refs in bank F0 | - |
| 0x01c0b | 1 | leader_facing | code 2000:34b0/32ea/4b9c | 2000:34b0/34e6 warp |
| 0x01c0c | 1 | unk_740c | no refs | - |
| 0x01c0d | 1 | unk_740d | no refs; diff | - |
| 0x01c0e | 10 | unk_740e | no refs | - |
| 0x01c18 | 10 | unk_7418 | no refs | - |
| 0x01c22 | 4 | party_facing | code 2000:4b7e/34b5 | 2000:4b7e leader copy,2000:3495/34b0 |
| 0x01c26 | 16 | party_xy | code 2000:4b7e/43a9 | 2000:4b7e player copy |
| 0x01c36 | 1 | unk_7436 | no refs | - |
| 0x01c37 | 2 | camera_x | code 2000:4bac | init/script? |
| 0x01c39 | 2 | camera_y | code 2000:4bac | init/script? |
| 0x01c3b | 1 | warp_flag | code 2000:34bf/34ee; diff | 2000:34bf/34ee warp OR |
| 0x01c3c | 5 | unk_743c | no refs | - |
| 0x01c41 | 1 | episodes_cleared | code 2000:4937/494e/eba9 | 2000:4937/494e ++ |
| 0x01c42 | 1 | unk_7442 | no refs | - |
| 0x01c43 | 8 | sig_a | code 2000:df83/de28 | 2000:df83 |
| 0x01c4b | 2 | sum_a | code 2000:de46/e0de | 2000:de57 writers |
| 0x01c4d | 4 | mecha_bonus | code 2000:e52c/c1fb | 2000:e52c/42/58 tune ++ |
| 0x01c51 | 2 | points | code 2000:e5a2/e57a | 2000:e5a2 tune reward |
| 0x01c53 | 2 | money | code 2000:d8dd/da44/dacf/e5e3/d966 | 2000:dacf/dae6 sell,2000:e5e3 reward |
| 0x01c55 | 1 | item_count | code 2000:d2ae/d2fb/d153 | 2000:d2ae ++,2000:d2fb -- |
| 0x01c56 | 32 | item_list | code 2000:d153/d1a1/da49 | 2000:d2ae from 0x623 |
| 0x01c76 | 1 | counter_a | code 2000:4acf | 2000:4acf ++99 |
| 0x01c77 | 1 | counter_b | code 2000:4ae5 | 2000:4ae5 ++99 |
| 0x01c78 | 1 | unk_7478 | no refs | - |
| 0x01c79 | 1 | unk_7479 | no refs | - |
| 0x01c7a | 1 | unk_747a | no refs | - |
| 0x01c7b | 8 | sig_b | code 2000:df83 | 2000:df83 |
| 0x01c83 | 2 | sum_b | code 2000:df24/e0de | 2000:df35 |
| 0x01c85 | 1 | parts_count | code 2000:ce81/cfc1 | 2000:ce81 ++,2000:cfc1 -- |
| 0x01c86 | 1024 | parts_list | code 2000:ce81/b66d/c0e0/cf39 | 2000:ce81 from 0x705,2000:b3fe sort,2000:c0e0 fit |
| 0x01f86 | 1 | sel_mecha | diff test saves; code 2000:c6ae | 2000:c6ae menu |
| 0x01f87 | 1 | sel_copy | code 2000:c6ae/ba9e | 2000:c6ae record+0 copy |
| 0x01f88 | 2 | sel_ptr | diff; code 2000:c6c3/c6ae | 2000:c6ae/c6c3 table,2000:e02e temp |
| 0x01f8a | 267 | mecha_records | code 2000:c1fb/e06e | 2000:c1fb rebuild,2000:ad06 max,2000:b3fe slots |
| 0x02195 | 15 | tail_bits | code 2000:ba9e | 2000:ba9e bit set |
| 0x021a4 | 8 | sig_c | code 2000:df83 | 2000:df83 |
| 0x021ac | 2 | sum_c | code 2000:df59/e0de | 2000:df6a |

## Game code that changes saved values (61)

| Address | Name | Updates |
|---|---|---|
| 2000:de30 | save_header_section | SRAM &lt;op>+0..4c |
| 2000:df19 | save_section2 | SRAM &lt;op>..+37 |
| 2000:df4e | save_section3 | SRAM &lt;op>..+528 |
| 2000:df83 | put_signature | RAM sig slots |
| 2000:dee3 | continue_check | script jump |
| 2000:dfac | load_header_section | RAM 01c00-4c |
| 2000:dfed | load_section2 | RAM 01c4d-84 |
| 2000:e02e | load_section3 | RAM 01c85-021ad + 3x stat rebuild |
| 2000:e092 | restore_start_point_header | RAM 01c00, 01c02-3a |
| 2000:e0be | invalidate_saves | SRAM 6 checksum hi-bytes +1 |
| 2000:e0de | check_section | flags (0=ok) |
| 2000:03ba | script_engine | script state |
| 2000:0696 | op08_dispatch | handler call |
| 2000:04ea | script_advance | script pc |
| 2000:3495 | map_warp | 01c02/04/06/0b/22/23/3b |
| 2000:4b7e | party_to_leader | 01c22-25, 01c26-35 |
| 2000:4937 | episode_clear | 01c00, 01c41 |
| 2000:ca6d | episode_select | 01c00 |
| 2000:ce81 | add_parts | 01c85/86 |
| 2000:c6ae | select_mecha | 01f86/87/88 |
| 2000:c6c3 | rec_ptr | AX record ptr |
| 2000:c1fb | stat_rebuild | record @01f88 |
| 2000:c319 | stat6_formula | AX |
| 2000:c338 | hp_formula | AX |
| 2000:c357 | sp_formula | AX |
| 2000:c3ff | clamp_stat | AX |
| 2000:e52c | tune_up_0 | 01c4d, 01c50, 01c51 |
| 2000:e542 | tune_up_1 | 01c4e, 01c50, 01c51 |
| 2000:e558 | tune_up_2 | 01c4f, 01c50, 01c51 |
| 2000:e5a2 | points_add | 01c51 |
| 2000:e57a | points_spend | 01c51, script jump |
| 2000:4acf | counter_a | 01c76 |
| 2000:4ae5 | counter_b | 01c77 |
| 2000:d153 | item_find | AX index |
| 2000:d2ae | item_add | 01c55/56 |
| 2000:d2fb | item_consume | 01c55 |
| 2000:d1a1 | item_menu_fill | menu buffer 0x5fc |
| 2000:b66d | part_stat_read | 0x6b1-6b9 5xint16 |
| 2000:c0e0 | fit_part_encode | part byte +2 |
| 2000:cf39 | remove_part | 01c85/86,  record slots |
| 2000:c14f | unfit_refs | record +18..,  part bit7 |
| 2000:b3fe | part_sort | 01c86 order,  record +18..+53 |
| 2000:2dc8 | scroll_update | 0x12d/12f scroll |
| 2000:2e6a | move_set | 01c08 bit4, 0x139 |
| 2000:335c | move_scan | script jump |
| 2000:4bac | camera_apply | 0x27d/27f/284/285 |
| 2000:eba9 | title_prep | 0x74e/74f/751 |
| 2000:4a97 | item_mode_set | 0x108 |
| 2000:43a9 | player_from_party | 01c04/06 |
| 2000:32ea | facing_sprite | output sprite |
| 2000:df93 | map_gate | record+14 or 48c9 |
| 2000:c259 | max_display | 0x6a2/6a4 |
| 2000:ad06 | max_from_cur | 01c50-mecha3 +14 |
| 2000:ba9e | tail_bit_set | 0219a+ bitfield |
| 2000:d8dd | shop_price_sub | 01c53 |
| 2000:da44 | shop_price_sub2 | 01c53 |
| 2000:d966 | shop_afford | flags |
| 2000:dae6 | money_add_cap | 01c53 |
| 2000:e5e3 | money_grant | 01c53 |
| 2000:e663 | recalc_current | 01f88 current record |
| 2000:e06e | rebuild_all | 3 records |
