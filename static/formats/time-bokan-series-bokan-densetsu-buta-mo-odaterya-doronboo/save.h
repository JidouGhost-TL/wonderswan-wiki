/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Time Bokan Series: Bokan Densetsu: Buta mo Odaterya Doronboo, from the JidouGhost-TL ghidra-wonderswan research wiki. */

/* save.h - Time Bokan Series: Bokan Densetsu - Buta mo Odaterya Doronboo (WS)
 * Cart SRAM save image layout (32 KiB). Two copies of one 0x5ae-byte record:
 *   player save  at 0x7400 (used by Continue), start-point copy at 0x7a00.
 * RAM mirror of a record: linear 0x1c00-0x21ad (segment 0x10 offsets 0x1b00-0x20ad).
 * Each copy = 3 sections; each section = data + 8-byte "99/12/21" + u16le sum16.
 * Evidence addresses are ROM bank F0 (2000:xxxx = ROM file offset 0xxxxx).
 * Confidence: confirmed = code + diff/observed proof; likely = code read;
 *   guessed = diff-only or inferred; unknown = no evidence.
 */
#ifndef TB_SAVE_H
#define TB_SAVE_H

#include <stdint.h>

#define TB_SRAM_SIZE      32768
#define TB_COPY_LEN       0x5ae
#define TB_PLAYER_BASE    0x7400
#define TB_STARTPT_BASE   0x7a00
#define TB_RAM_BASE       0x1c00          /* linear RAM mirror base */
#define TB_RAM_SEG        0x0010          /* segment; offsets are linear-0x100 */
#define TB_SIG            "99/12/21"      /* 8-byte section signature */
#define TB_SIG_LEN        8

/* ---- section A: header (0x00-0x4a data, sum at 0x4b) ---- */
typedef struct {
    uint8_t  episode;        /* +0x00 current episode 0..12 (title shows +1 as N+1). likely->confirmed: 2000:4937 wrap, 2000:ca6d select, 2000:eba9 display+1, title 1话 for 0 */
    uint8_t  state_flags;    /* +0x01 bit1 set blocks Continue (2000:dee8), bit0 tested 2000:eba9. likely: diff 03->02 */
    uint16_t map;            /* +0x02 map number; Continue needs >0x0c (2000:deff), >=0xfb special (2000:df93). confirmed: 2000:3495 warp */
    uint16_t player_x;       /* +0x04 leader X px (160). confirmed: 2000:34a2 warp tile<<shift, 2000:2dc8 scroll, 2000:4b7e party */
    uint16_t player_y;       /* +0x06 leader Y px (64). confirmed: 2000:34ac etc. */
    uint8_t  move_flags;     /* +0x08 bit0 Y-8, bit1 Y+8, bit2 X-8, bit3 X+8 step; bit4 aligned (2000:2dc8, 2000:2e6a OR, 2000:335c scan). likely */
    uint16_t unk_09;         /* +0x09 always 0. unknown */
    uint8_t  leader_facing;  /* +0x0b direction (1 after warp). confirmed: 2000:34b0/34e6 write, 2000:32ea table, 2000:4b9c copy */
    uint8_t  unk_0c;         /* +0x0c always 0. unknown */
    uint8_t  unk_0d;         /* +0x0d always 3. unknown */
    uint8_t  unk_0e[10];     /* +0x0e ten spaces (0x20); maybe name buffer. unknown */
    uint8_t  unk_18[10];     /* +0x18 ten bytes of 01. unknown */
    uint8_t  party_facing[4];/* +0x22 facing of 4 party members. confirmed: 2000:4b7e copy from leader */
    struct { uint16_t x, y; } party_pos[4]; /* +0x26 X,Y of 4 party members. confirmed: 2000:4b7e write, 2000:43a9 readback */
    uint8_t  unk_36;         /* +0x36 always 0. unknown */
    uint16_t camera_x;       /* +0x37 scroll X (copied to 0x27d/0x284 by 2000:4bac). likely */
    uint16_t camera_y;       /* +0x39 scroll Y (copied to 0x27f/0x285 by 2000:4bac). likely */
    uint8_t  warp_flag;      /* +0x3b bit0 = just warped (2000:34bf/34ee set; cleared in player save). likely: diff 01->00 */
    uint8_t  unk_3c[5];      /* +0x3c always 0. unknown */
    uint8_t  episodes_cleared; /* +0x41 count 0..13 (2000:4937/494e ++, cap 13; 2000:eba9 table use). confirmed */
    uint8_t  unk_42;         /* +0x42 always 1. unknown */
    char     sig_a[8];       /* +0x43 "99/12/21". confirmed: 2000:df83 copy, 2000:e0f9 compare */
    uint16_t sum_a;          /* +0x4b sum16 of 0x00-0x4a. confirmed: 2000:de46 write, 2000:e0de check */
} tb_header;

/* ---- section B (0x4d-0x82 data, sum at 0x83) ---- */
typedef struct {
    uint8_t  bonus[4];       /* +0x4d tune levels [0..2] per-stat, [3] total count cap 99 (2000:e52c/42/58 ++; 2000:c1fb formulas). confirmed */
    uint16_t points;         /* +0x51 points (80); +=(bonus[3]-1)*20+40 per tune-up (2000:e5a2), spent by scripts (2000:e57a, fail branch if short). likely */
    uint16_t money;          /* +0x53 money (1000, cap 0xffff); shop buy sub (2000:d8dd/da44), sell/reward add (2000:dacf/dae6/e5e3), price cmp (2000:d83c/d966). confirmed */
    uint8_t  item_count;     /* +0x55 items carried 0..32. confirmed: 2000:d2ae ++, 2000:d2fb --, 2000:d153 scan */
    uint8_t  items[32];      /* +0x56 item IDs, 1-based, 0=empty (11 types; prices ROM 0xde12; filter <>6 by 2000:d153, menu fill 2000:d1a1). likely */
    uint8_t  counter_a;      /* +0x76 outcome counter, cap 99 (2000:4acf ++). confirmed */
    uint8_t  counter_b;      /* +0x77 outcome counter, cap 99 (2000:4ae5 ++). confirmed */
    uint8_t  unk_78;         /* +0x78 always 0. unknown */
    uint8_t  unk_79;         /* +0x79 always 1. unknown */
    uint8_t  unk_7a;         /* +0x7a always 0. unknown */
    char     sig_b[8];       /* +0x7b "99/12/21". confirmed */
    uint16_t sum_b;          /* +0x83 sum16 of 0x4d-0x82. confirmed: 2000:df24 / 2000:e0de */
} tb_section_b;

/* one mecha part entry (8 bytes), 128 slots at +0x86 */
typedef struct {
    uint8_t  num_lo;         /* +0 fitted flag = bit7 (2000:cf39/c14f test/clear); bits0-6 part-number low. likely */
    uint8_t  num_hi;         /* +1 part-number high. guessed */
    uint8_t  fit;            /* +2 fitted-to mecha bits7-6 | mid bits5-3 | slot bits2-0 (encoded 2000:c0e0, decoded 2000:cf39 >>3&7). likely */
    int8_t   stat[5];        /* +3..+7 five signed stat deltas (sign-extended 2000:b66d; value=10*sum|.| per 2000:dc16). likely */
} tb_part;

/* one mecha record (0x59 bytes), 3 slots at +0x48a */
typedef struct {
    uint8_t  unk_00;         /* +0x00 =08: copied to sel_copy (2000:c6ae), bit index for 2000:ba9e. likely */
    uint8_t  unk_01;         /* +0x01 =08. unknown */
    uint16_t stats[5];       /* +0x02 five stats (=4; rebuilt = parts + bonus[1] + 3 by 2000:c1fb; screen 攻20). likely */
    uint16_t unk_0c;         /* +0x0c =4; NOT rebuilt by 2000:c1fb. unknown (likely fixed stat/level) */
    uint16_t stat5;          /* +0x0e 6th stat (=4; rebuilt = parts + bonus[0] + 3 by 2000:c319). likely */
    uint16_t hp_cur;         /* +0x10 HP now (50; rebuilt 35 + 5*bonus[3] + parts by 2000:c338; max=max(cur,old)). confirmed: screen HP */
    uint16_t sp_cur;         /* +0x12 SP now (0; rebuilt by 2000:c357). confirmed: screen SP */
    uint16_t hp_max;         /* +0x14 HP max (50; read for display 2000:c259; halved 2000:df93). confirmed */
    uint16_t sp_max;         /* +0x16 SP max (0; display 2000:c259). confirmed */
    uint8_t  fitted[60];     /* +0x18 1-based fitted part refs, 0=empty (swapped 0x3c bytes 2000:b3fe, zeroed on remove 2000:c14f). likely */
    uint8_t  name[5];        /* +0x54 name in text codes (23 24 25 26 27 = ダイドコロン on screen). likely */
} tb_mecha;

/* ---- section C (0x85-0x5ab data, sum at 0x5ac) ---- */
typedef struct {
    uint8_t  parts_count;    /* +0x85 parts owned 0..128 (1). confirmed: 2000:ce81 add from 0010:0604/0605, 2000:cfc1 remove */
    tb_part  parts[128];     /* +0x86 part list. likely */
    uint8_t  sel_mecha;      /* +0x486 selected mecha 0..2. confirmed: diff across saves 0->1->2, 2000:c6ae */
    uint8_t  sel_copy;       /* +0x487 copy of selected record byte +0 (2000:c6ae; bit index 2000:ba9e). confirmed */
    uint16_t sel_ptr;        /* +0x488 selected record pointer, seg-0x10 offset (1f8a/1fe3/203c from table ROM 0xc6cf via 2000:c6c3). confirmed */
    tb_mecha mecha[3];       /* +0x48a mecha records (rebuilt on load 2000:e06e). likely */
    uint8_t  tail[15];       /* +0x595 bit flags; bit 8 set here (byte +6 bit0 = 799b, set by 2000:ba9e). likely mechanism, other bits unknown */
    char     sig_c[8];       /* +0x5a4 "99/12/21". confirmed */
    uint16_t sum_c;          /* +0x5ac sum16 of 0x85-0x5ab. confirmed: 2000:df59 / 2000:e0de */
} tb_section_c;

typedef struct {
    tb_header    h;          /* 0x00-0x4c */
    tb_section_b b;          /* 0x4d-0x84 */
    tb_section_c c;          /* 0x85-0x5ad */
} tb_save_copy;              /* 0x5ae bytes at 0x7400 and at 0x7a00; 0x79ae/0x7fae unused */

#endif
