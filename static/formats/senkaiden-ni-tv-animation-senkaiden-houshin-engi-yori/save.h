/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Senkaiden Ni (TV Animation Senkaiden Houshin Engi Yori, WonderSwan), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Senkaiden Ni (TV Animation Senkaiden Houshin Engi Yori, WonderSwan).
 *
 * One save only. The cartridge has 32 KB SRAM; live game state lives at
 * 0x0000-0x26FF, scratch at 0x2700-0x58FF, and the save image is a verbatim
 * copy of 0x0000-0x26FF stored at 0x5900-0x7FFF plus a 2-byte checksum.
 * Saving also writes a 10-byte progress record into the console's internal
 * EEPROM (shared link area, key 6) for other games to read.
 *
 * Writer 6000:4145, loader 6000:419e, checker 6000:41cb, IRAM stash/restore
 * 6000:4333/6000:4354. File offsets below are SRAM image offsets; live
 * offsets are 0x5900 lower (e.g. save 0x6930 == live 0x1030).
 */
#ifndef SENKAIDEN_NI_SAVE_H
#define SENKAIDEN_NI_SAVE_H

#include <stdint.h>

#define SENKAIDEN_SRAM_SIZE   0x8000
#define SENKAIDEN_SAVE_START  0x5900   /* save image = live 0x0000 copied here */
#define SENKAIDEN_SAVE_LEN    0x2700   /* 0x5900..0x7FFF incl. checksum */
#define SENKAIDEN_CHECK_OFF   0x7FFE
#define SENKAIDEN_MAGIC       "000925190422"  /* + 00 FF 00, 15 bytes, ROM 9000:16a8 */

/* ---- character record: 22 x 61 bytes at 0x69C6, id = index+1 ---- */
typedef struct {
    uint8_t  id;            /* +0x00 char number 1..22. confirmed: code 6000:1906 writes loop index */
    uint8_t  unk_01;        /* +0x01 from ROM table (values 0..4), never written by init. guessed */
    uint8_t  unk_02;        /* +0x02 from ROM table, always 0 in saves. guessed */
    uint8_t  nibbles;       /* +0x03 hi=table[6] lo=table[7], likely class/element+type. guessed: code 6000:1906 */
    uint8_t  level;         /* +0x04 level; hero=1 matches field menu LV:1. likely: code 6000:1906, screenshot */
    uint8_t  unk_05;        /* +0x05 from ROM table, always 0, never written by init. guessed */
    uint16_t exp;           /* +0x06 u16 from table[14]; hero=500 (same number as reward total). guessed */
    uint16_t hp_cur;        /* +0x08 current HP; hero 430 matches menu. confirmed: code + screenshot */
    uint16_t ep_cur;        /* +0x0A current EP; hero 38 matches menu. confirmed: code + screenshot */
    uint16_t hp_max;        /* +0x0C max HP. confirmed: code 6000:1906 writes same table value */
    uint16_t ep_max;        /* +0x0E max EP. confirmed: code 6000:1906 */
    uint8_t  stats[7];      /* +0x10..+0x16 battle stats from table (order shuffled in code). likely */
    uint8_t  unk_17;        /* +0x17 cleared to 0 at init, stays 0. guessed */
    uint8_t  skill_count;   /* +0x18 number of nonzero skill entries below. confirmed: code 6000:1906 */
    struct {                /* +0x19..+0x3C 9 entries x 4 bytes */
        uint16_t skill_id;  /* skill number, 0 = empty. likely: code writes table words */
        uint8_t  unk[2];    /* from ROM copy, always 0 in saves. guessed */
    } skills[9];
} senkaiden_char_t;         /* sizeof = 61 (0x3D); index code 6000:71c4: 0x10C6+(id-1)*0x3D */

/* ---- whole SRAM image ---- */
typedef struct {
    /* live area 0x0000-0x26FF (working memory; copied to 0x5900 on save) */
    uint8_t  live_magic[15];      /* 0x0000 marker, rewritten before every save. confirmed: 6000:4145 */
    uint8_t  live_000f;           /* 0x000F always 0. guessed */
    uint8_t  live_zero_0010[32];  /* 0x0010-0x002F always 0 (cleared at new game 6000:7280). confirmed */
    uint8_t  live_flags[4096];    /* 0x0030-0x102F story flags, flag n = bit n&7 of [n>>3]. confirmed: 6000:723a */
    uint8_t  live_money[3];       /* 0x1030 u24le money (field menu 0). likely: 5000:c3bb/c420 */
    uint8_t  live_reward[3];      /* 0x1033 u24le battle/event total, cap 300000. guessed: 6000:1723 */
    uint8_t  live_item_id[48];    /* 0x1036 normal item ids (<0x5B), 0=empty. confirmed: 5000:afea */
    uint8_t  live_item_n[48];     /* 0x1066 counts. confirmed: 5000:afea */
    uint8_t  live_key_id[24];     /* 0x1096 key item ids (>=0x5B). confirmed: 5000:afea */
    uint8_t  live_key_n[24];      /* 0x10AE key counts. confirmed: 5000:b017 */
    senkaiden_char_t live_chars[22]; /* 0x10C6 22 records. confirmed */
    uint8_t  live_1604[128];      /* 0x1604-0x1683 always 0 in all saves. confirmed (survey) */
    uint8_t  live_1684;           /* 0x1684 set to 4 at new game (6000:7280), purpose unknown. guessed */
    uint8_t  live_1685;           /* 0x1685 always 0. guessed */
    uint16_t live_map_id;         /* 0x1686 map id: 0000 corridor, 0100 town, 0280 first room. likely: map-change diffs */
    uint8_t  live_pos_x;          /* 0x1688 tile X. likely: moves with left/right */
    uint8_t  live_pos_y;          /* 0x1689 tile Y. likely: moves with up/down */
    uint8_t  live_cam_x;          /* 0x168A camera/scroll tile X, follows player. likely */
    uint8_t  live_cam_y;          /* 0x168B camera/scroll tile Y. likely */
    uint8_t  live_168c[2];        /* 0x168C-0x168D always 0. guessed */
    uint16_t live_step;           /* 0x168E step/animation counter; load clears low 2 bits of hi byte (3000:038c). likely */
    uint8_t  live_1690;           /* 0x1690 always 0. guessed */
    uint8_t  live_1691;           /* 0x1691 0xFE once (first room load), else 0. guessed */
    uint16_t live_1692;           /* 0x1692 constant 0x08E7 during play. guessed */
    uint8_t  live_1694[2];        /* 0x1694-0x1695 always 0. guessed */
    uint8_t  live_1696;           /* 0x1696 set 0 by 3000:039c. guessed */
    uint8_t  live_1697;           /* 0x1697 always 0. guessed */
    uint16_t live_1698;           /* 0x1698 = 100 (set by 3000:039c). guessed */
    uint16_t live_169a;           /* 0x169A = 1000. guessed */
    uint8_t  live_169c;           /* 0x169C always 0. guessed */
    uint8_t  live_169d;           /* 0x169D =1 only on map 0100 (map flag?). guessed */
    uint8_t  live_map[2802];      /* 0x169E-0x218F current map (attrs, then u16 tiles at +0x1E2);
                                     attr bit 7 set on visited tiles. likely: map-change + walk diffs */
    uint8_t  live_iram_img[1231]; /* 0x2190-0x265E copy of IRAM 0x00D0-0x059E at save time. confirmed: 6000:4333 */
    uint8_t  live_bank_c2;        /* 0x265F ROM bank reg C2 (0xE4). confirmed: 6000:434d */
    uint8_t  live_bank_c3;        /* 0x2660 ROM bank reg C3 (0xEF). confirmed: 6000:434d */
    uint8_t  live_2661[0x9F];     /* 0x2661-0x26FF zero padding (in copy range). guessed */
    uint8_t  scratch[0x3200];     /* 0x2700-0x58FF work memory, NOT saved (changes every frame).
                                     0x2E10-0x2E13: owner-name check record (AC,count,flag,xor). likely: 3000:58d0 */
    /* save image 0x5900-0x7FFF = copy of live 0x0000-0x26FF + checksum */
    uint8_t  save_copy[0x26FE];   /* 0x5900-0x7FFD copy of live 0x0000-0x26FD (checksum
                                     overwrites the copy of live 0x26FE-0x26FF). confirmed: 6000:4175 */
    uint8_t  checksum_lo;         /* 0x7FFE accumulator A. confirmed: recomputed, 3 distinct values */
    uint8_t  checksum_hi;         /* 0x7FFF accumulator B. confirmed */
} senkaiden_sram_t;

/* Checksum over save_copy (0x5900-0x7FFD, 0x26FE bytes):
 *   A = 0; B = 0;
 *   for each byte b: B = 2*B (8-bit); A += b (8-bit); B += A (8-bit);
 * Code: writer 6000:417f-4189, checker 6000:41f5-41ff (SUB AX,[7FFE], ZF=valid).
 * Boot 6000:0ef0 clears all 32 KB when magic or checksum mismatches. */

/* ---- internal EEPROM link area (2 KB image; game uses bytes 0x00-0x17) ---- */
typedef struct {
    uint8_t  lru[7];              /* 0x00 recency of 7 shared records (0=newest). confirmed: F000:01d9 */
    uint8_t  reserved[5];         /* 0x07-0x0B zero. guessed */
    uint16_t key;                /* 0x0C record key, 6 = this game. confirmed: 3000:587e BX=6 */
    uint8_t  flags_9001[3];      /* 0x0E bits 0-21 = story flags 9001-9022. confirmed: 3000:02ae loop */
    uint8_t  reserved2;          /* 0x11 always 0 (no flag writes here). confirmed: code */
    uint8_t  bits;               /* 0x12 b0=item70 b1=item72 b2=item6F b3=item71 b4=flag8050
                                    b5=flag8051 b6=flag8052 b7=flag8000. confirmed: 3000:02ae */
    uint8_t  reserved3[3];       /* 0x13-0x15 always 0. confirmed: code */
    uint8_t  version;            /* 0x16 always 8. confirmed: 3000:587e */
    uint8_t  xor_check;          /* 0x17 XOR of the 9 bytes at 0x0E-0x16. confirmed: 3000:587e */
} senkaiden_ieep_link_t;
/* Written only when the 10 data bytes differ (3000:587e compares via 3000:5848
 * read-back, AX=2 skip / AX=0x0B write through F000:0020). Bytes 0x18-0x5F are
 * the other 6 shared records (unused here); 0x60+ is console owner data. */

#endif
