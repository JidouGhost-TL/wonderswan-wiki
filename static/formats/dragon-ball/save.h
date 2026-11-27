/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Dragon Ball, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Dragon Ball - console internal EEPROM save layout.
 * Medium: 2 KB internal EEPROM image (no cartridge save). The game keeps ONE
 * save: its 44-character password stored as 6-bit codes in the console's
 * shared "game data slot" area (slots 3-7; slots 1-2 left for other games).
 * Each slot = 12 bytes: owner tag word (game id 0x0101) + 10 payload bytes.
 * Slot 3 holds the header ("WSDB" + password chars 40-43 + checksum);
 * slots 4-7 hold password chars 0-39.
 * Confidence scale: confirmed (code + diff/screen), likely (code, one source),
 * guessed (code refs only, value constant/zero in all natural saves).
 */
#ifndef DRAGON_BALL_JAPAN_SAVE_H
#define DRAGON_BALL_JAPAN_SAVE_H
#include <stdint.h>

#if defined(__GNUC__) || defined(__clang__)
#define DBJ_PACKED __attribute__((packed))
#else
#define DBJ_PACKED
#endif

/* ---- physical image: 2048 bytes of internal EEPROM ---- */
typedef struct {
    uint8_t  slot_age[7];      /* 0x00: LRU age per game-data slot 1-7
                                  (0 freshest, 6 oldest). After this game's
                                  save: 06 06 04 03 02 01 00. Code f000:0772;
                                  diff boot->save. confirmed */
    uint8_t  age_pad;          /* 0x07: rides along in the age word I/O,
                                  never used, always 0. Code f000:0772.
                                  confirmed */
    uint8_t  unused_08[4];     /* 0x08: never written by this game, 0. confirmed */
    uint8_t  slots_1_2[24];    /* 0x0c: slots 1-2, other games' space, 0.
                                  Code touches only slots 3-7. confirmed */
    uint16_t slot3_owner;      /* 0x24: owner tag, must be 0x0101. u16le.
                                  Code f000:08a3/f000:071b. confirmed */
    char     magic[4];         /* 0x26: "WSDB". Missing = no save (loader
                                  returns 2). Code f000:063c/0592. confirmed */
    uint8_t  pw40_43[4];       /* 0x2a: password chars 40-43 (6-bit codes);
                                  42-43 carry the password hash. Code
                                  f000:064c. confirmed */
    uint16_t checksum;         /* 0x2e: u16le plain byte sum of the 40 codes
                                  in slots 4-7 plus the 8 header bytes
                                  "WSDB"+chars40-43. Code f000:06da/0628/054e;
                                  recomputed OK on all saves. confirmed */
    uint16_t slot4_owner;      /* 0x30: 0x0101. confirmed */
    uint8_t  pw00_09[10];      /* 0x32: password chars 0-9. confirmed */
    uint16_t slot5_owner;      /* 0x3c: 0x0101. confirmed */
    uint8_t  pw10_19[10];      /* 0x3e: password chars 10-19. confirmed */
    uint16_t slot6_owner;      /* 0x48: 0x0101. confirmed */
    uint8_t  pw20_29[10];      /* 0x4a: password chars 20-29. confirmed */
    uint16_t slot7_owner;      /* 0x54: 0x0101. confirmed */
    uint8_t  pw30_39[10];      /* 0x56: password chars 30-39. confirmed */
    uint8_t  owner_profile[32];/* 0x60: console owner profile, untouched by
                                  the game. Diff-identical. confirmed */
    uint8_t  rest[1920];       /* 0x80+: not used by this game. confirmed */
} DBJ_PACKED dbj_ieep_t;
_Static_assert(sizeof(dbj_ieep_t) == 2048, "ieep image is 2 KB");

/* ---- logical save: the 35 status bytes behind the 44 codes ----
 * Packing (encoder d000:34d0, decoder f000:c3eb; see decomp/):
 * for j<=25 the low nibble of st[j] sits in code[j] bits 0-3; high bits of
 * st[0..12] in codes 2j/2j+1 bits 4-5; st[13..22] high nibbles in codes
 * j+13 bits 0-3; st[23..25] high bits in codes 2j-20/2j-19 bits 4-5;
 * st[26] bit3 in code32 bit5, bits4-7 in code42 bits2-5 (bits 0-2 NOT saved);
 * st[28]=code36, st[30]=code37; st[31] bits1-7 across codes32-35 bits4-5
 * (bit0 NOT saved); st[32..34] 2 bits per code over codes38-41.
 * st[27] and st[29] are dead padding: never written/read by either routine,
 * always 0. confirmed (both decompiles).
 */
typedef struct {
    uint8_t level_m1;      /* st00 <- 08e1: level minus 1 (0 = level 1). Max HP/W
                              looked up from level after load (f000:c6b5 table).
                              Screen level 1 vs 0. confirmed */
    uint8_t speed;         /* st01 <- 08e2: speed. Status draw d000:0130 prints
                              it on row 1; value 3 on screen. confirmed */
    uint8_t power;         /* st02 <- 08e3: power (row 2, value 3). confirmed */
    uint8_t technique;     /* st03 <- 08e4: technique (row 3, the only 1).
                              confirmed */
    uint8_t toughness;     /* st04 <- 08e5: toughness (row 4, value 3).
                              confirmed */
    uint8_t hp;            /* st05 <- 08e6: current HP (0x10 = 16/16 on HUD).
                              confirmed */
    uint8_t w;             /* st06 <- 08e7: current W points (10 on HUD).
                              confirmed */
    uint8_t training[3];   /* st07-09 <- 08e8-08ea: training points, u24le
                              (9 in save; new game starts at 8). Capped at
                              999999 (f000:275d). Screen shows 9. confirmed */
    uint8_t item_counts;   /* st10 <- 08eb: 3 packed item-card counts: high
                              nibble max 9, bits 2-3 max 3, bits 0-1 max 3.
                              Loader caps high nibble at 9. Code c000:cbce,
                              cc1a, cc52, d000:2d8e. Card kinds unknown. likely */
    uint8_t flags_08ed;    /* st11 <- 08ed: bits 0-1 = 4th item count (0-3,
                              from 105b at save time); bits 2-7 event flags.
                              0 in all saves. Code d000:34fb, c000:cc85/ba32.
                              likely */
    uint8_t flags_08ee;    /* st12 <- 08ee: event flags (preset 2 sets 0x6b).
                              0 in all saves. guessed */
    uint8_t flags_08ef;    /* st13 <- 08ef: event flags (preset 2 sets 0xda).
                              0 in all saves. guessed */
    uint8_t flags_08f0;    /* st14 <- 08f0: event flags (0 everywhere incl.
                              presets). guessed */
    uint8_t special_dir;   /* st15 built at save: bits 6-7 = special password
                              id 0-3 (from 108a); bits 4-5 = 0-3 view/facing
                              value (from 105c, rotated by buttons); bits 0-3
                              always 0. Code d000:34d9, f000:c707, c000:1a18.
                              likely */
    uint8_t flags_08f2;    /* st16 <- 08f2: event flags (0x88 in saves; code
                              d000:406c tests bit 4). guessed */
    uint8_t flags_08f3;    /* st17 <- 08f3: event flags (0x13 in saves; code
                              c000:cd13 tests bit 7). guessed */
    uint8_t state_08ec;    /* st18 <- 08ec: story state (map code compares
                              with 0/2/12). 0 in saves. guessed */
    uint8_t state_08f5;    /* st19 <- 08f5: story/event state. 0. guessed */
    uint8_t state_08f6;    /* st20 <- 08f6: story/event state. 0. guessed */
    uint8_t state_08f7;    /* st21 <- 08f7: story/event state. 0. guessed */
    uint8_t state_08f8;    /* st22 <- 08f8: story/event state. 0. guessed */
    uint8_t square_kind;   /* st23 <- 0900: square Goku stands on (1 start, 4
                              two squares on; diff-proven); 0xf0/0xf1 = inside
                              a town/place (then pos_a=0, pos_b=place no.).
                              Code c000:3f8e, d000:35c4. likely */
    uint8_t area;          /* st24 <- 08ff: area/chapter no. (map code compares
                              with 9/21). 0 in saves. guessed */
    uint8_t moves1;        /* st25 <- 0902: special-move flags; loader ORs level
                              bits (lv10:0x40, lv11:0x48, lv12+:0x4c). Code
                              e000:dd8c, d000:9736, f000:c6d8. likely */
    uint8_t moves2_hi;     /* st26 <- 0903 bits 3-7 only: special-move flags
                              (bits 0-2 never stored). Code e000:dd0f,
                              d000:9029, d000:3754/37df. likely */
    uint8_t pad_0bcf;      /* st27: dead padding, always 0 (never touched by
                              encoder/decoder). confirmed */
    uint8_t pos_a;         /* st28: (x+y-64)/2 of map square; 0 inside a place.
                              Diff 1f/1f/20 vs RAM coords. confirmed */
    uint8_t pad_0bd1;      /* st29: dead padding, always 0. confirmed */
    uint8_t pos_b;         /* st30: (y-x+64)/2; place number when inside.
                              Diff 1a->1c->21 vs RAM. confirmed */
    uint8_t flags_08f4;    /* st31 <- 08f4 bits 1-7 (bit 0 never stored).
                              Code d000:3761, f000:c4ab, c000:5591/cce5.
                              0 in saves. guessed */
    uint8_t flags_08f9;    /* st32 <- 08f9: event flags. 0. guessed */
    uint8_t flags_08fa;    /* st33 <- 08fa: event flags. 0. guessed */
    uint8_t flags_08fb;    /* st34 <- 08fb: event flags. 0. guessed */
} DBJ_PACKED dbj_status_t;
_Static_assert(sizeof(dbj_status_t) == 35, "status block is 35 bytes");
#endif
