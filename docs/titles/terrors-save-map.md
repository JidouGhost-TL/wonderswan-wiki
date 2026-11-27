---
id: terrors-save-map
title: "Terrors — Save map"
sidebar_label: "Save map"
slug: /titles/terrors-save-map
---

# Terrors: save map

Part of [Terrors](/titles/terrors#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/terrors/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/terrors/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/terrors/terrors.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: last_chapter (field 3), 1 to 2, only with a later build (not released yet). Give it as `--value` `2`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (34 fields, 21 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x14de | copy | The whole save is one block of 0x14de bytes stored six times, at 0x0000 + n*0x14de (n=0..5). Every save writes the same data to all six; when loading, the game uses the first copy whose checksums are right. Rows below use copy 0 | struct[6] | confirmed |
| cartridge SRAM | 0x0000 | 0x2 | magic | Format mark 0x0114. At power-on any copy without it is wiped to zero and given the mark and a matching header checksum | u16le | confirmed |
| cartridge SRAM | 0x0002 | 0x2 | last book | Record book (story file) that was open last, 0-2; becomes the cursor position on the book screen at the next power-on | u16le | likely |
| cartridge SRAM | 0x0004 | 0x2 | last chapter | Chapter that was open last, 0-5; the record book opens on this chapter at the next power-on | u16le | confirmed |
| cartridge SRAM | 0x0006 | 0x2 | header sum | Checksum: 16-bit sum of the three words 0x0000-0x0005 | u16le | confirmed |
| cartridge SRAM | 0x0008 | 0x6f2 | book | Three record books (story files) of 0x6f2 bytes at 0x0008 + b*0x6f2 (b=0..2): a 14-byte book header, then six chapter pages of 0x126 bytes. Rows below use book 0 | struct[3] | confirmed |
| cartridge SRAM | 0x0008 | 0xa | chapter results | Five words, one per chapter 1-5: the result value the story script hands over when that chapter ends (nonzero = chapter finished; the value likely says which ending was reached) | u16le[5] | likely |
| cartridge SRAM | 0x0012 | 0x2 | all chapters done | Set to 1 when all five chapter results are nonzero (all five chapters finished); unlocks chapter 6 (max chapter becomes 5 instead of 4) | u16le | likely |
| cartridge SRAM | 0x0014 | 0x2 | book header sum | Checksum: 16-bit sum of the six words 0x0008-0x0013 | u16le | confirmed |
| cartridge SRAM | 0x0016 | 0x126 | chapter page | Six chapter pages of 0x126 bytes per book at book + 0x0e + c*0x126 (c=0..5 = chapters 1-6; chapter 6 is the final chapter, unlocked after the others). Each page is seven blocks, each block followed by its own checksum word. Rows below use book 0 chapter 1 (0x0016); the natural-save progress sits in book 0 chapter 2 at 0x013c | struct[6] | confirmed |
| cartridge SRAM | 0x0016 | 0x2 | times started | How many times this chapter was started from the beginning | u16le | confirmed |
| cartridge SRAM | 0x0018 | 0x2 | times finished | How many times this chapter was played to its end | u16le | likely |
| cartridge SRAM | 0x001a | 0x2 | in progress | "1 while a story in this chapter is under way (a bookmark can be resumed), 0 after the chapter ends. Decides whether the book shows a resume or the new-game prompt" | u16le | confirmed |
| cartridge SRAM | 0x001c | 0x2 | story mode a | Copy of a story-state word (set to 2 when a chapter starts); meaning unknown | u16le | guessed |
| cartridge SRAM | 0x001e | 0x2 | story mode b | Copy of a second story-state word (0 when a chapter starts); meaning unknown | u16le | guessed |
| cartridge SRAM | 0x0020 | 0x2 | story mode c | Meant to hold a third story-state word (set to 3 at chapter start), but the save routine copies an unrelated scratch word, so it is normally 0 | u16le | likely |
| cartridge SRAM | 0x0022 | 0x2 | block1 sum | Checksum: 16-bit sum of the six words 0x0016-0x0021 | u16le | confirmed |
| cartridge SRAM | 0x0024 | 0x18 | scene display | Screen state at the bookmark: background, picture layers and music, restored when the story is resumed | bytes | likely |
| cartridge SRAM | 0x003c | 0x2 | scene number | Scene number of the bookmark; also picks the entry in the per-scene table at page+0xa4 | u16le | likely |
| cartridge SRAM | 0x003e | 0x2 | story position | Position in the story script at the bookmark; goes up as the story moves on | u16le | confirmed |
| cartridge SRAM | 0x0040 | 0x2 | block2 sum | Checksum: 16-bit sum of the 14 words 0x0024-0x003f | u16le | confirmed |
| cartridge SRAM | 0x0042 | 0x10 | run values | Eight story variables of the current run, cleared when a chapter is started | u16le[8] | guessed |
| cartridge SRAM | 0x0052 | 0x2 | block3 sum | Checksum: 16-bit sum of the eight words 0x0042-0x0051 | u16le | confirmed |
| cartridge SRAM | 0x0054 | 0x20 | story flags | 256 story flags (bit n of byte n/8), set and tested by the story script | bitflags | confirmed |
| cartridge SRAM | 0x0074 | 0x2 | block4 sum | Checksum: 16-bit sum of the 16 words 0x0054-0x0073 | u16le | confirmed |
| cartridge SRAM | 0x0076 | 0x20 | seen flags | 256 flags kept across plays: at each chapter end the current-run flags (page+0x82) are added (OR) here; likely records branches or endings already seen | bitflags | likely |
| cartridge SRAM | 0x0096 | 0x2 | block5 sum | Checksum: 16-bit sum of the 16 words 0x0076-0x0095 | u16le | confirmed |
| cartridge SRAM | 0x0098 | 0x20 | run flags | 256 flags for the current run, cleared at chapter start and merged into page+0x60 at chapter end | bitflags | likely |
| cartridge SRAM | 0x00b8 | 0x2 | block6 sum | Checksum: 16-bit sum of the 16 words 0x0098-0x00b7 | u16le | confirmed |
| cartridge SRAM | 0x00ba | 0x80 | scene table | 128 one-byte values, one per scene number, written and read by the story script | u8[128] | likely |
| cartridge SRAM | 0x013a | 0x2 | block7 sum | Checksum: 16-bit sum of the 64 words 0x00ba-0x0139 | u16le | confirmed |
| cartridge SRAM | 0x0420 | 0xa0 | stray sound bytes | Not save data. Copy 0 only: 0x0420-0x04bf (silence wave pattern 0x88) and 0x0ba8-0x0bab, 0x0bdc-0x0bdf (sound counters) are written by the sound interrupt handler, which uses the caller's memory segment; when it runs while the save memory is mapped, the bytes land here. They spoil 7 checksums in copy 0, so the game falls back to copy 1 | bytes | confirmed |
| cartridge SRAM | 0x7d34 | 0x2cc | unused | After the six copies; always zero | - | confirmed |
| cartridge SRAM | - | - | internal EEPROM | Not used by this game; identical to blank in every save | - | confirmed |

## Saved fields (16)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000 | 2 | sram_magic | code 4000:7828; boot-time reads 783c | 4000:7828,4000:76fd |
| SRAM window 0x10002 | 2 | sram_last_book | code 4000:759b,08e1 | 4000:76fd |
| SRAM window 0x10004 | 2 | sram_last_chapter | code 4000:759b,08e9; diff a test save; reviewer a test save | 4000:76fd |
| SRAM window 0x10006 | 2 | sram_header_sum | recomputed a test save | 4000:76fd |
| SRAM window 0x10008 | 0xe | sram_book_header | code 4000:76fd/7926 | 4000:76fd |
| SRAM window 0x10016 | 0x126 | sram_chapter_page | code 4000:72b3/76fd/786a; diff test saves-a test save | 4000:76fd |
| SRAM window 0x10420 | 0xa0 | sram_stray_sound | code 4000:54cb (0x420/460/4a0 tables + 0xba8/0xbaa/0xbdc/0xbde) + 4000:0f40/1139 (DEC 0xbdc), interrupt handlers using caller ES; 512f writes 0x400/440/480 from main loop, no diffs there in 136 saves; copy0-vs-copy1 diffs + values (0x88,3,decrementing,0x0f) | 4000:54cb,4000:0f40 |
| SRAM window 0x10000-1013b | 316 | sram_0000 | - | 3 |
| SRAM window 0x10190-114dd | 4942 | sram_0190 | - | 4 |
| SRAM window 0x114de-114df | 2 | sram_14de | - | 2 |
| SRAM window 0x114e0-114e3 | 4 | sram_14e0 | - | 1 |
| SRAM window 0x114e4-114e5 | 2 | sram_14e4 | - | 2 |
| SRAM window 0x114e6-11b3d | 1624 | sram_14e6 | - | 1 |
| SRAM window 0x11cce-14894 | 11207 | sram_1cce | - | 2 |
| SRAM window 0x14a25-175eb | 11207 | sram_4a25 | - | 2 |
| SRAM window 0x1777c-17d33 | 1464 | sram_777c | - | 0 |

## Game code that changes saved values (120)

| Address | Name | Updates |
|---|---|---|
| 4000:76fd | save_write_block | sram copies 0-5: header (4w, +0) / book header (7w, +72b3+8) / chapter page (0x93w, +72b3+0x16); ES=0x1000 during copies |
| 4000:7795 | save_compute_sums | 0a6c,  0a7a,  page block sums |
| 4000:7660 | save_read_block | RAM 0a66 (4w) / 0a6e (7w) / 0a7c (0x93w) from SRAM; gate 0c68!=0 |
| 4000:79b8 | save_pick_header_copy | 0c94=copy*0x14de (first good) or 0 + zero 3w headers if none |
| 4000:7926 | save_pick_book_copy | 0c94=copy*0x14de or 0 + zero 6w book data if none |
| 4000:786a | save_pick_page_copy | 0c94=copy*0x14de or 0 + 72e8 re-init book if none |
| 4000:72b3 | save_page_offset | AX |
| 4000:72e8 | save_init_book | 0a6e, 0a7c then SRAM book |
| 4000:7828 | save_format_copies | SRAM 6 copies: magic 0x0114 + sum 0x0114 if wiped; else keep |
| 4000:759b | save_last_position | 0a68/0a6a &lt;-> 0c92/0c94 (dir 0c90: 0=load to scratch,  else store to RAM); clamp 0c92&lt;=3,  0c94&lt;=5 |
| 4000:1425 | story_start_resume_erase | page counters,  in-progress,  flags; saves page+book header |
| 4000:1c80 | chapter_end | chapter_results,  times_finished,  in_progress=0,  seen_flags; saves |
| 4000:1dfb | all_chapters_check | all_chapters_done; chapter-6 page in_progress |
| 4000:268b | scene_advance_save | 0a50/0a4e +1,  0a54=0; saves page+book header |
| 4000:3338 | pack_unpack_book_and_scene | 0a0c&lt;->0a6e,  09f6&lt;->0aa8,  0a50/0a54&lt;->0aa2/0aa4 |
| 4000:32de | pack_unpack_story_mode | 0a82-0a86 &lt;-> 0a5e, 0a60, 09e2 |
| 4000:3522 | pack_unpack_scene_display | 0a8a &lt;-> 0a2c (12 w) |
| 4000:3559 | bookmark_save | page+book header in SRAM (sums+2x76fd); packs per 0c90 bits (1:32de story_mode,  2:3338 book/scene) |
| 4000:db84 | bookmark_menu | saves via 3559 (0c90=1: story_mode pack only) + 7795/76fd page+header; sets 09e6=1 |
| 4000:3a62 | resume_story | 0a50, 0a54, 09da, 0a2c etc |
| 4000:34a0 | script_story_flag | 0aba bits |
| 4000:34e0 | script_run_flag | 0afe bits |
| 4000:345c | script_scene_table | 0b20 bytes |
| 4000:7624 | merge_run_flags | 0adc \|= 0afe; clear 0afe |
| 4000:54cb | sound_update_ch1 | RAM 0x420/460/4a0 wave tables (0x8888 or wave data) + 0xba8/0xbaa=3/2/0 + 0xbdc/0xbde counters; STRAYS to SRAM copy0 when ES=0x1000 |
| - | write_scratch_0c92_etc *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c90, scratch_0c92 |
| 4000:0000 reset | reset | -, scratch_0c68, scratch_0c6a, scratch_0c6e, scratch_0c90, scratch_0c92 |
| 4000:0d22 | load_scratch_0c92_etc_from_rom *(guessed)* | -, scratch_0c92, scratch_0c96 |
| 4000:0d61 | write_scratch_0c92 *(guessed)* | -, scratch_0c92 |
| 4000:0f40 | add_sub_sram_0190 *(guessed)* | -, sram_0190 |
| 4000:13cf | set_v0a46_const *(guessed)* | - |
| 4000:1633 | write_scratch_0c68_etc *(guessed)* | scratch_0c68, scratch_0c90 |
| 4000:16de | add_to_scratch_0c90_etc *(guessed)* | -, scratch_0c6e, scratch_0c90 |
| 4000:1b29 | read_input_into_scratch_0c68 *(guessed)* | scratch_0c68 |
| 4000:1bad | write_scratch_0c68_etc *(guessed)* | scratch_0c68, scratch_0c6e |
| 4000:2175 | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:21cd | copy_into_v0a30 *(guessed)* | - |
| 4000:21f6 | write_scratch_0c68_etc *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c6e |
| 4000:2310 | write_scratch_0c68_etc *(guessed)* | -, scratch_0c68, scratch_0c6a |
| 4000:2380 | update_scratch_0c6e *(guessed)* | -, scratch_0c6e |
| 4000:23dd | update_scratch_0c96_etc *(guessed)* | -, scratch_0c7c, scratch_0c96 |
| 4000:2541 | load_scratch_0c92_etc_from_rom *(guessed)* | -, scratch_0c90, scratch_0c92 |
| 4000:2607 | copy_into_v0c64 *(guessed)* | - |
| 4000:2649 | copy_into_v0c64 *(guessed)* | - |
| 4000:2829 | add_to_v0a16 *(guessed)* | - |
| 4000:295c | add_sub_v0a54 *(guessed)* | - |
| 4000:2b63 | set_scratch_0c6e_const *(guessed)* | scratch_0c6e |
| 4000:2be1 | write_scratch_0c68 *(guessed)* | scratch_0c68 |
| 4000:2c03 | writes_6_vars_scratch_0c92_etc *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c6e, scratch_0c90, scratch_0c92 |
| 4000:2ec2 | sub_from_scratch_0c68_etc *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c6e |
| 4000:2fbc | modify_scratch_0c92_etc *(guessed)* | -, scratch_0c6e, scratch_0c7c, scratch_0c90, scratch_0c92 |
| 4000:30d1 | writes_6_vars_scratch_0c92_etc *(guessed)* | -, scratch_0c6a, scratch_0c6e, scratch_0c7c, scratch_0c90, scratch_0c92 |
| 4000:35ed | writes_6_vars_scratch_0c92_etc *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c6e, scratch_0c90, scratch_0c92 |
| 4000:377e | write_scratch_0c68 *(guessed)* | scratch_0c68 |
| 4000:38c2 | write_scratch_0c68_etc *(guessed)* | -, scratch_0c68, scratch_0c6a |
| 4000:39da | add_to_scratch_0c90 *(guessed)* | -, scratch_0c90 |
| 4000:3ba1 | copy_into_v0a32 *(guessed)* | - |
| 4000:3cab | write_scratch_0c68_etc *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c90 |
| 4000:3dc8 | set_v0a2c_const *(guessed)* | - |
| 4000:3e20 | add_sub_scratch_0c90 *(guessed)* | -, scratch_0c90 |
| 4000:4172 | update_scratch_0c7c *(guessed)* | -, scratch_0c7c |
| 4000:4260 | sub_from_scratch_0c7c_etc *(guessed)* | -, scratch_0c6e, scratch_0c7c |
| 4000:451d | set_scratch_0c6e_const *(guessed)* | scratch_0c6e |
| 4000:4552 | add_sub_v0c8e *(guessed)* | - |
| 4000:45d0 | load_scratch_0c92_etc_from_rom *(guessed)* | -, scratch_0c7c, scratch_0c90, scratch_0c92, scratch_0c96 |
| 4000:467c | add_to_v051c *(guessed)* | - |
| 4000:47ee | add_to_v0c80 *(guessed)* | - |
| 4000:497d | write_v04dc *(guessed)* | - |
| 4000:4bab | set_bits_scratch_0c7c *(guessed)* | -, scratch_0c7c |
| 4000:4eab | add_to_scratch_0c7c *(guessed)* | -, scratch_0c7c |
| 4000:5010 | set_v0bdc_const *(guessed)* | - |
| 4000:512f | copy_into_v0c20 *(guessed)* | - |
| 4000:5462 | update_scratch_0c90 *(guessed)* | -, scratch_0c90 |
| 4000:598e | set_v0c18_const *(guessed)* | - |
| 4000:601e | load_v0c18_from_rom *(guessed)* | - |
| 4000:738b | page_set_story_mode | 0a82=0c94,  0a84=0c96,  0a86=0c9c (BUG: 3rd should be 0c98) |
| 4000:73ad | page_get_story_mode | 0c98/0c9a/0c9c=0a82/0a84/0a86 |
| 4000:73ca | page_set_story_flag | set bit 0c94 in 0aba (SI=0xaba+0c94/8,  OR 1&lt;&lt;(0c94%8)) |
| 4000:740c | page_set_run_flag | set bit 0c94 in 0afe |
| 4000:744e | page_write_scene_table | 0b20[0c94]=0c96 (byte; 09da value via 345c) |
| 4000:7478 | page_set_run_values | 0aa8[8]=RAM[0c94..] (8 words from 09f6 via 3338) |
| 4000:74b0 | page_set_scene_display | 0a8a[12]=RAM[0c94..] (12 words from 0a2c via 3522) |
| 4000:74e8 | page_set_book_results | 0a6e[5]=RAM[0c94..] (5 words from 0a0c via 3338) |
| 4000:7520 | page_set_scene_pos | 0aa2=0c94 (scene#),  0aa4=0c96 (position) |
| 4000:7535 | page_get_scene_pos | 0c98/0c9a=0aa2/0aa4 |
| 4000:754a | page_inc_counter | 0a7c[0c94]++ if 0c94&lt;=1 (0=started, 1=finished); ffff->0x100 |
| 4000:7581 | copy_into_v0a66 *(guessed)* | - |
| 4000:7610 | book_set_all_done | 0c98=0a78; 0a78=0c94 |
| 4000:7a50 | load_scratch_0c68_etc_from_rom *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c6e, scratch_0c90 |
| 4000:db0c | write_scratch_0c68 *(guessed)* | scratch_0c68 |
| 4000:db1d | load_scratch_0c92_etc_from_rom *(guessed)* | -, scratch_0c90, scratch_0c92, scratch_0c96 |
| 4000:db5c | update_scratch_0c68_etc *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c6e |
| 4000:dc7b | book_screen | shows resume (in_progress!=0) vs new-game/replay (in_progress==0 + times_finished) vs final-ch (chapter==5) |
| 4000:dd8d | write_scratch_0c7c *(guessed)* | -, scratch_0c7c |
| 4000:de05 | add_sub_scratch_0c7c_etc *(guessed)* | -, scratch_0c7c, scratch_0c90 |
| 4000:dff9 | write_scratch_0c92_etc *(guessed)* | -, scratch_0c7c, scratch_0c90, scratch_0c92 |
| 4000:e07f | modify_v0c7e *(guessed)* | - |
| 4000:e0d0 | add_sub_scratch_0c7c *(guessed)* | -, scratch_0c7c |
| 4000:e1e7 | add_sub_scratch_0c92_etc *(guessed)* | -, scratch_0c7c, scratch_0c90, scratch_0c92 |
| 4000:e37b | set_v0a16_const *(guessed)* | - |
| 4000:e3e6 | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:e440 | writes_6_vars_scratch_0c92_etc *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c6e, scratch_0c90, scratch_0c92 |
| 4000:e54f | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:e593 | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:e64b | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:e68f | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:e763 | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:e7fd | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:e85e | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:e8e4 | writes_6_vars_scratch_0c92_etc *(guessed)* | -, scratch_0c68, scratch_0c6a, scratch_0c6e, scratch_0c90, scratch_0c92 |
| 4000:eb39 | set_scratch_0c6e_const *(guessed)* | -, scratch_0c6e |
| 4000:73ea | page_test_story_flag | 0c98=0aba bit 0c94 (AND) |
| 4000:742c | page_test_run_flag | 0c98=0afe bit 0c94 |
| 4000:7463 | page_read_scene_table | 0c98=0b20[0c94] |
| 4000:7494 | page_get_run_values | RAM[0c94..]=0aa8[8] |
| 4000:74cc | page_get_scene_display | RAM[0c94..]=0a8a[12] |
| 4000:7504 | page_get_book_results | RAM[0c94..]=0a6e[5] |
| 4000:756c | page_get_counter | 0c98=0a7c[0c94] |
| 4000:75e9 | book_all_done_check | 0c98=(all 5 words at 0a6e nonzero ? 1 : 0) |
| 4000:7648 | page_clear_run_flags | zero 16 words at 0afe |
