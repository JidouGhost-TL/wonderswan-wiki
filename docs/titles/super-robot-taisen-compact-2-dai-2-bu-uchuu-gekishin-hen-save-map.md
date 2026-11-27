---
id: super-robot-taisen-compact-2-dai-2-bu-uchuu-gekishin-hen-save-map
title: "Super Robot Taisen Compact 2 Dai-2-bu: Uchuu Gekishin Hen — Save map"
sidebar_label: "Save map"
slug: /titles/super-robot-taisen-compact-2-dai-2-bu-uchuu-gekishin-hen-save-map
---

# Super Robot Taisen Compact 2 Dai-2-bu: Uchuu Gekishin Hen: save map

Part of [Super Robot Taisen Compact 2 Dai-2-bu: Uchuu Gekishin Hen](/titles/super-robot-taisen-compact-2-dai-2-bu-uchuu-gekishin-hen#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/super-robot-taisen-compact-2-dai-2-bu-uchuu-gekishin-hen/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/super-robot-taisen-compact-2-dai-2-bu-uchuu-gekishin-hen/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/super-robot-taisen-compact-2-dai-2-bu-uchuu-gekishin-hen/super-robot-taisen-compact-2-dai-2-bu-uchuu-gekishin-hen.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (108 fields, 29 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 13287 | work memory | Live game state kept in battery memory (battle/map work, unit, pilot, name and item tables). The save slots are copies of parts of it; it is not a save by itself | mixed | confirmed |
| cartridge SRAM | 33e7 | 2 | signature | Save-area signature, value 007B. If this or its copy at 7424 is wrong, or the area checksum fails, the game rebuilds the save area with all slots empty at start-up | u16le | confirmed |
| cartridge SRAM | 33e9 | 2 | area checksum | Checksum of the whole save area: 16-bit sum of little-endian words over 33EB-741A, computed in 16-byte strides (1027 strides); carry dropped. Copy at 7426 | u16le sum16 | confirmed |
| cartridge SRAM | 33eb | 4 | suspend: money | Money (funds) at the moment of the battle save | u32le | confirmed |
| cartridge SRAM | 33ef | 4 | suspend: counter | Unknown 32-bit value saved next to money; 0 in these saves | u32le | unknown |
| cartridge SRAM | 33f3 | 2 | suspend: battle value A | Unknown battle-only value; 0 in these saves | u16le | unknown |
| cartridge SRAM | 33f5 | 2 | suspend: battle value B | Unknown battle-only value; 0 in these saves | u16le | unknown |
| cartridge SRAM | 33f7 | 2 | suspend: map index | Current map/stage number, 0-based (0 on the first map) | u16le | likely |
| cartridge SRAM | 33f9 | 2 | suspend: battle flags | Battle state flags (1000h in these saves); on resume the game ORs in flag 0400h; only the low 3 bits survive the post-battle cleanup | u16le bitflags | likely |
| cartridge SRAM | 33fb | 2 | suspend: map turn | Turns played on the current map, starting at 0 | u16le | confirmed |
| cartridge SRAM | 33fd | 32 | suspend: battle work block | Unknown battle-only block (RAM 08DC dump); only byte +0x13 (file 0x3410) is nonzero (=3) in these saves | bytes | unknown |
| cartridge SRAM | 341d | 1 | suspend: map cursor row | Map cursor row (Y), 0 at the top, +1 per step down | u8 | confirmed |
| cartridge SRAM | 341e | 1 | suspend: map cursor column | Map cursor column (X), 0 at the left, +1 per step right | u8 | confirmed |
| cartridge SRAM | 341f | 12 | suspend: battle values | Six unknown battle-only 16-bit values; zero in these saves | u16le x6 | unknown |
| cartridge SRAM | 342b | 2 | suspend: total turns | Total turns; the screen shows this value plus 1 | u16le | confirmed |
| cartridge SRAM | 342d | 32 | suspend: story progress | Story progress block (scene index, cleared-map bits, event flags); all zero in these saves (first map) | bytes | likely |
| cartridge SRAM | 344d | 16 | suspend: owner name | Console owner name in console name codes (0x0B-0x24 = A-Z, NUL padded); WONDERSWAN here | console name codes | confirmed |
| cartridge SRAM | 345d | 2 | suspend: owner birth year | Owner birth year from the console profile (0 here: profile fields empty) | u16le | likely |
| cartridge SRAM | 345f | 1 | suspend: owner birth month | Owner birth month from the console profile | u8 | likely |
| cartridge SRAM | 3460 | 1 | suspend: owner birth day | Owner birth day from the console profile | u8 | likely |
| cartridge SRAM | 3461 | 1 | suspend: owner sex | Owner sex from the console profile | u8 | likely |
| cartridge SRAM | 3462 | 1 | suspend: owner blood type | Owner blood type from the console profile | u8 | likely |
| cartridge SRAM | 3463 | 3132 | suspend: battle units | 54 on-map unit records of 58 bytes (status, position, HP, energy and other per-unit battle state) | records | confirmed |
| cartridge SRAM | 3463+00 | 1 | battle unit +00 status | Per-unit status flags (09h/20h/29h here; bit 0x20 flips when the unit acts; a destroyed unit has its record cleared) | u8 bitflags | guessed |
| cartridge SRAM | 3463+11 | 1 | battle unit +11 column | Unit map column (X) | u8 | likely |
| cartridge SRAM | 3463+12 | 1 | battle unit +12 row | Unit map row (Y) | u8 | likely |
| cartridge SRAM | 3463+13 | 2 | battle unit +13 HP | Unit current HP | u16le | confirmed |
| cartridge SRAM | 3463+15 | 2 | battle unit +15 energy | Unit current energy | u16le | confirmed |
| cartridge SRAM | 3463+17 | 2 | battle unit +17 max HP | Unit max HP | u16le | confirmed |
| cartridge SRAM | 3463+19 | 2 | battle unit +19 max energy | Unit max energy | u16le | confirmed |
| cartridge SRAM | 3463+36 | 1 | battle unit +36 action | Action counter (07->00 after the unit acts) | u8 | guessed |
| cartridge SRAM | 409f | 896 | suspend: battle objects | 64 map-object records of 14 bytes | records | confirmed |
| cartridge SRAM | 409f+02 | 2 | battle object +02 empty | FFFF marks an empty record | u16le | likely |
| cartridge SRAM | 409f+07 | 1 | battle object +07 counter | Counter that rises by 1 per saved turn (64->65, 65->66, 68->69) | u8 | guessed |
| cartridge SRAM | 441f | 2091 | suspend: unit table | 123 owned-unit (robot) records of 17 bytes | records | confirmed |
| cartridge SRAM | 441f+00 | 1 | unit +00 flags | bit0 = in the army (01 on 6 units; one more record holds 6B) | u8 bitflags | likely |
| cartridge SRAM | 441f+01 | 1 | unit +01 index | Record number (equals the record index on every used record) | u8 | confirmed |
| cartridge SRAM | 441f+02 | 1 | unit +02 type | Unit type id | u8 | likely |
| cartridge SRAM | 441f+03 | 3 | unit +03 upgrades | Upgrade levels, one nibble each (zero = unupgraded here) | nibbles | likely |
| cartridge SRAM | 441f+0a | 1 | unit +0A pilot | Assigned pilot (FF = none) | u8 | likely |
| cartridge SRAM | 441f+0b | 5 | unit +0B parts | Equipped parts (FF = none) | u8 x5 | likely |
| cartridge SRAM | 441f+10 | 1 | unit +10 group | Story-group mask (01 here) | u8 bitflags | likely |
| cartridge SRAM | 4c4a | 855 | suspend: pilot table | 95 pilot records of 9 bytes | records | confirmed |
| cartridge SRAM | 4c4a+00 | 1 | pilot +00 in army | In-army flag (08 on the 4 army pilots) | u8 | likely |
| cartridge SRAM | 4c4a+01 | 2 | pilot +01 unit | Unit ridden (FFFF = none here) | u16le | likely |
| cartridge SRAM | 4c4a+03 | 1 | pilot +03 id | Pilot id | u8 | likely |
| cartridge SRAM | 4c4a+04 | 2 | pilot +04 points | Pilot points (5500/7000/10000/10500 here) | u16le | likely |
| cartridge SRAM | 4c4a+08 | 1 | pilot +08 availability | Availability flags (01 here) | u8 | likely |
| cartridge SRAM | 4fa1 | 896 | suspend: word table | 448 16-bit values used as upgrade-level nibbles (each nibble capped at 10 when read) | u16le x448 | likely |
| cartridge SRAM | 5321 | 20 | suspend: item stock | 20 unknown small counters; zero here | u8 x20 | unknown |
| cartridge SRAM | 5335 | 136 | suspend: names | Six pilot/unit name strings in game text codes (FF-terminated; FE newline; FD substitution; F0+base = voiced kana; katakana 0x3D+gojuuon, 0xBD long vowel, 0xC0 =) | game text codes | confirmed |
| cartridge SRAM | 5335+00 | 27 | name: male unit | Male pilot unit name (default アルトアイゼン) | game text codes | confirmed |
| cartridge SRAM | 5335+1b | 27 | name: female unit | Female pilot unit name (default ヴァイスリッター) | game text codes | confirmed |
| cartridge SRAM | 5335+36 | 26 | name: male full | Male pilot full name (default キョウスケ=ナンブ) | game text codes | confirmed |
| cartridge SRAM | 5335+50 | 26 | name: female full | Female pilot full name (default エクセレン=ブロウニング) | game text codes | confirmed |
| cartridge SRAM | 5335+6a | 13 | name: male short | Male pilot nickname (default キョウスケ) | game text codes | confirmed |
| cartridge SRAM | 5335+77 | 17 | name: female short | Female pilot nickname (default エクセレン) | game text codes | confirmed |
| cartridge SRAM | 53bd | 1 | suspend: story group flags | Story-route / party-group flags (01 here) | u8 bitflags | likely |
| cartridge SRAM | 53be | 2 | suspend: marker | Battle save in use: 007B = valid, FFFF = empty. Continue on the title menu is only selectable when this is valid | u16le | confirmed |
| cartridge SRAM | 53c0 | 2 | suspend: checksum | Battle save checksum: 16-bit word sum over 33EB-53BA (509 16-byte strides; the last 3 data bytes are not covered) | u16le sum16 | confirmed |
| cartridge SRAM | 53c2 | 4 | Data 1: money | Money (funds) | u32le | likely |
| cartridge SRAM | 53c6 | 4 | Data 1: counter | Unknown 32-bit value saved next to money | u32le | unknown |
| cartridge SRAM | 53ca | 2 | Data 1: total turns | Total turns; the screen shows this value plus 1 | u16le | likely |
| cartridge SRAM | 53cc | 32 | Data 1: story progress | Story progress block (scene index, cleared-map bits, event flags) | bytes | likely |
| cartridge SRAM | 53ec | 16 | Data 1: owner name | Owner name from the console profile | console name codes | likely |
| cartridge SRAM | 53fc | 6 | Data 1: owner profile | Owner birth year (u16), month, day, sex, blood type from the console profile | u16le+u8 x4 | likely |
| cartridge SRAM | 5402 | 2091 | Data 1: unit table | 123 owned-unit records of 17 bytes (same layout as in the battle save) | records | likely |
| cartridge SRAM | 5c2d | 855 | Data 1: pilot table | 95 pilot records of 9 bytes (same layout as in the battle save) | records | likely |
| cartridge SRAM | 5f84 | 896 | Data 1: word table | 448 16-bit upgrade-nibble values (same as in the battle save) | u16le x448 | likely |
| cartridge SRAM | 6304 | 20 | Data 1: item stock | 20 unknown small counters | u8 x20 | unknown |
| cartridge SRAM | 6318 | 136 | Data 1: names | Six pilot/unit name strings (same layout as in the battle save) | game text codes | likely |
| cartridge SRAM | 63a0 | 1 | Data 1: story group flags | Story-route / party-group flags | u8 bitflags | likely |
| cartridge SRAM | 63a1 | 2 | Data 1: marker | Slot in use: 007B = saved, FFFF = empty | u16le | likely |
| cartridge SRAM | 63a3 | 2 | Data 1: checksum | 16-bit word sum over the first FD0h bytes of the slot (253 strides; last 0Fh data bytes not covered) | u16le sum16 | likely |
| cartridge SRAM | 63a5 | 4 | Data 2: money | Money (funds) | u32le | likely |
| cartridge SRAM | 63a9 | 4 | Data 2: counter | Unknown 32-bit value saved next to money | u32le | unknown |
| cartridge SRAM | 63ad | 2 | Data 2: total turns | Total turns; the screen shows this value plus 1 | u16le | likely |
| cartridge SRAM | 63af | 32 | Data 2: story progress | Story progress block (scene index, cleared-map bits, event flags) | bytes | likely |
| cartridge SRAM | 63cf | 16 | Data 2: owner name | Owner name from the console profile | console name codes | likely |
| cartridge SRAM | 63df | 6 | Data 2: owner profile | Owner birth year (u16), month, day, sex, blood type from the console profile | u16le+u8 x4 | likely |
| cartridge SRAM | 63e5 | 2091 | Data 2: unit table | 123 owned-unit records of 17 bytes (same layout as in the battle save) | records | likely |
| cartridge SRAM | 6c10 | 855 | Data 2: pilot table | 95 pilot records of 9 bytes (same layout as in the battle save) | records | likely |
| cartridge SRAM | 6f67 | 896 | Data 2: word table | 448 16-bit upgrade-nibble values (same as in the battle save) | u16le x448 | likely |
| cartridge SRAM | 72e7 | 20 | Data 2: item stock | 20 unknown small counters | u8 x20 | unknown |
| cartridge SRAM | 72fb | 136 | Data 2: names | Six pilot/unit name strings (same layout as in the battle save) | game text codes | likely |
| cartridge SRAM | 7383 | 1 | Data 2: story group flags | Story-route / party-group flags | u8 bitflags | likely |
| cartridge SRAM | 7384 | 2 | Data 2: marker | Slot in use: 007B = saved, FFFF = empty | u16le | likely |
| cartridge SRAM | 7386 | 2 | Data 2: checksum | 16-bit word sum over the first FD0h bytes of the slot (253 strides; last 0Fh data bytes not covered) | u16le sum16 | likely |
| cartridge SRAM | 7388 | 26 | clear record 1: name | Hero full name in game text codes, for transfer to the next part (never written in these states) | game text codes | likely |
| cartridge SRAM | 73a2 | 9 | clear record 1: turns and money | Packed carry-over summary: bits 0-9 total turns, bits 10-19 money in units of 5000 (last 5 bytes not traced) | bitfields | likely |
| cartridge SRAM | 73ab | 2 | clear record 1: marker | Record in use: 007B = written, FFFF = empty | u16le | likely |
| cartridge SRAM | 73ad | 2 | clear record 1: checksum | Plain 16-bit sum of the 17 little-endian words at the record start (last record byte not covered) | u16le sum16 | likely |
| cartridge SRAM | 73af | 26 | clear record 2: name | Hero full name in game text codes, for transfer to the next part (never written in these states) | game text codes | likely |
| cartridge SRAM | 73c9 | 9 | clear record 2: turns and money | Packed carry-over summary: bits 0-9 total turns, bits 10-19 money in units of 5000 (last 5 bytes not traced) | bitfields | likely |
| cartridge SRAM | 73d2 | 2 | clear record 2: marker | Record in use: 007B = written, FFFF = empty | u16le | likely |
| cartridge SRAM | 73d4 | 2 | clear record 2: checksum | Plain 16-bit sum of the 17 little-endian words at the record start (last record byte not covered) | u16le sum16 | likely |
| cartridge SRAM | 73d6 | 26 | clear record 3: name | Hero full name in game text codes, for transfer to the next part (never written in these states) | game text codes | likely |
| cartridge SRAM | 73f0 | 9 | clear record 3: turns and money | Packed carry-over summary: bits 0-9 total turns, bits 10-19 money in units of 5000 (last 5 bytes not traced) | bitfields | likely |
| cartridge SRAM | 73f9 | 2 | clear record 3: marker | Record in use: 007B = written, FFFF = empty | u16le | likely |
| cartridge SRAM | 73fb | 2 | clear record 3: checksum | Plain 16-bit sum of the 17 little-endian words at the record start (last record byte not covered) | u16le sum16 | likely |
| cartridge SRAM | 73fd | 26 | clear record 4: name | Hero full name in game text codes, for transfer to the next part (never written in these states) | game text codes | likely |
| cartridge SRAM | 7417 | 9 | clear record 4: turns and money | Packed carry-over summary: bits 0-9 total turns, bits 10-19 money in units of 5000 (last 5 bytes not traced) | bitfields | likely |
| cartridge SRAM | 7420 | 2 | clear record 4: marker | Record in use: 007B = written, FFFF = empty | u16le | likely |
| cartridge SRAM | 7422 | 2 | clear record 4: checksum | Plain 16-bit sum of the 17 little-endian words at the record start (last record byte not covered) | u16le sum16 | likely |
| cartridge SRAM | 7424 | 2 | signature copy | Second copy of the signature 007B | u16le | confirmed |
| cartridge SRAM | 7426 | 2 | area checksum copy | Second copy of the whole-area checksum; both copies must match each other and the recomputed sum | u16le | confirmed |
| cartridge SRAM | 7428 | 3032 | unused | Not used (zero) | - | likely |
| built-in EEPROM | 0000 | 128 | console profile | Console owner profile in internal memory (name at bytes 60-6F, birth year at 70-73, sex/blood at 74-75). The game only reads it; the snapshots for this title are all zero while the live profile held WONDERSWAN (proven by the save bytes; sibling trees keep the profile) | console words | likely |

## Saved fields (36)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| sram:33e7 | 2 | save_signature | code d000:af3c; 7b after boot | d000:af3c |
| sram:33e9 | 2 | save_area_sum | code d000:b0a6/c000:4d5a; recomputed on 302 saves | d000:a726,c000:4de2,d000:af3c |
| sram:33eb | 4 | susp_money | diff=screen funds; code d000:a726 &lt;- 0244 | d000:a726 |
| sram:33ef | 4 | susp_counter | code d000:a726 &lt;- 096b | d000:a726 |
| sram:33f3 | 2 | susp_battle_a | code d000:a4ac &lt;- 096f | d000:a4ac |
| sram:33f5 | 2 | susp_battle_b | code d000:a4ac &lt;- 0971 | d000:a4ac |
| sram:33f7 | 2 | susp_map_index | code d000:a4ac &lt;- 0248; 0248 indexes tables in d000:68b0/b736 | d000:a4ac |
| sram:33f9 | 2 | susp_battle_flags | code d000:a4ac &lt;- 024a; aa08 \|= 0400; f144 &= 7 | d000:a4ac |
| sram:33fb | 2 | susp_map_turn | diff 2->3 per turn; code d000:a4ac &lt;- 0242 | d000:a4ac |
| sram:33fd | 32 | susp_battle_work | code d000:a4ac &lt;- 08dc | d000:a4ac |
| sram:341d | 1 | susp_cursor_row | code d000:a4ac &lt;- 02fc; c000:1310/03d8 row math; vertical-walk diff | d000:a4ac |
| sram:341e | 1 | susp_cursor_col | code d000:a4ac &lt;- 02fb; c000:1310/03d8 column term; horizontal-walk diff | d000:a4ac |
| sram:341f | 12 | susp_battle_vals | code d000:a4ac &lt;- 0179-0184 | d000:a4ac |
| sram:342b | 2 | susp_total_turns | diff=screen-1; code d000:a726 &lt;- 0240 | d000:a726 |
| sram:342d | 32 | susp_story | code d000:a726 &lt;- 08fc | d000:a726 |
| sram:344d | 16 | susp_owner_name | WONDERSWAN bytes; code d000:a726 &lt;- 093b | d000:a726 |
| sram:345d | 6 | susp_owner_prof | code d000:a726 &lt;- 094b-0950 | d000:a726 |
| sram:3463 | 3132 | susp_battle_units | code d000:a4ac &lt;- sram 1515; equals live bytes; HP/EN proved by status screen | d000:a4ac |
| sram:409f | 896 | susp_battle_objs | code d000:a4ac &lt;- sram 2151; equals live bytes | d000:a4ac |
| sram:441f | 2091 | susp_units | code d000:a726 &lt;- sram 24d1; equals live bytes | d000:a726 |
| sram:4c4a | 855 | susp_pilots | code d000:a726 &lt;- sram 2cfc; equals live bytes | d000:a726 |
| sram:4fa1 | 896 | susp_words | code d000:a726 &lt;- sram 3053; nibble readers cap at 10 | d000:a726 |
| sram:5321 | 20 | susp_stock | code d000:a726 &lt;- sram 33d3 | d000:a726 |
| sram:5335 | 136 | susp_names | renderer f000:550c; ROM d000:b89c; decode==setup screens | d000:a726 |
| sram:53bd | 1 | susp_group | code d000:a726 &lt;- 0960 | d000:a726 |
| sram:53be | 2 | susp_marker | diff on save; code d000:b046; title-menu gate | d000:a726,d000:af3c |
| sram:53c0 | 2 | susp_sum | code d000:b0a6; recomputed on 3 battle saves | d000:a726,d000:af3c |
| sram:53c2 | 4063 | data1_body | code d000:a726 table d000:a43c; empty in all states | d000:a726 |
| sram:63a1 | 4 | data1_mark_sum | code d000:b046/b0a6; ffff in all states | d000:a726,d000:af3c |
| sram:63a5 | 4063 | data2_body | code d000:a726 table; empty in all states | d000:a726 |
| sram:7384 | 4 | data2_mark_sum | code d000:b046/b0a6; ffff in all states | d000:a726,d000:af3c |
| sram:7388 | 39 | clear1 | code c000:4de2 &lt;- 0f19/0926; readers 4e73/4e94 | c000:4de2,d000:af3c |
| sram:73af | 39 | clear2 | code c000:4de2; empty in all states | c000:4de2,d000:af3c |
| sram:73d6 | 39 | clear3 | code c000:4de2; empty in all states | c000:4de2,d000:af3c |
| sram:73fd | 39 | clear4 | code c000:4de2; empty in all states | c000:4de2,d000:af3c |
| sram:7424 | 4 | save_sig_sum_copy | code d000:af3c; recomputed on 302 saves | d000:a726,c000:4de2,d000:af3c |

## Game code that changes saved values (34)

| Address | Name | Updates |
|---|---|---|
| d000:a4ac | battle_save_write | battle-save head + unit/object tables,  then a726(0); area sum |
| d000:a726 | slot_body_write | slot AX body (0 suspend, 1 Data1, 2 Data2) + marker 7b + slot sum + area sum |
| d000:aa08 | battle_save_read | RAM battle vars + sram 1515/2151,  \|=0400 flags; then ac94(0) |
| d000:ac94 | slot_body_read | RAM/SRAM campaign vars of slot AX |
| d000:b0a6 | slot_or_area_sum | returns 16-bit stride word-sum |
| d000:b046 | slot_valid | returns 0 valid / FFFF invalid |
| d000:af3c | area_check_or_rebuild | validates sigs+sums; else rewrites defaults,  FFFF marks,  fresh area sums |
| c000:4de2 | clear_record_write | clear record AX body + marker + sum + area sum |
| c000:4d5a | clear_or_area_sum | returns 17-word record sum (AX&lt;4) or area stride sum |
| c000:4cf8 | clear_valid | returns 0 valid / FFFF invalid |
| c000:4e73 | clear_carry_turns | returns summary word & 3FFh |
| c000:4e94 | clear_carry_money | returns ((word@+1 >> 2) & 3FFh) * 5000 |
| d000:0563 | intermission_save_menu | Data slot save/load event flow |
| 5000:1831 | map_menu_save_call | calls a4ac on Save confirm (selection != 1) |
| d000:b27c | load_screen_list | lists Data 1/2 validity on the Load screen |
| d000:b2f2 | load_screen_detail | shows one slot money/turns or empty text |
| e000:title | title_menu | Start/Load/Continue/Transfer cursor + dispatch |
| c000:004e | map_start_init | 0242=0, 024a=0, 02fb=7, 02fc=4, 02ff=7, 0300=4 + map setup |
| c000:1310 | cursor_scroll_sync | 0268/026a scroll + 02ff/0300 on-screen cursor from 02fb/02fc |
| c000:03d8 | map_layer_render | tilemap addresses = width*026a+0268 |
| f000:8b5b | money_add | 0244 += amount (u32,  cap 9, 999, 999) |
| d000:9dd8 | newgame_profile_init | 093b/094b-0950 from console EEPROM (retry 16x,  default 0); zeroes money/turns/counters |
| d000:9ffe | eeprom_name_read | 16 name bytes (words 30-37) to DX buffer |
| d000:9518 | newgame_ram_reset | zeroes money/turns/counters/names/battle vals; 0960=1 |
| d000:b924 | newgame_defaults | 9dd8 + default names ROM b89c -> 0ec9/0ee4/0eff/0f33/RAM f19/f40; 0248=0 |
| d000:c9cb | newgame_carry_apply | 0240 = 047f & 3FFh (carried turns) + setup |
| e000:f144 | post_battle_cleanup | clears 08dc/08fc/0104-097b,  024a&=7,  then 004e+9518+af3c |
| f000:550c | text_render | draws game-text string (FF end,  FE newline,  FD-sub,  F0-pair) |
| f000:5204 | unit_work_ptr | ES:BP = 1000:(AX*3Ah+1515h),  SRAM bank 0 |
| f000:524a | units_ptr | ES:BP = 1000:((AX&FF)*11h+24d1h) |
| f000:527e | objs_ptr | ES:BP = 1000:((AX&FF)*0Eh+2151h) |
| f000:52aa | pilots_ptr | ES:BP = 1000:((AX&FF)*9+2cfch) |
| f000:52c2 | words_ptr | ES:BP = 1000:(AX*2+3053h) |
| f000:52d8 | stock_ptr | ES:BP = 1000:(AX+33d3h) |
