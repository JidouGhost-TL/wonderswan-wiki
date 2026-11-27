/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kidou Senshi Gundam Vol. 1: Side 7, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Kidou Senshi Gundam Vol.1 - Side 7: save image layout.
 *
 * Cartridge SRAM is 32 KiB. The game keeps its work RAM in SRAM too
 * (DS = 0x1000), so only 0x20-0x1E9 is save data; 0x1FA-0x7FFF is
 * scratch cleared at every power-on (d0a2:0236 path of sram_init).
 * There is ONE save: main block 0x30-0x10C plus an identical backup
 * copy at 0x10D-0x1E9. No checksum: integrity = magic text + range
 * checks (f7c2:0443) + backup restore (f7c2:04fd).
 * After the game is cleared a 12-byte record (tag 0x8000) is also
 * written to the console's internal EEPROM shared area (via
 * d000:003c, function 0x0B over ports BA/BC/BE).
 */
#ifndef GUNDAM1_SAVE_H
#define GUNDAM1_SAVE_H

#include <stdint.h>

/* The on-cartridge layout packs u16 fields at odd offsets; disable padding. */
#pragma pack(push, 1)

/* One per-unit-type battle counter pair (RAM 0AF9-0B04, save 0x4B-0x56).
 * uses: counts battles/actions with that unit type (lin daac0 increments,
 *   resets to 0 past the per-type limit in ROM table 0x410D:0 byte+5).
 * rank: incremented (cap = table byte+4) each time uses overflows; feeds
 *   the battle check at lin da845 (threshold = table byte+3 + rank). */
typedef struct {
    uint8_t uses;   /* battle-use count for unit type k+1 (likely) */
    uint8_t rank;   /* rank level for unit type k+1 (likely) */
} Gundam1UnitCounter; /* 2 bytes */

/* Main save block, SRAM 0x30-0x10C (221 bytes). */
typedef struct {
    uint8_t save_present;   /* 0x30: 1 = save exists; title shows CONTINUE (confirmed) */
    uint8_t episode;        /* 0x31: current episode 1-12, wraps 12->1 (confirmed) */
    uint8_t furthest;       /* 0x32: highest episode 1-12; 13 = cleared (confirmed) */
    uint8_t scene;          /* 0x33: scene index in episode, fed to scene loader (likely) */
    uint8_t cleared;        /* 0x34: 1 once cleared (ep 1 + furthest 13); 3rd menu item (likely) */
    uint8_t bonus_ok;       /* 0x35: 1 = clear record reached internal EEPROM (confirmed) */
    uint8_t level[3];       /* 0x36: shooting/melee/reaction level = 20 + total/100, <=99 (confirmed) */
    uint16_t shoot_gain;    /* 0x39: shooting pts this episode; folded into total at end (likely) */
    uint16_t shoot_total;   /* 0x3B: shooting proficiency total, <=9999 (confirmed) */
    uint16_t melee_gain;    /* 0x3D: melee pts this episode (likely) */
    uint16_t melee_total;   /* 0x3F: melee proficiency total, <=9999 (confirmed) */
    uint16_t react_gain;    /* 0x41: reaction pts this episode (likely) */
    uint16_t react_total;   /* 0x43: reaction proficiency total, <=9999 (confirmed) */
    uint16_t trust;         /* 0x45: trust value; branches test 40/60/70/80/100 (confirmed) */
    uint8_t unlock[4];      /* 0x47: flags adding list entries 0x0F/0x0E/0x11/... (likely) */
    Gundam1UnitCounter unit[6]; /* 0x4B: per-unit-type uses/rank pairs (likely) */
    uint16_t kills;         /* 0x57: enemies shot down, <=999 (confirmed) */
    uint8_t events[180];    /* 0x59: story/event flags, 0/1 each (confirmed) */
} Gundam1Block; /* 221 bytes */

/* Whole cartridge SRAM image (32 KiB). */
typedef struct {
    uint8_t head[32];       /* 0x00: unused, zero (confirmed) */
    char magic[16];         /* 0x20: "Gundam1_1116_17\0", wiped+rebuilt if mismatch (confirmed) */
    Gundam1Block main;      /* 0x30: the save (confirmed) */
    Gundam1Block backup;    /* 0x10D: identical copy; repairs main on load failure (confirmed) */
    uint8_t gap[16];        /* 0x1EA: unused, never written (likely) */
    uint8_t work[32262];    /* 0x1FA: scratch RAM, cleared at boot (confirmed) */
} Gundam1Sram; /* 32768 bytes */

/* Console internal EEPROM shared record (this game's use only, code-only
 * evidence: never present in the natural save; written only on clear). */
typedef struct {
    uint16_t tag;           /* 0x8000 = this game (likely) */
    uint8_t level[3];       /* shooting/melee/reaction level at clear time (likely) */
    uint8_t all_events;     /* 1 if every episode's event set was complete (likely) */
    uint8_t reserved[6];    /* zero (likely) */
} Gundam1BonusRecord; /* 12 bytes */

#pragma pack(pop)

#endif
