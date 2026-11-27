/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Hanafuda Shiyouyo, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Hanafuda Shiyouyo - cartridge SRAM save layout (32 KiB image).
 *
 * The game runs out of cartridge SRAM (segment 1004h = SRAM+0x40); almost all
 * of SRAM is working memory. Only two blocks plus two check bytes are read
 * back at power-on before being rewritten (traced at boot: pcs 8000:81bc checksum
 * loop, 8000:82a1/82f6 signature compares, 8000:82d1 check compare).
 *
 *   Block A (koi-koi, 2 players): SRAM 0x4150, 0x139 (313) bytes,
 *     work source 1004:197e, check byte at SRAM 0x43ea.
 *   Block B (hana-awase, 3 players): SRAM 0x4289, 0x160 (352) bytes,
 *     work source 1004:2408, check byte at SRAM 0x43eb.
 *
 * Writer: 8000:81cf (A) / 8000:822d (B): far memcpy work->block, overwrite the
 * first 13 bytes with "ALREADYSAVED\0" (ROM c000:4ace), store the RNG state
 * (internal RAM 0000:00ea, MSVC-style LCG at 8000:90e7) at block+0x16, store
 * check = sum8(block[i] ^ (i & 0xff)). Loader: 8000:8335/8000:8376 copy the
 * block back and set session flags; month init restores the RNG seed
 * (8000:90ce via b000:2349 / a000:2247) so card arrays in the block are
 * leftovers of the finished month, re-dealt from the seed.
 *
 * Card ids: 0x00-0x2f (12 months x 4), 0xff = empty slot, 0xfe = in play
 * (transient mid-month marker, b000:5d1a etc; never seen in a save block).
 * Evidence/confidence key: [C]=confirmed [L]=likely [G]=guessed.
 */
#ifndef HANAFUDA_SHIYOUYO_SAVE_H
#define HANAFUDA_SHIYOUYO_SAVE_H

#include <stdint.h>

#pragma pack(push, 1)   /* exact on-disk layout, no padding */

#define HF_SRAM_SIZE   0x8000
#define HF_BLK_A_OFF   0x4150
#define HF_BLK_A_LEN   0x139
#define HF_BLK_B_OFF   0x4289
#define HF_BLK_B_LEN   0x160
#define HF_CHK_A_OFF   0x43ea
#define HF_CHK_B_OFF   0x43eb
#define HF_SIG         "ALREADYSAVED"   /* + NUL, 13 bytes total */

/* Match-length setting values (block+0x0d of each block). [C] for koi-koi:
 * code 6/12/wrap at b000:977d + settings screenshots; [L] same enum for
 * hana-awase (identical 6/12/endless logic at a000:9bf2, no hana save seen). */
#define HF_LEN_HALF    0  /* 半どん: 6 months */
#define HF_LEN_FULL    1  /* 12回戦: 12 months */
#define HF_LEN_ENDLESS 2  /* 無制限: months wrap, koi-koi counts years */

/* Koi-koi 月見・花見 values (block A +0x0e). [C] screenshots + work RAM. */
#define HF_MOON_3MON   0  /* 3文 */
#define HF_MOON_5MON   1  /* 5文 */
#define HF_MOON_NONE   2  /* なし */

/* Koi-koi 親けん values (block A +0x0f). [C] screenshots + work RAM. */
#define HF_OYA_ARI     0  /* あり: draw cards to decide first dealer */
#define HF_OYA_NASHI   1  /* なし */

/* Character ids: player is always 0; CPU opponent is 1-4, picked randomly
 * (rng % 4 + 1) at match setup. [C] 8000:60e8 + index*0x4b0 table at
 * b000:94d4 + portraits on the score screen. */
#define HF_CHAR_P1     0

typedef struct {                          /* SRAM 0x4150, 313 bytes */
    char     sig[13];                   /* +0x00 "ALREADYSAVED\0" [C] 8000:81e8/c000:4ace, checked 8000:828b */
    uint8_t  match_len;                 /* +0x0d 0=半どん 1=12回戦 2=無制限 [C] b000:977d, settings screen */
    uint8_t  moon_rule;                 /* +0x0e 0=3文 1=5文 2=なし [C] 3-way code b000:6d2a/6d4f, screenshots */
    uint8_t  oya_rule;                  /* +0x0f 0=あり 1=なし [C] b000:5725, screenshots */
    uint8_t  order[2];                  /* +0x10 per-slot player index, swapped pair 00 01 [L] 8000:6fb7/6ff2 */
    uint8_t  unused_4162;               /* +0x12 always 0, no code reference [C] xref + 121-save work scan */
    uint8_t  char_id[2];                /* +0x13 [P1=0, CPU=1..4] opponent/character ids [C] 8000:632d, b000:94d4 */
    uint8_t  unused_4165;               /* +0x15 always 0, no code reference [C] xref + 121-save work scan */
    uint32_t rng_seed;                  /* +0x16 RNG state at month end, restored on continue [C] 8000:81fe/b000:2349 */
    uint8_t  hands[16];                 /* +0x1a 8 cards x2, ff=empty; leftover [L] cleared b000:2254 */
    uint8_t  unused_417a;               /* +0x2a always 0, no code reference [C] xref + 121-save work scan */
    uint8_t  round_flag;                /* +0x2b per-month flag [L] clear b000:2319, set b000:5735, test b000:6d72 */
    uint8_t  captured[96];              /* +0x2c 48 cards x2, ff=empty; leftover [L] cleared b000:2241 */
    int16_t  month_p1[12];              /* +0x8c points won per month [C] b000:936e, score screen cross-check */
    int16_t  month_p2[12];              /* +0xa4 points won per month [C] b000:9390 */
    uint16_t total_p1;                  /* +0xbc running total, capped 9999 [C] b000:9384/93a4, screen 3文 */
    uint16_t total_p2;                  /* +0xbe running total, capped 9999 [C] b000:939a/93be, screen 5文 */
    uint8_t  draw_idx;                  /* +0xc0 draw pile position 0-48 [L] inc b000:543d/5574, cmp 0x30 */
    uint8_t  table[16];                 /* +0xc1 table cards, ff=empty; leftover [L] cleared b000:2267 */
    uint8_t  draw_pile[48];             /* +0xd1 shuffled deck; leftover full permutation [L] cleared b000:222e */
    uint8_t  dealer;                    /* +0x101 next dealer 0=P1 1=CPU [C] b000:9774 winner->dealer copy */
    uint8_t  winner;                    /* +0x102 last month winner 0/1 [C] diffs vs month scores; turn byte */
    uint8_t  month;                     /* +0x103 months finished (next month 0-based) [C] b000:9761/97a7/97bd */
    uint16_t year;                      /* +0x104 year counter, endless mode, from 1, cap 9999 [C] b000:97d5/97df */
    uint8_t  card_marks[48];            /* +0x106 cleared at month start, always 0 observed [L] b000:2279, no nonzero write */
    uint8_t  round_pair[2];             /* +0x136 cleared at month start, always 0 observed [L] b000:228b, no other ref */
    uint8_t  end_flag;                  /* +0x138 set during scoring [C] b000:9334 set, 9324 test, 2324 clear */
} hf_block_a;                           /* sizeof = 0x139 */

typedef struct {                          /* SRAM 0x4289, 352 bytes; no natural hana save exists, */
    char     sig[13];                   /* +0x00 "ALREADYSAVED\0" [C] 8000:8246, checked 8000:82e0 */
    uint8_t  match_len;                 /* +0x0d same 0/1/2 enum as koi-koi [L] a000:9bf2 6/12/endless logic */
    uint8_t  rule1;                     /* +0x0e second rule byte [L] written 8000:5d0d, cmp 1 at a000:20c1 */
    uint8_t  rule2;                     /* +0x0f third rule byte [L] written 8000:5d1f, cmp 0 at a000:8c88 */
    uint8_t  order[3];                  /* +0x10 per-slot player index x3 [L] written 8000:8054/8061/806e */
    uint8_t  char_id[3];                /* +0x13 [P1=0, CPU=1..4 distinct pair] [L] rng code 8000:60e8 hana path */
    uint32_t rng_seed;                  /* +0x16 RNG state at month end [C] 8000:8266, restored a000:2247 */
    uint8_t  table[14];                 /* +0x1a table cards [L] cleared a000:2184, 14-slot loop a000:2716 */
    uint8_t  draw_pile[48];             /* +0x28 shuffled deck [L] indexed by draw_idx at a000:2733 */
    uint8_t  round_flags[3];            /* +0x58 per-month flags [L] cleared a000:2201.., 2461 set/test a000:8ca2 */
    uint8_t  hands[21];                 /* +0x5b 7 cards x3 [L] cleared a000:2197, by elimination + size */
    uint8_t  captured[144];             /* +0x70 48 cards x3 [L] cleared a000:2160, capture writes a000:23d5 */
    uint8_t  reserved_scores[72];       /* +0x100 cleared at match start, NO write found: always 0 [L] a000:20fc only ref */
    int16_t  total[3];                  /* +0x148 signed running totals, clamped +-9999 [L] clamps a000:8ce0/8d04 */
    uint8_t  dealer;                    /* +0x14e next dealer 0/1/2 [L] winner->dealer a000:9be8, match set a000:214a */
    uint8_t  turn;                      /* +0x14f current-turn/last-winner player [L] rotate a000:78cf/78e9 */
    uint8_t  winner_copy;               /* +0x150 copy of turn byte; compared to 2 [G] written a000:57d9, cmp a000:73cb */
    uint8_t  month;                     /* +0x151 months finished, wraps at 12 in endless (no year) [L] a000:9b4d/9c41 */
    uint8_t  draw_idx;                  /* +0x152 draw pile position [L] inc a000:54ce/5618, cmp 0x30 a000:08b5 */
    uint8_t  round_flag;                /* +0x153 per-month flag [L] set a000:8ea2, tested 8e27/8e95, cleared a000:2222 */
    uint16_t yaku_flags[3];             /* +0x154 per-player scored-yaku bitmask [L] bit tests a000:39f5.., cleared a000:21a9 */
    uint16_t pending_flags[3];          /* +0x15a per-player in-progress flags, merged then cleared [L] a000:78b6/78c3 */
} hf_block_b;                           /* sizeof = 0x160 */

typedef struct {                          /* whole 32 KiB SRAM image */
    uint8_t   work0[HF_BLK_A_OFF];      /* 0x0000-0x414f working memory, not a save [C] traced at boot */
    hf_block_a koikoi;                  /* 0x4150 */
    hf_block_b hana;                    /* 0x4289 */
    uint8_t   unused_43e9;              /* 0x43e9 always 0, no code reference [C] xref + 121 saves */
    uint8_t   chk_a;                    /* 0x43ea sum8(A[i]^(i&0xff)) [C] 8000:81ab, proven on 99 saves */
    uint8_t   chk_b;                    /* 0x43eb sum8(B[i]^(i&0xff)) [C] 8000:81ab, formula shared, B never saved */
    uint8_t   work1[0x8000 - 0x43ec];   /* 0x43ec-0x7fff working memory [C] traced at boot */
} hf_sram;

#pragma pack(pop)

_Static_assert(sizeof(hf_block_a) == HF_BLK_A_LEN, "block A size");
_Static_assert(sizeof(hf_block_b) == HF_BLK_B_LEN, "block B size");
_Static_assert(sizeof(hf_sram) == HF_SRAM_SIZE, "SRAM image size");

#endif
