/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Super Robot Taisen Compact (Rev 2), from the
 * JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Super Robot Taisen Compact (Rev 2) - cartridge SRAM save format.
 * SRAM size: 32 KiB (0x0000-0x7FFF). Little-endian. No text in fixed encoding
 * is stored (no names); all multi-byte integers are unsigned little-endian.
 *
 * Four slots: slot 0 = mid-battle (map) save; slots 1-3 = between-map saves
 * holding the same "common" fields minus the map-only parts. Slot address
 * tables live in ROM at d000:95e0-9650; writer d000:9658+d000:98a8, loader
 * d000:9b0c+d000:9d6c, checksum d000:a0ce, boot check d000:9f96.
 */
#ifndef SRTC_SAVE_H
#define SRTC_SAVE_H

#include <stdint.h>

/* On-disk layout has no padding. */
#if defined(_MSC_VER)
#pragma pack(push, 1)
#else
#pragma pack(push, 1)
#endif

#define SRTC_SRAM_SIZE   0x8000u
#define SRTC_FORMAT_MARK 0x007Bu   /* written at 0x3CC9 + copy 0x7FE7 */
#define SRTC_EMPTY_MARK  0xFFFFu   /* slot mark/checksum of an empty slot */
#define SRTC_NMAP_UNITS  54u
#define SRTC_NROBOTS     96u
#define SRTC_NPILOTS     96u
#define SRTC_NT38C5      336u

/* ---- map unit: 54 x 59 bytes at slot0+0x5A (file 0x3D27), live copy in
 * work RAM (SRAM 0x2089). Writer d000:96de loop skips +0x0B/+0x0C. ---- */
typedef struct {
    uint8_t side_acted;   /* +0x00: 0x00 player, 0x09 enemy; bit 0x20 = has acted this turn (confirmed: set on units that acted, comparing an earlier save to a later one) */
    uint8_t status;       /* +0x01: bit 0x80 = slot in use (0x00 = empty slot), bit 0x01 player-side flag, bit 0x02 unknown status bit (confirmed layout, bit meanings likely) */
    uint8_t unk02[4];     /* +0x02: always 0 in natural saves (guessed: unused) */
    uint8_t ref_a;        /* +0x06: player units: robot number (doubled with +0x07; matches roster entry, confirmed); enemies: varies (unknown) */
    uint8_t ref_b;        /* +0x07: player units: robot number (confirmed); enemies: varies (unknown) */
    uint8_t group;        /* +0x08: unit type/group id, shared per enemy group (likely: 04/05 enemy groups, own index for players) */
    uint8_t robot_index;  /* +0x09: robot roster index (0xFF = none); exact match for all 7 deployed player units + enemy ace (confirmed) */
    uint8_t unk0a;        /* +0x0A: 0xFF in all records (guessed: unused) */
    uint8_t nosave0b;     /* +0x0B: NOT saved (writer skips; left as-is), 0 in saves (confirmed by code) */
    uint8_t nosave0c;     /* +0x0C: NOT saved (writer skips; left as-is), 0 in saves (confirmed by code) */
    uint8_t level;        /* +0x0D: unit level (likely: 0->1 on unit 0 in a later save, with EN refill = level-up) */
    uint8_t unk0e[4];     /* +0x0E: always 0 (guessed: unused) */
    uint8_t pos_x;        /* +0x12: map X tile (confirmed: moved enemies, comparing an earlier save to a later one) */
    uint8_t pos_y;        /* +0x13: map Y tile (confirmed: moved enemies, comparing an earlier save to a later one) */
    uint16_t hp;          /* +0x14: current HP (confirmed: drops after combat, comparing an earlier save to a later one) */
    uint16_t en;          /* +0x16: current EN (confirmed: 106->110 = max on level-up) */
    uint16_t max_hp;      /* +0x18: max HP (confirmed: constant per unit, HP<=max) */
    uint16_t max_en;      /* +0x1A: max EN (confirmed: EN refills to this) */
    uint8_t upg_a;        /* +0x1C: upgrade value, mirrors roster robot +0x03 of deployed unit (confirmed: exact match all 7) */
    uint8_t upg_b;        /* +0x1D: upgrade value, mirrors roster robot +0x04 (confirmed) */
    uint8_t upg_c;        /* +0x1E: upgrade value, mirrors roster robot +0x05 (confirmed) */
    uint8_t upg_d;        /* +0x1F: upgrade value (units 0/1 hold 0x02 while roster +0x06 is 0; likely) */
    uint8_t ammo[8];      /* +0x20: per-weapon ammo counters (likely: 0x0A->0x09, 0x03->0x02 etc. after attacks, comparing an earlier save to a later one) */
    uint8_t unk28[3];     /* +0x28: always 0 (guessed: unused) */
    uint8_t exp_lo;       /* +0x2B: rises in combat (0->1, 4->5, 0->4, 0->14; guessed: experience/kill-related) */
    uint8_t unk2c[4];     /* +0x2C: always 0 (guessed: unused) */
    uint8_t slot_no;      /* +0x30: unit index+1 for units 1-17, 0x00 for unit 0 (likely: deployment number) */
    uint8_t unk31[3];     /* +0x31: 0xFF (guessed: unused) */
    uint8_t protagonist;  /* +0x34: 0x01 only on unit 0, else 0xFF (guessed: protagonist/commander marker) */
    uint8_t unit_index;   /* +0x35: unit array index (units 13/14 hold index+1; reason unknown; likely) */
    uint8_t unk36;        /* +0x36: 0xFF (guessed: unused) */
    uint8_t wave_a;       /* +0x37: reinforcement/spawn group marker (guessed: 0x07 on NE enemy group, else 0) */
    uint8_t wave_b;       /* +0x38: reinforcement/spawn group marker (guessed: 0x06 on NE group, 0x02 on E group, else 0) */
    uint8_t unk39[2];     /* +0x39: 0x0A 0x0A on units 0-16, 0 on unit 17 (guessed: unknown) */
} srtc_map_unit; /* 59 bytes */

/* ---- map pilot: 54 x 15 bytes at slot0+0xCCC (file 0x4999), live SRAM 0x2CFB ---- */
typedef struct {
    uint8_t side;         /* +0x00: 0x00 player, 0x01 enemy (confirmed; unit 13 NPC ally is the 1 exception) */
    uint8_t unk01;        /* +0x01: always 0 (guessed: unused) */
    uint8_t pilot_no;     /* +0x02: pilot number (confirmed: matches roster entry via +0x03) */
    uint8_t roster_index; /* +0x03: pilot roster index, 0xFF = none/enemy generic (confirmed: 9 exact pilot+exp matches) */
    uint8_t rank;         /* +0x04: small int 0-5 (guessed: level or kill count) */
    uint16_t exp;         /* +0x05: experience (likely: equals roster exp for players; rises after fights, comparing an earlier save to a later one) */
    uint8_t unk07[2];     /* +0x07: always 0 (guessed: unused) */
    uint8_t morale;       /* +0x09: morale/気力, starts at 100 (likely: 100->101..103 after fights) */
    uint8_t spirit[4];    /* +0x0A: nonzero patterns per pilot (guessed: spirit-command state) */
    uint8_t unk0e;        /* +0x0E: always 0 (guessed: unused) */
} srtc_map_pilot; /* 15 bytes */

/* ---- robot roster: 96 x 15 bytes (slot0+0xFF6 / common+0x2C), live SRAM 0x3025.
 * Built by d000:890e from ROM tables (robot numbers d000:884e; combiner links
 * and enemy forms hard-coded). ---- */
typedef struct {
    uint8_t owned;        /* +0x00: 0x01 owned by player, 0x00 not (confirmed: 7 owned on map 1, none at format time) */
    uint8_t robot_no;     /* +0x01: robot number from ROM table (confirmed by init code) */
    uint8_t form;         /* +0x02: current form (confirmed: == number except combiners/transformers per 890e) */
    uint8_t upg[4];       /* +0x03: upgrade levels (likely: nonzero only on 5 pre-upgraded robots; mirrored into map units) */
    uint8_t unk07[3];     /* +0x07: always 0 (guessed: further upgrade slots) */
    uint8_t link[5];      /* +0x0A: combination component robot numbers, 0xFF = none (confirmed by 890e: Getter 12/0F/13 etc.) */
} srtc_robot; /* 15 bytes */

/* ---- pilot roster: 96 x 8 bytes (slot0+0x1596 / common+0x5CC), live SRAM 0x35C5.
 * Built by d000:890e: number from ROM d000:88ae, exp = ROM word * 25. ---- */
typedef struct {
    uint8_t flags;        /* +0x00: bit 0x03?; bit 0x08 = ROM pilot trait (confirmed by 890e pilot-table check) */
    uint8_t robot_no;     /* +0x01: assigned/personal robot number, 0xFF = none (likely: 10 assigned on map 1; map deployment may differ) */
    uint8_t pilot_no;     /* +0x02: pilot number from ROM table, 0xFF = empty (confirmed by init code) */
    uint16_t exp;         /* +0x03: experience = ROM base * 25 at init (confirmed by 890e; all values divisible by 25) */
    uint8_t unk05[3];     /* +0x05: always 0 (guessed: unused) */
} srtc_pilot; /* 8 bytes */

/* ---- table_38c5: 336 x 3 bytes (slot0+0x1896 / common+0x8CC), live SRAM 0x38C5 ---- */
typedef struct {
    uint8_t zero0;        /* always 0 (confirmed) */
    uint8_t level;        /* 0x00 at boot; 0x02/0x03 in 5 groups of 3-5 entries granted during new-game setup (guessed: upgrade count) */
    uint8_t value;        /* static ROM-derived value 0-20 (confirmed static per entry; guessed: max ammo) */
} srtc_t38c5; /* 3 bytes */

/* ---- common part shared by all 4 slots (slots 1-3 layout; slot 0 embeds it
 * after the map-only header: funds@slot+0, total@slot+0x32, story@slot+0x34,
 * owner@slot+0x54, robots@slot+0xFF6, pilots@slot+0x1596, t38c5@slot+0x1896,
 * t3cb5@slot+0x1C86) ---- */
typedef struct {
    uint32_t funds;       /* +0x00: money 資金 (likely: 0 = screen 0; cleared at new game d000:9548) */
    uint16_t total_turns; /* +0x04: turns over whole game from 0 (likely: 2->3 across saves; cleared at new game) */
    uint8_t story[32];    /* +0x06: story/scenario progress flags, from RAM 0x08CE (guessed) */
    uint16_t birth_year;  /* +0x26: console owner birth year, binary (confirmed: BCD convert d000:93b4; 0 = no profile) */
    uint8_t birth_month;  /* +0x28: owner birth month (confirmed) */
    uint8_t birth_day;    /* +0x29: owner birth day (confirmed) */
    uint8_t sex;          /* +0x2A: owner sex 0-2 (confirmed: range check) */
    uint8_t blood;        /* +0x2B: owner blood type 0-4 (confirmed: range check) */
    srtc_robot robots[SRTC_NROBOTS];   /* +0x2C */
    srtc_pilot pilots[SRTC_NPILOTS];   /* +0x5CC */
    srtc_t38c5 t38c5[SRTC_NT38C5];     /* +0x8CC */
    uint8_t t3cb5[20];    /* +0xCBC: 20 bytes, all 0 in natural saves (guessed: unknown purpose) */
} srtc_common; /* 0xCD0 bytes */

/* ---- slot 0 (map save) data ---- */
typedef struct {
    uint32_t funds;       /* +0x00 (=file 0x3CCD): money (likely) */
    uint16_t var_248;     /* +0x04: from RAM 0x0248, used as index by f000:3189 (guessed: map script cursor) */
    uint16_t map_state;   /* +0x06: map state bits 0x1000; loader ORs 0x0400 (guessed) */
    uint16_t map_turn;    /* +0x08: current map turn from 0 (likely: screen shows +1) */
    uint8_t map_flags[32];/* +0x0A: from RAM 0x08AE; 2 bytes set in saves (guessed: map event flags) */
    uint8_t cursor_y;     /* +0x2A (=file 0x3CF7): map cursor Y from RAM 0x02FB, init 4 (confirmed: right-press save changed only X) */
    uint8_t cursor_x;     /* +0x2B (=file 0x3CF8): map cursor X from RAM 0x02FA, init 7 (confirmed: +1 after one right step) */
    uint16_t map_vars[3]; /* +0x2C: from RAM 0x0912/4/6, all 0 (guessed) */
    uint16_t total_turns; /* +0x32: total turns (likely) */
    uint8_t story[32];    /* +0x34: story flags (guessed) */
    uint16_t birth_year;  /* +0x54 (confirmed, see srtc_common) */
    uint8_t birth_month;  /* +0x56 */
    uint8_t birth_day;    /* +0x57 */
    uint8_t sex;          /* +0x58 */
    uint8_t blood;        /* +0x59 */
    srtc_map_unit units[SRTC_NMAP_UNITS];   /* +0x5A */
    srtc_map_pilot mpilots[SRTC_NMAP_UNITS]; /* +0xCCC */
    srtc_robot robots[SRTC_NROBOTS];   /* +0xFF6 */
    srtc_pilot pilots[SRTC_NPILOTS];   /* +0x1596 */
    srtc_t38c5 t38c5[SRTC_NT38C5];     /* +0x1896 */
    uint8_t t3cb5[20];    /* +0x1C86: last 10 bytes (file 0x595D-0x5966) outside slot checksum (confirmed) */
} srtc_slot0_data; /* 0x1C9A bytes */

/* ---- whole SRAM image ---- */
typedef struct {
    uint8_t work[0x3CC9]; /* 0x0000: live work memory, not checksummed (confirmed) */
    uint16_t format_mark; /* 0x3CC9: 0x007B (confirmed) */
    uint16_t global_cksum;/* 0x3CCB: sum over 0x3CCD-0x7FDC (confirmed) */
    srtc_slot0_data slot0;/* 0x3CCD */
    uint16_t slot0_mark;  /* 0x5967: 0x007B used / 0xFFFF empty (confirmed) */
    uint16_t slot0_cksum; /* 0x5969: sum over 0x3CCD-0x595C (confirmed) */
    srtc_common slot1;    /* 0x596B */
    uint16_t slot1_mark;  /* 0x663B (confirmed) */
    uint16_t slot1_cksum; /* 0x663D: sum over 0x596B-0x662A (confirmed) */
    srtc_common slot2;    /* 0x663F */
    uint16_t slot2_mark;  /* 0x730F (confirmed) */
    uint16_t slot2_cksum; /* 0x7311: sum over 0x663F-0x72FE (confirmed) */
    srtc_common slot3;    /* 0x7313 */
    uint16_t slot3_mark;  /* 0x7FE3 (confirmed) */
    uint16_t slot3_cksum; /* 0x7FE5: sum over 0x7313-0x7FD2 (confirmed) */
    uint16_t format_copy; /* 0x7FE7: format mark copy (confirmed) */
    uint16_t global_copy; /* 0x7FE9: global checksum copy (confirmed) */
    uint8_t unused[0x15]; /* 0x7FEB: never written, zero (likely) */
} srtc_sram;

#pragma pack(pop)

#endif
