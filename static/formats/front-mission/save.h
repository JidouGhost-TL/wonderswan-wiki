/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Front Mission (WonderSwan Color), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Front Mission (WonderSwan Color) - cartridge SRAM save layout (32 KiB).
 * Medium: cart SRAM only; the console internal EEPROM is never touched.
 * Natural saves: suspend snapshots (battle in progress). Normal LOAD GAME
 * slots 1-4 share the same record layout (code f000:acfe/b03d) but no natural
 * slot save was reached in play; slot fields rest on code evidence.
 * Confidence tags: CONFIRMED (code + diff), LIKELY (strong code or diff),
 * GUESSED (thin evidence), UNKNOWN (no meaning ventured).
 */
#ifndef FRONT_MISSION_SAVE_H
#define FRONT_MISSION_SAVE_H

#include <stdint.h>

/* ---- per-record constants ---- */
#define FM_REC_SIZE   0x740u
#define FM_REC_WORDS  0x39fu          /* LE words covered by the checksum */
#define FM_INV_SAVED  486             /* inventory bytes stored per record */
#define FM_INV_TOTAL  0x35eu          /* 862 work slots at SRAM 0x3283 */

/* Record bases (ROM table f000:b374): slots 1-4 then suspend. */
#define FM_SLOT1_BASE 0x58f2u
#define FM_SLOT2_BASE 0x6032u
#define FM_SLOT3_BASE 0x6772u
#define FM_SLOT4_BASE 0x6eb2u
#define FM_SUSP_BASE  0x75f2u

/* ---- battle unit (suspend block 0x4cea, 32 x 94 bytes) ---- */
typedef struct {
    uint8_t  present;   /* +0x00: 0x00 active, 0xff empty slot. CONFIRMED (spawn 4c3f writes 0; empties all-ff) */
    uint8_t  map_x;     /* +0x01: map column. CONFIRMED (plot 4bfd tile=row*W+col; spawn 4c3f; move diffs) */
    uint8_t  map_y;     /* +0x02: map row. CONFIRMED (same) */
    uint8_t  unk03;     /* +0x03: changes when the unit moves (facing/sub-pos?). GUESSED (move diff) */
    uint8_t  unk04;     /* +0x04: zero in saves. UNKNOWN */
    uint8_t  unk05;     /* +0x05: changes when the unit moves. GUESSED (move diff) */
    uint8_t  rest06[0x1a]; /* +0x06..+0x1f: per-unit battle state. UNKNOWN */
    uint8_t  link20;    /* +0x20: rewritten on CONTINUE from mech byte +5 (4bcb; halved if +0x34==-1).
                           Empty slots flip ff->00 through a load cycle. CONFIRMED */
    uint8_t  rest21[0x02]; /* +0x21..+0x22. UNKNOWN (player units echo mech id word here) */
    uint8_t  act23;     /* +0x23: player unit 0: 1->0 after acting. GUESSED: remaining-action flag */
    uint8_t  rest24[0x10]; /* +0x24..+0x33. UNKNOWN */
    int16_t  status34;  /* +0x34: -1 for empty/inactive (4bcb checks -1). LIKELY status word */
    uint8_t  rest36[0x28]; /* +0x36..+0x5d. UNKNOWN */
} fm_unit_t; /* sizeof = 0x5e */

/* ---- suspend battle header (0x58aa, 8 bytes) + extra copy ---- */
typedef struct {
    uint16_t turn;      /* 0x58aa current turn (RAM 0x15c0). CONFIRMED (code + turn 4->5 diff) */
    uint8_t  view[4];   /* 0x58ac battle state (RAM 0x15d1-4; 9c35 inits last two to 5,6). GUESSED */
    uint8_t  map_w;     /* 0x58b0 map width (RAM 0x1613; ROM/setup constant per map).
                           CONFIRMED (stride/area/clamp code 4bfd/2f04/52a7; constant over turns) */
    uint8_t  map_h;     /* 0x58b1 map height (RAM 0x1614). CONFIRMED (same) */
} fm_susp_head_t;

/* ---- save record (0x740 bytes) ---- */
typedef struct {
    uint8_t  id_lo[2];  /* save bytes 0-1: mech id word (work +0x00). LIKELY */
    uint8_t  slot_no;   /* save byte 2: slot number 1-19 (work +0x02). CONFIRMED */
    uint8_t  w1[2];     /* save bytes 3-4: work +0x03..+0x04. byte 3 varies in battle. UNKNOWN */
    uint8_t  body[11];  /* save bytes 5-15: work +0x0f..+0x19 (varies in battle). UNKNOWN */
    uint8_t  equip[8];  /* save bytes 16-23: work +0x05..+0x0c. UNKNOWN */
} fm_mech_t; /* 24 bytes; work bytes +0x0d..+0x0e are NOT saved. Packing CONFIRMED 19/19 pre/post-save */

typedef struct {
    uint16_t present;   /* saved RAM +0x00: nonzero = in party. Value is ROM-overwritten on
                           load (b453), so only nonzero-ness survives. CONFIRMED */
    uint16_t id2;       /* saved RAM +0x1e: second id word (0 in saves). UNKNOWN */
    uint8_t  attr[5];   /* saved RAM +0x19..+0x1d (0 in saves). UNKNOWN */
    uint16_t exp[4];    /* saved RAM +0x13,+0x11,+0x15,+0x17: experience words feeding
                           pilot_level sum->ROM table. CONFIRMED (53b7/2510) */
} fm_pilot_t; /* 17 bytes; RAM bytes +0x02..+0x10 come from ROM on load, not from save */

typedef struct {
    uint16_t w0, w1, w2; /* from RAM 0x1941[i], 0x195f[i], 0x197d[i]. Row 0 feeds pilot 1
                            (+2/+4) on load (b2c9). UNKNOWN purpose */
} fm_tabrow_t;

typedef struct {
    uint16_t checksum;  /* +0x000: sum of the 0x39f LE words at +0x002..+0x73f mod 0x10000.
                           CONFIRMED (writer acfe:ad61, checkers acc9/b069, 28-image proof) */
    uint32_t money;     /* +0x002: credits, cap 0xffffff (4b03/4b2f). CONFIRMED */
    char     hero[16];  /* +0x006: hero name, ASCII NUL-padded ("Roid"). CONFIRMED */
    uint16_t flags[6];  /* +0x016: progress flag words; new game sets [0]=0x20. LIKELY */
    uint8_t  turns[30]; /* +0x022: turns each finished mission took (0xff if 256+). LIKELY */
    uint8_t  mission;   /* +0x040: mission number from 0. CONFIRMED */
    uint8_t  part;      /* +0x041: sub-stage within mission (selects area). LIKELY */
    uint8_t  blk1602[17]; /* +0x042: RAM 0x1602 block, written at mission setup (e000:2812
                             dispatch), static across turns. UNKNOWN purpose */
    fm_mech_t  mech[19];  /* +0x053 */
    char     mechnames[19][9]; /* +0x21b: '@'-terminated ASCII. Only 18 ROM defaults
                             (e000:27b6, CX=0x12); "Supply Car" overflows slot 17 into 18. CONFIRMED */
    fm_pilot_t pilot[18]; /* +0x2c6: pilots 1-18 (RAM 0x1676 idx 1..18; idx 19-20 exist but unsaved) */
    uint8_t  inv[FM_INV_SAVED]; /* +0x3f8: counts for the 486 ROM-selected items (of 862).
                             Selection = ROM item entry +0x12 bit1 clear (b02b/0388). CONFIRMED */
    uint8_t  area;       /* +0x5de: area value (RAM 0x15d5; ROM table 5548[part]). LIKELY */
    fm_tabrow_t tab[14]; /* +0x5df: 14x3 words. UNKNOWN purpose */
    uint8_t  pad[269];   /* +0x633: zero padding to 0x740. CONFIRMED (zeros in all saves) */
} fm_record_t; /* sizeof = 0x740 */

/* ---- whole image ---- */
typedef struct {
    uint8_t  work[0x4122];   /* 0x0000: battle/map buffers incl. mech table, names, inventory. Wiped on
                                return to title. NOT save data (but its 0x4122 map holds occupancy). CONFIRMED */
    uint8_t  occ[0x3c8];      /* 0x4122: tile occupancy scratch DURING battle (unit idx|0x80 at
                                tile row*W+col, written by 4bfd; 8/8 active units match in
                                pre-save work). Zero at title; NOT part of the save. CONFIRMED */
    fm_unit_t unit[32];      /* 0x4cea: battle units. No checksum. CONFIRMED */
    fm_susp_head_t susp;     /* 0x58aa */
    uint8_t  extracopy[64];  /* 0x58b2: copy of 0x7e4e block. CONFIRMED (always zero) */
    fm_record_t slot[4];     /* 0x58f2,0x6032,0x6772,0x6eb2: LOAD GAME slots (empty in saves) */
    fm_record_t susp_rec;    /* 0x75f2: suspend record */
    uint16_t sig[4];         /* 0x7d32: 0x2222,0x5555,0x8888,0xaaaa. CONFIRMED */
    uint16_t used[5];        /* 0x7d3a: 0=empty else (mission+1)<<8|area. Suspend one-shot. CONFIRMED */
    uint8_t  level[4];       /* 0x7d44: menu level per slot (copy of lastlevel). LIKELY */
    uint8_t  lastlevel;      /* 0x7d48: level of last saved pilot slot (quirk, see ser_pilots). CONFIRMED code */
    uint8_t  gap7d49[0x103]; /* 0x7d49: unused zeros. LIKELY */
    uint8_t  menumode;       /* 0x7e4c: 0 none, 1 slots, 2 suspend. CONFIRMED */
    uint8_t  lastslot;       /* 0x7e4d: last used slot 0-3. CONFIRMED */
    uint8_t  extra[64];      /* 0x7e4e: copied to suspend; NO other writer in code; always zero.
                                Effectively unused. CONFIRMED (refs) */
    uint8_t  tail[0x172];    /* 0x7e8e: unused zeros. LIKELY */
} fm_save_t; /* sizeof = 0x8000 */

#endif
