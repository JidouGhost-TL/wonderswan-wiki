---
id: super-robot-taisen-compact-2-dai-3-bu-ginga-kessen-hen-save-map
title: "Super Robot Taisen Compact 2 Dai-3-bu: Ginga Kessen Hen — Save map"
sidebar_label: "Save map"
slug: /titles/super-robot-taisen-compact-2-dai-3-bu-ginga-kessen-hen-save-map
---

# Super Robot Taisen Compact 2 Dai-3-bu: Ginga Kessen Hen: save map

Part of [Super Robot Taisen Compact 2 Dai-3-bu: Ginga Kessen Hen](/titles/super-robot-taisen-compact-2-dai-3-bu-ginga-kessen-hen#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/super-robot-taisen-compact-2-dai-3-bu-ginga-kessen-hen/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/super-robot-taisen-compact-2-dai-3-bu-ginga-kessen-hen/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/super-robot-taisen-compact-2-dai-3-bu-ginga-kessen-hen/super-robot-taisen-compact-2-dai-3-bu-ginga-kessen-hen.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (127 fields, 39 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0 | 13287 | work memory | Live game state in battery memory (unit, pilot, growth, stock and text work tables, map work). Save slots are copies of parts of it. | mixed | confirmed |
| cartridge SRAM | 33e7 | 2 | signature | Save-area signature, value 007B. Power-on rebuilds all slots empty unless both copies read 007B and the area sums verify. | u16le | confirmed |
| cartridge SRAM | 33e9 | 2 | area checksum | Checksum of the whole save area 33EB-741A: 16-bit sum of little-endian words, carry dropped. Copy at 7426. | u16le sum16 | confirmed |
| cartridge SRAM | 33eb | 4 | suspend: money | Battle suspend slot (Continue): money. | u32le | likely |
| cartridge SRAM | 33ef | 4 | suspend: counter | Battle suspend slot: second 32-bit counter (same meaning as slot +04). | u32le | guessed |
| cartridge SRAM | 33f3 | 2 | suspend: battle var 096F | Battle suspend slot: battle variable copied from RAM 096F. | u16le | likely |
| cartridge SRAM | 33f5 | 2 | suspend: battle var 0971 | Battle suspend slot: battle variable copied from RAM 0971. | u16le | likely |
| cartridge SRAM | 33f7 | 2 | suspend: battle var 0248 | Battle suspend slot: battle variable copied from RAM 0248. | u16le | likely |
| cartridge SRAM | 33f9 | 2 | suspend: battle var 024A | Battle suspend slot: battle variable copied from RAM 024A (restored with bit 0x400 set). | u16le | likely |
| cartridge SRAM | 33fb | 2 | suspend: battle var 0242 | Battle suspend slot: battle variable copied from RAM 0242. | u16le | likely |
| cartridge SRAM | 33fd | 32 | suspend: battle block 08DC | Battle suspend slot: 32-byte battle block copied from RAM 08DC. | bytes | likely |
| cartridge SRAM | 341d | 1 | suspend: var 02FC | Battle suspend slot: byte copied from RAM 02FC. | u8 | likely |
| cartridge SRAM | 341e | 1 | suspend: var 02FB | Battle suspend slot: byte copied from RAM 02FB. | u8 | likely |
| cartridge SRAM | 341f | 12 | suspend: vars 0179-0183 | Battle suspend slot: six words copied from RAM 0179-0183. | u16le x6 | likely |
| cartridge SRAM | 342b | 2 | suspend: total turns | Battle suspend slot: total turns (same field as slot +08). | u16le | likely |
| cartridge SRAM | 342d | 1 | suspend: scene | Battle suspend slot: scene index. | u8 | likely |
| cartridge SRAM | 342e | 1 | suspend: unknown | Battle suspend slot: unknown progress byte. | u8 | guessed |
| cartridge SRAM | 342f | 2 | suspend: maps cleared | Battle suspend slot: cleared-map bits. | u16le bitflags | likely |
| cartridge SRAM | 3431 | 28 | suspend: event flags | Battle suspend slot: rest of the story progress block. | bytes | guessed |
| cartridge SRAM | 344d | 16 | suspend: owner name | Battle suspend slot: owner name from the console profile. | console name codes | confirmed |
| cartridge SRAM | 345d | 2 | suspend: birth year | Battle suspend slot: owner birth year. | u16le | confirmed |
| cartridge SRAM | 345f | 1 | suspend: birth month | Battle suspend slot: owner birth month. | u8 | confirmed |
| cartridge SRAM | 3460 | 1 | suspend: birth day | Battle suspend slot: owner birth day. | u8 | confirmed |
| cartridge SRAM | 3461 | 1 | suspend: sex | Battle suspend slot: owner sex. | u8 | confirmed |
| cartridge SRAM | 3462 | 1 | suspend: blood type | Battle suspend slot: owner blood type. | u8 | confirmed |
| cartridge SRAM | 3463 | 3132 | suspend: battle units | Battle suspend slot: 54 on-map unit records of 58 bytes. | records | likely |
| cartridge SRAM | 409f | 896 | suspend: battle objects | Battle suspend slot: 64 battle-map object records of 14 bytes. | records | likely |
| cartridge SRAM | 441f | 2091 | suspend: unit table | Battle suspend slot: 123 unit records of 17 bytes (same layout as Data slots). | records | likely |
| cartridge SRAM | 4c4a | 855 | suspend: pilot table | Battle suspend slot: 95 pilot records of 9 bytes (same layout as Data slots). | records | likely |
| cartridge SRAM | 4fa1 | 896 | suspend: growth table | Battle suspend slot: 448 growth words (same layout as Data slots). | u16le x448 | likely |
| cartridge SRAM | 5321 | 20 | suspend: item stock | Battle suspend slot: 20 item-stock counters (same layout as Data slots). | u8 x20 | likely |
| cartridge SRAM | 5335 | 136 | suspend: text | Battle suspend slot: text strings (same layout as Data slots). | game text codes | guessed |
| cartridge SRAM | 53bd | 1 | suspend: group flags | Battle suspend slot: story-group flags (same field as slot +FDE). | u8 bitflags | likely |
| cartridge SRAM | 53be | 2 | suspend: marker | Suspend slot in use: 007B = valid, FFFF = empty (Continue hidden when not 007B). | u16le | confirmed |
| cartridge SRAM | 53c0 | 2 | suspend: checksum | Suspend slot checksum: 16-bit word sum over 33EB-53BA. | u16le sum16 | likely |
| cartridge SRAM | 53c2 | 4 | Data 1: money | Money shown on the save list. | u32le | confirmed |
| cartridge SRAM | 53c6 | 4 | Data 1: counter | Second 32-bit counter, cleared at new game; 0 in every observed save. Feeds the record-score computation (value minus 2000000 scaled to 0-999). | u32le | guessed |
| cartridge SRAM | 53ca | 2 | Data 1: total turns | Total turns; the screen shows this value plus 1. | u16le | confirmed |
| cartridge SRAM | 53cc | 1 | Data 1: scene | Current scene index (0 = scene 1). | u8 | likely |
| cartridge SRAM | 53cd | 1 | Data 1: unknown | Unknown (part of story progress block). | u8 | guessed |
| cartridge SRAM | 53ce | 2 | Data 1: maps cleared | Maps cleared in the current scene, one bit per map; the list shows set-bit count plus scene base. | u16le bitflags | likely |
| cartridge SRAM | 53d0 | 28 | Data 1: event flags | Rest of the story progress block (event flags). | bytes | guessed |
| cartridge SRAM | 53ec | 16 | Data 1: owner name | Owner name copied from the console profile (A-Z = 0B-24, 00 pad). | console name codes | confirmed |
| cartridge SRAM | 53fc | 2 | Data 1: birth year | Owner birth year from the console profile, BCD decoded. | u16le | confirmed |
| cartridge SRAM | 53fe | 1 | Data 1: birth month | Owner birth month from the console profile. | u8 | confirmed |
| cartridge SRAM | 53ff | 1 | Data 1: birth day | Owner birth day from the console profile. | u8 | confirmed |
| cartridge SRAM | 5400 | 1 | Data 1: sex | Owner sex from the console profile (0-2). | u8 | confirmed |
| cartridge SRAM | 5401 | 1 | Data 1: blood type | Owner blood type from the console profile (0-4); with the birthday feeds a per-pilot 0-5 value (d000:9CB8). | u8 | confirmed |
| cartridge SRAM | 5402 | 2091 | Data 1: unit table | 123 unit (robot) records of 17 bytes (fields below). | records | likely |
| cartridge SRAM | 5402 | 1 | Data 1: unit flags | Per-unit flags: bit0 in your army, bit7 usable now (set when group mask matches); other bits unknown. | u8 bitflags | likely |
| cartridge SRAM | 5403 | 1 | Data 1: unit index | Own unit index (0-122). | u8 | confirmed |
| cartridge SRAM | 5404 | 1 | Data 1: unit type | Unit type id (default from ROM table d000:937C). | u8 | confirmed |
| cartridge SRAM | 5405 | 3 | Data 1: unit upgrades | Six 4-bit upgrade levels, low nibble first. | 4-bit x6 | likely |
| cartridge SRAM | 5408 | 4 | Data 1: unit reserved | Reserved, always zero. | bytes | likely |
| cartridge SRAM | 540c | 1 | Data 1: unit pilot | Assigned pilot index, FF = none. | u8 | likely |
| cartridge SRAM | 540d | 5 | Data 1: unit parts | Equipped strengthening parts, FF = none. | u8 x5 | guessed |
| cartridge SRAM | 5412 | 1 | Data 1: unit group mask | Story-group mask; unit usable when (mask AND group flags) is nonzero. | u8 bitflags | likely |
| cartridge SRAM | 5c2d | 855 | Data 1: pilot table | 95 pilot records of 9 bytes (fields below). | records | likely |
| cartridge SRAM | 5c2d | 1 | Data 1: pilot flags | Per-pilot flags: bit0 in army, bit7 usable now; bit3 copied from a ROM pilot-table flag (meaning unknown). | u8 bitflags | likely |
| cartridge SRAM | 5c2e | 2 | Data 1: pilot unit | Unit ridden, FFFF = none. | u16le | likely |
| cartridge SRAM | 5c30 | 1 | Data 1: pilot id | Pilot id (default from ROM table d000:93F7). | u8 | confirmed |
| cartridge SRAM | 5c31 | 2 | Data 1: pilot points lo | Pilot points, low 16 bits (multiples of 500 seen; carry-over adds 500 per step). | u16le | likely |
| cartridge SRAM | 5c33 | 1 | Data 1: pilot points hi | Pilot points bits 16-23. | u8 | likely |
| cartridge SRAM | 5c34 | 1 | Data 1: pilot unknown | Unknown, zero everywhere observed. | u8 | guessed |
| cartridge SRAM | 5c35 | 1 | Data 1: pilot group mask | Story-group mask (same role as unit group mask). | u8 bitflags | likely |
| cartridge SRAM | 5f84 | 896 | Data 1: growth table | 448 16-bit growth levels: high byte base value, low byte accumulated level capped at 10. Exact subject (weapons/skills) unknown. | u16le x448 | likely |
| cartridge SRAM | 6304 | 20 | Data 1: item stock | 20 strengthening-part stock counters, 0-7 each (first stays 0, rest have ROM defaults). | u8 x20 | likely |
| cartridge SRAM | 6318 | 136 | Data 1: text | Text strings in game character codes, FF-terminated (probably names). Encoding unknown. | game text codes | guessed |
| cartridge SRAM | 63a0 | 1 | Data 1: group flags | Story-route/party-group flags; units/pilots whose group mask matches become usable. Not covered by the slot checksum. | u8 bitflags | likely |
| cartridge SRAM | 63a1 | 2 | Data 1: marker | Slot in use: 007B = saved, FFFF = empty (list shows dashes). | u16le | confirmed |
| cartridge SRAM | 63a3 | 2 | Data 1: checksum | Slot checksum: 16-bit word sum over the first 0FD0h slot bytes (last 0Fh data bytes uncovered). | u16le sum16 | confirmed |
| cartridge SRAM | 63a5 | 4 | Data 2: money | Money shown on the save list. | u32le | confirmed |
| cartridge SRAM | 63a9 | 4 | Data 2: counter | Second 32-bit counter, cleared at new game; 0 in every observed save. Feeds the record-score computation (value minus 2000000 scaled to 0-999). | u32le | guessed |
| cartridge SRAM | 63ad | 2 | Data 2: total turns | Total turns; the screen shows this value plus 1. | u16le | confirmed |
| cartridge SRAM | 63af | 1 | Data 2: scene | Current scene index (0 = scene 1). | u8 | likely |
| cartridge SRAM | 63b0 | 1 | Data 2: unknown | Unknown (part of story progress block). | u8 | guessed |
| cartridge SRAM | 63b1 | 2 | Data 2: maps cleared | Maps cleared in the current scene, one bit per map; the list shows set-bit count plus scene base. | u16le bitflags | likely |
| cartridge SRAM | 63b3 | 28 | Data 2: event flags | Rest of the story progress block (event flags). | bytes | guessed |
| cartridge SRAM | 63cf | 16 | Data 2: owner name | Owner name copied from the console profile (A-Z = 0B-24, 00 pad). | console name codes | confirmed |
| cartridge SRAM | 63df | 2 | Data 2: birth year | Owner birth year from the console profile, BCD decoded. | u16le | confirmed |
| cartridge SRAM | 63e1 | 1 | Data 2: birth month | Owner birth month from the console profile. | u8 | confirmed |
| cartridge SRAM | 63e2 | 1 | Data 2: birth day | Owner birth day from the console profile. | u8 | confirmed |
| cartridge SRAM | 63e3 | 1 | Data 2: sex | Owner sex from the console profile (0-2). | u8 | confirmed |
| cartridge SRAM | 63e4 | 1 | Data 2: blood type | Owner blood type from the console profile (0-4); with the birthday feeds a per-pilot 0-5 value (d000:9CB8). | u8 | confirmed |
| cartridge SRAM | 63e5 | 2091 | Data 2: unit table | 123 unit (robot) records of 17 bytes (fields below). | records | likely |
| cartridge SRAM | 63e5 | 1 | Data 2: unit flags | Per-unit flags: bit0 in your army, bit7 usable now (set when group mask matches); other bits unknown. | u8 bitflags | likely |
| cartridge SRAM | 63e6 | 1 | Data 2: unit index | Own unit index (0-122). | u8 | confirmed |
| cartridge SRAM | 63e7 | 1 | Data 2: unit type | Unit type id (default from ROM table d000:937C). | u8 | confirmed |
| cartridge SRAM | 63e8 | 3 | Data 2: unit upgrades | Six 4-bit upgrade levels, low nibble first. | 4-bit x6 | likely |
| cartridge SRAM | 63eb | 4 | Data 2: unit reserved | Reserved, always zero. | bytes | likely |
| cartridge SRAM | 63ef | 1 | Data 2: unit pilot | Assigned pilot index, FF = none. | u8 | likely |
| cartridge SRAM | 63f0 | 5 | Data 2: unit parts | Equipped strengthening parts, FF = none. | u8 x5 | guessed |
| cartridge SRAM | 63f5 | 1 | Data 2: unit group mask | Story-group mask; unit usable when (mask AND group flags) is nonzero. | u8 bitflags | likely |
| cartridge SRAM | 6c10 | 855 | Data 2: pilot table | 95 pilot records of 9 bytes (fields below). | records | likely |
| cartridge SRAM | 6c10 | 1 | Data 2: pilot flags | Per-pilot flags: bit0 in army, bit7 usable now; bit3 copied from a ROM pilot-table flag (meaning unknown). | u8 bitflags | likely |
| cartridge SRAM | 6c11 | 2 | Data 2: pilot unit | Unit ridden, FFFF = none. | u16le | likely |
| cartridge SRAM | 6c13 | 1 | Data 2: pilot id | Pilot id (default from ROM table d000:93F7). | u8 | confirmed |
| cartridge SRAM | 6c14 | 2 | Data 2: pilot points lo | Pilot points, low 16 bits (multiples of 500 seen; carry-over adds 500 per step). | u16le | likely |
| cartridge SRAM | 6c16 | 1 | Data 2: pilot points hi | Pilot points bits 16-23. | u8 | likely |
| cartridge SRAM | 6c17 | 1 | Data 2: pilot unknown | Unknown, zero everywhere observed. | u8 | guessed |
| cartridge SRAM | 6c18 | 1 | Data 2: pilot group mask | Story-group mask (same role as unit group mask). | u8 bitflags | likely |
| cartridge SRAM | 6f67 | 896 | Data 2: growth table | 448 16-bit growth levels: high byte base value, low byte accumulated level capped at 10. Exact subject (weapons/skills) unknown. | u16le x448 | likely |
| cartridge SRAM | 72e7 | 20 | Data 2: item stock | 20 strengthening-part stock counters, 0-7 each (first stays 0, rest have ROM defaults). | u8 x20 | likely |
| cartridge SRAM | 72fb | 136 | Data 2: text | Text strings in game character codes, FF-terminated (probably names). Encoding unknown. | game text codes | guessed |
| cartridge SRAM | 7383 | 1 | Data 2: group flags | Story-route/party-group flags; units/pilots whose group mask matches become usable. Not covered by the slot checksum. | u8 bitflags | likely |
| cartridge SRAM | 7384 | 2 | Data 2: marker | Slot in use: 007B = saved, FFFF = empty (list shows dashes). | u16le | confirmed |
| cartridge SRAM | 7386 | 2 | Data 2: checksum | Slot checksum: 16-bit word sum over the first 0FD0h slot bytes (last 0Fh data bytes uncovered). | u16le sum16 | confirmed |
| cartridge SRAM | 7388 | 26 | record 1: data A | Clear-record data copied from work memory 0EFF (inside the text work area). | bytes | likely |
| cartridge SRAM | 73a2 | 9 | record 1: data B | Clear-record values (turns/score/stock/grade) assembled from live game state. | bytes | likely |
| cartridge SRAM | 73ab | 2 | record 1: marker | Record block marker, FFFF = empty. | u16le | likely |
| cartridge SRAM | 73ad | 2 | record 1: check | Record checksum: plain word sum over the 35 data bytes except the last one. Unproven: no valid block observed. | u16le sum16 | likely |
| cartridge SRAM | 73af | 26 | record 2: data A | Clear-record data copied from work memory 0EFF (inside the text work area). | bytes | likely |
| cartridge SRAM | 73c9 | 9 | record 2: data B | Clear-record values (turns/score/stock/grade) assembled from live game state. | bytes | likely |
| cartridge SRAM | 73d2 | 2 | record 2: marker | Record block marker, FFFF = empty. | u16le | likely |
| cartridge SRAM | 73d4 | 2 | record 2: check | Record checksum: plain word sum over the 35 data bytes except the last one. Unproven: no valid block observed. | u16le sum16 | likely |
| cartridge SRAM | 73d6 | 26 | record 3: data A | Clear-record data copied from work memory 0EFF (inside the text work area). | bytes | likely |
| cartridge SRAM | 73f0 | 9 | record 3: data B | Clear-record values (turns/score/stock/grade) assembled from live game state. | bytes | likely |
| cartridge SRAM | 73f9 | 2 | record 3: marker | Record block marker, FFFF = empty. | u16le | likely |
| cartridge SRAM | 73fb | 2 | record 3: check | Record checksum: plain word sum over the 35 data bytes except the last one. Unproven: no valid block observed. | u16le sum16 | likely |
| cartridge SRAM | 73fd | 26 | record 4: data A | Clear-record data copied from work memory 0EFF (inside the text work area). | bytes | likely |
| cartridge SRAM | 7417 | 9 | record 4: data B | Clear-record values (turns/score/stock/grade) assembled from live game state. | bytes | likely |
| cartridge SRAM | 7420 | 2 | record 4: marker | Record block marker, FFFF = empty. | u16le | likely |
| cartridge SRAM | 7422 | 2 | record 4: check | Record checksum: plain word sum over the 35 data bytes except the last one. Unproven: no valid block observed. | u16le sum16 | likely |
| cartridge SRAM | 7424 | 2 | signature copy | Second copy of the signature 007B. | u16le | confirmed |
| cartridge SRAM | 7426 | 2 | area checksum copy | Second copy of the whole-area checksum; both copies must match. | u16le | confirmed |
| cartridge SRAM | 7428 | 3032 | unused | Not used (zero). | - | likely |
| built-in EEPROM | 0 | 128 | console profile | Console owner profile in internal memory (read for the owner name/birthday/sex/blood type; not written by this game). | - | confirmed |

## Saved fields (25)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x153c2-153c5 | 4 | save_money | code d000:A608 &lt;- 0244; display d000:B1D4; value 1000000; screenshot | d000:A608 |
| SRAM window 0x153c6-153c9 | 4 | save_counter | code d000:A608 &lt;- 096B; 0 in all saves | d000:A608 |
| SRAM window 0x153ca-153cb | 2 | save_total_turns | code d000:A608 &lt;- 0240; d000:B0EE prints +1; screenshot | d000:A608 |
| SRAM window 0x153cc-153eb | 32 | save_progress | code d000:A608 &lt;- 08FC; d000:B046 scene/cleared count | d000:A608 |
| SRAM window 0x153ec-153fb | 16 | save_owner_name | code d000:A608 &lt;- 093B; decodes to WONDERSWAN = console bytes 60-69 | d000:A608 |
| SRAM window 0x153fc-15401 | 6 | save_owner_profile | code d000:A608 &lt;- 094B-0950; zeros with blank profile | d000:A608 |
| SRAM window 0x15402-15c2c | 2091 | save_unit_table | code d000:A608 &lt;- SRAM 124D1 via f000:526A; subfields per d000:4212/9458 | d000:A608 |
| SRAM window 0x15c2d-15f83 | 855 | save_pilot_table | code d000:A608 &lt;- SRAM 12CFC via f000:52CA; subfields per d000:423C/9458/C8F3 | d000:A608 |
| SRAM window 0x15f84-16303 | 896 | save_growth_table | code d000:A608 &lt;- SRAM 13053 via f000:52E2; level rules d000:9B04 | d000:A608 |
| SRAM window 0x16304-16317 | 20 | save_item_stock | code d000:A608 &lt;- SRAM 133D3 via f000:52F8; defaults d000:C736 | d000:A608 |
| SRAM window 0x16318-1639f | 136 | save_text | code d000:A608 &lt;- SRAM 10EC9; FF-terminated strings | d000:A608 |
| SRAM window 0x163a0 | 1 | save_group_flags | code d000:A608 &lt;- 0960; value 0x80; outside checksum range | d000:A608 |
| SRAM window 0x163a1-163a2 | 2 | save_slot_marker | code d000:A608 write, d000:AF28 check; empty->saved transition | d000:A608,d000:AE1E |
| SRAM window 0x163a3-163a4 | 2 | save_slot_sum | code d000:AF88; recomputed 410A on 16 saves | d000:A608,d000:AE1E |
| SRAM window 0x133eb-133ee | 4 | susp_money | code d000:A608 slot-0 &lt;- 0244 | d000:A38E,d000:A608 |
| SRAM window 0x133f3-1342a | 56 | susp_battle_state | code d000:A38E writer / d000:A8EA loader; fields &lt;- 096F/0971/0248/024A/0242/08DC/02FB/0179-0183 | d000:A38E |
| SRAM window 0x13463-1409e | 3132 | susp_battle_units | code d000:A38E/A8EA loops via f000:5224 | d000:A38E |
| SRAM window 0x1409f-1441e | 896 | susp_battle_objs | code d000:A38E/A8EA loops via f000:529E | d000:A38E |
| SRAM window 0x153be-153bf | 2 | susp_marker | code d000:A608/AF28; FFFF in all saves | d000:A608,d000:AE1E |
| SRAM window 0x153c0-153c1 | 2 | susp_sum | code d000:AF88 slot-0 path; never valid in saves | d000:A608,d000:AE1E |
| SRAM window 0x17388-173aa | 35 | record1_data | code c000:8676 &lt;- SRAM 0EFF + RAM 0926; zeros in saves | c000:8676 |
| SRAM window 0x173ab-173ac | 2 | record1_marker | code c000:8676; FFFF in all saves | c000:8676,d000:AE1E |
| SRAM window 0x173ad-173ae | 2 | record1_check | code c000:85EE block path; unproven, no valid instance | c000:8676,d000:AE1E |
| SRAM window 0x133e7-133e8 | 2 | save_signature | code d000:AE1E; value 7B everywhere | d000:AE1E |
| SRAM window 0x133e9-133ea | 2 | save_area_sum | code d000:AF88 area path; recomputed on all 109 saves | d000:A608,c000:8676,d000:AE1E |

## Game code that changes saved values (35)

| Address | Name | Updates |
|---|---|---|
| d000:A608 | save_slot_write | save slot AX (0=suspend campaign, 1=Data 1, 2=Data 2): fields + marker 007B + slot sum + area sums |
| d000:AB76 | save_slot_read | RAM/SRAM vars from save slot AX |
| d000:A38E | suspend_battle_write | suspend battle block 33F3-342A + 54x58 units + 64x14 objects,  then A608(0) |
| d000:A8EA | suspend_battle_read | same RAM/SRAM battle vars |
| d000:AF88 | save_sum16 | - |
| d000:AF28 | save_slot_valid | - |
| d000:AE1E | save_area_check_or_init | 0 if area valid,  else rebuild: A38E + A608(1, 2, 3, 2) + 8676(0-3),  all 7 markers/sums FFFF,  signatures,  area sums; returns FFFF |
| d000:0563 | save_menu_statemachine | save or load via A608/AB76/AF28 |
| d000:B046 | progress_cleared_count | - |
| d000:B0EE | save_list_show_turns | screen |
| d000:B1D4 | save_list_show_turns_money | screen |
| d000:B15E | save_list_show_slots | screen |
| d000:9D1E | owner_profile_read | RAM 093B, 094B-0950; clears 0240/0244/096B/096F |
| d000:9F25 | console_read_dispatch | AX=case |
| d000:9F44 | console_read_name | RAM 093B |
| d000:9F5A | console_read_birthday | CX=year word 0x38,  DX=mon/day word 0x39 |
| d000:9F68 | console_read_sex | AL=sex |
| d000:9F72 | console_read_blood | AL=blood |
| d000:9458 | new_game_reset | SRAM tables 24D1/2CFC/3053/33D3 defaults; RAM 0240/0244/096B/096F/owner/0179 zero; 0960=1 |
| d000:C8F3 | new_game_setup | money/turns/pilot points/stock/carry flags |
| d000:9CB8 | pilot_fortune_value | - |
| d000:4212 | unit_availability_refresh | unit +0 bit7 |
| d000:423C | pilot_availability_refresh | pilot +0 bit7 |
| d000:9A28 | growth_apply | growth table low bytes |
| f000:52E2 | growth_table_at | ES:BP |
| f000:526A | unit_table_at | ES:BP |
| f000:52CA | pilot_table_at | ES:BP |
| f000:52F8 | stock_table_at | ES:BP |
| f000:8C1B | money_add | RAM 0244/0246 |
| f000:8B3E | points_to_level | AX |
| f000:9E20 | growth_init_value | BX |
| c000:8676 | record_block_write | record block AX: 26B + 9B + marker + check + area sums |
| c000:85EE | record_sum16 | - |
| c000:8416 | record_values_build | RAM 0926 (9B) |
| e000:7DA4 | event_script_group_flags | RAM 0960 |
