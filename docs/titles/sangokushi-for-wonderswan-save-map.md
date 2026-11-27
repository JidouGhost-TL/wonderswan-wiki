---
id: sangokushi-for-wonderswan-save-map
title: "Sangokushi for WonderSwan — Save map"
sidebar_label: "Save map"
slug: /titles/sangokushi-for-wonderswan-save-map
---

# Sangokushi for WonderSwan: save map

Part of [Sangokushi for WonderSwan](/titles/sangokushi-for-wonderswan#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sangokushi-for-wonderswan/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sangokushi-for-wonderswan/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sangokushi-for-wonderswan/sangokushi-for-wonderswan.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (67 fields, 37 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 8192 | work area | Live game tables while playing (working copy of provinces, officers, forces and pairs); the save copies parts of it and loading copies them back | - | confirmed |
| cartridge SRAM | 0x2000 | 288 | unused pre | Unused, stays zero | zero | confirmed |
| cartridge SRAM | 0x2120 | 3362 | slot1 | Save slot 1 (3362 bytes; rows below are relative to the slot start) | record | confirmed |
| cartridge SRAM | 0x2e42 | 3362 | slot2 | Save slot 2, same layout | record | confirmed |
| cartridge SRAM | 0x3b64 | 3362 | slot3 | Save slot 3, same layout | record | confirmed |
| cartridge SRAM | 0x4886 | 14202 | unused post | Unused, stays zero | zero | confirmed |
| cartridge SRAM | slot+0x000 | 4 | magic | Text "KOEI"; a slot counts as used only when this and the next 4 bytes match | ascii | confirmed |
| cartridge SRAM | slot+0x004 | 2 | maker code | Always 4 (publisher number from the cartridge header) | u16le | confirmed |
| cartridge SRAM | slot+0x006 | 1 | game code | Always 2 (game number from the cartridge header) | u8 | confirmed |
| cartridge SRAM | slot+0x007 | 1 | format code | Always 0x10 | u8 | confirmed |
| cartridge SRAM | slot+0x008 | 456 | provinces | 19 province records of 24 bytes; copy of work table 0x11c8-0x138f | record | confirmed |
| cartridge SRAM | slot+0x008+24n+0x00 | 1 | officer list | First officer (number) of the officers serving in this province; 0xff = none; the list continues through each officer record byte +0x00 | u8 | likely |
| cartridge SRAM | slot+0x008+24n+0x01 | 1 | free list | First officer of a second list in this province (officers with no force); 0xff = none | u8 | likely |
| cartridge SRAM | slot+0x008+24n+0x02 | 4 | gold | Gold of the province, 0 to 60000 | u32le | confirmed |
| cartridge SRAM | slot+0x008+24n+0x06 | 4 | food | Food of the province, 0 to 60000 | u32le | confirmed |
| cartridge SRAM | slot+0x008+24n+0x0a | 2 | soldiers | Soldiers in the province, 0 to 999 | u16le | confirmed |
| cartridge SRAM | slot+0x008+24n+0x0c | 1 | land | Land development value (first bar, rice-plant icon) | u8 | confirmed |
| cartridge SRAM | slot+0x008+24n+0x0d | 1 | flood control | Flood control value (second bar, waves icon) | u8 | confirmed |
| cartridge SRAM | slot+0x008+24n+0x0e | 1 | people loyalty | Loyalty of the people (third bar) | u8 | confirmed |
| cartridge SRAM | slot+0x008+24n+0x0f | 4 | population | Population figure (stored unaligned), 0 to 50000 | u32le | confirmed |
| cartridge SRAM | slot+0x008+24n+0x13 | 1 | army | Army value (fourth bar, soldier icon; most likely training), 0 to 100 | u8 | likely |
| cartridge SRAM | slot+0x008+24n+0x14 | 1 | owner force | Force (0-18) owning the province; 0xff = nobody | u8 | confirmed |
| cartridge SRAM | slot+0x008+24n+0x15 | 1 | governor | Officer number of the governor; 0xff = none | u8 | confirmed |
| cartridge SRAM | slot+0x008+24n+0x16 | 2 | changed flags | Dirty bits set by every change to the record (0x0800 when gold changes); how they are consumed is untraced | u16le | likely |
| cartridge SRAM | slot+0x1d0 | 2376 | officers | 198 officer records of 12 bytes; copy of work table 0x0698-0x0fdf | record | confirmed |
| cartridge SRAM | slot+0x1d0+12n+0x00 | 1 | next officer | Next officer in the same province list; 0xff = end of list | u8 | likely |
| cartridge SRAM | slot+0x1d0+12n+0x01 | 1 | health | Health, 0 to 100. The monthly tick drains 5 or 10 while the officer is ill and runs an event routine at 0 | u8 | likely |
| cartridge SRAM | slot+0x1d0+12n+0x02 | 1 | force | Force (0-18) the officer serves; 0xff = no force | u8 | confirmed |
| cartridge SRAM | slot+0x1d0+12n+0x03 | 1 | illness | Illness or injury months left; counts down on the monthly tick while health drains | u8 | likely |
| cartridge SRAM | slot+0x1d0+12n+0x04 | 1 | experience | Experience (shown as KEIKEN), 0 to 200; rises when the officer carries out a command | u8 | confirmed |
| cartridge SRAM | slot+0x1d0+12n+0x05 | 1 | rank | Rank-like value 0-3; 0xff for most force rulers | u8 | guessed |
| cartridge SRAM | slot+0x1d0+12n+0x06 | 1 | status | Status class: 0 ruler, 1 serving, 3/4/5 unrecruited stages (code also handles a 2, never seen in saves) | u8 | likely |
| cartridge SRAM | slot+0x1d0+12n+0x07 | 1 | misc counter | Counter 0-3, only ever incremented; never moved in 5 played months | u8 | guessed |
| cartridge SRAM | slot+0x1d0+12n+0x08 | 1 | province | Province (0-18) where the officer is | u8 | confirmed |
| cartridge SRAM | slot+0x1d0+12n+0x09 | 1 | transient ref | A province or force number (0-18) or 0xff; 0xff for all 198 officers in every save seen | u8 | guessed |
| cartridge SRAM | slot+0x1d0+12n+0x0a | 2 | changed flags | Dirty bits; every officer setter ORs 0x1000 | u16le | likely |
| cartridge SRAM | slot+0xb18 | 475 | forces | 19 force records of 25 bytes; copy of work table 0x0fec-0x11c6 | record | confirmed |
| cartridge SRAM | slot+0xb18+25n+0x00 | 1 | ruler | Officer number of the force ruler; 0xff = force not in play (12 used in scenario 0) | u8 | confirmed |
| cartridge SRAM | slot+0xb18+25n+0x01 | 19 | relations | One byte per force 0-18: friendliness toward that force, 0-100, 50 at start; 0xff for itself and unused forces | u8[19] | likely |
| cartridge SRAM | slot+0xb18+25n+0x14 | 1 | ally | Allied force number; 0xff = no ally; always written symmetrically on both records | u8 | likely |
| cartridge SRAM | slot+0xb18+25n+0x15 | 1 | ally months | Alliance months left; set to 36 (3 years) when an alliance is made, decremented monthly | u8 | likely |
| cartridge SRAM | slot+0xb18+25n+0x16 | 1 | order sheets | Remaining order sheets (used to issue commands), 0-7; one is spent per command | u8 | confirmed |
| cartridge SRAM | slot+0xb18+25n+0x17 | 1 | force number | Own force number (equals the record index) | u8 | likely |
| cartridge SRAM | slot+0xb18+25n+0x18 | 1 | changed flags | Dirty bits; every force setter ORs 0x04 | u8 | likely |
| cartridge SRAM | slot+0xcf3 | 35 | game state | Game progress and settings; copy of the 35-byte block in console memory at 0x04c1 | record | confirmed |
| cartridge SRAM | slot+0xcf3+0x00 | 2 | screen id | Current game screen or phase number | u16le | likely |
| cartridge SRAM | slot+0xcf3+0x02 | 2 | prev screen id | Previous game screen or phase number | u16le | likely |
| cartridge SRAM | slot+0xcf3+0x04 | 1 | flags | Bit flags: bit 0 = two-player resume mode, bit 7 = second player to move | bitflags | likely |
| cartridge SRAM | slot+0xcf3+0x05 | 1 | year | Years since the scenario start year (shown year = start year + this) | u8 | confirmed |
| cartridge SRAM | slot+0xcf3+0x06 | 1 | month | Month 1-12 | u8 | confirmed |
| cartridge SRAM | slot+0xcf3+0x07 | 1 | game speed | Game speed 0-5, shown as 1-6 (default 3, shown 4) | u8 | confirmed |
| cartridge SRAM | slot+0xcf3+0x08 | 1 | unk 08 | 10 at new game, 0x28 in the played June save | u8 | guessed |
| cartridge SRAM | slot+0xcf3+0x09 | 1 | scenario | Scenario: 0 = start year 190, 1 = start year 200 | u8 | confirmed |
| cartridge SRAM | slot+0xcf3+0x0a | 1 | unk 0a | 0 at new game, 1 in the played save | u8 | guessed |
| cartridge SRAM | slot+0xcf3+0x0b | 1 | player1 force | Force played by player 1 | u8 | confirmed |
| cartridge SRAM | slot+0xcf3+0x0c | 1 | player2 force | Force played by player 2; 0xff = one-player game. The slot list shows 1 PLAY when 0xff, else 2 PLAY | u8 | confirmed |
| cartridge SRAM | slot+0xcf3+0x0d | 1 | turn force | Force whose turn it is | u8 | confirmed |
| cartridge SRAM | slot+0xcf3+0x0e | 1 | menu result | Last menu result code, stored just before saving (0x0c here) | u8 | likely |
| cartridge SRAM | slot+0xcf3+0x0f | 1 | flags 0f | Bit flags; bit 7 cleared when a one-player game is loaded | bitflags | likely |
| cartridge SRAM | slot+0xcf3+0x10 | 1 | tick counter | Changes between back-to-back saves (0xfe/0xfd); a frame counter or random value | u8 | likely |
| cartridge SRAM | slot+0xcf3+0x11 | 4 | unk 11 | Zero here | bytes | guessed |
| cartridge SRAM | slot+0xcf3+0x15 | 1 | unk 15 | 7 at new game, 6 in the played save; a small countdown | u8 | guessed |
| cartridge SRAM | slot+0xcf3+0x16 | 1 | unk 16 | Zero here; set together with +0x15 | u8 | guessed |
| cartridge SRAM | slot+0xcf3+0x17 | 12 | words | Six 16-bit values, cleared at new game; the last two are also cleared on month ticks | u16le[6] | guessed |
| cartridge SRAM | slot+0xd16 | 12 | pairs6 | Six 2-byte entries (officer or 0xff, province or 0xff); copy of work table 0x0fe0-0x0feb; loaded from a ROM table at new game; purpose unknown | u8 pairs | guessed |
| cartridge SRAM | - | 0 | checksum | No checksum: a slot is valid when its 8-byte header matches; contents are not verified | - | confirmed |
| cartridge SRAM | 0x11c7 | 1 | work gap | Byte between the force table and the province table in the work area; not saved | - | confirmed |

## Saved fields (1)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x12120-14885 | 10086 | save_slots | code 9545:00c9/0178/0244; diff played saves to slots 1/2/3 | 9545:023b,9545:0076 |

## Game code that changes saved values (59)

| Address | Name | Updates |
|---|---|---|
| 9545:023b | save_write_slot | slot n header + 5 blocks |
| 9545:016b | save_load_slot | work tables + game state |
| 9545:000e | save_check_header | valid flag |
| 9545:0076 | save_write_header | slot header |
| 9545:00be | save_slot_summary | year, month, players summary |
| 9545:014d | save_list_slots | 3 summaries |
| 9000:51a3 | save_menu_call | (calls writer) |
| 9000:51b1 | save_menu | game_state+0xe then save |
| 8000:6276 | load_game | game_state +4/+0xb/+0xc/+0xf fixup |
| 8000:625c | swap_players | swaps game_state +0xb/+0xc |
| 8000:6232 | new_game_init_date | game_state +5/+6/+9 then table loads |
| 8000:5654 | new_game_init_settings | game_state +4/+7..+0xa/+0x15/+0x17.. |
| 9000:229f | advance_month | game_state +5/+6,  words[4..5] |
| 9000:2194 | alliance_upkeep | force +0x15 (dec),  expiry via 782d |
| 97ee:0005 | scenario_start_year | start year |
| 8528:000e | game_state_ptr | pointer to WRAM 0x04c1 |
| b9a8:0043 | far_copy | dst block |
| 9000:0477 | monthly_officer_tick | officer +1 (drain 5/10),  +3 (dec) |
| 9000:038e | officer_event | status-dependent event (recovery/illness/death path) |
| 9000:5772 | new_game_load_provinces | province table |
| 9000:66b8 | new_game_load_officers | officer table |
| 9000:74e1 | new_game_load_forces | force table |
| 9000:7f38 | new_game_load_pairs6 | pairs table |
| 9000:7f0c | pairs_copy | 10fe:0000 12 bytes |
| 9000:5a11 | set_prov_gold | prov +2 u32 cap 60000 + dirty 0x800 |
| 9000:5ac1 | set_prov_food | prov +6 cap 60000 + dirty |
| 9000:5b6d | set_prov_soldiers | prov +0xa cap 999 + dirty |
| 9000:5bea | set_prov_land | prov +0xc + dirty |
| 9000:5c63 | set_prov_flood | prov +0xd + dirty |
| 9000:5cdc | set_prov_loyalty | prov +0xe cap 100 + dirty 0x800 |
| 9000:5d59 | set_prov_population | prov +0xf cap 50000 + dirty |
| 9000:5e05 | set_prov_army | prov +0x13 cap 100 + dirty |
| 9000:5e7e | set_prov_owner | prov +0x14 + dirty |
| 9000:5ef7 | set_prov_governor | prov +0x15 + dirty |
| 9000:58b7 | set_prov_officer_list | prov +0 + dirty 0x800 |
| 9000:5960 | set_prov_free_list | prov +1 + dirty |
| 9000:5f48 | clear_prov_governor | prov +0x15 = ff + dirty |
| 9000:6361 | clear_prov_owner | prov +0x14/+0x15 = ff + dirty |
| 9000:6867 | set_off_next | officer +0 + dirty 0x1000 |
| 9000:6da2 | set_off_health | officer +1 clamp 0..100 + dirty |
| 9000:6e1b | set_off_force | officer +2 (&lt;0x13 or ff) + dirty |
| 9000:6e94 | tick_off_illness | officer +3 -=1 + dirty |
| 9000:6f54 | add_off_experience | officer +4 += delta clamp 200 + dirty |
| 9000:6fda | set_off_rank | officer +5 clamp 0..3 + dirty |
| 9000:7053 | set_off_status | officer +6 (&lt;7) + dirty |
| 9000:6aea | inc_off_misc | officer +7 +=1 while &lt;3 + dirty |
| 9000:70c8 | set_off_province | officer +8 (&lt;0x13) + dirty |
| 9000:6bae | clear_off_ref | officer +9 = ff + dirty |
| 9000:6bf2 | set_off_ref | officer +9 (&lt;0x13 or ff) + dirty |
| 9000:7994 | set_force_ruler | force +0 (&lt;198) + dirty 0x04 |
| 9000:7a18 | set_relation | force +1[b] cap 100 + dirty |
| 9000:79e2 | get_relation | - |
| 9000:777e | make_alliance | forces +0x14 pair +0x15=36 + dirty |
| 9000:782d | break_alliance | forces +0x14=ff +0x15=0 + dirty |
| 9000:7731 | tick_alliance | force +0x15 -=1 + dirty |
| 9000:7a9e | set_order_sheets | force +0x16 cap 7 + dirty |
| 9000:7f80 | get_pair_officer | - |
| 9000:8004 | set_pair_officer | pairs entry officer (&lt;198) |
| 9000:8055 | set_pair_province | pairs entry province (&lt;19) |
