---
id: tekken-card-challenge-save-map
title: "Tekken Card Challenge — Save map"
sidebar_label: "Save map"
slug: /titles/tekken-card-challenge-save-map
---

# Tekken Card Challenge: save map

Part of [Tekken Card Challenge](/titles/tekken-card-challenge#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/tekken-card-challenge/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/tekken-card-challenge/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/tekken-card-challenge/tekken-card-challenge.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (25 fields, 16 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| SRAM | 0x0000 | 0x100 | unused | Not used by the save; zero in every image | u8 x256 | confirmed |
| SRAM | 0x0100 | 1 | rank badge index | Rank shown on the battle menu as one of nine badge icons (default 4); moved up or down by one, clamped 0..8, after battles of one game mode | u8 0-8 | likely |
| SRAM | 0x0101 | 2 | reserved | Always zero; included in the header checksum | zero x2 | confirmed |
| SRAM | 0x0103 | 1 | header check byte | Check byte for 0x100-0x102: sum of the 3 bytes plus 0x32, low 8 bits | sum8+0x32 | confirmed |
| SRAM | 0x0104 | 0x7c | unused | Not used; zero in every image | u8 | confirmed |
| SRAM | 0x0180 | 1 | current adventure character | Character the adventure was last started with, as character number (index*2: JIN=0x00, second=0x02, third=0x04); 0xFF = no adventure started yet (first-time three-character choice is shown) | u8 (index*2, FF=none) | confirmed |
| SRAM | 0x0181 | 3 | adventure cleared flags | One bit per character (bit n of byte[n/8]): set when that character finishes the adventure (ending save path); when all regular bits are set the two secret characters (indices 16, 20) can be challenged | bitflags 21 bits | likely |
| SRAM | 0x0184 | 1 | unused byte | Always zero; no code reads or writes it except the whole-block copies | u8 | confirmed |
| SRAM | 0x0185 | 3 | characters available | One bit per character (bit n of byte[n/8]): characters shown in the CHARACTER SELECT grid. Set for the starting character, for opponents met in the adventure, and for the two secret characters (byte 0x187 \|= 0x11) after their event | bitflags 21 bits | confirmed |
| SRAM | 0x0188 | 21 | character join progress | One byte per character (index order): 0-100 progress toward that character joining; 100 = playable. The starting character is set to 100; beating listed opponents adds 50 or 100 from a per-player ROM table (3 opponent/amount pairs at f000:3e0e + player*6) | u8 x21 0-100 | likely |
| SRAM | 0x019D | 1 | adventure check byte | Check byte for 0x180-0x19C: sum of the 29 bytes plus 0x32, low 8 bits | sum8+0x32 | confirmed |
| SRAM | 0x019E | 0x62 | unused | Not used; zero in every image | u8 | confirmed |
| SRAM | 0x0200+n*0x22+0x00 | 1 | character record: stage | Record n (n = character index 0-20; 21 records of 0x22 bytes). Stage number minus 1; shown as STAGE value+1 (STAGE 01 = 0). 10 stars advance it by one; reaching 8 earns the extra route | u8 (stage-1) | confirmed |
| SRAM | 0x0200+n*0x22+0x01 | 1 | character record: stars | Star count toward the next stage: 10 stars are traded for +1 stage. Shown as a raw 2-digit number next to STAGE (03 observed mid-stage) | u8 | confirmed |
| SRAM | 0x0200+n*0x22+0x02 | 4 | character record: battle deck | Four card numbers forming the battle deck (new record: 1,2,3,4); the deck screen lists 4 slots | u8 x4 (card numbers) | likely |
| SRAM | 0x0200+n*0x22+0x06 | 15 | character record: card counts | How many of each of 15 card types the character owns (new record: 0,2,2,2,2,0...). +1 per card won up to 15; a quarter of each is lost when the stage counter runs out (types 1-4 kept at >=1 when the total is below 4). Types 12-14 are special cards used as owned/not-owned flags | u8 x15 | likely |
| SRAM | 0x0200+n*0x22+0x15 | 2 | character record: 2-card combo | Card numbers of the 2-card combo (new record: 1,1) | u8 x2 | likely |
| SRAM | 0x0200+n*0x22+0x17 | 3 | character record: 3-card combo | Card numbers of the 3-card combo (new record: 1,1,1) | u8 x3 | likely |
| SRAM | 0x0200+n*0x22+0x1A | 4 | character record: 4-card combo | Card numbers of the 4-card combo (new record: 1,1,1,1) | u8 x4 | likely |
| SRAM | 0x0200+n*0x22+0x1E | 1 | character record: adventure flags | bit0 = adventure finished with this character (set at the ending, clears bit1); bit1 = on the extra route (areas 0x19-0x1D, map set 5); bit2 = extra route earned (set when stage reaches 8; converted to bit1 with area forced to 0x18 at the next stage goal) | bitflags | likely |
| SRAM | 0x0200+n*0x22+0x1F | 1 | character record: next map area | Map area of the next stage (0x00-0x1D; area/5 = map set, set 5 = extra route). 0xFF = never played. First set from a per-character ROM table (7a31), then +1 per stage goal with wrap | u8 (FF=never played) | confirmed |
| SRAM | 0x0200+n*0x22+0x20 | 1 | character record: level | Character level minus 1 (shown as Lv value+1); +1 per stage goal up to 0x62 (Lv 99) | u8 (level-1) | confirmed |
| SRAM | 0x0200+n*0x22+0x21 | 1 | character record: check byte | Check byte for the record's 0x21 data bytes: sum plus 0x32, low 8 bits (new record 0x4C; after start 0x52/0x4D/0x57 for the three choices) | sum8+0x32 | confirmed |
| SRAM | 0x04CA | 0x1B36 | unused | Rest of the 8 KB save memory; zero in every image | u8 | confirmed |
| built-in EEPROM | 0x0000 | 0x80 | not used by the game | The console's internal memory is identical in every state; the game does not save there | - | confirmed |

## Saved fields (3)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 1000:0100 | 4 | sram_options_block | code f000:9aea,f000:9ce2,f000:9b60; value 4 in all images | f000:9aea,f000:9ce2 |
| 1000:0180 | 0x1e | sram_adventure_block | code f000:7a06,f000:9c92,f000:9ad1,f000:84a1,f000:7cd6,f000:9d00; diffs on all three choices | f000:7a06,f000:9c92,f000:9ad1,f000:84a1,f000:7cd6,f000:9d00 |
| 1000:0200 | 0x2ca | sram_char_records | code f000:9c30,f000:9a7d,f000:7a31,f000:9b22; all-choices diffs | f000:9c30,f000:9a7d,f000:7a31,f000:9d00 |

## Game code that changes saved values (46)

| Address | Name | Updates |
|---|---|---|
| f000:9a70 | sum8_check | - |
| f000:9a7d | init_char_record | sram_char_records |
| f000:9ad1 | init_adventure_block | sram_adventure_block |
| f000:9aea | init_options_block | sram_options_block |
| f000:9b03 | format_all | sram_char_records, sram_adventure_block, sram_options_block |
| f000:9b22 | record_addr | - |
| f000:9b36 | check_char_record | sram_char_records |
| f000:9b49 | char_bit | - |
| f000:9b60 | validate_all | sram_char_records, sram_adventure_block, sram_options_block |
| f000:9ba5 | load_char_record | cur_char_record, cur_char_flags, cur_char_map_area, cur_char_level |
| f000:9c77 | load_adventure_block | adv_reserved, chars_available_bits, char_join_progress |
| f000:9c30 | save_char_record | sram_char_records |
| f000:9bdf | advance_area_level | sram_char_records |
| f000:9c92 | save_adventure_block | sram_adventure_block |
| f000:7a06 | save_current_char | sram_adventure_block |
| f000:7a1d | start_area_lookup | - |
| f000:7a31 | first_play_start_area | sram_char_records |
| f000:7a64 | adventure_choose_char | adv_char_id |
| f000:84a1 | adventure_new_char | sram_adventure_block |
| f000:7c6e | mark_available | chars_available_bits |
| f000:7cd6 | secret_pair_unlock | sram_adventure_block |
| f000:9cd0 | clamp_step | - |
| f000:9ce2 | options_step | sram_options_block |
| f000:9d00 | fill_all_unlocked | sram_adventure_block, sram_char_records |
| f000:25b3 | card_won | cur_card_counts |
| f000:85ec | timeout_card_loss | cur_card_counts |
| f000:4968 | join_progress_add | char_join_progress |
| f000:34e8 | join_table_row | - |
| f000:9f7c | stars_carry | cur_stage_minus1, cur_stars, cur_char_flags |
| f000:1ee2 | draw_stage_stars | - |
| f000:1f32 | draw_level | - |
| f000:1cfa | load_map | cur_map_set |
| f000:ac17 | secret_challenge | adv_opponent_id |
| f000:ac45 | secret_available_test | adv_opponent_id |
| f000:80a4 | adventure_entry | - |
| f000:715e | select_init | grid state |
| f000:7263 | rank_icons | - |
| f000:6920 | battle_result_rank | sram_options_block |
| f000:8edf | draw_deck_combos | - |
| f000:8a4c | special_cards_mask | - |
| f000:27a6 | stage_goal_save | sram_char_records, sram_adventure_block |
| f000:861c | timeout_save | sram_char_records, sram_adventure_block |
| f000:8ff3 | card_screen_exit_save | sram_char_records |
| f000:a18a | ending_save | sram_char_records, sram_adventure_block |
| f000:4d4d | char_param | - |
| f000:81a6 | data_reset_format | sram (all) |
