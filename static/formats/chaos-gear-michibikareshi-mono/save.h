/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Chaos Gear - Michibikareshi Mono (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Chaos Gear - Michibikareshi Mono (WonderSwan, Japan): cartridge SRAM layout.
 *
 * 32 KiB SRAM. The save occupies 0x0000-0x2FFF (one slot). 0x3000-0x7FFF is
 * the live work area: the game runs the campaign from SRAM 0x3001-0x5794 and
 * internal RAM 0x0444-0x046B, and saving copies those into the slot
 * (writer 5000:32fb, loader 5000:3373). The console's internal EEPROM is
 * unused (identical across all observed states).
 *
 * Positions are in map units, 0x180 per tile. Multi-byte integers are
 * little-endian. Confidence per field: CONFIRMED / LIKELY / GUESSED /
 * UNKNOWN (see the save map page on the wiki for evidence).
 */
#ifndef CHAOS_GEAR_SAVE_H
#define CHAOS_GEAR_SAVE_H

#include <stdint.h>

#if defined(__GNUC__) || defined(__clang__)
#define CG_PACKED __attribute__((packed))
#else
#define CG_PACKED
#pragma pack(push, 1)
#if !defined(__GNUC__) && !defined(__clang__)
#pragma pack(pop)
#endif

#endif

/* A map position slot: present flag + x/y. The entity lookup (4000:aa66)
/ * reads army slots through a sub-offset table (ROM 4000:aaae: 0x12/0x34/0x7d,
 * selected by AH=1/2/3). CONFIRMED. */
typedef struct {
    uint8_t  present;   /* 1 = slot active (armies; 0 on towns/inactive) */
    uint16_t x, y;      /* map units; mirror the record position */
} CG_PACKED cg_pos_slot;          /* 5 bytes */

/* A 13-byte unit member entry. Armies hold 1 + 4 + 4 of these; 86-byte
 * entity records hold up to 5 (count at entity+7, iterated with stride 13
 * by 5000:4fe3). present/unit_id CONFIRMED (army init 4000:2f7b writes them);
 * hp_max/hp_cur LIKELY (5000:4fe3 grows entry+5 clamped to entry+3);
 * tail UNKNOWN (entry+10 is set at init: 10 for the starting unit). */
typedef struct {
    uint8_t  present;   /* 1 = member present */
    uint16_t unit_id;   /* unit type (0xeb player leader, 0xd7/0xda enemy...) */
    uint16_t hp_max;    /* max HP (cap in the heal loop) */
    uint16_t hp_cur;    /* current HP (grows in the heal loop) */
    uint8_t  tail[6];   /* UNKNOWN */
} CG_PACKED cg_member;            /* 13 bytes */

/* One army record (199 bytes, 12 slots, army_count in use). CONFIRMED. */
typedef struct {
    uint8_t  flags;     /* bit3 = skip in turn order (4000:6f1a) CONFIRMED;
                           bits0-1 = side: 2 player, 3 opponent income sides
                           (4000:b0b3), 1 town/neutral LIKELY;
                           bit2 set on armies, clear on towns LIKELY */
    uint16_t x, y;      /* map position, 0x180/tile (4000:2f22) CONFIRMED */
    uint8_t  byte_05;   /* UNKNOWN (0) */
    uint16_t word_06;   /* UNKNOWN (0 player / 0x190 enemy) */
    uint8_t  bytes_08[2]; /* UNKNOWN (0) */
    uint8_t  byte_0a;   /* UNKNOWN (1 player / 5 enemy; set by init) */
    uint8_t  byte_0b;   /* UNKNOWN (5 player / 0 enemy; set by init) */
    uint8_t  reserved_0c[6]; /* GUESSED reserved (zeroed by init 4000:2f7b) */
    cg_pos_slot pos0;   /* position slot 0 CONFIRMED */
    uint8_t  unknown_17[6]; /* UNKNOWN (+0x19 = 1 after init) */
    uint16_t hp0[2];    /* LIKELY leader HP pair (50/50, 70/70; order unknown) */
    uint8_t  unknown_21[6]; /* UNKNOWN (0) */
    cg_member member0;  /* first/leader member CONFIRMED (init 4000:2f7b) */
    cg_pos_slot pos1;   /* position slot 1 CONFIRMED */
    uint8_t  unknown_39[6]; /* UNKNOWN */
    uint16_t hp1[2];    /* LIKELY leader HP pair 2 (0 when pos1 inactive) */
    uint8_t  unknown_43[6]; /* UNKNOWN (0) */
    cg_member members1_4[4]; /* LIKELY 4 members (0 when pos1 inactive) */
    cg_pos_slot pos2;   /* position slot 2 CONFIRMED */
    uint8_t  unknown_82[6]; /* UNKNOWN */
    uint16_t hp2[2];    /* LIKELY leader HP pair 3 (0 when pos2 inactive) */
    uint8_t  unknown_8c[6]; /* UNKNOWN (0) */
    cg_member members5_8[4]; /* LIKELY 4 members (0 when pos2 inactive) */
    uint8_t  link_id;   /* LIKELY linked entity id (0 = none; 0x81-0xBF index
                           table B; read at 4000:05bf, nonzero = has link) */
} CG_PACKED cg_army;              /* 199 = 0xC7 bytes */

/* One 86-byte entity record (two tables of 32; ids 0x01-0x3F -> table A at
 * work 0x3957, 0x81-0xBF -> table B at 0x4417, per 4000:aa66). CONFIRMED. */
typedef struct {
    uint8_t  flags;     /* bit0 = present (4000:aa33) CONFIRMED; rest LIKELY */
    uint16_t x, y;      /* map position (cursor match 4000:aa33) CONFIRMED */
    uint8_t  flags2;    /* LIKELY status bits (tested 4000:376e, 4000:aaca) */
    uint8_t  byte_06;   /* UNKNOWN */
    uint8_t  member_count; /* CONFIRMED (loop count 5000:4fe3) */
    uint8_t  byte_08;   /* UNKNOWN */
    uint8_t  byte_09;   /* UNKNOWN */
    uint8_t  counter_0a; /* LIKELY turn counter (INC, saturates at 4: 4000:376e) */
    uint16_t words_0b[2]; /* UNKNOWN (50, 50 in the verified save) */
    uint8_t  unknown_0f[2]; /* UNKNOWN */
    uint16_t status_11; /* LIKELY status word (nonzero handled at 4000:aad3) */
    uint8_t  unknown_13[2]; /* UNKNOWN */
    cg_member members[5]; /* CONFIRMED (count + stride-13 loop 5000:4fe3) */
} CG_PACKED cg_entity;            /* 86 = 0x56 bytes */

/* One side block (639 = 0x27F bytes; player at work 0x4EDF, opponent at
 * 0x515E; side index * 0x27F in 5000:4fb4). */
typedef struct {
    uint16_t money;     /* funds in G, capped at 9999 CONFIRMED */
    uint8_t  counter_02; /* LIKELY event counter (decremented 5000:4fb4) */
    uint8_t  counter_03; /* LIKELY built/town counter (2 in save; town shows 2/50) */
    uint8_t  byte_04;   /* UNKNOWN (0) */
    uint8_t  tech[634]; /* LIKELY 3-byte entries from +5 (4000:b926: index*3);
                           count/range UNKNOWN; all zero in the save except
                           the word at +0x24D (save 0x213C = 0xD7DE,
                           UNKNOWN, written during the opening) */
} CG_PACKED cg_side;              /* 0x27F bytes */

typedef struct {
    uint8_t  magic[16]; /* "CHAOS GEAR V1.00" CONFIRMED */
    uint8_t  save_present; /* 1 after a save (5000:3326) CONFIRMED */
    uint16_t army_count; /* armies in use (4000:6f1a) CONFIRMED */
    cg_army  armies[12]; /* copy of work 0x3003 CONFIRMED */
    cg_entity table_a[32]; /* copy of work 0x3957 CONFIRMED */
    cg_entity table_b[32]; /* copy of work 0x4417 CONFIRMED */
    uint8_t  flags_4ed7[8]; /* UNKNOWN (all 1, set at new game) */
    cg_side  player;    /* copy of work 0x4EDF (money CONFIRMED) */
    cg_side  opponent;  /* copy of work 0x515E (money CONFIRMED) */
    uint16_t word_53dd; /* LIKELY chapter progress (1; cleared 5000:9bd0) */
    uint16_t word_53df; /* LIKELY chapter flag (0) */
    uint8_t  byte_53e1; /* LIKELY chapter flag (0) */
    uint8_t  map_w_minus1, map_h_minus1; /* LIKELY (0x11,0x0B = 18x12) */
    /* map tiles follow: width*height bytes at 0x23F4 (CONFIRMED container;
     * 0x32 army marker CONFIRMED, 0x33 built town LIKELY, rest UNKNOWN);
     * larger chapters use more of the reserved area. */
    uint8_t  map_and_reserved[0x27A5 - 0x23F4]; /* tiles + UNKNOWN zeros */
    /* copy of internal RAM 0x0444-0x046B: */
    uint8_t  chapter;   /* 0-4 (0xFF = none) CONFIRMED */
    uint8_t  flag_445;  /* GUESSED boot/menu flag (checked 4000:4dc4) */
    uint8_t  phase;     /* 0-5 (jump table 4000:4fa1) CONFIRMED */
    uint8_t  param_447; /* LIKELY last event choice/result (5000:1ff6/2012) */
    uint16_t income_effect; /* CONFIRMED word: B7 halve foe / B9 halve both /
                               BE double player income (4000:2c2b), CA (5000:4e8c) */
    uint16_t mode_44a;  /* LIKELY mode word, copied from [0x40E] (4000:89b9) */
    uint16_t map_width, map_height; /* CONFIRMED (5000:3e44 +1 from header) */
    uint16_t scroll_x, scroll_y; /* CONFIRMED map camera (4000:2f22, 5000:40d2) */
    uint16_t cell_x;    /* LIKELY scroll_x>>7 (5000:39c1) */
    uint16_t cell_y;    /* CONFIRMED scroll_y>>7 (5000:39f8) */
    uint16_t bound_x, bound_y; /* LIKELY scroll clamp work (5000:3cb0 region) */
    uint16_t render_cell_x, render_cell_y; /* CONFIRMED transient render
        scratch: scroll>>7 + cell being drawn (5000:3950); value at save time
        is incidental (29,20 in the verified save) */
    uint16_t remain_x, remain_y; /* CONFIRMED remaining scroll distance
                                    (set 0x180 at 5000:3f36, drained 5000:40d2) */
    uint16_t cursor_x, cursor_y; /* CONFIRMED (4000:2f22; cursor-move diff) */
    uint16_t speed_x, speed_y; /* CONFIRMED scroll step 0/+/-0x20 (5000:3f36) */
    uint8_t  tail_zero[0x2FFC - 0x27CD]; /* CONFIRMED zeros (in checksum) */
    uint8_t  gap[2];    /* CONFIRMED zeros (outside checksum) */
    uint16_t checksum;  /* CONFIRMED: sum of LE words 0x0000-0x2FFB, ROR by
                           (sum & 0xFF) bits (5000:314e); proven on 110 images */
} CG_PACKED cg_save;              /* 0x3000 bytes used of the 32 KiB SRAM */

#if !defined(__GNUC__) && !defined(__clang__)
#pragma pack(pop)
#endif

#endif
