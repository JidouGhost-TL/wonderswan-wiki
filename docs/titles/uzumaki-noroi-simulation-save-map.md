---
id: uzumaki-noroi-simulation-save-map
title: "Uzumaki: Noroi Simulation — Save map"
sidebar_label: "Save map"
slug: /titles/uzumaki-noroi-simulation-save-map
---

# Uzumaki: Noroi Simulation: save map

Part of [Uzumaki: Noroi Simulation](/titles/uzumaki-noroi-simulation#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/uzumaki-noroi-simulation/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/uzumaki-noroi-simulation/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge EEPROM (2,048 bytes)](/saves/uzumaki-noroi-simulation/uzumaki-noroi-simulation.eeprom). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (37 fields, 11 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge EEPROM | 0000 | 2 | format mark | Marks the cartridge memory as formatted by this game. Checked at every power-on; if it is not F6 52 the game wipes the whole 2 KB and writes it. The erase-all screen writes F7 52 first, which forces the wipe | u16le = 0x52F6 | confirmed |
| cartridge EEPROM | 0002 | 2 | unused | Never written | - | likely |
| cartridge EEPROM | 0004 | 2 | snail-raising record: mark | "MY" mark of the separate snail-raising mode record (title menu third option). Not present in any save here (mode never played) | ascii 'MY' | confirmed |
| cartridge EEPROM | 0006 | 2 | snail-raising record: checksum | 16-bit sum of the 23 little-endian words of the record (offsets 004-031) taken with this word as zero | u16le sum16 | likely |
| cartridge EEPROM | 0008 | 42 | snail-raising record: data | Snail-raising mode state (bytes from RAM 04b5-04de). Byte 0008 nonzero = record in use; words at 0010.. hold stats that start at 100, 0, 10000, 100, 5000, 100. Exact meanings not mapped | mixed u8/u16le | guessed |
| cartridge EEPROM | 0032 | 462 | unused | Never written | - | likely |
| cartridge EEPROM | 0200+n*200 | 218 | save slot n (n=1  3) | Three save slots at 0200, 0400, 0600, each 0xDA bytes, a straight copy of the game's state block. Rows below give offsets inside a slot | - | confirmed |
| cartridge EEPROM | 0200+n*200+00 | 2 | slot mark | "UZ" mark; a slot without it shows as empty | ascii 'UZ' | confirmed |
| cartridge EEPROM | 0200+n*200+02 | 2 | slot checksum | 16-bit sum of all 109 little-endian words of the slot (offsets +00..+D9) taken with this word as zero. A slot whose sum does not match shows as empty | u16le sum16 | confirmed |
| cartridge EEPROM | 0200+n*200+04 | 1 | scenario | Current scenario, counted from 0 (0 = scenario 1). Shown on the load/save slot label; goes up by one when a scenario is cleared; 6 = game finished | u8 | confirmed |
| cartridge EEPROM | 0200+n*200+05 | 1 | current location | Town-map location the cursor is on (0 = Tonbo Pond, 8 = Kurouzu Hospital, 13 = Kurouzu Station) | u8 location id | confirmed |
| cartridge EEPROM | 0200+n*200+06 | 1 | scenario step | Event step counter inside the current scenario; advanced by the scenario event scripts, reset to 0 at scenario start | u8 | likely |
| cartridge EEPROM | 0200+n*200+07 | 1 | unknown byte | Reset to 0 at new game; read by map/location code. Meaning not found | u8 | guessed |
| cartridge EEPROM | 0200+n*200+08 | 1 | lives | Remaining lives (life icons on the map screen). 3 at scenario start; 0 = game over | u8 | confirmed |
| cartridge EEPROM | 0200+n*200+09 | 14 | location gauges | One value per town location (14 locations), 0-100; rises during events, and reaching 100 triggers a special event. Shown on the location info screen | u8 x14 | likely |
| cartridge EEPROM | 0200+n*200+17 | 64 | item table | One byte per item (64 items). Low 4 bits = item state (1 = held, 2 = used), high 4 bits = location where it was used. The item list (10 pages x 5) reads it | u8 x64 (nibbles) | likely |
| cartridge EEPROM | 0200+n*200+57 | 64 | item table at scenario start | Copy of the item table taken when a scenario starts; copied back when the player retries after a game over | u8 x64 | confirmed |
| cartridge EEPROM | 0200+n*200+97 | 2 | unknown word | Cleared when a game starts; no other use found | u16le | guessed |
| cartridge EEPROM | 0200+n*200+99 | 32 | look progress per location | For each of 16 locations, how far its Look event script has run (offset into the script) | u16le x16 | likely |
| cartridge EEPROM | 0200+n*200+B9 | 2 | unknown word | Not referenced by name in the code; zero in all saves | - | guessed |
| cartridge EEPROM | 0200+n*200+BB | 2 | script read position | Read position of the event script that is running | u16le | likely |
| cartridge EEPROM | 0200+n*200+BD | 2 | script state word | Event-script engine word; cleared at game start | u16le | guessed |
| cartridge EEPROM | 0200+n*200+BF | 2 | script base | Start of the event script for the current scenario and location, looked up from a table (scenario x 16 + location) | u16le pointer | confirmed |
| cartridge EEPROM | 0200+n*200+C1 | 1 | looked-at location | Location whose Look script ran last | u8 location id | likely |
| cartridge EEPROM | 0200+n*200+C2 | 1 | looked-at location (saved copy) | Copy of the previous byte kept while a script runs | u8 | likely |
| cartridge EEPROM | 0200+n*200+C3 | 2 | script state word | Event-script engine word, starts at FFFF | u16le | guessed |
| cartridge EEPROM | 0200+n*200+C5 | 1 | script state byte | Starts at 1 | u8 | guessed |
| cartridge EEPROM | 0200+n*200+C6 | 1 | script state byte | Starts at 0 | u8 | guessed |
| cartridge EEPROM | 0200+n*200+C7 | 2 | script state bytes | Two bytes that start at 2 and 0B (same start values as +D5/+D6) | u8 x2 | guessed |
| cartridge EEPROM | 0200+n*200+C9 | 6 | unknown | Zero in all saves; no reference found | - | guessed |
| cartridge EEPROM | 0200+n*200+CF | 2 | script state word | Starts at 2 (4 in one path) | u16le | guessed |
| cartridge EEPROM | 0200+n*200+D1 | 2 | unknown | Zero in all saves | - | guessed |
| cartridge EEPROM | 0200+n*200+D3 | 2 | script state word | Starts at 0x170; 0x194 in all saves | u16le | guessed |
| cartridge EEPROM | 0200+n*200+D5 | 3 | script state bytes | Start at 2, 0B, 0 | u8 x3 | guessed |
| cartridge EEPROM | 0200+n*200+D8 | 2 | unknown | Zero in all saves | - | guessed |
| cartridge EEPROM | 0200+n*200+DA | 294 | unused slot tail | Rest of each 0x200 slot area is never written | - | likely |
| built-in EEPROM | 0000 | 128 | not used | The console's own memory is not changed by saving | - | confirmed |

## Saved fields (22)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x04b1-04b2 | 2 | maimai_mark | code 4000:bd3f | 4000:bd3f |
| 0x04b3-04b4 | 2 | maimai_checksum | code 4000:bd3f | 4000:bd3f |
| 0x04b5 | 1 | maimai_in_use | code 4000:a490, 4000:a8ad | 4000:bd93 (load) |
| 0x04bb-04d3 | 26 | maimai_stats | code 4000:a490 | 4000:a490, snail mode 4000:8ce3 subroutines |
| 0x04e1-04e2 | 2 | slot_mark | code 4000:bc5b; live trace shows bytes written at 4000:bc64/bc6a | 4000:bc5b |
| 0x04e3-04e4 | 2 | slot_checksum | code 4000:bc5b; recomputed on 3 natural saves; live trace shows zero-then-store at 4000:bc70/bc8d | 4000:bc5b |
| 0x04e5 | 1 | scenario | code 4000:c065, 4000:c59e; natural save | 4000:bfea (=0), 4000:c065 (+1), 4000:7e90 (+-1 around retry) |
| 0x04e6 | 1 | map_location | natural save diffs; code 4000:b055 | 4000:ae06/4000:ae17 (map cursor 4000:adfa), 4000:afe0, 4000:b007, 4000:b02e |
| 0x04e7 | 1 | scenario_step | code 4000:cefc..4000:d242 | scenario event routines 4000:cefc, 4000:cfca, 4000:d079, 4000:d0f2, 4000:d1a1, 4000:d242 |
| 0x04e8 | 1 | unk_04e8 | code 4000:bfea | 4000:bfea |
| 0x04e9 | 1 | lives | code 4000:86c6, 4000:7e90; on-screen icons | 4000:bfea/4000:c0b2.. (=3..5 per scenario), 4000:86c6 (= event result) |
| 0x04ea-04f7 | 14 | location_gauge | code 4000:cb30, 4000:cb48 | 4000:cb48 (from 4000:86c6), 4000:c177 |
| 0x04f8-0537 | 64 | item_table | code 4000:8552, 4000:8575; natural save diff | 4000:8575 (from 4000:ce70), 4000:c1d2, 4000:c1e6, 4000:bfc1 |
| 0x0538-0577 | 64 | item_table_checkpoint | code 4000:c1be, 4000:c1d2 | 4000:c1be |
| 0x0578-0579 | 2 | unk_0578 | code 4000:720e | 4000:720e |
| 0x057a-0599 | 32 | look_progress | code 4000:7349, 4000:732c | 4000:7349 (from 4000:73d7 script engine), 4000:7259 |
| 0x059c-059d | 2 | script_pos | code 4000:73a1 | 4000:73a1, 4000:720e |
| 0x059e-059f | 2 | script_word_059e | code 4000:720e | 4000:720e |
| 0x05a0-05a1 | 2 | script_base | code 4000:72f6 | 4000:72f6 (from 04e5, 05a2, table at 0ae0) |
| 0x05a2 | 1 | look_location | code 4000:73a1 | 4000:73a1 (= 04e6), 4000:d397 |
| 0x05a3 | 1 | look_location_saved | code 4000:73a1 | 4000:73a1 |
| 0x05a4-05b8 | 21 | script_state | code 4000:720e, 4000:7259 | 4000:720e, 4000:7259 |

## Game code that changes saved values (46)

| Address | Name | Updates |
|---|---|---|
| 4000:0359 | eep_write_enable | EEPROM command port |
| 4000:03b6 | eep_read_word | - |
| 4000:045c | eep_write_word | EEPROM word |
| 4000:be04 | eep_read_w | - |
| 4000:be36 | eep_delay | - |
| 4000:be40 | eep_write_w | EEPROM word BX |
| 4000:bb20 | eep_format_check | EEPROM 0000,  all words on wipe |
| 4000:bba0 | eep_erase_all_menu | EEPROM 0000 (0x52f7) then reformat |
| 4000:bc5b | slot_save | EEPROM (slot+1)*0x200 .. +0xda,  RAM 04e1-04e4 |
| 4000:bcb5 | slot_load | RAM 04e1-05ba |
| 4000:bce3 | slot_check | - |
| 4000:bd3f | maimai_save | EEPROM 0004-0031,  RAM 04b1-04b4 |
| 4000:bd93 | maimai_load | RAM 04b1-04de |
| 4000:bdbd | maimai_check | - |
| 4000:c331 | save_menu | 043b slot cursor |
| 4000:c481 | load_menu | 043b |
| 4000:c541 | slot_menu_redraw | - |
| 4000:c59e | slot_label_draw | - |
| 4000:c757 | slot_check_1based | - |
| 4000:c3f4 | save_confirm_dialog | - |
| 4000:c441 | save_msg_show | - |
| 4000:c473 | save_msg_clear | - |
| 4000:bfea | new_game_init | 04e5-04e9,  04ea-04f7,  04f8-0577,  057a-05b8 |
| 4000:c065 | scenario_clear | 04e5 (+1),  0538-0577 |
| 4000:c0b2 | scenario_start_2 | 04e6,  04e7,  04e9=3,  04ea-04f7,  057a-05b8 |
| 4000:c177 | location_gauge_clear | 04ea-04f7 |
| 4000:720e | script_state_init | 0578,  059c,  059e,  05a4,  05a7,  05b0,  05be |
| 4000:7259 | look_progress_clear | 057a-0599,  05a8,  05a9,  05b4-05b8 |
| 4000:72f6 | script_base_lookup | 05a0 |
| 4000:73a1 | look_run | 05a2,  05a3,  059c |
| 4000:7349 | look_progress_set | 057a+05a2*2 |
| 4000:8552 | item_get | - |
| 4000:8575 | item_set | 04f8+item |
| 4000:86c6 | event_result_apply | 04e9 lives,  04ea+location gauge |
| 4000:cb48 | location_gauge_set | 04ea+location |
| 4000:ce70 | item_use | 04f8+item (location&lt;&lt;4\|2),  04e7 via scenario routines |
| 4000:6000 | boot_main | RAM init,  then format check + main loop |
| 4000:70e0 | map_command_menu | - |
| 4000:c210 | system_menu_save | - |
| 4000:c25e | title_continue_menu | - |
| 4000:7dc6 | title_dispatch | - |
| 4000:7e90 | game_loop | 04e5 scenario,  04e9 lives,  via subroutines |
| 4000:8ce3 | snail_mode_main | via 4000:a524 (persist on exit) |
| 4000:a524 | maimai_persist | EEPROM 0004-0031 |
| 4000:a490 | maimai_init_or_load | 04bb-04d3 defaults or RAM 04b1-04de |
| 4000:a8ad | maimai_continue_menu | 043b choice,  043c flag |
