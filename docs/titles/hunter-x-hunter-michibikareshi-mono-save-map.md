---
id: hunter-x-hunter-michibikareshi-mono-save-map
title: "Hunter × Hunter: Michibikareshi Mono — Save map"
sidebar_label: "Save map"
slug: /titles/hunter-x-hunter-michibikareshi-mono-save-map
---

# Hunter × Hunter: Michibikareshi Mono: save map

Part of [Hunter × Hunter: Michibikareshi Mono](/titles/hunter-x-hunter-michibikareshi-mono#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/hunter-x-hunter-michibikareshi-mono/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/hunter-x-hunter-michibikareshi-mono/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/hunter-x-hunter-michibikareshi-mono/hunter-x-hunter-michibikareshi-mono.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (44 fields, 17 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 0x13E | slot AUTO SAVE | automatic save record; rewritten every time the game returns to the map and at event save points | record (see +rows) | confirmed |
| cartridge EEPROM | 0x13E | 0x13E | slot FILE I | manual save file I (START on the map, pick a file) | record (see +rows) | confirmed |
| cartridge EEPROM | 0x27C | 0x13E | slot FILE II | manual save file II | record (see +rows) | confirmed |
| cartridge EEPROM | 0x3BA | 0x13E | slot FILE III | manual save file III | record (see +rows) | confirmed |
| cartridge EEPROM | 0x4F8 | 0x308 | unused | never addressed by the save code; zero in every state | - | confirmed |
| cartridge EEPROM | +0x000 | 1 | slot marker | slot number + 1 (1 = AUTO SAVE, 2-4 = FILE I-III); the file counts as present only if this matches its slot; 0 = erased | u8 | confirmed |
| cartridge EEPROM | +0x001 | 1 | game state at save time | the running game state when the save was made (3 = map, 0x0A = save menu); overwritten on load | u8 | confirmed |
| cartridge EEPROM | +0x002 | 1 | resume state | game state the game continues in after loading (3 = map / story loop) | u8 | likely |
| cartridge EEPROM | +0x003 | 1 | month | in-game month (8 or 9) | u8 | confirmed |
| cartridge EEPROM | +0x004 | 1 | day | in-game day of month (31, then 1-4) | u8 | confirmed |
| cartridge EEPROM | +0x005 | 1 | hour | current in-game hour | u8 | confirmed |
| cartridge EEPROM | +0x006 | 1 | event start hour | hour at the start of the last event (time is never set earlier than this) | u8 | likely |
| cartridge EEPROM | +0x007 | 1 | minute | current in-game minute | u8 | confirmed |
| cartridge EEPROM | +0x008 | 1 | event start minute | minute at the start of the last event | u8 | likely |
| cartridge EEPROM | +0x009 | 1 | time points left | points left in the current day (start 100, day ends at 0) | u8 | confirmed |
| cartridge EEPROM | +0x00A | 1 | Hunter points | Hunter route points 0-100 | u8 | likely |
| cartridge EEPROM | +0x00B | 1 | Spider points | Spider (Genei Ryodan) route points 0-100 | u8 | likely |
| cartridge EEPROM | +0x00C | 1 | Jenny points | Jenny route points 0-100 (not shown on screen) | u8 | likely |
| cartridge EEPROM | +0x00D | 1 | location | current map location id 0-11 (8 = 郊外 outskirts, 9 = 下町 downtown); shown in the load list | u8 | confirmed |
| cartridge EEPROM | +0x00E | 1 | location menu state | menu selection index into the character/event/cost tables | u8 | likely |
| cartridge EEPROM | +0x00F | 1 | character | current character index | u8 | likely |
| cartridge EEPROM | +0x010 | 1 | story event | current story event index | u8 | likely |
| cartridge EEPROM | +0x011 | 1 | event time cost | time points the current event costs (subtracted from +0x009) | u8 | likely |
| cartridge EEPROM | +0x012 | 18 | levels | level of each of 18 characters | u8[18] | likely |
| cartridge EEPROM | +0x024 | 36 | HP | hit points of each of 18 characters | u16le[18] | likely |
| cartridge EEPROM | +0x048 | 72 | money | money of each of 18 characters | u32le[18] | likely |
| cartridge EEPROM | +0x090 | 100 | items | item / auction catalogue table, one byte per item | u8[100] | likely |
| cartridge EEPROM | +0x0F4 | 13 | flags B | event flag bank B | bitflags | likely |
| cartridge EEPROM | +0x101 | 32 | flags A | event flag bank A | bitflags | likely |
| cartridge EEPROM | +0x121 | 1 | unknown | no reader or writer except the block copy (0 in every save) | u8 | unknown |
| cartridge EEPROM | +0x122 | 2 | event script segment | script bank of the running event (FFFF = none) | u16le | confirmed |
| cartridge EEPROM | +0x124 | 2 | event script position | position in the running event; FFFF = saved on the map. AUTO SAVE with a position resumes inside the event | u16le | confirmed |
| cartridge EEPROM | +0x126 | 2 | event argument | event engine argument word | u16le | likely |
| cartridge EEPROM | +0x128 | 2 | text record | current text record | u16le | likely |
| cartridge EEPROM | +0x12A | 1 | condition result | last story condition / choice result | u8 | likely |
| cartridge EEPROM | +0x12B | 1 | condition value | value used by the last condition | u8 | likely |
| cartridge EEPROM | +0x12C | 2 | unknown | only block copies (0 in every save) | u16le | unknown |
| cartridge EEPROM | +0x12E | 10 | scene layers | background picture layers of the current scene (5 words) | u16le[5] | likely |
| cartridge EEPROM | +0x138 | 1 | state 064A | 0 or 0x0F, set at new game | u8 | guessed |
| cartridge EEPROM | +0x139 | 1 | option setting | value set in the options menu | u8 | likely |
| cartridge EEPROM | +0x13A | 1 | linked-game bits | cleared-route bits copied from the console registry left by Hunter x Hunter: Sorezore no Ketsui | u8 | likely |
| cartridge EEPROM | +0x13B | 1 | status flags | bit 0 = day-4 route check done; bit 7 = reset the catalogue on load (new game) | bitflags | likely |
| cartridge EEPROM | +0x13C | 2 | magic | 0x55AA (bytes AA 55): file valid; 0 = erased. No checksum | u16le | confirmed |
| built-in EEPROM | 0x060 | 0x10 | console owner data (not a save) | the console's owner name area; read, never written by the game | - | confirmed |

## Saved fields (39)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0512 | 1 | - | named: 8c39 writes [0821]+1, 8bde checks marker-1==slot, 5381/8211 clear | 4000:8c39,4000:5381,4000:8211,5000:02a8 |
| 0x0513 | 1 | - | named: main dispatch 4000:3000/323a; diff 03 AUTO vs 0A FILE | 4000:323a,4000:7a71,4000:8211,4000:83d1 |
| 0x0514 | 1 | - | named: 8211/83d1 restore [0513]=[0514]; diff 03 everywhere | 4000:5381,4000:7a71,4000:8211 |
| 0x0515 | 1 | - | named: 7a71 rollover, 8772 draw; display 8月 | 4000:7a71 |
| 0x0516 | 1 | - | named: 7a71 increments, a6e4 day-table index; display 31日 | 4000:7a71 |
| 0x0517 | 1 | - | named: COND 9 compare, a6e4 day table; display 7 | 4000:a6e4,5000:09b6 region |
| 0x0518 | 1 | - | named: 5381 copies hour here after events, clamps hour to it | 4000:5381,4000:a6e4 |
| 0x0519 | 1 | - | named: COND 9 compare, a6e4 day table; display 13 | 4000:a6e4,5000:09b6 region |
| 0x051a | 1 | - | named: 5381 pairs with 0518 | 4000:5381,4000:a6e4 |
| 0x051b | 1 | - | named: 5381 subtracts [0523], COND 8, a6e4 day table; diff 100->37 | 4000:5381,4000:a6e4 |
| 0x051c | 1 | - | named: COND 5, COND 11 compare, script writes; diff 0->2->4 | 5000:09b6 region (script ops) |
| 0x051d | 1 | - | named: COND 6, COND 11 compare | 5000:09b6 region (script ops) |
| 0x051e | 1 | - | named: COND 7 | 5000:09b6 region (script ops) |
| 0x051f | 1 | - | named: a6e4 day table, 8772 name switch; diff FILE I=8, FILE II/III=9 | 4000:a6e4,map move code |
| 0x0520 | 1 | - | named: 659c indexes 0651/065D/0661 tables with it | 4000:6230,4000:6450 (menus) |
| 0x0521 | 1 | - | named: 659c sets from [0651+n]; CONDs index per-char tables | 4000:659c |
| 0x0522 | 1 | - | named: 659c sets from [065D+n], indexes 6000:00D4 | 4000:659c |
| 0x0523 | 1 | - | named: 659c sets from [0661+n]; 5381 subtracts from 051b | 4000:659c |
| 0x0524-0535 | 18 | - | named: 5000:1fec stores [067F], COND 2 reads; data 10-20 | 5000:1fec |
| 0x0536-0559 | 36 | - | named: 5000:1fec stores [0680], COND 3 reads; data 200-400 | 5000:1fec |
| 0x055a-05a1 | 72 | - | named: 7000:39a7/6c96 u32 pattern, COND 4/12/13; data 30-2770000 | 7000:39a7,7000:6c96,5000:09b6 region |
| 0x05a2-0605 | 100 | - | named: 8211 fills 0xFF from ROM table on new game; auction reads | 4000:8211,7000:60cd region |
| 0x0606-0612 | 13 | - | named: COND 1 bit test base 0606 | 5000:09b6 region (script set/clear) |
| 0x0613-0632 | 32 | - | named: COND 0 bit test base 0613; byte 1: 0->4->12 in play | 5000:09b6 region (script set/clear) |
| 0x0633 | 1 | - | copy-only: block copies only | - |
| 0x0634-0635 | 2 | - | named: 01f2/0523; diff 6000 event vs FFFF map; 5381 clears | 5000:01f2,4000:5381 |
| 0x0636-0637 | 2 | - | named: 5381 resume test, COND branches write it; diff varies | 5000:01f2,5000:0683,4000:5381 |
| 0x0638-0639 | 2 | - | named: 5000:01f2 | 5000:01f2 |
| 0x063a-063b | 2 | - | named: 01f2 writes, 0523/0539/0683 read | 5000:01f2 |
| 0x063c | 1 | - | named: 0683 writes result; diff 0/5 | 5000:0683,choice ops |
| 0x063d | 1 | - | named: 0683 loads value; diff 10/11 | 5000:0683 |
| 0x063e-063f | 2 | - | copy-only: block copies only | - |
| 0x0640-0648 | 9 | - | named: 5000:0280 commits 0665-066B/music regs; 5000:90f6 redraw reads | 5000:01f2,4000:9295 |
| 0x0649 | 1 | - | named: 5000:0296 copies [043B] | 5000:01f2 |
| 0x064a | 1 | - | named: a621/a651 write; 0 in all saves | 4000:a621,4000:a651 |
| 0x064b | 1 | - | named: 8fd7 writes, 9a33 reads | 4000:8fd7 |
| 0x064c | 1 | - | named: a738 copies registry (type 0x0F); COND 10 tests | 4000:a738 |
| 0x064d | 1 | - | named: story loop, 8211 reset path | 4000:5381,4000:7b93,4000:8211 |
| 0x064e-064f | 2 | - | named: 8c39 writes word, 8bde checks; 189/189 valid slots | 4000:8c39,4000:8211 (erase: 0) |

## Game code that changes saved values (25)

| Address | Name | Updates |
|---|---|---|
| 4000:8c39 | - | 0512 (marker), 064e (magic), EEPROM slot |
| 4000:8bde | - | 08d0-0a0d (buffer), 0825 (invalid flag) |
| 4000:1b5c | - | EEPROM words, 0431/0433/0435/0437 staging |
| 4000:1bc6 | - | 0431/0433/0435/0437 staging, RAM dest |
| 4000:2295 | - | EEPROM cell, EEP ports |
| 4000:21ef | - | 0437 (word), EEP ports |
| 4000:83d1 | - | 0821 (=1), EEPROM (via 8c39), 0513 (resume) |
| 4000:8211 | - | 0512-064f (copy), EEPROM (erase), 0513/0514 |
| 4000:4594 | - | 0821 (cursor/file), 0513 |
| 4000:860a | - | 047x (gfx params) |
| 4000:8772 | - | VRAM (place/date/time rows) |
| 4000:5381 | - | 0821 (=0), 0512, 0634/0636 (=FFFF), EEPROM (auto save) |
| 5000:01f2 | - | 0640-0649 (scene commit), 0821, EEPROM (auto save) |
| 4000:659c | - | 0521, 0522, 0523 |
| 4000:7a71 | - | 0515, 0516, 0513 |
| 4000:a6e4 | - | 051f, 051b, 0517/0518, 0519/051a |
| 5000:0683 | - | 063c (result), 0636 (branch) |
| 5000:09b6 | - | 07xx work, 063c/063d via COND entry |
| 5000:1fec | - | levels[], hp[] |
| 7000:39a7 | - | money[] (via 075b/075d) |
| 7000:6c96 | - | money[] (via 075b/075d) |
| 4000:0642 | - | 063c (COND 0/1 result) |
| 4000:a738 | - | 064c |
| 4300:5D3D | - | table |
| 6000:05CA | - | table |
