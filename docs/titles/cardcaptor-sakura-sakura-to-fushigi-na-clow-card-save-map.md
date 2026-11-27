---
id: cardcaptor-sakura-sakura-to-fushigi-na-clow-card-save-map
title: "Cardcaptor Sakura: Sakura to Fushigi na Clow Card — Save map"
sidebar_label: "Save map"
slug: /titles/cardcaptor-sakura-sakura-to-fushigi-na-clow-card-save-map
---

# Cardcaptor Sakura: Sakura to Fushigi na Clow Card: save map

Part of [Cardcaptor Sakura: Sakura to Fushigi na Clow Card](/titles/cardcaptor-sakura-sakura-to-fushigi-na-clow-card#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/cardcaptor-sakura-sakura-to-fushigi-na-clow-card/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/cardcaptor-sakura-sakura-to-fushigi-na-clow-card/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/cardcaptor-sakura-sakura-to-fushigi-na-clow-card/cardcaptor-sakura-sakura-to-fushigi-na-clow-card.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: title menu level (field 27), 1 to 2, only with a later build (not released yet). Give it as `--value` `2`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (38 fields, 30 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| SRAM | 0000 | 7000 | working memory | The game keeps its live working state in the cartridge SRAM, including the current-game block at 0ADC-0B41 and the options block at 0B4A-0B5D detailed below. This area is not loaded as a save; continuing reloads it from a diary record. | mixed | confirmed |
| SRAM | 7000 | 1 | diary 1 record tag | Record start marker: 02 when the slot holds a diary, 00 when empty. Diaries 2 and 3 use the same layout at 7070 and 70E0 (slot stride 0x70). | u8 | confirmed |
| SRAM | 7001 | 2 | diary 1 payload length | Length of the stored game state, always 0x0066 (102 bytes). | u16le | confirmed |
| SRAM | 7003 | 2E | story event flags | Bit flags for story and calendar events that have happened (first bit set at new game; more bits appear as the story advances). Payload offset 00-2D. | bitflags | likely |
| SRAM | 7031 | 2 | money | Pocket money. Starts at 1000; shop purchases subtract the price (refused when short); allowance events add 700 up to 3000. | u16le | confirmed |
| SRAM | 7033 | 2 | derived value A | Battle value computed from the first two ability stats: (stat1 + stat2) x 2 - stat5/10, at least 4. | u16le | confirmed |
| SRAM | 7035 | 2 | derived value B | Battle value computed from the third and fourth ability stats: (stat3 + stat4) x 2 - stat5/10, at least 4. | u16le | confirmed |
| SRAM | 7037 | 4 | unknown | Always zero in every observed state; no meaning found. | - | unknown |
| SRAM | 703B | 10 | character affinity table | 16 per-character counters (the game raises the affinity of Tomoyo, Syaoran, Yukito and others); first entry starts at 20, the rest at 1; story events compare, raise and lower them, capped at 20. | u8 x16 | likely |
| SRAM | 704B | 2 | bought items | Bit flags for shop items already bought: item id maps to byte (id+1)/8, bit (id+1)%8; bit set after paying, some bits cleared when items are used up. Starts as 0x2001. | bitflags | confirmed |
| SRAM | 704D | D | captured cards | Two bits per Clow Card for 52 cards (card n in byte n/4, bits 2*(n%4)); low bit set means the card is held. Payload offset 4A-56. | 2-bit fields | confirmed |
| SRAM | 705A | 2 | unknown | Never non-zero in observed states (sits after the card table). | - | unknown |
| SRAM | 705C | 4 | ability stats 1-4 | Four of Sakura's ability values (new game 5, 6, 5, 7); they change through daily activities and story events and feed the derived battle values; shown on the status screen. Stat names not decoded. | u8 x4 | confirmed |
| SRAM | 7060 | 1 | stat 5 | Fifth value (starts 0, grows over time, capped at 199); every 10 points lower both derived values by 1; shown divided by 10 on the status screen. | u8 | confirmed |
| SRAM | 7061 | 1 | unknown | Zero in all observed states. | - | unknown |
| SRAM | 7062 | 1 | month | Calendar month (4 = April); wraps from 12 to 1. | u8 | confirmed |
| SRAM | 7063 | 1 | day | Day of the month (0x12 = 18 in the verified save); the story can skip days. | u8 | confirmed |
| SRAM | 7064 | 1 | weekday | Day of the week, 0 = Sunday ... 6 = Saturday. | u8 | confirmed |
| SRAM | 7065 | 1 | diary-menu flag | Always 0 in observed play; read by the diary screen, where a nonzero value takes an alternate branch. | u8 | guessed |
| SRAM | 7066 | 1 | week counter | Number of weeks passed; goes up on each Sunday and on special calendar days. | u8 | confirmed |
| SRAM | 7067 | 2 | two daily activity picks | Two selections made on the daily grid (value = row x 3 + column, FF = none); each indexes a stat-change table applied when the day resolves. | u8 x2 | confirmed |
| SRAM | 7069 | 1 | diary 1 end tag | End marker, always 03. | u8 | confirmed |
| SRAM | 706A | 2 | diary 1 checksum | CRC-16/KERMIT (reflected poly 0x8408, start 0) over offsets 7001-7069 (length, payload and end tag), stored low byte first. | u16le | confirmed |
| SRAM | 706C | 4 | unused | Padding to the 0x70-byte slot; never written. | - | confirmed |
| SRAM | 7070 | 70 | diary 2 record | Same layout as diary 1. | record | confirmed |
| SRAM | 70E0 | 70 | diary 3 record | Same layout as diary 1. | record | confirmed |
| SRAM | 7150 | 1 | options record tag | Start marker 02 of the options record (stored as slot 3 of the same record format). | u8 | confirmed |
| SRAM | 7151 | 2 | options payload length | Always 0x0014 (20 bytes). | u16le | confirmed |
| SRAM | 7153 | D | card album | Cards ever held in any saved diary: same 2-bit layout as captured cards; each diary save merges the held cards into it. | 2-bit fields | confirmed |
| SRAM | 7160 | 1 | unknown | Filled together with the album by a hidden title-screen cheat, but always 0 in normal play; no meaning found. | u8 | unknown |
| SRAM | 7161 | 1 | title menu level | 0 = title menu shows only New Game and Settings; 1 = adds Diary (load) and the cursor starts on it; 2 = also adds a further option. Set to 1 by the first diary save. | u8 | confirmed |
| SRAM | 7162 | 1 | button layout | Index of the button mapping used by menus (times 12 into a pad-mask table). | u8 | likely |
| SRAM | 7163 | 1 | text speed | Message speed 0/1/2 chosen in the Settings menu (default 1); the text window uses value x 4 as the per-character delay. | u8 | confirmed |
| SRAM | 7164 | 3 | cards per diary | Number of cards held in diary 1, 2 and 3, shown next to each diary in the list. | u8 x3 | confirmed |
| SRAM | 7167 | 1 | options end tag | Always 03. | u8 | confirmed |
| SRAM | 7168 | 2 | options checksum | CRC-16/KERMIT over 7151-7167, stored low byte first. | u16le | confirmed |
| SRAM | 716A | E96 | unused | Not written by the save code; zero. | - | confirmed |
| Internal EEPROM | 0000 | 80 | owner profile | The console's owner data only; this game never writes to it. | - | confirmed |

## Saved fields (463)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x1d2f-1d36 | 8 | sram_0406 | - | 4 |
| SRAM window 0x10000-10003 | 4 | sram_0000 | - | 1 |
| SRAM window 0x10004 | 1 | sram_0004 | - | 2 |
| SRAM window 0x10005 | 1 | sram_0005 | - | 3 |
| SRAM window 0x10006 | 1 | sram_0006 | - | 2 |
| SRAM window 0x10007 | 1 | sram_0007 | - | 1 |
| SRAM window 0x10008 | 1 | sram_0008 | - | 3 |
| SRAM window 0x10009 | 1 | sram_0009 | - | 4 |
| SRAM window 0x100b4 | 1 | sram_00b4 | - | 4 |
| SRAM window 0x100b5-100b6 | 2 | sram_00b5 | - | 3 |
| SRAM window 0x100b7-100b8 | 2 | sram_00b7 | - | 3 |
| SRAM window 0x100b9-100c0 | 8 | sram_00b9 | - | 1 |
| SRAM window 0x100c1 | 1 | sram_00c1 | - | 2 |
| SRAM window 0x100c2 | 1 | sram_00c2 | - | 1 |
| SRAM window 0x100c3 | 1 | sram_00c3 | - | 2 |
| SRAM window 0x100c4 | 1 | sram_00c4 | - | 3 |
| SRAM window 0x100c5 | 1 | sram_00c5 | - | 2 |
| SRAM window 0x100c6-100cb | 6 | sram_00c6 | - | 1 |
| SRAM window 0x100cc-100cd | 2 | sram_00cc | - | 2 |
| SRAM window 0x100ce-100d1 | 4 | sram_00ce | - | 1 |
| SRAM window 0x100d2-100d3 | 2 | sram_00d2 | - | 3 |
| SRAM window 0x100d4-100d5 | 2 | sram_00d4 | - | 3 |
| SRAM window 0x100d6-100d7 | 2 | sram_00d6 | - | 4 |
| SRAM window 0x100d8-100d9 | 2 | sram_00d8 | - | 2 |
| SRAM window 0x100da-100db | 2 | sram_00da | - | 4 |
| SRAM window 0x11552-1193d | 1004 | sram_1552 | - | 0 |
| SRAM window 0x1193e | 1 | sram_193e | - | 13 |
| SRAM window 0x1193f | 1 | sram_193f | - | 12 |
| SRAM window 0x11940 | 1 | sram_1940 | - | 5 |
| SRAM window 0x11941 | 1 | sram_1941 | - | 2 |
| SRAM window 0x11942 | 1 | sram_1942 | - | 4 |
| SRAM window 0x11943 | 1 | sram_1943 | - | 3 |
| SRAM window 0x11944 | 1 | sram_1944 | - | 1 |
| SRAM window 0x11945-1195f | 27 | sram_1945 | - | 0 |
| SRAM window 0x11960-11961 | 2 | sram_1960 | - | 4 |
| SRAM window 0x11962-11963 | 2 | sram_1962 | - | 4 |
| SRAM window 0x11964-11965 | 2 | sram_1964 | - | 29 |
| SRAM window 0x11966-11967 | 2 | sram_1966 | - | 24 |
| SRAM window 0x11968-1196a | 3 | sram_1968 | - | 0 |
| SRAM window 0x1196b | 1 | sram_196b | - | 1 |
| SRAM window 0x1196c | 1 | sram_196c | - | 1 |
| SRAM window 0x1196d-11976 | 10 | sram_196d | - | 0 |
| SRAM window 0x11977-11978 | 2 | sram_1977 | - | 1 |
| SRAM window 0x11979-11983 | 11 | sram_1979 | - | 0 |
| SRAM window 0x11984 | 1 | sram_1984 | - | 2 |
| SRAM window 0x11985 | 1 | sram_1985 | - | 0 |
| SRAM window 0x11986 | 1 | sram_1986 | - | 2 |
| SRAM window 0x11987-11998 | 18 | sram_1987 | - | 0 |
| SRAM window 0x11999 | 1 | sram_1999 | - | 2 |
| SRAM window 0x1199a | 1 | sram_199a | - | 2 |
| SRAM window 0x1199b-119a4 | 10 | sram_199b | - | 0 |
| SRAM window 0x119a5-119a6 | 2 | sram_19a5 | - | 2 |
| SRAM window 0x119a7-119a8 | 2 | sram_19a7 | - | 2 |
| SRAM window 0x119a9-119b1 | 9 | sram_19a9 | - | 0 |
| SRAM window 0x119b2-119b3 | 2 | sram_19b2 | - | 2 |
| SRAM window 0x119b4 | 1 | sram_19b4 | - | 6 |
| SRAM window 0x119b5 | 1 | sram_19b5 | - | 0 |
| SRAM window 0x119b6 | 1 | sram_19b6 | - | 4 |
| SRAM window 0x119b7 | 1 | sram_19b7 | - | 0 |
| SRAM window 0x119b8 | 1 | sram_19b8 | - | 2 |
| SRAM window 0x119b9-119be | 6 | sram_19b9 | - | 0 |
| SRAM window 0x119bf | 1 | sram_19bf | - | 1 |
| SRAM window 0x119c0 | 1 | sram_19c0 | - | 4 |
| SRAM window 0x119c1 | 1 | sram_19c1 | - | 0 |
| SRAM window 0x119c2-119c3 | 2 | sram_19c2 | - | 3 |
| SRAM window 0x119c4 | 1 | sram_19c4 | - | 4 |
| SRAM window 0x119c5 | 1 | sram_19c5 | - | 0 |
| SRAM window 0x119c6-119c7 | 2 | sram_19c6 | - | 1 |
| SRAM window 0x119c8-119e3 | 28 | sram_19c8 | - | 0 |
| SRAM window 0x119e4-119e5 | 2 | sram_19e4 | - | 1 |
| SRAM window 0x119e6-119e7 | 2 | sram_19e6 | - | 2 |
| SRAM window 0x119e8-119e9 | 2 | sram_19e8 | - | 2 |
| SRAM window 0x119ea-119eb | 2 | sram_19ea | - | 0 |
| SRAM window 0x119ec-119ed | 2 | sram_19ec | - | 1 |
| SRAM window 0x119ee-119ef | 2 | sram_19ee | - | 1 |
| SRAM window 0x119f0-119f1 | 2 | sram_19f0 | - | 1 |
| SRAM window 0x119f2-119f4 | 3 | sram_19f2 | - | 0 |
| SRAM window 0x119f5 | 1 | sram_19f5 | - | 4 |
| SRAM window 0x119f6 | 1 | sram_19f6 | - | 4 |
| SRAM window 0x119f7-11a11 | 27 | sram_19f7 | - | 0 |
| SRAM window 0x11a12-11a13 | 2 | sram_1a12 | - | 2 |
| SRAM window 0x11a14-11a15 | 2 | sram_1a14 | - | 2 |
| SRAM window 0x11a16-11a17 | 2 | sram_1a16 | - | 2 |
| SRAM window 0x11a18-11a19 | 2 | sram_1a18 | - | 2 |
| SRAM window 0x11a1a-11a1b | 2 | sram_1a1a | - | 1 |
| SRAM window 0x11a1c | 1 | sram_1a1c | - | 3 |
| SRAM window 0x11a1d | 1 | sram_1a1d | - | 0 |
| SRAM window 0x11a1e-11a1f | 2 | sram_1a1e | - | 2 |
| SRAM window 0x11a20-11a21 | 2 | sram_1a20 | - | 1 |
| SRAM window 0x11a22-11a23 | 2 | sram_1a22 | - | 1 |
| SRAM window 0x11a24-11a25 | 2 | sram_1a24 | - | 1 |
| SRAM window 0x11a26-11a27 | 2 | sram_1a26 | - | 1 |
| SRAM window 0x11a28-11a29 | 2 | sram_1a28 | - | 1 |
| SRAM window 0x11a2a-11a2b | 2 | sram_1a2a | - | 1 |
| SRAM window 0x11a2c-11a2d | 2 | sram_1a2c | - | 1 |
| SRAM window 0x11a2e-11a2f | 2 | sram_1a2e | - | 1 |
| SRAM window 0x11a30-11a35 | 6 | sram_1a30 | - | 0 |
| SRAM window 0x11a36-11a37 | 2 | sram_1a36 | - | 1 |
| SRAM window 0x11a38-11a4a | 19 | sram_1a38 | - | 0 |
| SRAM window 0x11a4b | 1 | sram_1a4b | - | 6 |
| SRAM window 0x11a4c | 1 | sram_1a4c | - | 6 |
| SRAM window 0x11a4d-11a63 | 23 | sram_1a4d | - | 0 |
| SRAM window 0x11a64-11a65 | 2 | sram_1a64 | - | 1 |
| SRAM window 0x11a66-11a67 | 2 | sram_1a66 | - | 1 |
| SRAM window 0x11a68-11a69 | 2 | sram_1a68 | - | 7 |
| SRAM window 0x11a6a-11a6b | 2 | sram_1a6a | - | 5 |
| SRAM window 0x11a6c-11a6e | 3 | sram_1a6c | - | 0 |
| SRAM window 0x11a6f | 1 | sram_1a6f | - | 1 |
| SRAM window 0x11a70 | 1 | sram_1a70 | - | 1 |
| SRAM window 0x11a71-11a7c | 12 | sram_1a71 | - | 0 |
| SRAM window 0x11a7d-11a7e | 2 | sram_1a7d | - | 1 |
| SRAM window 0x11a7f-11a8a | 12 | sram_1a7f | - | 0 |
| SRAM window 0x11a8b | 1 | sram_1a8b | - | 7 |
| SRAM window 0x11a8c | 1 | sram_1a8c | - | 7 |
| SRAM window 0x11a8d-11aa3 | 23 | sram_1a8d | - | 0 |
| SRAM window 0x11aa4-11aa5 | 2 | sram_1aa4 | - | 5 |
| SRAM window 0x11aa6-11aa7 | 2 | sram_1aa6 | - | 1 |
| SRAM window 0x11aa8 | 1 | sram_1aa8 | - | 0 |
| SRAM window 0x11aa9 | 1 | sram_1aa9 | - | 3 |
| SRAM window 0x11aaa-11aab | 2 | sram_1aaa | - | 0 |
| SRAM window 0x11aac | 1 | sram_1aac | - | 3 |
| SRAM window 0x11aad | 1 | sram_1aad | - | 8 |
| SRAM window 0x11aae | 1 | sram_1aae | - | 0 |
| SRAM window 0x11aaf | 1 | sram_1aaf | - | 3 |
| SRAM window 0x11ab0 | 1 | sram_1ab0 | - | 10 |
| SRAM window 0x11ab1 | 1 | sram_1ab1 | - | 0 |
| SRAM window 0x11ab2 | 1 | sram_1ab2 | - | 3 |
| SRAM window 0x11ab3 | 1 | sram_1ab3 | - | 4 |
| SRAM window 0x11ab4-11ab5 | 2 | sram_1ab4 | - | 0 |
| SRAM window 0x11ab6 | 1 | sram_1ab6 | - | 3 |
| SRAM window 0x11ab7-11ab9 | 3 | sram_1ab7 | - | 0 |
| SRAM window 0x11aba | 1 | sram_1aba | - | 3 |
| SRAM window 0x11abb | 1 | sram_1abb | - | 0 |
| SRAM window 0x11abc | 1 | sram_1abc | - | 9 |
| SRAM window 0x11abd | 1 | sram_1abd | - | 0 |
| SRAM window 0x11abe | 1 | sram_1abe | - | 3 |
| SRAM window 0x11abf-11ac4 | 6 | sram_1abf | - | 0 |
| SRAM window 0x11ac5 | 1 | sram_1ac5 | - | 1 |
| SRAM window 0x11ac6 | 1 | sram_1ac6 | - | 1 |
| SRAM window 0x11ac7-11add | 23 | sram_1ac7 | - | 0 |
| SRAM window 0x11ade-11adf | 2 | sram_1ade | - | 2 |
| SRAM window 0x11ae0-11ae1 | 2 | sram_1ae0 | - | 2 |
| SRAM window 0x11ae2-11ae3 | 2 | sram_1ae2 | - | 2 |
| SRAM window 0x11ae4-11ae5 | 2 | sram_1ae4 | - | 2 |
| SRAM window 0x11ae6-11ae7 | 2 | sram_1ae6 | - | 2 |
| SRAM window 0x11ae8-11ae9 | 2 | sram_1ae8 | - | 2 |
| SRAM window 0x11aea-11aeb | 2 | sram_1aea | - | 34 |
| SRAM window 0x11aec-11aed | 2 | sram_1aec | - | 27 |
| SRAM window 0x11aee-11aef | 2 | sram_1aee | - | 1 |
| SRAM window 0x11af0 | 1 | sram_1af0 | - | 5 |
| SRAM window 0x11af1-11b09 | 25 | sram_1af1 | - | 0 |
| SRAM window 0x11b0a-11b0b | 2 | sram_1b0a | - | 5 |
| SRAM window 0x11b0c-11b0d | 2 | sram_1b0c | - | 1 |
| SRAM window 0x11b0e | 1 | sram_1b0e | - | 5 |
| SRAM window 0x11b0f | 1 | sram_1b0f | - | 0 |
| SRAM window 0x11b10 | 1 | sram_1b10 | - | 2 |
| SRAM window 0x11b11 | 1 | sram_1b11 | - | 0 |
| SRAM window 0x11b12 | 1 | sram_1b12 | - | 2 |
| SRAM window 0x11b13-11b15 | 3 | sram_1b13 | - | 0 |
| SRAM window 0x11b16 | 1 | sram_1b16 | - | 1 |
| SRAM window 0x11b17 | 1 | sram_1b17 | - | 0 |
| SRAM window 0x11b18 | 1 | sram_1b18 | - | 2 |
| SRAM window 0x11b19 | 1 | sram_1b19 | - | 0 |
| SRAM window 0x11b1a-11b1b | 2 | sram_1b1a | - | 3 |
| SRAM window 0x11b1c-11b1d | 2 | sram_1b1c | - | 1 |
| SRAM window 0x11b1e-11b1f | 2 | sram_1b1e | - | 1 |
| SRAM window 0x11b20 | 1 | sram_1b20 | - | 2 |
| SRAM window 0x11b21 | 1 | sram_1b21 | - | 0 |
| SRAM window 0x11b22-11b23 | 2 | sram_1b22 | - | 0 |
| SRAM window 0x11b24-11b25 | 2 | sram_1b24 | - | 0 |
| SRAM window 0x11b26-11b27 | 2 | sram_1b26 | - | 0 |
| SRAM window 0x11b28 | 1 | sram_1b28 | - | 0 |
| SRAM window 0x11b29 | 1 | sram_1b29 | - | 0 |
| SRAM window 0x11b2a | 1 | sram_1b2a | - | 0 |
| SRAM window 0x11b2b | 1 | sram_1b2b | - | 0 |
| SRAM window 0x11b2c | 1 | sram_1b2c | - | 0 |
| SRAM window 0x11b2d | 1 | sram_1b2d | - | 0 |
| SRAM window 0x11b2e | 1 | sram_1b2e | - | 0 |
| SRAM window 0x11b2f | 1 | sram_1b2f | - | 0 |
| SRAM window 0x11b30 | 1 | sram_1b30 | - | 0 |
| SRAM window 0x11b31-11b32 | 2 | sram_1b31 | - | 0 |
| SRAM window 0x11b33 | 1 | sram_1b33 | - | 1 |
| SRAM window 0x11b34-11b35 | 2 | sram_1b34 | - | 0 |
| SRAM window 0x11b36 | 1 | sram_1b36 | - | 1 |
| SRAM window 0x11b37 | 1 | sram_1b37 | - | 1 |
| SRAM window 0x11b38 | 1 | sram_1b38 | - | 0 |
| SRAM window 0x11b39 | 1 | sram_1b39 | - | 1 |
| SRAM window 0x11b3a | 1 | sram_1b3a | - | 2 |
| SRAM window 0x11b3b-11b3c | 2 | sram_1b3b | - | 0 |
| SRAM window 0x11b3d | 1 | sram_1b3d | - | 1 |
| SRAM window 0x11b3e-11b3f | 2 | sram_1b3e | - | 0 |
| SRAM window 0x11b40 | 1 | sram_1b40 | - | 1 |
| SRAM window 0x11b41-11b43 | 3 | sram_1b41 | - | 0 |
| SRAM window 0x11b44 | 1 | sram_1b44 | - | 1 |
| SRAM window 0x11b45 | 1 | sram_1b45 | - | 0 |
| SRAM window 0x11b46 | 1 | sram_1b46 | - | 1 |
| SRAM window 0x11b47 | 1 | sram_1b47 | - | 0 |
| SRAM window 0x11b48 | 1 | sram_1b48 | - | 1 |
| SRAM window 0x11b49-11b4b | 3 | sram_1b49 | - | 0 |
| SRAM window 0x11b4c-11b4d | 2 | sram_1b4c | - | 5 |
| SRAM window 0x11b4e | 1 | sram_1b4e | - | 3 |
| SRAM window 0x11b4f | 1 | sram_1b4f | - | 0 |
| SRAM window 0x11b50-11b51 | 2 | sram_1b50 | - | 2 |
| SRAM window 0x11b52-11b54 | 3 | sram_1b52 | - | 0 |
| SRAM window 0x11b55 | 1 | sram_1b55 | - | 3 |
| SRAM window 0x11b56 | 1 | sram_1b56 | - | 2 |
| SRAM window 0x11b57-11b62 | 12 | sram_1b57 | - | 0 |
| SRAM window 0x11b63-11b64 | 2 | sram_1b63 | - | 1 |
| SRAM window 0x11b65-11b6d | 9 | sram_1b65 | - | 0 |
| SRAM window 0x11b6e | 1 | sram_1b6e | - | 1 |
| SRAM window 0x11b6f-11b8d | 31 | sram_1b6f | - | 0 |
| SRAM window 0x11b8e | 1 | sram_1b8e | - | 3 |
| SRAM window 0x11b8f | 1 | sram_1b8f | - | 0 |
| SRAM window 0x11b90-11b91 | 2 | sram_1b90 | - | 2 |
| SRAM window 0x11b92-11b93 | 2 | sram_1b92 | - | 0 |
| SRAM window 0x11b94-11b95 | 2 | sram_1b94 | - | 0 |
| SRAM window 0x11b96 | 1 | sram_1b96 | - | 2 |
| SRAM window 0x11b97-11ba0 | 10 | sram_1b97 | - | 6 |
| SRAM window 0x11ba1 | 1 | sram_1ba1 | - | 5 |
| SRAM window 0x11ba2 | 1 | sram_1ba2 | - | 5 |
| SRAM window 0x11ba3-11bb9 | 23 | sram_1ba3 | - | 24 |
| SRAM window 0x11bba | 1 | sram_1bba | - | 14 |
| SRAM window 0x11bbb | 1 | sram_1bbb | - | 0 |
| SRAM window 0x11bbc-11bbd | 2 | sram_1bbc | - | 9 |
| SRAM window 0x11bbe-11bbf | 2 | sram_1bbe | - | 34 |
| SRAM window 0x11bc0-11bc1 | 2 | sram_1bc0 | - | 1 |
| SRAM window 0x11bc2-11bc3 | 2 | sram_1bc2 | - | 1 |
| SRAM window 0x11bc4-11bdf | 28 | sram_1bc4 | - | 0 |
| SRAM window 0x11be0-11be1 | 2 | sram_1be0 | - | 1 |
| SRAM window 0x11be2-11bfd | 28 | sram_1be2 | - | 0 |
| SRAM window 0x11bfe-11bff | 2 | sram_1bfe | - | 1 |
| SRAM window 0x11c00-11c01 | 2 | sram_1c00 | - | 2 |
| SRAM window 0x11c02-11c03 | 2 | sram_1c02 | - | 1 |
| SRAM window 0x11c04-11c05 | 2 | sram_1c04 | - | 3 |
| SRAM window 0x11c06-11c07 | 2 | sram_1c06 | - | 1 |
| SRAM window 0x11c08-11c09 | 2 | sram_1c08 | - | 1 |
| SRAM window 0x11c0a-11c11 | 8 | sram_1c0a | - | 0 |
| SRAM window 0x11c12 | 1 | sram_1c12 | - | 1 |
| SRAM window 0x11c13 | 1 | sram_1c13 | - | 0 |
| SRAM window 0x11c14 | 1 | sram_1c14 | - | 3 |
| SRAM window 0x11c15 | 1 | sram_1c15 | - | 2 |
| SRAM window 0x11c16 | 1 | sram_1c16 | - | 1 |
| SRAM window 0x11c17-11c22 | 12 | sram_1c17 | - | 0 |
| SRAM window 0x11c23-11c24 | 2 | sram_1c23 | - | 1 |
| SRAM window 0x11c25-11c26 | 2 | sram_1c25 | - | 1 |
| SRAM window 0x11c27-11c28 | 2 | sram_1c27 | - | 2 |
| SRAM window 0x11c29-11c2a | 2 | sram_1c29 | - | 1 |
| SRAM window 0x11c2b-11c2c | 2 | sram_1c2b | - | 1 |
| SRAM window 0x11c2d-11c34 | 8 | sram_1c2d | - | 0 |
| SRAM window 0x11c35 | 1 | sram_1c35 | - | 1 |
| SRAM window 0x11c36 | 1 | sram_1c36 | - | 0 |
| SRAM window 0x11c37 | 1 | sram_1c37 | - | 5 |
| SRAM window 0x11c38 | 1 | sram_1c38 | - | 2 |
| SRAM window 0x11c39 | 1 | sram_1c39 | - | 1 |
| SRAM window 0x11c3a-11c3e | 5 | sram_1c3a | - | 0 |
| SRAM window 0x11c3f | 1 | sram_1c3f | - | 2 |
| SRAM window 0x11c40 | 1 | sram_1c40 | - | 2 |
| SRAM window 0x11c41-11c4c | 12 | sram_1c41 | - | 0 |
| SRAM window 0x11c4d-11c4e | 2 | sram_1c4d | - | 1 |
| SRAM window 0x11c4f-11c57 | 9 | sram_1c4f | - | 0 |
| SRAM window 0x11c58-11c59 | 2 | sram_1c58 | - | 2 |
| SRAM window 0x11c5a | 1 | sram_1c5a | - | 4 |
| SRAM window 0x11c5b | 1 | sram_1c5b | - | 0 |
| SRAM window 0x11c5c-11c65 | 10 | sram_1c5c | - | 0 |
| SRAM window 0x11c66 | 1 | sram_1c66 | - | 2 |
| SRAM window 0x11c67-11c6c | 6 | sram_1c67 | - | 0 |
| SRAM window 0x11c6d | 1 | sram_1c6d | - | 1 |
| SRAM window 0x11c6e-11c79 | 12 | sram_1c6e | - | 0 |
| SRAM window 0x11c7a-11c7b | 2 | sram_1c7a | - | 1 |
| SRAM window 0x11c7c-11c7d | 2 | sram_1c7c | - | 1 |
| SRAM window 0x11c7e-11c7f | 2 | sram_1c7e | - | 1 |
| SRAM window 0x11c80-11c81 | 2 | sram_1c80 | - | 1 |
| SRAM window 0x11c82-11c84 | 3 | sram_1c82 | - | 0 |
| SRAM window 0x11c85 | 1 | sram_1c85 | - | 4 |
| SRAM window 0x11c86 | 1 | sram_1c86 | - | 4 |
| SRAM window 0x11c87-11c8f | 9 | sram_1c87 | - | 0 |
| SRAM window 0x11c90-11c91 | 2 | sram_1c90 | - | 2 |
| SRAM window 0x11c92-11c95 | 4 | sram_1c92 | - | 0 |
| SRAM window 0x11c96-11c97 | 2 | sram_1c96 | - | 1 |
| SRAM window 0x11c98-11c99 | 2 | sram_1c98 | - | 1 |
| SRAM window 0x11c9a | 1 | sram_1c9a | - | 0 |
| SRAM window 0x11c9b | 1 | sram_1c9b | - | 1 |
| SRAM window 0x11c9c | 1 | sram_1c9c | - | 1 |
| SRAM window 0x11c9d | 1 | sram_1c9d | - | 1 |
| SRAM window 0x11c9e-11c9f | 2 | sram_1c9e | - | 4 |
| SRAM window 0x11ca0-11ca1 | 2 | sram_1ca0 | - | 1 |
| SRAM window 0x11ca2 | 1 | sram_1ca2 | - | 1 |
| SRAM window 0x11ca3-11ca8 | 6 | sram_1ca3 | - | 0 |
| SRAM window 0x11ca9-11caa | 2 | sram_1ca9 | - | 1 |
| SRAM window 0x11cab-11cb2 | 8 | sram_1cab | - | 0 |
| SRAM window 0x11cb3-11cb4 | 2 | sram_1cb3 | - | 1 |
| SRAM window 0x11cb5-11cb8 | 4 | sram_1cb5 | - | 0 |
| SRAM window 0x11cb9-11cba | 2 | sram_1cb9 | - | 1 |
| SRAM window 0x11cbb-11cbc | 2 | sram_1cbb | - | 1 |
| SRAM window 0x11cbd | 1 | sram_1cbd | - | 0 |
| SRAM window 0x11cbe | 1 | sram_1cbe | - | 1 |
| SRAM window 0x11cbf | 1 | sram_1cbf | - | 1 |
| SRAM window 0x11cc0 | 1 | sram_1cc0 | - | 1 |
| SRAM window 0x11cc1-11d9b | 219 | sram_1cc1 | - | 0 |
| SRAM window 0x11d9c-11d9d | 2 | sram_1d9c | - | 0 |
| SRAM window 0x11d9e-11d9f | 2 | sram_1d9e | - | 0 |
| SRAM window 0x11da0-11da1 | 2 | sram_1da0 | - | 52 |
| SRAM window 0x11da2-11da3 | 2 | sram_1da2 | - | 1 |
| SRAM window 0x11da4-11da5 | 2 | sram_1da4 | - | 9 |
| SRAM window 0x11da6-11da7 | 2 | sram_1da6 | - | 9 |
| SRAM window 0x11da8-11da9 | 2 | sram_1da8 | - | 11 |
| SRAM window 0x11daa-11dab | 2 | sram_1daa | - | 3 |
| SRAM window 0x11dac-11dad | 2 | sram_1dac | - | 1 |
| SRAM window 0x11dae-11daf | 2 | sram_1dae | - | 1 |
| SRAM window 0x11db0-11db3 | 4 | sram_1db0 | - | 0 |
| SRAM window 0x11db4-11db5 | 2 | sram_1db4 | - | 2 |
| SRAM window 0x11db6-11dcb | 22 | sram_1db6 | - | 0 |
| SRAM window 0x11dcc-11dcd | 2 | sram_1dcc | - | 82 |
| SRAM window 0x11dce-11dcf | 2 | sram_1dce | - | 0 |
| SRAM window 0x11dd0 | 1 | sram_1dd0 | - | 2 |
| SRAM window 0x11dd1-11dd3 | 3 | sram_1dd1 | - | 0 |
| SRAM window 0x11dd4-11dd5 | 2 | sram_1dd4 | - | 4 |
| SRAM window 0x11dd6-11dd7 | 2 | sram_1dd6 | - | 4 |
| SRAM window 0x11dd8 | 1 | sram_1dd8 | - | 3 |
| SRAM window 0x11dd9 | 1 | sram_1dd9 | - | 0 |
| SRAM window 0x11dda-11ddb | 2 | sram_1dda | - | 7 |
| SRAM window 0x11ddc-11ddd | 2 | sram_1ddc | - | 0 |
| SRAM window 0x11dde-11ddf | 2 | sram_1dde | - | 1 |
| SRAM window 0x11de0-11de1 | 2 | sram_1de0 | - | 1 |
| SRAM window 0x11de2 | 1 | sram_1de2 | - | 2 |
| SRAM window 0x11de3 | 1 | sram_1de3 | - | 0 |
| SRAM window 0x11de4 | 1 | sram_1de4 | - | 8 |
| SRAM window 0x11de5 | 1 | sram_1de5 | - | 2 |
| SRAM window 0x11de6-11dee | 9 | sram_1de6 | - | 0 |
| SRAM window 0x11def | 1 | sram_1def | - | 5 |
| SRAM window 0x11df0-11e52 | 99 | sram_1df0 | - | 0 |
| SRAM window 0x11e53 | 1 | sram_1e53 | - | 7 |
| SRAM window 0x11e54 | 1 | sram_1e54 | - | 7 |
| SRAM window 0x11e55-11e60 | 12 | sram_1e55 | - | 0 |
| SRAM window 0x11e61-11e62 | 2 | sram_1e61 | - | 4 |
| SRAM window 0x11e63-11e6b | 9 | sram_1e63 | - | 0 |
| SRAM window 0x11e6c | 1 | sram_1e6c | - | 2 |
| SRAM window 0x11e6d | 1 | sram_1e6d | - | 0 |
| SRAM window 0x11e6e | 1 | sram_1e6e | - | 16 |
| SRAM window 0x11e6f | 1 | sram_1e6f | - | 16 |
| SRAM window 0x11e70 | 1 | sram_1e70 | - | 15 |
| SRAM window 0x11e71 | 1 | sram_1e71 | - | 7 |
| SRAM window 0x11e72-11e77 | 6 | sram_1e72 | - | 0 |
| SRAM window 0x11e78 | 1 | sram_1e78 | - | 2 |
| SRAM window 0x11e79 | 1 | sram_1e79 | - | 0 |
| SRAM window 0x11e7a | 1 | sram_1e7a | - | 5 |
| SRAM window 0x11e7b | 1 | sram_1e7b | - | 0 |
| SRAM window 0x11e7c | 1 | sram_1e7c | - | 18 |
| SRAM window 0x11e7d | 1 | sram_1e7d | - | 0 |
| SRAM window 0x11e7e-11e7f | 2 | sram_1e7e | - | 3 |
| SRAM window 0x11e80-11e81 | 2 | sram_1e80 | - | 1 |
| SRAM window 0x11e82 | 1 | sram_1e82 | - | 1 |
| SRAM window 0x11e83-11e8c | 10 | sram_1e83 | - | 0 |
| SRAM window 0x11e8d | 1 | sram_1e8d | - | 1 |
| SRAM window 0x11e8e-11e99 | 12 | sram_1e8e | - | 0 |
| SRAM window 0x11e9a-11e9b | 2 | sram_1e9a | - | 4 |
| SRAM window 0x11e9c | 1 | sram_1e9c | - | 3 |
| SRAM window 0x11e9d | 1 | sram_1e9d | - | 0 |
| SRAM window 0x11e9e | 1 | sram_1e9e | - | 1 |
| SRAM window 0x11e9f | 1 | sram_1e9f | - | 1 |
| SRAM window 0x11ea0-11ea1 | 2 | sram_1ea0 | - | 5 |
| SRAM window 0x11ea2-11ea3 | 2 | sram_1ea2 | - | 3 |
| SRAM window 0x11ea4-11ea5 | 2 | sram_1ea4 | - | 4 |
| SRAM window 0x11ea6-11ea7 | 2 | sram_1ea6 | - | 3 |
| SRAM window 0x11ea8-11ea9 | 2 | sram_1ea8 | - | 1 |
| SRAM window 0x11eaa-11eac | 3 | sram_1eaa | - | 0 |
| SRAM window 0x11ead | 1 | sram_1ead | - | 2 |
| SRAM window 0x11eae | 1 | sram_1eae | - | 2 |
| SRAM window 0x11eaf-11eba | 12 | sram_1eaf | - | 0 |
| SRAM window 0x11ebb-11ebc | 2 | sram_1ebb | - | 2 |
| SRAM window 0x11ebd-11ec5 | 9 | sram_1ebd | - | 0 |
| SRAM window 0x11ec6-11ec7 | 2 | sram_1ec6 | - | 1 |
| SRAM window 0x11ec8-11ec9 | 2 | sram_1ec8 | - | 1 |
| SRAM window 0x11eca | 1 | sram_1eca | - | 4 |
| SRAM window 0x11ecb-11ee7 | 29 | sram_1ecb | - | 0 |
| SRAM window 0x11ee8-11ee9 | 2 | sram_1ee8 | - | 1 |
| SRAM window 0x11eea-11eec | 3 | sram_1eea | - | 0 |
| SRAM window 0x11eed | 1 | sram_1eed | - | 4 |
| SRAM window 0x11eee | 1 | sram_1eee | - | 4 |
| SRAM window 0x11eef-11efa | 12 | sram_1eef | - | 0 |
| SRAM window 0x11efb-11efc | 2 | sram_1efb | - | 2 |
| SRAM window 0x11efd-11f05 | 9 | sram_1efd | - | 0 |
| SRAM window 0x11f06-11f07 | 2 | sram_1f06 | - | 1 |
| SRAM window 0x11f08-11f09 | 2 | sram_1f08 | - | 1 |
| SRAM window 0x11f0a-11f0b | 2 | sram_1f0a | - | 2 |
| SRAM window 0x11f0c-11f0e | 3 | sram_1f0c | - | 0 |
| SRAM window 0x11f0f | 1 | sram_1f0f | - | 2 |
| SRAM window 0x11f10 | 1 | sram_1f10 | - | 2 |
| SRAM window 0x11f11-11f27 | 23 | sram_1f11 | - | 0 |
| SRAM window 0x11f28-11f29 | 2 | sram_1f28 | - | 2 |
| SRAM window 0x11f2a-11f2b | 2 | sram_1f2a | - | 1 |
| SRAM window 0x11f2c-11f2e | 3 | sram_1f2c | - | 0 |
| SRAM window 0x11f2f | 1 | sram_1f2f | - | 2 |
| SRAM window 0x11f30 | 1 | sram_1f30 | - | 2 |
| SRAM window 0x11f31-11f47 | 23 | sram_1f31 | - | 0 |
| SRAM window 0x11f48-11f49 | 2 | sram_1f48 | - | 1 |
| SRAM window 0x11f4a-11f4c | 3 | sram_1f4a | - | 0 |
| SRAM window 0x11f4d | 1 | sram_1f4d | - | 2 |
| SRAM window 0x11f4e | 1 | sram_1f4e | - | 2 |
| SRAM window 0x11f4f-11f5a | 12 | sram_1f4f | - | 0 |
| SRAM window 0x11f5b-11f5c | 2 | sram_1f5b | - | 2 |
| SRAM window 0x11f5d-11f65 | 9 | sram_1f5d | - | 0 |
| SRAM window 0x11f66-11f67 | 2 | sram_1f66 | - | 1 |
| SRAM window 0x11f68 | 1 | sram_1f68 | - | 3 |
| SRAM window 0x11f69-11f85 | 29 | sram_1f69 | - | 0 |
| SRAM window 0x11f86-11f87 | 2 | sram_1f86 | - | 1 |
| SRAM window 0x11f88-11f8a | 3 | sram_1f88 | - | 0 |
| SRAM window 0x11f8b | 1 | sram_1f8b | - | 1 |
| SRAM window 0x11f8c | 1 | sram_1f8c | - | 1 |
| SRAM window 0x11f8d-11f96 | 10 | sram_1f8d | - | 0 |
| SRAM window 0x11f97-11f98 | 2 | sram_1f97 | - | 1 |
| SRAM window 0x11f99-11f9c | 4 | sram_1f99 | - | 0 |
| SRAM window 0x11f9d | 1 | sram_1f9d | - | 0 |
| SRAM window 0x11f9e-11fa3 | 6 | sram_1f9e | - | 0 |
| SRAM window 0x11fa4 | 1 | sram_1fa4 | - | 2 |
| SRAM window 0x11fa5 | 1 | sram_1fa5 | - | 0 |
| SRAM window 0x11fa6 | 1 | sram_1fa6 | - | 2 |
| SRAM window 0x11fa7-11fb8 | 18 | sram_1fa7 | - | 0 |
| SRAM window 0x11fb9 | 1 | sram_1fb9 | - | 1 |
| SRAM window 0x11fba | 1 | sram_1fba | - | 1 |
| SRAM window 0x11fbb-11fc4 | 10 | sram_1fbb | - | 0 |
| SRAM window 0x11fc5-11fc6 | 2 | sram_1fc5 | - | 1 |
| SRAM window 0x11fc7-11fc8 | 2 | sram_1fc7 | - | 1 |
| SRAM window 0x11fc9-11fd1 | 9 | sram_1fc9 | - | 0 |
| SRAM window 0x11fd2-11fd3 | 2 | sram_1fd2 | - | 1 |
| SRAM window 0x11fd4-11fd5 | 2 | sram_1fd4 | - | 0 |
| SRAM window 0x11fd6 | 1 | sram_1fd6 | - | 4 |
| SRAM window 0x11fd7 | 1 | sram_1fd7 | - | 0 |
| SRAM window 0x11fd8 | 1 | sram_1fd8 | - | 2 |
| SRAM window 0x11fd9 | 1 | sram_1fd9 | - | 0 |
| SRAM window 0x11fda-11fdb | 2 | sram_1fda | - | 1 |
| SRAM window 0x11fdc | 1 | sram_1fdc | - | 2 |
| SRAM window 0x11fdd | 1 | sram_1fdd | - | 0 |
| SRAM window 0x11fde-11fdf | 2 | sram_1fde | - | 2 |
| SRAM window 0x11fe0-11fe1 | 2 | sram_1fe0 | - | 1 |
| SRAM window 0x11fe2-11fe3 | 2 | sram_1fe2 | - | 1 |
| SRAM window 0x11fe4 | 1 | sram_1fe4 | - | 1 |
| SRAM window 0x11fe5-12e41 | 3677 | sram_1fe5 | - | 0 |
| SRAM window 0x12fd2-148c1 | 6384 | sram_2fd2 | - | 0 |
| SRAM window 0x14a52-16341 | 6384 | sram_4a52 | - | 0 |
| SRAM window 0x10adc-10b09 | 46 | story_event_flags | diff path: 0ADC bit0 new game, 0AF6 bits test saves, 0AF7 test saves, 0AE7 a test save, 0B05 test saves, 0ADD a test save; init d000:7056 | d000:7056(new game),event-script interpreter e000:9c79 |
| SRAM window 0x10b0a-10b0b | 2 | money | code d000:7056 init, e000:002e subtract/refuse, e000:944b +700 cap, e000:0e63 display; diff a test save | d000:7056,e000:002e,e000:944b,d000:82fd(orphan) |
| SRAM window 0x10b14-10b23 | 16 | affinity_table | code d000:7056 init; event ops per earlier catalog (unverified here); diff: static in play | d000:7056,event-script interpreter |
| SRAM window 0x10b24-10b25 | 2 | bought_item_flags | code e000:002e set/test, e000:944b clear, d000:7056 init 0x2001; diff a test save | d000:7056,e000:002e,e000:944b |
| SRAM window 0x10b26-10b32 | 13 | captured_cards | code e000:1f87 count/merge, d000:293a sc0x36 grant, d000:7056 cheat; diff 03/0F/3F/FF test saves | card-capture events,d000:293a,d000:7056(cheat) |
| SRAM window 0x10b35-10b38 | 4 | ability_stats_1_4 | code d000:7056 init, d000:cd65 +/- via delta table, d000:a5c8 status display + derived inputs; diff test saves | d000:7056,d000:cd65,d000:82fd(orphan) |
| SRAM window 0x10b39 | 1 | stat_5 | code d000:a5c8 + d000:cd65 (cap 199); diff test save: 4 test save: 7 | d000:7056,d000:cd65 |
| SRAM window 0x10b3b | 1 | calendar_month | code d000:df8d wrap, d000:7056 init 4; diff static 4; list shows | d000:df8d,d000:7056,d000:8340(orphan) |
| SRAM window 0x10b3c | 1 | calendar_day | code d000:df8d; diff 3..18 incl story skips test saves; list shows | d000:df8d,d000:7056,d000:8340(orphan) |
| SRAM window 0x10b3d | 1 | calendar_weekday | code d000:df8d mod7; diff 0 on 4/4,4/11,4/18; screen 4/18 Sun | d000:df8d,d000:7056,d000:8340(orphan) |
| SRAM window 0x10b3f | 1 | week_counter | code d000:df8d; diff 0->1 a test save ->2 a test save ->3 a test save | d000:df8d,d000:7056 |
| SRAM window 0x10b40-10b41 | 2 | daily_choices | code d000:a5c8 writes, d000:cd65 applies via stat-delta table; diff 00/03/04/07/FF a test save-a test save | d000:a5c8 |
| SRAM window 0x10b4a-10b56 | 13 | card_album | code e000:1f87 OR at save, d000:293a sc0x36, d000:7056 cheat fill; diff a test save FF | e000:1f87,d000:293a,d000:7056 |
| SRAM window 0x10b58 | 1 | title_menu_level | code 8000:62a7 count+cursor, e000:1f87 0->1, d000:293a + cheat =2; reviewer a test save vs blank; diff a test save | e000:1f87,d000:293a,d000:7056,boot 8000:622d |
| SRAM window 0x10b59 | 1 | button_layout | code readers 8000:62a7, d000:7056, d000:4265 (xrefs); diff: always 0 | unknown (boot default 0 via memset; no change observed) |
| SRAM window 0x10b5a | 1 | text_speed | code 8000:62a7 3-choice write, d000:617c &lt;&lt;2 use, 8000:622d default; diff a test save ->1 | 8000:62a7,boot 8000:622d |
| SRAM window 0x17000-1714f | 336 | diary_slots | code d000:8114/81fb/825e; a test save slot1, a test save slot2; CRC proven 405/405 | d000:8114 |
| SRAM window 0x17150-17169 | 26 | options_record | code 8000:622d boot check; valid since a test save; CRC proven | d000:8114 |
| SRAM window 0x10b10-10b13 | 4 | unk_0b10 | diff: zero in all 403 states | d000:7056(zero init) |
| SRAM window 0x10b33-10b34 | 2 | unk_0b33 | diff: zero in all 403 states | d000:7056(zero init) |
| SRAM window 0x10b3a | 1 | unk_0b3a | diff: zero in all 403 states | d000:7056(zero init) |
| SRAM window 0x10b3e | 1 | unk_0b3e | code e000:1f87 (nonzero takes other branch); diff: zero in all 403 states | d000:7056(zero init) |
| SRAM window 0x10b57 | 1 | unk_0b57 | code d000:7056 memset len 0xF covers it; diff: zero in all 403 states | d000:7056,boot 8000:622d(zero) |

## Game code that changes saved values (102)

| Address | Name | Updates |
|---|---|---|
| 8000:0000 | scene_24_enter | sram_1c58, sram_1c9e |
| 8000:0025 | scene_25_story | sram_1c00, sram_1c04, sram_1c3f, sram_1c40, sram_1c5a, sram_1c66, sram_1c6d |
| 8000:0b5c | scene_25_text | sram_1c3f, sram_1c40, sram_1c4d |
| 8000:0f51 | scene_25_records | sram_1964, sram_1966 |
| 8000:1505 | scene_26_enter | sram_1c9e |
| 8000:1524 | scene_27_story | sram_193e, sram_193f, sram_1964, sram_1966, sram_1c7a, sram_1c7c, sram_1c7e, sram_1c80, sram_1c85, sram_1c86 |
| 8000:1f48 | scene_28_enter | sram_1c58, sram_1c9e, sram_1ea8 |
| 8000:1f73 | scene_29_story | sram_1c5a, sram_1c66, sram_1ca0, sram_1da0, sram_1da4, sram_1da6, sram_1da8, sram_1daa, sram_1dac, sram_1dae, sram_1db4, sram_1dd0, sram_1dd4, sram_1dd6, sram_1dd8, sram_1dde, sram_1de0, sram_1de2, sram_1e53, sram_1e54,  |
| 8000:3e3a | card_battle_stats | sram_1da0, sram_1da2, sram_1dcc, sram_1dda, sram_1de4, sram_1de5, sram_1def, sram_1e7c, sram_1e7e |
| 8000:5b7e | card_battle_setup | sram_1e6e, sram_1e6f, sram_1e70, sram_1e71 |
| 8000:622d | boot_options_load | 1000:0B4A-0B5D live; on bad record: defaults,  rewrite options,  wipe 7000-714F |
| 8000:62a7 | title_menu | cursor + settings choice -> 0B5A; item count from 0B58 |
| 8000:72cb | scene_2c_enter | sram_1ee8 |
| 8000:72ea | scene_2d_story | sram_1ec8, sram_1eca |
| 8000:79a5 | scene_2e_enter | sram_1f0a |
| 8000:79bf | scene_2f_story_main | sram_1eed, sram_1eee, sram_1efb, sram_1f06, sram_1f08 |
| 8000:869f | scene_30_enter | sram_1f28 |
| 8000:86be | scene_31_duel_intro | sram_1f0f, sram_1f10 |
| 8000:8d2e | scene_32_enter | sram_1f48 |
| 8000:8d4d | scene_33_duel_intro | sram_1f2a, sram_1f2f, sram_1f30 |
| 8000:91d6 | scene_34_enter | sram_1f66 |
| 8000:91f5 | scene_35_story | sram_1f4d, sram_1f4e, sram_1f5b |
| 8000:9518 | scene_36_enter | sram_1f86 |
| 8000:9532 | scene_37_branch | sram_1f68 |
| 8000:97f6 | scene_38_enter | sram_1fda |
| 8000:9824 | scene_39_ending | sram_1fd2, sram_1fd6, sram_1fdc, sram_1fe0, sram_1fe2, sram_1fe4 |
| 8000:9e4a | menu_text_print | sram_1fb9, sram_1fba, sram_1fc5, sram_1fc7 |
| 8000:9ea2 | menu_list_build | sram_1fa4, sram_1fa6 |
| 8000:a0c4 | scene_39_input | sram_1fd6 |
| 8000:a34c | scene_39_menu | sram_1f8b, sram_1f8c, sram_1f97, sram_1fd8, sram_1fdc |
| 8000:a4a4 | scene_39_random | - |
| 8000:a5c9 | sys_memcpy | sram_1b97_work |
| 8000:a5e4 | sys_memset | - |
| d000:001a reset | reset | sram_0000, sram_0004, sram_0005, sram_0006, sram_0007, sram_0008, sram_0009, sram_00b4, sram_00b5, sram_00b7, sram_00b9, sram_00c1, sram_00c2, sram_00c3, sram_00c4, sram_00c5, sram_00c6, sram_00cc, sram_00ce, sram_00d2,  |
| d000:0229 | sys_frame_driver | sram_0009 |
| d000:07a7 | link_rx_buf_init | sram_0004, sram_00b5, sram_00b7 |
| d000:081c | sys_wait_line | sram_0005, sram_0006 |
| d000:08f1 | snd_queue_push | sram_0406 |
| d000:092d | snd_queue_process | sram_0406 |
| d000:0994 | snd_cmd_play | sram_00cc, sram_00d2, sram_00d4, sram_1c14, sram_1c37, sram_1c90, sram_1c96, sram_1c98, sram_1c9b, sram_1c9c, sram_1c9d, sram_1ca2, sram_1ca9, sram_1cb3, sram_1cb9, sram_1cbb, sram_1cbe, sram_1cbf, sram_1cc0 |
| d000:0b9a | snd_cmd_stop | sram_00b4, sram_00c1, sram_00c3, sram_00c4, sram_00d2, sram_00d4, sram_00d6, sram_1c00, sram_1c02, sram_1c04, sram_1c12, sram_1c14, sram_1c15, sram_1c23, sram_1c25, sram_1c27, sram_1c35, sram_1c37, sram_1c38 |
| d000:0e2b | snd_init | sram_00b4, sram_00b5, sram_00b7, sram_00c4, sram_00c5, sram_00d6, sram_00d8, sram_00da, sram_0406, sram_1c04, sram_1c06, sram_1c08, sram_1c15, sram_1c16, sram_1c27, sram_1c29, sram_1c2b, sram_1c38, sram_1c39 |
| d000:0fc5 | snd_ch2_fx_tick | sram_1c37 |
| d000:1700 | sys_task_switch | sram_0008, sram_00b4, sram_00d6, sram_00da |
| d000:1cd3 | sys_main_loop | sram_0009 |
| d000:2189 | sys_random_range | - |
| d000:617c | text_window_setup | print ctx byte10 = 0B5A*4 (glyph delay) |
| d000:6255 | txt_print | sram_1ba3 |
| d000:6597 | txt_print_glyph | sram_1b97, sram_1ba3 |
| d000:7056 | main_menu_and_new_game | new-game init block (money/stats/date/affinity/bought/flags); title cheat (album fill,  0B58,  save) |
| d000:82fd | state_init_variant | 1000:0ADC block fill + alt defaults (day=1,  wd=1,  stats=0x14,  money=0) |
| d000:8b1c | link_msg_send_typed | sram_1c9e |
| d000:8bff | link_msg_store | - |
| d000:912f | link_duel_deal | - |
| d000:93e9 | link_duel_play_turn | -, sram_1e9e_work |
| d000:a5c8 | daily_hub | derived 0B0C/0B0E recompute; status screen; daily choices 0B40/41 writes |
| d000:cd65 | card_grid | day resolution: derived recompute; stat deltas from 0B40/41 table; calls next-day |
| d000:ee97 | gfx_map_attr_rect | sram_1964, sram_1966 |
| d000:f21c | card_name_print | sram_1964, sram_1966 |
| d000:f293 | gfx_map_cell_ptr | - |
| e000:0000 | scene_12_enter | sram_19c6 |
| e000:002e | shop_menu | money -= price; bought bit set; refuse messages |
| e000:09c8 | menu_text_print_09c8 | sram_1999, sram_199a, sram_19a5, sram_19a7 |
| e000:0a22 | menu_range_filter | sram_1984, sram_1986 |
| e000:0b53 | scene_13_grid | sram_19c0 |
| e000:0dc8 | scene_13_text | sram_196b, sram_196c, sram_1977 |
| e000:0e63 | scene_13_score | sram_1999, sram_199a, sram_19a5, sram_19a7, sram_19b8, sram_19bf |
| e000:0f1e | scene_13_cursor | sram_19b4, sram_19b6, sram_19c0 |
| e000:10ee | scene_13_table | sram_19b2, sram_19b4 |
| e000:1214 | scene_14_enter | sram_19e4 |
| e000:16bd | scene_16_enter | sram_19e6, sram_19e8, sram_19ec, sram_19ee, sram_19f0, sram_1a12, sram_1a14, sram_1a16, sram_1a18, sram_1a1a, sram_1a1c, sram_1a1e, sram_1a20 |
| e000:173c | scene_17_story | sram_19e6, sram_19e8, sram_19f5, sram_19f6, sram_1a12, sram_1a14, sram_1a16, sram_1a18, sram_1a1c, sram_1a1e, sram_1bba, sram_1bbc |
| e000:1f68 | scene_18_enter | sram_1a66 |
| e000:1f87 | diary_menu | diary save (8114 slot) + album merge + counts + 0B58 0->1 + options save; load (81fb); list |
| e000:2cc0 | scene_1a_enter | sram_1a68, sram_1a6a, sram_1aa4, sram_1aa6 |
| e000:2cf1 | scene_1b_hub | sram_1a68, sram_1a6a, sram_1a6f, sram_1a70, sram_1a7d, sram_1a8b, sram_1a8c, sram_1aa4, sram_1bba, sram_1bbc, sram_1fde |
| e000:4720 | scene_0c_enter | sram_1b1c, sram_1b1e, sram_1b50 |
| e000:474b | scene_0d_card_menu | sram_1960, sram_1962, sram_1aa9, sram_1aac, sram_1aad, sram_1aaf, sram_1ab0, sram_1ab2, sram_1ab3, sram_1ab6, sram_1aba, sram_1abc, sram_1abe, sram_1ade, sram_1ae0, sram_1ae2, sram_1ae4, sram_1ae6, sram_1ae8, sram_1aea,  |
| e000:76de | gfx_gauge_tiles | sram_1964, sram_1966 |
| e000:782a | card_deck_shuffle | sram_1960, sram_1962 |
| e000:79a3 | scene_0d_deck_list | sram_193e, sram_193f, sram_1940, sram_1941, sram_1942, sram_1943, sram_1944, sram_1ac5, sram_1ac6 |
| e000:82b6 | mode_enter_1b50 | sram_1b50 |
| e000:82ce | scene_0d_driver | sram_1960, sram_1962, sram_1b4c, sram_1b4e, sram_1b55, sram_1b56, sram_1b6e, sram_1b8e, sram_1f0a |
| e000:8f5a | scene_0d_text | sram_193e, sram_1b55, sram_1b56, sram_1b63 |
| e000:9188 | scene_0d_records | sram_1960, sram_1962 |
| e000:92b6 | card_draw_odds | (reads 0B0C derived A) |
| e000:941a | scene_1e_duel_setup | sram_1bbc, sram_1bbe, sram_1bc0, sram_1bc2 |
| e000:944b | duel_driver | money +700 cap 3000 (script 0BC); bought-bit clears (script 029 etc) |
| e000:9c79 | evt_interpreter | sram_1b18, sram_1b90, sram_1ba1, sram_1ba2, sram_1bbe, sram_1f28 |
| e000:c8c0 | scene_20_enter | sram_1be0 |
| e000:c8df | scene_21_preduel | sram_1964, sram_1966, sram_1bba, sram_1bbc |
| e000:cd34 | scene_22_enter | sram_1bfe |
| d000:8114 | save_record_write | SRAM 7000+slot*0x70 record (02, len, payload, 03, crc lo-first) |
| d000:81fb | save_record_load | copies verified payload to RAM block; 0 ok else 1/2/3 |
| d000:825e | save_record_check | returns 0 ok,  1 bad tag,  2 bad end,  3 bad CRC |
| d000:0530 | crc16_kermit | returns byteswapped KERMIT in AX |
| d000:df8d | calendar_next_day | 0B3B month,  0B3C day,  0B3D=(+1)%7,  0B3F week (+Sun +special) |
| d000:293a | scene_dispatcher | dispatch on scene id 0x090E; sc0x36: cards 0B31/32,  album,  0B58=2,  save options |
| d000:055c | crc16_kermit_step | BX = next swapped CRC |
| d000:21bf | mem_fill_byte | fills [dst, dst+len) with byte |
| d000:4265 | input_handler_layout | (reads button layout) |
| d000:8340 | calendar_advance_variant | 0B3B/0B3C/0B3D with 1-based weekday,  no Dec wrap |
