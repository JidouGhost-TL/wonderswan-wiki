---
id: last-stand-save-map
title: "Last Stand — Save map"
sidebar_label: "Save map"
slug: /titles/last-stand-save-map
---

# Last Stand: save map

Part of [Last Stand](/titles/last-stand#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/last-stand/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/last-stand/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/last-stand/last-stand.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (85 fields, 37 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x2000 | work area | Live game state the game keeps in battery memory while playing; not a save file | raw | confirmed |
| cartridge SRAM | 0x2000+n*0x1000 | 0x1000 | slot n | Save file n (n = 0..3, four files); the save and load lists show these four | block | confirmed |
| cartridge SRAM | slot+0x000 | 2 | year | Calendar year (1200 in the observed saves); 0 means the file is empty | u16le | confirmed |
| cartridge SRAM | slot+0x002 | 1 | month | Calendar month minus 1 (6 = July, 7 = August) | u8 | confirmed |
| cartridge SRAM | slot+0x003 | 1 | month flag | High byte of the month word; bit 0 is a one-time story-scene branch flag, set when a new game starts | u8 | likely |
| cartridge SRAM | slot+0x004 | 14 | player name | Ruler name: 7 full-width characters, unused entries filled with FFFF (default アレク) | shift-jis x7, FFFF end mark | confirmed |
| cartridge SRAM | slot+0x012 | 14 | second name | Second name in the same 7-character FFFF-filled form (default レイリー) | shift-jis x7, FFFF end mark | likely |
| cartridge SRAM | slot+0x020 | 1 | home kingdom | Home kingdom number, 1-based (1 = キャスルロワ); picks the kingdom name in the file list | u8 | confirmed |
| cartridge SRAM | slot+0x021 | 1 | sel index | Selection index used by story scenes (copies into a work slot read by several scene handlers) | u8 | guessed |
| cartridge SRAM | slot+0x022 | 2 | victories | Battles won | u16le | confirmed |
| cartridge SRAM | slot+0x024 | 2 | story step | Main-story step number (drives which story scene runs next) | u16le | confirmed |
| cartridge SRAM | slot+0x026 | 2 | evflags a | Event flags A (bits set as events happen) | u16le | likely |
| cartridge SRAM | slot+0x028 | 2 | evflags b | Event flags B (bits set as events happen) | u16le | likely |
| cartridge SRAM | slot+0x02a | 2 | event id | Pending monthly event number | u16le | confirmed |
| cartridge SRAM | slot+0x02c | 2 | unk 02c | Unknown word, always 0 | u16le | guessed |
| cartridge SRAM | slot+0x02e | 2 | story flags | Story-event bits (bit 0 = home kingdom reclaimed) | u16le | confirmed |
| cartridge SRAM | slot+0x030 | 0x10 | evflags c | Eight more event-flag words | u16le x8 | confirmed |
| cartridge SRAM | slot+0x040 | 0x780 | ally table | 30 character records of 64 bytes (the player side); an all-zero record is an unused place; 4 used in the verified save | 30 x 64-byte record | confirmed |
| cartridge SRAM | record+0x00 | 2 | cur sp | Current skill points of the character | u16le | likely |
| cartridge SRAM | record+0x02 | 1 | class id | Character class 0..5 (picks the starting stats from a ROM class table) | u8 | confirmed |
| cartridge SRAM | record+0x03 | 1 | variant | Class variant byte from the ROM character entry | u8 | likely |
| cartridge SRAM | record+0x04 | 16 | rec name | Character or monster name | u8 ally names: 7 shift-jis characters + 0000 end mark; monster names: 8 shift-jis characters padded with full-width spaces | confirmed |
| cartridge SRAM | record+0x14 | 2 | age | Age: top 12 bits years, bottom 4 bits months 0..11 | u16le | confirmed |
| cartridge SRAM | record+0x16 | 2 | unk 16 | Unknown word (0 for monsters) | u16le | guessed |
| cartridge SRAM | record+0x18 | 2 | max sp | Maximum skill points (class-table value; never changes) | u16le | confirmed |
| cartridge SRAM | record+0x1a | 2 | lifespan | Old-age limit in month units (random 640..767 at creation) | u16le | confirmed |
| cartridge SRAM | record+0x1c | 1 | stat a | Small stat byte (random 14..21 at creation; the first character is fixed at 26) | u8 | guessed |
| cartridge SRAM | record+0x1d | 1 | stat b | Small stat byte (random 20..27 at creation) | u8 | guessed |
| cartridge SRAM | record+0x1e | 1 | stat c | Class byte from the ROM character entry | u8 | likely |
| cartridge SRAM | record+0x1f | 1 | stat d | Random byte 20..83 at creation | u8 | guessed |
| cartridge SRAM | record+0x20 | 2 | hp | Hit points | u16le | likely |
| cartridge SRAM | record+0x22 | 2 | atk | Attack-like stat | u16le | likely |
| cartridge SRAM | record+0x24 | 2 | def | Defense-like stat | u16le | likely |
| cartridge SRAM | record+0x26 | 2 | mag | Magic-like stat | u16le | likely |
| cartridge SRAM | record+0x28 | 2 | spd | Speed-like stat | u16le | likely |
| cartridge SRAM | record+0x2a | 2 | unk 2a | Unknown word (small: 31/0 allies, 1/0 monsters) | u16le | guessed |
| cartridge SRAM | record+0x2c | 2 | founding | 1 for the four starting characters, 0 for later recruits | u16le | likely |
| cartridge SRAM | record+0x2e | 1 | unk 2e | Unknown byte, always 0 | u8 | guessed |
| cartridge SRAM | record+0x2f | 1 | countdown | Countdown lowered by 1 each month while nonzero | u8 | confirmed |
| cartridge SRAM | record+0x30 | 2 | unk 30 | Unknown word, always 0 | u16le | guessed |
| cartridge SRAM | record+0x32 | 2 | unk 32 | Unknown word, always 0 | u16le | guessed |
| cartridge SRAM | record+0x34 | 1 | active | 1 for a used record | u8 | likely |
| cartridge SRAM | record+0x35 | 1 | sprite | Figure/graphic variant from a ROM table by class | u8 | likely |
| cartridge SRAM | record+0x36 | 1 | unk 36 | Unknown byte (0/2/4 allies, 0 monsters) | u8 | guessed |
| cartridge SRAM | record+0x37 | 3 | unk 37 | Unknown, always 0 | u8 | guessed |
| cartridge SRAM | record+0x3a | 1 | warn old age | Old-age warning level (5 past the limit, 3 near it, 1 approaching) | u8 | confirmed |
| cartridge SRAM | record+0x3b | 1 | ally flag | 1 for allies, 0 for monsters | u8 | likely |
| cartridge SRAM | record+0x3c | 4 | unk 3c | Unknown, always 0 | u8 | guessed |
| cartridge SRAM | slot+0x7c0 | 0x500 | monster table | 20 records of 64 bytes in the same layout, for monsters on the player side (8 used: a kobold and 7 killer dogs) | 20 x 64-byte record | confirmed |
| cartridge SRAM | slot+0xcc0 | 0x240 | country table | 12 country records of 48 bytes (one per kingdom; only the player's entry is used in the observed saves) | 12 x 48-byte record | confirmed |
| cartridge SRAM | country+0x00 | 2 | funds | Country treasury (low byte also means "country in play" to the month-end code) | u16le | likely |
| cartridge SRAM | country+0x02 | 12 | country ruler | Ruler name, 6 full-width characters, no end mark | shift-jis x6 | confirmed |
| cartridge SRAM | country+0x0e | 2 | unk c0e | Unknown word, always 0 | u16le | guessed |
| cartridge SRAM | country+0x10 | 2 | country age | Country age in the same years/months packing as characters | u16le | confirmed |
| cartridge SRAM | country+0x12 | 2 | unk c12 | Battle-linked word, mirrored into the first army record | u16le | likely |
| cartridge SRAM | country+0x14 | 2 | unk c14 | Unknown word, always 0 | u16le | guessed |
| cartridge SRAM | country+0x16 | 2 | unk c16 | Unknown word, always 1 | u16le | guessed |
| cartridge SRAM | country+0x18 | 2 | unk c18 | Unknown word, always 65 | u16le | guessed |
| cartridge SRAM | country+0x1a | 2 | unk c1a | Unknown word, always 129 | u16le | guessed |
| cartridge SRAM | country+0x1c | 2 | unk c1c | Unknown word, always 193 | u16le | guessed |
| cartridge SRAM | country+0x1e | 2 | unk c1e | Unknown word, always 0 | u16le | guessed |
| cartridge SRAM | country+0x20 | 2 | unk c20 | Battle-linked word (0, then 86/93/92 across the victories) | u16le | likely |
| cartridge SRAM | country+0x22 | 2 | unk c22 | Unknown word, always 0 | u16le | guessed |
| cartridge SRAM | country+0x24 | 2 | unk c24 | Battle-linked word (0, then 4; 260 seen once mid-play) | u16le | likely |
| cartridge SRAM | country+0x26 | 2 | unk c26 | Unknown word, always 0 | u16le | guessed |
| cartridge SRAM | country+0x27 | 1 | unk c27 | Gate byte: the month-end countdown below only ticks when this is nonzero | u8 | confirmed |
| cartridge SRAM | country+0x28 | 1 | unk c28 | Unknown byte, always 0 | u8 | guessed |
| cartridge SRAM | country+0x29 | 1 | country countdown | Countdown lowered monthly while the gate byte is set | u8 | confirmed |
| cartridge SRAM | country+0x2a | 1 | unk c2a | Battle-linked byte (0, then 13 after the victories) | u8 | likely |
| cartridge SRAM | country+0x2b | 1 | country warn | Old-age warning, same 5/3/1 levels as characters | u8 | confirmed |
| cartridge SRAM | country+0x2c | 2 | country lifespan | Age limit (starting age + 160 at game start) | u16le | confirmed |
| cartridge SRAM | country+0x2e | 2 | unk c2e | Unknown word, always 0 | u16le | guessed |
| cartridge SRAM | slot+0xf00 | 0x80 | army table | 4 army/battle records of 32 bytes (slots 0..1 used in the saves; 2..3 zero) | 4 x 32-byte record | confirmed |
| cartridge SRAM | army+0x00 | 2 | army transient | Transient scratch word (0 in settled saves) | u16le | likely |
| cartridge SRAM | army+0x02 | 2 | army mirror | Mirror of the country word at country+0x12 | u16le | likely |
| cartridge SRAM | army+0x04 | 28 | army rest | Remaining army words (formation constants and per-battle numbers) | mixed | guessed |
| cartridge SRAM | slot+0xf80 | 2 | play hours | Play-time hours (stops at 999) | u16le | confirmed |
| cartridge SRAM | slot+0xf82 | 2 | play minutes | Play-time minutes (0-59) | u16le | confirmed |
| cartridge SRAM | slot+0xf84 | 2 | play frames | Frame ticks inside the current minute (0-4499, 75 per second) | u16le | confirmed |
| cartridge SRAM | slot+0xf86 | 2 | save count | Times this game has been saved (stops at 999) | u16le | confirmed |
| cartridge SRAM | slot+0xf88 | 0x74 | unused f88 | Never written (stays 0) | zero | confirmed |
| cartridge SRAM | slot+0xffc | 2 | check salt | Random number mixed into the check word | u16le | confirmed |
| cartridge SRAM | slot+0xffe | 2 | checksum | Check word: 16-bit sum of the 2047 little-endian words at slot+0x000..0xffd (salt included) plus 0x579d | u16le | confirmed |
| cartridge SRAM | 0x6000 | 0x2000 | unused 6000 | Never used (always zero) | zero | confirmed |
| built-in EEPROM | 0x00 | 0x80 | not used | The game stores nothing in the console memory | - | confirmed |

## Saved fields (0)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|

## Game code that changes saved values (23)

| Address | Name | Updates |
|---|---|---|
| 2000:fc8f | save_game | SRAM slot at work 0x0064 (all of +0x000..0xf87,  salt,  checksum); work 0x0136 (+1) |
| 2000:fafd | load_game | work area (inverse copy of the slot) |
| 2000:fe6a | check_slots_at_boot | bad slots wiped to 0 with fresh salt + checksum |
| 2000:fa58 | build_file_list | work 0x1bc0..0x1c0f (per file: base + 6 name codes) |
| 2000:5bcd | draw_file_panel | screen (name,  year,  month,  kingdom,  play time,  save count) |
| 2000:0a2d | random | work 0x003a; returns ax |
| 2000:0b2f | vblank_timer | work 0x0020,  0x0130..0x0134 |
| 2000:0593 | next_month | work 0x0088/0x008a; all ally records; all country records |
| 2000:00d4 | new_game_init | work timer/count/year/month (0) |
| 2000:0100 | new_game_names | work 0x00d2/0x00e0/0x0102/0x0051/0x00c4/0x00b0/0x00f2/0x00f4/0x00b2/0x00b4/0x0980.. |
| 2000:018c | recruit_party | work 0x0980.. (starting allies); f00 words |
| 2000:02a6 | init_countries | work 0x1680..0x18bf; record+0x2c of allies 0..3; work 0x00fe/0x1612.. |
| 2000:6054 | name_screen | work 0x0090/0x00d2/0x1682 (edit buffer,  ruler name,  country ruler) |
| 2000:5100 | kingdom_pick | store kingdom choice |
| 2000:f4f3 | recruit_unit | work 0x18c0 slot + one ally/monster record + f00 words |
| 2000:23a4 | battle_result | work 0x00c4 (+1 on win) |
| 2000:a870 | battle_tally | work 0x00c4 (mid-battle scratch store) |
| 2000:e45d | story_dispatch | calls story table[story_step]; sets event/f4 bits |
| 2000:d148 | month_event_run | clears work 0x00b2 after running the event |
| 2000:9800 | story_flag_set | work 0x00fe (OR-accumulate bits) |
| 2000:402e | story_flag_scan | work 0x1bc2 (list text) |
| 2000:9810 | intro_branch | runs script trio; sets month-word bit 8 |
| 2000:9c4f | print_text | screen |
