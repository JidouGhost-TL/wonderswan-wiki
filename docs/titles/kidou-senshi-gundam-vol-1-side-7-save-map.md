---
id: kidou-senshi-gundam-vol-1-side-7-save-map
title: "Kidou Senshi Gundam Vol. 1: Side 7 — Save map"
sidebar_label: "Save map"
slug: /titles/kidou-senshi-gundam-vol-1-side-7-save-map
---

# Kidou Senshi Gundam Vol. 1: Side 7: save map

Part of [Kidou Senshi Gundam Vol. 1: Side 7](/titles/kidou-senshi-gundam-vol-1-side-7#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kidou-senshi-gundam-vol-1-side-7/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kidou-senshi-gundam-vol-1-side-7/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/kidou-senshi-gundam-vol-1-side-7/kidou-senshi-gundam-vol-1-side-7.sram), [console's built-in EEPROM (2,048 bytes)](/saves/kidou-senshi-gundam-vol-1-side-7/kidou-senshi-gundam-vol-1-side-7.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: episode (field 3), 2 to 3, only with a later build (not released yet). Give it as `--value` `3`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


**Prepared WONDERGATE menu route:** In a prepared-save test, the game-clear flag was set while current and furthest episode stayed at 2. WONDERGATE appeared as the third title-menu option. From CONTINUE, pressing Down and then A opened a device panel followed by dialogue.
Normal progression and service connectivity were not tested.

## Save layout (30 fields, 17 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 32 | unused head | Not used by the save; zeroed when the cartridge memory is first set up | zero | confirmed |
| cartridge SRAM | 0x0020 | 16 | magic | Fixed text "Gundam1_1116_17" plus a zero byte. Checked at every power-on; a mismatch wipes the save area and rewrites the text | ascii | confirmed |
| cartridge SRAM | 0x0030 | 1 | save present | 1 = a saved game exists. The title menu adds CONTINUE (cursor on it) only when this is not 0 | u8 | confirmed |
| cartridge SRAM | 0x0031 | 1 | episode | Current episode, 1-12 (the story chapter the game resumes in). After episode 12 is cleared it wraps back to 1 | u8 | confirmed |
| cartridge SRAM | 0x0032 | 1 | furthest episode | Highest episode reached, 1-12; 13 means the whole game has been cleared | u8 | confirmed |
| cartridge SRAM | 0x0033 | 1 | scene | Scene index inside the current episode; passed to the scene loader when a scene starts, 0 at an episode start | u8 | likely |
| cartridge SRAM | 0x0034 | 1 | game cleared | 1 once the game has been cleared (episode 1 again with furthest episode 13). Adds a third item to the title menu | u8 | likely |
| cartridge SRAM | 0x0035 | 1 | bonus record ok | 1 = the clear bonus record was written successfully to the console's own memory (see internal EEPROM rows). Checked at power-on to read that record back | u8 | confirmed |
| cartridge SRAM | 0x0036 | 1 | shooting level | Shooting skill level: 20 + shooting proficiency/100, max 99 | u8 | confirmed |
| cartridge SRAM | 0x0037 | 1 | melee level | Melee skill level: 20 + melee proficiency/100, max 99 | u8 | confirmed |
| cartridge SRAM | 0x0038 | 1 | reaction level | Reaction-speed skill level: 20 + reaction proficiency/100, max 99 | u8 | confirmed |
| cartridge SRAM | 0x0039 | 2 | shooting gain | Shooting points earned in the episode in progress; added to the total and reset to 0 when the episode ends (0 at a save point) | u16le | likely |
| cartridge SRAM | 0x003b | 2 | shooting total | Shooting proficiency total, max 9999 | u16le | confirmed |
| cartridge SRAM | 0x003d | 2 | melee gain | Melee points earned in the episode in progress; reset when the episode ends | u16le | likely |
| cartridge SRAM | 0x003f | 2 | melee total | Melee proficiency total, max 9999 | u16le | confirmed |
| cartridge SRAM | 0x0041 | 2 | reaction gain | Reaction-speed points earned in the episode in progress; reset when the episode ends | u16le | likely |
| cartridge SRAM | 0x0043 | 2 | reaction total | Reaction-speed proficiency total, max 9999 | u16le | confirmed |
| cartridge SRAM | 0x0045 | 2 | trust | Trust value; story branches compare it with 40/60/70/80/100 | u16le | confirmed |
| cartridge SRAM | 0x0047 | 1 | unlock a | Flag (0/1): adds an extra choice (entry 0x0F) to an in-game list; set when trust reaches 100 at a certain story point | u8 | likely |
| cartridge SRAM | 0x0048 | 1 | unlock b | Flag (0/1): adds an extra choice (entry 0x0E) to the same list. Set during episode 1 in the verified save | u8 | likely |
| cartridge SRAM | 0x0049 | 1 | unlock c | Flag (0/1): adds an extra choice (entry 0x11) to the same list | u8 | likely |
| cartridge SRAM | 0x004a | 1 | unlock d | Flag (0/1): another unlock flag tested with the ones above | u8 | likely |
| cartridge SRAM | 0x004b | 12 | unit counters | Six per-unit-type battle counters, one 2-byte pair per unit type 1-6: uses byte (battle actions with that type; resets past a per-type limit from ROM table 0x410D:0) and rank byte (rises by 1 on each reset up to a cap; raises a battle-check threshold). Type 1 sits at 14 uses / rank 0 in the verified save | pairs of u8 | likely |
| cartridge SRAM | 0x0057 | 2 | kills | Enemies shot down, max 999 | u16le | confirmed |
| cartridge SRAM | 0x0059 | 180 | event flags | Story/event flags, one byte each (0/1), flag n at offset 0x59+n. Each episode has a list of "event" flags (ROM table 0x4DE5:0, e.g. episode 1 = flags 3,4,5,8) counted for the EVENTS x/y line on the result screen | u8[180] | confirmed |
| cartridge SRAM | 0x010d | 221 | backup copy | Exact copy of 0x30-0x10C, written right after the main copy. Used to repair the main copy if it fails the load check; if both fail, the save is erased | copy | confirmed |
| cartridge SRAM | 0x01ea | 16 | unused gap | Not used; never written | zero | likely |
| cartridge SRAM | 0x01fa | 32262 | work area | Not save data: scratch memory for the running game, cleared at every power-on | - | confirmed |
| built-in EEPROM | 0x0000 | 8 | shared order | Shared table for the console's own memory: age/order of the 7 shared game records below (used to pick which record to replace) | u8[7]+pad | likely |
| built-in EEPROM | 0x000c | 84 | shared records | 7 shared game records of 12 bytes (2-byte owner tag + 10 data bytes). This game uses tag 0x8000 and stores: shooting level, melee level, reaction level, all-events flag (1 if every event of all 12 episodes was seen), rest zero. Written only when the game is cleared, probably as a bonus for a later volume | u16le tag + 10 bytes | likely |

## Saved fields (5)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| sram:0020 | 16 | save_magic | code d0a2:01F8; written on first power-on | d0a2:01EE (mismatch path) |
| sram:0030 | 221 | save_block | code f7c2:0340; 0->1 across the verified save | f7c2:0340,f7c2:050E,f7c2:052B |
| sram:010d | 221 | save_backup | code f7c2:0431/050E; identical to main in verified save | f7c2:0431 |
| sram:0034 | 1 | sv_game_cleared | code f7c2:0396,f7c2:110B | f7c2:0340 |
| sram:0035 | 1 | sv_bonus_record_ok | code f7c2:041E, d0a2:03C3 | f7c2:0340 |

## Game code that changes saved values (21)

| Address | Name | Updates |
|---|---|---|
| f7c2:0340 | save_write | sram 0030-010C,  010D-01E9,  sram 0034/0035,  internal EEPROM record |
| f7c2:0443 | save_load_check | RAM 0F06-0F08,  0AE4-0B06,  142F-14E2 |
| f7c2:04fd | save_load | sram 0030-010C (restore from backup or clear) |
| f7c2:02e4 | count_episode_events | RAM 14E3/14E4 |
| f7c2:0541 | set_unlock_flags | sram 0047/0049 and backup 0124/0126 |
| f7c2:10a0 | title_menu_build | RAM 0F11/0F0C,  menu items |
| d0a2:01ee | sram_init | sram 0000-7FFF (wipe + magic) or 01FA-7FFF |
| d0a2:03bf | bonus_record_read_at_boot | RAM 2538,  0F13 |
| d0a2:03f5 | new_game_init | RAM 0AE4-0B06,  0F06-0F08,  1379-14E5 |
| d0a2:095c | episode_dispatcher | RAM 0F06 loop,  episode handlers |
| lin daac0 | unit_counter_bump | RAM 0AF9-0B04 (uses+1,  reset,  rank+1) |
| lin da845 | unit_rank_check | RAM rank byte (reset on fail); returns 0/1 |
| lin d6e88 | episode_end_tally | 0AE9/0AED/0AF1 totals,  0AE4-0AE6 levels,  gains=0 |
| lin d6f74 | episode_advance | 0F06 (+1 wrap 12->1),  0F07 (=13 on clear,  max) |
| d149:08c4 | add_clamp | AX = a+b capped at cap when past limit |
| d000:0018 | ieep_record_read | buffer (RAM 2538 at boot) |
| d000:003c | ieep_record_write | internal EEPROM shared slots |
| lin d0ef5 | scene_set_command | RAM 0F08,  scene loader call |
| d05d:0431 | memcpy_cx | - |
| d149:000b | memcpy | - |
| d149:0029 | memset | - |
