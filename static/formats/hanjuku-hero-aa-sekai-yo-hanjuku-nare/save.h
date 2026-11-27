/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Hanjuku Hero: Aa, Sekai yo Hanjuku Nare...!!, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Hanjuku Hero: Ah Sekai yo Hanjuku Nare.. -- cart SRAM layout.
 * Medium: 32 KiB cartridge SRAM. Internal EEPROM is never touched by the save
 * (identical across every image examined). File n (0-4) lives at
 * 0x102B + n*0xA80; its backup copy is at +0x3480 (4000:c128/c13a/c0c0).
 * Each field comment: meaning, encoding, evidence, confidence. */

#ifndef HANJUKU_SAVE_H
#define HANJUKU_SAVE_H

#include <stdint.h>

#pragma pack(push, 1)  /* byte-exact maps, no padding */

/* One unit record: RAM D000 + i*0x20, 32 records (file+0x140, sram 0x116B).
 * Confirmed offsets from 4000:b3e9 (record walk); meanings mostly guessed. */
typedef struct {
    uint8_t  type;       /* unit type id, 0xFF = empty slot. b3e9 tests !=0xFF. confirmed */
    uint8_t  unk01;      /* 0x30 on map-placed units, 0x00 on garrisoned ones. b3e9 requires 0 for castle scan. guessed */
    uint8_t  unk02_07[6];/* always 00 FF FF FF + 2 id-ish bytes. unknown */
    uint16_t x;          /* map X coordinate (u16le). 0 on garrisoned units. guessed */
    uint16_t y;          /* map Y coordinate (u16le). 0 on garrisoned units. guessed */
    uint8_t  unk0c_0d[2];/* small ints. unknown */
    uint8_t  flag0e;     /* nonzero on all 4 observed units; b3e9 counts +0xE!=0 records. likely */
    uint8_t  unk0f_11[3];/* unknown */
    uint8_t  flag12;     /* b3e9 requires !=0xFF for the flagged count. likely */
    uint8_t  unk13_15[3];/* unknown */
    uint8_t  castle;     /* stationed castle index (b3e9 compares with castle loop index). confirmed */
    uint8_t  unk17[9];   /* unknown (holds duplicate X/Y at +0x18/+0x1A on map units) */
} unit_rec_t;            /* 0x20 bytes */

/* One general record: RAM D400 + i*0x20, 34 records (file+0x540, sram 0x156B).
 * Layout from byte patterns + one-month diff (coords fill in, a record spawns);
 * code users identified early (4000:3bce/4212/4870, not re-verified). guessed. */
typedef struct {
    uint8_t  id;         /* general id, 0xFF = empty slot. guessed */
    uint8_t  unk01;      /* 0x00 (0x20 on the one active/map record). guessed */
    uint8_t  unk02;      /* 0x01 const on used records. guessed */
    uint8_t  pad03_05[3];/* FF FF FF const. likely */
    uint16_t unk06;      /* u16le (0x001B-0x003B). guessed: sprite or home slot */
    uint16_t x;          /* map X (0 until the general deploys). guessed */
    uint16_t y;          /* map Y (0 until the general deploys). guessed */
    uint8_t  unk0c;      /* 0x06 const on used records. guessed */
    uint8_t  unk0d;      /* 0x00/0x05. guessed */
    uint8_t  unk0e_0f[2];/* unknown */
    uint8_t  unk10;      /* small value, changes monthly. guessed */
    uint8_t  unk11;      /* 0x00. unknown */
    uint8_t  unk12;      /* 0x00. unknown */
    uint8_t  unk13;      /* 0x01-0x05, changes monthly. guessed */
    uint8_t  unk14_15[2];/* 0x00. unknown */
    uint8_t  slot;       /* 0x01-0x06 roster slot (counts up with record index). guessed */
    uint8_t  unk17_1f[9];/* 0x00. unknown */
} general_rec_t;         /* 0x20 bytes */

/* One castle record: RAM D840 + i*0x10, 16 records (file+0x980, sram 0x19AB). */
typedef struct {
    uint8_t  owner;      /* owner side: 1 = player (b3e9 counts ==1), else 0/2/4. confirmed */
    uint8_t  flag01;     /* 0/1. unknown */
    uint8_t  unk02_03[2];/* 0x00. unknown */
    uint8_t  best_unit;  /* strongest garrisoned unit type (b3e9 max-scan); 0xFD default. confirmed */
    uint8_t  best_rate;  /* its ROM-table rating (b3e9). confirmed */
    uint8_t  const_ff;   /* 0xFF const. likely */
    uint8_t  unk07_0b[5];/* 0x00. unknown */
    uint8_t  unk0c;      /* 0/1/2. unknown */
    uint8_t  months_left;/* monthly countdown, decrements by 1 each month (diff). likely */
    uint8_t  unk0e_0f[2];/* 0x00. unknown */
} castle_rec_t;          /* 0x10 bytes */

/* One save file: 0xA80 bytes. Written by 4000:c13a from RAM, read by 4000:c1bd. */
typedef struct {
    uint8_t  status;     /* 0 = empty; 1 = saved via menu path b962 (load takes branch FE when scenario!=0);
                            2 = normal save (map menu 615a); bit 0x10 = damaged (c0c0). confirmed */
    /* --- campaign scalars: copy of RAM CC4E (0x2F bytes, c13a:c160) --- */
    uint8_t  scenario;   /* chapter id, 0 = chapter 1 (shown as だい1わ). index into ROM tables (b3e9/bbec). confirmed */
    uint8_t  cc4f;       /* unknown campaign byte (compared with 3 by 4000:44e5). guessed */
    uint8_t  year;       /* campaign year, 1-based (screen 1ねん). new game = 1 (2000:d1d2). confirmed */
    uint8_t  month;      /* month, 0-based (3 = 4のつき). new game = 3; month+1 after one month (diff). confirmed */
    uint8_t  cc52;       /* unknown (0x21; 0xBE after a month). unknown */
    uint8_t  cc53;       /* unknown (0x03; 0x00 after a month). unknown */
    uint8_t  cc54;       /* unknown, checkpointed by beef/bf40 (0x02 -> 0x04). guessed */
    uint8_t  cc55_57[3]; /* unknown, change monthly. unknown */
    uint8_t  cc58_59[2]; /* 0x00 (cc59 = 1 after a month). unknown */
    uint8_t  cc5a_5b[2]; /* 0x7D 0x7C (cc5b -> 0 after a month). unknown */
    uint8_t  cc5c;       /* unknown (0x04; bf40 forces 0xFF on chapter retry). guessed */
    uint8_t  cc5d_5e[2]; /* 0x00. unknown */
    uint8_t  cc5f;       /* 0xE1. unknown */
    uint16_t cc60;       /* cleared by continue entry (2000:d6d2); 0 in saves. likely */
    uint16_t cc62;       /* cleared by continue entry (2000:d6d8); 0 in saves. likely */
    uint8_t  cc64_67[4]; /* 0x00. unknown */
    uint16_t cc68;       /* 592. guessed: map cursor/object X (same scale as unit coords) */
    uint16_t cc6a;       /* 752. guessed: map Y */
    uint16_t cc6c;       /* 736. guessed: map X */
    uint16_t cc6e;       /* 856. guessed: map Y */
    uint8_t  cc70_71[2]; /* 0x01 0x00 (cc70 -> 3 after a month). unknown */
    uint16_t cc72;       /* 150. unknown */
    uint16_t cc74;       /* 912. unknown */
    uint8_t  cc76;       /* 0x02 (-> 1 after a month). unknown */
    uint8_t  ck_year;    /* checkpoint copy of year (beef); 0 = never stored. confirmed */
    uint8_t  ck_month;   /* checkpoint copy of month (beef). confirmed */
    uint8_t  ck_cc54;    /* checkpoint copy of cc54 (beef). confirmed */
    uint8_t  cc7a_7c[3]; /* 0x08 0x3F 0x00 (-> 0 etc. after a month). unknown */
    /* --- name/stats block: copy of RAM CC88 (0x110 bytes, c13a:c16d) --- */
    uint8_t  name[16];   /* lord name, 8 x Shift-JIS (82A0 = あ). default しゅじんこう (ROM 4000:BA25) via b9fc. confirmed */
    uint16_t gold;       /* money in G (100 -> 114 across one month, matches screens). confirmed */
    uint16_t cc9a;       /* unknown u16 (new game 50, save 38; checkpointed; preserved by bf40). guessed */
    uint16_t cc9c;       /* unknown u16 (new game 0, 1 after a month; checkpointed). guessed */
    uint16_t cc9e;       /* castle-income total over player castles (b3e9 sum; 22). confirmed */
    uint16_t cca0;       /* unit-cost total over D000 records (b3e9 sum; 8). confirmed */
    uint8_t  cca2;       /* player castle count (b3e9; 1). confirmed */
    uint8_t  cca3;       /* unit count, D000 non-FF (b3e9; 4). confirmed */
    uint8_t  cca4;       /* flagged-unit count (+0xE!=0, +0x12!=0xFF) (b3e9; 4). confirmed */
    uint8_t  cca5;       /* unknown index into ROM 7000:F342 -> cca7 (new game 0). guessed */
    uint8_t  cca6;       /* 0x00 padding? unknown */
    uint16_t cca7;       /* ROM-table stat f(cca5) (b3e9; 50). confirmed derivation */
    uint16_t cca9;       /* byte sum of ccab-ccca (b3e9; 8). confirmed */
    uint8_t  ccab[32];   /* 32 byte values ([2,2,2,2,0...]); checkpointed to cd6b (beef). guessed: per-officer funds */
    uint8_t  cccb[33];   /* zeroed by bf40 (0x21 bytes). unknown */
    uint8_t  ccec[16];   /* CCEC-CCFB, all zero. unknown */
    uint16_t ccfc;       /* scenario key from bbec/bc89 (0xFFFF = none). confirmed */
    uint16_t ccfe;       /* scenario value from bbec/bc89 (3 when ccfc == FFFF). confirmed */
    uint16_t cd00;       /* scenario value from bbec/bc89 (0 when ccfc == FFFF). confirmed */
    uint16_t cd02;       /* scenario value from bbec (0 in chapter 1). confirmed */
    uint8_t  cd04[10];   /* CD04-CD0D, all zero. unknown */
    uint8_t  cd0e[32];   /* officer roster (0xFF = empty; non-FF rebuilt by bf40 via 3bbf). likely */
    uint8_t  cd2e[32];   /* checkpoint copy of cd0e (beef). confirmed */
    uint8_t  cd4e[22];   /* zeroed by bf40 (0xB words). unknown */
    uint16_t cd64;       /* checkpoint copy of gold (beef). confirmed */
    uint16_t cd66;       /* checkpoint copy of cc9a (beef). confirmed */
    uint16_t cd68;       /* checkpoint copy of cc9c (beef). confirmed */
    uint8_t  cd6a;       /* checkpoint copy of cca5 (beef). confirmed */
    uint8_t  cd6b[32];   /* checkpoint copy of ccab (beef). confirmed */
    uint8_t  cd8b[5];    /* copy of ccfc-ccff (bbec, 2 words) + trailing byte. confirmed */
    uint8_t  cd90[8];    /* CD90-CD97, all zero. unknown */
    /* --- unit/general tables: copy of RAM D000 (0x840 bytes, c13a:c17b) --- */
    unit_rec_t    units[32];    /* file+0x140 (sram 0x116B). 4 in use. */
    general_rec_t generals[34]; /* file+0x540 (sram 0x156B). 8 in use. */
    /* --- castle table: copy of RAM D840 (0x100 bytes, c13a:c189) --- */
    castle_rec_t  castles[16];  /* file+0x980 (sram 0x19AB). */
} save_file_t;           /* 0xA80 bytes total */

typedef struct {
    uint8_t  signature[32];  /* "01-11-27 V1.50   BANDAI / STING " (c040 vs ROM 7000:F3B0). confirmed */
    uint8_t  last_slot;      /* last file saved/loaded, 0-4 (c13a/c1bd write; 2000:d694 seeds cursor). confirmed */
    uint16_t checksum[5];    /* per-file 16-bit byte sums (c13a/c114). confirmed */
    save_file_t file[5];     /* files at 0x102B + n*0xA80. confirmed */
} save_used_t;

/* Layout checks (all structs are packed byte-maps, no padding). */
#pragma pack(pop)
_Static_assert(sizeof(unit_rec_t) == 0x20, "unit_rec_t");
_Static_assert(sizeof(general_rec_t) == 0x20, "general_rec_t");
_Static_assert(sizeof(castle_rec_t) == 0x10, "castle_rec_t");
_Static_assert(sizeof(save_file_t) == 0xA80, "save_file_t");
#endif /* HANJUKU_SAVE_H */
