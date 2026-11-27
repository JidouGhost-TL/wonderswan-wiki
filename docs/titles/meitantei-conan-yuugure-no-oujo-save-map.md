---
id: meitantei-conan-yuugure-no-oujo-save-map
title: "Meitantei Conan: Yuugure no Oujo — Save map"
sidebar_label: "Save map"
slug: /titles/meitantei-conan-yuugure-no-oujo-save-map
---

# Meitantei Conan: Yuugure no Oujo: save map

Part of [Meitantei Conan: Yuugure no Oujo](/titles/meitantei-conan-yuugure-no-oujo#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/meitantei-conan-yuugure-no-oujo/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/meitantei-conan-yuugure-no-oujo/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/meitantei-conan-yuugure-no-oujo/meitantei-conan-yuugure-no-oujo.sram), [console's built-in EEPROM (2,048 bytes)](/saves/meitantei-conan-yuugure-no-oujo/meitantei-conan-yuugure-no-oujo.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (41 fields, 19 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM (32 KiB) | 0x0000 | 0x0E00 | unused head | never written; always zero from power-on | - | likely |
| cartridge SRAM (32 KiB) | 0x0E00 | 0x1180 | cast table | 32 character cards (0x8C bytes each) for the people in the cases; rebuilt from the cartridge's built-in table at every data reset, so the content is fixed text, not progress; same card layout as below | 32 x 140-byte records | confirmed |
| cartridge SRAM (32 KiB) | 0x0E00+0x8C*n+0x00 | 2 | cast status | per-card status word: FFFF after a data reset, 0000 once a case has been started | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0E00+0x8C*n+0x02 | 0x8A | cast fields | family name, given name, birthday, blood type, gender, phone number and five favourites, same offsets as the player card (+0x02..+0x8B) | glyph words (see player card rows) | confirmed |
| cartridge SRAM (32 KiB) | 0x1F80 | 0x80 | unused gap | 128-byte padding between the cast table (ends 0x1F80) and the profile slots (start 0x2000); never written | - | likely |
| cartridge SRAM (32 KiB) | 0x2000 | 0x0B7C | profile slots | 21 profile cards (0x8C bytes each): slots 0-19 are friends' cards, slot 20 (0x2AF0) is the player's own card; empty slots are all FF | 21 x 140-byte records | confirmed |
| cartridge SRAM (32 KiB) | 0x2000+0x8C*n (n=0..19) | 0x8C | friend cards | friends' profile cards, same layout as the player card; all empty (FF) in every save seen | as player card | likely |
| cartridge SRAM (32 KiB) | 0x2AF0+0x00 | 2 | own status | card state: FFFF = no card registered (the game runs the first-time setup at power-on); FFFE = registered; 0000 after a case has been started; high byte holds which cast card (index+1) this profile was cast into | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x2AF0+0x02 | 10 | own family name | family name, 5 characters | glyph words: 0x00-0x09 digits, 0x0A-0x59 hiragana, 0x5A-0xA9 katakana, 0xAB long vowel mark, 0xAC blank, 0xAD-0xC6 latin A-Z, 0x100-0x1CB kanji; 0xFFFF = unused | confirmed |
| cartridge SRAM (32 KiB) | 0x2AF0+0x0C | 10 | own given name | given name, 5 characters | glyph words, as above | confirmed |
| cartridge SRAM (32 KiB) | 0x2AF0+0x16 | 4 | own birth day | birthday day of month, two digit glyphs (tens, ones); a one-digit day is stored as (digit, FFFF) by the card writer, built-in cards pad with blank 0xAC first; FFFF FFFF = not entered | 2 x u16 digit glyphs | confirmed |
| cartridge SRAM (32 KiB) | 0x2AF0+0x1A | 4 | own birth month | birthday month, same two-digit form; FFFF FFFF = not entered | 2 x u16 digit glyphs | confirmed |
| cartridge SRAM (32 KiB) | 0x2AF0+0x1E | 2 | own blood type | blood type letter glyph (0xAD A, 0xAE B, 0xBB O, 0xE0 AB); FFFF = not entered | u16 glyph | likely |
| cartridge SRAM (32 KiB) | 0x2AF0+0x20 | 2 | own gender | gender glyph: 0xDD male, 0xDE female; bit 15 (0x8000) is set on the player's own card (slot 20) and kept on cards that already had it | u16: low byte glyph, bit 15 own-card flag | confirmed |
| cartridge SRAM (32 KiB) | 0x2AF0+0x22 | 26 | own phone | phone number, 13 characters | glyph words; separator 0xCF at fixed 3-4-4 positions | likely |
| cartridge SRAM (32 KiB) | 0x2AF0+0x3C | 16 | own fav food | favourite food, 8 characters | glyph words | confirmed |
| cartridge SRAM (32 KiB) | 0x2AF0+0x4C | 16 | own fav celebrity | favourite celebrity, 8 characters | glyph words | likely |
| cartridge SRAM (32 KiB) | 0x2AF0+0x5C | 16 | own fav colour | favourite colour, 8 characters | glyph words | confirmed |
| cartridge SRAM (32 KiB) | 0x2AF0+0x6C | 16 | own fav sport | favourite sport, 8 characters | glyph words | confirmed |
| cartridge SRAM (32 KiB) | 0x2AF0+0x7C | 16 | own nickname | nickname, 8 characters | glyph words | likely |
| cartridge SRAM (32 KiB) | 0x2B7C | 0x3484 | unused mid | zero in every save image; no code reference | - | likely |
| cartridge SRAM (32 KiB) | 0x6000 | 0x300 | suspend snapshot | quick-save copy of the game work memory (RAM 0x0100-0x03FF); restored at power-on only if the marker at 0x63F0 is valid | raw RAM image | likely |
| cartridge SRAM (32 KiB) | 0x6300 | 0x70 | unused snap tail | zero; cleared together with the snapshot area by the data reset | - | likely |
| cartridge SRAM (32 KiB) | 0x6370 | 0x3C | best records | 30 best-result words for timed/scored games (index = game number - 12); a new result (frame counter / 75, i.e. seconds) replaces the stored one only if it is higher; FFFF = no record | 30 x u16le | likely |
| cartridge SRAM (32 KiB) | 0x63AC | 4 | unknown 63ac | zero, no access found | - | unknown |
| cartridge SRAM (32 KiB) | 0x63B0 | 1 | colour hw flag | 1 when the game runs on a WonderSwan Color, 0 on a mono WonderSwan; rewritten at every start-up | u8 0/1 | confirmed |
| cartridge SRAM (32 KiB) | 0x63B1 | 3 | story flags | event flags set by the scenario script (flag array 0x63B0 + n, value 0/1) | u8 0/1 each | likely |
| cartridge SRAM (32 KiB) | 0x63B4 | 10 | case files open | one byte per case file 1-10: bit 0 set = file is listed on the FILE selection screen | u8 bit 0 | confirmed |
| cartridge SRAM (32 KiB) | 0x63BE | 2 | minigame flags | availability flags for the minigame menus: a game is listed only when its flag is non-zero | u8 | likely |
| cartridge SRAM (32 KiB) | 0x63C0 | 0x10 | unknown 63c0 | zero, no access found | - | unknown |
| cartridge SRAM (32 KiB) | 0x63D0 | 12 | case ranks | best detective rank per case: 0 = A ... 5 = F (5 = no rank yet); shown after the file name as letter 0xAD+rank; only a better (lower) rank replaces the stored one | u8 each | confirmed |
| cartridge SRAM (32 KiB) | 0x63DC | 4 | unknown 63dc | zero, no access found | - | unknown |
| cartridge SRAM (32 KiB) | 0x63E0 | 16 | signature | save signature ASCII 'WONDERSWANCONAN3'; if it does not match (or the own card is empty) the game treats the memory as blank and runs the first-time setup | ASCII | confirmed |
| cartridge SRAM (32 KiB) | 0x63F0 | 16 | suspend marker | copy of the same signature written after a suspend snapshot; valid = snapshot at 0x6000 is restored at power-on; first byte zeroed by the data reset to invalidate it | ASCII | likely |
| cartridge SRAM (32 KiB) | 0x6400 | 0x2A | stamp grid | 7 x 6 grid of one-byte entries (FF = empty cell) on a notebook page that is not the calendar; cell index = row*7+col from the page cursor | u8 x 42 | guessed |
| cartridge SRAM (32 KiB) | 0x642A | 0x1D6 | unknown 642a | FF fill from the opening format; no access found | - | unknown |
| cartridge SRAM (32 KiB) | 0x6600 | 0x1400 | calendar marks | 1024 calendar stamps of 5 bytes: year (u16), month, day, stamp id; first word FFFF = free entry | 5-byte records | confirmed |
| cartridge SRAM (32 KiB) | 0x7A00 | 0x440 | calendar memos | 32 memo entries of 34 bytes: year (u16), month, day, 30 bytes of memo text; FFFF = free entry | 34-byte records | likely |
| cartridge SRAM (32 KiB) | 0x7E40 | 0x1BD | unknown 7e40 | FF fill from the opening format; no access found | - | unknown |
| cartridge SRAM (32 KiB) | 0x7FFD | 3 | calendar page | calendar page last set: year (u16, 2001 used when FFFF/0/>9999) and month (u8, April used when 0/>12) | u16le + u8 | likely |
| built-in EEPROM | internal EEPROM 0x000 | 0x800 | not used | the console's internal EEPROM is never changed by this game | - | confirmed |

## Saved fields (17)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10e00-11f7f | 4480 | sram_cast_table | diff on opening; identical to ROM 21D3D4 (bodies); code 2000:345E | 2000:345E,2000:3505 |
| SRAM window 0x12000-12a13 | 2580 | sram_friend_cards | code 2000:AB50/2000:AA7A/2000:A8B4; formatted 2000:C940 | 2000:AB50,2000:A8B4,2000:C940,2000:345E,2000:0CD9,2000:3411,2000:35BA |
| SRAM window 0x12af0-12af1 | 2 | sram_own_card_status | diff register + case start; boot read 2000:0494 | 2000:AB7E,2000:345E,2000:3411,2000:0CD9 |
| SRAM window 0x12af2-12b7b | 138 | sram_own_card | diff register; code 2000:AB50; text table 2000:1EB0 | 2000:AB50 |
| SRAM window 0x16000-162ff | 768 | sram_suspend_snapshot | code 2000:43FA/2000:4414 | 2000:43FA |
| SRAM window 0x16370-163ab | 60 | sram_best_records | code 2000:938C keeps max; reset 2000:4CB3 | 2000:938C,2000:4CB3 |
| SRAM window 0x163b0 | 1 | sram_colour_hw_flag | diff entering Color mode; code 2000:0111 | 2000:0111,2000:1445 |
| SRAM window 0x163b1-163b3 | 3 | sram_story_flags | code 2000:1445 | 2000:1445 |
| SRAM window 0x163b4-163bd | 10 | sram_case_files_open | diff case 1 opened; code 2000:0AB1; boot read 2000:0A51 | 2000:0AB1,2000:1445,2000:393F |
| SRAM window 0x163be-163bf | 2 | sram_minigame_flags | code 2000:8A2C,2000:8AE8,2000:8F64 test before listing | 2000:1445 |
| SRAM window 0x163d0-163db | 12 | sram_case_ranks | diff reset to 05; screen FILE1:F; code 2000:0353 keeps min | 2000:0353,2000:393F |
| SRAM window 0x163e0-163ef | 16 | sram_signature | diff; boot read 2000:43C8 | 2000:439A |
| SRAM window 0x163f0-163ff | 16 | sram_suspend_marker | code 2000:4382/2000:43E2; boot read 2000:43F8 | 2000:4382,2000:345E,2000:0CAC |
| SRAM window 0x16400-16429 | 42 | sram_stamp_grid | code 2000:CE22/2000:CE62/2000:CEFC/2000:D148 | 2000:CE22,2000:CEFC,2000:C95C |
| SRAM window 0x16600-179ff | 5120 | sram_calendar_marks | writer 2000:D4E1; natural stamp save; readers 2000:D55F/2000:E6A2 | 2000:D4E1,2000:C95C |
| SRAM window 0x17a00-17e3f | 1088 | sram_calendar_memos | writer 2000:E334; reader 2000:E49F | 2000:E334,2000:C95C |
| SRAM window 0x17ffd-17fff | 3 | sram_calendar_page | code 2000:DA29 (defaults 2001/April)/2000:DA6E | 2000:DA6E |

## Game code that changes saved values (41)

| Address | Name | Updates |
|---|---|---|
| ROM 0x2ab50 | store_profile_card | sram_own_card, sram_own_card_status, sram_friend_cards |
| ROM 0x2aa7a | load_profile_card | RAM 0x1920-0x1962,  0x389,  0x38A,  0x3A2 |
| ROM 0x2ac86 | store_bday_pair | card word pair at DI |
| ROM 0x2c940 | format_profile_and_notebook | sram_friend_cards, sram_own_card (FF),  sram 0x6400-0x7FFF (FF) |
| ROM 0x2345e | reset_cast_table | sram_cast_table,  profile status words (non-FFFF -> FFFE),  sram 0x63F0 |
| ROM 0x2393f | new_data_setup | sram_case_files_open (0),  sram_case_ranks (05) |
| ROM 0x24c96 | first_time_init | sram 0x6000-0x636F (0),  sram_best_records (FFFF),  sram_signature |
| ROM 0x2439a | write_signature | sram_signature |
| ROM 0x24382 | write_suspend_marker | sram_suspend_marker |
| ROM 0x243b2 | check_signature | - |
| ROM 0x243ca | check_signature_conan2 | - |
| ROM 0x243e2 | check_suspend_marker | - |
| ROM 0x20485 | boot_save_check | - (decides first-time setup) |
| ROM 0x243fa | write_suspend_snapshot | sram_suspend_snapshot,  sram_suspend_marker |
| ROM 0x24414 | restore_suspend_snapshot | RAM 0x0100-0x03FF |
| ROM 0x245c7 | boot_suspend_restore_and_title | RAM 0x0100-0x03FF (if marker valid) |
| ROM 0x20aa6 | open_case_file_1 | sram_case_files_open[0] |
| ROM 0x20a3f | list_case_files | - (draws FILE list) |
| ROM 0x20a0d | show_case_rank | - (draws rank letter) |
| ROM 0x20353 | update_case_rank | sram_case_ranks[case] |
| ROM 0x2010c | store_colour_flag | sram_colour_hw_flag |
| ROM 0x21445 | script_set_flag | sram 0x63B0+n |
| ROM 0x2938c | update_best_record | sram_best_records |
| ROM 0x28cec | show_best_record | - (draws record) |
| ROM 0x20cac | case_start_reset | profile status words,  sram 0x63F0,  cast cards |
| ROM 0x23411 | profiles_fffe_to_zero | profile status words FFFE -> 0 |
| ROM 0x234e6 | rebuild_cast_loop | sram_cast_table |
| ROM 0x23505 | rebuild_one_cast_card | one cast card; profile status high byte |
| ROM 0x235ce | copy_card_field | cast card field words |
| ROM 0x235ef | match_profile_for_cast | - (returns slot offset or -1) |
| ROM 0x2da6e | store_calendar_page | sram_calendar_page |
| ROM 0x2da29 | load_calendar_page | RAM 0x1A64,  0x1A66 |
| ROM 0x2ce22 | store_grid_cell | sram_stamp_grid |
| ROM 0x2d4e1 | store_calendar_mark | sram_calendar_marks |
| ROM 0x2d55f | find_mark_by_date | - (returns entry or not-found) |
| ROM 0x2e334 | store_calendar_memo | sram_calendar_memos |
| ROM 0x2e49f | find_memo_by_date | RAM 0x1900 |
| ROM 0x2b180 | edit_birth_month_inc | RAM 0x192A,  0x3A3 |
| ROM 0x21e41 | insert_card_text | text buffer 0x1876 |
| ROM 0x24971 | link_send_own_card | - (link cable bytes) |
| ROM 0x20f50 | play_scene | RAM scene state |
