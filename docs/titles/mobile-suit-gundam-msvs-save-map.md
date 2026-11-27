---
id: mobile-suit-gundam-msvs-save-map
title: "Mobile Suit Gundam MSVS — Save map"
sidebar_label: "Save map"
slug: /titles/mobile-suit-gundam-msvs-save-map
---

# Mobile Suit Gundam MSVS: save map

Part of [Mobile Suit Gundam MSVS](/titles/mobile-suit-gundam-msvs#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/mobile-suit-gundam-msvs/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/mobile-suit-gundam-msvs/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/mobile-suit-gundam-msvs/mobile-suit-gundam-msvs.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (68 fields, 54 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x7000 | work memory | Game working memory (the game uses battery memory as extra RAM). Not the save itself; the live copy of the save image at 0x0B2E-0x0E21 and the live variables it is built from also sit here, but at power-on the game reloads them from the save slots below | - | confirmed |
| cartridge SRAM | 0x7000 | 0x1 | slotA start mark | Start marker of save copy A, always 0x02; the copy is rejected if it differs | u8 | confirmed |
| cartridge SRAM | 0x7001 | 0x2 | slotA length | Length of the save image that follows: 0x02F4 (756) bytes | u16le | confirmed |
| cartridge SRAM | 0x7003 | 0x2F4 | save image | Save image (756 bytes), a byte-for-byte copy of the packed image at work memory 0x0B2E. Rows below give its fields at copy A | struct | confirmed |
| cartridge SRAM | 0x7003 | 0x1 | ms deck1 type | Mobile suit in deck slot 1: index into the suit catalogue (slots past the deck count hold 0). Observed suits: 29 (MS-06F), 2 (RX-75), 36 (MS-06M) | u8 (catalogue index) | confirmed |
| cartridge SRAM | 0x7004 | 0x8 | ms deck1 specs a | Fixed suit data copied from catalogue entry bytes +0x2A..+0x31; individual bytes not decoded | bytes | confirmed |
| cartridge SRAM | 0x700C | 0x15 | ms deck1 specs b | Fixed suit data copied from catalogue entry bytes +0x34..+0x48 (the copy skips +0x32..+0x33); individual bytes not decoded | bytes | confirmed |
| cartridge SRAM | 0x7021 | 0x1 | ms deck1 part count | How many compatible-part entries are listed in the next field (0-6) | u8 | confirmed |
| cartridge SRAM | 0x7022 | 0x6 | ms deck1 parts | Catalogue indexes compatible with this suit (every entry whose key byte +0x49 equals the suit type + 1); unused tail is 0 | u8[6] | confirmed |
| cartridge SRAM | 0x7028 | 0xA | ms deck1 runtime | Battle state, cleared to zero when the record is built; zero in every observed save | bytes | guessed |
| cartridge SRAM | 0x7032 | 0x1 | ms deck2 type | Mobile suit in deck slot 2, as slot 1 | u8 (catalogue index) | confirmed |
| cartridge SRAM | 0x7033 | 0x8 | ms deck2 specs a | Fixed suit data, as slot 1 | bytes | confirmed |
| cartridge SRAM | 0x703B | 0x15 | ms deck2 specs b | Fixed suit data, as slot 1 | bytes | confirmed |
| cartridge SRAM | 0x7050 | 0x1 | ms deck2 part count | Compatible-part count, as slot 1; observed 1 | u8 | confirmed |
| cartridge SRAM | 0x7051 | 0x6 | ms deck2 parts | Compatible-part indexes, as slot 1; observed (3) | u8[6] | confirmed |
| cartridge SRAM | 0x7057 | 0xA | ms deck2 runtime | Battle state, as slot 1 | bytes | guessed |
| cartridge SRAM | 0x7061 | 0x1 | ms deck3 type | Mobile suit in deck slot 3, as slot 1 | u8 (catalogue index) | confirmed |
| cartridge SRAM | 0x7062 | 0x8 | ms deck3 specs a | Fixed suit data, as slot 1 | bytes | confirmed |
| cartridge SRAM | 0x706A | 0x15 | ms deck3 specs b | Fixed suit data, as slot 1 | bytes | confirmed |
| cartridge SRAM | 0x707F | 0x1 | ms deck3 part count | Compatible-part count, as slot 1; observed 0 | u8 | confirmed |
| cartridge SRAM | 0x7080 | 0x6 | ms deck3 parts | Compatible-part indexes, as slot 1; observed empty | u8[6] | confirmed |
| cartridge SRAM | 0x7086 | 0xA | ms deck3 runtime | Battle state, as slot 1 | bytes | guessed |
| cartridge SRAM | 0x7090 | 0x1 | ms deck4 type | Mobile suit in deck slot 4, as slot 1 (empty here) | u8 (catalogue index) | confirmed |
| cartridge SRAM | 0x7091 | 0x8 | ms deck4 specs a | Fixed suit data, as slot 1 (zero here) | bytes | confirmed |
| cartridge SRAM | 0x7099 | 0x15 | ms deck4 specs b | Fixed suit data, as slot 1 (zero here) | bytes | confirmed |
| cartridge SRAM | 0x70AE | 0x1 | ms deck4 part count | Compatible-part count, as slot 1 (zero here) | u8 | confirmed |
| cartridge SRAM | 0x70AF | 0x6 | ms deck4 parts | Compatible-part indexes, as slot 1 (zero here) | u8[6] | confirmed |
| cartridge SRAM | 0x70B5 | 0xA | ms deck4 runtime | Battle state, as slot 1 | bytes | guessed |
| cartridge SRAM | 0x70BF | 0x1 | ms deck5 type | Mobile suit in deck slot 5, as slot 1 (empty here) | u8 (catalogue index) | confirmed |
| cartridge SRAM | 0x70C0 | 0x8 | ms deck5 specs a | Fixed suit data, as slot 1 (zero here) | bytes | confirmed |
| cartridge SRAM | 0x70C8 | 0x15 | ms deck5 specs b | Fixed suit data, as slot 1 (zero here) | bytes | confirmed |
| cartridge SRAM | 0x70DD | 0x1 | ms deck5 part count | Compatible-part count, as slot 1 (zero here) | u8 | confirmed |
| cartridge SRAM | 0x70DE | 0x6 | ms deck5 parts | Compatible-part indexes, as slot 1 (zero here) | u8[6] | confirmed |
| cartridge SRAM | 0x70E4 | 0xA | ms deck5 runtime | Battle state, as slot 1 | bytes | guessed |
| cartridge SRAM | 0x70EE | 0x1 | ms deck count | Number of mobile suits in the deck (3 in the observed saves) | u8 | confirmed |
| cartridge SRAM | 0x70EF | 0x4 | money | Money. Purchases are refused when the price is above it, purchases subtract from it, battle rewards add to it; kept between 0 and 9,999,999. Observed value: 2600 | u32le | confirmed |
| cartridge SRAM | 0x70F3 | 0x1 | unknown b1e | Unknown byte (copied from work 0x0B1E); 0 in every observed save | u8 | guessed |
| cartridge SRAM | 0x70F4 | 0x1 | progress level | Progress level: the shop list only offers suits whose required level (catalogue byte +0x4F) is at or below this value; at load a value of 22 or more switches a game mode flag. 0 in the observed saves | u8 | likely |
| cartridge SRAM | 0x70F5 | 0x1 | special unlock bits | Bit flags that unlock special catalogue entries (bit 0 for entry 0x47, bit 1 for entry 0x46). 0 in the observed saves | bitflags | likely |
| cartridge SRAM | 0x70F6 | 0x4C | ms type flags a | One byte per catalogue suit (76 entries): 1 = available. Entries whose part-key (catalogue +0x49) is 0 are flagged here once their level and requirement gates pass; a start-up input code sets all 76 to 1 together with 100000 money. Observed set: 0, 2, 10, 28, 36, 59 | u8[76] | likely |
| cartridge SRAM | 0x7142 | 0x4C | ms type flags b | One byte per catalogue suit (76 entries): 1 = available as a compatible part. Part-type entries (nonzero part-key +0x49) are flagged here under the same gates. Observed set: 29, 30, 35 | u8[76] | likely |
| cartridge SRAM | 0x718E | 0x156 | pilots | Three pilot records of 0x72 (114) bytes: pilot n (1..3) at 0x718E + (n-1)*0x72. Rows below give pilot 1; pilots 2 and 3 use the same layout | struct[3] | confirmed |
| cartridge SRAM | 0x718E | 0x1 | pilot1 registered | 1 = this pilot slot is registered (0 = empty; empty slots keep Status and the COM/VS modes greyed out) | u8 | confirmed |
| cartridge SRAM | 0x718F | 0x2B | pilot1 name | Pilot name, up to 43 bytes, rest filled with 0xFF. Each hiragana character is the byte 0x26 followed by the half-width katakana code of the same sound (JIS X 0201), with a separate 0xDE for the voiced mark: "a" = 26 B1, "azo" = 26 B1 26 BF DE | bytes (0x26 + JIS X 0201 kana), 0xFF fill | confirmed |
| cartridge SRAM | 0x71BA | 0x1 | pilot1 portrait | Portrait chosen on the character select screen, 0-based in reading order (0 = top left, 3 = second row right) | u8 | confirmed |
| cartridge SRAM | 0x71BB | 0x1 | pilot1 age | Age; also split by dice rolls over the four attack stats at registration | u8 | confirmed |
| cartridge SRAM | 0x71BC | 0x1 | pilot1 career | Career chosen at registration: 0 civilian, 1 MS cadet, 2 MS soldier, 3 space airman, 4 ground armour, 5 navy sailor; decides the starting rank and stat rolls | u8 | confirmed |
| cartridge SRAM | 0x71BD | 0x1 | pilot1 rank | Rank: 0 private 2nd class, 1 private 1st class; higher values not seen | u8 | confirmed |
| cartridge SRAM | 0x71BE | 0x1 | pilot1 mission ability | Mission ability, shown on Status; always set to 50 at registration | u8 | confirmed |
| cartridge SRAM | 0x71BF | 0x1 | pilot1 personality | Personality: 1 normal, 2 aggressive; rolled at registration | u8 | confirmed |
| cartridge SRAM | 0x71C0 | 0x1 | pilot1 intuition | Intuition: a dice roll plus a career base (60/30/40) | u8 | confirmed |
| cartridge SRAM | 0x71C1 | 0x1 | pilot1 piloting | Piloting attack: a career base plus an age share | u8 | confirmed |
| cartridge SRAM | 0x71C2 | 0x1 | pilot1 short range | Short-range attack: a career base plus an age share | u8 | confirmed |
| cartridge SRAM | 0x71C3 | 0x1 | pilot1 mid range | Mid-range attack: a career base plus an age share | u8 | confirmed |
| cartridge SRAM | 0x71C4 | 0x1 | pilot1 long range | Long-range attack: a career base plus an age share | u8 | confirmed |
| cartridge SRAM | 0x71C5 | 0x4 | pilot1 aptitude | Aptitude for space, ground, air, water, one byte each; a new pilot starts with 2 in all four, shown as C (careers 2-5 improve one to 1) | u8[4] | likely |
| cartridge SRAM | 0x71C9 | 0x10 | pilot1 ms potential | Potential per suit family, 16 bytes, all 0 for a new pilot (career 2 may set one to 0x14) | u8[16] | confirmed |
| cartridge SRAM | 0x71D9 | 0x15 | pilot1 unknown 4b | Unknown, 0 for a new pilot; bit 7 of the first byte gates special catalogue entries | bytes | guessed |
| cartridge SRAM | 0x71EE | 0x12 | pilot1 battle counters | Battle-result counters cleared at registration (one word, four words, three words, two bytes); writers not traced | bytes | guessed |
| cartridge SRAM | 0x72E4 | 0x2 | boot counter b0a | Boot counter: raised by one at every power-on (1 in the observed saves; reset to 0 at new game) | u16le | confirmed |
| cartridge SRAM | 0x72E6 | 0x1 | unknown a4c | Unknown byte copied from work 0x0A4C (0 in every observed save) | u8 | guessed |
| cartridge SRAM | 0x72E7 | 0x10 | signature | Text "GUNDAM MSVS V12" plus a zero byte, copied from the cartridge; compared after loading, a mismatch makes the game start fresh | ascii | confirmed |
| cartridge SRAM | 0x72F7 | 0x1 | slotA end mark | End marker, always 0x03 | u8 | confirmed |
| cartridge SRAM | 0x72F8 | 0x2 | slotA checksum | CRC-16/KERMIT (reflected polynomial 0x1021 i.e. 0x8408, start value 0, no final xor; check value of "123456789" = 0x2189) over 0x7001..0x72F7 (length, image and end marker, 0x2F7 bytes); stored low byte first. One-pilot saves: 0x9C51 | u16le | confirmed |
| cartridge SRAM | 0x72FA | 0x506 | unused a | Not written by the game (zero) | - | confirmed |
| cartridge SRAM | 0x7800 | 0x2FA | slotB copy | Copy B: same layout as copy A (0x7800 start mark, 0x7801 length, 0x7803 image, 0x7AF7 end mark, 0x7AF8 checksum); written right after copy A and used when copy A fails its checks | struct | confirmed |
| cartridge SRAM | 0x7AFA | 0x506 | unused b | Not written by the game (zero) | - | confirmed |
| console IEEP | 0x00 | 0x80 | not save data | The 128-byte console internal EEPROM carries no save data for this game: identical in every observed save | - | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x17000-172f9 | 0x2fa | sram_save_copy_a | code fd20:000d, fd20:0155; diffs; recomputed CRC | fd20:000d |
| SRAM window 0x17800-17af9 | 0x2fa | sram_save_copy_b | code fd20:00bb, fd20:017c; A==B in every valid save | fd20:000d |

## Game code that changes saved values (24)

| Address | Name | Updates |
|---|---|---|
| fd20:000d | save_write_copy | sram_save_copy_a (dl=0) / sram_save_copy_b (dl=1) |
| fd20:0155 | save_load_slot | save_image (dest ax:bx) |
| fd20:01bf | save_check_copy | - (returns 0 ok,  1 bad start,  2 bad end,  3 bad CRC) |
| d000:0543 | crc16_kermit_far | - (returns CRC in bx) |
| d000:055b | crc16_kermit_near | - (returns CRC in bx) |
| d000:056f | crc16_kermit_update | - (folds one byte into bx) |
| d446:0007 | save_pack_unpack | al=0: save_image then save_write_copy x2; al=1: live vars + loaded_signature |
| dd30:00b7 | boot_load_save | save_image,  live vars; new-game init when load fails |
| dd30:01a9 | save_new_game_init | clears pilots/deck/count/flags/counters,  rebuilds flags,  sets money,  builds 3 deck records |
| ecb0:00ce | pilot_register_stats | pilot_records[current_pilot_slot]: aptitude=2x4,  potential=0x16,  rank and stat rolls per career |
| ed10:0110 | pilot_register_finish | pilot_records counters +0x4B..+0x71 cleared,  then save_pack_unpack(al=0) |
| d000:d075 | deck_init_record | ms_deck[idx]: type,  catalogue spec copies,  part list,  zeroed runtime |
| d000:cefb | catalogue_filter_init | ms_type_flags_a/b |
| d000:2177 | rng_next | - (rolls; advances rng_seed) |
| ff07:0004 | far_memcpy | dest ax:bx |
| ff07:001f | far_memfill | dest ax:bx |
| d000:2af2 | ieep_read_word | - (returns EEPROM word) |
| d000:2b1f | ieep_write_word | console internal EEPROM |
| d000:2808 | ieep_dispatch | - |
| f5a0:00c9 (in f000:531f) | money_add_clamped | money |
| d8d0:0036 (in d000:7cc7) | money_spend | money |
| d7f0:00e1 (in d000:7cc7) | shop_price_check | - |
| d000:cf16 (in d000:cefb) | progress_gate | - (gates catalogue entry) |
| d000:001a | boot_bank_setup | SRAM bank mapping |
