---
id: final-fantasy-save-map
title: "Final Fantasy — Save map"
sidebar_label: "Save map"
slug: /titles/final-fantasy-save-map
---

# Final Fantasy: save map

Part of [Final Fantasy](/titles/final-fantasy#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/final-fantasy/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/final-fantasy/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/final-fantasy/final-fantasy.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: steps (field 22), 53 to 333333, only with a later build (not released yet). Give it as `--value` `333333`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Prepared step-counter movement tests:** In a prepared, checksum-correct save clone changed from 53 to 54 steps, loading followed by one Down movement increased the in-memory counter to 55; the recorded save copy remained at 54 during the capture. Separate prepared-memory tests showed the counter increment carrying across the tested byte and word boundaries, including wrap from 0xFFFFFFFF to zero.
In this earlier movement test, the starting count was prepared; the changed count was not saved and reloaded.

**Prepared step-counter save and reload:** In a prepared test, 78 steps already in working memory were saved to slot 1 with a valid checksum. After a fresh power-on, loading that slot restored 78 steps to working memory.
This test confirms saving and restoring the prepared value 78 only; how it was reached was not established.

**Prepared step-counter save/load range tests:** In separate prepared tests, the step counts 0, 255, 256, 65,535 and 65,536 were saved with valid checksums and restored to the same values after a fresh-power load. Three larger prepared counts—2,147,483,647, 2,147,483,648 and 4,294,967,295—were stored exactly with valid checksums, but the tested fresh-power load sequence did not reach gameplay during the capture.
These values were prepared in working memory, not reached by movement. The cause of the three incomplete load attempts and a safe upper limit remain unknown.

**Prepared step-count boundary save and reload:** In prepared tests, 655,359,999 steps were saved with a valid checksum and restored to working memory after a fresh power-on. Prepared counts of 655,360,000 and 655,360,001 were also saved with valid checksums, but the tested load sequence did not restore those values to working memory; the captured screens were black.
These results cover the tested prepared values and load route. They do not establish an intended maximum, normal gameplay reachability, or the cause of the unsuccessful restores.

## Save layout (57 fields, 31 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x10 | unused head | Not used; stays zero | - | confirmed |
| cartridge SRAM | 0x0010 | 0x10 | signature | Text FF1_SAVE_VER_008; checked at power-on, the whole save area is wiped and re-formatted if it does not match | ascii | confirmed |
| cartridge SRAM | 0x0020 | 0x10 | cart id | Text FF1DG-SRAM_ID/01; second power-on check, same handling as the signature | ascii | confirmed |
| cartridge SRAM | 0x0030 | 0x1800 | slots | Eight save slots of 0x300 bytes, slot n (n=1..8) at 0x0030 + (n-1)*0x300. Rows below give the layout using slot 1; the same layout applies to every slot | struct[8] | confirmed |
| cartridge SRAM | 0x0030 | 2 | slot magic | Text F1 marks a used slot; 00 00 shows as EMPTY in the load list | ascii | confirmed |
| cartridge SRAM | 0x0032 | 2 | map pos a | Position on the world map (x, y): 0x92,0x99 where a new game starts, 0x91,0x9c in the Cornelia save | u8 x2 | likely |
| cartridge SRAM | 0x0034 | 1 | map id | Current map number: 0 where a new game starts, 0x3b in the Cornelia town save | u8 | confirmed |
| cartridge SRAM | 0x0035 | 1 | unknown 603 | Unknown (0) | u8 | guessed |
| cartridge SRAM | 0x0036 | 2 | map pos b | Position inside the current map (x, y): 0x0c,0x09 in the Cornelia save | u8 x2 | confirmed |
| cartridge SRAM | 0x0038 | 1 | unknown 606 | Unknown (0) | u8 | guessed |
| cartridge SRAM | 0x0039 | 4 | vehicle pos | Two more coordinate pairs (0xcb,0x92 and 0xd6,0xe6), unchanged since new game; probably ship and airship positions | u8 x4 | guessed |
| cartridge SRAM | 0x003d | 1 | place selector 60b | Unknown value (0) that is read together with the map number and position to pick the displayed place name | u8 | likely |
| cartridge SRAM | 0x003e | 0x20 | chest flags | 256 opened-treasure-chest flags, one bit per chest (chest k = byte k/8, bit k%8) | bitflags | confirmed |
| cartridge SRAM | 0x005e | 0x20 | event flags | 256 story/event flags, one bit each (flag k = byte k/8, bit k%8); flag 199 is set in the natural save | bitflags | confirmed |
| cartridge SRAM | 0x007e | 0x10 | settings | Settings bytes: first byte bit flags (0xa7 at new game), then 03 02 00 07 01, rest 0 | u8/bitflags | likely |
| cartridge SRAM | 0x008e | 2 | unknown 65c | Unknown (0) | u8 x2 | guessed |
| cartridge SRAM | 0x0090 | 2 | text colour | Text colour word 0x0fff (white, 4 bits per red/green/blue) | u16le | likely |
| cartridge SRAM | 0x0092 | 1 | unknown 660 | A setting byte set to 0 at new game and read by the screen code | u8 | guessed |
| cartridge SRAM | 0x0093 | 0x10 | window palette | Eight window colours, 4 bits per red/green/blue, copied from the built-in default at new game (0000 0332 0666 0888 0aaa 0eee 0349 0339) | u16le x8 | likely |
| cartridge SRAM | 0x00a3 | 0x20 | key items | Key items: 32 bytes, each holds the id of a key item (ids below 0x20) the party owns, 0 = free | u8 x32 | confirmed |
| cartridge SRAM | 0x00c3 | 0xac | inventory | Item bag: 86 pairs of (item id, count); ids 0x20 and up; count capped at 99; id 0 = free | (u8,u8) x86 | confirmed |
| cartridge SRAM | 0x016f | 4 | gil | Gil (money): 370 in the natural save (400 at new game minus the 30 gil inn fee) | u32le | confirmed |
| cartridge SRAM | 0x0173 | 4 | steps | Steps walked: 53 in the natural save, shown with a ポ suffix | u32le | confirmed |
| cartridge SRAM | 0x0177 | 1 | time hours | Play time hours (0-99) | u8 | confirmed |
| cartridge SRAM | 0x0178 | 1 | time minutes | Play time minutes (0-59); 2 in the natural save, shown as 00:02 | u8 | confirmed |
| cartridge SRAM | 0x0179 | 1 | time seconds | Play time seconds (0-59) | u8 | confirmed |
| cartridge SRAM | 0x017a | 1 | time frames | Play time fraction of a second, in 1/75 s steps (0-74) | u8 | confirmed |
| cartridge SRAM | 0x017b | 1 | vehicle cache 749 | Bit flags caching 4 story flags for the world-map vehicles (flag 0x13 -> bit 0, 0x11 -> bit 1, 0x22 -> bit 2, 0x1d -> bit 3); 0 in the save | bitflags | likely |
| cartridge SRAM | 0x017c | 1 | unknown 74a | Unknown (0) | u8 | guessed |
| cartridge SRAM | 0x017d | 0x10 | table 74b | 16-byte table copied as a whole to and from a work area; at new game bytes 2, 5 and 8 are 2, 4, 6 | u8 x16 | guessed |
| cartridge SRAM | 0x018d | 0x160 | characters | Four party members, 0x58 bytes each, member k (k=1..4) at slot+0x15d + (k-1)*0x58. Rows below use member 1 | struct[4] | confirmed |
| cartridge SRAM | 0x018d | 1 | char class | Job: 0 = fighter, 1 = thief in the natural save (two green thieves and two red fighters on screen) | u8 | confirmed |
| cartridge SRAM | 0x018e | 2 | char status | Status condition bits (0 = healthy) | bitflags | likely |
| cartridge SRAM | 0x0190 | 1 | char level | Level (1 for all four) | u8 | likely |
| cartridge SRAM | 0x0191 | 4 | char exp | Probably experience points (0 at the start) | u32le? | guessed |
| cartridge SRAM | 0x0195 | 2 | char hp | Current HP (30 / 30 / 35 / 35) | u16le | confirmed |
| cartridge SRAM | 0x0197 | 2 | char max hp | Maximum HP | u16le | likely |
| cartridge SRAM | 0x0199 | 5 | char stats | Strength, agility, intelligence, vitality, luck (thief 5,10,5,5,15; fighter 20,5,1,10,5 = the classic job start values) | u8 x5 | likely |
| cartridge SRAM | 0x019e | 5 | char combat | Attack, hit rate, defence, evasion, magic defence (thief 2,5,0,58,15; fighter 10,10,0,53,15 = values derived from the stats) | u8 x5 | likely |
| cartridge SRAM | 0x01a3 | 4 | char name | Name, 4 characters in the game text code (0x00 = あ, 0xfb = blank): member 1 is ああああ, members 2-4 are あ | text4 | confirmed |
| cartridge SRAM | 0x01a7 | 1 | char name end | 0xff end mark after the name | u8 | confirmed |
| cartridge SRAM | 0x01a8 | 1 | char byte 1b | 0x02 for mage jobs in the built-in records, 0 otherwise; possibly starting magic | u8 | guessed |
| cartridge SRAM | 0x01a9 | 7 | char bytes 1c 22 | Unknown (all 0) | u8 x7 | guessed |
| cartridge SRAM | 0x01b0 | 1 | char byte 23 | 0x02 for mage jobs in the built-in records, 0 otherwise; possibly starting magic | u8 | guessed |
| cartridge SRAM | 0x01b1 | 0x24 | char bytes 24 47 | Unknown (all 0 at LV1 with no equipment or magic; probably equipment, spells and MP) | - | guessed |
| cartridge SRAM | 0x01d5 | 0x10 | char ff block | 16 bytes all 0xff for every member (probably empty-entry marks for a list such as magic) | u8 x16 | guessed |
| cartridge SRAM | 0x02ec | 1 | char4 last byte | Would hold the last byte of member 4 but is never saved: the copy length is rounded down to whole words, so it stays 0 here while members 1-3 have 0xff at the same place | - | confirmed |
| cartridge SRAM | 0x02ed | 0x43 | slot padding | Rest of the slot; zero-filled before every save | - | confirmed |
| cartridge SRAM | 0x0330 | 0x1500 | slots 2 8 | Slots 2 to 8, same layout as slot 1, slot n at 0x0030 + (n-1)*0x300 | struct[7] | confirmed |
| cartridge SRAM | 0x1830 | 0x380 | suspend record | Separate one-shot record: F1 + a longer game-state copy, erased after it is loaded. Empty in all natural saves seen | struct | likely |
| cartridge SRAM | 0x1bb0 | 2 | header check | Format-time constant 0x0125 at 0x1bb0, not an active save checksum. The format routine sums the initial area, but the value is never updated or checked; a mismatch against a current save sum is normal | u16le | confirmed |
| cartridge SRAM | 0x1bb2 | 0x10 | slot checks | Slot checksums, one 16-bit word per slot (slot n at 0x1bb2 + (n-1)*2): word sum of the slot's 0x300 bytes including the F1 mark | u16le x8 | confirmed |
| cartridge SRAM | 0x1bc2 | 2 | suspend check | Checksum of the suspend record: word sum of 0x1830-0x1baf | u16le | confirmed |
| cartridge SRAM | 0x1bc4 | 6 | unknown 1bc4 | Unknown (0) | - | guessed |
| cartridge SRAM | 0x1bca | 1 | last slot | Slot number (0-7) of the last save; the save and load lists open with the cursor on it | u8 | confirmed |
| cartridge SRAM | 0x1bcb | 0x6435 | unused tail | Not used; stays zero | - | confirmed |
| built-in EEPROM | 0x0000 | 0x800 | not used | The internal EEPROM is not used for saves | - | confirmed |

## Saved fields (8)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10010 | 0x10 | sram_signature | code f000:13c2/f000:126e; diff boot->a test save | f000:13c2 |
| SRAM window 0x10020 | 0x10 | sram_cart_id | code f000:13c2/f000:129d | f000:13c2 |
| SRAM window 0x10030 | 0x1800 | sram_slots | code f000:15b3; diff test saves; recomputed sum16 on all 301 images | f000:15b3,f000:161d,f000:1422 |
| SRAM window 0x11830 | 0x380 | sram_suspend | code f000:16fb/f000:1742/f000:14cd | f000:16fb,f000:147f,f000:14cd |
| SRAM window 0x11bb0 | 2 | sram_header_sum | code f000:13c2; recomputed 0x0125 on 296 formatted images; zero callers of f000:12cc in ROM | f000:13c2 |
| SRAM window 0x11bb2 | 0x10 | sram_slot_sums | code f000:15b3; recomputed 5/5 used slots + 2395 empty | f000:15b3,f000:1422,f000:161d |
| SRAM window 0x11bc2 | 2 | sram_suspend_sum | code f000:16fb | f000:16fb,f000:147f,f000:14cd |
| SRAM window 0x11bca | 1 | sram_last_slot | code f000:11d6; diff a test save 0 / a test save 1 | f000:11d6 |

## Game code that changes saved values (41)

| Address | Name | Updates |
|---|---|---|
| f000:15b3 | save_slot | sram_slots, sram_slot_sums |
| f000:161d | save_slot_from_si | sram_slots, sram_slot_sums |
| f000:1422 | clear_slot | sram_slots, sram_slot_sums |
| f000:147f | clear_suspend | sram_suspend, sram_suspend_sum |
| f000:14cd | erase_suspend | sram_suspend, sram_suspend_sum |
| f000:1211 | slot_sum16 | - (returns ax) |
| f000:11ec | header_sum16 | - (returns ax) |
| f000:1243 | suspend_sum16 | - (returns ax) |
| f000:12f2 | slot_magic_ok | - (returns CF) |
| f000:132c | slot_sum_ok | - (returns CF) |
| f000:12cc | header_sum_ok_unused | - (returns CF) |
| f000:1529 | slot_state | - (returns ax) |
| f000:150b | check_or_format | header/sums on mismatch |
| f000:13c2 | format_sram | signature, cart_id, slots, header_sum |
| f000:1680 | load_slot | RAM 0600-08b9 |
| f000:16c1 | read_slot_for_list | caller buffer es:di |
| f000:11d6 | set_last_slot | sram_last_slot |
| f000:11c2 | get_last_slot | - (returns al) |
| f000:16fb | save_suspend | sram_suspend, sram_suspend_sum |
| f000:1742 | load_suspend | RAM 0600-0967 |
| f000:102c | play_time_tick | ram_play_time |
| f000:8141 | steps_increment | ram_steps |
| f000:7f80? | step_handler | ram_map_pos, ram_steps, map redraw |
| 8000:a635 | new_game_init | work clear, positions, flags, settings, palette, gil, steps, time, table |
| f000:0fcc | boot_defaults | ram_party, ram bag/key items, gil, steps, vehicle_cache, settings bit0 |
| 7000:0b99 | add_gil | ram_gil |
| 7000:0bc5 | sub_gil | ram_gil |
| 7000:0be0 | add_item | ram_key_items, ram_item_bag |
| 7000:0c47 | remove_item | ram_key_items, ram_item_bag |
| 8000:6a02 | set_event_flag | ram_event_flags |
| 8000:69dc | test_event_flag | - (returns ZF: set = NZ) |
| f000:3ca1 | chest_flag_test | - (returns CF: opened = STC) |
| f000:4e5c | chest_grant | ram_chest_flags, ram bag/gil |
| 7000:073d | reset_colours | ram_text_colour, ram_window_palette |
| d000:23ec | draw_gil_steps | - (screen) |
| d000:234a | draw_play_time | - (screen) |
| d000:1f9a | rebuild_vehicle_cache | ram_vehicle_cache |
| b000:09e0 | inn_save_menu | sram via save_slot, set_last_slot |
| b000:38f3 | slot_list_draw | - (screen) |
| b000:3fe8 | place_name_draw | - (screen) |
| b000:04a0 | list_cursor_init | ram_list_cursor |
