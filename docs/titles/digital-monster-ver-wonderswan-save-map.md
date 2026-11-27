---
id: digital-monster-ver-wonderswan-save-map
title: "Digital Monster Ver. WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/digital-monster-ver-wonderswan-save-map
---

# Digital Monster Ver. WonderSwan: save map

Part of [Digital Monster Ver. WonderSwan](/titles/digital-monster-ver-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digital-monster-ver-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digital-monster-ver-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digital-monster-ver-wonderswan/digital-monster-ver-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: record state +00 (field 21), 0 to 5, only with a later build (not released yet). Give it as `--value` `5`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (52 fields, 15 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 28671 | work memory | Game working memory and stack. Wiped to zero at every power-on, so nothing here survives a power cycle; not part of the save | - | confirmed |
| cartridge SRAM | 6FFF | 1 | padding | Byte just below the save block; never written by the save code, always 00 | u8 | likely |
| cartridge SRAM | 7000 | 1 | start marker | Start-of-block marker, always 02; the loader rejects the save if it is not 02 | u8 const 02 | confirmed |
| cartridge SRAM | 7001 | 2 | data length | Length of the data part, always 0x035a (858 bytes) | u16le | confirmed |
| cartridge SRAM | 7003 | 1 | clock ticks | Sub-second part of the in-game clock, 0-74 (one game second is 75 ticks) | u8 | confirmed |
| cartridge SRAM | 7004 | 1 | clock seconds | In-game clock seconds, 0-59 | u8 | confirmed |
| cartridge SRAM | 7005 | 1 | clock minutes | In-game clock minutes, 0-59; the verified save holds 28 and the game shows 12:29 after loading | u8 | confirmed |
| cartridge SRAM | 7006 | 1 | clock hours | In-game clock hours, 0-23; a new game starts at 12 | u8 | confirmed |
| cartridge SRAM | 7007 | 1 | clock speed | Ticks added per clock update (new game: 30); controls how fast the in-game clock runs | u8 | likely |
| cartridge SRAM | 7008 | 4 | battle counter A | Matches played counted when the result flag is clear (one half of the win/loss record; which half is open) | u32le | likely |
| cartridge SRAM | 700C | 4 | battle counter B | Matches played counted when the result flag is set (the other half of the win/loss record) | u32le | likely |
| cartridge SRAM | 7010 | 4 | hours played | In-game hours elapsed; raised each time the clock rolls to a new hour | u32le | confirmed |
| cartridge SRAM | 7014 | 1 | unknown | Cleared at a new game; no other use found | u8 | guessed |
| cartridge SRAM | 7015 | 1 | state flags | Bit flags tested in several places (value 0x1f checked, bits 0x08/0x10) | bitflags | likely |
| cartridge SRAM | 7016 | 5 | list A | Five one-byte ids, 0xFF = empty; refilled as a group from working memory | u8 x5 | likely |
| cartridge SRAM | 701B | 5 | list A levels | Five one-byte levels paired with list A (0-4); together with the menu position they select the reward-table row for money and items won | u8 x5 | likely |
| cartridge SRAM | 7020 | 2 | money | Money total, capped at 60000; a battle reward adds (table value + random) x 10 | u16le | likely |
| cartridge SRAM | 7022 | 30 | item list | Thirty one-byte item ids, 0xFF = empty slot; using an item consumes it back to 0xFF | u8 x30 | likely |
| cartridge SRAM | 7040 | 250 | records C | Ten records of 25 bytes: bytes 0-9 are 0xFF, bytes 10-18 are never written (zero only because power-on wipes memory), bytes 19-24 are 0xFF; meaning unknown | 10 x (10 ff, 9 zero, 6 ff) | guessed |
| cartridge SRAM | 713A | 10 | collection flags | Flags 0-79 as single bits, set with OR when things happen in the game; a record screen counts how many are set | bitflags | likely |
| cartridge SRAM | 7144 | 1 | flags 80-81 plus constant | Bits 0-1 are flags 80-81 (same collection as above); bits 2-7 are constant 1, so a new game shows 0xFC | bitflags + const | confirmed |
| cartridge SRAM | 7145 | 2 | record state +00 | Mode word, one per creature record (8 records, 0x43 bytes apart at 7145, 7188, 71cb, 720e, 7251, 7294, 72d7, 731a). 0 after new-game creation; the create routine defaults it to 8 and other creation modes set 0x6c | u16le | guessed |
| cartridge SRAM | 7147 | 8 | record +02 unknown | Four zero words at creation, per record | u16le x4 | guessed |
| cartridge SRAM | 714F | 2 | record +0A unknown | Word set to 1 at creation, per record | u16le | guessed |
| cartridge SRAM | 7151 | 1 | record +0C unknown | Zero at creation, per record | u8 | guessed |
| cartridge SRAM | 7152 | 1 | record +0D species | Creature kind number, used to index the 27-byte rows of the ROM species table (all 0 = starting kind), per record | u8 | likely |
| cartridge SRAM | 7153 | 8 | record +0E name | Up to 8 id bytes copied from species-table row bytes +3 onwards (0xFF in the table becomes 0; copying stops before the 2D 38 end mark), per record | bytes | likely |
| cartridge SRAM | 715B | 1 | record +16 marker | Always 0xFF after creation, per record | u8 const ff | likely |
| cartridge SRAM | 715C | 1 | record +17 unknown | Zero at creation, per record | u8 | guessed |
| cartridge SRAM | 715D | 1 | record +18 table value | Copied from species-table row byte +2 at creation (5 for the starting kind), per record | u8 | guessed |
| cartridge SRAM | 715E | 2 | record +19 unknown | Zero at creation, per record | u8 x2 | guessed |
| cartridge SRAM | 7160 | 1 | record +1B table value | Copied from species-table row byte +0xF at creation (5 for the starting kind), per record | u8 | guessed |
| cartridge SRAM | 7161 | 1 | record +1C birth hour | Clock hour when the record was created (12 in a new game), per record | u8 | confirmed |
| cartridge SRAM | 7162 | 1 | record +1D birth minute | Clock minute when the record was created, per record | u8 | confirmed |
| cartridge SRAM | 7163 | 3 | record +1E unknown | Zero at creation; the third byte is later read back and clamped to 99, per record | u8 x3 | guessed |
| cartridge SRAM | 7166 | 1 | record +21 table value | Copied from species-table row byte +0x10 at creation (1 for the starting kind), per record | u8 | guessed |
| cartridge SRAM | 7167 | 3 | record +22 stat 1 | Species-table row byte +0x11 plus a random 0-15, stored three times (current, maximum and base of one stat; starting kind: 24 + random), per record | u8 x3 | likely |
| cartridge SRAM | 716A | 1 | record +25 unknown | Zero at creation, per record | u8 | guessed |
| cartridge SRAM | 716B | 1 | record +26 timer | Set to 25 for kinds whose kind-class test returns 0, else 180, per record | u8 | guessed |
| cartridge SRAM | 716C | 5 | record +27 unknown | Zero at creation, per record | u8 x5 | guessed |
| cartridge SRAM | 7171 | 1 | record +2C constant | Set to 59 at creation, per record | u8 const 3b | likely |
| cartridge SRAM | 7172 | 2 | record +2D stat 2 | Species-table row byte +0x15 plus a random 0-15 (starting kind: 4 + random), per record | u16le | likely |
| cartridge SRAM | 7174 | 3 | record +2F unknown | Zero at creation (other creation modes set the first two to 0x14), per record | u8 x3 | guessed |
| cartridge SRAM | 7177 | 6 | record +32 unknown | Three zero words at creation, per record | u16le x3 | guessed |
| cartridge SRAM | 717D | 1 | record +38 table value | Copied from species-table row byte +0x16 at creation (0x14 for the starting kind), per record | u8 | guessed |
| cartridge SRAM | 717E | 6 | record +39 kind list | Kind number again followed by five 0xFF (empty) entries, per record | u8 x6 | guessed |
| cartridge SRAM | 7184 | 1 | record +3F group | Group from the kind (kind/14 for kinds below 0x38, 4 for 0x38-0x4b, else 5), per record | u8 | likely |
| cartridge SRAM | 7185 | 3 | record +40 unknown | Word and byte, zero at creation, per record | mixed | guessed |
| cartridge SRAM | 735D | 1 | end marker | End-of-block marker, always 03; the loader rejects the save if it is not 03 | u8 const 03 | confirmed |
| cartridge SRAM | 735E | 2 | checksum | CRC-16/KERMIT (reflected 0x1021, start 0) over the length field, the data and the end marker (7001-735d), stored low byte first | CRC16 (2 bytes) | confirmed |
| cartridge SRAM | 7360 | 858 | hourly backup copy | Second copy written by the hourly save with the same layout, starting at 735a, so its first 6 bytes overlap the main copy and are destroyed by the next main save. The loader never reads it (it checks the main copy twice), so it has no effect | same as main copy | confirmed |
| cartridge SRAM | 76BA | 2374 | unused | Never written by the game | - | confirmed |

## Saved fields (7)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x17000-17000 | 1 | save_stx | code d000:6713 writes, d000:6854 checks | save_block_write |
| SRAM window 0x17001-17002 | 2 | save_len | code d000:6713 writes, d000:6854 checks | save_block_write |
| SRAM window 0x17003-17144 | 322 | save_hdr | code d000:6713 copies from img_hdr; diffs | save_block_write |
| SRAM window 0x17145-1735c | 536 | save_records | code d000:6713 copies from img_records; diffs | save_block_write |
| SRAM window 0x1735d-1735d | 1 | save_etx | code d000:6713 writes, d000:6854 checks | save_block_write |
| SRAM window 0x1735e-1735f | 2 | save_crc | code d000:051e; recomputed on every save with a block | save_block_write |
| SRAM window 0x1735a-176b9 | 864 | save_backup | code f000:1c0c writes copy 1; d000:67ea never reads it; diff at hour rollover | save_block_write |

## Game code that changes saved values (32)

| Address | Name | Updates |
|---|---|---|
| d000:001a | reset | work RAM 10000-16ffe (wiped) |
| d000:26a8 | boot_load_game | img_hdr, work save vars, save_present |
| d000:4bd1 | new_game_init | creature_rec, clock, counters, hours, lists, money, records_c, flags |
| d000:44a4 | creature_record_create | creature_rec[n] |
| d000:4cff | save_pack_or_unpack | (AL=0) img + main save block;(AL=1) work vars |
| d000:4ddc | save_pack_stage | img_records[n] (0-7) or img_hdr head (8) |
| d000:6713 | save_block_write | save block (dl=0) or backup (dl=1) |
| d000:67ea | save_block_load | img_hdr, img_records |
| d000:6854 | save_block_verify | (none; returns 0/1/2/3) |
| d000:051e | crc16_game | (none; returns CRC) |
| d000:054a | crc16_step | (none; returns updated CRC) |
| d000:0376 | random_below | (none; returns 0..max-1) |
| f000:1b0d | clock_tick_and_autosave | clock, hours_played, image stages, main save (phase 9), backup (hour) |
| e000:013d | menu_save_exit | save block (two AL=0 paths) |
| e000:02b5 | menu_after_battle | list_a, later a save call |
| d000:400b | menu_or_event_save | save block |
| d000:e886 | menu_or_event_save2 | save block |
| f000:4819 | menu_or_event_save3 | save block |
| f000:536b | quick_save | save block |
| f000:cd6b | quick_save2 | save block |
| e000:c96a | add_money_reward | money (cap 60000); returns reward |
| e000:c80a | item_reward_pick | item id in DL; (caller stores to item list) |
| e000:c69e | item_use | item_list entry (consumed to ff) |
| e000:ba60 | battle_result_tally | cnt_battle_a or cnt_battle_b |
| f000:5f1e | record_screen | (none; display) |
| f000:4439 | flag_set | flag_bits (+1007 bits 0-1) |
| f000:452f | kind_class | (none; returns class 0-5) |
| f000:4591 | find_empty_record | (none; returns slot) |
| f000:db23 | far_memcpy | destination bytes |
| d000:04b6 | seg_memcpy | destination bytes |
| d000:2847 | main_loop_tick | main_counter++ |
| d000:b85a | flag_test_and_show | (none; display/tests) |
