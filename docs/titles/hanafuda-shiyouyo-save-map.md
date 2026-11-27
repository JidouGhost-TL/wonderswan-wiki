---
id: hanafuda-shiyouyo-save-map
title: "Hanafuda Shiyouyo — Save map"
sidebar_label: "Save map"
slug: /titles/hanafuda-shiyouyo-save-map
---

# Hanafuda Shiyouyo: save map

Part of [Hanafuda Shiyouyo](/titles/hanafuda-shiyouyo#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/hanafuda-shiyouyo/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/hanafuda-shiyouyo/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/hanafuda-shiyouyo/hanafuda-shiyouyo.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


**Two koi-koi settings:** The one-byte match-length setting at cartridge SRAM offset 0x415d and viewing-bonus setting at 0x415e each accept menu choices 0, 1 and 2. Ordinary menu input, saving and a fresh start restored those choices into working SRAM offsets 0x19cb and 0x19cc. The viewing-bonus choices select 3 points, 5 points or no bonus; flower-viewing sake was observed adding 3 or 5 points to the computer opponent's monthly and cumulative scores.
These checks do not establish complete match endings or year rollover. Unknown raw setting values remain unknown; they should be preserved when editing rather than silently replaced with a menu choice.

**Checksum validity and dealer values:** A correct checksum does not guarantee a usable dealer value. Both game modes were tested with dealer bytes 0, 1, 2, 3, 127, 128, 254 and 255. With the selected block's checksum repaired, all eight tested bytes in each mode passed validation and were copied unchanged into working SRAM. Two-player koi-koi samples with 0 or 1 and three-player hana-awase samples with 0, 1 or 2 showed dealt card layouts. Several other tested values produced partial, displaced or missing cards.
The hana-awase starting image was prepared. These finite tests do not cover all 256 byte values or identify the cause of the abnormal displays; passing the checksum is separate from normal gameplay validity.

**The two saves are checked separately:** In matched tests with dealer value 1, leaving the selected block's checksum stale prevented that block from loading. In a prepared image containing both game saves, a stale hana-awase checksum left the intact koi-koi save available, and it loaded.
This checks the separate blocks in these prepared samples. It does not establish how a new hana-awase save is created.

## Save layout (55 fields, 26 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 16720 | work and scratch | Everything below the save area is the game's working memory (the game runs out of cartridge SRAM); none of it is read back at power-on before being rewritten | - | confirmed |
| cartridge SRAM | 0x4150 | 13 | koikoi signature | Koi-koi save present marker, the text ALREADYSAVED followed by a zero byte | ascii | confirmed |
| cartridge SRAM | 0x415d | 1 | koikoi match length | Match length setting: 0 = half match 半どん (6 months), 1 = full 12回戦 (12 months), 2 = endless 無制限 (months wrap, years counted) | u8 | confirmed |
| cartridge SRAM | 0x415e | 1 | koikoi moon viewing rule | 月見・花見 moon/blossom viewing bonus: 0 = 3文, 1 = 5文, 2 = なし (none) | u8 | confirmed |
| cartridge SRAM | 0x415f | 1 | koikoi dealer draw rule | 親けん draw to decide the first dealer: 0 = あり, 1 = なし | u8 | confirmed |
| cartridge SRAM | 0x4160 | 2 | koikoi player order | Per-seat player index, a swapped pair (00 01 in all saves) | u8 x2 | likely |
| cartridge SRAM | 0x4162 | 1 | unused | Always 0; referenced by no instruction | u8 | confirmed |
| cartridge SRAM | 0x4163 | 2 | koikoi character ids | Character ids: player is always 0, computer opponent is 1-4 picked randomly at match start | u8 x2 | confirmed |
| cartridge SRAM | 0x4165 | 1 | unused | Always 0; referenced by no instruction | u8 | confirmed |
| cartridge SRAM | 0x4166 | 4 | koikoi random seed | Random number generator state when the month ended; restored on continue so the next month is dealt from it | u32le | confirmed |
| cartridge SRAM | 0x416a | 16 | koikoi hands | Cards in the two players' hands at the end of the last month (8 slots each, card number 00-2f, ff = empty); left over, cleared when the next month is dealt | u8 x16 card ids | likely |
| cartridge SRAM | 0x417a | 1 | unused | Always 0; referenced by no instruction | u8 | confirmed |
| cartridge SRAM | 0x417b | 1 | koikoi round flag | Per-month flag (0/1), cleared at month start | u8 | likely |
| cartridge SRAM | 0x417c | 96 | koikoi captured cards | Cards each player captured in the last month (two lists of 48, card ids, ff = empty); left over, cleared at month start | u8 x96 card ids | likely |
| cartridge SRAM | 0x41dc | 24 | koikoi month scores p1 | Points the player won in each month of the current match/year (12 entries) | s16le x12 | confirmed |
| cartridge SRAM | 0x41f4 | 24 | koikoi month scores p2 | Points the computer won in each month (12 entries) | s16le x12 | confirmed |
| cartridge SRAM | 0x420c | 2 | koikoi total p1 | Player's running total score, capped at 9999 | u16le | confirmed |
| cartridge SRAM | 0x420e | 2 | koikoi total p2 | Computer's running total score, capped at 9999 | u16le | confirmed |
| cartridge SRAM | 0x4210 | 1 | koikoi draw index | Draw pile position reached in the last month (0-48) | u8 | likely |
| cartridge SRAM | 0x4211 | 16 | koikoi table cards | Cards on the table at the end of the last month (16 slots, ff = empty); left over, cleared at month start | u8 x16 card ids | likely |
| cartridge SRAM | 0x4221 | 48 | koikoi draw pile | Shuffled order of the 48 cards for the last month; left over, cleared at month start | u8 x48 card ids | likely |
| cartridge SRAM | 0x4251 | 1 | koikoi dealer | Dealer for the next month: 0 = player, 1 = computer | u8 | confirmed |
| cartridge SRAM | 0x4252 | 1 | koikoi last winner | Who took the last month: 0 = player, 1 = computer (doubles as the current-turn player mid-month) | u8 | confirmed |
| cartridge SRAM | 0x4253 | 1 | koikoi month | Number of months finished in the current match/year (the next month to play, 0-based) | u8 | confirmed |
| cartridge SRAM | 0x4254 | 2 | koikoi year | Year counter for endless play, starts at 1, +1 each 12 months, capped at 9999 | u16le | confirmed |
| cartridge SRAM | 0x4256 | 48 | koikoi card marks | 48 per-card bytes cleared to 0 at month start; never observed nonzero | u8 x48 | likely |
| cartridge SRAM | 0x4286 | 2 | koikoi round pair | Two bytes cleared at month start; never observed nonzero | u8 x2 | likely |
| cartridge SRAM | 0x4288 | 1 | koikoi end flag | Flag set while the month's scoring runs, cleared at month start | u8 | confirmed |
| cartridge SRAM | 0x4289 | 13 | hanaawase signature | Hana-awase save present marker, ALREADYSAVED and a zero byte | ascii | confirmed |
| cartridge SRAM | 0x4296 | 1 | hanaawase match length | Match length setting, same 0/1/2 meaning as koi-koi | u8 | likely |
| cartridge SRAM | 0x4297 | 1 | hanaawase rule1 | Second rule byte | u8 | likely |
| cartridge SRAM | 0x4298 | 1 | hanaawase rule2 | Third rule byte | u8 | likely |
| cartridge SRAM | 0x4299 | 3 | hanaawase player order | Per-seat player index for the 3 players | u8 x3 | likely |
| cartridge SRAM | 0x429c | 3 | hanaawase character ids | Character ids: player 0, two computer opponents as two distinct values from 1-4 | u8 x3 | likely |
| cartridge SRAM | 0x429f | 4 | hanaawase random seed | Random number generator state when the month ended; restored on continue | u32le | confirmed |
| cartridge SRAM | 0x42a3 | 14 | hanaawase table cards | Cards on the table at the end of the last month (14 slots) | u8 x14 card ids | likely |
| cartridge SRAM | 0x42b1 | 48 | hanaawase draw pile | Shuffled order of the 48 cards for the last month | u8 x48 card ids | likely |
| cartridge SRAM | 0x42e1 | 3 | hanaawase round flags | Three per-month flags, cleared at month start | u8 x3 | likely |
| cartridge SRAM | 0x42e4 | 21 | hanaawase hands | Cards in the three players' hands (7 each) | u8 x21 card ids | likely |
| cartridge SRAM | 0x42f9 | 144 | hanaawase captured cards | Cards each player captured (three lists of 48) | u8 x144 card ids | likely |
| cartridge SRAM | 0x4389 | 72 | hanaawase reserved | Cleared at match start; no instruction writes to it, so always 0 | bytes | likely |
| cartridge SRAM | 0x43d1 | 6 | hanaawase totals | Signed running total per player (3 entries), clamped to +-9999 | s16le x3 | likely |
| cartridge SRAM | 0x43d7 | 1 | hanaawase dealer | Dealer for the next month (0/1/2) | u8 | likely |
| cartridge SRAM | 0x43d8 | 1 | hanaawase turn | Current-turn player mid-month; last winner at save time (0/1/2) | u8 | likely |
| cartridge SRAM | 0x43d9 | 1 | hanaawase winner copy | Copy of the turn/winner byte | u8 | guessed |
| cartridge SRAM | 0x43da | 1 | hanaawase month | Number of months finished (wraps at 12 in endless mode; no year counter) | u8 | likely |
| cartridge SRAM | 0x43db | 1 | hanaawase draw index | Draw pile position reached in the last month | u8 | likely |
| cartridge SRAM | 0x43dc | 1 | hanaawase round flag | Per-month flag, cleared at month start | u8 | likely |
| cartridge SRAM | 0x43dd | 6 | hanaawase yaku flags | Per-player bitmask of scoring combinations made (3 words) | u16le x3 | likely |
| cartridge SRAM | 0x43e3 | 6 | hanaawase pending flags | Per-player in-progress flags, merged into the yaku bitmask then cleared | u16le x3 | likely |
| cartridge SRAM | 0x43e9 | 1 | unused | Byte between the hana-awase block and the check bytes; always 0 | u8 | confirmed |
| cartridge SRAM | 0x43ea | 1 | koikoi checksum | Check byte for 0x4150-0x4288: sum of (byte XOR its index) over the 313 bytes, low 8 bits | u8 | confirmed |
| cartridge SRAM | 0x43eb | 1 | hanaawase checksum | Check byte for 0x4289-0x43e8, same method over 352 bytes | u8 | confirmed |
| cartridge SRAM | 0x43ec | 15380 | work and scratch | Working memory again (menu state, settings screen, session flags); not read before written at power-on | - | confirmed |
| built-in EEPROM | 0x0000 | 128 | internal eeprom | Console internal EEPROM: not used by this game | - | confirmed |

## Saved fields (4)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 1004:4110 (SRAM 0x4150) | 313 | save_a_koikoi | code 8000:81cf; Mesen write trace: 318 stores in one frame from 8000:91a9/91a4/8208/820d/8226 | 8000:81cf |
| 1004:4249 (SRAM 0x4289) | 352 | save_b_hanaawase | code 8000:822d; never saved in play | 8000:822d |
| 1004:43aa (SRAM 0x43ea) | 1 | save_a_checksum | code 8000:81ab/8226; recomputed on 97 saves | 8000:81cf |
| 1004:43ab (SRAM 0x43eb) | 1 | save_b_checksum | code 8000:81ab/8284; formula shared, B never saved | 8000:822d |

## Game code that changes saved values (27)

| Address | Name | Updates |
|---|---|---|
| 8000:81cf | save_koikoi_block | save_a_*, save_a_checksum |
| 8000:822d | save_hanaawase_block | save_b_*, save_b_checksum |
| 8000:81ab | save_checksum_xor_index | - |
| 8000:828b | save_koikoi_valid | - |
| 8000:82e0 | save_hanaawase_valid | - |
| 8000:8335 | load_koikoi_block | koikoi_match_state, session_flags |
| 8000:8376 | load_hanaawase_block | hanaawase_match_state, session_flags |
| 8000:817b | clear_koikoi_block | save_a_* (block only,  not check) |
| 8000:8193 | clear_hanaawase_block | save_b_* (block only,  not check) |
| 8000:8164 | clear_session_flags | session_flags |
| 8000:9183 | memcpy_far | dst |
| 8000:91b0 | memset_far | dst |
| 8000:90bf | rng_get_state | - |
| 8000:90ce | rng_set_state | rng_state |
| 8000:90e7 | rng_next | rng_state |
| b000:9754 | koikoi_month_end | month, dealer, year(+save unless 4107) |
| b000:21b8 | koikoi_match_init | month scores, totals, winner, year, dealer, month |
| b000:2224 | koikoi_month_init | card areas cleared; rng restored on continue |
| b000:a332 | match_result_erase | save_a_* (erase when countdown &lt; 0) |
| a000:9b4d | hanaawase_month_end | month, dealer(+save unless 4107) |
| a000:20f3 | hanaawase_match_init | reserved, totals, dealer, turn, month |
| a000:2153 | hanaawase_month_init | card/flag areas cleared; rng restored on continue |
| 8000:2ba1 | title_menu_build | title_save_mask |
| 8000:606c | continue_dispatch | mode + load_* |
| 8000:60e8 | match_setup_chars | char_staging -> char_ids |
| 8000:4a59 | settings_apply | koikoi_rules (hana: 8000:5ce0) |
| 8000:6e17 | dealer_order_setup | player_order |
