---
id: gekitou-crush-gear-turbo-gear-champion-league-save-map
title: "Gekitou! Crush Gear Turbo: Gear Champion League — Save map"
sidebar_label: "Save map"
slug: /titles/gekitou-crush-gear-turbo-gear-champion-league-save-map
---

# Gekitou! Crush Gear Turbo: Gear Champion League: save map

Part of [Gekitou! Crush Gear Turbo: Gear Champion League](/titles/gekitou-crush-gear-turbo-gear-champion-league#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/gekitou-crush-gear-turbo-gear-champion-league/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/gekitou-crush-gear-turbo-gear-champion-league/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/gekitou-crush-gear-turbo-gear-champion-league/gekitou-crush-gear-turbo-gear-champion-league.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Club money (current record) (field 16), 3400 to 3500, with Swankit v0.1.1. Give it as `--value` `3500`. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Editing club money and saving it:** Keep an untouched cartridge save backup. In Swankit v0.1.1, replace `"DEFINITION"` with this game’s bundled save-definition ID as described in the [Swankit save guide](/guides/swankit-saves). On a copy named `original.sram`, run `swankit save set "DEFINITION" original.sram --field 16 --value 3500 --output edited.sram`. This updates active club money and its checksum in a separate file. The club schedule changed from ¥3,400 to ¥3,500 in the tested save. From the club menu, choose Save (6th item) and confirm with Yes (はい). The game also made the edited record the previous save. A fresh load kept ¥3,500. Restoring the untouched backup brought back the original save bytes and ¥3,400. In the stale-checksum test, the game restored the older record during startup and showed a warning. After dismissing the warning and choosing Load, the schedule showed ¥5,000.
Checked with this club-money edit and a save that contained a distinct previous record on the Japanese release.

## Save layout (27 fields, 12 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x10 | unused head | Not used; stays zero | - | confirmed |
| cartridge SRAM | 0x0010 | 0x10 | signature | The text CRASHGEARTURBO_0 identifying this game's save memory. Written at first power-on; if it does not match, the game rewrites it (and wipes the rest when neither data copy checks out) | ascii | confirmed |
| cartridge SRAM | 0x0020 | 0xa9c | main copy | Main copy of the single game record: 0x8EA bytes of game memory copied verbatim, then unused space, then a 16-bit check value. The rows below describe it by offset | struct | confirmed |
| cartridge SRAM | 0x0020 | 0xfe | event flags | Story and progress flag bits: flag n is bit (0x80 right-shifted by n mod 8) of the byte at flag n divided by 8. Flag 1 means a game has been started; the title menu only offers Load when it is set and the check value is right. Flags 0x313 to 0x315 mark each month visited (January, February, March saves each add one) and are cleared together at each new year; flag 0x11B is set by the February story event and flag 0x303 when a part is bought | bitflags, most-significant bit first | confirmed |
| cartridge SRAM | 0x011e | 0x02 | unknown 011e | Unknown; zero in all saves seen | - | unknown |
| cartridge SRAM | 0x0120 | 0x01 | save kind | Kind of save: 0 means a normal save from the club menu, 1 means the alternate save point; after loading, a value of 1 makes the game take the alternate resume path | u8 | likely |
| cartridge SRAM | 0x0121 | 0x02 | title mode | Title menu state at the time of saving (1 while a new game is in progress). Rewritten at every power-on, so the saved value has no effect | u16le | likely |
| cartridge SRAM | 0x0123 | 0x07 | unknown 0123 | Small counters, zero in saves seen; the words at 0x127 and 0x129 are reset at month start together with the monthly counters | u16le words | guessed |
| cartridge SRAM | 0x012a | 0x24 | part display | Part picture working data: two 18-byte records used when drawing part images. Readers test the stored numbers against the owned-part number ranges (0x20-0x3F, 0x50-0x8F, 0x90-0xCF) | bytes | likely |
| cartridge SRAM | 0x014e | 0x14 | battle vars | Battle working values that happen to sit inside the saved block: which side is the player plus arena limits stored as fixed-point numbers (4, 10, 3, 6). Not progress data | u8/u16le | likely |
| cartridge SRAM | 0x0162 | 0x4b0 | parts owned | Owned parts: six lists (one per part type) of 50 entries of 4 bytes, at 0x162, 0x22A, 0x2F2, 0x3BA, 0x482, 0x54A. Entry byte 0 is which of the five gears the part is fitted to (0 means spare in stock), byte 1 is the part number (type ranges 0x01-0x0F, 0x10-0x1F, 0x40-0x4F, 0x20-0x3F, 0x50-0x8F, 0x90-0xCF), bytes 2-3 are unknown (zero). A new game holds six starting parts, all on gear 1; buying a chassis adds a spare 0x12 entry | struct of 6 lists x 50 x 4 bytes | likely |
| cartridge SRAM | 0x0612 | 0xc3 | gear builds | Five gear records of 0x27 bytes. First 7 words are probably the gear name in game font codes; byte at +0x20 is non-zero when the gear exists; bytes +0x21 to +0x26 are the 1-based positions of the fitted parts in the parts lists. A new game sets up only gear 1 | struct of 5 x 0x27 | likely |
| cartridge SRAM | 0x06d5 | 0x1a1 | gear status | Three working records of 0x8B bytes: the player's gear state, the opponent's gear state (picked by the side flag), plus a third record. Mostly battle working data | struct of 3 x 0x8B | likely |
| cartridge SRAM | 0x0876 | 0x54 | tournament | Tournament setup buffer. First word is an entry count or flag set, second word is a mode 0-3, third word is fixed at 5, followed by generated part numbers and cleared words. All zero in saves seen (no tournament played); the setup routine also clears progress flag 0x302 | u16le words | likely |
| cartridge SRAM | 0x08ca | 0x02 | tourn mask a | Bitmask with one bit per tournament-table entry (set, clear and test helpers index it from the table start). Zero in saves seen | u16le | likely |
| cartridge SRAM | 0x08cc | 0x02 | tourn mask b | Second bitmask with one bit per tournament-table entry. Zero in saves seen | u16le | likely |
| cartridge SRAM | 0x08ce | 0x04 | money | Money in yen, shown at the top right of the club screen (5000 at the start) | u32le | confirmed |
| cartridge SRAM | 0x08d2 | 0x04 | month counters | Two monthly counters, reset at the start of each month and at a new game | two u16le | guessed |
| cartridge SRAM | 0x08d6 | 0x01 | month | Current month 1-12, shown on the club screen; after 12 comes 1 and the yearly flags are cleared | u8 | confirmed |
| cartridge SRAM | 0x08d7 | 0x01 | stage | Story phase number (3 in the saves seen; set to 3 at a new game). Month and phase together select event-table rows; phase 1 together with month 12 ends the game segment | u8 | guessed |
| cartridge SRAM | 0x08d8 | 0x32 | unknown 08d8 | Remaining saved memory, zero in saves seen | - | unknown |
| cartridge SRAM | 0x090a | 0x1b0 | unused in copy | Not covered by the copy or the check; stays zero | - | confirmed |
| cartridge SRAM | 0x0aba | 0x02 | check main | Check value of the main copy: minus the sum of the 0x8EA bytes as plain bytes, 16 bits. Bytes plus this word sum to 0 | u16le | confirmed |
| cartridge SRAM | 0x0abc | 0xa9c | backup copy | Backup copy, same layout as the main copy (data plus check at the end). On each save the old main copy is first copied here, so it holds the previous save. At power-on a bad main copy is restored from it (up to 4 tries), and a bad backup is refreshed from a good main copy | struct | confirmed |
| cartridge SRAM | 0x1556 | 0x02 | check backup | Check value of the backup copy, same algorithm as the main check | u16le | confirmed |
| cartridge SRAM | 0x1558 | 0x6aa8 | unused tail | Not used; stays zero (cleared by the game when both copies are bad) | - | confirmed |
| built-in EEPROM | 0x000 | 0x800 | not used | The console's internal memory is not changed by this game | - | confirmed |

## Saved fields (5)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10010-1001f | 0x10 | sram_signature | code a000:0A42/0A64; appears at first power-on | a000:0A64 |
| SRAM window 0x10020-10909 | 0x8ea | sram_main_record | code a000:0C00; played-save diffs | a000:0C00,a000:0ADA |
| SRAM window 0x10aba | 2 | sram_main_check | code a000:0C00 stores; recomputed over every played save | a000:0C00,a000:0ADA |
| SRAM window 0x10abc-113a5 | 0x8ea | sram_backup_record | code a000:0B1E; each later save backup == earlier main | a000:0B1E |
| SRAM window 0x11556 | 2 | sram_backup_check | code a000:0B1E stores; recomputed | a000:0B1E |

## Game code that changes saved values (47)

| Address | Name | Updates |
|---|---|---|
| a000:0c00 | save_game | sram_main_record, sram_main_check, sram_backup_record, sram_backup_check |
| a000:0c34 | load_game | RAM ce02-d6eb |
| a000:0b6a | record_check | (ax = check) |
| a000:0b1e | backup_main | sram_backup_record, sram_backup_check |
| a000:0ada | restore_from_backup | sram_main_record, sram_main_check |
| a000:09d0 | validate_save_at_boot | cc52 status |
| a000:0b88 | wipe_save | SRAM 0x10-0x7fff |
| a000:0ba4 | report_and_wipe_bad_save | SRAM (when unrecoverable) |
| a000:0bdc | save_present | (flags out) |
| a000:0a42 | check_signature | (flags out) |
| a000:0a64 | write_signature | sram_signature |
| a000:0a9a | verify_main | (flags out) |
| a000:0aba | verify_backup | (flags out) |
| 9000:1e40 | set_event_flag | event_flags bit |
| 9000:1e60 | clear_event_flag | event_flags bit |
| 9000:1e80 | toggle_event_flag | event_flags bit |
| 9000:1ea0 | test_event_flag | (flags out) |
| 9000:1e20 | init_event_flags | event_flags (32 bytes) |
| 9000:6be0 | club_menu_and_month | month, event_flags, save (via 6CD2 path) |
| 9000:7140 | tournament_menu | cf02,  saves,  month |
| 9000:0d2c | game_flow | month_counters,  stage,  saves |
| 9000:372e | link_gears_to_parts | gear_builds +0x21..+0x26 |
| 9000:3798 | find_part_entry | (ax = 1-based pos) |
| 9000:37b4 | part_list_for_number | (ax/di = list base) |
| 9000:36ba | remove_part | parts_lists,  gear links |
| 9000:367e | detach_part | parts_lists byte0,  gear link |
| 9000:3828 | create_gear | gear_builds +0x20 |
| a000:66b0 | prize_and_save | money,  event flag,  save |
| 9000:9970 | new_game_init | month,  money,  unk tail |
| 9000:7dbe | event_row_lookup | (ax = row) |
| 9000:12fe | segment_end_test | (ax) |
| 9000:135e | reset_for_event | month_counters,  stage |
| 9000:4f92 | fill_stage_table | d768 count + d76a list |
| 9000:815e | setup_tournament | tournament buffer,  flag 0x302 |
| 9000:191c | random | (ax) |
| 9000:d9fa | tourn_mask_a_setclear | tourn_mask_a |
| 9000:da2e | tourn_mask_b_set | tourn_mask_b |
| 9000:da42 | tourn_mask_b_clear | tourn_mask_b |
| 9000:da1a | tourn_mask_b_test | (flags) |
| 9000:4178 | part_sprite_write | part_display cf0d/cf1f |
| 9000:4298 | part_sprite_draw | (screen) |
| 9000:292c | title_menu | cf03 title mode |
| 9000:0cc0 | boot_and_title | dispatch |
| 9000:10bc | post_load_dispatch | month_counters,  stage |
| 9000:b31c | shop_logic | money,  parts |
| 9000:ba64 | shop_affordability | db38/db3c |
| a000:1dca | stage_money_gate | stage,  flags |
