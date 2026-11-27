---
id: kiss-yori-seaside-serenade-save-map
title: "Kiss yori...: Seaside Serenade — Save map"
sidebar_label: "Save map"
slug: /titles/kiss-yori-seaside-serenade-save-map
---

# Kiss yori...: Seaside Serenade: save map

Part of [Kiss yori...: Seaside Serenade](/titles/kiss-yori-seaside-serenade#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kiss-yori-seaside-serenade/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kiss-yori-seaside-serenade/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/kiss-yori-seaside-serenade/kiss-yori-seaside-serenade.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: profile: blood type (field 17), 1 to 2, only with a later build (not released yet). Give it as `--value` `2`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (47 fields, 24 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 4096 | not save data | Work area the game uses while running (screen and text buffers); rewritten constantly during play and never loaded as a save | - | likely |
| cartridge SRAM | 1000 | 16 | signature | Fixed text 'Kiss yori WS EDT' marking the memory as formatted; a mismatch at power-on reformats the save area and the game reports the save area was broken | ascii | confirmed |
| cartridge SRAM | 1010 | 2 | slot-used bits | One bit per save: bits 0-3 = files 1-4, bit 4 = AUTO file, bit 5 = player profile; a save is only offered when its bit is set | bitflags u16le | confirmed |
| cartridge SRAM | 1012 | 2 | file 1 checksum | Sum of the 384 little-endian 16-bit words of the file 1 block, kept to 16 bits | u16le | confirmed |
| cartridge SRAM | 1014 | 2 | file 2 checksum | Sum of the 384 little-endian 16-bit words of the file 2 block, kept to 16 bits | u16le | confirmed |
| cartridge SRAM | 1016 | 2 | file 3 checksum | Sum of the 384 little-endian 16-bit words of the file 3 block, kept to 16 bits | u16le | confirmed |
| cartridge SRAM | 1018 | 2 | file 4 checksum | Sum of the 384 little-endian 16-bit words of the file 4 block, kept to 16 bits | u16le | confirmed |
| cartridge SRAM | 101A | 2 | AUTO file checksum | Sum of the 384 little-endian 16-bit words of the AUTO file block, kept to 16 bits | u16le | confirmed |
| cartridge SRAM | 101C | 1 | profile checksum | Byte sum (8-bit) of the 32 bytes 1F20-1F3F | u8 | confirmed |
| cartridge SRAM | 101D | 1 | shared settings checksum | Byte sum (8-bit) of the 36 bytes 1F40-1F63; checked whenever any file is loaded | u8 | confirmed |
| cartridge SRAM | 101E | 2 | last file saved | Number (1-4) of the last file saved by hand; automatic saves do not change it | u16le | confirmed |
| cartridge SRAM | 1020 | 768 | file 1 | Saved game in file 1 (field layout below, offsets relative to the file start); files 2-4 follow at 1320, 1620, 1920 | block | confirmed |
| cartridge SRAM | 1320 | 768 | file 2 | Same layout as file 1 | block | confirmed |
| cartridge SRAM | 1620 | 768 | file 3 | Same layout as file 1 | block | confirmed |
| cartridge SRAM | 1920 | 768 | file 4 | Same layout as file 1; still empty in every image | block | confirmed |
| cartridge SRAM | 1C20 | 768 | AUTO file | Saved automatically by the game (seen at the start of each day and at event checkpoints); a save into file 1-4 copies this block unchanged | block | confirmed |
| cartridge SRAM | +000 | 17 | file: block A | 17 bytes of game state; all zero except +010 (=4, also kept in shared settings at 1F40) | bytes | guessed |
| cartridge SRAM | +011 | 16 | file: block B | 16 bytes; mostly 0 or 5. Byte +01A rose 0->5 overnight (7/22 -> 7/23) | bytes | guessed |
| cartridge SRAM | +021 | 1 | file: unknown byte | Single byte of game state | u8 | guessed |
| cartridge SRAM | +022 | 1 | file: unknown byte | Single byte of game state | u8 | guessed |
| cartridge SRAM | +023 | 12 | file: story variables part 1 | Start of the 424-byte story-variable area; bytes +02A/+02B advanced during a park event | bytes | guessed |
| cartridge SRAM | +02F | 6 | file: copy of player profile | Copy of the birthday / blood type / hobby bytes from the profile block at 1F20-1F25 | bytes | confirmed |
| cartridge SRAM | +035 | 1 | file: time of day | Part of the day shown on the file list next to the date; 0 = morning, 1 = the next part after moving to another place | u8 | likely |
| cartridge SRAM | +036 | 1 | file: day number | Day of the summer, 1 = 7/22; the date shown is July (21 + day), rolling into August and September, with weekday (day+3) mod 7 | u8 | confirmed |
| cartridge SRAM | +037 | 1 | file: place | Where the player is; picks the place picture and name (0 = own room, 1 = beach park) | u8 | confirmed |
| cartridge SRAM | +038 | 404 | file: story variables part 2 | Rest of the story-variable area, including a ~160-byte run of 0xFF at +054 (unset flags) and event flags at +04C/+04D/+056 (changed on visiting the park) | bytes | guessed |
| cartridge SRAM | +1CC | 10 | file: player name | Family name (5 characters) then given name (5 characters); each character is its number in the kana table (あ=0 ... わ=45, ぽ=84), 0xFF = empty | kana index | confirmed |
| cartridge SRAM | +1D6 | 8 | file: familiarity meters | Four 16-bit per-heroine familiarity values; at/above 150 a heroine addresses the player by given name instead of family name (all four below 150 in every save: 90, 40, 52, 40) | u16le x4 | likely |
| cartridge SRAM | +1DE | 10 | file: volatile words | Five 16-bit values; the middle two jump unpredictably between saves (script snapshot, not familiarity), the rest are zero | u16le x5 | guessed |
| cartridge SRAM | +1E8 | 6 | file: unknown words | Three 16-bit values, zero in every save | u16le x3 | guessed |
| cartridge SRAM | +1EE | 18 | file: unused | Never written by the save code; zero | - | confirmed |
| cartridge SRAM | +200 | 7 | file: unknown bytes | Game state copied from memory 0134-013A | bytes | guessed |
| cartridge SRAM | +207 | 10 | file: unknown words | Game state copied from memory 014A-0153 | bytes | guessed |
| cartridge SRAM | +211 | 1 | file: unknown byte | Memory 0155 | u8 | guessed |
| cartridge SRAM | +212 | 7 | file: unknown bytes | Memory 0157-015D; bit 0 of the last byte decides, when the AUTO file loads, where the screen position is restored from | bytes | guessed |
| cartridge SRAM | +219 | 48 | file: script-thread state | First 48 bytes of script-thread slot 0 (memory 0300-032F): flag 0x40, handler address, position words. On loading, bytes +219 and +21B..+220 are skipped | bytes | likely |
| cartridge SRAM | +249 | 183 | file: unused | Never written by the save code; zero (still counted in the checksum) | - | confirmed |
| cartridge SRAM | 1F20 | 2 | profile: birthday | Birth month and day (1/1 in the natural saves); on first setup the game takes them from the console owner birthday when valid, else 1/1 | u8 x2 | likely |
| cartridge SRAM | 1F22 | 1 | profile: blood type | 1 = A (shown as A-type) | u8 | likely |
| cartridge SRAM | 1F23 | 1 | profile: hobby | 0x0A in the natural saves, with reading chosen | u8 | likely |
| cartridge SRAM | 1F24 | 2 | profile: unknown | 0, 1 in the natural saves; set when the profile is confirmed | u8 x2 | guessed |
| cartridge SRAM | 1F26 | 10 | profile: player name | Same name as in the files (family 5 + given 5 kana numbers); default written at setup | kana index | confirmed |
| cartridge SRAM | 1F30 | 16 | profile: unused | Zero; counted in the profile checksum | - | confirmed |
| cartridge SRAM | 1F40 | 7 | shared settings: block | Memory 042F-0435, saved with every file save; first byte 4 after the first AUTO save. On loading, bit 0 of the first byte and the top 2 bits of the last byte are kept from memory | bytes | guessed |
| cartridge SRAM | 1F47 | 7 | shared settings: options | Memory 06D7, 06D8-06D9, 06DA, 06E6, 0156, 0154; defaults 0,1,2,3,0,1,1 written at setup, unchanged by play so far | bytes | guessed |
| cartridge SRAM | 1F4E | 22 | shared settings: unused | Zero; counted in the checksum at 101D | - | confirmed |
| cartridge SRAM | 1F64 | 156 | unused | Never written; zero | - | likely |

## Saved fields (9)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x11000-1100F | 16 | sram_signature | code f000:0466/f000:030B; boot reads f000:0480 | f000:0334 |
| SRAM window 0x11010-11011 | 2 | sram_used_bits | code; diff profile/AUTO/file1/file2/file3 saves | f000:0593,f000:05BF,f000:0698,f000:051E,f000:0549 |
| SRAM window 0x11012-1101B | 10 | sram_file_sums | code; recomputed on all 274 images | f000:066E |
| SRAM window 0x1101C | 1 | sram_profile_sum | code; recomputed on all 274 images | f000:06E0,f000:0551 |
| SRAM window 0x1101D | 1 | sram_shared_sum | code; recomputed on all 274 images | f000:0680,f000:06F2 |
| SRAM window 0x1101E-1101F | 2 | sram_last_file | code; file1/2/3 save diffs | f000:0587 |
| SRAM window 0x11020-11F1F | 3840 | sram_files | code f000:0571 | f000:05AB,f000:05CB-0646 |
| SRAM window 0x11F20-11F3F | 32 | sram_profile | code f000:0685,f000:030B | f000:06A4,f000:06AC |
| SRAM window 0x11F40-11F63 | 36 | sram_shared | code f000:05F8,f000:06AE | f000:0601-0614,f000:06B7-06CA |

## Game code that changes saved values (22)

| Address | Name | Updates |
|---|---|---|
| f000:0466 | check_save | check slot AX (0-3,  4 AUTO,  5 profile) -> 0 ok,  1 empty,  2 bad sum,  3 no signature,  4 bad profile/shared sum; DX=last file |
| f000:0571 | save_file | AX=0-3 copy AUTO block to file; AX=4 fill AUTO from RAM; recompute word sum + shared sum |
| f000:0685 | save_profile | profile 1F20 + shared 1F40,  both byte sums,  used bit 5 |
| f000:030B | format_save_area | signature,  header zeroed,  1020-1FFF zeroed,  profile/shared defaults (birthday from console owner data via f000:FA27) |
| f000:0504 | erase_slot | AX=0-3/AUTO: clear bit,  sum,  block; AX=5: clear profile + reinstall defaults |
| f000:06F7 | load_file | RAM (inverse of save_file; skips 0300, 0302-0307; AUTO restores 0186/0188) |
| f000:07FC | load_profile | RAM 053A,  06DB,  shared sources |
| f000:606D | op_boot_check | script op: check profile,  format when signature bad |
| f000:607D | op_file_info | script op: slot status into script buffer,  copy file +035..+037 and +1CC name for the file list |
| f000:60F9 | op_save | script op: save (arg 0-4 -> 0571,  5 -> 0685) |
| f000:6112 | op_load | script op: load (5 -> 07FC,  0x0A -> keep position,  else 06F7) |
| f000:59C9 | draw_date | draw date + weekday from RAM 0541 day |
| f000:57B8 | draw_place_picture | draw place picture from RAM 0542 (table ROM 0x7698,  stride 0xC0) |
| f000:4164 | kana_tile | map kana name index (AL) to font tile via ROM table f000:4177 |
| f000:38D7-region | draw_protagonist_name | draw player name in dialogue; per-context familiarity word (08EA/08EC/08EE/08F0) >= 150 selects given over family name |
| f000:4413 | script_operand_read | read script operand: immediate or variable at RAM 0x400+index (12-bit,  indirect + bit-test modes) |
| f000:433B | script_var_write | write DX into the script variable named by the next operand |
| f000:46C2 | thread_run | script-thread interpreter over 0x40-byte slots at RAM 0300+,  opcodes via table 0x6908 |
| f000:553C | slot_init | script op: init thread slot (flag 0x40,  handler 46C2,  args) |
| f000:556F | slot_clear | script op: zero a thread slot |
| f000:558F | slot_poke | script op: write byte/word into a thread slot |
| f000:5D43 | slot_read | script op: read byte/word from a thread slot into a script variable |
