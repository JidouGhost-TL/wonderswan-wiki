---
id: one-piece-treasure-wars-save-map
title: "One Piece: Treasure Wars — Save map"
sidebar_label: "Save map"
slug: /titles/one-piece-treasure-wars-save-map
---

# One Piece: Treasure Wars: save map

Part of [One Piece: Treasure Wars](/titles/one-piece-treasure-wars#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/one-piece-treasure-wars/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/one-piece-treasure-wars/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/one-piece-treasure-wars/one-piece-treasure-wars.sram), [console's built-in EEPROM (2,048 bytes)](/saves/one-piece-treasure-wars/one-piece-treasure-wars.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (125 fields, 32 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM (32 KiB) | 0x0000 | 0x10 | unused | Never written by the game; zero | - | confirmed |
| cartridge SRAM (32 KiB) | 0x0010 | 0x10 | magic | Signature text "ONE-PIECE T_Wars". Checked at power-on; if it does not match, the whole save area is wiped and re-created (all three game slots marked empty) | ascii | confirmed |
| cartridge SRAM (32 KiB) | 0x0020 | 0x2 | header check | Check word for the shared header 0x0022-0x0095: bitwise NOT of the 16-bit sum of those 116 bytes | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0022 | 0x10 | header reserved | Inside the checked header but never copied to or from memory; always zero | - | confirmed |
| cartridge SRAM (32 KiB) | 0x0032 | 0x6 | header flags | Shared progress flags kept outside the game slots (loaded at power-on before the main menu). Bit 7 of the second byte is set once the first island starts. The same 6 bytes plus the next 3 memory bytes are also mirrored into the console internal memory record. Set/cleared/tested through the flag routines 5000:63ed/6416/63c2 with numbers mapped by 5000:643d | bitflags[6] | confirmed |
| cartridge SRAM (32 KiB) | 0x0038 | 0x5a | header unused | Inside the checked header but never copied; always zero | - | confirmed |
| cartridge SRAM (32 KiB) | 0x0092 | 0x4 | header unlocks | Four flag bytes summarising unlock/collection state: built bit by bit (0x80,0x40,...) from game flag queries numbered 0x10 and up, then saved with the header. Zero in all runs; compared against the working copy at 6000:5eb1 | bitflags[4] | confirmed |
| cartridge SRAM (32 KiB) | 0x0096 | 0x2 | slot0 check | Slot 0 = Story mode island-start copy: written when an island begins (first turn). Loaded when the player answers YES to "restart from the beginning of the saved island". Check word: bitwise NOT of the 16-bit sum of the next 0x50C bytes. An empty slot stores the correct value plus 1 so it always fails the check | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0098 | 0x1 | slot0 game mode | Game mode the slot belongs to (RAM 0x06B0: 0 Story, 1 second mode, 2 never saves). The save routine picks the slot as 0 or 1 + this value. Set by the mode entry routines 5000:069b/06b2/06c4 | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x0099 | 0x1 | slot0 island index | Story island/stage number (RAM 0x06B1): reset to 0 by the Story/mode-2 entries and used to index the per-island flag base table at 5000:6472 | u8 | likely |
| cartridge SRAM (32 KiB) | 0x009a | 0x1 | slot0 sub state | Board sub-state/phase byte (RAM 0x06B2): cleared to 0 before turn-triggered saves; other save paths preserve it (0x72 in mid-turn saves, 0x24 after a menu suspend-save). Values 0-6, 0x20, 0x71, 0x72, 0x74, 0x90 observed in the state machine | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x009b | 0x1 | slot0 byte 06b3 | Unknown session byte (RAM 0x06B3): constant 0x01 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x009c | 0x1 | slot0 flags 06b4 | Flag byte (RAM 0x06B4): bit 1 tested at 5000:0b4e, bits masked at 5000:1054. Observed 0/1 | bitflags | likely |
| cartridge SRAM (32 KiB) | 0x009d | 0x1 | slot0 byte 06b5 | Unknown session byte (RAM 0x06B5): bit 7 set/cleared around script calls at 5000:614d-615c. Constant 0 in saves | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x009e | 0x1 | slot0 nibble 06b6 | State byte (RAM 0x06B6): low nibble tested at 5000:1073 (0 leads to sub-state 0x72). Observed 0x00/0x10/0x09 | u8 | likely |
| cartridge SRAM (32 KiB) | 0x009f | 0x1 | slot0 byte 06b7 | Unknown session byte (RAM 0x06B7): cleared at 5000:0817, stored at 5000:082a. 0 at island start, 3 afterwards | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00a0 | 0x1 | slot0 index 06b8 | Small index/counter (RAM 0x06B8). Observed 0/1/2 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00a1 | 0x7 | slot0 bytes 06b9 | Unknown session bytes (RAM 0x06B9-0x06BF): constant 08 01 d0 00 00 00 c7 in all saves | u8[7] | guessed |
| cartridge SRAM (32 KiB) | 0x00a8 | 0x1 | slot0 byte 06c0 | Unknown session byte (RAM 0x06C0): constant 0x62 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00a9 | 0x1 | slot0 byte 06c1 | Unknown session byte (RAM 0x06C1): constant 0x2e | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00aa | 0x1 | slot0 counter 06c2 | Progress counter (RAM 0x06C2): 0 at island start, 6 during turn 1, 7 after moving. Increases as the game advances | u8 | likely |
| cartridge SRAM (32 KiB) | 0x00ab | 0x7 | slot0 bytes 06c3 | Unknown session bytes (RAM 0x06C3-0x06C9): constant 00 00 00 00 10 39 a8 | u8[7] | guessed |
| cartridge SRAM (32 KiB) | 0x00b2 | 0x2 | slot0 word 06ca | Acting-record source word (RAM 0x06CA): initialised to FFFF at 5000:0830, then holds the acting character record offset; copied to 0x0733 at 5000:0839. 0x00E0 (= record 2) at island start, 0 afterwards | u16le | likely |
| cartridge SRAM (32 KiB) | 0x00b4 | 0x1 | slot0 byte 06cc | Unknown session byte (RAM 0x06CC): 5 at island start, 3 afterwards | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00b5 | 0x1 | slot0 byte 06cd | Unknown session byte (RAM 0x06CD): constant 0 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00b6 | 0x1 | slot0 byte 06ce | Toggle byte (RAM 0x06CE): flips 1/0 between saves | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00b7 | 0x1 | slot0 anim 06cf | Animation/frame counter (RAM 0x06CF): a different value at nearly every save (02,0e,03,05,09,0a) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00b8 | 0x3 | slot0 bytes 06d0 | Unknown session bytes (RAM 0x06D0-0x06D2): constant 0 | u8[3] | guessed |
| cartridge SRAM (32 KiB) | 0x00bb | 0x1 | slot0 byte 06d3 | Small counter (RAM 0x06D3): cycles 3,2,1 between saves | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00bc | 0x1 | slot0 byte 06d4 | Flag-like byte (RAM 0x06D4): toggles 0/4 between saves | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00bd | 0x1 | slot0 byte 06d5 | Flag-like byte (RAM 0x06D5): toggles 1/0 between saves | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00be | 0x1 | slot0 byte 06d6 | Small value (RAM 0x06D6): 00,09,06,02,0a across saves | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00bf | 0x3 | slot0 bytes 06d7 | Unknown session bytes (RAM 0x06D7-0x06D9): constant 0 | u8[3] | guessed |
| cartridge SRAM (32 KiB) | 0x00c2 | 0x1 | slot0 pair a 06da | Mirrored byte A (RAM 0x06DA): always equal to pair B (01,0d,0a,19,1e,00); neighbours constant | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00c3 | 0x3 | slot0 bytes 06db | Unknown session bytes (RAM 0x06DB-0x06DD): constant 0 | u8[3] | guessed |
| cartridge SRAM (32 KiB) | 0x00c6 | 0x1 | slot0 pair b 06de | Mirrored byte B (RAM 0x06DE): always equal to pair A | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00c7 | 0x6 | slot0 bytes 06df | Unknown session bytes (RAM 0x06DF-0x06E4): constant 0 | u8[6] | guessed |
| cartridge SRAM (32 KiB) | 0x00cd | 0x2 | slot0 rng 06e5 | Slow-changing word (RAM 0x06E5, e.g. 0c2d -> a77b -> e00f): random-seed-like state | u16le | guessed |
| cartridge SRAM (32 KiB) | 0x00cf | 0x2 | slot0 bytes 06e7 | Unknown session bytes (RAM 0x06E7-0x06E8): constant 00 80 | u8[2] | guessed |
| cartridge SRAM (32 KiB) | 0x00d1 | 0x2 | slot0 script answer | Last event-script answer word (RAM 0x06E9): FFFF = none, 1 = yes (set by the suspend-save prompt). The script save command only writes the slot when this is nonzero | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x00d3 | 0x1 | slot0 byte 06eb | Unknown session byte (RAM 0x06EB): 0x50 at island start, 0x70 afterwards | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00d4 | 0x1 | slot0 byte 06ec | Unknown session byte (RAM 0x06EC): 1 at island start, 0 afterwards | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x00d5 | 0x10 | slot0 bytes 06ed | Unknown session bytes (RAM 0x06ED-0x06FC): constant 00, except 0x06F1 = 0xe0 | u8[16] | guessed |
| cartridge SRAM (32 KiB) | 0x00e5 | 0x10 | slot0 shuffle16 | A permutation of values 0-15 (RAM 0x06FD-0x070C: 0e 02 06 07 08 0f 01 0c 09 0a 00 05 03 04 0b 0d): shuffled order table (cards/squares), constant across the runs | u8[16] | likely |
| cartridge SRAM (32 KiB) | 0x00f5 | 0x2 | slot0 bytes 070d | Unknown session bytes (RAM 0x070D-0x070E): constant 00 00 | u8[2] | guessed |
| cartridge SRAM (32 KiB) | 0x00f7 | 0x10 | slot0 mask4 | Four 4-byte entries (RAM 0x070F-0x071E): 11 11 01 00 \| 22 22 02 00 \| 44 44 03 00 \| 88 88 04 00 - bit masks 0x11/0x22/0x44/0x88 with indices 1-4, probably per-player markers | u8[4][4] | guessed |
| cartridge SRAM (32 KiB) | 0x0107 | 0x1 | slot0 byte 071f | Unknown session byte (RAM 0x071F): 0x0f in the runs | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0108 | 0x1 | slot0 byte 0720 | Unknown session byte (RAM 0x0720): constant 0 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0109 | 0x1 | slot0 byte 0721 | Unknown session byte (RAM 0x0721): constant 0x05 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x010a | 0x1 | slot0 byte 0722 | Unknown session byte (RAM 0x0722): constant 0 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x010b | 0x1 | slot0 byte 0723 | Unknown session byte (RAM 0x0723): constant 0xf0 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x010c | 0x1 | slot0 byte 0724 | Unknown session byte (RAM 0x0724): constant 0 | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x010d | 0x1 | slot0 byte 0725 | Unknown session byte (RAM 0x0725): 0x00 at island start, 0xe0 afterwards | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x010e | 0x9 | slot0 bytes 0726 | Unknown session bytes (RAM 0x0726-0x072E): constant 0 | u8[9] | guessed |
| cartridge SRAM (32 KiB) | 0x0117 | 0x2 | slot0 turn count | Turn counter of the current island (RAM 0x072F): FFFF before the island starts, 0 during the first turn (shown as Turn 01), incremented per turn up to 99. While it is 0 in Story mode the game also writes slot 0 (island-start copy) | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0119 | 0x2 | slot0 bytes 0731 | Unknown session bytes (RAM 0x0731-0x0732): constant 0 | u8[2] | guessed |
| cartridge SRAM (32 KiB) | 0x011b | 0x2 | slot0 acting rec | Acting character record offset from 0x0739 (RAM 0x0733): 0xE0 (record 2, turn-order 0) at island start, 0 (record 0) during turn 1 | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x011d | 0x1 | slot0 setting copy | Copy of the sound/system setting byte RAM 0x0112, taken just before each save (RAM 0x0735; 0x3f in the runs) | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x011e | 0x1 | slot0 byte 0736 | Unknown session byte (RAM 0x0736): 0x3f in the runs (same value as the setting copy) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x011f | 0x2 | slot0 tail 0737 | Session tail (RAM 0x0737-0x0738): constant 0 | u8[2] | guessed |
| cartridge SRAM (32 KiB) | 0x0121 | 0x70 | slot0 char0 | Five character records of 0x70 bytes (RAM 0x0739), one per piece on the board: record 0 is the human player's piece. Sub-fields below (offsets relative to record start) | - | confirmed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x00 | 0x1 | slot0 charR turn order | Turn-order slot of this record (0-4): mirrors the turn_order table; identity 0,1,2,3,4 at mode-2 start, shuffled 03 02 00 01 04 in Story mode | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x01 | 0x1 | slot0 charR char id | Character id of this record: mirrors the second order table (01 05 06 04 00 in Story mode; 1,0,0,0,0 at mode-2 start) | u8 | likely |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x02 | 0x1 | slot0 charR stat hp | HP-like stat: 0x38 for the player record, 0x28 dropping to 0x24 for the others between island start and turn 1; 0x08 for the parked record | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x03 | 0x1 | slot0 charR pad 03 | Padding byte +0x03 (constant 0) | - | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x04 | 0x1 | slot0 charR stat ap | AP-like stat (values 04/06/00 across records; record 1 = 4 matches one AP:4 status display, unconfirmed mapping) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x05 | 0x1 | slot0 charR pad 05 | Padding byte +0x05 (constant 0) | - | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x06 | 0x1 | slot0 charR stat lp | LP-like stat (values 02/03/00; record 1 = 2 matches one LP:2 display, unconfirmed mapping) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x07 | 0x1 | slot0 charR pad 07 | Padding byte +0x07 (constant 0) | - | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x08 | 0x1 | slot0 charR stat rp | RP-like stat (values 00/01/02/04; record 1 = 2 matches one RP:2 display, unconfirmed mapping) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x09 | 0x1 | slot0 charR pad 09 | Padding byte +0x09 (constant 0) | - | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x0a | 0x2 | slot0 charR word 0a | Unknown record word (values 0001/0002/0004/0003/0000) | u16le | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x0c | 0x5 | slot0 charR items a | First 5-byte item list (0xFF = empty slot): e.g. 28 29 2a ff ff, 32 33 34 ff ff; player record holds small ids | u8[5] | likely |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x11 | 0x5 | slot0 charR items b | Second 5-byte item list, identical to the first in all saves | u8[5] | likely |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x16 | 0x4 | slot0 charR bytes 16 | Unknown record bytes +0x16-0x19 (0xff or 0) | u8[4] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x1a | 0x2 | slot0 charR bytes 1a | Unknown record bytes +0x1a-0x1b (00 00 at island start; 22 06 / 21 0d in turn 1 for records 1-2) | u8[2] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x1c | 0x2 | slot0 charR bytes 1c | Unknown record bytes +0x1c-0x1d (00 ff in the runs) | u8[2] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x1e | 0x2 | slot0 charR bytes 1e | Unknown record bytes +0x1e-0x1f (00 00 at start; nonzero in turn 1) | u8[2] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x20 | 0x12 | slot0 charR bytes 20 | Unknown record bytes +0x20-0x31 (small numbers and flags; record 4 all zero) | u8[18] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x32 | 0x2 | slot0 charR pos x | Board pixel X coordinate, first copy (e.g. 0x0178 player, 0x0108/0x0128/0x0228 others; parked record 0xFE00) | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x34 | 0x2 | slot0 charR pos y | Board pixel Y coordinate, first copy (writer 5000:1dd2; parked record 0xFE00) | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x36 | 0x2 | slot0 charR pos x2 | Board pixel X coordinate, second copy (writer 5000:1dda; always equals pos_x) | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x38 | 0x2 | slot0 charR pos y2 | Board pixel Y coordinate, second copy (writer 5000:1de2; always equals pos_y) | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x3a | 0x2 | slot0 charR square | Board square index (guessed): 0 for the player, small values (0001/0121/0220) for records 1-3 | u16le | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x3c | 0x1 | slot0 charR byte 3c | Unknown record byte +0x3c (00 at start; f0/f0/b1 in turn 1) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x3d | 0x6 | slot0 charR bytes 3d | Unknown record bytes +0x3d-0x42 (constant 0) | u8[6] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x43 | 0x1 | slot0 charR byte 43 | Unknown record byte +0x43 (00 at start; 06 in turn 1 for records 1-3) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x44 | 0x6 | slot0 charR bytes 44 | Unknown record bytes +0x44-0x49 (constant 0) | u8[6] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x4a | 0x1 | slot0 charR steps left | Movement steps remaining for this record: 4 while the game shows 4 steps left, 0 otherwise | u8 | confirmed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x4b | 0x1 | slot0 charR byte 4b | Unknown record byte +0x4b (constant 0) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x4c | 0x1 | slot0 charR byte 4c | Unknown record byte +0x4c (00 at start; 02/03/04 in turn 1) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x4d | 0x5 | slot0 charR bytes 4d | Unknown record bytes +0x4d-0x51 (constant 0) | u8[5] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x52 | 0x1 | slot0 charR move total | Dice/move total written together with steps_left (writer 5000:2387): 4 for the moving record | u8 | likely |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x53 | 0x1 | slot0 charR byte 53 | Unknown record byte +0x53 (writer 5000:238b; 4 for the moving record, 0/1 for others) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x54 | 0x2 | slot0 charR bytes 54 | Unknown record bytes +0x54-0x55 (constant 0) | u8[2] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x56 | 0x1 | slot0 charR byte 56 | Unknown record byte +0x56 (02 for records 1-2; 01->03 for record 3; 0f parked) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x57 | 0x1 | slot0 charR byte 57 | Unknown record byte +0x57 (constant 0) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x58 | 0x2 | slot0 charR bytes 58 | Unknown record bytes +0x58-0x59 (05 02 / 06 02 / 00 0f) | u8[2] | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x5a | 0x1 | slot0 charR byte 5a | Unknown record byte +0x5a (writer 5000:1b47 writes 0xff to neighbours; values 02/02/03/0f) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x5b | 0x1 | slot0 charR byte 5b | Unknown record byte +0x5b (writer 5000:1b42 writes 0; values 00/ff) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x5c | 0x1 | slot0 charR byte 5c | Unknown record byte +0x5c (00/ff) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x5d | 0x1 | slot0 charR counter 5d | Per-turn counter (writers 5000:1d2a/1d5c/1d47): 0x13 at island start, 0x12 for the acting record in turn 1; parked record 0x10 | u8 | likely |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x5e | 0x1 | slot0 charR flags 5e | Flag-like record byte +0x5e (0x05 for the player and at island start; 0x84/0x85/0x9f for records 1-3 in turn 1) | u8 | guessed |
| cartridge SRAM (32 KiB) | 0x0121+R*0x70+0x5f | 0x11 | slot0 charR tail | Record tail +0x5f-0x6f: constant 0 except +0x62/+0x63 (09 04 / 00 10 in turn 1) | u8[17] | guessed |
| cartridge SRAM (32 KiB) | 0x0351 | 0x6 | slot0 reserved | Inside the slot but skipped by both copy routines (belongs to the header flags area in memory); always zero | - | confirmed |
| cartridge SRAM (32 KiB) | 0x0357 | 0x5a | slot0 area 0a97 | Memory 0x0A97-0x0AF0; zero in all runs | u8[90] | guessed |
| cartridge SRAM (32 KiB) | 0x03b1 | 0x100 | slot0 map table | Island board table (256 bytes, memory 0x0991): starts 03 00 01 01 01 01 11 11, rest per-square values; unchanged during the runs | u8[256] | guessed |
| cartridge SRAM (32 KiB) | 0x04b1 | 0x40 | slot0 board marks | Memory 0x0B00 (64 bytes): four 16-byte entries with 0xFF at +3; unchanged during the runs | u8[64] | guessed |
| cartridge SRAM (32 KiB) | 0x04f1 | 0x5 | slot0 order a | Turn-order table: slot value each record acts in (03 02 00 01 04 in Story mode; identity at mode-2 start); mirrors each record's +0x00 byte | u8[5] | confirmed |
| cartridge SRAM (32 KiB) | 0x04f6 | 0x5 | slot0 order b | Second order table (01 05 06 04 00 in Story mode; 1,0,0,0,0 at mode-2 start); mirrors each record's +0x01 byte | u8[5] | likely |
| cartridge SRAM (32 KiB) | 0x04fb | 0x1 | slot0 sysword lo | Low byte of a system word (memory 0x0680; 0x20 in all runs), written together with sysword_hi by 5000:4048 | u8 | likely |
| cartridge SRAM (32 KiB) | 0x04fc | 0x1 | slot0 sysword hi | High byte of a system word (memory 0x0681; 0x0D in all runs, probably the island/stage number); read together with sysword_lo by 4000:4174 | u8 | likely |
| cartridge SRAM (32 KiB) | 0x04fd | 0xa7 | slot0 area 0bba | Memory 0x0BBA-0x0C60; zero in all runs | u8[167] | guessed |
| cartridge SRAM (32 KiB) | 0x05a4 | 0x2 | slot1 check | Slot 1 = Story mode in-progress save: rewritten at turn changes and when the player saves from the in-game menu. Loaded when the player answers NO to restarting the island. Check word: bitwise NOT of the 16-bit sum of the next 0x50C bytes. An empty slot stores the correct value plus 1 | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x05a6 | 0x50c | slot1 body | Slot 1 body: identical layout to slot 0 (game mode, session, 5 character records, board tables, order tables, system word); values captured at the last in-progress save | - | confirmed |
| cartridge SRAM (32 KiB) | 0x0ab2 | 0x2 | slot2 check | Slot 2 = save of game mode 1 (loaded from that mode's continue prompt at 6000:4a4b with AX=2). Empty in all runs | u16le | confirmed |
| cartridge SRAM (32 KiB) | 0x0ab4 | 0x50c | slot2 body | Slot 2 body: identical layout to slot 0; empty in all runs | - | confirmed |
| cartridge SRAM (32 KiB) | 0x0fc0 | 0x7040 | unused | Never written; zero | - | confirmed |
| built-in EEPROM (console) | 0x0000 | 0x7 | shared order | Console-wide order table of the 7 shared game records (system library kept by every game that uses it): 00 = this game is the most recent, 06 = empty entries | u8[7] | likely |
| built-in EEPROM (console) | 0x0007 | 0x5 | shared reserved | Rest of the order area; zero | - | likely |
| built-in EEPROM (console) | 0x000c | 0x2 | record id | Owner tag of this game record: publisher 0x01 and colour flag 0x01 from the cartridge footer | u16le | confirmed |
| built-in EEPROM (console) | 0x000e | 0x1 | record game | Game number 0x1E (from the cartridge footer) | u8 | confirmed |
| built-in EEPROM (console) | 0x000f | 0x9 | record flags | Copy of the shared header flags (memory 0x0A91-0x0A96 = SRAM 0x32-0x37) plus the next 3 bytes of memory (0x0A97-0x0A99), written after every save | u8[9] | confirmed |
| built-in EEPROM (console) | 0x0018 | 0x48 | unused | Other shared record space; zero | - | likely |
| built-in EEPROM (console) | 0x0060 | 0x7a0 | console settings | Console owner data and settings (owner name, birthday, last-played game, colour settings); not written by the game | - | confirmed |

## Saved fields (8)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM 0010-001f | 16 | sram_magic | code 4000:0206 test, 4000:0262 init | 4000:0262 |
| SRAM 0020-0021 | 2 | sram_header_check | code 4000:030c/4000:02a4; recomputed 159 states | 4000:030c |
| SRAM 0032-0037 | 6 | sram_header_flags | code 4000:1534/4000:1506 | 4000:1534 |
| SRAM 0092-0095 | 4 | sram_header_unlocks | code 4000:1534/4000:1506 | 4000:1534 |
| SRAM 0096-05a3 | 0x50e | sram_slot0 | code 4000:161c AX=0 (5000:2ada), 4000:1562 AX=0 (6000:4f8f); boot-time reads 4000:1594..1612 | 4000:161c,4000:033a |
| SRAM 05a4-0ab1 | 0x50e | sram_slot1 | code 4000:161c AX=1 (5000:2af2, 5000:108e, 5000:6133) | 4000:161c,4000:033a |
| SRAM 0ab2-0fbf | 0x50e | sram_slot2 | code 4000:161c AX=2 when 06B0=1; loader 6000:4a4e (AX=2 at 6000:4a4b) | 4000:161c,4000:033a |
| IEEP 000c-0017 | 12 | ieep_shared_record | code 5000:04c9 -> ff00:0890 fn 0x0B (F000:F66E) | 5000:04c9 |

## Game code that changes saved values (47)

| Address | Name | Updates |
|---|---|---|
| 4000:0206 | save_magic_ok | CF |
| 4000:022a | save_format | SRAM 0020-0fbf zero,  magic,  header check,  slot checks (+1 = empty) |
| 4000:0262 | save_wipe | SRAM 0020-0095,  0096-0fbf zero; magic 0010-001f |
| 4000:02a4 | header_check_ok | CF |
| 4000:02ce | slot_check_ok | CF |
| 4000:030c | header_check_write | SRAM 0020 |
| 4000:033a | slot_check_write | SRAM slot+0 |
| 4000:1506 | header_load | RAM 0A91-0A96,  0D7C-0D7F; CF |
| 4000:1534 | header_save | SRAM 0032-0037,  0092-0095,  0020 |
| 4000:1561 | slot_load | RAM 06B0, 0739, 0A97, 0991, 0B00, 0AF1, 0AF6, 0680, 0681, 0BBA; CF |
| 4000:161c | slot_save | SRAM slot AX (blocks + check) |
| 5000:2a87 | save_dispatch | RAM 0735 &lt;- 0112; slot (0 or AL+06B0),  header,  console record |
| 5000:2ac0 | turn_autosave | RAM 0733,  06B2=0; calls save_dispatch AX=0 when turn 0 + mode 0,  AX=1 when record +0x761 == 0 |
| 5000:108e | state_save | call save_dispatch AX=1 when [SI+0x761]==0 (no 06B2 clear) |
| 5000:6110 | script_save_cmd | slot 1+mode when RAM 06E9 != 0 (else header+console only) |
| 5000:04c9 | console_record_save | internal EEPROM shared record (id 0101,  game 1E,  9 bytes) |
| 5000:637a | flags_clear_all | RAM 0A91-0A96 = 0 |
| 5000:63c2 | flag_test | AX = flag bit |
| 5000:63ed | flag_set | set flag bit AX |
| 5000:6416 | flag_clear | clear flag bit AX |
| 5000:643d | flag_index_map | AX = mapped bit index |
| 5000:069b | mode0_entry | RAM 06B0=0,  06B1=0; flag init 5000:6392 |
| 5000:06b2 | mode1_entry | RAM 06B0=1; flag init 5000:63aa |
| 5000:06c4 | mode2_entry | RAM 06B0=2,  06B1=0; order tables identity; flag init |
| 5000:07d2 | session_init | RAM 06B7, 06CA=FFFF, 0733, 06E9=FFFF, 072F=FFFF |
| 5000:0afe | board_state_machine | 072F (clear/inc),  06B2 phases,  AFB consume; runs script 5000:4dfc |
| 5000:4048 | sysword_write | RAM 0680=BL,  0681=CL |
| 4000:4174 | sysword_read | AX=RAM 0681:0680 |
| 4000:0b66 | sound_setting_write | RAM 0112=AL + call D000:0147 |
| 4000:d600 | ieep_record_load | console record read + XOR check (no caller) |
| 5000:1dca | sprite_pos_x1 | rec +0x32 = X copy 1 |
| 5000:1dd2 | sprite_pos_y1 | rec +0x34 = Y copy 1 |
| 5000:1dda | sprite_pos_x2 | rec +0x36 = X copy 2 |
| 5000:1de2 | sprite_pos_y2 | rec +0x38 = Y copy 2 |
| 5000:238c | dice_steps_set | rec +0x4A = steps remaining |
| 5000:2387 | dice_total_set | rec +0x52 = move total |
| 5000:1b42 | rec_5b_clear | rec +0x5B = 0 |
| 5000:1b47 | rec_5b_set | rec +0x5B = 0xFF (non-acting) |
| 5000:1d2a | rec_counter_act | rec0 +0x5D = 0x12 |
| 5000:1d5c | rec_counter_set | rec +0x5D = 0x13 |
| 6000:0000 | boot_entry | boot dispatch; full-button wipe via 4000:022a |
| 6000:014c | boot_save_check | header load,  format on failure,  console record |
| 6000:4a33 | modeload_continue | slot load 2 (mode 1) or animate/menu |
| 6000:4f43 | story_continue_menu | slot load 0 (YES restart island) / 1 (NO) |
| 6000:5a39 | unlocks_save | RAM 0D7C &lt;- 0D78; header save; console record |
| 6000:5830 | unlocks_build | RAM 0D78-0D7B |
| 6000:5eb1 | unlocks_compare | compare RAM 0D78 vs 0D7C |
