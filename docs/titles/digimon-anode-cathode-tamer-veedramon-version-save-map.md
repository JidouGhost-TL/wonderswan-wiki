---
id: digimon-anode-cathode-tamer-veedramon-version-save-map
title: "Digimon Anode/Cathode Tamer: Veedramon Version — Save map"
sidebar_label: "Save map"
slug: /titles/digimon-anode-cathode-tamer-veedramon-version-save-map
---

# Digimon Anode/Cathode Tamer: Veedramon Version: save map

Part of [Digimon Anode/Cathode Tamer: Veedramon Version](/titles/digimon-anode-cathode-tamer-veedramon-version#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/digimon-anode-cathode-tamer-veedramon-version/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/digimon-anode-cathode-tamer-veedramon-version/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/digimon-anode-cathode-tamer-veedramon-version/digimon-anode-cathode-tamer-veedramon-version.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: record: UP current (field 22), 0 to 8, only with a later build (not released yet). Give it as `--value` `8`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (66 fields, 29 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 0x5fc8 | game work memory | Everything below 5FC8 is live game memory (the game keeps its working variables on the save chip); the save itself is the framed copy at 6000 | - | confirmed |
| cartridge SRAM | 5fc8 | 0x38 | work area below save | Not save data: written on every power-on even with blank memory and never read before being rewritten; most likely the top of the game stack | - | likely |
| cartridge SRAM | 6000 | 0x1 | copy 0 start marker | Start marker of the first save copy, always 02; a copy without it counts as empty | u8 const 0x02 | confirmed |
| cartridge SRAM | 6001 | 0x2 | copy 0 length | Length of the saved data block that follows (always 0B1F = 2847 bytes) | u16le | confirmed |
| cartridge SRAM | 6003 | 0x10 | game tag | Which of the two games on the cartridge the save belongs to: Anode Tamer or Cathode Tamer tag, 15 characters and a 00; Continue first tries the copy as Anode, then as Cathode, and a copy whose tag matches neither is rejected. The natural saves are Anode Tamer saves | half-width katakana + ascii, 00 end | confirmed |
| cartridge SRAM | 6013 | 0x1 | resume mode | Where Continue resumes: 0 = on the field map (normal save from the field menu); 1 is set after battle/event code, 2 by a second saving routine | u8 | likely |
| cartridge SRAM | 6014 | 0x4 | money | Player funds, 0 here | u32le | likely |
| cartridge SRAM | 6018 | 0x4 | battle points | Counter raised in battles (+1 per matching fighter, +3 per finished opponent) and capped at 10000, then reset to 0 by story events; 13 in the natural save | u32le | likely |
| cartridge SRAM | 601c | 0x870 | Digimon list | 30 Digimon records of 0x48 (72) bytes each; only the first is used in the natural saves; per-byte rows below are for record 0 and apply to every record | 30 x 72-byte records | confirmed |
| cartridge SRAM | 601c | 0x1 | record: in use | 1 = this record holds a Digimon, 0 = empty | u8 | confirmed |
| cartridge SRAM | 601d | 0x1 | record: species | Species number (2 = Agumon in the natural save); used to mark the species as owned and to fetch starting values from the ROM species table | u8 | confirmed |
| cartridge SRAM | 601e | 0x8 | record: name | Nickname of the Digimon ("Agumon"), in the game letter codes (A=0x21..Z=0x3A, a=0x3E..z=0x57, space=00), ended and padded with FF | game letter codes, FF end | confirmed |
| cartridge SRAM | 6026 | 0x8 | record: second name | A second name in the same letter codes ("Biyomon" in the natural save); copied from the 8 ROM bytes after the species name (f000:02da, d000:9552); not shown on the Unit list or status screens; the gift path leaves it empty (FF) | game letter codes, FF end | unknown |
| cartridge SRAM | 602e | 0x1 | record: MP max | Value 3; status screen shows MP 3/3, so this is likely one half of an MP max/current pair with +0x1F (order unproven); from the ROM species table | u8 | likely |
| cartridge SRAM | 602f | 0x2 | record: bytes 13-14 | Unknown (zero) | u8[2] | unknown |
| cartridge SRAM | 6031 | 0x2 | record: DP | Digimon health, 150 for Agumon (status screen "DP 150/150") | u16le | confirmed |
| cartridge SRAM | 6033 | 0x2 | record: AP | Attack points, 32 (screen "AP 32/32") | u16le | confirmed |
| cartridge SRAM | 6035 | 0x2 | record: PP | PP, 7 (screen "PP 7/7"); stored before SP although the screen lists SP first | u16le | confirmed |
| cartridge SRAM | 6037 | 0x2 | record: SP | SP, 10 (screen "SP 10/10") | u16le | confirmed |
| cartridge SRAM | 6039 | 0x2 | record: VP | VP, 24 (screen "VP 24/24") | u16le | confirmed |
| cartridge SRAM | 603b | 0x1 | record: MP current | Value 3; likely MP current (pair with +0x12; order unproven); from the ROM species table | u8 | likely |
| cartridge SRAM | 603c | 0x1 | record: cycle countdown | Starts 8 (species table); decremented once per ~161-step walking cycle unless 0; mechanics confirmed, purpose unknown | u8 | guessed |
| cartridge SRAM | 603d | 0x1 | record: UP current | Starts 0; +1 per 150 steps, capped at 8; likely UP current (screen "UP 0/6") | u8 | likely |
| cartridge SRAM | 603e | 0x2 | record: bytes 22-23 | Unknown (zero) | u8[2] | unknown |
| cartridge SRAM | 6040 | 0x1 | record: steps in cycle | Step counter within the current ~161-step cycle (++ per step event, reset when the species threshold is reached); 3 -> 43 -> 44 across the three saves | u8 | confirmed |
| cartridge SRAM | 6041 | 0x1 | record: steps mod 150 | Step counter modulo 150 (++ per step event, reset at 150 while +0x21 increments); equals +0x24 here (both below 150) | u8 | confirmed |
| cartridge SRAM | 6042 | 0xe | record: bytes 26-33 | Unknown Digimon data (zero); new-game and record-setup code touch +0x26/+0x2F/+0x30 individually, so these hold separate subfields | u8[14] | unknown |
| cartridge SRAM | 6050 | 0x14 | record: technique slots | Ten 2-byte slots, all (FF,00) here: likely ten per-Digimon technique slots, empty; exact subformat unproven | 10 x u8[2] | guessed |
| cartridge SRAM | 688c | 0x20 | item list | 32 item-id slots, FF = empty (02 then FF fill here) | u8[32] | likely |
| cartridge SRAM | 68ac | 0x1 | item count | Entries used in the item list (1) | u8 | likely |
| cartridge SRAM | 68ad | 0x1 | Digimon count | Number of used records in the Digimon list (1) | u8 | confirmed |
| cartridge SRAM | 68ae | 0x3 | timers A | 3 countdown bytes, FF = inactive (FF FF FF); ticked down alongside timers B while below a threshold | u8[3] | guessed |
| cartridge SRAM | 68b1 | 0x1 | timer count | Active entries in the two timer arrays, 0..3 (0) | u8 | likely |
| cartridge SRAM | 68b2 | 0x1 | unknown 0a30 | Unknown byte (0); only saved/loaded and zeroed at new game | u8 | unknown |
| cartridge SRAM | 68b3 | 0x12 | event triggers | 18 story-event request flags; 1 requests the matching event (the first is set at new game, 1 in the natural saves, still pending) | u8[18] | confirmed |
| cartridge SRAM | 68c5 | 0x1 | Digimon capacity | How many Digimon the player may hold; 8 at new game, raised by 2 or 3 by story events (8 in the natural saves) | u8 | confirmed |
| cartridge SRAM | 68c6 | 0x71 | species table | One byte per species (113): 2 = owned (refreshed from the Digimon list before every save), 1 = seen, 0 = unknown | u8[113] | confirmed |
| cartridge SRAM | 6937 | 0x49 | parallel species table | 73-byte table filled with 2 by the same completion routine that fills the species table (all zero here); exact role unknown | u8[73] | guessed |
| cartridge SRAM | 6980 | 0x71 | per-species counters | 113 per-species counters, ++ with cap 100 from chapter tables (all zero here; chapter 0 never runs it); likely battle/rank counters | u8[113] | likely |
| cartridge SRAM | 69f1 | 0xd8 | stale block | 216 bytes copied into the save but NEVER copied back on load, so the saved bytes are dead (all zero); live use is 3 x 72-byte records | u8[216] | confirmed |
| cartridge SRAM | 6ac9 | 0xb | unknown 0a38 | Unknown 11 bytes (zero); only saved/loaded and zeroed at new game | u8[11] | unknown |
| cartridge SRAM | 6ad4 | 0x1 | map number | Map the player is on (4 = lake house area, 1 = facility hub, 3 = west map across the three saves) | u8 | confirmed |
| cartridge SRAM | 6ad5 | 0x1 | player X | Player X position on the map (0x48/0x18/0xC8 across the three saves) | u8 | confirmed |
| cartridge SRAM | 6ad6 | 0x1 | player Y | Player Y position on the map (0x58/0x48/0x48) | u8 | confirmed |
| cartridge SRAM | 6ad7 | 0x12 | map asset table | 18 bytes counting 00..11: per-map index into ROM tile/data tables | u8[18] | likely |
| cartridge SRAM | 6ae9 | 0x1 | event flag 369e | 0/1 story flag, set during event processing (0 here) | u8 | likely |
| cartridge SRAM | 6aea | 0xc | event done flags | 12 flags set to 1 when a story event has been played (all 0 in the natural saves) | u8[12] | confirmed |
| cartridge SRAM | 6af6 | 0x1 | event flag 3796 | One-time flag, set 0->1 once (0 here) | u8 | likely |
| cartridge SRAM | 6af7 | 0xb | tamer name | Tamer name from the name-entry screen (default "RYO"), in the game letter codes, FF end/pad | game letter codes, FF end | confirmed |
| cartridge SRAM | 6b02 | 0x9 | unknown 52d1 | Unknown 9 zero bytes after the name within the copied 20-byte block | u8[9] | unknown |
| cartridge SRAM | 6b0b | 0x1 | counter 384c | Small counter compared with 3 and incremented (0 here); purpose unknown | u8 | unknown |
| cartridge SRAM | 6b0c | 0x1 | story progress | Story progress id: 0x1E at new game, advanced to 0x1F/0x20 by story events (0x1E here) | u8 | likely |
| cartridge SRAM | 6b0d | 0x1 | chapter | Chapter/event id 0..0x11 (0 here); indexes event triggers and ROM tables | u8 | likely |
| cartridge SRAM | 6b0e | 0x1 | stage | Stage/round id paired with the chapter, 0..0xB (0 here); one saving routine raises it by one just for the save and lowers it after | u8 | likely |
| cartridge SRAM | 6b0f | 0x6 | table 0948 | Three unknown 16-bit values (zero), indexed reads and writes | u16le x3 | guessed |
| cartridge SRAM | 6b15 | 0x6 | table 1340 | Three unknown 16-bit values (zero), same accessor pair as table 0948 | u16le x3 | guessed |
| cartridge SRAM | 6b1b | 0x3 | timers B | 3 countdown bytes, FF = inactive (FF FF FF); decremented alongside timers A | u8[3] | guessed |
| cartridge SRAM | 6b1e | 0x4 | gated counter | A 32-bit counter raised only when a system call returns 0 (never in this playthrough, always 0), capped near 70010, with a flag set past 70000 | u32le | guessed |
| cartridge SRAM | 6b22 | 0x1 | copy 0 end marker | End marker, always 03 | u8 const 0x03 | confirmed |
| cartridge SRAM | 6b23 | 0x2 | copy 0 checksum | CRC-16/KERMIT over the length field, data and end marker (copy bytes 1..0xB22), stored low byte first | u16le | confirmed |
| cartridge SRAM | 6b25 | 0x4 | copy 0 padding | Unused gap between copies (zero) | - | confirmed |
| cartridge SRAM | 6b29 | 0xb29 | copy 1 (backup) | Second identical copy with the same layout as 6000-6B28, written right after the first on every save; read only when the first copy is missing, damaged or has the wrong tag | same as copy 0 | confirmed |
| cartridge SRAM | 7652 | 0x1ae | gap after save | Unused by the save (zero) | - | likely |
| cartridge SRAM | 7800 | 0x10 | gift mailbox | 16 bytes checked after loading against the tag text for a bonus delivery; when they match and there is room, the Digimon record that follows at 7810 is added to the list (its name filled from the species name list), the game saves itself and the mailbox is cleared; zero in the natural saves | u8[16] + 72-byte record | likely |
| cartridge SRAM | 7810 | 0x48 | gift record | The Digimon record delivered with the gift mailbox (same 72-byte layout as the list records) | 72-byte record | likely |
| cartridge SRAM | 7858 | 0x7a8 | rest of chip | Unused by the save (zero) | - | likely |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x16000-16b28 | 2857 | save_copy0 | code d000:5703; recomputed CRC on 96 copies | d000:5703 |
| SRAM window 0x16b29-17651 | 2857 | save_copy1 | code d000:5703 DL=1; identical to copy 0 in all saves | d000:5703 |

## Game code that changes saved values (30)

| Address | Name | Updates |
|---|---|---|
| d000:58ef | save_game | save_staging, save_copy0, save_copy1 |
| d000:5703 | write_save_copy | save_copy0/1 |
| d000:5850 | check_save_copy | - |
| d000:57ec | read_save_copy | save_staging |
| d000:5b3d | load_game | all live save vars except stale_0952; digimon_count; gift_mailbox |
| d000:05f7 | crc16_kermit | - |
| f000:e228 (called as fe22:0008) | far_memcpy | - |
| f000:0ce3 | mark_owned_species | species_table |
| d000:78f9 (via d000:8467) | field_menu_save | resume_mode, save copies |
| d000:a9c9 (via d000:aa10) | special_save | resume_mode |
| f000:3fcc (via f000:455c) | event_save | - |
| f000:de70 | area_save | var stage, event_triggers |
| d000:5e9b | gift_apply | digimon_list, digimon_count, gift_mailbox |
| d000:946e | story_event_handler | event_done, triggers?, digimon_capacity, digimon_count, battle_pts, player_x, player_y, map_number, story_id, item_list |
| e000:a07d | battle_score | battle_pts |
| e000:0d70 | battle_counter_reset | battle_pts |
| e000:b6da | field_step_counters | digimon steps/up/cycle_down |
| f000:bf95 | new_game_init | resume_mode, money, battle_pts, chapter, gate_counter, records, items, species, triggers, capacity, map, pos, flags |
| f000:02da | record_setup_starter | digimon record 0, digimon_count, species_table |
| d000:8b81 | field_step_move | player_x, player_y |
| d000:2ec1 | title_continue | game_side, all live vars |
| d000:6469 | title_save_check | title menu state |
| f000:cfaa | post_battle_resume | resume_mode, event_triggers |
| f000:05a0 | item_append | item_list, item_count |
| f000:0563/0579 | item_consume_shop | item_list, item_count |
| d000:ce85/cf72 | counter_384c_use | counter_384c |
| d000:a062 | gate_counter_tick | gate_counter, flag 3696 |
| e000:8160/822f | chapter_stage_step | chapter, stage |
| d000:69cb | completion_fill | species_table, parallel_13b8, species_cnt |
| ee4d:074d | record_build_stats | digimon record stats (AL=index) |
