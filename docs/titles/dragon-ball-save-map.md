---
id: dragon-ball-save-map
title: "Dragon Ball — Save map"
sidebar_label: "Save map"
slug: /titles/dragon-ball-save-map
---

# Dragon Ball: save map

Part of [Dragon Ball](/titles/dragon-ball#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/dragon-ball/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/dragon-ball/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [console's built-in EEPROM (2,048 bytes)](/saves/dragon-ball/dragon-ball.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (48 fields, 29 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| built-in EEPROM | 0x00 | 7 | slot age table | Shared console-memory bookkeeping: one age byte per game-data slot 1-7 (0 = most recently written, 6 = oldest). Written by the console-memory routine in the game ROM every save; this game always marks slots 3-7, giving 06 06 04 03 02 01 00 | u8 x7 | confirmed |
| built-in EEPROM | 0x07 | 1 | unused | Read together with the age table but never used; stays 0 | - | confirmed |
| built-in EEPROM | 0x08 | 4 | unused | Not written by this game | - | confirmed |
| built-in EEPROM | 0x0c | 24 | slots 1 2 | Game-data slots 1 and 2 of the shared area; not used by this game (left for other games) | - | confirmed |
| built-in EEPROM | 0x24 | 2 | slot3 owner | Owner tag of slot 3: the game id 0x0101 (also at 0x30, 0x3c, 0x48, 0x54 for slots 4-7). At power-on the game checks all five tags to decide whether a save exists; when saving over an existing save it asks before overwriting | u16le | confirmed |
| built-in EEPROM | 0x26 | 4 | magic | "Text ""WSDB"" marking a valid save header" | ascii | confirmed |
| built-in EEPROM | 0x2a | 4 | password chars 40 43 | Password characters 40-43 (see the password rows below); char 42-43 hold the password check | 6-bit codes | confirmed |
| built-in EEPROM | 0x2e | 2 | checksum | "Sum of the 40 password bytes in slots 4-7 plus the 8 header bytes ""WSDB""+chars 40-43, 16 bits. Bad sum or missing ""WSDB"" = no save" | u16le | confirmed |
| built-in EEPROM | 0x30 | 2 | slot4 owner | Owner tag 0x0101 (see 0x24) | u16le | confirmed |
| built-in EEPROM | 0x32 | 10 | password chars 0 9 | Password characters 0-9 | 6-bit codes | confirmed |
| built-in EEPROM | 0x3c | 2 | slot5 owner | Owner tag 0x0101 | u16le | confirmed |
| built-in EEPROM | 0x3e | 10 | password chars 10 19 | Password characters 10-19 | 6-bit codes | confirmed |
| built-in EEPROM | 0x48 | 2 | slot6 owner | Owner tag 0x0101 | u16le | confirmed |
| built-in EEPROM | 0x4a | 10 | password chars 20 29 | Password characters 20-29 | 6-bit codes | confirmed |
| built-in EEPROM | 0x54 | 2 | slot7 owner | Owner tag 0x0101 | u16le | confirmed |
| built-in EEPROM | 0x56 | 10 | password chars 30 39 | Password characters 30-39 | 6-bit codes | confirmed |
| built-in EEPROM | 0x60 | 32 | console owner profile | Console owner profile (name, birthday etc.) kept by the console itself; not written by the game | - | confirmed |
| built-in EEPROM (password) | 0x32 | 1 | level | Goku's level minus 1 (0 = level 1). Max HP and max W are looked up from the level after loading. Bits: char 0 (0x32) bits0-3 -> bits0-3; char 0 (0x32) bits4-5 -> bits6-7; char 1 (0x33) bits4-5 -> bits4-5 | u8 | confirmed |
| built-in EEPROM (password) | 0x33 | 1 | speed | Speed (スピード). Bits: char 1 (0x33) bits0-3 -> bits0-3; char 2 (0x34) bits4-5 -> bits6-7; char 3 (0x35) bits4-5 -> bits4-5 | u8 | confirmed |
| built-in EEPROM (password) | 0x34 | 1 | power | Power (パワー). Bits: char 2 (0x34) bits0-3 -> bits0-3; char 4 (0x36) bits4-5 -> bits6-7; char 5 (0x37) bits4-5 -> bits4-5 | u8 | confirmed |
| built-in EEPROM (password) | 0x35 | 1 | technique | Technique (テクニック). Bits: char 3 (0x35) bits0-3 -> bits0-3; char 6 (0x38) bits4-5 -> bits6-7; char 7 (0x39) bits4-5 -> bits4-5 | u8 | confirmed |
| built-in EEPROM (password) | 0x36 | 1 | toughness | Toughness (タフネス). Bits: char 4 (0x36) bits0-3 -> bits0-3; char 8 (0x3a) bits4-5 -> bits6-7; char 9 (0x3b) bits4-5 -> bits4-5 | u8 | confirmed |
| built-in EEPROM (password) | 0x37 | 1 | hp | Current HP (16 in the verified save). Bits: char 5 (0x37) bits0-3 -> bits0-3; char 10 (0x3e) bits4-5 -> bits6-7; char 11 (0x3f) bits4-5 -> bits4-5 | u8 | confirmed |
| built-in EEPROM (password) | 0x38 | 1 | w | Current W points (10 in the verified save); special moves cost W. Bits: char 6 (0x38) bits0-3 -> bits0-3; char 12 (0x40) bits4-5 -> bits6-7; char 13 (0x41) bits4-5 -> bits4-5 | u8 | confirmed |
| built-in EEPROM (password) | 0x39 | 3 | training | Training points (修行) total, 24-bit, chars 7-9 low nibbles + high bits (see bit layout of level). Capped at 999999; the level-up thresholds come from a table in the ROM | u24le | confirmed |
| built-in EEPROM (password) | 0x3e | 1 | item counts | Counts of three kinds of item cards packed in one byte: high nibble (max 9), bits 2-3 (max 3), bits 0-1 (max 3). Bits: char 10 (0x3e) bits0-3 -> bits0-3; char 20 (0x4a) bits4-5 -> bits6-7; char 21 (0x4b) bits4-5 -> bits4-5 | bitfields | likely |
| built-in EEPROM (password) | 0x3f | 1 | flags 08ed | Bits 0-1: count of a fourth item card (0-3). Bits 2-7: event/progress flags. Bits: char 11 (0x3f) bits0-3 -> bits0-3; char 22 (0x4c) bits4-5 -> bits6-7; char 23 (0x4d) bits4-5 -> bits4-5 | bitfields | likely |
| built-in EEPROM (password) | 0x40 | 1 | flags 08ee | Event/progress flags. Bits: char 12 (0x40) bits0-3 -> bits0-3; char 24 (0x4e) bits4-5 -> bits6-7; char 25 (0x4f) bits4-5 -> bits4-5 | bitflags | guessed |
| built-in EEPROM (password) | 0x41 | 1 | flags 08ef | Event/progress flags. Bits: char 13 (0x41) bits0-3 -> bits0-3; char 26 (0x50) bits0-3 -> bits4-7 | bitflags | guessed |
| built-in EEPROM (password) | 0x42 | 1 | flags 08f0 | Event/progress flags. Bits: char 14 (0x42) bits0-3 -> bits0-3; char 27 (0x51) bits0-3 -> bits4-7 | bitflags | guessed |
| built-in EEPROM (password) | 0x43 | 1 | special and dir | Bits 6-7: which special password was used (1-3, 0 = none; after special password 3, maximum stats, no more training points are gained). Bits 4-5: a 0-3 value that the game rotates with the buttons (probably a facing/view setting). Bits 0-3 always 0. Bits: char 15 (0x43) bits0-3 -> bits0-3; char 28 (0x52) bits0-3 -> bits4-7 | bitfields | likely |
| built-in EEPROM (password) | 0x44 | 1 | flags 08f2 | Event/progress flags (0x88 in the verified save). Bits: char 16 (0x44) bits0-3 -> bits0-3; char 29 (0x53) bits0-3 -> bits4-7 | bitflags | guessed |
| built-in EEPROM (password) | 0x45 | 1 | flags 08f3 | Event/progress flags (0x13 in the verified save). Bits: char 17 (0x45) bits0-3 -> bits0-3; char 30 (0x56) bits0-3 -> bits4-7 | bitflags | guessed |
| built-in EEPROM (password) | 0x46 | 1 | state 08ec | Story state value (compared with 0, 2, 12 by the map code). Bits: char 18 (0x46) bits0-3 -> bits0-3; char 31 (0x57) bits0-3 -> bits4-7 | u8 | guessed |
| built-in EEPROM (password) | 0x47 | 1 | state 08f5 | Story/event state (0 in all natural saves). Bits: char 19 (0x47) bits0-3 -> bits0-3; char 32 (0x58) bits0-3 -> bits4-7 | u8 | guessed |
| built-in EEPROM (password) | 0x4a | 1 | state 08f6 | Story/event state (0 in all natural saves). Bits: char 20 (0x4a) bits0-3 -> bits0-3; char 33 (0x59) bits0-3 -> bits4-7 | u8 | guessed |
| built-in EEPROM (password) | 0x4b | 1 | state 08f7 | Story/event state (0 in all natural saves). Bits: char 21 (0x4b) bits0-3 -> bits0-3; char 34 (0x5a) bits0-3 -> bits4-7 | u8 | guessed |
| built-in EEPROM (password) | 0x4c | 1 | state 08f8 | Story/event state (0 in all natural saves). Bits: char 22 (0x4c) bits0-3 -> bits0-3; char 35 (0x5b) bits0-3 -> bits4-7 | u8 | guessed |
| built-in EEPROM (password) | 0x4d | 1 | square kind | Kind of square Goku stands on; 0xf0/0xf1 = inside a town or place (then the position is saved as a place number). 1 on the start square, 4 two squares further on. Bits: char 23 (0x4d) bits0-3 -> bits0-3; char 26 (0x50) bits4-5 -> bits6-7; char 27 (0x51) bits4-5 -> bits4-5 | u8 | likely |
| built-in EEPROM (password) | 0x4e | 1 | area 0x8ff | Area or chapter number (compared with 9 and 21 by the map code); 0 in all natural saves. Bits: char 24 (0x4e) bits0-3 -> bits0-3; char 28 (0x52) bits4-5 -> bits6-7; char 29 (0x53) bits4-5 -> bits4-5 | u8 | guessed |
| built-in EEPROM (password) | 0x4f | 1 | special moves 1 | Special moves learned (bit flags); the loader also ORs level bits (level 10: 0x40, level 11: 0x48, level 12+: 0x4c). Bits: char 25 (0x4f) bits0-3 -> bits0-3; char 30 (0x56) bits4-5 -> bits6-7; char 31 (0x57) bits4-5 -> bits4-5 | bitflags | likely |
| built-in EEPROM (password) | 0x58 | 1 | special moves 2 | Special moves learned, second byte (bit flags). Bit 3 is in char 32 bit 5 (0x58), bits 4-7 in char 42 bits 2-5 (0x2c); bits 0-2 are not saved | bitflags | likely |
| built-in EEPROM (password) | 0x5c | 1 | pos a | Map position, first rotated coordinate: (x + y - 64) / 2, where x and y are the map square coordinates. 0 when Goku is inside a place | u8 (6 bits) | confirmed |
| built-in EEPROM (password) | 0x5d | 1 | pos b | Map position, second rotated coordinate: (y - x + 64) / 2; when Goku is inside a place, the place number instead | u8 (6 bits) | confirmed |
| built-in EEPROM (password) | 0x58 | 1 | flags 08f4 | Event flags (RAM 08f4): bit 3 in char 32 bit 4, bits 1-2 in char 33 bits 4-5, bits 6-7 in char 34 bits 4-5, bits 4-5 in char 35 bits 4-5; bit 0 is not saved | bitflags | guessed |
| built-in EEPROM (password) | 0x5e | 4 | flags 08f9 08fb | Three more flag bytes (RAM 08f9, 08fa, 08fb) spread 2 bits at a time over chars 38-41: char 38+k bits 0-1 = 08f9 bits 2k..2k+1, bits 2-3 = 08fa, bits 4-5 = 08fb | bitflags | guessed |
| built-in EEPROM (password) | 0x2c | 2 | password check | Password check: 8-bit hash of chars 0-41 (each step: h = table[h] + char, running byte sum), top 2 bits in char 42 bits 0-1, low 6 bits in char 43. Checked when the password is typed in; not checked when loading from console memory (the memory checksum covers that) | hash8 | confirmed |
| built-in EEPROM (password) | - | 0 | unsaved bits | Not saved: bits 0-2 of special_moves_2 and bit 0 of flags_08f4; max HP and max W are not stored but looked up from the level when loading; status bytes 27 and 29 are dead padding (always 0, never read or written by the encoder/decoder) | - | confirmed |

## Saved fields (1)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0bd7-0c02 | 44 | pw_codes | code f000:4873/c000:d267 (dx=0bd7), d000:3650-3800; diff test saves | d000:34d0, f000:054e (load), password keyboard f000:bf14 |

## Game code that changes saved values (22)

| Address | Name | Updates |
|---|---|---|
| f000:08d1 | ieep_read_word | dx |
| f000:0902 | ieep_write_word | EEPROM word bx |
| f000:0880 | ieep_read_slot | 10 bytes at dx |
| f000:08a3 | ieep_write_slot | slot cx (tag word 6cx = bx,  then 5 words) |
| f000:0772 | ieep_slot_age_touch | EEPROM bytes 0x00-0x06 (slot ages) |
| f000:06da | byte_sum16 | ax |
| f000:071b | ieep_owner_check | ax (0 = slots 3-7 all tagged bx) |
| f000:0628 | save_block_write | EEPROM 0x24-0x5f (+ages) |
| f000:054e | save_block_read | 0bd7 buffer |
| f000:4860 | menu_save | EEPROM via f000:0628; 1072 status |
| d000:34d0 | password_encode | 0bb4-0bd6,  0bd7-0c02,  0c03-0c2e |
| d000:382e | password_hash | 0c2f |
| f000:c3eb | password_decode | 0bb4-0bd6,  08e1-0903,  08fd/08fe,  090c/090d,  105b,  105c,  108a (+level move bits: lv10 0x40,  lv11 0x48,  lv12+ 0x4c; item hi-nibble cap 9) |
| c000:d10c | boot_save_probe | 053b (save present flag) |
| c000:d262 | continue_from_memory | 0bd7 -> status |
| f000:c97a | special_password_presets | 08e1-0903 preset blocks |
| f000:275d | training_add | 08e8-08ea (cap 999999) |
| d000:00f0 | status_draw | stat digits on screen rows |
| c000:c8b3 | stat_points_calc | 102f = level*5+10 - stats |
| f000:476a | text_print | screen text/numbers |
| f000:3cbd | num_to_digits | digit string for print |
| f000:c8ea | special_pw_set | 108a = special id |
