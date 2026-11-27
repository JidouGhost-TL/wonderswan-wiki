---
id: wizardry-scenario-1-proving-grounds-of-the-mad-overlord-save-map
title: "Wizardry Scenario 1: Proving Grounds of the Mad Overlord — Save map"
sidebar_label: "Save map"
slug: /titles/wizardry-scenario-1-proving-grounds-of-the-mad-overlord-save-map
---

# Wizardry Scenario 1: Proving Grounds of the Mad Overlord: save map

Part of [Wizardry Scenario 1: Proving Grounds of the Mad Overlord](/titles/wizardry-scenario-1-proving-grounds-of-the-mad-overlord#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/wizardry-scenario-1-proving-grounds-of-the-mad-overlord/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/wizardry-scenario-1-proving-grounds-of-the-mad-overlord/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON and checks the checksums; `--fix <in> <out>` writes a copy with recomputed checksums to a new output file and refuses to overwrite the input. Keep the original: a hand edit fixed this way is untested in the game unless the editing status for this game lists it). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/wizardry-scenario-1-proving-grounds-of-the-mad-overlord/wizardry-scenario-1-proving-grounds-of-the-mad-overlord.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: message_speed (field 40), 9 to 10, only with a later build (not released yet). Give it as `--value` `10`. Verified via 3-way cold boot (WRAM state diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (53 fields, 31 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x0000 | 0x2FB2 | work area low | Not save data: working space (on-screen text buffers are drawn at 0x1602 onward). Never checksummed or read back at power-on | - | confirmed |
| cartridge SRAM | 0x2FB2 | 0x10 | signature 1 | Fixed text WANDER SWAN WIZ1. Checked at power-on; if either signature is missing the whole memory is wiped and a new roster is made | ascii | confirmed |
| cartridge SRAM | 0x2FC2 | 0x8AC | roster | Character roster: 20 records of 0x6F (111) bytes, record n at 0x2FC2 + n*0x6F. A fresh memory holds 6 ready-made characters; records 6-19 stay zero until characters are created. There is no save command: the game edits these records directly in place | struct[20] | confirmed |
| cartridge SRAM | 0x2FC2 | 0x0A | rec name | Character name as font tiles: 0x02 prefix, tile bytes, 0xFF end. Tiles: 00 space, 01-0A digits 0-9, 0B-24 A-Z, 30-5D hiragana, 5E-66 small hiragana, 68-70 small katakana, 71-9C katakana, 9D katakana N, 9E dakuten, 9F handakuten, plus punctuation | tiles (game font), 0xFF end | confirmed |
| cartridge SRAM | 0x2FCC | 0x02 | rec level | Character level | u16le | confirmed |
| cartridge SRAM | 0x2FCE | 0x02 | rec unknown 0c | Unknown; zero in every save seen | - | unknown |
| cartridge SRAM | 0x2FD0 | 0x02 | rec hp | Current hit points | u16le | confirmed |
| cartridge SRAM | 0x2FD2 | 0x02 | rec hp max | Maximum hit points (a status word is shown instead unless status&0x1FC==0) | u16le | confirmed |
| cartridge SRAM | 0x2FD4 | 0x01 | rec ac base | Base armour class 10 (for a ninja, computed from level) | s8 | confirmed |
| cartridge SRAM | 0x2FD5 | 0x02 | rec ac mods | Two temporary armour-class adjustments (battle spell effects). Shown AC = ac + mod1 + mod2; both are cleared at every power-on | s8 x2 | confirmed |
| cartridge SRAM | 0x2FD7 | 0x01 | rec ac | Armour class with worn equipment. Recomputed from the base value and worn items whenever equipment changes | s8 | confirmed |
| cartridge SRAM | 0x2FD8 | 0x06 | rec stats | Six attributes in screen order: strength, IQ, piety, vitality, agility, luck | u8 x6 | confirmed |
| cartridge SRAM | 0x2FDE | 0x01 | rec alignment | Alignment: 0 good, 1 neutral, 2 evil | u8 | confirmed |
| cartridge SRAM | 0x2FDF | 0x01 | rec age | Age in years (gains 5 on a class change, 1 per 365 day-counter days, capped at 255) | u8 | confirmed |
| cartridge SRAM | 0x2FE0 | 0x01 | rec race | Race: 0 human, 1 elf, 2 dwarf, 3 gnome, 4 hobbit | u8 | confirmed |
| cartridge SRAM | 0x2FE1 | 0x01 | rec class | Class: 0 fighter, 1 mage, 2 priest, 3 thief, 4 bishop, 5 samurai, 6 lord, 7 ninja | u8 | confirmed |
| cartridge SRAM | 0x2FE2 | 0x05 | rec saves | Five saving throws (lower is better): 20 - level/5 - luck/6, clamped to 1-16, adjusted by class and race tables | u8 x5 | confirmed |
| cartridge SRAM | 0x2FE7 | 0x02 | rec item props | Special-property bits ORed together from carried items (worn items contribute more bits) | u16le bitflags | likely |
| cartridge SRAM | 0x2FE9 | 0x01 | rec attacks | Attacks per round from class and level; a weapon can raise it | u8 | likely |
| cartridge SRAM | 0x2FEA | 0x01 | rec to hit | To-hit bonus from class, level, strength and the worn weapon | u8 | confirmed |
| cartridge SRAM | 0x2FEB | 0x01 | rec regen | Sum of the healing (positive) or draining (negative) values of carried items; + or - is shown by HP when nonzero | s8 | likely |
| cartridge SRAM | 0x2FEC | 0x01 | rec dmg p0 | Damage parameter, always 2 (weapons do not change it); role not resolved | u8 | unknown |
| cartridge SRAM | 0x2FED | 0x01 | rec dmg spread | Damage spread (maximum minus minimum): 2 bare-handed, weapon max-min when armed | u8 | confirmed |
| cartridge SRAM | 0x2FEE | 0x01 | rec dmg min | Damage minimum plus strength bonus (strength-15 when strength >= 16) | u8 | confirmed |
| cartridge SRAM | 0x2FEF | 0x01 | rec critical | 1 when the character can land critical hits: ninja, or items 86/106 worn; a cursed worn item clears it | u8 | likely |
| cartridge SRAM | 0x2FF0 | 0x01 | rec maze slot | Maze-party slot key, matched against the maze slot flags at 0x3BDE | u8 | likely |
| cartridge SRAM | 0x2FF1 | 0x01 | rec item count | Number of items carried (0-8); only that many item slots are valid | u8 | confirmed |
| cartridge SRAM | 0x2FF2 | 0x0E | rec mage spells | Mage spells: 7 circles x u16. Low byte = bitmask of known spells in the circle; high byte = spell-points nibble pair (equal at rest) | 7 x u16 | likely |
| cartridge SRAM | 0x3000 | 0x0E | rec priest spells | Priest spells: same 7-circle layout as mage spells | 7 x u16 | likely |
| cartridge SRAM | 0x300E | 0x10 | rec items | Up to 8 items, 2 bytes each: item number, then flags. Flag 0x02 = worn (only worn items count for AC/weapon and show * on the status page); 0x04 likely cursed; 0x01 always set, meaning unknown | (u8 id, u8 flags) x8 | confirmed |
| cartridge SRAM | 0x301E | 0x02 | rec status | Condition flags. 0 = healthy. Bits 0x40 dead, 0x80 ashes, 0x100 lost (status words DEAD/ASHE/LOST, or OUT/D-O/A-O/L-O variants when bit 0 is set); bit 0 = away from the castle, likely in the maze; other bits unknown | u16le bitflags | confirmed |
| cartridge SRAM | 0x3020 | 0x06 | rec exp | Experience points, shown as E.P. | u48le | confirmed |
| cartridge SRAM | 0x3026 | 0x06 | rec gold | Gold carried, shown as G.P., capped at 999999999999 | u48le | confirmed |
| cartridge SRAM | 0x302C | 0x02 | rec age days | Elapsed-day counter toward aging; every 365 rolls into +1 age | u16le | confirmed |
| cartridge SRAM | 0x302E | 0x04 | rec unknown 6b | Unknown; zero in every save seen | - | unknown |
| cartridge SRAM | 0x386E | 0x02 | options | Options/flags word, copied to RAM at power-on. Bit 0 = English (vs Japanese) race names; other tested bits (1,2,4,5,6,7,8) and event-set bits 14-15 have unknown roles | u16le bitflags | confirmed |
| cartridge SRAM | 0x3870 | 0x7B | shop stock | Shop stock, one byte per item number: 0xFF = unlimited, else count left | u8[123] | likely |
| cartridge SRAM | 0x38EB | 0x01 | unknown 38eb | Unknown; zero in every save seen | - | unknown |
| cartridge SRAM | 0x38EC | 0x2F0 | counters 38ec | Event counters, u16 each, capped at 9999; possibly monsters killed per type | u16 each | guessed |
| cartridge SRAM | 0x3BDC | 0x01 | roster count | Number of characters in the roster (6 on a fresh memory) | u8 | confirmed |
| cartridge SRAM | 0x3BDD | 0x01 | message speed | Message speed 0-9 (9 = fastest, the default); a menu choice writes it | u8 | likely |
| cartridge SRAM | 0x3BDE | 0x14 | maze slots | 20 slot flags (one per roster slot), nonzero while a party member is away in the maze | u8[20] | likely |
| cartridge SRAM | 0x3BF2 | 0x502 | unknown 3bf2 | Unknown; zero in every save seen | - | unknown |
| cartridge SRAM | 0x40F4 | 0x0A | list 40f4 | Ten bytes 0x0A-0x13 on a fresh memory; meaning not resolved | u8[10] | unknown |
| cartridge SRAM | 0x40FE | 0x12 | unknown 40fe | Unknown; zero in every save seen | - | unknown |
| cartridge SRAM | 0x4110 | 0x06 | text 4110 | Text WIZ-S, written once on a fresh memory; purpose not resolved | ascii+NUL | unknown |
| cartridge SRAM | 0x4116 | 0x3C | unknown 4116 | Unknown; zero in every save seen | - | unknown |
| cartridge SRAM | 0x4152 | 0x04 | checksum | 32-bit sum of all bytes 0x2FC2-0x4151. Rewritten after every roster/setting change; checked at power-on | u32le | confirmed |
| cartridge SRAM | 0x4156 | 0x1CC | work area mid | Not save data: working space (scratch character record at 0x4156, temple candidate list at 0x41C5, encounter list at 0x4225) | - | likely |
| cartridge SRAM | 0x4322 | 0x1194 | backup | Backup copy of 0x2FC2-0x4155 (records, settings and checksum). Made when START is chosen on the title screen; if the main copy fails its check but both signatures are good, the backup is copied back | copy | confirmed |
| cartridge SRAM | 0x54B6 | 0x2B3A | work area high | Not save data (working space) | - | likely |
| cartridge SRAM | 0x7FF0 | 0x10 | signature 2 | Fixed text 2000BANDAI/STING, checked at power-on | ascii | confirmed |
| built-in EEPROM | 0x0000 | 0x800 | not used | The game does not keep its save in the console's internal memory; identical between a fresh boot and a full play session | - | confirmed |

## Saved fields (19)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x12fb2-12fc1 | 16 | sram_sig_wiz1 | code 2000:4A60 compare/format; boot-time reads | 2000:4A60 (format) |
| SRAM window 0x12fc2-1386d | 0x8ac | sram_roster | code 2000:4B74 defaults, 7000:2F6C..332D derived fields; diffs equip/drop/inn/class-change paths | 2000:4B74, 7000:2F6C family, 3000:34BF class change, castle menus |
| SRAM window 0x12fd7 | 1 | sram_rec0_ac | code 7000:30B1; equip diffs; verified save | 7000:30B1 |
| SRAM window 0x12ff0 | 1 | sram_rec0_maze_slot | code 2000:21009, 2000:0CF6, maze-bank collector | 2000:0CF6 (slot allocator) |
| SRAM window 0x12ff2-1300d | 28 | sram_rec0_spells | code 3000:28C9/28DC creation, 3000:34BF rewrite; defaults | 2000:4B74, 3000:28C9/28DC, 3000:34BF |
| SRAM window 0x13020-13025 | 6 | sram_rec0_exp | code 2000:61DD print, 3000:349B zero on class change; level-2-needs-1000 screen | maze battle rewards (unresolved) |
| SRAM window 0x13026-1302b | 6 | sram_rec0_gold | code 2000:6520 print, 2000:0CB7 saturating add, 3000:4512 pool; G.P. screens | 2000:0CB7 (battle/shop rewards), 3000:4512 (pool) |
| SRAM window 0x12fdf | 1 | sram_rec0_age | code 2000:1260, 3000:34B3 (+5 class change) | 2000:1260, 3000:34B3, 2000:4B74 |
| SRAM window 0x1386e | 2 | sram_options | code 2000:4A60, 2000:25F0E table switch; bit tests; setters 3000:3D5D/0x176AEE | 2000:4A60 (format=0), 3000:3D5D (bit15), maze bank (bit14), options menu |
| SRAM window 0x13870-138ea | 0x7b | sram_shop_stock | code 2000:4C90 from ROM 2000:4CBC | 2000:4C90 |
| SRAM window 0x138ec-13bdb | 0x2f0 | sram_counters | code 2000:123E increments from encounter list | 2000:123E |
| SRAM window 0x13bdc | 1 | sram_roster_count | code 2000:4B74, 2000:20B98, 2000:20ACF | 2000:4B74, 2000:20ACF |
| SRAM window 0x13bdd | 1 | sram_msg_speed | code 3000:0C0E menu store; 3000:00B5/8B1F delay-table index | 3000:0C0E (menu), 2000:4A60 (format=9) |
| SRAM window 0x13bde-13bf1 | 20 | sram_maze_slots | code 2000:0CF6 alloc, 2000:21009 cleanup | 2000:0CF6 |
| SRAM window 0x140f4-140fd | 10 | sram_list_40f4 | code 2000:4A60 format write; no readers found | 2000:4A60 |
| SRAM window 0x14110-14115 | 6 | sram_text_wiz_s | code 2000:4CF7; no readers found | 2000:4CF7 |
| SRAM window 0x14152-14155 | 4 | sram_checksum | code 2000:4D18/4D3F; proven on all 177 saves | 2000:4D3F (34 far-call sites) |
| SRAM window 0x14322-154b5 | 0x1194 | sram_backup | code 2000:4D57/4D80; older/newer pairs in saves | 2000:4D57 (4 sites) |
| SRAM window 0x17ff0-17fff | 16 | sram_sig_bandai | code 2000:4A60; boot-time reads | 2000:4A60 |

## Game code that changes saved values (44)

| Address | Name | Updates |
|---|---|---|
| 2000:0079 boot_main | boot_dispatch | RAM/state after save check |
| 2000:4A60 | boot_check_or_format | RAM 0178/08CA/08CC; on bad sigs: whole SRAM,  signatures,  roster,  shop,  386e=0,  3bdd=9,  40f4 list |
| 2000:4B74 | make_default_roster | records 0-5,  roster_count |
| 2000:4C90 | init_shop_stock | shop stock |
| 2000:4CF7 | init_text_wiz_s | SRAM 4110 |
| 2000:4D18 | sum_save | BX:AX = sum |
| 2000:4D3F | store_save_sum | SRAM checksum |
| 2000:4D57 | backup_save | SRAM backup |
| 2000:4D80 | restore_backup | SRAM roster..checksum (if backup sum ok) |
| 2000:202C8 | try_restore_or_invalidate | SRAM main copy,  or sig1 (zeroed) + flag 0x8000 |
| 2000:4DCB | clear_battle_ac_mods | record +0x13/+0x14 = 0,  then store sum |
| 2000:20A2D | record_pointer | ES:DI/RAM 016E/0170 |
| 2000:20AAF | copy_record | 0x6F bytes to target |
| 2000:20ACF | delete_character | shifted roster,  roster_count-1,  party index fix |
| 2000:20C66 | recompute_party | party records,  then store sum |
| 2000:21009 | cleanup_maze_slots | SRAM 0x3BDE bytes,  then store sum |
| 2000:0CB7 - | add_gold_capped | record +0x64/66/68 += CX:BX:AX,  cap 999999999999 |
| 2000:0CF6 - | alloc_maze_slot | SRAM 0x3BDE slot = 0xFF,  RAM 08B4 = index |
| 2000:1260 - | add_age_days | record +0x6A += AX; 365 days -> age+1 (cap 255) |
| 2000:123E - | bump_counters | SRAM 0x38EC words +1 (cap 9999) |
| 2000:61DD - | print_exp | screen buffer |
| 2000:6520 - | print_gold | screen buffer |
| 2000:6542 - | print_ac | screen buffer |
| 7000:2F6C | recompute_character | record derived fields (saves/AC/to-hit/damage/regen/crit/props) |
| 7000:2FBB | compute_saving_throws | record +0x20..0x24 |
| 7000:30B1 | compute_armour_class | record +0x12/+0x15 (+0x2B ninja) |
| 7000:3182 | compute_to_hit | record +0x28/+0x2C |
| 7000:3210 | apply_weapon | record +0x25/+0x27/+0x28/+0x2B/+0x2C/+0x2D |
| 7000:332D | sum_item_regen | record +0x29 |
| 7000:2DD2 | has_item_equipped | CF out |
| 7000:2E29 | item_data_ptr | RAM 01B8/01BA far pointer |
| 2000:25B3A | draw_party_panel | screen buffer 0x1602 |
| 2000:25F0E | draw_roster_line | screen buffer 0x1602 |
| 2000:26058 | print_align_class | screen buffer |
| 2000:20B98 | list_free_characters | RAM 08B5/08C9 |
| 3000:36589 | collect_temple_candidates | SRAM 0x41C5 count + 0x41C6 list |
| 3000:349B - | class_change | core record fields: class,  EP=0,  level=1,  age+5,  spell rewrite |
| 3000:28C9 - | new_mage_spells | record +0x30 |
| 3000:28DC - | new_priest_spells | record +0x3E |
| 3000:4512 - | pool_party_gold | target record +0x64 = party total; members zeroed |
| 3000:0C0E - | store_msg_speed | SRAM 0x3BDD + RAM 08CA,  then store sum |
| 3000:3D5D - | set_option_bit15 | SRAM 0x386E \|= 0x8000,  RAM 0178,  then store sum |
| bank17:6AED - | set_option_bit14 | SRAM 0x386E/RAM 0178 \|= 0x4000,  then store sum |
| 9000:0501 | print_string | screen buffer 0x1602 |
