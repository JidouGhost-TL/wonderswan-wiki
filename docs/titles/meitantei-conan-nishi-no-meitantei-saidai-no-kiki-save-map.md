---
id: meitantei-conan-nishi-no-meitantei-saidai-no-kiki-save-map
title: "Meitantei Conan: Nishi no Meitantei Saidai no Kiki!? — Save map"
sidebar_label: "Save map"
slug: /titles/meitantei-conan-nishi-no-meitantei-saidai-no-kiki-save-map
---

# Meitantei Conan: Nishi no Meitantei Saidai no Kiki!?: save map

Part of [Meitantei Conan: Nishi no Meitantei Saidai no Kiki!?](/titles/meitantei-conan-nishi-no-meitantei-saidai-no-kiki#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/meitantei-conan-nishi-no-meitantei-saidai-no-kiki/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/meitantei-conan-nishi-no-meitantei-saidai-no-kiki/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/meitantei-conan-nishi-no-meitantei-saidai-no-kiki/meitantei-conan-nishi-no-meitantei-saidai-no-kiki.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: progress (field 24), 0 to 2, only with a later build (not released yet). Give it as `--value` `2`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (33 fields, 16 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 140 | received record | Data exchange receive buffer: the other player's profile record arrives here over the link cable (same 140-byte layout as the player profile below), then is copied into a friend slot. All zero until an exchange is done | record (see player profile layout) | likely |
| cartridge SRAM | 0x008c | 3444 | unused 0 | Not used; zero in every state | zero | confirmed |
| cartridge SRAM | 0x0e00 | 4480 | cast table | Cast list of the Conan notebook: 32 people records of 140 bytes (same layout as the player profile). Filled from a fixed table in the game data when the profile is registered or the notebook is reset; when a case starts, some roles of that case can be replaced by a friend received by data exchange | 32 x record | confirmed |
| cartridge SRAM | 0x0e00 | 2 | cast header | Per cast record (+0x00): number of the case (scenario) in which this person appears; 0xFFFF = empty | u16le | likely |
| cartridge SRAM | 0x1f80 | 128 | unused 1 | Not used; zero in every state | zero | confirmed |
| cartridge SRAM | 0x2000 | 2800 | friend slots | 20 friend records of 140 bytes received by data exchange (same layout as the player profile). Empty slots are all 0xFF | 20 x record | likely |
| cartridge SRAM | 0x2000 | 2 | friend header | Per friend record (+0x00): 0xFFFF = empty; 0xFFFE = present but not yet cast; otherwise low byte = case number the friend is cast into, high byte = cast role number + 1 | u8+u8 | likely |
| cartridge SRAM | 0x2af0 | 2 | profile header | Player profile present marker: 0xFFFE = registered, 0xFFFF = none. Checked at power-on; with 0xFFFF the game starts the first-run registration | u16le | confirmed |
| cartridge SRAM | 0x2af2 | 10 | profile family name | Player name, first part (5 characters) | 5 x u16le character code (0xFFFF = blank) | confirmed |
| cartridge SRAM | 0x2afc | 10 | profile given name | Player name, second part (5 characters) | 5 x u16le character code (0xFFFF = blank) | confirmed |
| cartridge SRAM | 0x2b06 | 4 | profile birth day | Birthday: day of month as two digits (tens, ones); a one-digit day is stored as the digit then 0xFFFF | 2 x u16le digit 0-9 | confirmed |
| cartridge SRAM | 0x2b0a | 4 | profile birth month | Birthday: month as two digits (tens, ones) | 2 x u16le digit 0-9 | confirmed |
| cartridge SRAM | 0x2b0e | 2 | profile blood type | Blood type: 0x00BB = O; 0x00AD = A, 0x00AE = B, 0x00E0 = AB | u16le character code | likely |
| cartridge SRAM | 0x2b10 | 2 | profile gender | Gender: low byte 0xDD = male, 0xDE = female; bit 15 (0x8000) marks a registered person (own profile or exchanged friend) vs a built-in cast entry | u16le (code + flag bit) | confirmed |
| cartridge SRAM | 0x2b12 | 26 | profile phone | Phone number field (13 characters) | 13 x u16le character code (0xFFFF = blank) | confirmed |
| cartridge SRAM | 0x2b2c | 16 | profile memo 1 | Profile free text line 1 (8 characters); empty in the verified save | 8 x u16le character code (0xFFFF = blank) | likely |
| cartridge SRAM | 0x2b3c | 16 | profile memo 2 | Profile free text line 2 (8 characters); empty in the verified save | 8 x u16le character code (0xFFFF = blank) | likely |
| cartridge SRAM | 0x2b4c | 16 | profile memo 3 | Profile free text line 3 (8 characters); empty in the verified save | 8 x u16le character code (0xFFFF = blank) | likely |
| cartridge SRAM | 0x2b5c | 16 | profile memo 4 | Profile free text line 4 (8 characters); empty in the verified save | 8 x u16le character code (0xFFFF = blank) | likely |
| cartridge SRAM | 0x2b6c | 16 | profile memo 5 | Profile free text line 5 (8 characters); empty in the verified save. At power-on with a certain button held, this line is compared with fixed codes 60 8E 80 4B C7 6D 7A 2F in the game data and, if equal, a hidden scenario select opens | 8 x u16le character code (0xFFFF = blank) | likely |
| cartridge SRAM | 0x2b7c | 13444 | unused 2 | Not used; zero in every state | zero | confirmed |
| cartridge SRAM | 0x6000 | 768 | suspend ram | Suspended game: copy of the game's working memory (internal RAM 0x0100-0x03FF) saved when a case is interrupted, restored on resume | raw RAM image | likely |
| cartridge SRAM | 0x6300 | 137 | unused 3 | Not used (zero; cleared with the system block) | zero | confirmed |
| cartridge SRAM | 0x6389 | 5 | chapter best rank | Best rank for each of 5 chapters (case groups): 4 = A, 3 = B, 2 = C, 1 = D, 0 = E; 0xFF = not cleared | 5 x u8 | likely |
| cartridge SRAM | 0x638e | 2 | progress | Story progress: highest chapter level reached, controls which chapters can be chosen; reset to at most 2 when the notebook is reset | u16le | likely |
| cartridge SRAM | 0x6390 | 29 | case rank | Rank of each of 29 cases (scenarios 0-28): 0-4 (E..A), computed from a mistake/penalty count when the case ends | 29 x u8 | likely |
| cartridge SRAM | 0x63ad | 3 | unused 4 | Not used | zero | confirmed |
| cartridge SRAM | 0x63b0 | 37 | picture flags | Picture collection: one byte per picture (37), 1 = seen/unlocked; locked pictures show a placeholder | 37 x u8 (0/1) | likely |
| cartridge SRAM | 0x63d5 | 11 | unused 5 | Not used | zero | confirmed |
| cartridge SRAM | 0x63e0 | 16 | magic | Fixed text "WONDERSWANCONAN2" marking the save memory as initialised; checked at power-on (together with the profile marker) | ASCII | confirmed |
| cartridge SRAM | 0x63f0 | 16 | suspend marker | Suspended game marker: the same "WONDERSWANCONAN2" text is written here with the suspended game copy; cleared once the game resumes or the notebook is reset | ASCII / 0 | likely |
| cartridge SRAM | 0x6400 | 42 | sticker board | Board of an extra mode: 7 x 6 cells, each holds an item number placed by the player, 0xFF = empty | 42 x u8 | likely |
| cartridge SRAM | 0x642a | 7126 | unused 6 | Not used; filled with 0xFF at first start | 0xFF | confirmed |

## Saved fields (12)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 1000:2af0-2b7b | 140 | sv_profile | diff on registration confirm; code 2000:98ec | 2000:98ec |
| 1000:2000-2aef | 2800 | sv_friends | code 2000:6b14,2000:964e | 2000:6b14,2000:964e,2000:98ec,2000:5704,2000:5917,2000:57fd,2000:b46a |
| 1000:0e00-1f7f | 4480 | sv_cast | diff; recomputed equality with ROM | 2000:57ab,2000:5862 |
| 1000:0000-008b | 140 | sv_recv_buf | code 2000:6c90 | 2000:6c90 |
| 1000:6000-62ff | 768 | sv_suspend | code 2000:6726,2000:c615 | 2000:6726,2000:c615 |
| 1000:6389 | 5 | sv_chapter_rank | code 2000:01f0; diff | 2000:01f0,2000:76bb |
| 1000:638e | 2 | sv_progress | code 2000:0677,2000:01f0,2000:57b0 | 2000:0677,2000:01f0,2000:57b0 |
| 1000:6390 | 29 | sv_case_rank | code 2000:025a | 2000:025a |
| 1000:63b0 | 37 | sv_pictures | diff flag0 0->1; code 2000:33dd | 2000:33dd,2000:349f |
| 1000:63e0 | 16 | sv_magic | boot read 2000:0340 | 2000:76cf,2000:8202 |
| 1000:63f0 | 16 | sv_suspend_marker | boot read 2000:6724 | 2000:6743,2000:c635,2000:01dd,2000:57bf |
| 1000:6400 | 42 | sv_board | code 2000:e5b4 | 2000:e5d1,2000:e67f,2000:b486 |

## Game code that changes saved values (29)

| Address | Name | Updates |
|---|---|---|
| 2000:032b | boot_save_check | - |
| 2000:03fa | boot_secret_memo_check | - |
| 2000:00bc | boot_button_combos | - |
| 2000:769e | first_run_registration | SRAM 2000-2b7b, 6400-7fff (via 2000:b46a); 6000-63ff zero; 6389-638d FF; 63e0 magic; cast table |
| 2000:b46a | format_friends_and_board | SRAM 2000-2b7b = FF,  6400-7fff = FF |
| 2000:81f0 | registration_entry | 02ef=0x14,  then SRAM 6000-63ff zero,  63e0 magic (2000:8202) |
| 2000:9c59 | registration_confirm_handler | record_store call when cursor on とうろく |
| 2000:98ec | record_store | SRAM 2000+slot*0x8c (slot 0x14 = 2af0) |
| 2000:9816 | record_load | editor RAM 02a9-02ed |
| 2000:9a22 | store_two_digits | 2 words |
| 2000:57ab | notebook_reset | SRAM 638e cap 2,  63f0=0,  0e00-1f7f from ROM 0x1e7dc,  friend headers -> FFFE |
| 2000:5839 | cast_case | SRAM 0e00 records of current case; friend +1 role byte |
| 2000:5704 | assign_friend_cases | friend headers FFFE -> random case |
| 2000:6b0a | exchange_store | SRAM 2000+si (friend slot),  sets bit 15 of +0x20 |
| 2000:6c90 | exchange_receive | SRAM 0000-008b |
| 2000:6c21 | exchange_send | - |
| 2000:01f0 | chapter_rank_update | SRAM 6389+chapter (max),  638e |
| 2000:022b | case_rank_store | SRAM 6390+case |
| 2000:026b | rank_compute | - |
| 2000:7b94 | chapter_rank_average | - |
| 2000:0677 | progress_update | SRAM 638e |
| 2000:33c8 | picture_unlock | SRAM 63b0+n = 1 |
| 2000:349f | picture_unlock_2 | SRAM 63b0+n = 1 |
| 2000:6726 | suspend_save | SRAM 6000-62ff,  63f0 text |
| 2000:c615 | suspend_save_extra | SRAM 6000-62ff,  63f0 text |
| 2000:674d | suspend_restore | RAM 0100-03ff |
| 2000:e5b4 | board_place | SRAM 6400+cell |
| 2000:5d5e | reset_notebook_action | notebook_reset only |
| 2000:5da4 | erase_all_data_action | notebook_reset + zero 6000-63ff + format |
