/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Wizardry Scenario 1 - Proving Grounds of the Mad Overlord, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Wizardry Scenario 1 - Proving Grounds of the Mad Overlord (WSC, Japan)
 *
 * Medium: cartridge SRAM, 32 KiB (0x0000-0x7FFF), battery-backed. The console's
 * internal EEPROM is unused (identical between a fresh boot and a full play session).
 *
 * The game keeps its whole state live in SRAM and edits it in place; there is no
 * save command. The protected block is 0x2FC2-0x4151 (0x1190 bytes) with a u32
 * checksum at 0x4152, a backup copy at 0x4322-0x54B5, and two signatures at
 * 0x2FB2 and 0x7FF0. Everything else in SRAM is working space (screen text
 * buffers live at 0x1602 onward).
 *
 * Confidence tags: CONFIRMED / LIKELY / GUESSED (see the save map page on the wiki for evidence).
 */

#ifndef WIZ1_SAVE_H
#define WIZ1_SAVE_H

#include <stdint.h>

#define WIZ1_SRAM_SIZE   0x8000
#define WIZ1_ROSTER_OFF  0x2FC2
#define WIZ1_ROSTER_N    20
#define WIZ1_REC_SIZE    0x6F
#define WIZ1_SUM_OFF     0x4152
#define WIZ1_BACKUP_OFF  0x4322

/* One spell circle: a mage circle and a priest circle share this layout. */
typedef struct {
    uint8_t known_mask;  /* Bitmask of known spells in this circle (bit i = spell i). LIKELY:
                            class-change code (3000:34BF) counts its bits into points; CONFIRMED
                            that init/creation write 01/03/07 here (2000:4B74, 3000:28C9 table). */
    uint8_t points;      /* Spell points nibble pair 0xNP (N==P at rest; creation and class
                            change write popcount(known) to both nibbles). LIKELY max/current
                            points; exact nibble roles GUESSED (no cast/rest observed in saves). */
} wiz1_spell_circle;     /* 7 per school: circles 1..7 at rec+0x30 (mage) / rec+0x3E (priest). */

/* Carried item slot. */
typedef struct {
    uint8_t id;          /* Item number 0-122 (0 = empty slot). CONFIRMED. Stats live in a ROM
                            table (bank17:38F8, copied to RAM 7000:38F8 at runtime). */
    uint8_t flags;       /* Bit 0x02 = worn/equipped (CONFIRMED: code tests word bit 0x200;
                            only worn items count for AC/weapon and show * on status page).
                            Bit 0x04 = cursed (LIKELY: code tests word bit 0x400; cursed worn
                            item gives -1 to-hit and clears critical flag).
                            Bit 0x01 = always set, role unknown (GUESSED: identified/valid). */
} wiz1_item_slot;

/* One character record: 0x6F (111) bytes, 20 slots at 0x2FC2 + n*0x6F. */
typedef struct {
    uint8_t  name[10];   /* 0x00: name as font tiles: 0x02 prefix, tile bytes, 0xFF end.
                            CONFIRMED: printer 9000:0501 copies bytes raw after 0x02 until 0xFF.
                            Tiles: 0x00 space, 0x01-0x0A digits 0-9, 0x0B-0x24 A-Z,
                            0x30-0x5D hiragana (gojuon from A=0x30), 0x5E-0x66 small hiragana,
                            0x68-0x70 small katakana, 0x71-0x9C katakana, 0x9D katakana N,
                            0x9E dakuten, 0x9F handakuten, punctuation (0x26 ?, 0x27 -/long
                            vowel, 0x29 /, 0x2C comma, 0x2D/0x2E brackets, 0xA8 period).
                            Decoded against screenshots and text buffers from real saves. */
    uint16_t level;      /* 0x0A: character level. CONFIRMED (printed by 2000:25F0E; used by
                            save/AC/to-hit/attack formulas; reset to 1 on class change). */
    uint16_t unk_0c;     /* 0x0C: unknown, always 0 in 177 saves; no verified code use. */
    uint16_t hp;         /* 0x0E: current hit points. CONFIRMED (2000:25B3A prints it). */
    uint16_t hp_max;     /* 0x10: maximum hit points (replaced by a status word unless
                            status&0x1FC==0). CONFIRMED (2000:25B3A). */
    int8_t   ac_base;    /* 0x12: base armour class 10 (ninja: from level). CONFIRMED. */
    int8_t   ac_mod1;    /* 0x13: temporary AC adjustment (battle spells). CONFIRMED temporary:
    int8_t   ac_mod2;       0x14: second adjustment; both cleared by 2000:4DCB at every boot.
                            Displayed AC = ac + ac_mod1 + ac_mod2. */
    int8_t   ac;         /* 0x15: AC with worn equipment. CONFIRMED (7000:30B1; verified save
                            shows 10 vs default 4). */
    uint8_t  stats[6];   /* 0x16: STR, IQ, PIE, VIT, AGI, LUK. CONFIRMED (ROM defaults, status
                            page match, STR->to-hit, LUK->saves). */
    uint8_t  alignment;  /* 0x1C: 0 good, 1 neutral, 2 evil (3 shows "?-"). CONFIRMED
                            (text table ROM 2000:60A1). */
    uint8_t  age;        /* 0x1D: age in years. CONFIRMED (shown; +5 on class change;
                            +1 per 365 age_days via 2000:1260, capped 255). */
    uint8_t  race;       /* 0x1E: 0 human, 1 elf, 2 dwarf, 3 gnome, 4 hobbit. CONFIRMED
                            (ROM tables 2000:60E0 Japanese / 2000:60D4 English set). */
    uint8_t  class_;     /* 0x1F: 0 fighter, 1 mage, 2 priest, 3 thief, 4 bishop, 5 samurai,
                            6 lord, 7 ninja. CONFIRMED (ROM table 2000:60AD FI/MA/PR/TH/
                            BI/SA/LO/NI + class branches in 7000 code). */
    uint8_t  saves[5];   /* 0x20: five saving throws (lower better) = clamp(20 - level/5 -
                            luck/6) adjusted by class/race tables. CONFIRMED (7000:2FBB). */
    uint16_t item_props; /* 0x25: OR of worn/carried items' property words (&0x9FE0 worn,
                            &0x9F00 carried). LIKELY (code 7000:3210; always 0 in saves). */
    uint8_t  attacks;    /* 0x27: attacks per round from class/level (weapon raises it).
                            LIKELY (formula in 7000:3210; battle use not traced). */
    uint8_t  to_hit;     /* 0x28: to-hit bonus from class/level/STR + worn weapon.
                            CONFIRMED (7000:3182/3210; 5->1 diff when sword removed). */
    int8_t   regen;      /* 0x29: sum of carried items' heal/drain values; "+"/"-" shown
                            next to HP when nonzero. LIKELY (7000:332D; always 0). */
    uint8_t  dmg_a;      /* 0x2A: damage parameter, always 2 (weapons do not change it).
                            Role unknown (GUESSED: critical multiplier or roll count). */
    uint8_t  dmg_spread; /* 0x2B: damage spread (max-min): 2 bare-handed, weapon max-min
                            when armed, (level/4)+4 cap 10 for bare-handed ninja.
                            CONFIRMED (7000:2F6C/3210/30B1; sword diff 7). */
    uint8_t  dmg_min;    /* 0x2C: damage minimum + STR bonus (STR-15 if STR>=16).
                            CONFIRMED (7000:3182/3210; sword diff 1). */
    uint8_t  critical;   /* 0x2D: 1 = can land critical hits: ninja, or items 86/106 worn;
                            cleared by a cursed worn item. LIKELY (7000:2F6C/30B1/3210). */
    uint8_t  maze_slot;  /* 0x2E: maze-party slot key; matched against maze_slots[i].
                            LIKELY (2000:21009 cleanup, F3 slot allocator, maze-bank
                            collector; always 0, no maze trip in saves). */
    uint8_t  item_count; /* 0x2F: items carried (0-8). CONFIRMED. */
    wiz1_spell_circle mage[7];   /* 0x30: mage circles. LIKELY (see above). */
    wiz1_spell_circle priest[7]; /* 0x3E: priest circles. LIKELY (see above). */
    wiz1_item_slot items[8];     /* 0x4C: item slots (only first item_count valid). */
    uint16_t status;     /* 0x5C: condition flags. Bit 0x40 dead, 0x80 ashes, 0x100 lost
                            (CONFIRMED: status-word table " DEAD/ASHE/LOST" + " OUT/D-O/
                            A-O/L-O" variants when bit0 set). Bit0 = away from castle
                            (LIKELY in the maze: excluded from tavern list, OUT words,
                            maze collector selects it). Bits 0x40|0x80|0x100 grey the name;
                            any of 0x1FC replaces max HP with a status word. Other bits
                            (0x02-0x20 ailments?, 0x8000 unavailable?) unknown. */
    uint8_t  exp_[6];    /* 0x5E: experience points, u48le, shown as "E.P.".
                            CONFIRMED (48-bit print 2000:61DD; zeroed on class change
                            3000:349B; level-2 needs 1000 on screen; always 0: no battles). */
    uint8_t  gold[6];    /* 0x64: gold carried, u48le, shown as "G.P.", capped at
                            999999999999 by the saturating add 2000:0CB7. CONFIRMED
                            (48-bit print 2000:6520, pool-gold 3000:4512; always 0). */
    uint16_t age_days;   /* 0x6A: elapsed-day counter; every 365 rolls into +1 age
                            (2000:1260). CONFIRMED (inn-stay diff 0->3). */
    uint8_t  unk_6b[4];  /* 0x6B: unknown, always 0, no code refs found. */
} wiz1_record;

/* Whole protected block helpers (the SRAM also holds signatures, settings,
 * checksum and backup; see the save map page on the wiki for the full map). */
typedef struct {
    char     sig1[16];      /* 0x2FB2: "WANDER SWAN WIZ1". CONFIRMED. */
    wiz1_record roster[20]; /* 0x2FC2: character records. */
    /* 0x386E options u16 (bit0 race-name language CONFIRMED; bits 1,2,4,5,6,7,8
     * tested by code, roles unknown; bits 14/15 set by game events, roles
     * unknown), 0x3870 shop stock u8[123] (LIKELY, 0xFF = unlimited),
     * 0x38EC u16 counters cap 9999 (GUESSED monster kills), 0x3BDC roster
     * count (CONFIRMED), 0x3BDD message speed 0-9 (LIKELY), 0x3BDE maze slot
     * flags[20] (LIKELY), 0x40F4 list[10] = 0x0A..0x13 (unknown),
     * 0x4110 "WIZ-S" (unknown), 0x4152 checksum u32 (CONFIRMED),
     * 0x4322 backup (CONFIRMED), 0x7FF0 "2000BANDAI/STING" (CONFIRMED). */
} wiz1_save_note;

#endif
