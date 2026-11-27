/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kidou Senshi Gundam - Giren no Yabou - Tokubetsu Hen - Aoki Hoshi no Hasha, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Kidou Senshi Gundam - Giren no Yabou - Tokubetsu Hen -
 * Aoki Hoshi no Hasha.
 *
 * Medium: cartridge SRAM, 32 KiB (0x8000 bytes). The console internal EEPROM
 * is never touched (identical in every save checked).
 * Layout: live tables at 0x0000-0x0B2B, settings at 0x0B2C-0x0B30, then
 * four slots of 0x1BF4 bytes at 0x1000 + n*0x1BF4 (n = 0..2 files,
 * 3 = battle suspend). Trailing 0x7FD0-0x7FFF unused.
 *
 * Each confidence tag is one of: confirmed / likely / guessed.
 * Code addresses are SEG:OFF in the disassembly (9000 = main bank).
 */
#ifndef GIRen_AOKI_SAVE_H
#define GIRen_AOKI_SAVE_H

#include <stdint.h>

/* On-disk layout: all structs are byte-packed. */
#if defined(_MSC_VER)
#define AOKI_PACKED
#pragma pack(push, 1)
#else
#define AOKI_PACKED __attribute__((packed))
#endif

#define AOKI_SRAM_SIZE   0x8000u
#define AOKI_SLOT_SIZE   0x1BF4u
#define AOKI_SLOT_BASE(n) (0x1000u + (unsigned)(n) * AOKI_SLOT_SIZE)
#define AOKI_SLOT_COUNT  4
#define AOKI_CRC_LEN     0x1BF2u   /* bytes covered by the checksum */

/* ---- slot header + campaign block (writer 9000:83b6, loader 9000:8810) ---- */
typedef struct {
    uint8_t  sign[2];        /* +0x00 "WV"; slot without it = NO DATA. confirmed:
                                written 9000:84b1, checked 9000:8312 */
    uint16_t version;        /* +0x02 always 0, else slot rejected. confirmed:
                                written 9000:84c9, checked 9000:8344 */
    uint32_t play_time;      /* +0x04 play time in frames (75/s), cap 27000000
                                (100 h), shown HH:MM capped at 99 h. confirmed:
                                tick 9000:3ece, decode 9000:3ee9, draw 9000:aed1;
                                diff: 11258 (00:02 on screen) -> 12248 same game */
    uint32_t ap;             /* +0x08 action points (money), 0..999999, shown
                                6 digits on file list. confirmed: add c000:3845
                                (caps 999999), sub c000:3889, draw 9000:aed1;
                                2000 matches screen */
    uint32_t ap_total_low;   /* +0x0C lifetime AP gained below 1000000. likely:
                                c000:38c1 keeps it mod 1e6 */
    uint32_t ap_total_mil;   /* +0x10 millions of lifetime AP, cap 99999. likely:
                                c000:38c1 carry + cap 0x1869F */
    uint16_t turn;           /* +0x14 turn number from 1, shown TURN nnn.
                                confirmed: init 1 c000:37a0, +1 c000:37ed,
                                draw 9000:aed1; 1 matches TURN 001 */
    uint16_t battle_turn;    /* +0x16 turn counter inside a tactical battle,
                                set to 1 at battle start. likely: c000:37f2,
                                c000:37fd */
    uint8_t  commander;      /* +0x18 1 = Garma Zabi, 2 = M'Quve; selects name,
                                portrait, rank and ROM area table. confirmed:
                                select 9000:9cc2 (c000:37cf 1/2), draw 9000:af45;
                                1 matches screen name */
    uint8_t  state_flag_a;   /* +0x19 1 at new game; an event-table entry sets 2.
                                guessed: c000:3802/3806 */
    uint8_t  player_force;   /* +0x1A player force number (mirror of 076e).
                                guessed: c000:3989 writes both */
    uint8_t  phase_step;     /* +0x1B step counter within the turn, reset each
                                turn. likely: c000:3990/3996 */
    uint8_t  turn_start;     /* +0x1C 1 at new game, one-shot cleared on first
                                read. likely: c000:37a0 sets, c000:3a85 clears */
    uint8_t  devel_level;    /* +0x1D development level from 1, rises with
                                completed projects. likely: init c000:37a0,
                                raise c000:3a5e */
    uint8_t  scenario[4];    /* +0x1E four state bytes from turn loop/title.
                                guessed: c000:3a09/3a23/3a2b/3a33 */
    uint8_t  misc[3];        /* +0x22 three state bytes (work 29e0-29e2).
                                guessed: c000:3aee/3af4/3b1c/3b22 */
    uint8_t  save_icon;      /* +0x25 icon id stamped at save (0..3), drawn on
                                file list. likely: stamped c000:39bb from
                                scenario+commander, drawn 9000:aed1/c000:e5b2;
                                0 in all observed saves */
    uint8_t  turn_counter;   /* +0x26 per-turn counter. guessed: c000:3aee */
    uint8_t  battle_flag;    /* +0x27 battle-related flag. guessed: c000:3b1c */
} AOKI_PACKED aoki_slot_header_t;        /* sizeof = 0x28; whole block copied RAM 29c6 */

/* ---- area data ---- */
typedef struct {
    uint8_t owner[0x37];     /* +0x28 one byte per map area (areas 1..54, byte 0
                                unused): holding force. likely: new-game copy
                                from ROM 8000:(cmd-1)*0x37 (c000:3cce), set
                                c000:3d14, count c000:3d24 */
    uint8_t value[0x30];     /* +0x5F 48 per-area values (ROM 8000:006e at new
                                game, seen 0x1e..0x46). guessed: c000:3e04 */
} AOKI_PACKED aoki_areas_t;

/* ---- personnel: 256 records x 8 bytes (RAM 0ed6) ---- */
typedef struct {
    uint8_t flag;            /* byte 0: cleared at init. guessed: c000:402e */
    uint8_t id;              /* byte 1: from ROM record. guessed */
    uint8_t unk2;            /* byte 2: from ROM record. guessed */
    uint8_t rank;            /* byte 3: rank index; commander's rank text shown
                                on file list (Garma record byte3 = 9 = colonel).
                                likely: 9000:af79 reads it */
    uint8_t rest[4];         /* bytes 4..7: zero in observed saves. guessed */
} AOKI_PACKED aoki_person_t;             /* 256 entries at slot +0x8F; init c000:401a/402e
                                from 0x21-byte ROM records (67ca:4180) */

/* ---- whole slot ---- */
typedef struct {
    aoki_slot_header_t hdr;  /* +0x00 */
    aoki_areas_t areas;      /* +0x28 */
    aoki_person_t person[256]; /* +0x8F */
    uint16_t devel[241];     /* +0x88F development list states (low byte used).
                                guessed: c000:49fb/4a0f/4ab4 init from ROM list */
    uint16_t items[211];     /* +0xA71 item flags, bits 1/2/4.
                                guessed: c000:51e0/51ed/5212/5229 */
    uint8_t  live_copy[0xB2C]; /* +0xC17 copy of SRAM 0000-0B2B (live game
                                tables, 0x82-byte records incl. unit coords at
                                0080+id*0x82 stamped by suspend 9000:b857).
                                confirmed: copied 9000:861a, restored 9000:8a45;
                                identical to live SRAM in every observed save */
    uint8_t  events[0x80];   /* +0x1743 128 event flags by number. likely:
                                clear c000:3b28, get c000:3b3c, set c000:3b43 */
    uint8_t  projects[0x10]; /* +0x17C3 16 project states; nonzero count drives
                                development level. likely: c000:3c28/3c3c/3c43,
                                counted c000:3a3f */
    uint8_t  battle_pending; /* +0x17D3 nonzero = enter tactical battle from
                                turn loop. likely: clear 9000:9b05, read 9000:9b0b */
    uint8_t  work_16da[0x28];/* +0x17D4 40 bytes RAM 16da. unknown contents
                                (guessed: accessors b000:b948..c5e9) */
    uint8_t  flags_a[0x80];  /* +0x17FC 1024 one-bit flags; first 199 cleared
                                each turn. likely: c000:3b4c/3b6f/3c00 */
    uint8_t  gap1[0x0C];     /* +0x187C never written, always 0. confirmed:
                                writer clears slot, no copy covers it */
    uint8_t  flags_b[0x40];  /* +0x1888 512 more one-bit flags (1024..1535).
                                likely: c000:3b6f */
    uint8_t  work_2a0c[4];   /* +0x18C8 4 bytes RAM 2a0c. unknown (guessed:
                                9000:8764/8b96 only) */
    uint8_t  work_2a49[0x0C];/* +0x18CC 12 bytes RAM 2a49. unknown (guessed:
                                9000:8764/8b96 only) */
    uint8_t  work_1702[0x9C];/* +0x18D8 156 bytes RAM 1702, tactical-map use.
                                unknown (guessed: accessors e000:5b68..5df6) */
    uint8_t  battle[6];      /* +0x1974 6 battle bytes. guessed: c000:67dc/
                                67f0/67f7 */
    uint8_t  force_copy;     /* +0x197A copy of RAM 076e = player force.
                                guessed: 9000:87da/8c0f, c000:3989 */
    uint8_t  battle_resume;  /* +0x197B set when suspended inside a battle,
                                checked at battle restart. likely: 9000:87f5/
                                8c2a, d000:0b85/0c9b/0e9e, cleared 9000:1c7a */
    uint8_t  gap2[0x276];    /* +0x197C..0x1BF1 never written, 0. confirmed */
    uint16_t crc;            /* +0x1BF2 CRC-16/X-25 (poly 0x8408 refl, init
                                FFFF, xorout FFFF) over slot+0..+1BF1, LE.
                                confirmed: 9000:11d4 + table 9000:02ca;
                                recomputed OK on every observed slot */
} AOKI_PACKED aoki_slot_t;               /* sizeof = 0x1BF4 */

/* ---- whole SRAM image ---- */
typedef struct {
    uint8_t  live[0xB2C];    /* 0x0000 live game tables (not a save by itself).
                                confirmed: writer 9000:861a copies into slot */
    uint8_t  settings_sign[2]; /* 0x0B2C "WV". confirmed: c000:3c56 */
    uint8_t  opt_save_prompt;/* 0x0B2E nonzero = offer save each turn start
                                (default 1). likely: read c000:3c92 at 9000:a4f3 */
    uint8_t  opt_2;          /* 0x0B2F option value (default 0). guessed:
                                c000:3ca6/3cb0, option menu 9000:a58e..a936 */
    uint8_t  opt_3;          /* 0x0B30 option value (default 2). guessed:
                                c000:3cba/3cc4, option menu 9000:a629..aa4f */
    uint8_t  unused_low[0x4CF]; /* 0x0B31..0x0FFF never written. likely: zero
                                in every save checked */
    aoki_slot_t slot[4];     /* 0x1000 files 1..3 + suspend. slot base formula
                                confirmed: 9000:8312/83b6/8810, all four slots
                                probed at boot; file 3 base proven by new save */
    uint8_t  unused_high[0x30]; /* 0x7FD0..0x7FFF past last slot. likely */
} AOKI_PACKED aoki_sram_t;               /* sizeof = 0x8000 */

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif
