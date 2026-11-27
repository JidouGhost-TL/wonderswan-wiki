---
id: super-robot-taisen-compact-for-wonderswan-color-save-map
title: "Super Robot Taisen Compact for WonderSwan Color — Save map"
sidebar_label: "Save map"
slug: /titles/super-robot-taisen-compact-for-wonderswan-color-save-map
---

# Super Robot Taisen Compact for WonderSwan Color: save map

Part of [Super Robot Taisen Compact for WonderSwan Color](/titles/super-robot-taisen-compact-for-wonderswan-color#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/super-robot-taisen-compact-for-wonderswan-color/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/super-robot-taisen-compact-for-wonderswan-color/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/super-robot-taisen-compact-for-wonderswan-color/super-robot-taisen-compact-for-wonderswan-color.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (45 fields, 18 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x33E7 | live work area | Live working memory kept in cartridge RAM (map units, pilot and robot tables while playing); not protected by any check. Saving copies parts of it into the save blocks and loading copies them back | mixed | confirmed |
| cartridge SRAM | 0x33E7 | 2 | magic | Format mark 0x007B; checked at every power-on together with its mirror at 0x742A. If either is wrong the whole save area is re-formatted and all saves are lost | u16le | confirmed |
| cartridge SRAM | 0x33E9 | 2 | global checksum | 16-bit sum of little-endian words from 0x33EB to 0x741A (covers every slot and record); copy at 0x742C must match too | u16le | confirmed |
| cartridge SRAM | 0x33EB | 4 | slot 0: funds | Money, capped at 9,999,999. Slot 0 is the map (mid-battle) save | u32le | confirmed |
| cartridge SRAM | 0x33EF | 4 | slot 0: funds total | Running total of money earned over the game (map earnings added when each map ends) | u32le | likely |
| cartridge SRAM | 0x33F3 | 4 | slot 0: funds at map start | Money at the start of the current map, used to work out what was earned on it (map save only) | u32le | likely |
| cartridge SRAM | 0x33F7 | 2 | slot 0: turn | Turn counter of the current map, counted from 0 (screen shows turn = value + 1) | u16le | likely |
| cartridge SRAM | 0x33F9 | 2 | slot 0: map state | Map state bits; loading sets bit 0x0400 in addition | u16le | guessed |
| cartridge SRAM | 0x33FB | 2 | slot 0: var 242 | Map word of unknown meaning (0 in the map save) | u16le | unknown |
| cartridge SRAM | 0x33FD | 0x20 | slot 0: map event flags | Event flags for the current map; cleared when a map ends | bytes | likely |
| cartridge SRAM | 0x341D | 1 | slot 0: cursor row | Map cursor row | u8 | likely |
| cartridge SRAM | 0x341E | 1 | slot 0: cursor col | Map cursor column (0x19, then 0x1B after moving right twice and saving again) | u8 | confirmed |
| cartridge SRAM | 0x341F | 0x0C | slot 0: map vars 17b | Six map words of unknown meaning (all 0; cleared at new game) | u16le[6] | unknown |
| cartridge SRAM | 0x342B | 2 | slot 0: counter 240 | Story counter that new game sets to 0 and map-end code increases only when already nonzero | u16le | guessed |
| cartridge SRAM | 0x342D | 0x20 | slot 0: story progress | Scenario progress bytes; the first byte selects the next scenario through a route table (all 0 = first map) | bytes | likely |
| cartridge SRAM | 0x344D | 0x10 | slot 0: tag | 16 bytes of letter-code text reading WONDERSWANCOLOR; purpose unknown | text (0x0B=A..0x24=Z, NUL-terminated) | guessed |
| cartridge SRAM | 0x345D | 2 | slot 0: var 94b | Story/system word of unknown meaning | u16le | unknown |
| cartridge SRAM | 0x345F | 4 | slot 0: vars 94d | Four story/system bytes of unknown meaning | u8[4] | unknown |
| cartridge SRAM | 0x3463 | 0xC3C | slot 0: map units | 54 records of 58 bytes: the units on the current map, both sides (map save only) | struct[54] | likely |
| cartridge SRAM | 0x409F | 0x380 | slot 0: map pilots | 64 records of 14 bytes: pilot state on the map: +0 side flag?, +2 pilot number, +4 experience (24-bit), +7 is 100 on live records (map save only) | struct[64] | likely |
| cartridge SRAM | 0x441F | 0x660 | slot 0: robot roster | 96 records of 17 bytes: the robot list: +0 active flag, +1 robot number, +2 current form, +10 pilot aboard, +11..+15 combine partners (0xFF none), +16 always 1 | struct[96] | likely |
| cartridge SRAM | 0x4A7F | 0x1CB | slot 0: gap1 | Never written (zero), but inside the checksum | unknown | confirmed |
| cartridge SRAM | 0x4C4A | 0x2D0 | slot 0: pilot roster | 80 records of 9 bytes: the pilot list: +0 flags (bit 0 tested for team), +1 robot occupied (0xFFFF none), +3 pilot number, +4 experience (24-bit), +8 group mask | struct[80] | likely |
| cartridge SRAM | 0x4F1A | 0x87 | slot 0: gap2 | Never written (zero), but inside the checksum | unknown | confirmed |
| cartridge SRAM | 0x4FA1 | 0x380 | slot 0: table 3053 | 448 words copied from work memory; values use the high byte only (205 nonzero); probably per-unit stat data | u16le[448] | guessed |
| cartridge SRAM | 0x5321 | 0x14 | slot 0: table 33d3 | 20 bytes copied from work memory (all zero in the map save) | bytes | unknown |
| cartridge SRAM | 0x5335 | 0x88 | slot 0: table 0ec9 | 136 bytes copied from work memory (all zero in the map save) | bytes | unknown |
| cartridge SRAM | 0x53BD | 1 | slot 0: team mask | Active pilot-group mask; pilots whose group byte shares a bit with this count as in the team (0xFF in the map save). Covered by the global checksum only, not the slot sum | u8 | likely |
| cartridge SRAM | 0x53BE | 2 | slot 0: var 1e1 | Work word of unknown meaning (0x0FFF in the map save). Covered by the global checksum only | u16le | unknown |
| cartridge SRAM | 0x53C0 | 2 | slot 0: mark | Slot mark: 0x007B = holds a save, 0xFFFF = empty | u16le | confirmed |
| cartridge SRAM | 0x53C2 | 2 | slot 0: checksum | 16-bit word sum of 0x33EB-0x53BA | u16le | confirmed |
| cartridge SRAM | 0x53C4 | 0xFE1 | slot 1: data | Between-map save slot 1. Same field order as slot 0 without the map-only parts (funds, totals, counter, story, tag, words, robots, pilots, tables, team mask). Empty in every played image | struct | confirmed |
| cartridge SRAM | 0x63A5 | 2 | slot 1: mark | Slot 1 mark (0x007B used, 0xFFFF empty) | u16le | confirmed |
| cartridge SRAM | 0x63A7 | 2 | slot 1: checksum | Word sum of 0x53C4-0x63A3 | u16le | confirmed |
| cartridge SRAM | 0x63A9 | 0xFE1 | slot 2: data | Between-map save slot 2, same layout as slot 1 | struct | confirmed |
| cartridge SRAM | 0x738A | 2 | slot 2: mark | Slot 2 mark | u16le | confirmed |
| cartridge SRAM | 0x738C | 2 | slot 2: checksum | Word sum of 0x63A9-0x7388 | u16le | confirmed |
| cartridge SRAM | 0x738E | 39 | record0 | Extra data record 0: 35 bytes of unknown game data (26 from work memory 0x0EFF, 9 from IRAM 0x0926), then used/empty mark and checksum | struct | likely |
| cartridge SRAM | 0x73B5 | 39 | record1 | Extra data record 1, same structure as record 0 | struct | likely |
| cartridge SRAM | 0x73DC | 39 | record2 | Extra data record 2, same structure as record 0 | struct | likely |
| cartridge SRAM | 0x7403 | 39 | record3 | Extra data record 3, same structure as record 0 | struct | likely |
| cartridge SRAM | 0x742A | 2 | magic copy | Mirror of the format mark 0x007B | u16le | confirmed |
| cartridge SRAM | 0x742C | 2 | global checksum copy | Mirror of the global checksum | u16le | confirmed |
| cartridge SRAM | 0x742E | 0xBD2 | unused | Never written (zero) | unknown | likely |
| built-in EEPROM | 0x0000 | 0x800 | not used | The console internal memory is not used for saving | - | confirmed |

## Saved fields (11)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 1000:33e7 | 2 | sav_magic | code d000:b258/b2fa | d000:b2fa |
| 1000:33e9 | 2 | sav_global_checksum | code d000:ad06,d000:b314,c000:733b; recomputed 111 images | d000:aa24,d000:b258,c000:72b8 |
| 1000:33eb-53bf | 8149 | sav_slot0 | code d000:a7aa,d000:aa24 write; d000:ad14,d000:afa0 read | d000:a7aa,d000:aa24 |
| 1000:53c0 | 2 | sav_slot0_valid | code d000:acf1,d000:b2d7,d000:b362 | d000:aa24,d000:b258 |
| 1000:53c2 | 2 | sav_slot0_checksum | code d000:ace2; recomputed | d000:aa24 |
| 1000:53c4-63a4 | 4065 | sav_slot1 | code d000:aa24 (ax=1); tables d000:a72c-a78e | d000:aa24 |
| 1000:63a5 | 4 | sav_slot1_valid_checksum | code tables d000:a710/a71e | d000:aa24,d000:b258 |
| 1000:63a9-7389 | 4065 | sav_slot2 | code d000:aa24 (ax=2) | d000:aa24 |
| 1000:738a | 4 | sav_slot2_valid_checksum | code tables d000:a710/a71e | d000:aa24,d000:b258 |
| 1000:738e-7429 | 156 | sav_records | code c000:72b8 write, c000:7230 checksum, c000:71ce validate | c000:72b8,d000:b258 |
| 1000:742a | 4 | sav_magic_checksum_copy | code d000:b258,d000:ad08,c000:733b | d000:aa24,d000:b258,c000:72b8 |

## Game code that changes saved values (18)

| Address | Name | Updates |
|---|---|---|
| d000:a7aa | save_map_slot0 | sav_slot0 map part (0x33f3-0x342a,  0x3463-0x441e),  then calls d000:aa24(0) |
| d000:aa24 | save_campaign_slot | slot n campaign part,  slot n mark (0x7B) and checksum,  global checksum + mirror |
| d000:ad14 | load_map_slot0 | work vars and SRAM 0x1515/0x2151 from slot 0 (ORs 0x400 into 0x24a) |
| d000:afa0 | load_campaign_slot | work vars and SRAM tables from slot n |
| d000:b258 | save_area_check_or_format | on bad mark/checksum: rewrites slots,  empties all 7 marks (0xFFFF),  rewrites mark 0x7B and global checksum |
| d000:b362 | slot_is_valid | (ax: 0 valid / 0xFFFF) |
| d000:b3c2 | save_checksum_compute | (ax: checksum) |
| c000:72b8 | record_save | record n (26B SRAM 0x0eff + 9B IRAM 0x0926),  mark,  record checksum,  global pair |
| c000:7230 | record_checksum_compute | (ax: checksum) |
| c000:71ce | record_is_valid | (ax: 0 valid / 0xFFFF) |
| c000:70e3 | team_average_level | (ax: average level,  clamped) |
| f000:9818 | funds_add | funds (ax:bx added,  cap 9, 999, 999) |
| f000:ce35 | map_end_funds_total | funds_total,  map_turn,  map_event_flags |
| f000:ce72 | map_turn_inc | map_turn += 1 |
| d000:9912 | new_game_init | robot/pilot rosters,  tables,  story vars,  funds = 0 |
| d000:0730 | between_map_save_menu | (calls save_campaign_slot with slot = choice+1) |
| d000:07b2 | load_menu | (calls load_campaign_slot) |
| 5000:1ade | map_menu_save_entry | (calls save_map_slot0) |
