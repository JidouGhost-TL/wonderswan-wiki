---
id: super-robot-taisen-compact-3-save-map
title: "Super Robot Taisen Compact 3 — Save map"
sidebar_label: "Save map"
slug: /titles/super-robot-taisen-compact-3-save-map
---

# Super Robot Taisen Compact 3: save map

Part of [Super Robot Taisen Compact 3](/titles/super-robot-taisen-compact-3#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/super-robot-taisen-compact-3/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/super-robot-taisen-compact-3/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/super-robot-taisen-compact-3/super-robot-taisen-compact-3.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: b_cursor_y (field 9), 20 to 21, only with a later build (not released yet). Give it as `--value` `21`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (113 fields, 16 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 0x2 | global magic | Marks the save memory as formatted: always 0x007B. Anything else and the game wipes and re-formats the memory at power-on. | u16le const 0x007B | confirmed |
| cartridge SRAM | 0002 | 0x2 | global checksum | Checksum over 0x0004-0x5533 (all four save files). Same value is kept twice (also at 0x5544); both copies must match each other and the sum, or the game re-formats. | u16le sum of 16-bit words | confirmed |
| cartridge SRAM | 0004 | 0x4 | b funds | In-battle save: the player's money. Capped at 9,999,999. Shown in the file list. | u32le | likely |
| cartridge SRAM | 0008 | 0x4 | b total earned | In-battle save: total money earned over the game (map earnings are added when a map ends). Capped at 9,999,999. | u32le | likely |
| cartridge SRAM | 000c | 0x4 | b funds at map start | In-battle save: money held when the current map began, used to compute the map's earnings. | u32le | likely |
| cartridge SRAM | 0010 | 0x2 | b stage | In-battle save: number of the map / scenario now being played. | u16le | guessed |
| cartridge SRAM | 0012 | 0x2 | b stage flags | In-battle save: map state word; the game sets bit 0x0400 in it when resuming. | u16le bitflags | guessed |
| cartridge SRAM | 0014 | 0x2 | b turn | In-battle save: turn number on the current map (counts from 0). | u16le | likely |
| cartridge SRAM | 0016 | 0x20 | b unknown 08f2 | In-battle save: battle state block (not identified). | bytes | guessed |
| cartridge SRAM | 0036 | 0x1 | b cursor y | In-battle save: map cursor row. | u8 | confirmed |
| cartridge SRAM | 0037 | 0x1 | b cursor x | In-battle save: map cursor column. | u8 | confirmed |
| cartridge SRAM | 0038 | 0xc | b unknown 08af | In-battle save: battle state values (not identified). | u8/u16le mix | guessed |
| cartridge SRAM | 0044 | 0x4 | b unknown 0268 | In-battle save: two words, values 0x16 and 0x10 (not identified). | 2x u16le | guessed |
| cartridge SRAM | 0048 | 0x1 | b view y | In-battle save: map view (scroll) row. | u8 | likely |
| cartridge SRAM | 0049 | 0x1 | b view x | In-battle save: map view (scroll) column. | u8 | likely |
| cartridge SRAM | 004a | 0x5 | b unknown 013c a | In-battle save: battle state values (not identified). | u8/u16le mix | guessed |
| cartridge SRAM | 004f | 0x1 (lo nibble) | b packed 29d1 | In-battle save: low 4 bits of the packed byte shared with 0x396b. | nibble | confirmed |
| cartridge SRAM | 004f | 0x1 (hi nibble) | b packed 396b | In-battle save: high 4 bits of the packed byte shared with 0x29d1. | nibble | confirmed |
| cartridge SRAM | 0050 | 0x10 | b unknown 013c b | In-battle save: battle state values (not identified). | u8/u16le mix | guessed |
| cartridge SRAM | 0060 | 0xc | b unknown 015f | In-battle save: battle state block (not identified). | bytes | guessed |
| cartridge SRAM | 006c | 0x2 | b total turns | In-battle save: total turns played over the whole game. | u16le | likely |
| cartridge SRAM | 006e | 0x20 | b unknown 0912 | In-battle save: block also kept in normal saves (not identified; all zeros in the natural save). | bytes | guessed |
| cartridge SRAM | 008e | 0x2 | b scenario | In-battle save: scenario number (kept in normal saves too). | u16le | guessed |
| cartridge SRAM | 0090 | 0xa2c | b map units | In-battle save: the units on the battle map, 42 records of 62 bytes (players and enemies; 13 used in the natural save). | 42 x 62-byte records | likely |
| cartridge SRAM | 0090+n*3e | 0x1 | unit flags | Unit status bits; bit 0x20 is set once the unit has acted this turn, low bits hold the side (0x00 player, 0x09 enemy). | bitflags | likely |
| cartridge SRAM | 0091+n*3e | 0x1 | unit usage | Record in use: 0x80/0x81 on the 13 placed units, 0x00 on empty slots. | bitflags | likely |
| cartridge SRAM | 0096+n*3e | 0x1 | unit template id | Unit template id (small numbers for player robots, 0xAx for enemy types). | u8 | likely |
| cartridge SRAM | 0098+n*3e | 0x1 | unit template copy | Unit template id again. | u8 | likely |
| cartridge SRAM | 0099+n*3e | 0x1 | unit pilot index | Index into the 72-record pilot table. | u8 | likely |
| cartridge SRAM | 009a+n*3e | 0x1 | unit link id | Roster/link id (0xFF on enemies). | u8 | guessed |
| cartridge SRAM | 009c+n*3e | 0x1 | unit phase | Phase/status byte: 0x01 during play;acted enemies read 0x00 and idle enemies 0xFF after a turn. | u8 | guessed |
| cartridge SRAM | 00a1+n*3e | 0x2 | unit position | Unit column then row on the map. | 2x u8 | confirmed |
| cartridge SRAM | 00a3+n*3e | 0x2 | unit hp | Unit hit points (current). | u16le | likely |
| cartridge SRAM | 00a5+n*3e | 0x1 | unit en | Unit energy (current), spent by attacks. | u8 | likely |
| cartridge SRAM | 00a7+n*3e | 0x2 | unit max hp | Unit maximum hit points (unchanged by damage). | u16le | likely |
| cartridge SRAM | 00a9+n*3e | 0x1 | unit max en | Unit maximum energy. | u8 | likely |
| cartridge SRAM | 00ae+n*3e | 0x8 | unit ammo | Per-weapon ammo counts (8 weapons; 0 = no such weapon). | 8x u8 | likely |
| cartridge SRAM | 00b6+n*3e | 0x1 | unit combat counter | Counter that rises in combat (experience-like). | u8 | guessed |
| cartridge SRAM | 00c1+n*3e | 0x1 | unit turn order | Action order on the map (players 1-6, then enemies). | u8 | likely |
| cartridge SRAM | 00c2+n*3e | 0x4 | unit wave | Nonzero only on the idle second enemy group (not identified). | bytes | guessed |
| cartridge SRAM | 00c6+n*3e | 0x2 | unit last opp | Two bytes that change after combat (0xFF,0xFF at rest). | bytes | guessed |
| cartridge SRAM | 00c9+n*3e | 0x2 | unit side | Side, twice: 0x01,0x01 = player, 0x02,0x02 = enemy. | 2x u8 | likely |
| cartridge SRAM | 0090+n*3e (rest) | - | unit other | Other per-unit bytes (not identified). | bytes | guessed |
| cartridge SRAM | 0abc | 0x948 | b map pilots | In-battle save: pilot state for the map, 72 records of 33 bytes. | 72 x 33-byte records | likely |
| cartridge SRAM | 0ac0+n*21 | 0x1 | pilot exp | Pilot experience-like counter (rises after combat). | u8 | guessed |
| cartridge SRAM | 0ac3+n*21 | 0x1 | pilot morale | Pilot morale (starts at 100, rises in combat). | u8 | likely |
| cartridge SRAM | 1404 | 0x578 | b roster a | Persistent roster table, 70 records of 20 bytes (likely the robot list). | 70 x 20-byte records | guessed |
| cartridge SRAM | 1404+n*14 | 0x1 | roster a present | Record joined flag (0x01 on the first records). | u8 | guessed |
| cartridge SRAM | 1405+n*14 | 0x1 | roster a index | Own record index. | u8 | guessed |
| cartridge SRAM | 197c | 0x992 | b roster b | Persistent roster table, 70 records of 35 bytes (likely the pilot list). | 70 x 35-byte records | guessed |
| cartridge SRAM | 197c+n*23 | 0x1 | roster b tag | Record tag (0x08). | u8 | guessed |
| cartridge SRAM | 197d+n*23 | 0x1 | roster b index | Record index. | u8 | guessed |
| cartridge SRAM | 230e | 0x22d | b map data | In-battle save only: 557 bytes of map state read one byte at a time through a lookup routine. | bytes | guessed |
| cartridge SRAM | 253b | 0x1c | b unknown f5a1 | 28 bytes read through a lookup routine (not identified); kept in normal saves too. Refreshed from RAM 0x394c at map end. | bytes | guessed |
| cartridge SRAM | 2557 | 0x1b | b mech name | Name of the hero's robot (default ヤルダバオト). | game charset, 0xFF-terminated | confirmed |
| cartridge SRAM | 2572 | 0x1a | b hero name | Hero's full name (default フォルカ=アルバーク). Katakana byte = 0x3D + gojuon index; 0xF0 = voiced mark on the next kana, 0xBD = ー, 0xC0 = '='. | game charset, 0xFF-terminated | confirmed |
| cartridge SRAM | 258c | 0xd | b hero nickname | Hero's nickname (default フォルカ). | game charset, 0xFF-terminated | confirmed |
| cartridge SRAM | 2599 | 0x3 | b unknown 0963 | Three single bytes kept in normal saves too (not identified). | 3x u8 | guessed |
| cartridge SRAM | 259c | 0x93 | b unknown 2371 | In-battle save: battle state block (mostly 0xFF lists; not identified). | bytes | guessed |
| cartridge SRAM | 262f | 0x1 | b byte 3944 | In-battle save: byte copied from RAM 0x3944 (not identified). | u8 | guessed |
| cartridge SRAM | 2630 | 0x1 | b byte 39a8 | In-battle save: byte copied from RAM 0x39a8 (not identified). | u8 | guessed |
| cartridge SRAM | 2631 | 0x3 | b bytes 0251 | In-battle save: three bytes copied from RAM 0x0251-0x0253 (not identified). | 3x u8 | guessed |
| cartridge SRAM | 2634 | 0x1b | b unknown 394c | In-battle save: 27 bytes (not identified). The last 11 bytes fall outside the file checksum. | bytes | guessed |
| cartridge SRAM | 264f | 0x2 | b magic | In-battle save present: 0x007B; 0xFFFF = no in-battle save. | u16le | confirmed |
| cartridge SRAM | 2651 | 0x2 | b checksum | In-battle save checksum: 16-bit sum of the words at 0x0004-0x2643. | u16le sum16 | confirmed |
| cartridge SRAM | 2653 | 0x4 | f1 funds | First normal save: money. | u32le | likely |
| cartridge SRAM | 2657 | 0x4 | f1 total earned | First normal save: total money earned. | u32le | likely |
| cartridge SRAM | 265b | 0x2 | f1 total turns | First normal save: total turns played. | u16le | likely |
| cartridge SRAM | 265d | 0x20 | f1 unknown 0912 | First normal save: 32-byte block (not identified). | bytes | guessed |
| cartridge SRAM | 267d | 0x2 | f1 scenario | First normal save: scenario number. | u16le | guessed |
| cartridge SRAM | 267f | 0x578 | f1 roster a | First normal save: roster table, 70 x 20 bytes (likely robots). | 70 x 20-byte records | guessed |
| cartridge SRAM | 2bf7 | 0x992 | f1 roster b | First normal save: roster table, 70 x 35 bytes (likely pilots). | 70 x 35-byte records | guessed |
| cartridge SRAM | 3589 | 0x1c | f1 unknown f5a1 | First normal save: 28 bytes (not identified). | bytes | guessed |
| cartridge SRAM | 35a5 | 0x42 | f1 names | First normal save: robot name, hero full name, hero nickname (same layout as 0x2557). | game charset | likely |
| cartridge SRAM | 35e7 | 0x3 | f1 unknown 0963 | First normal save: three single bytes (not identified). | 3x u8 | guessed |
| cartridge SRAM | 35ea | 0xa | f1 unused | First normal save: 10 bytes the save routine never writes. | - | likely |
| cartridge SRAM | 35f4 | 0x2 | f1 magic | First normal save present: 0x007B; 0xFFFF = empty (shown as no-data text). | u16le | likely |
| cartridge SRAM | 35f6 | 0x2 | f1 checksum | First normal save checksum: 16-bit sum of words over the file's first 0xFA0 bytes. | u16le sum16 | likely |
| cartridge SRAM | 35f8 | 0x4 | f2 funds | Second normal save: money. | u32le | likely |
| cartridge SRAM | 35fc | 0x4 | f2 total earned | Second normal save: total money earned. | u32le | likely |
| cartridge SRAM | 3600 | 0x2 | f2 total turns | Second normal save: total turns played. | u16le | likely |
| cartridge SRAM | 3602 | 0x20 | f2 unknown 0912 | Second normal save: 32-byte block (not identified). | bytes | guessed |
| cartridge SRAM | 3622 | 0x2 | f2 scenario | Second normal save: scenario number. | u16le | guessed |
| cartridge SRAM | 3624 | 0x578 | f2 roster a | Second normal save: roster table, 70 x 20 bytes (likely robots). | 70 x 20-byte records | guessed |
| cartridge SRAM | 3b9c | 0x992 | f2 roster b | Second normal save: roster table, 70 x 35 bytes (likely pilots). | 70 x 35-byte records | guessed |
| cartridge SRAM | 452e | 0x1c | f2 unknown f5a1 | Second normal save: 28 bytes (not identified). | bytes | guessed |
| cartridge SRAM | 454a | 0x42 | f2 names | Second normal save: robot name, hero full name, hero nickname (same layout as 0x2557). | game charset | likely |
| cartridge SRAM | 458c | 0x3 | f2 unknown 0963 | Second normal save: three single bytes (not identified). | 3x u8 | guessed |
| cartridge SRAM | 458f | 0xa | f2 unused | Second normal save: 10 bytes the save routine never writes. | - | likely |
| cartridge SRAM | 4599 | 0x2 | f2 magic | Second normal save present: 0x007B; 0xFFFF = empty (shown as no-data text). | u16le | likely |
| cartridge SRAM | 459b | 0x2 | f2 checksum | Second normal save checksum: 16-bit sum of words over the file's first 0xFA0 bytes. | u16le sum16 | likely |
| cartridge SRAM | 459d | 0x4 | f3 funds | Third normal save: money. | u32le | likely |
| cartridge SRAM | 45a1 | 0x4 | f3 total earned | Third normal save: total money earned. | u32le | likely |
| cartridge SRAM | 45a5 | 0x2 | f3 total turns | Third normal save: total turns played. | u16le | likely |
| cartridge SRAM | 45a7 | 0x20 | f3 unknown 0912 | Third normal save: 32-byte block (not identified). | bytes | guessed |
| cartridge SRAM | 45c7 | 0x2 | f3 scenario | Third normal save: scenario number. | u16le | guessed |
| cartridge SRAM | 45c9 | 0x578 | f3 roster a | Third normal save: roster table, 70 x 20 bytes (likely robots). | 70 x 20-byte records | guessed |
| cartridge SRAM | 4b41 | 0x992 | f3 roster b | Third normal save: roster table, 70 x 35 bytes (likely pilots). | 70 x 35-byte records | guessed |
| cartridge SRAM | 54d3 | 0x1c | f3 unknown f5a1 | Third normal save: 28 bytes (not identified). | bytes | guessed |
| cartridge SRAM | 54ef | 0x42 | f3 names | Third normal save: robot name, hero full name, hero nickname (same layout as 0x2557). | game charset | likely |
| cartridge SRAM | 5531 | 0x3 | f3 unknown 0963 | Third normal save: three single bytes (not identified). | 3x u8 | guessed |
| cartridge SRAM | 5534 | 0xa | f3 unused | Third normal save: 10 bytes the save routine never writes. | - | likely |
| cartridge SRAM | 553e | 0x2 | f3 magic | Third normal save present: 0x007B; 0xFFFF = empty (shown as no-data text). | u16le | likely |
| cartridge SRAM | 5540 | 0x2 | f3 checksum | Third normal save checksum: 16-bit sum of words over the file's first 0xFA0 bytes. | u16le sum16 | likely |
| cartridge SRAM | 5542 | 0x2 | global magic copy | Second copy of the format marker 0x007B. | u16le | confirmed |
| cartridge SRAM | 5544 | 0x2 | global checksum copy | Second copy of the global checksum (must equal 0x0002). | u16le | confirmed |
| cartridge SRAM | 5546 | 0x10 | b extra 39b1 | Part of the in-battle save kept outside every checksum: 16 bytes (not identified; zeros in the natural save). | 8x u16le | guessed |
| cartridge SRAM | 5556 | 0xb | b extra 08bb | Part of the in-battle save kept outside every checksum: one byte and five words (not identified; first word 0x00DB in the natural save). | u8 + 5x u16le | guessed |
| cartridge SRAM | 5561 | 0x4c9 | work 5561 | Not save data: scratch area the game rewrites during play (no save made). | - | likely |
| cartridge SRAM | 5a2a | 0x200 | flags 5a2a | 512 bytes filled with 0xFF when the memory is first formatted; a few bits cleared later; also changes without saving. Not part of any save file. | bitflags? | guessed |
| cartridge SRAM | 5c2a | 0x42 | live names | Live copy of the robot name, hero name and nickname, written straight here by the hero setup screen; each save copies it into the file. | game charset | confirmed |
| cartridge SRAM | 5c6c | 0x2394 | work 5c6c | Not save data: scratch area (changes without saving). | - | likely |
| built-in EEPROM | 0000 | 0x800 | console eeprom | Console internal EEPROM: not used by this game's saves (identical to blank in every state). | - | confirmed |

## Saved fields (6)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-10001 | 2 | sram_global_magic | code d000:d04f/d051, d000:cff0 | d000:cff6 (format) |
| SRAM window 0x10002-10003 | 2 | sram_global_sum | recomputed on all 129 images | d000:cae3,d000:d063 |
| SRAM window 0x10004-12652 | 9807 | sram_battle_file | code b000:c010 + d000:c8f2(0); natural-save diffs; recomputed | b000:c010,d000:c8f2 |
| SRAM window 0x12653-1553f | 3*0xfa5 | sram_files_1_3 | code d000:c8f2 tables d000:c860-c8cf | d000:c8f2 via d000:0411 |
| SRAM window 0x15546-15560 | 27 | sram_battle_extra | code b000:c22c-c28e / d000:cd23-cd88; boot-time reads with natural save | b000:c010 |
| SRAM window 0x15c2a-15c6b | 66 | sram_live_names | diff before/after hero setup screen | hero setup screen |

## Game code that changes saved values (21)

| Address | Name | Updates |
|---|---|---|
| d000:c8f2 | save_write_file | sram file ax (0..3): funds, total_earned, total_turns, 0912, scenario, rosters, names, 0963..; then file sum + magic + global sum |
| b000:c010 | save_battle_file | sram 0x0010-0x0063,  0x0090-0x1403,  0x259c-0x2650,  0x5546-0x5560; then calls d000:c8f2(0) |
| d000:0411 | save_menu_confirm | calls d000:c8f2([0936]+1) |
| d000:d10a | file_checksum | returns sum16 over 16-byte passes |
| d000:cfd2 | sram_check_or_format | checks global magic+sum,  else re-inits all files from RAM then writes 0xFFFF markers |
| d000:d0aa | file_is_valid | returns 0 valid / 0xFFFF invalid |
| d000:ce04 | load_file | RAM 0244, 096e, 0240, 0912, 29be, 2a2e, 2fa6, SRAM 5c2a names |
| d000:caf2 | load_battle_file | RAM 0248, 024a(\|0x400), 0242, 08xx, 394c, 39b1, 08bb-08c5, e000, ea2c,  then d000:ce04(0) |
| d000:a74c | roster_a_post_load | unknown per-record fixup after each roster_a record load |
| f000:d550 | turn_advance | RAM 0242 (+1),  0240 (+1) |
| f000:8d32 | funds_add | RAM 0244 = BX:AX + funds (capped 0x98967F); returns new funds in CX:DX,  gain in BX:AX |
| d000:676c | funds_spend | RAM 0244 -= DX:CX (32-bit) |
| f000:d640 | map_end_earnings | RAM 096e += 0244-0972 (capped 0x98967F); also copies 394c->f5a1,  swaps stage/scenario |
| f000:b443 | scenario_enter | 29be housekeeping: 3944=old 29be,  29be=0248 |
| f000:d6e6 | stage_scenario_swap | 0248=29be,  29be=3944; copies 0x1c bytes 394c->f5a1 |
| d000:d37c | file_list_entry | screen: funds u32 as digits,  or no-data text when invalid |
| b000:3e44 | ram_index_f374 | BP = AX + 0xf374 (byte indexer) |
| b000:3e5a | ram_index_f5a1 | BP = AX + 0xf5a1 (byte indexer) |
| b000:9b1b | battle_menu_after_save | calls b000:c010 then sets state bytes (036d=0xFF,  2929/2921/292a=0,  293c=1) |
| b000:cb27 | battle_save_alt_path | calls b000:c010 then sets 29c5=0x10 |
| c000:50bc | map_turn_store | RAM 0242 = param |
