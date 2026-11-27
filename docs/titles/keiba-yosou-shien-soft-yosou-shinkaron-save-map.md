---
id: keiba-yosou-shien-soft-yosou-shinkaron-save-map
title: "Keiba Yosou Shien Soft: Yosou Shinkaron — Save map"
sidebar_label: "Save map"
slug: /titles/keiba-yosou-shien-soft-yosou-shinkaron-save-map
---

# Keiba Yosou Shien Soft: Yosou Shinkaron: save map

Part of [Keiba Yosou Shien Soft: Yosou Shinkaron](/titles/keiba-yosou-shien-soft-yosou-shinkaron#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/keiba-yosou-shien-soft-yosou-shinkaron/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/keiba-yosou-shien-soft-yosou-shinkaron/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/keiba-yosou-shien-soft-yosou-shinkaron/keiba-yosou-shien-soft-yosou-shinkaron.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: active_logic_slot (field 1), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (36 fields, 21 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| sram | 0x0000 | 4 | magic | Save signature 'YS91'; if it does not match the copy in the cartridge ROM the whole save is wiped and rebuilt from the built-in samples | ascii | confirmed |
| sram | 0x0004 | 1 | active logic slot | Which of the three prediction-logic slots is in use (0-2) | u8 | confirmed |
| sram | 0x0005 | 11 | unused | Always zero | - | unknown |
| sram | 0x0010+0x10*s | 12 | logic name[s] | Name of prediction-logic slot s (factory 'SAMPLE-1/2/3') | ascii, zero padded | confirmed |
| sram | 0x001C+0x10*s | 2 | logic used[s] | Number of non-empty instruction words in logic slot s (shown on the logic menu) | u16le | confirmed |
| sram | 0x001E+0x10*s | 2 | logic reserved[s] | Zero; copied along with the header but never read or written on its own | - | unknown |
| sram | 0x0040+0xDC8*s | 0xDC8 | logic rules[s] | Prediction-logic slot s: 21 rule lines of 84 words; factory copy of the built-in sample logic in slot 0, 14 of 21 lines used | u16le words; word layout (high bytes 00/10/20/40 only, low byte 0x14 is an END marker) not fully decoded | confirmed |
| sram | 0x2998+0x369*n+0x00 | 2 (bits 0-3) | race number | Race number of race card n (n=0..13), e.g. 11 for '11R' | u16le bitfield | confirmed |
| sram | 0x2998+0x369*n+0x00 | (bits 4-8) | race day | Day of month; whole word zero (top 12 bits) = empty slot | u16le bitfield | confirmed |
| sram | 0x2998+0x369*n+0x00 | (bits 9-15) | race month | Months counted from January of Heisei 10: year = value/12 + 10 (Heisei), month = value%12 + 1 | u16le bitfield | confirmed |
| sram | 0x2998+0x369*n+0x02 | 2 (bit 0) | race spare0 | Zero in all samples | - | unknown |
| sram | 0x2998+0x369*n+0x02 | (bits 1-5) | race distance | Race distance: (value + 9) x 100 metres | u16le bitfield | confirmed |
| sram | 0x2998+0x369*n+0x02 | (bits 6-7) | race surface | Track surface symbol index (1 = turf in all samples) | u16le bitfield | likely |
| sram | 0x2998+0x369*n+0x03 | (bits 8-11) | race venue | Racecourse: 1 Tokyo, 2 Nakayama, 3 Kyoto, 4 Hanshin, 7 Chukyo (2-character name table at ROM 9000:56D0); 5/6/8 probably Fukushima, Niigata, Kokura | u16le bitfield | confirmed |
| sram | 0x2998+0x369*n+0x03 | (bits 12-15) | race spare1 | 1 in all samples | - | unknown |
| sram | 0x2998+0x369*n+0x04 | 1 (bits 0-4) | race runners | Number of horses in the race (filled runner entries) | u8 bitfield | confirmed |
| sram | 0x2998+0x369*n+0x04 | (bits 5-7) | race spare2 | 1 in all samples | - | unknown |
| sram | 0x2998+0x369*n+0x05 | 2 (bits 11-15) | race first | Winning horse number (1-18) of the stored race result | u16le bitfield | confirmed |
| sram | 0x2998+0x369*n+0x05 | (bits 6-10) | race second | Second-place horse number (1-18) of the stored race result | u16le bitfield | confirmed |
| sram | 0x2998+0x369*n+0x05 | (bits 4-5) | race spare3 | 0 in all samples | - | unknown |
| sram | 0x2998+0x369*n+0x05 | (bits 0-3) | payout high | High nibble of the dividend (0 in all samples) | u16le bitfield | likely |
| sram | 0x2998+0x369*n+0x07 | 2 | payout | Winning dividend in yen | u16le | likely |
| sram | 0x2998+0x369*n+0x09+0x30*k | 9 | horse name | Name of runner k (k=0..17) | game character codes (0x60=ア katakana base, 0x8E small kana, voiced via dakuten/handakuten composites, ASCII 0x20-0x5F), zero padded | confirmed |
| sram | 0x2998+0x369*n+0x09+0x30*k+9 | 1 (bits 6-7) | horse sex | Sex: 1 colt, 2 filly, 3 gelding | u8 bitfield | confirmed |
| sram | 0x2998+0x369*n+0x09+0x30*k+9 | (bits 3-5) | horse age | Age in years: value + 2 | u8 bitfield | confirmed |
| sram | 0x2998+0x369*n+0x09+0x30*k+9 | (bits 0-2) | horse mark | Prediction mark from the last forecast run (0 = none); the scorer pays out when the two placed runners' marks sum under 5 | u8 bitfield | likely |
| sram | 0x2998+0x369*n+0x09+0x30*k+10 | 1 (bits 0-5) | horse weight | Carried weight: (value + 95) / 2 kg, half-kilo steps | u8 bitfield | confirmed |
| sram | 0x2998+0x369*n+0x09+0x30*k+10 | (bits 6-7) | horse flag | Unknown flag (0 except bit 7 set in two runners) | - | unknown |
| sram | 0x2998+0x369*n+0x09+0x30*k+11 | 1 | horse body | Body weight: value + 349 kg | u8 + 349 | likely |
| sram | 0x2998+0x369*n+0x09+0x30*k+12+12*j | 12 (word0 bits 0-3) | past grade | Class of past run j (j=0..2): 1 GI, 2 GII, 3 GIII, 4 OPEN, 5 1600万下, 6 900万下S, 7 900万下, 8 500万下S, 9 500万下, 10 新馬, 11 未勝利; 0 = no run (block all zero) | u16le bitfield | confirmed |
| sram | 0x2998+0x369*n+0x09+0x30*k+12+12*j | (word2 bits 6-10) | past finish | Finishing position (1-18) of past run j | u16le bitfield | likely |
| sram | 0x2998+0x369*n+0x09+0x30*k+12+12*j | (rest of 12) | past rest | Remaining 9.5 bytes of the past-run block (date, course and distance of that run not located) | - | unknown |
| sram | 0x5956 | 0x6A8 | unused | After the 14th race slot; always zero | - | likely |
| sram | 0x5FFE | 2 | checksum | Sum of all bytes 0x0000-0x5FFD as 16-bit, little-endian; a mismatch wipes the save and restores the samples | u16le | confirmed |
| sram | 0x6000 | 0x2000 | work area | Not save data: scratch memory the game uses while running (prediction stack etc.); not read at power-on | - | confirmed |
| ieep | 0x00 | 128 | not used | Console internal EEPROM is not touched by this game | - | confirmed |

## Saved fields (35)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x1a00-1a01 | 2 | var_1a00 | MOV BL,byte ptr [0x1a00] before JZ 0x8000:8d6c at 8000:8d60 (target e0075 8000:8d62); MOV BL,byte ptr [0x1a00] before JZ 0x8000:b339 at 8000:b32d (target e0110 8000:b32f) | 42 |
| 0x1a02 | 1 | var_1a02 | CMP [1a02],3 then JZ at 88b92 (fn 8000:8b77); the target side was not seen running (18 B); CMP [1a02],0 then JZ at 8b7b0 (fn 8000:b761); the fallthrough side was not seen running (17 B); CMP [1a02],1 then JZ at 8b108 (fn 8000:b0e1); the fallthrough side was not seen running (3 B) | 19 |
| 0x1a03 | 1 | rec_1a03 | - | 19 |
| 0x1a04 | 1 | rec_1a04 | - | 23 |
| 0x1a05 | 1 | var_1a05 | CMP byte ptr [0x1a05],0x8 before JZ 0x8000:8d44 at 8000:8d25 (target e0073 8000:8d27) | 17 |
| 0x1a06-1a0b | 6 | rec_gap1a06 | - | 18 |
| 0x1a0c | 1 | rec_1a0c | - | 15 |
| 0x1a0d | 1 | var_1a0d | CMP [1a0d],7 then JNZ at 8b48e (fn 8000:b441); the fallthrough side was not seen running (7 B) | 11 |
| 0x1a0e | 1 | var_1a0e | MOV BL,byte ptr [0x1a0e] before JZ 0x8000:b4d9 at 8000:b4cd (target e0115 8000:b4cf) | 11 |
| 0x1a0f-1b4f | 321 | rec_gap1a0f | - | 22 |
| 0x1b50 | 1 | var_1b50 | CMP byte ptr [0x1b50],0xb before JNC 0x8000:7d84 at 8000:7d71 (target F6 8000:7d84); CMP [1b50],b then JC at 877fe (fn 8000:77bd); the fallthrough side was not seen running (99 B); CMP [1b50],b then JC at 882a3 (fn 8000:829d); the fallthrough side was not seen running (81 B); CMP [1b50],b then JNC at 87d6c (fn 8000:7d26); the target side was not seen running (77 B) | 9 |
| 0x1b51 | 1 | rec_1b51 | - | 10 |
| 0x1b52 | 1 | rec_1b52 | - | 10 |
| 0x1b53 | 1 | rec_1b53 | - | 5 |
| 0x1b54 | 1 | rec_1b54 | - | 5 |
| 0x1b55 | 1 | rec_1b55 | - | 7 |
| 0x1b56 | 1 | rec_1b56 | - | 7 |
| 0x1b57 | 1 | rec_1b57 | - | 7 |
| 0x1b58 | 1 | rec_1b58 | - | 7 |
| 0x1b59 | 1 | rec_1b59 | - | 8 |
| 0x1b5a | 1 | rec_1b5a | - | 6 |
| 0x1b5b | 1 | rec_1b5b | - | 6 |
| 0x1b5c | 1 | rec_1b5c | - | 7 |
| 0x1b5d | 1 | rec_1b5d | - | 9 |
| 0x1b5e | 1 | rec_1b5e | - | 8 |
| 0x1b5f | 1 | rec_1b5f | - | 6 |
| 0x1b60 | 1 | rec_1b60 | - | 6 |
| 0x1b61 | 1 | rec_1b61 | - | 7 |
| 0x1b62 | 1 | rec_1b62 | - | 8 |
| 0x1b63 | 1 | rec_1b63 | - | 7 |
| 0x1b64 | 1 | rec_1b64 | - | 7 |
| 0x1b65 | 1 | rec_1b65 | - | 7 |
| 0x1b66 | 1 | rec_1b66 | - | 6 |
| 0x1b67 | 1 | rec_1b67 | - | 7 |
| 0x1b68-1d68 | 513 | rec_gap1b68 | - | 11 |

## Game code that changes saved values (119)

| Address | Name | Updates |
|---|---|---|
| 8000:016a | add_to_v0118 *(guessed)* | - |
| 8000:0184 | set_var_1a00_work_const *(guessed)* | -, var_1a00_work |
| 8000:4cd0 | add_to_var_1a00_etc *(guessed)* | rec_1a03, var_1a00 |
| 8000:4d39 | set_var_1a00_const *(guessed)* | var_1a00 |
| 8000:4d5f | add_sub_var_1a02_etc *(guessed)* | var_1a00_work, var_1a02 |
| 8000:4f51 | sub_from_rec_1a04 *(guessed)* | rec_1a04 |
| 8000:4f99 | writes_6_vars_var_1a05_etc *(guessed)* | rec_1a0c, rec_gap1a06, rec_gap1a0f, var_1a05, var_1a0d, var_1a0e |
| 8000:4ff9 | writes_6_vars_var_1a05_etc *(guessed)* | rec_1a0c, rec_gap1a06, rec_gap1a0f, var_1a05, var_1a0d, var_1a0e |
| 8000:5026 | writes_10_vars_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, rec_1a0c, rec_gap1a06, rec_gap1a0f, var_1a00, var_1a02, var_1a05, var_1a0d, var_1a0e |
| 8000:57e6 | set_var_1a00_work_const *(guessed)* | var_1a00_work |
| 8000:595f | modify_rec_gap1a0f *(guessed)* | rec_gap1a0f |
| 8000:59a9 | set_var_1a00_work_const *(guessed)* | var_1a00_work |
| 8000:6eaf | set_bits_rec_gap1a0f_etc *(guessed)* | rec_1b62, rec_gap1a0f, rec_gap1b68 |
| 8000:6f42 | write_v1da8 *(guessed)* | - |
| 8000:6f99 | load_record_369 | rec_1a03, rec_1a04, rec_1a0c, rec_1b51, rec_1b52, rec_1b53, rec_1b54, rec_1b55, rec_1b56, rec_1b57, rec_1b58, rec_1b59, rec_1b5a, rec_1b5b, rec_1b5c, rec_1b5d, rec_1b5e, rec_1b5f, rec_1b60, rec_1b61, rec_1b62, rec_1b63, re |
| 8000:706e | write_rec_gap1a06 *(guessed)* | rec_gap1a06 |
| 8000:730b | save_record_369b | var_1a00_work |
| 8000:73dc | writes_36_vars_var_1a00_etc *(guessed)* | -, rec_1a03, rec_1a04, rec_1a0c, rec_1b51, rec_1b52, rec_1b53, rec_1b54, rec_1b55, rec_1b56, rec_1b57, rec_1b58, rec_1b59, rec_1b5a, rec_1b5b, rec_1b5c, rec_1b5d, rec_1b5e, rec_1b5f, rec_1b60, rec_1b61, rec_1b62, rec_1b63,  |
| 8000:74d0 | clear_bits_rec_1b59_etc *(guessed)* | rec_1b59, rec_1b5d |
| 8000:7576 | writes_10_vars_var_1b50_etc *(guessed)* | rec_1b51, rec_1b52, rec_1b59, rec_1b5d, rec_1b5e, rec_1b5f, rec_1b60, rec_1b61, var_1a00_work, var_1b50 |
| 8000:772c | add_sub_rec_1b59_etc *(guessed)* | rec_1b59, rec_1b5a, rec_1b5b |
| 8000:77bd | set_var_1a00_etc_const *(guessed)* | rec_1a0c, rec_1b5c, rec_gap1a0f, var_1a00, var_1a02 |
| 8000:78d5 | set_var_1a00_const *(guessed)* | var_1a00 |
| 8000:7912 | modify_var_1a00_etc *(guessed)* | rec_1a03, rec_gap1a0f, var_1a00, var_1a0d |
| 8000:799e | sub_from_rec_1b63 *(guessed)* | rec_1b63 |
| 8000:7b5f | add_sub_rec_1b5e_etc *(guessed)* | rec_1b5e, rec_1b61 |
| 8000:7bed | update_var_1a00_etc *(guessed)* | rec_1a0c, rec_1b64, rec_1b65, rec_gap1a0f, var_1a00 |
| 8000:7c49 | update_rec_gap1a0f_etc *(guessed)* | rec_1b64, rec_1b65, rec_1b66, rec_gap1a0f |
| 8000:7cc7 | write_var_1a00 *(guessed)* | var_1a00 |
| 8000:7d26 | write_rec_1b62 *(guessed)* | rec_1b62 |
| 8000:7f49 | update_rec_1b55_etc *(guessed)* | rec_1b55, rec_1b56, rec_1b57, rec_1b58 |
| 8000:81fa | add_sub_rec_1b5c_etc *(guessed)* | rec_1b5c, rec_1b5d |
| 8000:843c | copy_into_rec_gap1a0f *(guessed)* | rec_gap1a0f |
| 8000:8467 | update_var_1a00_etc *(guessed)* | rec_gap1a0f, var_1a00 |
| 8000:849b | add_to_rec_1b67_etc *(guessed)* | rec_1b67, rec_gap1b68 |
| 8000:84d6 | sub_from_var_1b50_etc *(guessed)* | rec_1b51, rec_1b52, rec_1b67, var_1b50 |
| 8000:850b | load_record_a8 | rec_1a04, rec_1a0c, rec_1b63, rec_gap1a06, rec_gap1a0f, var_1a00, var_1a02, var_1a0e |
| 8000:85d3 | writes_35_vars_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, rec_1a0c, rec_1b51, rec_1b52, rec_1b53, rec_1b54, rec_1b55, rec_1b56, rec_1b57, rec_1b58, rec_1b59, rec_1b5a, rec_1b5b, rec_1b5c, rec_1b5d, rec_1b5e, rec_1b5f, rec_1b60, rec_1b61, rec_1b62, rec_1b63, re |
| 8000:86de | add_sub_var_1a00_etc *(guessed)* | var_1a00, var_1a00_work |
| 8000:89b0 | add_sub_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, var_1a00, var_1a02, var_1a05 |
| 8000:8adb | add_sub_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, var_1a00 |
| 8000:8b77 | set_var_1a00_etc_const *(guessed)* | rec_1a04, var_1a00, var_1a05 |
| 8000:8d18 | add_sub_var_1a00_etc *(guessed)* | var_1a00, var_1a05 |
| 8000:8d82 | add_to_var_1a00_etc *(guessed)* | var_1a00, var_1a05 |
| 8000:8e12 | update_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, var_1a00, var_1a02, var_1a05 |
| 8000:8ed5 | set_var_1a00_work_const *(guessed)* | var_1a00_work |
| 8000:8fef | set_var_1a00_work_const *(guessed)* | var_1a00_work |
| 8000:914a | set_var_1a00_work_const *(guessed)* | var_1a00_work |
| 8000:9189 | set_var_1a00_work_const *(guessed)* | var_1a00_work |
| 8000:ad0b | add_sub_var_1a00_etc *(guessed)* | var_1a00, var_1a00_work |
| 8000:afa6 | add_sub_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, var_1a00, var_1a00_work, var_1a02 |
| 8000:b0e1 | add_sub_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, var_1a00 |
| 8000:b17f | set_var_1a00_etc_const *(guessed)* | rec_1a04, var_1a00 |
| 8000:b2e3 | add_sub_var_1a00 *(guessed)* | var_1a00 |
| 8000:b38d | update_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, var_1a00, var_1a02, var_1a05 |
| 8000:b441 | add_sub_var_1a0d_etc *(guessed)* | var_1a00_work, var_1a0d, var_1a0e |
| 8000:b53a | add_to_var_1a00_etc *(guessed)* | rec_1a0c, rec_gap1a06, var_1a00 |
| 8000:b58d | sub_from_var_1a00_etc *(guessed)* | rec_1a0c, var_1a00, var_1a00_work |
| 8000:b6c3 | writes_9_vars_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, rec_1a0c, rec_gap1a06, var_1a00, var_1a02, var_1a05, var_1a0d, var_1a0e |
| 8000:b761 | add_sub_var_1a00_etc *(guessed)* | var_1a00, var_1a00_work, var_1a02 |
| 8000:b9e1 | set_var_1a00_etc_const *(guessed)* | var_1a00, var_1a02 |
| 8000:ba71 | set_var_1a00_work_const *(guessed)* | var_1a00_work |
| 8000:bb9b | writes_35_vars_var_1a00_etc *(guessed)* | rec_1a03, rec_1a04, rec_1a0c, rec_1b51, rec_1b52, rec_1b53, rec_1b54, rec_1b55, rec_1b56, rec_1b57, rec_1b58, rec_1b59, rec_1b5a, rec_1b5b, rec_1b5c, rec_1b5d, rec_1b5e, rec_1b5f, rec_1b60, rec_1b61, rec_1b62, rec_1b63, re |
| 8000:bdff | writes_36_vars_var_1a00_etc *(guessed)* | -, rec_1a03, rec_1a04, rec_1a0c, rec_1b51, rec_1b52, rec_1b53, rec_1b54, rec_1b55, rec_1b56, rec_1b57, rec_1b58, rec_1b59, rec_1b5a, rec_1b5b, rec_1b5c, rec_1b5d, rec_1b5e, rec_1b5f, rec_1b60, rec_1b61, rec_1b62, rec_1b63,  |
| 8000:0184 | boot_init_load_active_slot | 012d |
| 8000:0231 | save_validate_or_rebuild | sram 0000-5FFF |
| 8000:02b3 | save_write_checksum | sram 5FFE |
| 8000:02ce | restore_sample_race | sram 2998+0x369*AL |
| 8000:02ff | restore_sample_logic | sram 0040+0xDC8*AL,  0010+0x10*AL |
| 8000:856a | count_logic_words | sram 001C+0x10*slot |
| 8000:853c | save_logic_line | sram 0040+0xDC8*[012d]+0xA8*n |
| 8000:6f79 | save_race_record | sram 2998+0x369*[1da5] |
| 8000:ae05 | set_active_logic_slot | sram 0004,  012d |
| 8000:8c41 | copy_race_record | sram race[1a00] |
| 8000:8c74 | clear_race_record | sram race[1a01] |
| 8000:87c1 | draw_race_list | - |
| 8000:52ca | print_string | tilemap |
| 8000:542d | print_num_2 | tilemap |
| 8000:533b | print_num_w | tilemap |
| 8000:520d | put_tile | tilemap |
| 8000:538b | print_dividend | tilemap |
| 8000:6a3a | print_no_and_name | tilemap |
| 8000:6a5f | print_sex | tilemap |
| 8000:6a93 | print_age | tilemap |
| 8000:6b31 | print_grade | tilemap |
| 8000:6c56 | print_weight | tilemap |
| 8000:6c95 | print_body | tilemap |
| 8000:6ca3 | print_number | tilemap |
| 8000:6764 | horse_detail | tilemap |
| 8000:6f42 | predict_loop | ram 1da6/1da7/1da8 |
| 8000:95d0 | predict_runner | ram 1da7,  work SRAM 6000+ |
| 8000:9b08 | predict_vm_stack | work SRAM 6000+ |
| 8000:9784 | predict_vm_step | work SRAM |
| 8000:bbfc | score_display | tilemap |
| 8000:bc7f | score_accumulate | ram 1dc5-1ddc stats |
| 8000:8ab6 | race_slot_occupied | Carry flag |
| 8000:8878 | draw_race_row | tilemap |
| 8000:8946 | clear_race_row | tilemap |
| 8000:8adb | race_list_move_key | ram 1a00/1a02/1a04/0112,  SRAM races |
| 8000:8b77 | race_list_confirm_key | ram 1a00/1a02/1a04/1a05/0112,  SRAM races |
| 8000:8d18 | race_list_sample_key | ram 1a00/1a05,  SRAM races |
| 8000:b244 | copy_logic_slot | SRAM logic header+rules,  checksum |
| 8000:b2a6 | clear_logic_slot | SRAM logic header+rules,  checksum |
| 8000:b51d | rename_logic_slot | SRAM logic name,  checksum |
| 8000:ad0b | logic_pick_menu | ram 012d,  SRAM 0004 |
| 8000:af71 | logic_highlight | tilemap palette |
| 8000:b0e1 | logic_menu_key1 | SRAM logic slots |
| 8000:b17f | logic_menu_key2 | SRAM logic slots |
| 8000:b441 | logic_rename_key | SRAM logic name |
| 8000:57e6 | race_screen | SRAM races,  RAM predictions |
| 8000:59a9 | race_edit_keys | RAM edit buffer,  SRAM races |
| 8000:72e8 | save_confirm_key | SRAM races |
| 8000:7576 | logic_editor | RAM 1a00 buffer,  SRAM logic line |
| 8000:85d3 | logic_editor_init | ram 1a00/1b50-52,  tilemaps |
| 8000:73dc | race_open | ram 1da5,  edit buffer |
| 8000:bb03 | predict_screen | prediction results |
| 8000:5bb2 | past_edit | RAM edit buffer,  tilemap |
| 8000:6ade | print_venue | tilemap |
| 8000:730b | save_race_and_result | SRAM race,  RAM 0113/012e/0111/0112 |
