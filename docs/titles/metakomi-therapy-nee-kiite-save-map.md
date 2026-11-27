---
id: metakomi-therapy-nee-kiite-save-map
title: "Metakomi Therapy: Nee Kiite! — Save map"
sidebar_label: "Save map"
slug: /titles/metakomi-therapy-nee-kiite-save-map
---

# Metakomi Therapy: Nee Kiite!: save map

Part of [Metakomi Therapy: Nee Kiite!](/titles/metakomi-therapy-nee-kiite#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/metakomi-therapy-nee-kiite/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/metakomi-therapy-nee-kiite/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/metakomi-therapy-nee-kiite/metakomi-therapy-nee-kiite.sram), [console's built-in EEPROM (128 bytes)](/saves/metakomi-therapy-nee-kiite/metakomi-therapy-nee-kiite.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (23 fields, 15 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 8 | signature | The text "YOUYOU00". Checked when the game boots; if it does not match, the whole save is wiped and rebuilt (new game with the first-meeting introduction). A save whose first six bytes are two alternating letters is reported as a different-version save | ASCII | confirmed |
| cartridge SRAM | 0008 | 1 | person count | How many people the game knows (you and everyone you have told it about), 0-40; the name list and the record area are used up to this count | u8 | confirmed |
| cartridge SRAM | 0009 | 32 | story flags | On/off story flags. The game places flag n at byte 9+8*n, bit (n mod 8) (it multiplies by 8 instead of dividing, ROM bytes C1 E0 03), so only flags 0-3 fall inside this block, at 0009 bit 0, 0011 bit 1, 0019 bit 2, 0021 bit 3; higher flag numbers would land on later fields | bitflags | confirmed |
| cartridge SRAM | 0021 | 1 | flag 3: introduction finished | Bit 3 is set when the opening introduction ends; when the game boots it picks the returning-visitor greeting (set) or the first-meeting introduction (clear) | bitflags (bit 3) | confirmed |
| cartridge SRAM | 0029 | 8 | story counters 0-3 | Story counters 0-3 (two bytes each), never seen non-zero | u16le x4 | likely |
| cartridge SRAM | 0031 | 2 | story counter 4 | Story progress marker: 50 at the start of the game, then 19, 20, 21 as conversations are finished. Read during the boot resume flow (frame 1082) through the script-operand reader. Exact topic mapping not identified | u16le | likely |
| cartridge SRAM | 0033 | 2 | story counter 5 | Story counter set to 50 at the start of the game and never changed since; read at boot together with counter 4. Meaning unknown | u16le | guessed |
| cartridge SRAM | 0035 | 52 | story counters 6-31 | Remaining story counters, all zero in every save seen | u16le x26 | likely |
| cartridge SRAM | 0069 | 640 | people list (names as shown) | 40 entries of 16 bytes: the name the game calls each person, up to 8 characters of 2 bytes each, padded with F0 00. Entry n belongs to person n (entry 0 is you). The entry after the last person holds "others" (new-person choice in the who-is-it menu). Entries 0 and 1 are copied to work memory at boot for the dialogue | 2-byte font codes (JIS X 0208: code-0xF000, kanji code-0xF200+1410), F0 00 = end | confirmed |
| cartridge SRAM | 02e9 | 120 | text slots | 8 slots of 15 bytes for free text the story keeps (typed by the player); first byte FF = empty. Exact use not identified | 1-byte character codes, FF = end | likely |
| cartridge SRAM | 0361 | 27680 | person records | 40 records of 692 (0x2B4) bytes, record n at 0361 + n*0x2B4 belongs to person n; layout in the following rows. Unused records are FF with 8 zero bytes at the end | see rows below | confirmed |
| cartridge SRAM | 0361 | 8 | record: family name | Real-name part 1 of the person, up to 8 characters, FF = end. Bytes after the end can echo stale text-input leftovers (the writer has no end check) | 1-byte character codes (ROM font table e800:5ae0), FF end | confirmed |
| cartridge SRAM | 0369 | 8 | record: given name | Real-name part 2 of the person, up to 8 characters, FF = end; same stale-echo quirk as the family name | 1-byte character codes, FF end | confirmed |
| cartridge SRAM | 0371 | 8 | record: called name | The name the game calls the person (same text as the people-list entry, one byte per character); used to find an existing person by name | 1-byte character codes, FF end | confirmed |
| cartridge SRAM | 0379 | 1 | record: sex and blood type | High 4 bits: sex (0 = boy, 1 = girl). Low 4 bits: blood type (0=A, 1=B, 2=O, 3=AB). F on either side = not told | nibbles | confirmed |
| cartridge SRAM | 037a | 2 | record: birthday | Birthday: bits 0-4 day, bits 5-8 month, bits 9-15 year minus 1900; FFFF = not told | u16le bitfield | confirmed |
| cartridge SRAM | 037c | 7 | record: phone number | Phone number, two digits per byte (high 4 bits first), up to 14 digits, nibble F = end. Stored nibble n shows as digit (n+1) mod 10 (the digit characters sit in the font table in 1-9,0 order) | packed nibbles | likely |
| cartridge SRAM | 0383 | 2 | record: spare u16 | 2-byte value read by the field-7 getter; no writer exists (setter table entry 7 is empty) and it is FFFF in every save | u16le | likely |
| cartridge SRAM | 0385 | 456 | record: relationships | 24 entries of 19 bytes, one per other person this person is linked to: byte 0 = other person number (FF = empty slot); byte 1 = relationship type (low 6 bits index the ROM word list: best friend, lover, siblings, stranger...); byte 2 = feeling (low 6 bits: love, hate, like...); byte 3 = text flag (FF = no text, else 12-char text follows); bytes 4-15 = "what happened" text (up to 12 characters); bytes 16-18 = the last three shared happenings, newest first (each indexes the ROM event list) | mixed u8 indices + 1-byte character text | confirmed |
| cartridge SRAM | 054d | 192 | record: profile answers | 24 short text answers of 8 characters each (hobby, address, special skill and other profile questions), indexed by question number; first byte FF = not told. Same stale-echo quirk as names | 1-byte character codes, FF end | confirmed |
| cartridge SRAM | 060d | 8 | record: trailer | 8 zero bytes (reserved). Zeroed when the cartridge is formatted and when a person is added or removed; never non-zero in any save and never read at boot, so not a checksum | zero bytes | confirmed |
| cartridge SRAM | 6f81 | 4223 | link transfer area | Scratch for cable exchanges with another WonderSwan: received packets (240- or 173-byte blocks, one person record per four 173-byte blocks) land here before merging, plus a 32-entry roster table at 0x779D. Untouched (all FF) unless a cable exchange happens | raw | likely |
| built-in EEPROM | 0000 | 128 | not used | The game never changes the console's internal memory (it holds only console owner data); identical in every save | - | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (51)

| Address | Name | Updates |
|---|---|---|
| e000:3b14 | save_check_signature | returns 1 valid / 2 other-version pattern / 0 invalid |
| e000:3b77 | save_format | whole SRAM: FF fill,  0000-0068=0,  names F0 00,  record trailers 0,  signature |
| e000:3bd2 | story_counter_set | SRAM 0029+2n (n&lt;32) |
| e000:3bee | story_counter_get | AX |
| e000:3c04 | flag_set | SRAM 0009+8n bit n%8 (shift-left quirk) |
| e000:3c2d | flag_clear | SRAM 0009+8n bit n%8 |
| e000:3c58 | flag_test | AL |
| e000:3c7b | names01_to_ram | RAM 1ccd |
| e000:3cb0 | person_count_get | AL |
| e000:3cbc | knowledge_percent | AX = filled*100/(count*per) |
| e000:4133 | person_add_or_find | SRAM 0069 entry,  record+0x10,  0008,  "others" entry |
| e000:4210 | person_remove | shifts records + names up,  0008-1,  renumbers links |
| e000:43ee | relationship_find | BX = entry or 0 (+status) |
| e000:4411 | relationship_find_or_add | BX = entry (writes byte 0 into empty slot) or 0 (+status) |
| e000:439c | font_code_to_byte | AL = 1-byte code (index) or FF |
| e000:437b | font_byte_to_code | AX = 2-byte code |
| e000:4349 | font_bytes_to_text | 2-byte text at DI from 1-byte at ES:SI (stops at FF) |
| e000:43bf | number_to_text | decimal digits as 2-byte text at DI (F0 CB+digit) |
| e000:470e | person_field_set | record fields 0-14 via table e000:46f0 (7/12/13 = NULL) |
| e000:4458 | person_field_get | RAM/registers |
| e000:473f | field_set_family | record+0x00,  8 bytes (no end check) |
| e000:4761 | field_set_given | record+0x08,  8 bytes (no end check) |
| e000:4783 | field_set_called | record+0x10 + people-list entry |
| e000:47c6 | field_set_sex | record+0x18 high nibble |
| e000:47d6 | field_set_blood | record+0x18 low nibble |
| e000:47e3 | field_set_birthday | record+0x19 u16 |
| e000:47e8 | field_set_phone | record+0x1B,  7 packed bytes (code-0xDC per nibble) |
| e000:4822 | field_set_rel_type | rel byte 1 |
| e000:482f | field_set_rel_feeling | rel byte 2 |
| e000:483c | field_set_rel_text | rel byte 3 + 12 text bytes |
| e000:4861 | field_set_rel_recent | rel bytes 16-18 (shift,  newest at 16) |
| e000:4877 | field_set_profile | record+0x1EC+8*question,  8 bytes |
| e000:455a | field_get_phone | 2-byte text at 1c0d (nibble+0xDC) |
| e000:45a1 | field_get_spare | DX = u16 |
| e000:45a6 | field_get_rel_type | 2-byte name at 1c0d via ROM e800:426b |
| e000:45f1 | field_get_rel_feeling | 2-byte name at 1c0d via ROM e800:41cb |
| e000:463c | field_get_rel_text | 2-byte text at 1c0d (empty if byte 3 = FF) |
| e000:466d/4674/467b | field_get_rel_recent | 2-byte name at 1c0d via ROM e800:440b |
| e000:40a2 | duplicate_name_check | AX |
| e000:4f00 | text_slot_set | SRAM 02e9+15n |
| e000:4f2a | text_slot_get | RAM/AX |
| e000:4f6d | text_slot_clear | SRAM 02e9+15n = FF |
| e000:5092 | link_send_prepare | RAM 02e1 packet |
| e000:518a | link_receive_store | SRAM 6f81 area / RAM 1c0d / 1d42 |
| e000:52e5 | link_merge_person | person record fields |
| e000:5699 | link_validate | AL |
| e000:5a39 | roster_invalidate_byte0 | SRAM 0x779D table byte 0 = FF where byte 1 >= count |
| e000:210d | script_operand_fetch | AX; SI += 2 |
| e000:20eb | boot_save_check_op | AX |
| e000:1966 | script_assign_op | dispatch |
| e000:1fee/1ff6 | script_flag_ops | - |
