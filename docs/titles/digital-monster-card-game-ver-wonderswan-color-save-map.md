---
id: digital-monster-card-game-ver-wonderswan-color-save-map
title: "Digital Monster Card Game Ver. WonderSwan Color — Save map"
sidebar_label: "Save map"
slug: /titles/digital-monster-card-game-ver-wonderswan-color-save-map
---

# Digital Monster Card Game Ver. WonderSwan Color: save map

Part of [Digital Monster Card Game Ver. WonderSwan Color](/titles/digital-monster-card-game-ver-wonderswan-color#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digital-monster-card-game-ver-wonderswan-color/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digital-monster-card-game-ver-wonderswan-color/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/digital-monster-card-game-ver-wonderswan-color/digital-monster-card-game-ver-wonderswan-color.eeprom), [console's built-in EEPROM (2,048 bytes)](/saves/digital-monster-card-game-ver-wonderswan-color/digital-monster-card-game-ver-wonderswan-color.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: story_chapter (field 23), 0 to 1, only with a later build (not released yet). Give it as `--value` `1`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (37 fields, 9 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0x000 | 2 | magic | Game ID word 0x1452 (bytes 52 14). If missing at power-on the game writes it, shows a new-cartridge screen and builds a fresh file | u16le | confirmed |
| cartridge EEPROM | 0x002 | 2 | stamp lo | Low word of a 3-byte battle/session stamp kept in RAM; compared against a table value and stored on change by the post-battle routine, then word 1 is rewritten | u16le | likely |
| cartridge EEPROM | 0x004 | 1 | change counter | Counter (RAM 0xD133) bumped each time the stamp above changes; read while drawing the profile screen | u8 | likely |
| cartridge EEPROM | 0x005 | 1 | stamp hi | Third byte of the battle/session stamp (RAM 0xD132, high byte of word 2) | u8 | likely |
| cartridge EEPROM | 0x006 | 32 | card found flags | One bit per card number (bit 0 of first byte = card 0, never set); set the first time a card is obtained. Feeds the card gallery | bitflags LSB first | confirmed |
| cartridge EEPROM | 0x026 | 256 | card counts | Copies owned per card number, one byte each; card 0 unused; capped at 9 | u8 x256 | confirmed |
| cartridge EEPROM | 0x126 | 1 | deck1 pad0 | First byte of deck slot 1; always 0, never read or cleared by name/state code (copied blindly with the slot) | u8 | likely |
| cartridge EEPROM | 0x127 | 1 | deck1 state | Deck slot 1 state: 0 = empty, 2 = the deck used for Story Mode battles | u8 | likely |
| cartridge EEPROM | 0x128 | 20 | deck1 name | Deck name, up to 10 game-internal 16-bit codes, zero-padded. Starter deck holds 89 79 73 7e = Guilmon; shown as Guilmon Deck | u16le x10 game charset | likely |
| cartridge EEPROM | 0x13c | 30 | deck1 cards | The 30 cards of deck slot 1 as card numbers (same numbering as card_counts) | u8 x30 | confirmed |
| cartridge EEPROM | 0x15a | 364 | decks2 8 | Deck slots 2-8, same 52-byte layout as slot 1; all empty in every save | 7 x 52-byte record | likely |
| cartridge EEPROM | 0x2c6 | 1 | option toggle | A settings toggle (copy of live RAM 0xD081) saved from menus; checked by display code. 0 in all saves; never reloaded into RAM at boot | u8 | likely |
| cartridge EEPROM | 0x2c7 | 1 | unused 2c7 | High byte of word 0x163, preserved untouched when the toggle is written | - | likely |
| cartridge EEPROM | 0x2c8 | 12 | menu work list | Six 16-bit entries, 0xFFFF = empty. First two became 1 when the name-entry screen was confirmed; a story command copies all six into a work buffer | u16le x6 | guessed |
| cartridge EEPROM | 0x2d4 | 1 | story started | 0 = Story Mode not started (plays the first-time introduction); 1 = started (continues, shows profile) | u8 | confirmed |
| cartridge EEPROM | 0x2d5 | 1 | unk d40b | Unknown; read only by the profile/data packer, written only by the link-data setter; 0 in all saves | u8 | guessed |
| cartridge EEPROM | 0x2d6 | 2 | story resume point | Story script resume position: saved as story_position+2 by story command 0x0f, restored by command 0x1c; new value at every save | u16le | likely |
| cartridge EEPROM | 0x2d8 | 26 | wins per opponent | Wins per opponent, one byte each (saturating at 255); profile totals and per-opponent rows come from this table plus losses | u8 x26 | likely |
| cartridge EEPROM | 0x2f2 | 26 | losses per opponent | Losses per opponent, one byte each (saturating at 255) | u8 x26 | likely |
| cartridge EEPROM | 0x30c | 24 | opponent unlocked | Per-opponent availability, 1 = available; first entry set when entering the Story menu | u8 x24 | likely |
| cartridge EEPROM | 0x324 | 1 | story event pending | One-shot flag set when a story begins, cleared after the pending event runs; 0 in all saves | u8 | likely |
| cartridge EEPROM | 0x325 | 4 | story gate flags | Four story state bytes, ff ff fe fe once a story runs | u8 x4 | likely |
| cartridge EEPROM | 0x329 | 2 | story position | Story script cursor; advanced by the script reader; new value at every save | u16le | confirmed |
| cartridge EEPROM | 0x32b | 1 | story chapter | Story chapter 0-4, picked by story branches and used to draw the profile | u8 | likely |
| cartridge EEPROM | 0x32c | 8 | link words | Four 16-bit values, always 0; touched only by the link-data setter/sender pair | u16le x4 | guessed |
| cartridge EEPROM | 0x334 | 1 | story selector | Story/opponent selector: lookup value +1 at story begin; used as index in result code | u8 | likely |
| cartridge EEPROM | 0x335 | 3 | unk 0x335 | Unknown, 0 in all saves | - | guessed |
| cartridge EEPROM | 0x338 | 1 | story mode step | Story step: 2 = fresh story, 0 = continue, 1/0x63 = post-battle resets; decides what save-and-battle does | u8 | confirmed |
| cartridge EEPROM | 0x339 | 1 | battle outcome saved | Saved value of the live battle-outcome flag (1 selects the wins table for the post-battle increment); 0 at every save | u8 | likely |
| cartridge EEPROM | 0x33a | 1 | battle setup a | Battle set-up value from story commands (1/3/4); seen 3, 4 | u8 | guessed |
| cartridge EEPROM | 0x33b | 1 | battle flag 0x33b | Unknown battle flag, 0 in all saves; zeroed in post-battle code | u8 | guessed |
| cartridge EEPROM | 0x33c | 1 | battle setup b | Battle set-up value from story commands (3/4) and give-card (=6); seen 5, 3 | u8 | guessed |
| cartridge EEPROM | 0x33d | 3 | unk 0x33d | Unknown, 0 in all saves | - | guessed |
| cartridge EEPROM | 0x340 | 2 | end marker | Completion word 0x0710. Cleared first and written last when a new file is built; a wrong value with a right magic word shows the corrupt-data screen | u16le | confirmed |
| cartridge EEPROM | 0x342 | 1206 | unused | No readers or writers; zero in all saves | - | likely |
| cartridge EEPROM | 0x7f8 | 8 | extra words | Four words for an auxiliary check (expects nonzero, 0x141, 0x237, 0x37); zero in all saves and the in-game writers store 0, so the feature is dormant | u16le x4 | guessed |
| built-in EEPROM | 0x000 | 2048 | not used | The game never writes the console's own memory; all 185 copies byte-identical | - | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (46)

| Address | Name | Updates |
|---|---|---|
| 5000:0359 | eeprom_enable | EEPROM control latch |
| 5000:03b5 | eeprom_read_word | DX = word |
| 5000:045b | eeprom_write_word | EEPROM word BX |
| 8000:edba | save_word_retry | EEPROM word BX |
| 8000:eddb | load_word_retry | DX = word,  0 on failure |
| 8000:ed88 | save_card_flags | words 3..18 (file 0x006) |
| 8000:ed56 | save_card_counts | words 0x13..0x92 (file 0x026) |
| 8000:ed10 | save_deck_slot | words 0x93+0x1a*AL (slot AL) |
| 8000:ecca | load_deck_slot | RAM 0xD254+0x34*AL |
| 8000:ec3d | save_deck_states | first word of each deck slot |
| 8000:ec74 | save_opt_toggle | word 0x163 low byte (file 0x2c6) |
| 8000:ec97 | save_story_block | words 0x16a..0x19f (file 0x2d4) |
| 8000:ec1a | save_started_hi_dead | (DEAD,  no callers) would write file 0x2d5 |
| 8000:edff | new_save_file | whole image + RAM defaults |
| 8000:ef96 | ensure_save_reload_decks | D130-D133 + decks (or rebuild) |
| 8000:f21e | add_card_copy | counts[n]+1 max 9 |
| 8000:f237 | remove_card_copy | counts[n]-1 if >0 |
| 8000:f250 | test_card_found | AH = found? |
| 8000:f2b6 | set_card_found | flag bit n |
| 8000:81e4 | story_give_card | counts+flags saved,  D472=6 |
| 8000:f357 | debug_unlock_all | (unreachable) counts=6,  flags,  opp=1 |
| 8000:7e50 | story_begin | D46E/D45A/D45F/D45B-E/D46A |
| 8000:9f08 | save_and_battle_dispatch | story block saved or menu paths |
| 8000:0cc0-block | battle_tally | D40E or D428 ++ (saturating),  session ctrs |
| 8000:d8c0-block | save_stamp_words | words 1-2; D133++ on change |
| c000:1c32 | load_save | RAM 0xD130-0xD475 |
| c000:1e0a | load_save_alt | same as c000:1c32 |
| c000:1b97 | boot_erase_check | word 0 = 0 (erase) on button combo |
| c000:1dc6 | boot_rebuild_msg | message screen,  then new file |
| 8000:7073 | draw_profile | profile screen + totals |
| 8000:7b9d | draw_opp_record | one opponent row: battles/wins/losses |
| 8000:6e45 | story_menu_branch | story menu: profile or intro |
| 8000:aee3 | event_dispatch | event/menu flow incl D40A check |
| 8000:7ebe | story_cmd_exec | story commands incl saves/battle setup |
| 8000:81b8 | story_read_byte | AL = script byte; D45F++ |
| 8000:ebe5 | build_free_counts | RAM 0xC666 free-counts |
| 8000:f337 | get_deck_state | CL/AL = deck state |
| 8000:7b62 | chapter_dispatch | chapter handler jump |
| 8000:6d70 | story_menu_enter | D442[0]=1 + menu |
| 9000:1b97 | check_extra_words | AL = 1/0/0xff |
| 9000:1b40 | write_extra_word | word 0x3fc |
| 9000:1b73 | read_extra_word | AX = word |
| 8000:88ab | link_sum_collection | D003 = owned sum over 211 cards |
| 8000:8c1f | link_set_wins | D40E[B]=CL |
| 8000:8c37 | link_set_losses | D428[B]=CL |
| 8000:8872 | link_get_battles | AX = D40E[B]+D428[B] |
