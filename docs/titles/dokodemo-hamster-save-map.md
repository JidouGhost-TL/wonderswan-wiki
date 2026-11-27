---
id: dokodemo-hamster-save-map
title: "Dokodemo Hamster — Save map"
sidebar_label: "Save map"
slug: /titles/dokodemo-hamster-save-map
---

# Dokodemo Hamster: save map

Part of [Dokodemo Hamster](/titles/dokodemo-hamster#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/dokodemo-hamster/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/dokodemo-hamster/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/dokodemo-hamster/dokodemo-hamster.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: mail_pending (field 27), 1 to 0, only with a later build (not released yet). Give it as `--value` `0`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (39 fields, 22 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x000 | 0x320 | word table | Words the hamster knows: up to 80 records of 10 bytes (record n at 10*n). A new game fills the first 54 from a fixed list in the game; each word the player teaches is appended. Written straight into save memory when the word is learned, not by the save command | 10-byte records | confirmed |
| cartridge SRAM | 0x000+10n | 6 | word text | Record field: the word, up to 6 characters, unused positions 0xFE. Hiragana 0x01-0x50 are the Unicode code minus 0x3040, 0x51 is NN, 0x52 is WO (e.g. 0A 0A 15 0B = Osaka, 21 45 06 0C 08 4A = roll-over trick); codes 0x53 and up (katakana/symbols) are not mapped | 6 x u8 char code, FE pad | confirmed |
| cartridge SRAM | 0x006+10n | 2 | word meaning | Record field: what the word means to the game. Top 6 bits = meaning group, low 10 bits = meaning number (preset words vary; taught words take the value chosen when teaching; groups 0x15/0x16 mean the text is a name, not a word) | u16le (6+10 bits) | confirmed |
| cartridge SRAM | 0x008+10n | 2 | word pad | Record field: unused, always 0 | zero | confirmed |
| cartridge SRAM | 0x320 | 5 | save magic | Save present marker: bytes 2F 40 19 1F F7 copied from the game program. If it matches at the title screen the menu cursor starts on Continue; no other check is made | 5 x u8 constant | confirmed |
| cartridge SRAM | 0x325 | 1 | word count | Number of records in the word table (54 after a new game, at most 100). Written straight into save memory with the word table | u8 | confirmed |
| cartridge SRAM | 0x326 | 1 | unknown 0100 | Unknown (0 in all saves seen); the first byte of the hamster block, touched by several generic routines | u8 | guessed |
| cartridge SRAM | 0x327 | 1 | fullness | Hamster fullness (status screen gauge), 0-127; 45 at a new game; drops 2 per game minute | u8 | confirmed |
| cartridge SRAM | 0x328 | 1 | happiness | Hamster happiness (status screen gauge), 0-127; 64 at a new game; shifts every 6 game hours depending on fullness, +3 when petted (capped at 127) | u8 | confirmed |
| cartridge SRAM | 0x329 | 1 | unknown 0103 | Unknown hamster value, 30 at a new game and in all saves seen | u8 | guessed |
| cartridge SRAM | 0x32a | 2 | timers 0104 | Two small counters that count down each game minute (-1 and -2, down to 0); purpose unknown, 0 in saves seen | u8 x2 | guessed |
| cartridge SRAM | 0x32c | 4 | unknown 0106 | Unknown (0 in all saves seen; two of the bytes are read once each) | u8 x4 | guessed |
| cartridge SRAM | 0x330 | 1 | room dirt | How dirty the cage is: rises 3 per game minute, cleaning lowers it; the status screen room picture is this value / 26 (5 pictures, capped). 0 at a new game | u8 | confirmed |
| cartridge SRAM | 0x331 | 4 | tendencies | Four tendency scores raised by the player's actions (each action adds a row from a game table); when the highest passes 126 all four are lowered so the highest lands at 127 | u8 x4 | likely |
| cartridge SRAM | 0x335 | 1 | flags 010f | Flags: low 3 bits = 1-based index of the highest tendency score (set on day 20, 0 = none yet); top 2 bits enable the illness check | bitflags | likely |
| cartridge SRAM | 0x336 | 5 | unknown 0110 | Unknown (0 in all saves seen; no code reads or writes these bytes) | u8 x5 | guessed |
| cartridge SRAM | 0x33b | 2 | list count 0115 | A count (1 at a new game, 2 in saves seen) used as the length of a scrolling list | u16le | guessed |
| cartridge SRAM | 0x33d | 2 | clock | In-game time of day in sixteenths of a minute since midnight (0x5A00 = 24 hours); shown as AM/PM hh:mm. Frozen while menus are open | u16le | confirmed |
| cartridge SRAM | 0x33f | 1 | day | Day number (1 at a new game, +1 each time the clock passes midnight); shown on the save and status screens | u8 | confirmed |
| cartridge SRAM | 0x340 | 1 | stress | Illness risk counter: rises while unhappy (+2), hungry (+1) or in a dirty cage (+5) and falls otherwise; above 10 can trigger an illness event | u8 | likely |
| cartridge SRAM | 0x341 | 2 | event timer | Countdown that triggers a timed event when it reaches 0 (0 in saves seen) | u16le | likely |
| cartridge SRAM | 0x343 | 6 | name 2 | Second name the player teaches (meaning group 0x15), shown in messages; likely the player's own name | 6 x u8 char code, FE pad | likely |
| cartridge SRAM | 0x349 | 6 | hamster name | Hamster's name (meaning group 0x16): shown on the status and save screens and copied into each letter | 6 x u8 char code, FE pad | confirmed |
| cartridge SRAM | 0x34f | 20 | tricks learned | One byte per trick: 1 or more = trick learned. The number of learned tricks is the trick count on the save screen | u8 x20 | confirmed |
| cartridge SRAM | 0x363 | 20 | trick progress | One byte per trick: training value, 30 at a new game; each action adds a row from a game table (wraps to 0 past 240, clamps at 127) | u8 x20 | likely |
| cartridge SRAM | 0x377 | 17 | seen letters | Which letters can no longer arrive: one bit per letter id 0x296-0x31B, set when the letter is delivered; re-delivery of a set id is refused | u8 x17 bitmask | confirmed |
| cartridge SRAM | 0x388 | 13 | transient 0162 | Animation and menu state (sprite id, flags, display values); always 0 at save time | u8 x13 | likely |
| cartridge SRAM | 0x395 | 90 | mailbox | Letters from the hamster: 6 records of 15 bytes, newest first; only the first mailbox_count records are current, the rest are stale leftovers; a read letter is removed and later ones move up | 15-byte records | likely |
| cartridge SRAM | 0x395+15n | 2 | mail id | Record field: which letter text it is | u16le | likely |
| cartridge SRAM | 0x397+15n | 6 | mail name | Record field: hamster name copied when the letter arrived | 6 x u8 char code, FE pad | confirmed |
| cartridge SRAM | 0x39d+15n | 6 | mail pad | Record field: unused (0 in saves seen) | u8 x6 | confirmed |
| cartridge SRAM | 0x3a3+15n | 1 | mail extra | Hour the letter arrived, in BCD (7 = 7 o'clock) | u8 | likely |
| cartridge SRAM | 0x3ef | 2 | mail total | Letters delivered so far; shown as Mail N on the save screen | u16le | confirmed |
| cartridge SRAM | 0x3f1 | 1 | mailbox count | Letters currently in the mailbox (at most 6) | u8 | likely |
| cartridge SRAM | 0x3f2 | 1 | mail pending | Letters waiting to be delivered (at most 8) | u8 | confirmed |
| cartridge SRAM | 0x3f3 | 14 | mail queue | Letters waiting to be delivered: 7 letter numbers, newest first; only the first mail_pending entries are waiting, the rest are stale; the 8th queue slot is not saved | u16le x7 | confirmed |
| cartridge SRAM | 0x401 | 2 | load overrun | Not written by the save, but the loader reads these 2 extra bytes into the 8th queue slot (they are 0) | zero | confirmed |
| cartridge SRAM | 0x403 | 0x7bfd | unused | Unused, always 0 | zero | confirmed |
| console EEPROM | 0x000 | 0x080 | -unused- | The console's internal EEPROM is never touched by this game | n/a | confirmed |

## Saved fields (5)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10320-10324 | 5 | save_marker | written from ROM 8000:7043 by 8000:7025 on save; compared by 8000:6FEB at the title | 8000:7025 |
| SRAM window 0x10325 | 1 | word_count | count of word table records; 0x36 at new game (8000:1C90), +1 per taught word capped 100 (8000:42DE) | 8000:1C68,8000:42DE,8000:43C9 |
| SRAM window 0x10326-10394 | 111 | save_block_a | block copy of RAM 0100-016E by 8000:1C97; loaded by 8000:1CC0 | 8000:1C97 |
| SRAM window 0x10395-10400 | 108 | save_block_b | block copy of RAM 0299-0304 by 8000:1C97; loader 8000:1CC0 reads 110 bytes (to 0x402) | 8000:1C97 |
| SRAM window 0x10000-1031F | 800 | word_table | presets from ROM F000:C1B3 via 8000:43C9 at new game; taught words appended by 8000:42DE, all in place without saving | 8000:1C68,8000:43C9,8000:42DE |

## Game code that changes saved values (29)

| Address | Name | Updates |
|---|---|---|
| 8000:1C97 | save_copy_blocks | save_block_a, save_block_b |
| 8000:1CC0 | load_blocks | ram:0100-016E, ram:0299-0306 |
| 8000:6FEB | save_check_marker | ram:0293 has-save flag |
| 8000:7025 | save_write_marker | save_marker |
| 8000:1C68 | new_game_clear_save | word_table, save_marker, save blocks, word_count |
| 8000:43C9 | add_preset_word | word_table, word_count |
| 8000:42DE | add_taught_word | word_table, word_count, name_2, hamster_name |
| 8000:036C | new_game_init_ram | fullness, happiness, room_dirt, day, trick_progress, mail counters |
| 8000:51DE | clock_tick | clock_ticks, day, mail queue via picker |
| 8000:56CC | minute_update | fullness, happiness, room_dirt, stress, timers |
| 8000:591B | clamp_add | byte at SI |
| 8000:09DE | deliver_letter | mailbox, mailbox_count, seen_letters |
| 8000:417F | queue_push | mail_queue, mail_pending |
| 8000:4423 | queue_pop | mail_queue, mail_pending, mailbox |
| 8000:0897 | remove_letter | mailbox, mailbox_count |
| 8000:4A2C | deliver_pump | mail_total |
| 8000:09B0 | mark_letter_seen | seen_letters |
| 8000:08D6 | letter_unseen_check | - (predicate) |
| 8000:0939 | letter_gate | - (predicate) |
| 8000:0E9C | pick_random_letter | mail_queue, mail_pending |
| 8000:0567 | clock_to_bcd | - (returns BCD) |
| 8000:1D1C | tendencies_add | tendencies |
| 8000:1D3E | tendency_pick_max | flags_010f |
| 8000:1D68 | trick_progress_add | trick_progress |
| 8000:2C5C | pet_happiness | happiness |
| 8000:6304 | draw_gauges | - (display) |
| 8000:6250 | room_picture | - (display) |
| 8000:6C61 | count_tricks | - (returns count) |
| 8000:1F2E | main_loop | all (contains menus) |
