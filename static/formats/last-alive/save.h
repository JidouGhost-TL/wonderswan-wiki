/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Last Alive, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Last Alive — cartridge EEPROM save layout (2048 bytes).
 * Two identical 512-byte copies (main at 0x000, backup at 0x200); each copy
 * is 32 groups of 16 bytes; the last word of every group is the 16-bit sum
 * of the 7 words before it. Bytes 0x400-0x7FF are never written.
 * The live image is RAM 0x0B3F-0x0D3E (save offset + 0x0B3F).
 */
#ifndef LAST_ALIVE_JAPAN_SAVE_H
#define LAST_ALIVE_JAPAN_SAVE_H

#include <stdint.h>

#define LAJ_MAGIC1      0xDCA5  /* (confirmed: 0x8E66 writes, 0x9173 checks) */
#define LAJ_MAGIC2      0x97FC
#define LAJ_COPY_SIZE   512
#define LAJ_GROUP_SIZE  16
#define LAJ_GROUPS      32
#define LAJ_NONE        0xFFFF  /* no picture / no effect */

#pragma pack(push, 1)  /* on-disk layout: no padding */

/* One overlay entry: picture layered over the background (likely: 0x9810
 * builds it from script bytes, 0x92DC snapshots it, 0x4AC3 redraws it). */
typedef struct {
    uint16_t picture;  /* picture number (likely) */
    uint16_t x;        /* x position (likely) */
    uint16_t y;        /* y position (likely) */
    uint16_t flags;    /* layer flags (likely) */
} laj_overlay_t;       /* 8 bytes */

/* One 512-byte save copy. Checksum words are named in place (ckN). */
typedef struct {
    /* group 0 */
    uint16_t magic1;        /* 0x000 fixed marker (confirmed) */
    uint16_t magic2;        /* 0x002 second marker (confirmed) */
    uint8_t  bookmark;      /* 0x004 1 = bookmark made, title offers Continue (confirmed: set 0xC8B8, tested 0xCF7C/0xD3AF) */
    uint16_t chapter;       /* 0x005 bookmarked chapter (likely: copied 0xC8A8, restored 0xCF3C) */
    uint16_t scene;         /* 0x007 bookmarked scene, resumes at scene start (confirmed: 0xC8B0/0xCF44; scene-3 vs scene-4 diff) */
    uint8_t  text_speed;    /* 0x009 0 fastest..3 slowest, default 2 (confirmed: menu 0xC860, settings diff) */
    uint8_t  hint;          /* 0x00A 0 ON, 1 OFF, default 1 (confirmed: menu 0xC860, settings diff) */
    uint8_t  unused_00b[3]; /* 0x00B no reader/writer, always 0 (likely) */
    uint16_t ck0;           /* 0x00E sum of words 0x000-0x00C (confirmed) */
    /* group 1: screen state at scene start */
    uint16_t bg_pic;        /* 0x010 background picture, NONE = none (likely: 0x92DC/0x9810/0x4AC3; scene diff 0x45->0x4A) */
    uint16_t layer_pic;     /* 0x012 extra image layer picture (likely: op 0x27; scene diff 3->NONE) */
    uint16_t layer_param;   /* 0x014 image layer setting (likely) */
    uint16_t char1_pic;     /* 0x016 character picture slot 0 (likely: op 0x28) */
    uint16_t char1_pos;     /* 0x018 character picture slot 0 position (likely) */
    uint16_t char2_pic;     /* 0x01A character picture slot 1 (likely) */
    uint16_t char2_pos;     /* 0x01C character picture slot 1 position (likely) */
    uint16_t ck1;           /* 0x01E group sum (confirmed) */
    /* groups 2-4: story variables (likely: script handler 0x3636) */
    uint16_t vars0_6[7];    /* 0x020 variables 0-6; var0 1->2 across scenes (likely) */
    uint16_t ck2;           /* 0x02E group sum (confirmed) */
    uint16_t vars7_13[7];   /* 0x030 variables 7-13, 0 in saves seen (likely) */
    uint16_t ck3;           /* 0x03E group sum (confirmed) */
    uint16_t vars14_15[2];  /* 0x040 variables 14-15 (likely) */
    uint16_t route[5];      /* 0x044 route marks 16-20; title menu tests 0/1/2, 2 = route finished (likely) */
    uint16_t ck4;           /* 0x04E group sum (confirmed) */
    /* group 5 */
    uint16_t effect;        /* 0x050 extra screen effect, NONE = none (guessed: set 0xA166, replayed 0x4AC3) */
    uint8_t  disp_speed;    /* 0x052 text-drawer speed value, 3 at new game (guessed: set 0xD4A3, read 0x28DF) */
    uint8_t  written;       /* 0x053 set to 1 with bookmark, never read back (likely: set 0xC8BE) */
    uint16_t ov_count;      /* 0x054 overlay entries in use, 0-8 (likely: counted 0x9810, copied 0x92DC) */
    uint8_t  unknown_056[8];/* 0x056 no references, 0 in all saves (guessed) */
    uint16_t ck5;           /* 0x05E group sum (confirmed) */
    /* groups 6-17: scene log, 14 data bytes per group (likely: 0x4C10 appends, 0x3C34 browses) */
    uint8_t  log_g6[14];    /* 0x060 log bytes 0-13 */
    uint16_t ck6;           /* 0x06E group sum (confirmed) */
    struct { uint8_t b[14]; uint16_t ck; } log_g7_17[11]; /* 0x070-0x11F log + sums */
    /* group 18 */
    uint8_t  log_g18[12];   /* 0x120 log tail */
    uint16_t log_len;       /* 0x12C bytes used, counting skipped slots (likely: 0x4C10/0x3C34/0x3E2C) */
    uint16_t ck18;          /* 0x12E group sum (confirmed) */
    /* groups 19-22: overlay entries; checksum slots split entries 1,3,5,7 (likely) */
    laj_overlay_t ov0;      /* 0x130 entry 0 pic,x,y,flags */
    struct { uint16_t pic, x, y; } ov1a;  /* 0x138 entry 1 pic,x,y */
    uint16_t ck19;          /* 0x13E group sum (confirmed) */
    uint16_t ov1_flags;     /* 0x140 entry 1 flags */
    struct { uint16_t pic, x, y, flags; } ov2; /* 0x142 entry 2 */
    struct { uint16_t pic, x; } ov3a;     /* 0x14A entry 3 pic,x */
    uint16_t ck20;          /* 0x14E group sum (confirmed) */
    struct { uint16_t y, flags; } ov3b;   /* 0x150 entry 3 y,flags */
    struct { uint16_t pic, x, y, flags; } ov4; /* 0x154 entry 4 */
    uint16_t ov5_pic;       /* 0x15C entry 5 pic */
    uint16_t ck21;          /* 0x15E group sum (confirmed) */
    struct { uint16_t x, y, flags; } ov5b;/* 0x160 entry 5 x,y,flags */
    struct { uint16_t pic, x, y, flags; } ov6; /* 0x166 entry 6 */
    uint16_t ck22;          /* 0x16E group sum (confirmed) */
    laj_overlay_t ov7;      /* 0x170 entry 7 */
    uint16_t reserved_g23[3]; /* 0x178 reserved words of group 23 (guessed) */
    uint16_t ck23;          /* 0x17E group sum (confirmed) */
    /* groups 24-31: reserved, 0 in all saves; preset reads at 0x9345 family (guessed) */
    struct { uint8_t b[14]; uint16_t ck; } reserved[8]; /* 0x180-0x1FF */
} laj_copy_t;

typedef struct {
    laj_copy_t main;        /* 0x000 primary copy */
    laj_copy_t backup;      /* 0x200 backup copy, written right after main */
    uint8_t  unused[1024];  /* 0x400 never written (confirmed) */
} laj_save_t;

#pragma pack(pop)

#endif
