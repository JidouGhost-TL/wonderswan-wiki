---
id: sd-gundam-eiyuuden-kishi-densetsu-save-map
title: "SD Gundam Eiyuuden: Kishi Densetsu — Save map"
sidebar_label: "Save map"
slug: /titles/sd-gundam-eiyuuden-kishi-densetsu-save-map
---

# SD Gundam Eiyuuden: Kishi Densetsu: save map

Part of [SD Gundam Eiyuuden: Kishi Densetsu](/titles/sd-gundam-eiyuuden-kishi-densetsu#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/sd-gundam-eiyuuden-kishi-densetsu/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/sd-gundam-eiyuuden-kishi-densetsu/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/sd-gundam-eiyuuden-kishi-densetsu/sd-gundam-eiyuuden-kishi-densetsu.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (77 fields, 21 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 3320 | work memory low | Live game working memory (battery-backed, not save data; holds the live party block at 0x06A0-0x0CF7) | - | confirmed |
| cartridge SRAM | 0x0CF8 | 1 | copy0 marker B | Start marker of save copy 0, always 0x42 (ASCII B) | u8 const | confirmed |
| cartridge SRAM | 0x0CF9 | 32 | obj x px | Map object X position in pixels, 16 objects; object 0 is the player party and equals tile X*16+8 [copied from memory 0x3980] | u16le[16] | likely |
| cartridge SRAM | 0x0D19 | 32 | obj y px | Map object Y position in pixels, 16 objects; equals tile Y*16+8 [copied from memory 0x39A0] | u16le[16] | likely |
| cartridge SRAM | 0x0D39 | 32 | obj x px copy | Second X position per object, same value as X when standing; the camera follows it [copied from memory 0x39C0] | u16le[16] | likely |
| cartridge SRAM | 0x0D59 | 32 | obj y px copy | Second Y position per object [copied from memory 0x39E0] | u16le[16] | likely |
| cartridge SRAM | 0x0D79 | 64 | unknown obj a | Unknown per-object data [copied from memory 0x3A00] | - | unknown |
| cartridge SRAM | 0x0DB9 | 32 | obj tile x | Map object X position in tiles, 16 objects [copied from memory 0x3A40] | u16le[16] | likely |
| cartridge SRAM | 0x0DD9 | 32 | obj tile y | Map object Y position in tiles, 16 objects [copied from memory 0x3A60] | u16le[16] | likely |
| cartridge SRAM | 0x0DF9 | 256 | unknown obj b | Unknown per-object data (0xFFFF entries present) [copied from memory 0x3A80] | - | unknown |
| cartridge SRAM | 0x0EF9 | 32 | obj facing | Facing direction number per object (0-3) [copied from memory 0x3B80] | u16le[16] | likely |
| cartridge SRAM | 0x0F19 | 32 | unknown obj c | Unknown [copied from memory 0x3BA0] | - | unknown |
| cartridge SRAM | 0x0F39 | 2 | map request | Map number the story script asks for; when it differs from the current map the game loads that map [copied from memory 0x3BC0] | u8 (+u8 pad) | likely |
| cartridge SRAM | 0x0F3B | 16 | unknown c2 | Unknown [copied from memory 0x3BC2] | - | unknown |
| cartridge SRAM | 0x0F4B | 6 | shake state | Screen-shake counters (two words) and step [copied from memory 0x3BD2] | u16le x3 | likely |
| cartridge SRAM | 0x0F51 | 8 | unknown d8 | Unknown [copied from memory 0x3BD8] | - | unknown |
| cartridge SRAM | 0x0F59 | 1 | camera mode | Camera mode: 0 follows an object, 1 fixed position [copied from memory 0x3BE0] | u8 | likely |
| cartridge SRAM | 0x0F5A | 28 | unknown e1 | Unknown [copied from memory 0x3BE1] | - | unknown |
| cartridge SRAM | 0x0F76 | 1 | camera moved | Camera-moved result flag [copied from memory 0x3BFD] | u8 | likely |
| cartridge SRAM | 0x0F77 | 1 | unknown fe | Unknown [copied from memory 0x3BFE] | - | unknown |
| cartridge SRAM | 0x0F78 | 2 | camera follow | Object number the camera follows (0xFF none) [copied from memory 0x3BFF] | u16le | likely |
| cartridge SRAM | 0x0F7A | 2 | camera y | Camera Y position [copied from memory 0x3C01] | u16le | likely |
| cartridge SRAM | 0x0F7C | 2 | camera x | Camera X position [copied from memory 0x3C03] | u16le | likely |
| cartridge SRAM | 0x0F7E | 203 | unknown 105 | Unknown [copied from memory 0x3C05] | - | unknown |
| cartridge SRAM | 0x1049 | 1 | script result | Result of the last story-script command (menu choice, yes/no, check outcome) [copied from memory 0x3CD0] | u8 | confirmed |
| cartridge SRAM | 0x104A | 5 | unknown 351 | Unknown story-script words (one byte differs between saves) [copied from memory 0x3CD1] | - | unknown |
| cartridge SRAM | 0x104F | 2 | facing mask | Player facing as a bit flag (1, 2, 4, 8) [copied from memory 0x3CD6] | u16le | likely |
| cartridge SRAM | 0x1051 | 4 | script pc | Story-script position to resume at after loading (ROM address) [copied from memory 0x3CD8] | u32le | confirmed |
| cartridge SRAM | 0x1055 | 4 | script stash | Stashed story-script position used when an event script takes over and returns [copied from memory 0x3CDC] | u32le | likely |
| cartridge SRAM | 0x1059 | 32 | script stack | Story-script call stack, 8 return addresses [copied from memory 0x3CE0] | u32le[8] | confirmed |
| cartridge SRAM | 0x1079 | 2 | stack index | Live top index of the call stack (push counts down, pop counts up, mod 8) [copied from memory 0x3D00] | u16le | confirmed |
| cartridge SRAM | 0x107B | 2 | unknown 382 | Unknown story-script word [copied from memory 0x3D02] | - | unknown |
| cartridge SRAM | 0x107D | 2 | encounter flags | Flags gating random encounters [copied from memory 0x3D04] | u16le | likely |
| cartridge SRAM | 0x107F | 2 | current map | Current map number; loading rebuilds this map [copied from memory 0x3D06] | u8 (+u8 pad) | likely |
| cartridge SRAM | 0x1081 | 4 | battle counters | Counters advanced by the battle code [copied from memory 0x3D08] | u16le x2 | guessed |
| cartridge SRAM | 0x1085 | 2 | battle index | Index used by the battle code [copied from memory 0x3D0C] | u16le | guessed |
| cartridge SRAM | 0x1087 | 131 | unknown 38e | Unknown [copied from memory 0x3D0E] | - | unknown |
| cartridge SRAM | 0x110A | 1 | menu sel | Menu selection byte used by script commands [copied from memory 0x3D91] | u8 | guessed |
| cartridge SRAM | 0x110B | 2 | shop id | Shop good id of the last shop use [copied from memory 0x3D92] | u16le | likely |
| cartridge SRAM | 0x110D | 2 | shop index | List index used when selling a part [copied from memory 0x3D94] | u16le | likely |
| cartridge SRAM | 0x110F | 2 | shop flag a | Shop/menu flag, 0 or 1 [copied from memory 0x3D96] | u16le | guessed |
| cartridge SRAM | 0x1111 | 2 | shop flag b | Shop/menu flag, 0 or 1 [copied from memory 0x3D98] | u16le | guessed |
| cartridge SRAM | 0x1113 | 2 | shop price | Price of the current shop good [copied from memory 0x3D9A] | u16le | likely |
| cartridge SRAM | 0x1115 | 8 | unknown 41c | Unknown [copied from memory 0x3D9C] | - | unknown |
| cartridge SRAM | 0x111D | 1 | copy0 marker E | Middle marker, always 0x45 (ASCII E) | u8 const | confirmed |
| cartridge SRAM | 0x111E | 1 | team count | Number of entries in the team list [copied from memory 0x06A0] | u8 | confirmed |
| cartridge SRAM | 0x111F | 11 | team list | Team member character numbers, 11 places, 0xFF = empty [copied from memory 0x06A1] | u8[11] | likely |
| cartridge SRAM | 0x112A | 11 | unknown 6ac | Unknown (zero in every save) [copied from memory 0x06AC] | - | unknown |
| cartridge SRAM | 0x1135 | 2 | money | Money, at most 9999; buying subtracts the price, selling adds half the price [copied from memory 0x06B7] | u16le | confirmed |
| cartridge SRAM | 0x1137 | 7 | unknown 6b9 | Unknown (zero in every save) [copied from memory 0x06B9] | - | unknown |
| cartridge SRAM | 0x113E | 2 | enemy level a | Story value A for random-battle strength [copied from memory 0x06C0] | s16le | likely |
| cartridge SRAM | 0x1140 | 2 | enemy level b | Story value B added to the one above [copied from memory 0x06C2] | s16le | likely |
| cartridge SRAM | 0x1142 | 4 | unknown 6c4 | Unknown [copied from memory 0x06C4] | - | unknown |
| cartridge SRAM | 0x1146+n*0x42 | 2 | char rec 00 | Character record n (n=0-10, 11 records of 66 bytes): unit form / suit number [copied from memory 0x06C8+n*0x42] | u16le | likely |
| cartridge SRAM | 0x1148+n*0x42 | 2 | char rec 02 | Character record n: current HP [copied from memory 0x06CA+n*0x42] | u16le | likely |
| cartridge SRAM | 0x114A+n*0x42 | 2 | char rec 04 | Character record n: maximum HP [copied from memory 0x06CC+n*0x42] | u16le | likely |
| cartridge SRAM | 0x114C+n*0x42 | 2 | char rec 06 | Character record n: current second points (EN) [copied from memory 0x06CE+n*0x42] | u16le | likely |
| cartridge SRAM | 0x114E+n*0x42 | 2 | char rec 08 | Character record n: maximum second points [copied from memory 0x06D0+n*0x42] | u16le | likely |
| cartridge SRAM | 0x1150+n*0x42 | 2 | char rec 0a | Character record n: level [copied from memory 0x06D2+n*0x42] | u16le | confirmed |
| cartridge SRAM | 0x1152+n*0x42 | 8 | char rec 0c | Character record n: four battle stats = growth(level, form, equipment) * level / 50 + bonus [copied from memory 0x06D4+n*0x42] | u16le[4] | confirmed |
| cartridge SRAM | 0x115A+n*0x42 | 2 | char rec 14 | Character record n: unknown (cleared when the character joins) [copied from memory 0x06DC+n*0x42] | u16le | guessed |
| cartridge SRAM | 0x115C+n*0x42 | 2 | char rec 16 | Character record n: experience, starts at level squared [copied from memory 0x06DE+n*0x42] | u16le | confirmed |
| cartridge SRAM | 0x115E+n*0x42 | 2 | char rec 18 | Character record n: stat bonus added to all four stats [copied from memory 0x06E0+n*0x42] | u16le | likely |
| cartridge SRAM | 0x1160+n*0x42 | 36 | char rec 1a | Character record n: four equipped parts, 9 bytes each: part number, kind, 3 table bytes, kind value word, kind parameter word [copied from memory 0x06E2+n*0x42] | 9-byte x4 | confirmed |
| cartridge SRAM | 0x1184+n*0x42 | 2 | char rec 3e | Character record n: unknown [copied from memory 0x0706+n*0x42] | u16le | unknown |
| cartridge SRAM | 0x1186+n*0x42 | 2 | char rec 40 | Character record n: flag set to 1 when the character joins [copied from memory 0x0708+n*0x42] | u16le | likely |
| cartridge SRAM | 0x141C | 1 | item count | Number of entries in the consumables list (buying refuses at 39) [copied from memory 0x099E] | u8 | confirmed |
| cartridge SRAM | 0x141D | 400 | item list | Consumables list, 2 bytes per entry: item number, quantity (cap 99); item 1 is the Repair Device (heals 20 HP) [copied from memory 0x099F] | u8 id, u8 qty | confirmed |
| cartridge SRAM | 0x15AD | 1 | parts count | Number of entries in the parts list (40 places) [copied from memory 0x0B2F] | u8 | confirmed |
| cartridge SRAM | 0x15AE | 360 | parts list | Parts list, 40 entries of 9 bytes: part number, kind, 3 table bytes, kind value word, kind parameter word (same layout as equipped parts) [copied from memory 0x0B30] | 9-byte x40 | likely |
| cartridge SRAM | 0x1716 | 48 | catalogue owned | Collection record: one bit per mapped unit/part number (384), set when obtained [copied from memory 0x0C98] | bitflags | likely |
| cartridge SRAM | 0x1746 | 48 | catalogue ever | Collection record: one bit per mapped number, set once and never cleared [copied from memory 0x0CC8] | bitflags | likely |
| cartridge SRAM | 0x1776 | 1 | copy0 marker C | End marker, always 0x43 (ASCII C) | u8 const | confirmed |
| cartridge SRAM | 0x1777 | 2 | copy0 checksum | 16-bit sum of all data bytes of copy 0 (markers not included) | u16le | confirmed |
| cartridge SRAM | 0x1779 | 2689 | copy1 | Second save copy, same layout as copy 0 (0x1779-0x21F9); every save writes it with identical content | same as copy 0 | confirmed |
| cartridge SRAM | 0x21FA | 24070 | work memory high | Live game working memory (not save data; holds the live script state at 0x3980-0x3DA3) | - | confirmed |
| built-in EEPROM | 0x0000 | 2048 | not used | The game never writes the console's internal EEPROM during play | - | confirmed |

## Saved fields (2)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10cf8-11778 | 2689 | save_copy0 | code: written by d000:905b (base 0x0CF8+n*0xA81); checksum recomputed over every valid image; trace: 2692 stores pc d000:90a6/90bc/90c9-90d7 | d000:905b |
| SRAM window 0x11779-121f9 | 2689 | save_copy1 | code: same writer with slot=1; diff: == copy 0 in every saved state; ROM holds both slot commands (0x237FC6/0x237FCC) | d000:905b |

## Game code that changes saved values (44)

| Address | Name | Updates |
|---|---|---|
| d000:8940 | event_script_interpreter | field_script_state, money, team_list, char_records, enemy_level_a/b, item/parts via helpers |
| d000:905b (opcode 0x2A) | script_cmd_save | save_copy0/save_copy1 (slot = byte operand) |
| d000:90f5 (opcode 0x2B) | script_cmd_load | field_script_state,  party_inventory_block,  current map |
| d000:9136 (opcode 0x2C) | script_cmd_check_save | script branch (continue vs jump) |
| d000:88dc | script_read_byte | pc+1 |
| d000:8910 | script_read_word | pc+2 |
| d000:7e94 | script_call | push stack[idx],  pc |
| d000:7ede | script_return | pc,  stack_index |
| d000:9734 (in opcode) | encounter_stash_pc | script_stash 0x3CDC |
| d000:839e | map_load | map graphics/state |
| d000:a82b | camera_update | camera_x/y/moved,  shake |
| f000:03c8 | lin_to_far | bank regs,  returns far ptr |
| d000:a02f | shop_money_set | money |
| d000:a03a | shop_buy | money, item_list or parts_list |
| d000:a0b6 | shop_sell | money, item_list or parts_list |
| d000:a16b | team_add_remove | team_count, team_list |
| d000:a1c5 | char_join | char record fields |
| d000:a287 | char_form_change | form, hp, en + catalogue |
| d000:a2c7 | equip_catalogue | catalogue_owned/ever |
| d000:a3d5 | give_item | item_list (or clear all) |
| d000:a3fb | give_part | parts_list (or clear all) |
| d000:9e15 | enemy_level_set_b | enemy_level_b |
| d000:9e20 | enemy_level_set_a | enemy_level_a |
| f000:b030 | item_find | scratch 0x67F3-0x67F5 (qty, index) |
| f000:b234 | item_add | item_list, item_count, count,  catalogue (AL=id,  DL=qty) |
| f000:b2af | item_remove | item_list, item_count |
| f000:b19d | part_build_entry | 9-byte entry at SI |
| f000:b776 | part_table_lookup | scratch 0x67FD-0x67FF |
| f000:b88a | part_kind_value | AX=value, DX=param |
| f000:b5f6 | part_buy_give | parts_list, parts_count, catalogue |
| f000:b654 | parts_list_insert | parts_list, parts_count, catalogue |
| f000:b6b8 | parts_remove_index | parts_list, parts_count |
| f000:b99d | equip_part | char equip slots and/or parts_list |
| f000:b98c | equip_build_wrap | char equip slot |
| f000:bba6 | char_recalc_stats | char stats +0x0C..0x13 |
| f000:b144 | stat_apply_equip_pct | AX chained |
| f000:b11f | part_stat_load | scratch 0x67CB.. |
| f000:bc6f | catalogue_map | AX=mapped number |
| f000:bcd6 | catalogue_set | catalogue_owned/ever |
| f000:bc31 | catalogue_rebuild | catalogue_owned/ever,  stats |
| f000:b1d7 | new_game_clear | item/parts/catalogue + pointers |
| f000:3f37 | enemy_setup | battle structs 0x2B6F.. |
| f000:50dc | rng_word | AX=DX=random |
| d000:f2ec | item_name_for_menu | shop_scratch/menu text |
