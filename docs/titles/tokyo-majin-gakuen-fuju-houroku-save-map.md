---
id: tokyo-majin-gakuen-fuju-houroku-save-map
title: "Tokyo Majin Gakuen: Fuju Houroku — Save map"
sidebar_label: "Save map"
slug: /titles/tokyo-majin-gakuen-fuju-houroku-save-map
---

# Tokyo Majin Gakuen: Fuju Houroku: save map

Part of [Tokyo Majin Gakuen: Fuju Houroku](/titles/tokyo-majin-gakuen-fuju-houroku#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/tokyo-majin-gakuen-fuju-houroku/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/tokyo-majin-gakuen-fuju-houroku/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/tokyo-majin-gakuen-fuju-houroku/tokyo-majin-gakuen-fuju-houroku.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


**Backup save records:** The save writer stores the same data in two cartridge SRAM records: 3,708 bytes at offset 0x1028 and another 3,708 bytes at 0x1ea4. Each contains 3,706 payload bytes followed by a two-byte checksum, at 0x1ea2 and 0x2d1e respectively. Treating a record as 1,854 little-endian two-byte values, the sum must be zero after keeping only the low 16 bits; the last value cancels the sum of the preceding 1,853 values.
These details come from inspecting the save routines and checking record sums. A zero checksum alone does not establish that the game will accept the save; header and save-present conditions also matter. This review does not identify the individual character, name or progress fields.

**Loading the backup records:** When the save-present and header checks select this loading path, the loader copies the first record into the working area and checks its checksum. If that check fails, it copies and checks the second record. If both checks fail, it clears bit 0 of the save-present flag at cartridge SRAM offset 0x1000. Clearing that flag does not undo the copies already made.
The code path was tested during startup as described below. Loading from the title menu remains untested; these results do not establish how a damaged save is presented in that menu.

**Backup record recovery at startup:** Startup was tested with an unchanged saved-memory image and three prepared versions, each for 600 frames without button input. The unchanged image accepted the first record. Damaging only the first record's checksum made the loader retry and accept the second record. Damaging both checksums cleared bit 0 of the save-present flag at cartridge SRAM offset 0x1000 in the live working area. Restoring the checksums reproduced the unchanged image byte for byte and returned to accepting the first record.
These are startup recovery tests, not tests of Load from the title menu. The damaged versions changed only the low checksum byte at SRAM offset 0x1ea2, or that byte and 0x2d1e, from 0xf4 to 0xf5. They do not establish field meanings or how a damaged save appears in the menu.

## Save layout (47 fields, 30 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| sram | 0x0000 | 293 | unused 0000 | Always zero | u8 | confirmed |
| sram | 0x0125 | 1 | title state | Title/menu state byte (0x01 after first title input) | u8 | guessed |
| sram | 0x0126 | 18 | unused 0126 | Always zero | u8 | confirmed |
| sram | 0x0138 | 8 | rng | RNG seeds (4 x u16, x = byteswap(x*0x80D+7)), change every frame | u16le | confirmed |
| sram | 0x0140 | 117 | char stats | Character stats and derived values (small ints/pairs) | u8 | likely |
| sram | 0x01B5 | 63 | card records | 21 triple-byte card/skill records (group, id, flags) | 3xu8 | likely |
| sram | 0x01F4 | 2892 | unused ff | 0xFF fill (unused character space) | u8 | confirmed |
| sram | 0x0DAC | 20 | flags dac | Flag bytes (two nonzero, set during story setup) | u8 | likely |
| sram | 0x0DC0 | 32 | flags dc0 | Flag bytes, all zero except last byte | u8 | likely |
| sram | 0x0DDF | 1 | progress flag | Story progress flag (0x01 once the battle tutorial starts) | u8 | confirmed |
| sram | 0x0DE0 | 160 | param table | Parameter table derived at character creation | u8 | likely |
| sram | 0x0E80 | 8 | slot label | Slot-table label, Shift-JIS ("Shinjin" + space by default) | shift-jis | likely |
| sram | 0x0E88 | 120 | slot order | 60-entry u16 identity order table 0..59 | u16le | confirmed |
| sram | 0x0F00 | 8 | slot1 label | Empty table label (zeros) | u8 | confirmed |
| sram | 0x0F08 | 120 | slot1 data | 60-entry u16 empty table (all 0xFFFF) | u16le | confirmed |
| sram | 0x0F80 | 8 | slot2 label | Empty table label (zeros) | u8 | confirmed |
| sram | 0x0F88 | 120 | slot2 data | 60-entry u16 empty table (all 0xFFFF) | u16le | confirmed |
| sram | 0x1000 | 2 | flag | Save-present flag: bit0 = save exists; bit1 cleared on save | u16le | confirmed |
| sram | 0x1002 | 2 | progress | Story progress (0 at save menu, 2 in battle tutorial) | u16le | confirmed |
| sram | 0x1004 | 8 | reserved | Always zero | u8 | confirmed |
| sram | 0x100C | 1 | unk 0c | Always 0x00 | u8 | unknown |
| sram | 0x100D | 1 | unk 0d | Always 0x00 | u8 | unknown |
| sram | 0x100E | 1 | chapter | Story chapter (=1); set by boot when starting fresh | u8 | likely |
| sram | 0x100F | 1 | unk 0f | Always 0x00 | u8 | unknown |
| sram | 0x1010 | 12 | name | Protagonist name, Shift-JIS (family + space + given + space) | shift-jis | confirmed |
| sram | 0x101C | 2 | name pad | Zero padding after name | u8 | confirmed |
| sram | 0x101E | 1 | birth month | Birthday month (default 1) | u8 | likely |
| sram | 0x101F | 1 | birth day | Birthday day (default 1) | u8 | likely |
| sram | 0x1020 | 4 | creation | Creation choices area (hometown/blood type candidates; all zero) | u8 | unknown |
| sram | 0x1024 | 2 | table slots | Number 60: capacity of the 60-entry slot tables | u16le | likely |
| sram | 0x1026 | 2 | sys2 checksum | Second-system checksum slot (0x0000: never written here) | u16le | confirmed |
| sram | 0x1028 | 3668 | record a body | Record A body: copies of the live workspace blocks above | u8 | confirmed |
| sram | 0x1E7C | 38 | record a head | Record A header copy (same as global header) | mixed | confirmed |
| sram | 0x1EA2 | 2 | record a checksum | Record A checksum: NEG16 of the other 1853 words | u16le | confirmed |
| sram | 0x1EA4 | 3668 | record b body | Record B body (identical to record A body) | u8 | confirmed |
| sram | 0x2CF8 | 38 | record b head | Record B header copy | u8 | confirmed |
| sram | 0x2D1E | 2 | record b checksum | Record B checksum (same algorithm) | u16le | confirmed |
| sram | 0x2D9A | 44 | sys2 extra | Second-system data (all zero in this save) | u8 | confirmed |
| sram | 0x3600 | 44 | nameentry | Name-entry working buffer (live only, not checksummed) | u8 | likely |
| sram | 0x4000 | 752 | sys2 area1 | Second-system data (all zero in this save) | u8 | confirmed |
| sram | 0x42F0 | 752 | sys2 area2 | Second-system data (all zero in this save) | u8 | confirmed |
| sram | 0x45E0 | 360 | sys2 area3 | Second-system data (all zero in this save) | u8 | confirmed |
| sram | 0x5FC0 | 5724 | sys2 backup | Second-system backup copy (all zero: never backed up here) | u8 | confirmed |
| sram | 0x7FC0 | 4 | boot tag | 0x00000015, rewritten on every boot | u32le | confirmed |
| sram | 0x7FC4 | 28 | title tag | "TokyoMajinGakuen Hujuhouroku" cart tag; mismatch formats SRAM | ascii | confirmed |
| sram | 0x7FFE | 2 | entry misc | 0x004E; touched during name entry | u16le | guessed |
| ieep | 0x0000 | 128 | unused | Console EEPROM is never read or written by this title | u8 | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (13)

| Address | Name | Updates |
|---|---|---|
| 4000:34C5 | save_records | Write records A/B + checksums; set flag bit0 |
| 4000:354C | load_records | Restore workspace + header from record A,  else B; clear bit0 if both bad |
| 4000:3612 | backup_sys2 | Copy 2nd-system primary to backup; set checksums at 0x1026/0x6EA6 |
| 4000:3659 | validate_sys2 | Validate 2nd-system primary; else restore backup over it; else clear bits 0-1 |
| 4000:05E2 | boot_check | Format SRAM if title tag bad; run validate/load; set boot tag; fresh-header fixups |
| 4000:231B | init_defaults | Zero flag/reserved; birthday 1/1; name default; table_slots=60; FF fills; 180-B template; zero sys2 extra |
| 4000:22E6 | rebuild_param | Rebuild 0xDE0 param block from stride-2 source; zero flag blocks |
| 4000:2419 | set_scene | Set scene id at RAM 0x584 + clear scene state |
| 4000:2434 | clear_scene_state | Clear RAM 0x580 scene-state words |
| 4000:253A | rng_next | Advance RNG seed at 0x138 |
| 4000:2556 | rng_range | Advance seed at 0x13A/0x13C(/0x13E?) and return value mod BX |
| 8000:B04F | save_menu_commit | Handle save-confirm ("yes") and call save_records |
| 8000:AFE6 | setup_save_dialog | Open the save/confirm dialog |
