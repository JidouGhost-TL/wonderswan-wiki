---
id: hanjuku-hero-aa-sekai-yo-hanjuku-nare-save-map
title: "Hanjuku Hero: Aa, Sekai yo Hanjuku Nare...!! — Save map"
sidebar_label: "Save map"
slug: /titles/hanjuku-hero-aa-sekai-yo-hanjuku-nare-save-map
---

# Hanjuku Hero: Aa, Sekai yo Hanjuku Nare...!!: save map

Part of [Hanjuku Hero: Aa, Sekai yo Hanjuku Nare...!!](/titles/hanjuku-hero-aa-sekai-yo-hanjuku-nare#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/hanjuku-hero-aa-sekai-yo-hanjuku-nare/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/hanjuku-hero-aa-sekai-yo-hanjuku-nare/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/hanjuku-hero-aa-sekai-yo-hanjuku-nare/hanjuku-hero-aa-sekai-yo-hanjuku-nare.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: resume_flag (field 51), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (69 fields, 26 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | da0 | work area | Scratch memory the game uses while running (map and screen buffers); rewritten constantly during play, not part of any save file | bytes | likely |
| cartridge SRAM | 0da0 | 260 | unused 0da0 | Never written in any observed state | - | likely |
| cartridge SRAM | 1000 | 20 | signature 1 | Format signature text '01-11-27 V1.50 BANDAI / STING '. If it (or the second copy) does not match, the whole save area 0x1000-0x792C is erased and the signatures rewritten | ascii | confirmed |
| cartridge SRAM | 1020 | 1 | last slot | Number of the slot used for the last save or load (0 = file 1 .. 4 = file 5); the file list opens on this slot | u8 | confirmed |
| cartridge SRAM | 1021 | a | slot checksums | One checksum per file (5 x 16-bit): sum of all 0xA80 bytes of that file's block | u16le x5 | confirmed |
| cartridge SRAM | 102b | 1 | slot status | File status byte. 0 = empty; 1 = alternate save kind (written by the 4000:b962 menu path; loading it with a nonzero chapter takes a special branch at 4000:b69e); 2 = normal save (map menu 4000:615a); bit 0x10 = damaged (set when both copies fail the checksum) | u8 bitflags | confirmed |
| cartridge SRAM | 102c | 1 | scenario | Chapter id counted from 0; 0 shows as chapter 1 (だい1わ) in the file list. Used as an index into ROM data tables; scenario 3/5/11 get multi-phase setup | u8 | confirmed |
| cartridge SRAM | 102d | 1 | unknown cc4f | Unknown campaign byte (compared with 3 by 4000:44e5) | u8 | guessed |
| cartridge SRAM | 102e | 1 | year | Year of the campaign (1 = year 1) | u8 | confirmed |
| cartridge SRAM | 102f | 1 | month | Month counted from 0 (3 = 4th month) | u8 | confirmed |
| cartridge SRAM | 1030 | 2 | cc52 cc53 | Two unknown campaign bytes; both change after one month (0x21->0xBE, 0x03->0x00) | u8 x2 | unknown |
| cartridge SRAM | 1032 | 1 | cc54 | Unknown campaign byte, kept across a chapter retry via the checkpoint (0x02 -> 0x04 after a month) | u8 | guessed |
| cartridge SRAM | 1033 | 7 | cc55 cc5b | Unknown campaign bytes; several change after one month | bytes | unknown |
| cartridge SRAM | 103a | 1 | cc5c | Unknown (0x04 in the save; forced to 0xFF by the chapter-retry setup) | u8 | guessed |
| cartridge SRAM | 103b | 2 | cc5d cc5e | Two zero bytes | u8 x2 | unknown |
| cartridge SRAM | 103d | 1 | cc5f | Unknown (0xE1) | u8 | unknown |
| cartridge SRAM | 103e | 4 | cc60 cc63 | Two 16-bit values, cleared when the CONTINUE screen opens; 0 in every save | u16le x2 | likely |
| cartridge SRAM | 1042 | 4 | cc64 cc67 | Four zero bytes | bytes | unknown |
| cartridge SRAM | 1046 | 8 | cc68 cc6f | Two coordinate pairs (592,752 and 736,856), same scale as unit map coordinates; probably map cursor or marker positions | u16le x4 | guessed |
| cartridge SRAM | 104e | 2 | cc70 cc71 | Unknown (0x01 0x00; first byte -> 3 after a month) | u8 x2 | unknown |
| cartridge SRAM | 1050 | 2 | cc72 | Unknown 16-bit value (150) | u16le | unknown |
| cartridge SRAM | 1052 | 2 | cc74 | Unknown 16-bit value (912) | u16le | unknown |
| cartridge SRAM | 1054 | 1 | cc76 | Unknown (0x02 -> 1 after a month) | u8 | unknown |
| cartridge SRAM | 1055 | 3 | ckpt year month | Checkpoint copies of year, month and cc54 for a chapter retry (all zero = never stored in this playthrough) | u8 x3 | confirmed |
| cartridge SRAM | 1058 | 3 | cc7a cc7c | Unknown campaign bytes (0x08 0x3F 0x00) | bytes | unknown |
| cartridge SRAM | 105b | 10 | player name | Player (lord) name, 8 full-width characters | shift-jis x8 | confirmed |
| cartridge SRAM | 106b | 2 | gold | Money (G) | u16le | confirmed |
| cartridge SRAM | 106d | 2 | unknown cc9a | Unknown 16-bit value; new game sets 50, saved value 38 | u16le | guessed |
| cartridge SRAM | 106f | 2 | unknown cc9c | Unknown 16-bit value; new game sets 0, became 1 after one month | u16le | guessed |
| cartridge SRAM | 1071 | 2 | cc9e castle income | Total castle income: sum over player-owned castles of a per-castle value from the chapter table (22) | u16le | confirmed |
| cartridge SRAM | 1073 | 2 | cca0 unit cost | Total unit cost: sum over all units of a per-type value from a ROM table (8) | u16le | confirmed |
| cartridge SRAM | 1075 | 1 | cca2 castles | Number of player-owned castles (1) | u8 | confirmed |
| cartridge SRAM | 1076 | 1 | cca3 units | Number of units (4) | u8 | confirmed |
| cartridge SRAM | 1077 | 1 | cca4 flagged | Number of units with flag byte +0xE set (4) | u8 | confirmed |
| cartridge SRAM | 1078 | 1 | cca5 index | Unknown table index (new game 0); selects the cca7 stat from a ROM table | u8 | guessed |
| cartridge SRAM | 1079 | 1 | cca6 pad | Zero byte, probably padding | u8 | unknown |
| cartridge SRAM | 107a | 2 | cca7 rom stat | Statistic looked up from a ROM table by cca5 (50) | u16le | likely |
| cartridge SRAM | 107c | 2 | cca9 list sum | Sum of the 32 officer-list bytes below (8) | u16le | confirmed |
| cartridge SRAM | 107e | 20 | ccab list | 32 per-officer byte values ([2,2,2,2,0...]); kept across a chapter retry | u8 x32 | guessed |
| cartridge SRAM | 109e | 21 | cccb zero | 33 zero bytes (cleared by the chapter-retry setup) | bytes | unknown |
| cartridge SRAM | 10bf | 10 | ccec zero | 16 zero bytes | bytes | unknown |
| cartridge SRAM | 10cf | 8 | ccfc cd02 | Four scenario key values from the scenario setup (FFFF, 3, 0, 0 in chapter 1) | u16le x4 | likely |
| cartridge SRAM | 10d7 | a | cd04 zero | 10 zero bytes | bytes | unknown |
| cartridge SRAM | 10e1 | 20 | cd0e roster | Officer roster, 32 entries (0xFF = empty); non-empty entries are rebuilt on a chapter retry | u8 x32 | likely |
| cartridge SRAM | 1101 | 20 | cd2e roster copy | Checkpoint copy of the roster above (all zero = never stored) | u8 x32 | confirmed |
| cartridge SRAM | 1121 | 16 | cd4e zero | 22 zero bytes (cleared by the chapter-retry setup) | bytes | unknown |
| cartridge SRAM | 1137 | 7 | cd64 checkpoint | Checkpoint copies of gold, cc9a, cc9c and cca5 (all zero = never stored) | u16le,u16le,u16le,u8 | confirmed |
| cartridge SRAM | 113e | 20 | cd6b list copy | Checkpoint copy of the 32 officer-list bytes (all zero = never stored) | u8 x32 | confirmed |
| cartridge SRAM | 115e | 5 | cd8b scenario copy | Checkpoint copy of the first two scenario key values (FFFF, 3) | u16le x2 + byte | confirmed |
| cartridge SRAM | 1163 | 8 | cd90 zero | 8 zero bytes | bytes | unknown |
| cartridge SRAM | 116b | 400 | table d000 | 32 unit records of 32 bytes (first byte 0xFF = empty). Used records hold a type id, map coordinates (X at +8, Y at +10 as 16-bit), flag bytes at +0xE/+0x12, and a stationed-castle index at +0x16; 4 in use | records 32x0x20 | likely |
| cartridge SRAM | 156b | 440 | table d400 | 34 general records of 32 bytes (first byte = id, 0xFF = empty). Records gain map coordinates month to month and a new record appeared after a month; 8 in use | records 34x0x20 | guessed |
| cartridge SRAM | 19ab | 100 | table d840 | 16 castle records of 16 bytes: owner side at +0 (1 = player), best garrisoned unit type/rating at +4/+5, monthly countdown at +0xD (ticks down by 1 each month except the player's first castle) | records 16x0x10 | likely |
| cartridge SRAM | 1aab | a80 | file 2 | File 2, same layout as file 1 | as file 1 | confirmed |
| cartridge SRAM | 252b | a80 | file 3 | File 3, same layout as file 1 | as file 1 | confirmed |
| cartridge SRAM | 2fab | a80 | file 4 | File 4, same layout as file 1 | as file 1 | confirmed |
| cartridge SRAM | 3a2b | a80 | file 5 | File 5, same layout as file 1 | as file 1 | confirmed |
| cartridge SRAM | 44a0 | b | backup header gap | Gap in front of the backup copy (the header is not backed up); never written | - | likely |
| cartridge SRAM | 44ab | 3480 | backup files | Backup copy of all five files (each file's copy sits 0x3480 bytes after it). It has no checksums of its own: when CONTINUE is opened, a file whose checksum fails is restored from this copy and checked again | as files 1-5 | confirmed |
| cartridge SRAM | 7920 | b | unused 7920 | Never written in any observed state | - | likely |
| cartridge SRAM | 792b | 1 | resume flag | Story resume flag: set to 1 by an event-script opcode, tested when the title screen is built, cleared when no file is in use. 0 in every save observed (CONTINUE still works with 0) | u8 | likely |
| cartridge SRAM | 792c | 1 | unknown 792c | Unknown; only cleared by the format wipe | u8 | unknown |
| cartridge SRAM | 792d | 2 | live flags | Running flag word (0x8000 set at start-up, bits set and cleared during play); not part of a file | u16le bitflags | likely |
| cartridge SRAM | 792f | 1 | live counter 792f | Running counter, 0 in every save; ticks 1..4 then wraps and advances 0x7930 | u8 | likely |
| cartridge SRAM | 7930 | 1 | live counter 7930 | Running counter mod 4, 0 in every save; the chapter-month setter reads it as a table index | u8 | likely |
| cartridge SRAM | 7931 | 2 | carried 7931 | A 16-bit value kept across boots (copied to RAM 0x014C at start-up, 0 in every save) | u16le | likely |
| cartridge SRAM | 7933 | 69d | unused 7933 | Never written in any observed state | - | likely |
| cartridge SRAM | 7fd0 | 20 | signature 2 | Second copy of the format signature | ascii | confirmed |
| cartridge SRAM | 7ff0 | 10 | unused 7ff0 | Never written | - | likely |

## Saved fields (20)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-1003f | 64 | sram_0000 | - | 3 |
| SRAM window 0x10040-10041 | 2 | sram_0040 | - | 3 |
| SRAM window 0x10042-10a3f | 2558 | sram_0042 | - | 4 |
| SRAM window 0x11000-1101f | 32 | sram_1000 | - | 2 |
| SRAM window 0x1792b | 1 | sram_792b | - | 2 |
| SRAM window 0x1792c | 1 | sram_792c | - | 1 |
| SRAM window 0x1792d-1792e | 2 | sram_792d | - | 6 |
| SRAM window 0x1792f | 1 | sram_792f | - | 2 |
| SRAM window 0x17930 | 1 | sram_7930 | - | 3 |
| SRAM window 0x17931-17932 | 2 | sram_7931 | - | 1 |
| SRAM window 0x17fd0-17fef | 32 | sram_7fd0 | - | 1 |
| SRAM window 0x11020 | 1 | sram_last_file | code 4000:c148, 4000:c1c8 write; 2000:d6ba reads; diff test saves | 4000:c13a,4000:c1bd |
| SRAM window 0x11021-1102a | 10 | sram_file_checksums | recomputed on test saves; code 4000:c1a4 | 4000:c13a |
| 1102b+a80*n | 1 | sram_file_status | code 4000:c153, c108; c261 test | 4000:c13a,4000:c0c0 |
| SRAM window 0x1102c-1105a | 47 | sram_file_campaign_a | code 4000:c160 MOVSB from cc4e | 4000:c13a |
| SRAM window 0x1105b-1116a | 272 | sram_file_campaign_b | code 4000:c16d MOVSB from cc88 | 4000:c13a |
| SRAM window 0x1116b-119aa | 2112 | sram_file_tables | code 4000:c17b MOVSB from d000 | 4000:c13a |
| SRAM window 0x119ab-11aaa | 256 | sram_file_castles | code 4000:c189 MOVSB from d840 | 4000:c13a |
| SRAM window 0x144ab-1791f | 13428 | sram_backup_files | code 4000:c1b6 (save), 4000:c0fa (restore) | 4000:c13a |
| SRAM window 0x1792b | 1 | resume_flag | code c275/c282 + callers 022c95/022d9e/4000:006a, cleared c26b | 2000:a705,4000:c250 |

## Game code that changes saved values (38)

| Address | Name | Updates |
|---|---|---|
| - | write_sram_0000_etc *(guessed)* | sram_0000, sram_0040, sram_0042 |
| 4000:1ec0 | set_sram_792d_etc_const *(guessed)* | sram_792d, sram_792f, sram_7930 |
| 4000:1edd | copy_into_sram_7931 *(guessed)* | sram_7931 |
| 4000:1eee | copy_into_sram_7931_work *(guessed)* | sram_7931_work |
| 4000:1f13 | set_clear_bits_sram_792d *(guessed)* | sram_792d |
| 4000:1f29 | clear_bits_sram_792d *(guessed)* | sram_792d |
| 4000:1f3a | set_bits_sram_792d *(guessed)* | sram_792d |
| 4000:1f49 | clear_bits_sram_792d *(guessed)* | sram_792d |
| 4000:1f5b | add_to_sram_792f_etc *(guessed)* | sram_792f, sram_7930 |
| 4000:c040 | load_sram_1000_etc_from_rom *(guessed)* | sram_1000, sram_792b, sram_792c, sram_7fd0 |
| 4000:c250 | set_sram_792b_const *(guessed)* | sram_792b |
| 4000:c13a | save_file | sram 1020,  1021+2n,  file n (102b+a80n) and backup (+3480) |
| 4000:c1bd (no function in project) | load_file | RAM cc4e,  cc88,  d000,  d840; sram 1020 |
| 4000:c0c0 | check_files_restore_backup | file bytes (restore from +3480),  status bit 0x10 |
| 4000:c114 | file_sum | - |
| 4000:c128 | file_address | - |
| 4000:c250 | any_file_used | sram 792b (cleared when none) |
| 4000:c22a | title_gold_preview | RAM cc98 |
| 4000:c040 | signature_check_or_wipe | sram 1000-792c (wipe),  1000,  7fd0 |
| 2000:d1d0 | new_game_init_money_date | RAM cc50=1,  cc51=3,  cc98=100,  cc9a=50,  cc9c=0,  cca5=0 |
| 4000:1f85 | set_month | RAM cc51,  f2c5 |
| 4000:beef | checkpoint_store | RAM cc77-cc79,  cd2e,  cd64-cd6a,  cd6b |
| 4000:bf40 | checkpoint_restore | RAM cc50,  cc51,  cc54,  cc98,  cc9a,  cc9c,  cca5,  ccab,  cd0e |
| 4000:b9fc | default_player_name | RAM cc88 |
| 2000:d694 | continue_entry | RAM f24e,  ceed,  e018 |
| 4000:c275 | resume_flag_set | sram 792b = 1 |
| 4000:c282 (function at c282) | resume_flag_test | carry = (sram 792b != 0) |
| 4000:b812 | slot_status_text | message 123/184/1f8 by status |
| 4000:b3e9 | recompute_stats | cc9e,  cca0,  cca2-cca4,  cca7,  cca9,  d840+4/+5 |
| 4000:bbec | scenario_setup | ccfc,  ccfe,  cd00,  cd02,  cd8b |
| 4000:bcbe | scenario_apply | (via 4000:bd0a passes) |
| 4000:6148 (no function; state code) | save_confirm_handler | file n + checksum + backup (status 2) |
| 4000:b962 (no function; state code) | save_write_status1 | file n + checksum + backup (status 1) |
| 4000:b628 (no function; state code) | load_menu_execute | RAM cc4e/cc88/d000/d840; sram 1020 |
| 4000:b83d (code at b83d) | confirm_toggle | f24f cursor |
| 2000:a705 (opcode stub) | event_set_resume_flag | sram 792b = 1 (via c275) |
| 4000:006a (boot code) | boot_title_save_init | title CONTINUE flags; [f221],  [e004],  [13b6/13f6] |
| 4000:20b5 (script bytecode) | title_script_gold_call | cc98 via c22a |
