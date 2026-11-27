---
id: one-piece-treasure-wars-2-buggy-land-e-youkoso-save-map
title: "One Piece: Treasure Wars 2: Buggy Land e Youkoso — Save map"
sidebar_label: "Save map"
slug: /titles/one-piece-treasure-wars-2-buggy-land-e-youkoso-save-map
---

# One Piece: Treasure Wars 2: Buggy Land e Youkoso: save map

Part of [One Piece: Treasure Wars 2: Buggy Land e Youkoso](/titles/one-piece-treasure-wars-2-buggy-land-e-youkoso#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/one-piece-treasure-wars-2-buggy-land-e-youkoso/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/one-piece-treasure-wars-2-buggy-land-e-youkoso/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `<save file> --fix -o <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/one-piece-treasure-wars-2-buggy-land-e-youkoso/one-piece-treasure-wars-2-buggy-land-e-youkoso.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (86 fields, 33 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM (32 KiB) | 0x0000 | 0x10 | unused | Never written by the game; stays zero | - | confirmed |
| cartridge SRAM (32 KiB) | 0x0010 | 0x10 | magic | Signature text "- OnePiece TW2 -"; if it does not match at power-on the whole save area is wiped and re-initialised | ascii | confirmed |
| cartridge SRAM (32 KiB) | 0x0020 | 0x2 | header check | Check word for the shared header 0x0022-0x00BB: bitwise NOT of the 16-bit sum of those 154 bytes | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0022 | 0x10 | header reserved | Inside the checked header but never copied to or from memory; always zero | - | confirmed |
| cartridge SRAM (32 KiB) | 0x0032 | 0x1e | header shuffle table | Shared table loaded into memory at power-on; holds a shuffled order of the 25 numbers 0-24 followed by zeros. Written once at first boot, never changes after. Probably the random layout of a 25-cell board | u8[30] | likely |
| cartridge SRAM (32 KiB) | 0x0050 | 0x60 | header progress | Shared progress and record area (same memory is also stored inside each game slot). After a slot is loaded, bits 0x1FFE of its first word are taken from this header copy. Two bytes change when stage 1 events happen | u8[96]/bitflags | likely |
| cartridge SRAM (32 KiB) | 0x00b0 | 0x2 | header sys0 | System flag word. Fresh boot value 0x0016. During play it reads 0x0517 or 0x8517: low bits 0x16 persist, 0x0501 is set fresh at the story menu, 0x8000 means the save was checked this power-on and is cleared again after the menu. The menu also sets 0x4080 live when a game exists to continue, but that never appears in saved headers | u16le bitflags | likely |
| cartridge SRAM (32 KiB) | 0x00b2 | 0x2 | header sys1 | Second system word, always 0xC000 once the save exists (set at first boot). The code can set a one-time bit 0x40 here, but that bit never appears in any played save | u16le | likely |
| cartridge SRAM (32 KiB) | 0x00b4 | 0x8 | header sys spare | Rest of the system block; zero in every played save | u8[8] | confirmed |
| cartridge SRAM (32 KiB) | 0x00bc | 0x2 | slotA0 check | Slot A0 is the frozen copy from the moment the stage started (written once, never again). Check word: bitwise NOT of the 16-bit sum of the next 0xABD bytes | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x00be | 0x2 | slotA0 in use | 1 means the slot holds a game, 0 means empty | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x00c0 | 0x1 | slotA0 game mode | Which game mode the slot belongs to; 0 in every played save (story mode, slot type A) | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x00c1 | 0x2 | slotA0 resume setting | Two stale bytes (0x53, 0x39): this slot is saved without refreshing them, so they show older values of a sound-setting byte. The live value is 0x39 in every in-play save | u8 x2 | likely |
| cartridge SRAM (32 KiB) | 0x00c3 | 0xd | slotA0 session misc | Stage-start values of the 13 session bytes (counters and flags described under the in-play slot); frozen. Includes the constant word 0x4000 at session+0x08 (file 0xC8) | mixed; see in-play slot | likely |
| cartridge SRAM (32 KiB) | 0x00d0 | 0x2 | slotA0 session flags | Session flag word, 0x1701 here as in every saved game: high byte echoes the system flags, low bit set by the load routine. Bit 0x0400 allows saving, 0x4000 picks the stage-start slot at load, 0x0080 marks a resumed game | u16le bitflags | likely |
| cartridge SRAM (32 KiB) | 0x00d2 | 0xa | slotA0 session misc2 | Stage-start values of 10 more session bytes; first byte copies bits 8-9 of the system flags (0x01), rest are the constants 01 07 07 07 07 00 00 00 00 | u8[10] | likely |
| cartridge SRAM (32 KiB) | 0x00dc | 0x4 | slotA0 resume state | Game-flow step to resume at (current, previous): 0002/0001, the stage-start steps | u16le x2 | confirmed |
| cartridge SRAM (32 KiB) | 0x00e0 | 0x6 | slotA0 session tail | Last session bytes, 00 00 00 00 01 01; first four are cleared by the pre-load routine | u8[6] | likely |
| cartridge SRAM (32 KiB) | 0x00e6 | 0x6a5 | slotA0 characters | 7 character records of 0xF3 bytes (layout as in the in-play slot). At stage start the first four are fresh and full, the fifth is empty and joins later, the last two stay empty | records u8 | likely |
| cartridge SRAM (32 KiB) | 0x078b | 0x98 | slotA0 board state | Stage-start values of the board block (layout as in the in-play slot): turn counter 0, empty event state, unused-table entries not yet marked | bytes | likely |
| cartridge SRAM (32 KiB) | 0x0823 | 0x60 | slotA0 progress copy | Copy of the shared progress area as it was when the stage started (still all zero); the header copy moves on | u8[96] | confirmed |
| cartridge SRAM (32 KiB) | 0x0883 | 0x10 | slotA0 area a72 | Memory 0x0A72-0x0A81; zero in every played save | u8[16] | likely |
| cartridge SRAM (32 KiB) | 0x0893 | 0x28 | slotA0 area a82 | Memory 0x0A82-0x0AA9; zero in every played save | u8[40] | likely |
| cartridge SRAM (32 KiB) | 0x08bb | 0x100 | slotA0 map layer 1 | First board map table; all zero in every played save (unused in story mode) | u8[256] | likely |
| cartridge SRAM (32 KiB) | 0x09bb | 0x100 | slotA0 map layer 2 | Second board map table: the filled static stage map, already present in the stage-start snapshot | u8[256] | likely |
| cartridge SRAM (32 KiB) | 0x0abb | 0x20 | slotA0 event flags | Stage event bits; none set yet at stage start | bitflags[32] | likely |
| cartridge SRAM (32 KiB) | 0x0adb | 0xa0 | slotA0 event log | Room for 40 4-byte event records; empty at stage start | records u8 | likely |
| cartridge SRAM (32 KiB) | 0x0b7b | 0x2 | slotA1 check | Slot A1 is the live in-play save (rewritten during play; this is what CONTINUE loads). Check word: bitwise NOT of the 16-bit sum of the next 0xABD bytes | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0b7d | 0x2 | slotA1 in use | 1 means the slot holds a game (offers CONTINUE), 0 means empty | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0b7f | 0x1 | slotA1 game mode | Which game mode the slot belongs to; 0 in every played save (story mode, slot type A) | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x0b80 | 0x2 | slotA1 resume setting | Copy of a sound-setting byte (0x39 in every in-play save), refreshed from live memory at each save | u8 x2 | likely |
| cartridge SRAM (32 KiB) | 0x0b82 | 0x1 | slotA1 turn flow | Turn or menu flow state: 00 at the first in-play save, 01 through mid-play, FF later. The forced save command only runs when this is 00 | u8 | likely |
| cartridge SRAM (32 KiB) | 0x0b83 | 0x3 | slotA1 session reserved3 | Three session bytes, always zero | u8[3] | confirmed |
| cartridge SRAM (32 KiB) | 0x0b86 | 0x1 | slotA1 round counter | Round counter rising by 2 per save (00 02 02 04 04 06 06), tracking the board turn counter | u8 | likely |
| cartridge SRAM (32 KiB) | 0x0b87 | 0x2 | slotA1 db8 word | Constant word 0x4000 (bytes 00 40) whenever the slot is in use, 0000 when empty. db8 is cleared at game init; db9=0x40 writer unknown. Not the session flags (those are at 0x0B8F) | u16le | likely |
| cartridge SRAM (32 KiB) | 0x0b89 | 0x1 | slotA1 event counter a | Small counter with a flag in bit 7: raised step by step to 5 between saves, used to look up display and sound data | u8 | likely |
| cartridge SRAM (32 KiB) | 0x0b8a | 0x1 | slotA1 event counter b | Second small counter, raised to 4 the same way | u8 | likely |
| cartridge SRAM (32 KiB) | 0x0b8b | 0x3 | slotA1 session reserved1 | Three session bytes, always zero | u8[3] | confirmed |
| cartridge SRAM (32 KiB) | 0x0b8e | 0x1 | slotA1 session flag byte | One session flag byte: FF through mid-play, 01 later | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0b8f | 0x2 | slotA1 session flags | Session flag word, 0x1701 in every saved game: high byte echoes the system flags, low bit set by the load routine. Bit 0x0400 allows saving, 0x4000 picks the stage-start slot at load, 0x0080 marks a resumed game | u16le bitflags | likely |
| cartridge SRAM (32 KiB) | 0x0b91 | 0x1 | slotA1 sysbits copy | Bits 8-9 of the system flags (0x01), copied at load time | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x0b92 | 0x8 | slotA1 session dc3 const7 | First byte is the sysbits copy dc3 (bits 10-11 of the system flags = 0x01, set by 5000:2e8e); the other seven bytes are the constants 07 07 07 07 00 00 00 | u8[8] | likely |
| cartridge SRAM (32 KiB) | 0x0b9a | 0x1 | slotA1 phase flag | Turn-phase flag alternating 07/00 between saves; board bytes change in step with it | u8 | likely |
| cartridge SRAM (32 KiB) | 0x0b9b | 0x4 | slotA1 resume state | Game-flow step to resume at on CONTINUE (current, previous): 001F/001E in every in-play save | u16le x2 | confirmed |
| cartridge SRAM (32 KiB) | 0x0b9f | 0x6 | slotA1 session tail | Last session bytes, 00 00 00 00 01 01; the first four are cleared by the pre-load routine | u8[6] | likely |
| cartridge SRAM (32 KiB) | 0x0ba5 | 0x6a5 | slotA1 characters | 7 character records of 0xF3 bytes (party members and board characters). Per record: +0 id, +4/+5 base HP/TP, +6 current HP (falls in fights), +8/+9 max HP/TP, +0x0E board position, +0x10 controller (01 human, FF computer, 00 unused), +0x11 record number; small per-character stats at +1/+3/+0x0A/+0x0B/+0x0F; the rest is per-character board and item data | records u8 | likely |
| cartridge SRAM (32 KiB) | 0x124a | 0x1 | slotA1 turn number | Turn counter 00 to 03 across mid-play saves; read right after a CONTINUE load | u8 | likely |
| cartridge SRAM (32 KiB) | 0x124b | 0x1 | slotA1 board reserved | One board byte, always zero in saves (compared live by code at 5000:3111/040b/5073, so it can be nonzero between saves) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x124c | 0x4 | slotA1 phase words a | Two alternating words tied to the turn phase (9800/3001 vs 480x/xxxx) | u8[4] | guessed |
| cartridge SRAM (32 KiB) | 0x1250 | 0x1 | slotA1 phase byte | Board phase byte: 00, 04, or 10 | u8 | likely |
| cartridge SRAM (32 KiB) | 0x1251 | 0x4 | slotA1 board const4 | Four constant board bytes (00 00 00 00 then FF marker follows) | u8[4] | likely |
| cartridge SRAM (32 KiB) | 0x1255 | 0x9 | slotA1 board const9 | Nine constant board bytes (FF 81 81 42 36 24 38 A8 34) | u8[9] | guessed |
| cartridge SRAM (32 KiB) | 0x125e | 0x6 | slotA1 round allotment | Three lockstep 16-bit counters (two here, one at 0x1272): 00F3, then 01E6, 02D9, reset to 0 | u16le x3 | guessed |
| cartridge SRAM (32 KiB) | 0x1264 | 0xe | slotA1 board ff14 | 14 bytes of FF padding | u8[14] | confirmed |
| cartridge SRAM (32 KiB) | 0x1272 | 0x2 | slotA1 round allotment c | Third word of the lockstep counters above | u16le | guessed |
| cartridge SRAM (32 KiB) | 0x1274 | 0x3 | slotA1 board zero3 | Three zero bytes | u8[3] | confirmed |
| cartridge SRAM (32 KiB) | 0x1277 | 0x1 | slotA1 phase flag b | Second phase flag byte: 00 or FF, matching the turn phase | u8 | likely |
| cartridge SRAM (32 KiB) | 0x1278 | 0x4 | slotA1 board zero4 | Four zero bytes | u8[4] | confirmed |
| cartridge SRAM (32 KiB) | 0x127c | 0x1 | slotA1 board const0f | Constant byte 0x0F | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x127d | 0x15 | slotA1 board zero21 | 21 zero bytes | u8[21] | confirmed |
| cartridge SRAM (32 KiB) | 0x1292 | 0xa | slotA1 progress marks | Five 2-byte progress counters (index + count) that move at every save, even saves that change nothing else; they advance against a data table and reset near zero when a new round starts | u8[10] | likely |
| cartridge SRAM (32 KiB) | 0x129c | 0xa | slotA1 board zero10 | 10 zero bytes | u8[10] | confirmed |
| cartridge SRAM (32 KiB) | 0x12a6 | 0x1 | slotA1 table count | Single byte 0x0D heading the table below; constant | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x12a7 | 0x10 | slotA1 used table | 16-entry shuffle of the numbers 0-15; entries gain bit 0x80 one group at a time as they are consumed (5 of 16 by late saves) | u8[16] | likely |
| cartridge SRAM (32 KiB) | 0x12b7 | 0x1 | slotA1 board zero1 | One zero byte | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x12b8 | 0x2 | slotA1 phase pair | Phase pair: 0000 normally, 0602 or 0902 exactly when the phase flag is set | u8[2] | likely |
| cartridge SRAM (32 KiB) | 0x12ba | 0x10 | slotA1 board zero16 | 16 zero bytes | u8[16] | confirmed |
| cartridge SRAM (32 KiB) | 0x12ca | 0x2 | slotA1 board zero2 | Two zero bytes | u8[2] | confirmed |
| cartridge SRAM (32 KiB) | 0x12cc | 0x1 | slotA1 phase flag c | Third phase flag byte: 00 or 02, matching the turn phase | u8 | likely |
| cartridge SRAM (32 KiB) | 0x12cd | 0x1 | slotA1 board zero1b | One zero byte | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x12ce | 0x4 | slotA1 round counts | Four per-round count bytes, rewritten most saves | u8[4] | guessed |
| cartridge SRAM (32 KiB) | 0x12d2 | 0x4 | slotA1 board zero4b | Four zero bytes | u8[4] | confirmed |
| cartridge SRAM (32 KiB) | 0x12d6 | 0x8 | slotA1 countdown8 | Constant countdown 07 06 05 04 03 02 01 00 | u8[8] | guessed |
| cartridge SRAM (32 KiB) | 0x12de | 0x1 | slotA1 board const85 | Constant byte 0x85 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x12df | 0x3 | slotA1 board zero3b | Three zero bytes | u8[3] | confirmed |
| cartridge SRAM (32 KiB) | 0x12e2 | 0x60 | slotA1 progress copy | Copy of the shared progress area, always identical to the header copy in this slot | u8[96] | confirmed |
| cartridge SRAM (32 KiB) | 0x1342 | 0x10 | slotA1 area a72 | Memory 0x0A72-0x0A81; zero in every played save | u8[16] | likely |
| cartridge SRAM (32 KiB) | 0x1352 | 0x28 | slotA1 area a82 | Memory 0x0A82-0x0AA9; zero in every played save | u8[40] | likely |
| cartridge SRAM (32 KiB) | 0x137a | 0x100 | slotA1 map layer 1 | First board map table; all zero in every played save (unused in story mode) | u8[256] | likely |
| cartridge SRAM (32 KiB) | 0x147a | 0x100 | slotA1 map layer 2 | Second board map table: a fixed stage map, filled by stage start (already in the a test save A0 snapshot) and never changed after; byte-identical in all 45 in-use A1 images | u8[256] | likely |
| cartridge SRAM (32 KiB) | 0x157a | 0x20 | slotA1 event flags | Stage event bits, only ever set, never cleared | u8[32] | likely |
| cartridge SRAM (32 KiB) | 0x159a | 0xa0 | slotA1 event log | Up to 40 event records of 4 bytes, appended during play (none at stage start, 10 by late saves, then stops). Kind 04 opens the log, kind 01 carries two parameter bytes, kind 03 is a plain marker | records u8 | likely |
| cartridge SRAM (32 KiB) | 0x163a | 0xa89 | slotB0 | Second slot type, used when the game mode byte is 1: check word (NOT of sum of next 0xA87 bytes), in-use word, a copy of the system word, then the same memory as slot A minus the 0x0A72 and 0x0A82 pieces. Empty in every played save | u16le + blocks | confirmed |
| cartridge SRAM (32 KiB) | 0x20c3 | 0xa89 | slotB1 | Second slot of type B, same layout as slot B0. Empty in every played save | u16le + blocks | confirmed |
| cartridge SRAM (32 KiB) | 0x2b4c | 0x54b4 | unused | Never written; zero | - | confirmed |
| built-in EEPROM | 0x0000 | 0x800 | unused | Not used by this game: 22 nonzero bytes near 0x60 are identical in every played save (console defaults), the game never writes here | - | confirmed |

## Saved fields (9)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM 0010-001f | 16 | sram_magic | code 4000:0000 test, 4000:0024 init | 4000:0024 |
| SRAM 0020-0021 | 2 | sram_header_check | code 4000:00bc/4000:008e; recomputed 385/385 | 4000:00bc |
| SRAM 0032-004f | 30 | sram_hdr_shuffle | code 4000:00fa/4000:0144 | 4000:00fa |
| SRAM 0050-00af | 96 | sram_hdr_progress | code 4000:00fa/4000:0144 | 4000:00fa |
| SRAM 00b0-00bb | 12 | sram_hdr_system | code 4000:00fa/4000:0144 | 4000:00fa |
| SRAM 00bc-0b7a | 2751 | sram_slotA0 | code 4000:0182 AX=0 via 5000:2f38 from 5000:07d4; diff written once | 4000:0182 |
| SRAM 0b7b-1639 | 2751 | sram_slotA1 | code 4000:0182 AX=1 via 5000:2f38 from 5000:09a8 (AX=1) / 5000:0eb6 (AX=3); diff rewritten during play | 4000:0182 |
| SRAM 163a-20c2 | 2697 | sram_slotB0 | code 4000:031a/4000:03bc; in-use test 4000:0472 unreferenced | 4000:031a |
| SRAM 20c3-2b4b | 2697 | sram_slotB1 | code 4000:031a/4000:03bc | 4000:031a |

## Game code that changes saved values (32)

| Address | Name | Updates |
|---|---|---|
| 4000:0000 | save_magic_ok | CF |
| 4000:0024 | save_format | SRAM 0020-2b4b (zero),  magic,  all check words |
| 4000:008e | save_block_verify | CF |
| 4000:00bc | save_block_seal | SRAM check word |
| 4000:00fa | save_header_write | SRAM 0032-00bb,  0020 |
| 4000:0144 | save_header_read | RAM 0aaa,  0a12,  2580 |
| 4000:0182 | save_slotA_write | SRAM 00bc+n*0abf |
| 4000:0238 | save_slotA_read | RAM (same as writer) |
| 4000:02f8 | save_slotA_in_use | CF |
| 4000:031a | save_slotB_write | SRAM 163a+n*0a89 |
| 4000:03bc | save_slotB_read | RAM (same),  2580 bits 0x0f00 |
| 4000:0472 | save_slotB_in_use | CF |
| 4000:0494 | progress_merge_header | RAM 0a12 bits 0x1ffe |
| 5000:2f38 | game_save(AX: bit0 subslot, bit1 force) | RAM 0dcc/0dce,  0db1/0db2,  then slot + header |
| 5000:2f9a | game_load | RAM via 4000:0238/03bc,  clears dba/dbb,  0dc0 \|= 0x80 |
| 5000:07d4 | stage_start_save | slot A0 + header,  flow step 3 |
| 5000:09a8 | autosave_in_play | slot A1 + header (skipped if [aca]!=0) |
| 5000:0eb6 | menu_save_forced | slot A1 + header,  forced,  flow step 0x1E (only if [db3]==0) |
| 5000:2e8e | post_load_init | RAM 0dc0,  0dc2 |
| 5000:2ff0 | pre_load_clear | RAM 0dd0,  0dd2 (zero; dd2=2 if dc3==2) |
| 5000:006b | set_game_mode | RAM 0db0 (=AL arg),  2580-display |
| 5000:5048 | dc0_set_bit1 | RAM 0dc0 \|= 1/2 |
| 5000:47b4 | progress_counter_update | RAM 14c3-14cc (INC index / reset count) |
| 5000:7576 | event_counter_a_step | RAM 0dba (INC to 5,  bit7 flag) |
| 5000:75ca | event_counter_b_step | RAM 0dbb (INC to 4,  bit7 flag) |
| 4000:11ee | set_0113_and_soundbank | RAM 0113 (=AL),  sound bank |
| 4000:0645 | boot_init_0113 | RAM 0113 = 0x20 |
| 6000:09be | boot_save_check | RAM 2580,  2582,  25a4,  flow step; header |
| 6000:031a | fresh_boot_init | RAM 0a12 (clear),  2580=0x16,  2582=0xc000,  2584 (clear) |
| 6000:245a | story_menu_continue_check | RAM 2580 (mask 0x801e,  set 0x501,  set 0x4080 if slot A1 in use) |
| 6000:4056 | continue_slot_verify | CF + board buffers |
| 6000:4120 | post_menu_header | SRAM header; RAM 2580 &= ~0x8000; sound cmd 0x33 |
