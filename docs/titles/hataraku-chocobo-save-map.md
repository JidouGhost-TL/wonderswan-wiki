---
id: hataraku-chocobo-save-map
title: "Hataraku Chocobo — Save map"
sidebar_label: "Save map"
slug: /titles/hataraku-chocobo-save-map
---

# Hataraku Chocobo: save map

Part of [Hataraku Chocobo](/titles/hataraku-chocobo#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/hataraku-chocobo/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/hataraku-chocobo/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/hataraku-chocobo/hataraku-chocobo.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (37 fields, 14 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| sram | 0x7700/0x7B00+0x000 | 1 | format mark | Format mark, always 12 | u8; constant 0x0C in erased, early and ranch saves | confirmed |
| sram | 0x7700/0x7B00+0x001 | 3 | reserved 001 | Reserved | u8; always 0xFF | confirmed |
| sram | 0x7700/0x7B00+0x004 | 4 | progress zero 0 | Early progress flags, zero once ranch menu exited | u8; 0x00 in ranch saves, 0xFF before | likely |
| sram | 0x7700/0x7B00+0x008 | 1 | counter a | Progress counter, 6 after ranch menu exit | u8; 0x06 in ranch saves, 0xFF before | likely |
| sram | 0x7700/0x7B00+0x009 | 7 | progress zero 1 | Early progress flags, zero once ranch menu exited | u8; 0x00 in ranch saves, 0xFF before | likely |
| sram | 0x7700/0x7B00+0x010 | 1 | flag b | Progress flag, 1 after ranch menu exit | u8; 0x01 in ranch saves, 0xFF before | likely |
| sram | 0x7700/0x7B00+0x011 | 39 | progress zero 2 | Early progress flags, zero once ranch menu exited | u8; 0x00 in ranch saves, 0xFF before | likely |
| sram | 0x7700/0x7B00+0x038 | 36 | reserved 038 | Reserved | u8; always 0xFF in saved slots | confirmed |
| sram | 0x7700/0x7B00+0x05C | 1 | flag ranch | Ranch-visit flag, 0 after ranch menu exit | u8; 0x00 in ranch saves, 0xFF before | guessed |
| sram | 0x7700/0x7B00+0x05D | 5 | reserved 05d | Reserved | u8; always 0xFF | confirmed |
| sram | 0x7700/0x7B00+0x062 | 1 | counter ranch 1 | Ranch counter, 1 after ranch menu exit | u8; 0x01 in ranch saves, 0xFF before | guessed |
| sram | 0x7700/0x7B00+0x063 | 5 | reserved 063 | Reserved | u8; always 0xFF | confirmed |
| sram | 0x7700/0x7B00+0x068 | 1 | counter ranch 2 | Ranch counter, 2 after ranch menu exit | u8; 0x02 in ranch saves, 0xFF before | guessed |
| sram | 0x7700/0x7B00+0x069 | 63 | reserved 069 | Reserved | u8; always 0xFF in saved slots | confirmed |
| sram | 0x7700/0x7B00+0x0A8 | 3 | triple a | Counter triple 20,3,3 after ranch menu exit | u8[3]; 0x14,0x03,0x03 in ranch saves, 0xFF before | guessed |
| sram | 0x7700/0x7B00+0x0AB | 5 | zero 0ab | Padding | u8; 0x00 in ranch saves, 0xFF before | likely |
| sram | 0x7700/0x7B00+0x0B0 | 8 | header b0 | Record header, 16 followed by zeros | u8; 0x10 + 7x 0x00 in ranch saves, 0xFF before | guessed |
| sram | 0x7700/0x7B00+0x0B8 | 8 | header b8 | Record header, 16 followed by zeros | u8; 0x10 + 7x 0x00 in ranch saves, 0xFF before | guessed |
| sram | 0x7700/0x7B00+0x0C0 | 72 | table1 | Progress table 1, nine 8-byte records | 9x u8[8]; bytes 3-4 are 0x00 when the record is active, 0xFF when empty | likely |
| sram | 0x7700/0x7B00+0x108 | 512 | unused 108 | Unused | u8; always 0xFF | confirmed |
| sram | 0x7700/0x7B00+0x308 | 28 | flag block | Story flag block | u8 flags; programmed from 0xFF to 0x00 as the story advances (some at first save, more at ranch exit) | likely |
| sram | 0x7700/0x7B00+0x324 | 19 | zero 324 | Padding | u8; always 0x00 | confirmed |
| sram | 0x7700/0x7B00+0x337 | 2 | const 07 | Constant marker | u8; always 0x07,0x07 | confirmed |
| sram | 0x7700/0x7B00+0x339 | 1 | campaign started | Story-started flag | u8; 0x01 once story progress saved, 0x00 in erased saves | likely |
| sram | 0x7700/0x7B00+0x33A | 10 | zero 33a | Padding | u8; always 0x00 | confirmed |
| sram | 0x7700/0x7B00+0x344 | 3 | triple b | Counter triple 20,3,3 once story progress saved | u8[3]; 0x14,0x03,0x03 in story saves, 0xFF erased | guessed |
| sram | 0x7700/0x7B00+0x347 | 5 | zero 347 | Padding | u8; 0x00 in story saves, 0xFF erased | likely |
| sram | 0x7700/0x7B00+0x34C | 8 | header 4c | Record header, 16 followed by zeros | u8; 0x10 + 7x 0x00 in story saves, 0xFF erased | guessed |
| sram | 0x7700/0x7B00+0x354 | 8 | header 54 | Record header, 16 followed by zeros | u8; 0x10 + 7x 0x00 in story saves, 0xFF erased | guessed |
| sram | 0x7700/0x7B00+0x35C | 72 | table2 | Progress table 2, nine 8-byte records | 9x u8[8]; bytes 3-4 are 0x00 when the record is active, 0xFF when empty | likely |
| sram | 0x7700/0x7B00+0x3A4 | 12 | id list | ID list, six 2-byte entries | u8 pairs 0x80+id (observed ids 14,72,173,189,191,198); 0xFF when empty | likely |
| sram | 0x7700/0x7B00+0x3B0 | 2 | list trailer | List trailer | u8; 0x08,0x01 in story saves, 0xFF erased | guessed |
| sram | 0x7700/0x7B00+0x3B2 | 76 | zero 3b2 | Reserved | u8; 0x00 in story saves, 0xFF erased | likely |
| sram | 0x7700/0x7B00+0x3FE | 1 | magic | Validity magic, always 75 (letter K) | u8; loader rejects the slot unless this is 0x4B | confirmed |
| sram | 0x7700/0x7B00+0x3FF | 1 | checksum | Checksum: low byte of the sum of the other 1023 slot bytes | u8; (sum of +0x000..+0x3FE) mod 256 | confirmed |
| sram | 0x7B00 | 1024 | slot1 | Backup copy of slot 0 | same layout as slot 0; always byte-identical | confirmed |
| sram | 0x0210 | 1024 | live window | Live copy of the saved data used by the game while playing | same layout as a slot; checksum byte holds the last computed value | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM:0x7700 | 1024 | save_slot0 | boot reads 0x7700-0x7AFF at frame 16 (PC 2000:2406); code ROM0:22312 stores it, ROM0:223E9 verifies+loads it | op_save_write |
| SRAM:0x7B00 | 1024 | save_slot1 | code ROM0:22387 stores it; loader falls back to it when slot 0 fails; identical in all 286 saves | op_save_write |

## Game code that changes saved values (9)

| Address | Name | Updates |
|---|---|---|
| ROM0 0x22312 (CS:IP 2000:2312) | op_save_write | SRAM:060E/060F (magic,  checksum cell),  SRAM:7700-7AFF slot 0,  SRAM:7B00-7EFF slot 1 |
| ROM0 0x223E9 (CS:IP 2000:23E9) | op_save_load | SRAM:0210-060F live window (on success); AX = 1 loaded / 0 no save |
| ROM0 0x21FAF (CS:IP 2000:1FAF) | op_memfill | SRAM range [SI+2]+0x10,  [SI+6] bytes |
| ROM0 0x221CB (CS:IP 2000:21CB) | op_memcopy | SRAM range DI (live 0x2B8,  96 bytes at ranch exit) |
| ROM0 0x222AD (CS:IP 2000:22AD) | op_arrayset | SRAM bytes from DI (live 0x26C: values 0, 1, 2 at ranch exit) |
| ROM0 0x24D3A (CS:IP 2000:4D3A) | op_flag_set | SRAM:0010 bit 7 (load-result flag) |
| (unlocated) | script_dispatcher | invokes the opcode handlers above |
| (unlocated) | live_init | SRAM:0210-060F template (0x0C header,  0xFF fill,  0x4B at 0x60E) |
| (unlocated) | erase_init | SRAM:7700-7AFF + 7B00-7EFF erased template (valid checksums,  no story flags) |
