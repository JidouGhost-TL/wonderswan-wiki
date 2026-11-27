---
id: kosodate-quiz-dokodemo-my-angel-save-map
title: "Kosodate Quiz: Dokodemo My Angel — Save map"
sidebar_label: "Save map"
slug: /titles/kosodate-quiz-dokodemo-my-angel-save-map
---

# Kosodate Quiz: Dokodemo My Angel: save map

Part of [Kosodate Quiz: Dokodemo My Angel](/titles/kosodate-quiz-dokodemo-my-angel#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kosodate-quiz-dokodemo-my-angel/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kosodate-quiz-dokodemo-my-angel/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/kosodate-quiz-dokodemo-my-angel/kosodate-quiz-dokodemo-my-angel.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: missed_count (field 31), 5 to 0, only with a later build (not released yet). Give it as `--value` `0`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (44 fields, 18 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x384 | slots home | Three save slots for the home game, 300 (0x12C) bytes each: slot n (shown as 1-3) at n*0x12C. Rows below describe one slot at base 0x0000 | struct[3] | confirmed |
| cartridge SRAM | 0x0000 | 0x0e | magic | Slot-in-use marker: ASCII 'namco myangel ' with trailing space. Deleting a slot only zeroes its first two bytes | ascii[14] | confirmed |
| cartridge SRAM | 0x000e | 2 | checksum | 16-bit sum of the 142 little-endian words at slot+0x10..slot+0x12B (link-play slots add the 26 words of their extra block) | u16le | confirmed |
| cartridge SRAM | 0x0010 | 4 | file id | Two random numbers drawn when the family is created; identify the file and never change | u16le[2] | confirmed |
| cartridge SRAM | 0x0014 | 1 | age | Daughter's age in years, shown as N才 in the slot list and on screen; +1 per year-end once progress bit 0 is set | u8 | confirmed |
| cartridge SRAM | 0x0015 | 1 | mode flags | Bit 0: link-play mode, selects slots 4-6 and the extra blocks. Bit 1: link companion flag, set together with bit 0. Bit 2: character-creation variant (start age 3 with this bit; picks an alternate portrait set). Other bits unseen | bitflags | likely |
| cartridge SRAM | 0x0016 | 0x0a | family name | Family name, 5 characters of one 16-bit game text code each (0 = あ, 0xFFFC = blank) | u16le[5] game text | confirmed |
| cartridge SRAM | 0x0020 | 0x0a | daughter name | Daughter's name, same coding | u16le[5] game text | confirmed |
| cartridge SRAM | 0x002a | 0x0a | papa name | Father's name, same coding | u16le[5] game text | likely |
| cartridge SRAM | 0x0034 | 0x0a | mama name | Mother's name, same coding | u16le[5] game text | likely |
| cartridge SRAM | 0x003e | 1 | birth day | Birthday: day of month (entry cursor + 1) | u8 | confirmed |
| cartridge SRAM | 0x003f | 1 | birth month blood | Low 4 bits: birth month 1-12 (entry cursor + 1). High 4 bits: blood type (0 = A; only A seen) | bitfields | confirmed |
| cartridge SRAM | 0x0040 | 1 | hearts | Hearts left in the current quiz round; one lost per wrong answer | u8 | confirmed |
| cartridge SRAM | 0x0041 | 1 | hearts max | Hearts at the start of a round | u8 | confirmed |
| cartridge SRAM | 0x0042 | 2 | personality type | Personality type 0-15 shown under the portrait (0 = newborn, 1 = セクシーなまじめ, 15 = ねっからわんぱく); recomputed at year end from stat ratios | u16le | confirmed |
| cartridge SRAM | 0x0044 | 2 | last event | Active special-event number minus 0x18; selects the event portrait and is copied into album records. 0xFFFF = none | u16le | likely |
| cartridge SRAM | 0x0046 | 2 | stage count b | Rounds started (+1 at every round setup). Equals the stage counter in every save; mid-round it leads by one | u16le | likely |
| cartridge SRAM | 0x0048 | 2 | event flags | Event record flags: bit 0 event number >= 0x10, bit 1 >= 0x14, bit 2 first visit, bit 3 repeat visit | bitflags | likely |
| cartridge SRAM | 0x004a | 2 | stat majime | Personality score まじめ (serious) | u16le | likely |
| cartridge SRAM | 0x004c | 2 | stat iroke | Personality score いろけ (charm) | u16le | likely |
| cartridge SRAM | 0x004e | 2 | stat otaku | Personality score おたく (geeky) | u16le | likely |
| cartridge SRAM | 0x0050 | 2 | stat wanpaku | Personality score わんぱく (naughty) | u16le | likely |
| cartridge SRAM | 0x0052 | 2 | stat humanities | Knowledge score 人文かがく (humanities) | u16le | likely |
| cartridge SRAM | 0x0054 | 2 | stat social | Knowledge score 社会かがく (social science) | u16le | likely |
| cartridge SRAM | 0x0056 | 2 | stat nature | Knowledge score しぜんかがく (natural science) | u16le | likely |
| cartridge SRAM | 0x0058 | 2 | unused 58 | Always 0; only the new-game routine writes it | u16le | guessed |
| cartridge SRAM | 0x005a | 2 | judgment | 判断力 (judgment) points, shown as stars | u16le | likely |
| cartridge SRAM | 0x005c | 2 | intelligence | 知力 (intelligence) points, shown as stars | u16le | likely |
| cartridge SRAM | 0x005e | 4 | money | Child-rearing money in yen, capped at 999999 | u32le | confirmed |
| cartridge SRAM | 0x0062 | 2 | power on flags | Small status flags (bits 0-1); cleared at every power-on | u16le | guessed |
| cartridge SRAM | 0x0064 | 2 | stage | Round counter since birth, +1 at round end; 27 (0x1B) is the final stage | u16le | likely |
| cartridge SRAM | 0x0066 | 2 | missed count | Entries used in the missed-question list (max 35) | u16le | confirmed |
| cartridge SRAM | 0x0068 | 0x46 | missed questions | Up to 35 quiz question numbers answered wrongly (first missed_count entries valid) | u16le[35] | likely |
| cartridge SRAM | 0x00ae | 2 | progress flags | Progress flags; bit 0 is set at the first year end and gates yearly aging | bitflags | likely |
| cartridge SRAM | 0x00b0 | 0x7c | album | Album: 31 records of 4 bytes, 0xFFFFFFFF = empty. Record: personality type OR scene flags, last-event byte, age at recording | u8[4] x31 | likely |
| cartridge SRAM | 0x0384 | 0x384 | slots link | Second group of three slots (4-6) at 0x0384 + n*0x12C, same layout; used in link play | struct[3] | likely |
| cartridge SRAM | 0x0708 | 0x9c | link extra | Three extra blocks of 0x34 bytes (one per link-play slot) at 0x0708 + n*0x34; saved alongside the slot and checksummed | bytes | likely |
| cartridge SRAM | 0x07a4 | 0x34 | link work | Live link-play block kept in SRAM while playing (per-age data, read indexed by age at season end); copied out at save time | bytes | likely |
| cartridge SRAM | 0x07d8 | 0x7828 | unused | Never touched by the game; stays zero | - | confirmed |
| built-in EEPROM | 0x0000 | 7 | console history order | Console-wide list of recently played cartridges (order numbers), updated at every power-on; not game progress | u8[7] | confirmed |
| built-in EEPROM | 0x0007 | 5 | gap 0x07 | Not written by this game (zero) | - | guessed |
| built-in EEPROM | 0x000c | 0x0c | console history entry | This cartridge's entry in the console-wide history: tag word 1, then 10 ROM id bytes; written at power-on if missing; not game progress | u16le + bytes[10] | confirmed |
| built-in EEPROM | 0x0018 | 0x48 | console history other | Room for the other six history entries (12 bytes each); empty here | struct[6] | likely |
| built-in EEPROM | 0x0060 | 0x20 | owner info | Console owner name/birthday area kept by the console; read only | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-10383 | 0x384 | sram_slots_home | f000:c756 writer; magic f000:c6b4; sum recomputed on all 132 valid images | f000:c756,f000:c670 |
| SRAM window 0x10384-10707 | 0x384 | sram_slots_link | f000:c756/c812/c8b6 test 0204&0x100 | f000:c756 |
| SRAM window 0x10708-107a3 | 0x9c | sram_link_extra | f000:c756/c8b6 copy, f000:c704/c812 sum | f000:c756 |

## Game code that changes saved values (36)

| Address | Name | Updates |
|---|---|---|
| f000:b8d6 | save_load_menu | 0408 menu state,  0584 slot |
| f000:02c6 | scene_dispatch | - |
| f000:c704 | save_checksum | 0588 sum staging |
| f000:c756 | save_write_slot | sram slots (+3 group),  link_extra,  0696/0698 |
| f000:c6b4 | slot_magic_check | - (returns 0/1) |
| f000:bfda | draw_slot_list | 058e text buffer,  rows |
| f000:c812 | load_verify_checksum | 0588 stored,  03da recomputed |
| f000:c8b6 | load_copy_slot | RAM 0200-031b,  SRAM 07a4 |
| f000:c670 | delete_slot | sram slot word 0 |
| f000:c556 | save_slot_check | 0408 -> 8,  05b6 default |
| f000:c650 | show_msg | textbox 25a0 |
| f000:57d0 | new_game_init | 0204, 0230-0256, 029e, 02a0-031b, 0256-029d, 07a4 |
| 6000:7e34 | new_game_menu | 0204 (age/variant),  same block |
| c000:1d7c | make_file_id | 0200, 0202, 04f2, 04f6, 04f8 |
| 6000:0538 | rng_next | 0690 state |
| c000:1916 | clear_names | 0206-022d, 022e |
| c000:10bf/10d9/1194 | birthday_entry | 022e month/day/blood nibbles |
| e000:10ce | season_end_apply | 023a-0246 stats,  024a/024c ji |
| e000:0860 | quiz_stat_recompute | 023a-0246 (overwrite) |
| e000:0000 | quiz_answer_check | 0324 or 0230 hearts |
| e000:0052 | log_missed_question | 0256 count,  0258+ list |
| d000:08c0 | quiz_reward | 024e/0250 money u32 |
| f000:b72e | spend_money | 024e/0250 money u32 |
| f000:80ae | year_end_machine | 0204 age,  029e,  0232,  0254 |
| f000:7f40 | stage_start | 0236 +1,  round setup |
| e000:0d80 | stage_advance | 0254 +1 |
| e000:0f22 | pick_personality_type | 0232 type 0-15 |
| f000:ae88 | rank_traits | 042a values,  0432 tags,  053e |
| f000:7b34 | album_add_entry | 02a0+4n record |
| f000:a2c3 | event_record | 0234 last_event,  0238 flags |
| 6000:0228 | portrait_select | 040a gfx index,  VRAM |
| c000:2b96 | link_mode_enter | 0204 \|= 0x300 |
| e000:1142 | link_season_hook | - |
| f000:e800 | console_history_register | ieep 0000-0006,  000c-0017 |
| f000:e5f7 | ieep_write_word | internal EEPROM |
| f000:e5ca | ieep_read_word | AX data |
