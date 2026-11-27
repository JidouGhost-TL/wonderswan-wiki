---
id: digimon-ver-wonderswan-save-map
title: "Digimon Ver. WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/digimon-ver-wonderswan-save-map
---

# Digimon Ver. WonderSwan: save map

Part of [Digimon Ver. WonderSwan](/titles/digimon-ver-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digimon-ver-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digimon-ver-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digimon-ver-wonderswan/digimon-ver-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: clock: hours (field 12), 12 to 13, only with a later build (not released yet). Give it as `--value` `13`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (69 fields, 27 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 28672 | work area (not save data) | Live game variables and stack; only the copies at 0x7000 and 0x7365 are checked and loaded at power-on | mixed | confirmed |
| cartridge SRAM | 0x7000 | 1 | copy A: start mark | Main copy, rewritten by the save menu and a periodic autosave; always 0x02 | u8 const 0x02 | confirmed |
| cartridge SRAM | 0x7001 | 2 | copy A: data length | Length of the data that follows, always 0x035b (859 bytes) | u16le | confirmed |
| cartridge SRAM | 0x7003-0x735d | 859 | copy A: game data | Snapshot of the game state; layout in the rows below (offsets given for copy A, add 0x365 for copy B) | struct | confirmed |
| cartridge SRAM | 0x735e | 1 | copy A: end mark | Always 0x03 | u8 const 0x03 | confirmed |
| cartridge SRAM | 0x735f | 2 | copy A: check value | CRC-16 over the length field, the data and the end mark (bytes +1..+0x35e); same as CRC-16/KERMIT with its two bytes swapped; stored high byte first | u16be | confirmed |
| cartridge SRAM | 0x7361-0x7364 | 4 | gap | Unused between the two copies (zero) | - | likely |
| cartridge SRAM | 0x7365 | 1 | copy B: start mark | Backup copy, rewritten once per in-game hour; always 0x02 | u8 const 0x02 | confirmed |
| cartridge SRAM | 0x7366 | 2 | copy B: data length | Length of the data that follows, always 0x035b (859 bytes) | u16le | confirmed |
| cartridge SRAM | 0x7368-0x76c2 | 859 | copy B: game data | Snapshot of the game state; same layout as copy A | struct | confirmed |
| cartridge SRAM | 0x76c3 | 1 | copy B: end mark | Always 0x03 | u8 const 0x03 | confirmed |
| cartridge SRAM | 0x76c4 | 2 | copy B: check value | CRC-16 over the length field, the data and the end mark; same as CRC-16/KERMIT with its two bytes swapped; stored high byte first | u16be | confirmed |
| cartridge SRAM | 0x76c6-0x7fff | 2362 | unused | Zero in every dump; the erase-data routine clears 0x7000-0x76b5 only | - | likely |
| cartridge SRAM | 0x7003 | 1 | clock: sub-second | Fraction of an in-game second (0-74; a second passes when it goes over 74) | u8 | confirmed |
| cartridge SRAM | 0x7004 | 1 | clock: seconds | In-game clock seconds (0-59) | u8 | confirmed |
| cartridge SRAM | 0x7005 | 1 | clock: minutes | In-game clock minutes (0-59); verified save shows 12:02 on screen | u8 | confirmed |
| cartridge SRAM | 0x7006 | 1 | clock: hours | In-game clock hours (0-23); a new game starts at 12:00 | u8 | confirmed |
| cartridge SRAM | 0x7007 | 1 | clock speed | Amount added to the sub-second counter each tick (30 at a new game) | u8 | likely |
| cartridge SRAM | 0x7008-0x700f | 8 | link counters | Four 16-bit counters, zero at a new game, read and written by the link-cable code | 4 x u16le | guessed |
| cartridge SRAM | 0x7010-0x7013 | 4 | hours played | Count of in-game hours passed since the game was started | u32le | confirmed |
| cartridge SRAM | 0x7014 | 1 | unknown flag byte | Zero at a new game; no reader found | u8 | guessed |
| cartridge SRAM | 0x7015 | 1 | progress flags | Bit flags tested by many routines (bits 0x08, 0x10 seen), set by the link code | bitflags | guessed |
| cartridge SRAM | 0x7016-0x701a | 5 | list A (5 entries) | Five one-byte entries, 0xff = empty | 5 x u8 | guessed |
| cartridge SRAM | 0x701b-0x701f | 5 | list B (5 entries) | Five one-byte entries, zero at a new game | 5 x u8 | guessed |
| cartridge SRAM | 0x7020-0x7021 | 2 | money | Money; capped at 60000, reduced when buying in the shop; starts at 0 | u16le | likely |
| cartridge SRAM | 0x7022-0x703f | 30 | item list | Thirty one-byte item entries, 0xff = empty slot; written by the shop routines | 30 x u8 | likely |
| cartridge SRAM | 0x7040 | 1 | unknown | Zero; not touched by the new-game setup | u8 | guessed |
| cartridge SRAM | 0x7041-0x713a | 250 | table C (10 x 25 bytes) | Ten 25-byte entries; new game fills bytes 0-9 and 19-24 with 0xff | 10 x 25 bytes | guessed |
| cartridge SRAM | 0x713b-0x7145 | 11 | table D (11 bytes) | Eleven bytes; zero at a new game except the last (0xfc) | 11 x u8 | guessed |
| cartridge SRAM | 0x7146-0x735d | 536 | pet slots (8 x 67 bytes) | Eight Digimon slots, n = 0..7, 67 bytes each; in the verified save all eight hold the new-game template with status 0 = empty | 8 x struct | confirmed |
| cartridge SRAM | 0x7146-0x7147+n*0x43 | 2 | pet n: status flags | 0 = empty slot; 8 or 0x6c when occupied; bits: paused/skip 0x01, injured 0x04, sick 0x10, asleep 0x80 | bitflags u16le | likely |
| cartridge SRAM | 0x7148-0x714f+n*0x43 | 8 | pet n: counters | Four 16-bit counters, zero at creation, read by battle-result code (divisions: win rate) | 4 x u16le | guessed |
| cartridge SRAM | 0x7150-0x7151+n*0x43 | 2 | pet n: level | Set to 1 at creation | u16le | confirmed |
| cartridge SRAM | 0x7152+n*0x43 | 1 | pet n: unknown | Zero at creation | u8 | guessed |
| cartridge SRAM | 0x7153+n*0x43 | 1 | pet n: species | Species number (index into the 35-byte species table); 0 = Botamon | u8 | confirmed |
| cartridge SRAM | 0x7154-0x715b+n*0x43 | 8 | pet n: name | Name, copied from the species table, zero-padded; letters A-Z = 0x0c-0x25, a-z = 0x26-0x3f (verified dump: "Botamon") | game charset | confirmed |
| cartridge SRAM | 0x715c+n*0x43 | 1 | pet n: name end | 0xff marker after the name | u8 | confirmed |
| cartridge SRAM | 0x715d+n*0x43 | 1 | pet n: age (days) | Grows by one each time the clock reaches the birth time, wraps after 99 | u8 | likely |
| cartridge SRAM | 0x715e+n*0x43 | 1 | pet n: species value 2 | Copied from the species table at creation (byte 2); 5 for Botamon | u8 | likely |
| cartridge SRAM | 0x715f+n*0x43 | 1 | pet n: hunger meter | Counts down on the hunger timer; at zero it raises a call | u8 | likely |
| cartridge SRAM | 0x7160+n*0x43 | 1 | pet n: strength meter | Counts down on the strength timer; at zero it raises a call | u8 | likely |
| cartridge SRAM | 0x7161+n*0x43 | 1 | pet n: weight | Species base weight (table byte 0x17); never drops below it while asleep; 5 for Botamon | u8 | likely |
| cartridge SRAM | 0x7162+n*0x43 | 1 | pet n: birth hour | Clock hour when the Digimon was created | u8 | confirmed |
| cartridge SRAM | 0x7163+n*0x43 | 1 | pet n: birth minute | Clock minute when the Digimon was created | u8 | confirmed |
| cartridge SRAM | 0x7164-0x7166+n*0x43 | 3 | pet n: unknown | Zero at creation; updated by status routines | 3 x u8 | guessed |
| cartridge SRAM | 0x7167+n*0x43 | 1 | pet n: species value 0x18 | Copied from the species table at creation (byte 0x18); 1 for Botamon | u8 | likely |
| cartridge SRAM | 0x7168+n*0x43 | 1 | pet n: meter interval | Random number of minutes between meter drops | u8 | confirmed |
| cartridge SRAM | 0x7169+n*0x43 | 1 | pet n: hunger countdown | Minutes until the hunger meter drops | u8 | likely |
| cartridge SRAM | 0x716a+n*0x43 | 1 | pet n: strength countdown | Minutes until the strength meter drops | u8 | likely |
| cartridge SRAM | 0x716b+n*0x43 | 1 | pet n: droppings | Grows when the droppings timer runs out (capped at 10) | u8 | likely |
| cartridge SRAM | 0x716c+n*0x43 | 1 | pet n: droppings timer | Minutes until the next dropping (25, or 180 in one mode) | u8 | confirmed |
| cartridge SRAM | 0x716d+n*0x43 | 1 | pet n: unknown | Zero at creation | u8 | guessed |
| cartridge SRAM | 0x716e+n*0x43 | 1 | pet n: quarter-hour counter | Drops by one every 15 in-game minutes | u8 | likely |
| cartridge SRAM | 0x716f+n*0x43 | 1 | pet n: care mistakes | Grows when a call is left unanswered | u8 | likely |
| cartridge SRAM | 0x7170-0x7171+n*0x43 | 2 | pet n: unknown | Zero at creation | 2 x u8 | guessed |
| cartridge SRAM | 0x7172+n*0x43 | 1 | pet n: evolution timer: minutes | Minutes part of the time left until the next evolution check (59 at creation) | u8 | confirmed |
| cartridge SRAM | 0x7173-0x7174+n*0x43 | 2 | pet n: evolution timer: hours | Hours part of the time left until the next evolution check (random at creation) | u16le | likely |
| cartridge SRAM | 0x7175+n*0x43 | 1 | pet n: call timer 1 | Minutes left to answer a call before it counts as a care mistake | u8 | likely |
| cartridge SRAM | 0x7176+n*0x43 | 1 | pet n: call timer 2 | Second call timer, same behaviour | u8 | likely |
| cartridge SRAM | 0x7177+n*0x43 | 1 | pet n: unknown | Zero at creation | u8 | guessed |
| cartridge SRAM | 0x7178-0x7179+n*0x43 | 2 | pet n: sick time | Minutes spent sick; over 360 is fatal | u16le | likely |
| cartridge SRAM | 0x717a-0x717b+n*0x43 | 2 | pet n: sleep time | Minutes counted while asleep | u16le | likely |
| cartridge SRAM | 0x717c-0x717d+n*0x43 | 2 | pet n: injury time | Minutes spent injured; over 720 is fatal | u16le | likely |
| cartridge SRAM | 0x717e+n*0x43 | 1 | pet n: species value 0x1e | Copied from the species table at creation (byte 0x1e); 0x14 for Botamon | u8 | likely |
| cartridge SRAM | 0x717f-0x7184+n*0x43 | 6 | pet n: evolution history | Species numbers this Digimon has been, first = starting species, 0xff = none | 6 x u8 | likely |
| cartridge SRAM | 0x7185+n*0x43 | 1 | pet n: stage | Growth stage (species number / 14 for the first 56 species, else 4/5) | u8 | likely |
| cartridge SRAM | 0x7186-0x7187+n*0x43 | 2 | pet n: unknown | Zero at creation | u16le | guessed |
| cartridge SRAM | 0x7188+n*0x43 | 1 | pet n: unknown | Zero at creation | u8 | guessed |
| built-in EEPROM | 0x00-0x7f | 128 | console owner data | Console owner profile (name etc.); not used by this game's save | - | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x17000-17360 | 865 | save_copy_a | code d000:6b61 writer, d000:6cb4 checker; CRC recomputed 89/89 | d000:6b61 |
| SRAM window 0x17365-176c5 | 865 | save_copy_b | code f000:1ba8 -> d000:6b61 (DL=1); first appears at hourly boundary | d000:6b61 |

## Game code that changes saved values (21)

| Address | Name | Updates |
|---|---|---|
| d000:6b61 | write_save_copy | save_copy_a save_copy_b |
| d000:6cb4 | check_save_copy | - |
| d000:6c45 | load_save | save_image |
| d000:051e | crc16_table | - |
| d000:054a | crc16_step | - |
| d000:5167 | snapshot_or_restore | save_image (AL=0) / clock+pet_slots (AL=1) |
| d000:5244 | snapshot_piece | save_image (one piece) |
| d000:26f8 | boot_load | save_image clock pet_slots |
| d000:2883 | main_loop_tick | frame_counter game_mode |
| f000:1a9f | clock_tick | clock_* hours_played save_copy_a save_copy_b |
| f000:1d07 | pet_minute_update | pet_slots (meters,  timers,  age) |
| d000:490c | pet_slot_setup | pet_slots |
| d000:5039 | new_game_init | clock_* link_counters hours_played money items table_c table_d pet_slots |
| f000:0520 | erase_save_title | 0x17000-0x176b5 cleared |
| f000:d746 | far_memcpy | - |
| d000:04b6 | near_memcpy | - |
| d000:0376 | rng | rng_state |
| f000:c9c0 | system_save_action | save_copy_a (via 5167 AL=0) |
| f000:46fb | continue_flow | save_image live state |
| e000:c8ea | money_add | money |
| f000:8455 | shop_buy | money items |
