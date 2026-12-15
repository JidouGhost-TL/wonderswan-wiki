---
id: kyousouba-ikusei-simulation-keiba-save-map
title: "Kyousouba Ikusei Simulation: Keiba — Save map"
sidebar_label: "Save map"
slug: /titles/kyousouba-ikusei-simulation-keiba-save-map
---

# Kyousouba Ikusei Simulation: Keiba: save map

Part of [Kyousouba Ikusei Simulation: Keiba](/titles/kyousouba-ikusei-simulation-keiba#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kyousouba-ikusei-simulation-keiba/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kyousouba-ikusei-simulation-keiba/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/kyousouba-ikusei-simulation-keiba/kyousouba-ikusei-simulation-keiba.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Funds (low word) (field 8), 320万 to 321万, available in Swankit test build with `--all-copies`. Give it as `--value` `[65,1]`. Requires the paired funds test build. Swankit v0.2.8 lacks this copy group. Select Continue on the sample save. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (72 fields, 27 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| sram | 0x0000 | 2 | header magic | Boot check word, must be ACE6 | u16 LE | confirmed |
| sram | 0x0002 | 140 | scratch slots | Four 35-byte scratch slots, empty in every observed save | 4x35B, first byte FF = empty | unknown |
| sram | 0x008E | 280 | horse snapshots | Eight 35-byte horse snapshots (training/retired horse data) | 9-char katakana name + NUL + spaces + 17 data bytes | likely |
| sram | 0x01A6 | 280 | race roster | Eight 35-byte race-day horse entries | 9-char katakana name + NUL + spaces + 17 data bytes | likely |
| sram | 0x02BE | 2 | checksum | Checksum of the save block: word sum of 0x02C0-0x1EAB | u16 LE, sum mod 0x10000 | confirmed |
| sram | 0x02C0 | 2 | save magic | Save-block marker, must be B2E6 | u16 LE | confirmed |
| sram | 0x02C2 | 28 | bloodline table | Bloodline/flag table; pattern changes with each generation | 28 raw bytes | unknown |
| sram | 0x02DE | 1 | funds high | High part of stable funds: funds = high*10000 + low | u8 | confirmed |
| sram | 0x02DF | 2 | funds | Stable funds in ten-thousands of yen | u16 LE | confirmed |
| sram | 0x02E1 | 1 | unknown 02E1 | Always zero in every save | u8 | unknown |
| sram | 0x02E2 | 2 | generation funds | Funds carried into the current generation | u16 LE | likely |
| sram | 0x02E4 | 1 | total prize high | High byte of lifetime prize money | u8 | likely |
| sram | 0x02E5 | 2 | total prize | Lifetime prize money in ten-thousands of yen | u16 LE | confirmed |
| sram | 0x02E7 | 1 | year prize high | High byte of this-year prize money | u8 | likely |
| sram | 0x02E8 | 2 | year prize | This-year prize money | u16 LE | likely |
| sram | 0x02EA | 1 | unknown 02EA | Constant 0x03 | u8 | unknown |
| sram | 0x02EB | 1 | unknown 02EB | Constant 0x01 | u8 | unknown |
| sram | 0x02EC | 2 | week counter | Week counter driving the calendar; month=(w>>2)%12+1 week=(w&3)+1 | u16 LE | confirmed |
| sram | 0x02EE | 1 | race class | Race class 0 (debut) to 5, from career weeks and prizes | u8 | confirmed |
| sram | 0x02EF | 21 | weekly flags | Weekly flag bytes, copied to the monthly area each month | 21 raw bytes | unknown |
| sram | 0x0304 | 107 | padding 0304 | Zero padding | zeros | confirmed |
| sram | 0x036F | 21 | monthly flags | Monthly flag bytes | 21 raw bytes | unknown |
| sram | 0x0384 | 2 | padding 0384 | Zero padding | zeros | confirmed |
| sram | 0x0386 | 2 | entered race | Index of the race currently entered, FFFF = none | u16 LE | likely |
| sram | 0x0388 | 1 | raced flag | Raced status: FF = never raced, 00 = has raced | u8 | likely |
| sram | 0x0389 | 32 | race calendar | Season race calendar data | u8 pairs | likely |
| sram | 0x03A9 | 2 | last race info | Last-race detail word | u16 LE | unknown |
| sram | 0x03AB | 196 | padding 03AB | Zero padding | zeros | confirmed |
| sram | 0x046F | 1 | race scratch 1 | Race scratch byte, 0x03 after a race | u8 | likely |
| sram | 0x0470 | 98 | padding 0470 | Zero padding | zeros | confirmed |
| sram | 0x04D2 | 1 | race scratch 2 | Race scratch byte, 0x01 after a race | u8 | likely |
| sram | 0x04D3 | 1 | win flags | Win flags (always zero in tree) | u8 | unknown |
| sram | 0x04D4 | 1 | race flag | Race state: 0 idle, 1 entered, 2 ran | u8 | likely |
| sram | 0x04D5 | 4 | padding 04D5 | Zero padding | zeros | confirmed |
| sram | 0x04D9 | 1 | weekly pick | Weekly training/menu pick (single-bit values 1/2/4/8) | u8 | guessed |
| sram | 0x04DA | 1 | save trigger | Id of the event that last saved (1 = weekly stable save) | u8 | likely |
| sram | 0x04DB | 9 | padding 04DB | Zero padding | zeros | confirmed |
| sram | 0x04E4 | 1 | race scratch 3 | Race scratch byte, 0x91 after a race | u8 | unknown |
| sram | 0x04E5 | 1 | padding 04E5 | Zero padding | zeros | confirmed |
| sram | 0x04E6 | 5 | pedigree head | Pedigree header bytes | 5 raw bytes | unknown |
| sram | 0x04EB | 64 | horse registry | Horse registry: ids near 370, 0x2000s, FFFF = empty | 32x u16 LE | likely |
| sram | 0x052B | 2 | padding 052B | Zero padding | zeros | confirmed |
| sram | 0x052D | 2 | ui scratch | Volatile interface scratch inside the checksum (0x3020 on stable screen) | 2 raw bytes | likely |
| sram | 0x052F | 1 | postrace byte | Post-race byte, 0x77 only in the post-race image | u8 | unknown |
| sram | 0x0530 | 1 | rest weeks | Rest weeks remaining, decrements each month | u8 | likely |
| sram | 0x0531 | 10 | horse name | Active horse name, up to 9 katakana chars | katakana + NUL | confirmed |
| sram | 0x053B | 8 | name pad | Space padding after the name | 0x20 fill | confirmed |
| sram | 0x0543 | 1 | padding 0543 | Zero padding | zeros | confirmed |
| sram | 0x0544 | 2 | sire id | Sire (father) identifier | u16 LE | likely |
| sram | 0x0546 | 2 | dam id | Dam (mother) identifier | u16 LE | likely |
| sram | 0x0548 | 1 | horse age | Horse age in years | u8 | confirmed |
| sram | 0x0549 | 1 | unknown 0549 | Per-horse byte: 0x01 first horse, 0x00 foal | u8 | unknown |
| sram | 0x054A | 1 | weight raw | Body weight = this value + 400 kg | u8 | confirmed |
| sram | 0x054B | 1 | coat | Coat colour (05 = bay, 0C = black bay) | u8 | likely |
| sram | 0x054C | 1 | aptitude 1 | Aptitude byte, constant per horse | u8 | unknown |
| sram | 0x054D | 1 | aptitude 2 | Aptitude byte, constant per horse | u8 | unknown |
| sram | 0x054E | 2 | trait seed | Trait seed, constant per horse | 2 raw bytes | unknown |
| sram | 0x0550 | 1 | unknown 0550 | Constant 0x02 | u8 | unknown |
| sram | 0x0551 | 31 | ability stats | Ability and training stat bytes | 31 raw bytes | unknown |
| sram | 0x0570 | 1 | fitness | Condition/fitness, decays with effort | u8 | likely |
| sram | 0x0571 | 2 | career weeks | Weeks since generation start (= week counter minus 12) | u16 LE | confirmed |
| sram | 0x0573 | 2 | padding 0573 | Zero padding | zeros | confirmed |
| sram | 0x0575 | 294 | career rivals | Six career rival horses: 10-char name + spaces + 30 stat bytes | 6x49B records | likely |
| sram | 0x069B | 35 | retired horse | Retired-horse pedigree snapshot: name, sire, dam, age, weight | 35B record | likely |
| sram | 0x06BE | 63 | fill 06BE | 0x40/0x00 filler up to the big table | 2-byte units | confirmed |
| sram | 0x06FD | 5980 | static table | 260 x 23-byte static table (FF marker + 0x0040 words) | 23B records | unknown |
| sram | 0x1E59 | 77 | meet data | Race-meet data table | 77 raw bytes | likely |
| sram | 0x1EA6 | 6 | block tail | Tail bytes, still covered by the checksum | 6 raw bytes | unknown |
| sram | 0x1EAC | 8532 | work ram | Unprotected work memory (live horse-detail structs, scratch) | raw | unknown |
| sram | 0x4000 | 7150 | backup block | Byte-identical backup copy of the primary save block | same layout as 0x02BE | confirmed |
| sram | 0x5BEE | 9234 | unused | Unused, zero | zeros | confirmed |
| ieep | 0x0000 | 128 | internal eeprom | Console EEPROM, not used by this game | raw | confirmed |

## Saved fields (31)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| sram:0000 | 2 | hdr_magic | compared at 4000:70BD; 00 on blank | new-game init 4000:6F72 (writes ACE6?) |
| sram:008E | 280 | stable_slots | slot 0 = first horse name once training starts | training entry (by s100); retirement |
| sram:01A6 | 280 | race_roster | zero until first race, set by a test save | race-entry code |
| sram:02BE | 2 | save_cksum | sum proven on 208 images | save 4000:9BA7 |
| sram:02C0 | 2 | save_magic | loader compares at 4000:9BD9 | new-game init 4000:6F72 |
| sram:02C2 | 28 | bloodline_tbl | 80-pattern gen1, 90-pattern gen2 | breeding code |
| sram:02DE | 3 | funds | dec carry code 4000:7597/7600; 8 screenshots | funds_add 7597; funds_sub 7600; prize code; upkeep |
| sram:02E2 | 2 | gen_funds | 480 gen2 / 0 gen1 | funds_backup 4000:6203 |
| sram:02E4 | 3 | prize_total | accrual 4000:75DD; 100 in a test save | prize_total_add 75DD |
| sram:02E7 | 3 | prize_year | accrual 4000:75BA; thresholds in 65B8/9D03 | prize_year_add 75BA |
| sram:02EC | 2 | week_counter | INC at 7102; display 8920; 7 screenshots | week_advance 7102 (param AL); init 0x0C |
| sram:02EE | 1 | race_class | set by rules in 65B8; 1 in a test save | class_update 65B8 |
| sram:02EF | 21 | wflags | monthly copy 7121 | weekly events |
| sram:036F | 21 | mflags | copy target of wflags | monthly copy 7121 |
| sram:0386 | 2 | entered_race | used as ROM-table index by many readers | race entry |
| sram:0388 | 1 | raced_flag | FF->00 at first race, FF for foal | race completion |
| sram:0389 | 32 | race_calendar | set from first race on | season setup |
| sram:04D4 | 1 | race_flag | 1->2 in month_advance 713B; 2 in a test save | race entry; month_advance |
| sram:04D9 | 1 | weekly_sel | reset at week_advance 7171; CMP at 6932 | menu/training code 7456 |
| sram:04DA | 1 | save_trigger | save writes AL here; dispatch index at 9B56 | save 9BA7 |
| sram:04EB | 64 | horse_registry | set at foaling | breeding/foal code |
| sram:052D | 2 | ui_scratch | menu values break checksum; bootread skip | menu/text code |
| sram:0530 | 1 | rest_weeks | DEC monthly at 7145; CMP gates | injury/rest events |
| sram:0531 | 10 | horse_name | 8 screenshots; entry writes at 1259 | name entry 1259; new-game/foal init |
| sram:0544 | 2 | sire_id | set at birth 9260/7649 | breeding select |
| sram:0546 | 2 | dam_id | set at birth 9260/7649 | breeding select |
| sram:0575 | 294 | career_rivals | set at new game; katakana names | new-game init |
| sram:069B | 35 | retired_horse | matches retired horse exactly | retirement (by s177) |
| sram:06FD | 5980 | static_table | FF+0x0040 init loop; static across tree | init loop 7078 |
| sram:1E59 | 77 | meet_data | set from first race on | race setup |
| sram:4000 | 7150 | backup_block | restored on primary failure at 9B81 | save 9BA7 |

## Game code that changes saved values (41)

| Address | Name | Updates |
|---|---|---|
| 4000:0966 | sram_map_ds | DS=0x1000 (SRAM segment) |
| 4000:096E | sram_map_es | ES=0x1000 (SRAM segment) |
| 4000:6F72 | new_game_init | magic,  checksum 0x04D2,  funds 2000,  week 12,  class 0,  rivals,  name |
| 4000:70B9 | boot_sram_check | (validates [0x0000] vs ACE6; inits header if bad) |
| 4000:7102 | week_advance | sram:02EC += AL; month edge -> month_advance |
| 4000:7121 | monthly_flag_copy | sram:036F[i] = sram:02EF[i] for set flags |
| 4000:713B | month_advance | sram:0530--,  sram:04D4 1->2 |
| 4000:7169 | weekly_reset | sram:04D9=0; weight update |
| 4000:71C6 | weekly_upkeep | sram:0571++,  sram:0548,  sram:0570-- |
| 4000:8920 | date_split | ss:014B=(w>>2)%12,  ss:00FF=w&3 |
| 4000:7597 | funds_add | sram:02DE/02DF += param (decimal split) |
| 4000:7600 | funds_sub_gameover | sram:02DE/02DF -= param; game over on underflow |
| 4000:75BA | prize_year_add | sram:02E7/02E8 += prize |
| 4000:75DD | prize_total_add | sram:02E4/02E5 += prize |
| 4000:6203 | funds_backup | sram:02E2 = sram:02DF |
| 4000:6213 | funds_restore | sram:02DF = sram:02E2 |
| 4000:65B8 | raceclass_update | sram:02EE = 0..5 (weeks/prize/flag rules) |
| 4000:6652 | weight_display | renders sram:054A + 400 as kg |
| 4000:9C00 | checksum_low | AX = sum of 3574 words at 0x02C0 |
| 4000:9C1C | checksum_high | AX = sum of 3574 words at 0x4002 |
| 4000:9BD6 | save_check | AX = 0 none / 1 primary ok / 2 backup ok |
| 4000:9B71 | save_recover | restores backup over primary when primary bad |
| 4000:9BA7 | save_write | checksum both copies; copy primary->backup; stamp trigger |
| 4000:9C3A | save_erase | zeroes sram 0x02BE-0x3FFF |
| 4000:9B10 | check_caller | (menu Continue-availability probe; calls save_check) |
| 4000:9B31 | continue_dispatch | runs recover,  dispatches on sram:04DA |
| 4000:34FE | menu_continue | Continue menu action -> recover -> scene change |
| 4000:927E | new_horse_init | age 3,  week 12,  career 0,  prizes 0,  class 0,  weight/coat |
| 4000:9327 | horse_birth_stats | sram:0549-054E from sire/dam + random |
| 4000:99B7 | foal_stat_calc | (foal ability calc from parents) |
| 4000:9A60 | stat_tick | weekly touch of sram:054C-054E |
| 4000:1259 | name_entry_write | writes typed chars at sram:0531+DI |
| 4000:12D6 | name_display | reads sram:0531 for the name bar |
| 4000:63C2 | coat_use_1 | reads sram:054B (coat render/check) |
| 4000:97EC | coat_use_2 | reads sram:054B (coat render/check) |
| 4000:2D82 | training_main | reads week/class/weight/rest; applies training |
| 4000:7355 | training_weight_a | adjusts sram:054A (training effect A) |
| 4000:73C4 | training_weight_b | adjusts sram:054A (training effect B) |
| 4000:9C50 | race_eligibility | checks sram:0386/02EE/0548/02E8 vs race conditions |
| 4000:3112 | scene_change | scene/menu transition helper |
| 4000:3137 | far_call_helper | indirect call helper |
