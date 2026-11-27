/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of SD Gundam G Generation - Gather Beat 2, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: SD Gundam G Generation - Gather Beat 2, WonderSwan.
 *
 * Medium: cartridge SRAM, 32 KiB. Three save files ("DATA1..3") of 0x1600
 * bytes at SRAM 0x3000, 0x4600, 0x5C00. Everything else in SRAM is work
 * memory; the console's internal EEPROM is unused by this game.
 * Protection: CRC-16/X-25 over bytes 0x0000..0x15FD, stored at +0x15FE.
 * Writer d000:b6bc, filler d000:b6ff, loader d000:b8bc/d000:b919.
 */
#ifndef GB2_SAVE_H
#define GB2_SAVE_H

/* All structs are byte-packed to match the file image. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* ---- per-entry records (in-file layout; work tables may be wider) ---- */

/* Roster entry (list A), 10 bytes saved of a 16-byte work entry (SRAM 0x0BFE).
 * evidence: d000:bacf/d000:bb8b copy; byte1 = map slot (8000:1175);
 * bytes 4/5 = map x/y (d000:d1d5 indexes SRAM 0x07FE by x|y<<5); confidence: likely */
typedef struct {
  u8 unit_id;     /* +0 pilot/unit id? (a save file: 06/02/02/02) */
  u8 map_slot;    /* +1 index into the map-units table (a save file: 3,5,6,4) */
  u8 flags;       /* +2, +3 (a save file: FF FF) */
  u8 pad2[1];
  u8 map_x;       /* +4 map tile x */
  u8 map_y;       /* +5 map tile y */
  u8 ref_lo;      /* +6,+7 id/pointer (a save file: BF02/B602/AD02/A402) */
  u8 ref_hi;
  u8 stat0;       /* +8 (a save file: 09/09/0A/08) */
  u8 stat1;       /* +9 status flags: bit0 set + bits5/6 clear = placed (d000:d1d5) */
} __attribute__((packed)) gb2_roster_t;   /* 80 entries at file+0x0A */

/* Map unit, 32 bytes whole (SRAM 0x1B06).
 * evidence: copied by d000:b6ff, placed by b000:1e54; confidence: likely */
typedef struct {
  u8 side;        /* +0 side/status (a save file: 01/00/01/02; 0 = awaiting orders?) */
  u8 kind;        /* +1 unit kind? */
  u8 raw02[2];    /* +2..+3 */
  u8 roster_idx;  /* +4 roster index 0x50+i (b000:1e54) */
  u8 raw05[18];   /* +5..+0x16 */
  u8 flags17;     /* +0x17 flag bits (b000:1e54 sets/clears bit6, clears bit7) */
  u8 raw18;       /* +0x18 (b000:1e54: stage byte 7) */
  u8 raw19;       /* +0x19 (b000:1e54: stage byte 0) */
  u8 raw1a[6];    /* +0x1A..+0x1F */
} __attribute__((packed)) gb2_map_unit_t; /* 80 entries at file+0x32A */

/* Unit index entry, 10 bytes whole (SRAM 0x158E).
 * evidence: copied by d000:b6ff; byte4 = map slot (b000:1e54); entries 80+
 * mirror the deployed-unit table (SRAM 0x18AE); confidence: likely */
typedef struct {
  u8 raw0[4];     /* +0..+3 (byte3 = level?) */
  u8 map_slot;    /* +4 map slot, 0x50+i entries used (a save file: 03/04/05/06) */
  u8 raw5[5];     /* +5..+9 */
} __attribute__((packed)) gb2_unit_index_t; /* 104 entries at file+0xD2A */

/* Pool entry (list B), 3 bytes saved of a 4-byte work entry (SRAM 0x2506).
 * evidence: d000:bc47/d000:bcce copy; shop list built from byte0 ids by
 * 7000:3c8c (price = table value/5 into RAM 0x0202); 0xFF = empty;
 * confidence: likely */
typedef struct {
  u8 id;          /* +0 item/unit id, 0xFF = empty (a save file: only entry 0 used: 0x87) */
  u8 p1;          /* +1 */
  u8 p2;          /* +2 */
} __attribute__((packed)) gb2_pool_t;     /* 120 entries at file+0x113A */

/* Team record, 32 bytes whole (RAM 0x0504).
 * evidence: copied by d000:b6ff; init by 7000:1a5e; confidence: likely */
typedef struct {
  u8 raw0;        /* +0 */
  u8 team_no;     /* +1 team number or 0xFF if unused */
  u8 raw02[15];   /* +2..+0x10 */
  u8 member[5];   /* +0x11..+0x15 member places, 0xFF = empty */
  u8 raw16[10];   /* +0x16..+0x1F */
} __attribute__((packed)) gb2_team_t;     /* 3 entries at file+0x12A2 */

/* Block D slot, 2 bytes: (count, id). 51 slots (SRAM 0x26E6).
 * evidence: whole copy by d000:b6ff; add/remove/find/clear in
 * 8000:1339/8000:1360/8000:1331/8000:12bd; confidence: likely */
typedef struct {
  u8 count;       /* uses/quantity, 0 = free */
  u8 id;          /* id byte, 0xFF when free */
} __attribute__((packed)) gb2_blockd_t;   /* 51 entries at file+0x132E */

/* Deployed-unit save entry, 3 bytes: bytes (2,4,5) of a 10-byte
 * SRAM 0x18AE record. count = battle_unit_count, only when turn != 0.
 * evidence: d000:bf58 save, d000:bfe1 restore; confidence: likely */
typedef struct {
  u8 b2;          /* work byte 2 */
  u8 map_slot;    /* work byte 4 = map slot (0xFF = none) */
  u8 b5;          /* work byte 5 */
} __attribute__((packed)) gb2_battle_unit_t; /* up to 60 entries at file+0x151B */

/* ---- whole file ---- */
typedef struct {
  u8 magic[2];            /* +0x00 "MT"; else NO DATA (d000:c8f8) confirmed */
  u8 version;             /* +0x02 always 4 (d000:c919) confirmed */
  u8 turn;                /* +0x03 turn 1-99, 0 = between stages (RAM 0x1814) confirmed */
  u8 settings;            /* +0x04 bit0 attack-confirm (0 show/1 skip),
                             bit1 battle-msg (0 auto/1 manual); RAM 0x0642 confirmed */
  u8 stage;               /* +0x05 stage number; file screen prints name (RAM 0x177C) confirmed */
  u32 playtime;           /* +0x06 play time in frames, 75/s, cap 27000000 (RAM 0x0762) confirmed */
  gb2_roster_t roster[80];      /* +0x0A list A likely */
  gb2_map_unit_t map[80];       /* +0x32A map units likely */
  gb2_unit_index_t uindex[104]; /* +0xD2A unit index likely */
  gb2_pool_t pool[120];         /* +0x113A list B likely */
  gb2_team_t teams[3];          /* +0x12A2 teams likely */
  u8 list_c[40];          /* +0x1302 40 shop-count bytes (RAM 0x0680; 1 at new game) likely */
  u32 supply;             /* +0x132A supply points (RAM 0x06A8; new game 90000) confirmed */
  gb2_blockd_t blockd[51];      /* +0x132E block D likely */
  u8 block_e[9];          /* +0x1394 9 bytes from RAM 0x06FC,0x06FE-0x0705 guessed */
  u8 flags[100];          /* +0x139D progress flags (RAM 0x0564); byte 0x1A bit7 =
                             cleared mark (d000:c96b), byte 0x10 bit5 (d000:c990) likely */
  u32 tally0;             /* +0x1401 battle total 0 (SRAM 0x2A00; script-added) likely */
  u32 tally1;             /* +0x1405 battle total 1 (SRAM 0x2A04; script-added) likely */
  u8 block_f[9];          /* +0x1409 9 stage-parameter bytes = ROM table
                             f0ef:stage*9+0xA4 (b000:1243 loader) likely */
  u8 stage_block[256];    /* +0x1412 stage block via *RAM:0x1820 (b000:1548) guessed */
  u16 music_g;            /* +0x1512 value G: music/track id (SRAM 0x2C10;
                             set by b000:11ff/6043, a save file = 0x40) likely */
  u8 wave_h;              /* +0x1514 counter H: reinforcement waves (SRAM 0x2C1A;
                             +1 in b000:185c, cap 99) likely */
  u32 score_i;            /* +0x1515 total I: score tally (SRAM 0x2C1C; d000:b058) likely */
  u16 level_base_j;       /* +0x1519 value J: unit level base (SRAM 0x29F4;
                             added at placement, clamp 1..30 in d000:bfe1) likely */
  gb2_battle_unit_t bunits[60]; /* +0x151B battle unit list (first unit_count) likely */
  u8 unit_count;          /* +0x15CF deployed units = RAM 0x072A (placed - 80) confirmed */
  u8 difficulty;          /* +0x15D0 0 = Normal (RAM 0x0766; 1 on cleared start) confirmed */
  u8 event_pick;          /* +0x15D1 scenario message id (RAM 0x0728; b000:1607) guessed */
  u8 unused[44];          /* +0x15D2 zero (file cleared before write) confirmed */
  u16 crc;                /* +0x15FE CRC-16/X-25 over +0..0x15FD confirmed */
} __attribute__((packed)) gb2_file_t;             /* 0x1600 bytes at SRAM 0x3000/0x4600/0x5C00 */

#endif

/* Layout checks (compile with: gcc -fsyntax-only save.h). */
typedef char gb2_chk_file[sizeof(gb2_file_t) == 0x1600 ? 1 : -1];
typedef char gb2_chk_roster[sizeof(gb2_roster_t) == 10 ? 1 : -1];
typedef char gb2_chk_map[sizeof(gb2_map_unit_t) == 32 ? 1 : -1];
typedef char gb2_chk_uindex[sizeof(gb2_unit_index_t) == 10 ? 1 : -1];
typedef char gb2_chk_pool[sizeof(gb2_pool_t) == 3 ? 1 : -1];
typedef char gb2_chk_team[sizeof(gb2_team_t) == 32 ? 1 : -1];
typedef char gb2_chk_blockd[sizeof(gb2_blockd_t) == 2 ? 1 : -1];
typedef char gb2_chk_bunit[sizeof(gb2_battle_unit_t) == 3 ? 1 : -1];
