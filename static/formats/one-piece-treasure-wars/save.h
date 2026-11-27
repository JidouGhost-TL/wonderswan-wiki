/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of One Piece: Treasure Wars, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* One Piece Treasure Wars (Rev 1, WonderSwan) save image layout.
 *
 * Medium: 32 KiB cartridge SRAM (used 0x0010-0x0FBF) + a 12-byte shared
 * record in the console internal EEPROM (see struct ieep_record below).
 * All multi-byte integers are little-endian. Every check word is the bitwise
 * NOT of the 16-bit sum of the bytes after it; an empty slot stores that
 * value plus 1 (so 0x0000 for an all-zero body) and always fails verification.
 * Code addresses are SEG:OFF (writer 4000:161c,
 * loader 4000:1562, header pair 4000:1534/1506, checks 4000:030c/033a and
 * 4000:02a4/02ce).
 */
#ifndef ONEPIECE_TREASURE_WARS_SAVE_H
#define ONEPIECE_TREASURE_WARS_SAVE_H

#include <stdint.h>

#if defined(_MSC_VER)
#pragma pack(push, 1)
#define PACKED
#else
#define PACKED __attribute__((packed))
#endif

/* Session block: slot+0x02, copied from RAM 06B0 (0x89 bytes). */
typedef struct {
    uint8_t game_mode;      /* 06B0: 0 Story, 1 second mode, 2 never saves. Selects slot. Code 5000:2a87. Confirmed. */
    uint8_t island_index;   /* 06B1: story island; indexes flag base table 5000:6472. Reset by mode entries. Likely. */
    uint8_t sub_state;      /* 06B2: board sub-state; cleared before turn saves, else 0x72/0x24... Code 5000:2ad2. Confirmed. */
    uint8_t _pad_b3;        /* 06B3: constant 0x01. Guessed. */
    uint8_t flags_06b4;     /* 06B4: flag byte, bit1 tested 5000:0b4e. Likely. */
    uint8_t byte_06b5;      /* 06B5: bit7 pulsed around script calls 5000:614d. Guessed. */
    uint8_t nibble_06b6;    /* 06B6: low nibble tested 5000:1073. Likely. */
    uint8_t byte_06b7;      /* 06B7: cleared/stored 5000:0817/082a. Guessed. */
    uint8_t index_06b8;     /* 06B8: small index 0/1/2. Guessed. */
    uint8_t unk_06b9[7];    /* 06B9-06BF: const 08 01 d0 00 00 00 c7. Guessed. */
    uint8_t byte_06c0;      /* 06C0: const 0x62. Guessed. */
    uint8_t byte_06c1;      /* 06C1: const 0x2e. Guessed. */
    uint8_t counter_06c2;   /* 06C2: progress counter 00->06->07. Diff. Likely. */
    uint8_t unk_06c3[7];    /* 06C3-06C9: const. Guessed. */
    uint16_t word_06ca;     /* 06CA: init FFFF 5000:0830; source of acting_rec_ofs. Likely. */
    uint8_t byte_06cc;      /* 06CC: 5 then 3. Guessed. */
    uint8_t byte_06cd;      /* 06CD: const 0. Guessed. */
    uint8_t byte_06ce;      /* 06CE: toggles 1/0. Guessed. */
    uint8_t anim_06cf;      /* 06CF: changes nearly every save; animation/frame. Guessed. */
    uint8_t unk_06d0[3];    /* 06D0-06D2: const 0. Guessed. */
    uint8_t byte_06d3;      /* 06D3: cycles 3/2/1. Guessed. */
    uint8_t byte_06d4;      /* 06D4: toggles 0/4. Guessed. */
    uint8_t byte_06d5;      /* 06D5: toggles 1/0. Guessed. */
    uint8_t byte_06d6;      /* 06D6: small, varies. Guessed. */
    uint8_t unk_06d7[3];    /* 06D7-06D9: const 0. Guessed. */
    uint8_t pair_a_06da;    /* 06DA: always equals pair_b. Guessed. */
    uint8_t unk_06db[3];    /* 06DB-06DD: const 0. Guessed. */
    uint8_t pair_b_06de;    /* 06DE: always equals pair_a. Guessed. */
    uint8_t unk_06df[6];    /* 06DF-06E4: const 0. Guessed. */
    uint16_t rng_06e5;      /* 06E5: slow-changing seed-like word. Guessed. */
    uint8_t unk_06e7[2];    /* 06E7-06E8: const 00 80. Guessed. */
    uint16_t script_answer; /* 06E9: FFFF none, 1 yes; gates script save 5000:611e. Confirmed. */
    uint8_t byte_06eb;      /* 06EB: 0x50 then 0x70. Guessed. */
    uint8_t byte_06ec;      /* 06EC: 1 then 0. Guessed. */
    uint8_t unk_06ed[16];   /* 06ED-06FC: const 0 except 06F1=e0. Guessed. */
    uint8_t shuffle16[16];  /* 06FD-070C: permutation of 0..15. Diff. Likely. */
    uint8_t unk_070d[2];    /* 070D-070E: const 00 00. Guessed. */
    uint8_t mask4[4][4];    /* 070F-071E: 11 11 01 00 | 22 22 02 00 | 44 44 03 00 | 88 88 04 00. Guessed. */
    uint8_t byte_071f;      /* 071F: 0x0f. Guessed. */
    uint8_t byte_0720;      /* 0720: const 0. Guessed. */
    uint8_t byte_0721;      /* 0721: const 0x05. Guessed. */
    uint8_t byte_0722;      /* 0722: const 0. Guessed. */
    uint8_t byte_0723;      /* 0723: const 0xf0. Guessed. */
    uint8_t byte_0724;      /* 0724: const 0. Guessed. */
    uint8_t byte_0725;      /* 0725: 00 then e0. Guessed. */
    uint8_t unk_0726[9];    /* 0726-072E: const 0. Guessed. */
    uint16_t turn_count;    /* 072F: FFFF init, 0 first turn (shown Turn 01), inc cap 99. Code+screen. Confirmed. */
    uint8_t unk_0731[2];    /* 0731-0732: const 0. Guessed. */
    uint16_t acting_rec_ofs;/* 0733: acting record offset from char_records. Code 5000:2ace. Confirmed. */
    uint8_t setting_copy;   /* 0735: copy of RAM 0112 at save time. Code 5000:2aa6. Confirmed. */
    uint8_t byte_0736;      /* 0736: 0x3f in runs. Guessed. */
    uint8_t tail_0737[2];   /* 0737-0738: const 0. Guessed. */
} PACKED session_t; /* 0x89 bytes */

/* Character record: 5 per slot at slot+0x8B+R*0x70, RAM 0739+R*0x70.
 * Record 0 = human player's piece; 1-3 = opponents; 4 = parked (coords FE00). */
typedef struct {
    uint8_t turn_order;     /* +00: turn slot 0-4, mirrors turn_order table. Code 5000:06c4. Confirmed. */
    uint8_t char_id;        /* +01: character id, mirrors char_ids table. Likely. */
    uint8_t stat_hp;        /* +02: HP-like (38 player, 28->24 others). Diff. Guessed. */
    uint8_t _pad03;         /* +03: const 0. Guessed. */
    uint8_t stat_ap;        /* +04: AP-like (matches one AP:4 display; mapping unconfirmed). Guessed. */
    uint8_t _pad05;         /* +05: const 0. Guessed. */
    uint8_t stat_lp;        /* +06: LP-like (matches one LP:2 display). Guessed. */
    uint8_t _pad07;         /* +07: const 0. Guessed. */
    uint8_t stat_rp;        /* +08: RP-like (matches one RP:2 display). Guessed. */
    uint8_t _pad09;         /* +09: const 0. Guessed. */
    uint16_t word_0a;       /* +0A: unknown word. Guessed. */
    uint8_t items_a[5];     /* +0C: item list, FF empty. Diff (twin lists). Likely. */
    uint8_t items_b[5];     /* +11: item list, always equals items_a. Diff. Likely. */
    uint8_t unk_16[4];      /* +16: 0xff or 0. Guessed. */
    uint8_t unk_1a[2];      /* +1A: 0 at start, nonzero turn 1. Guessed. */
    uint8_t unk_1c[2];      /* +1C: 0 at start, nonzero turn 1. Guessed. */
    uint8_t unk_1e[2];      /* +1E: 0 at start, nonzero turn 1. Guessed. */
    uint8_t unk_20[18];     /* +20-31: small numbers/flags. Guessed. */
    uint16_t pos_x;         /* +32: pixel X, copy 1. Writer 5000:1dca (write-watch). Confirmed. */
    uint16_t pos_y;         /* +34: pixel Y, copy 1. Writer 5000:1dd2. Confirmed. */
    uint16_t pos_x2;        /* +36: pixel X, copy 2 (== pos_x). Writer 5000:1dda. Confirmed. */
    uint16_t pos_y2;        /* +38: pixel Y, copy 2 (== pos_y). Writer 5000:1de2. Confirmed. */
    uint16_t square;        /* +3A: board square index. Diff. Guessed. */
    uint8_t byte_3c;        /* +3C: 00 then f0/f0/b1. Guessed. */
    uint8_t unk_3d[6];      /* +3D-42: const 0. Guessed. */
    uint8_t byte_43;        /* +43: 00 then 06. Guessed. */
    uint8_t unk_44[6];      /* +44-49: const 0. Guessed. */
    uint8_t steps_left;     /* +4A: movement steps remaining (== steps-left display). Writer 5000:238c. Confirmed. */
    uint8_t byte_4b;        /* +4B: const 0. Guessed. */
    uint8_t byte_4c;        /* +4C: 00 then 02/03/04. Guessed. */
    uint8_t unk_4d[5];      /* +4D-51: const 0. Guessed. */
    uint8_t move_total;     /* +52: dice/move total with steps_left. Writer 5000:2387. Likely. */
    uint8_t byte_53;        /* +53: writer 5000:238b. Guessed. */
    uint8_t unk_54[2];      /* +54-55: const 0. Guessed. */
    uint8_t byte_56;        /* +56: 02/03/0f. Guessed. */
    uint8_t byte_57;        /* +57: const 0. Guessed. */
    uint8_t unk_58[2];      /* +58-59. Guessed. */
    uint8_t byte_5a;        /* +5A: neighbour of 1b47/1b42 writes. Guessed. */
    uint8_t byte_5b;        /* +5B: writer 5000:1b42 writes 0. Guessed. */
    uint8_t byte_5c;        /* +5C: 00/ff. Guessed. */
    uint8_t counter_5d;     /* +5D: per-turn counter 13->12. Writers 5000:1d2a/1d5c. Likely. */
    uint8_t flags_5e;       /* +5E: 05 player; 84/85/9f others turn 1. Guessed. */
    uint8_t tail_5f[17];    /* +5F-6F: const 0 except +62/+63. Guessed. */
} PACKED char_rec_t; /* 0x70 bytes */

/* One game slot: 0x50E bytes at 0x0096 / 0x05A4 / 0x0AB2. */
typedef struct {
    uint16_t check;         /* +00: NOT(sum of all bytes after it). Code 4000:033a/02ce. Confirmed. */
    session_t session;      /* +02: RAM 06B0 block. Confirmed. */
    char_rec_t chars[5];    /* +8B: RAM 0739 block. Confirmed. */
    uint8_t reserved[6];    /* +2BB: skipped by copiers; zero. Code 4000:161c. Confirmed. */
    uint8_t area_0a97[0x5a];/* +2C1: RAM 0A97; zero. Guessed. */
    uint8_t map_table[0x100];/* +31B: RAM 0991 island squares. Code+diff. Guessed. */
    uint8_t board_marks[0x40];/* +41B: RAM 0B00 4x16B, FF at +3. Guessed. */
    uint8_t turn_order[5];  /* +45B: RAM 0AF1 per-record turn slots. Code 5000:06c4. Confirmed. */
    uint8_t char_ids[5];    /* +460: RAM 0AF6 per-record ids. Likely. */
    uint8_t sysword_lo;     /* +465: RAM 0680 (0x20). Writer 5000:406b. Likely. */
    uint8_t sysword_hi;     /* +466: RAM 0681 (0x0d, island?). Writer 5000:406f. Likely. */
    uint8_t area_0bba[0xa7];/* +467: RAM 0BBA; zero. Guessed. */
} PACKED slot_t; /* 0x50E bytes */

/* Whole cartridge SRAM image (32 KiB; bytes past 0x0FC0 unused). */
typedef struct {
    uint8_t unused0[0x10];  /* 0x0000: never written. Confirmed. */
    char magic[0x10];       /* 0x0010: "ONE-PIECE T_Wars". Code 4000:0206. Confirmed. */
    uint16_t header_check;  /* 0x0020: NOT(sum of 0x22-0x95). Code 4000:030c/02a4. Confirmed. */
    uint8_t hdr_reserved[0x10]; /* 0x0022: never copied; zero. Confirmed. */
    uint8_t hdr_flags[6];   /* 0x0032: RAM 0A91 shared progress flags. Code 4000:1534/1506. Confirmed. */
    uint8_t hdr_unused[0x5a];/* 0x0038: never copied; zero. Confirmed. */
    uint8_t hdr_unlocks[4]; /* 0x0092: RAM 0D7C unlock bits. Code 6000:5830/5a39. Confirmed. */
    slot_t slots[3];        /* 0x0096: island-start / in-progress / mode-1. Confirmed. */
    uint8_t unused1[0x7040];/* 0x0FC0: never written. Confirmed. */
} PACKED sram_image_t;

/* Console internal-EEPROM shared record area (2 KiB image; game uses 0x00-0x17). */
typedef struct {
    uint8_t order[7];       /* 0x00: console-wide record order; 00=this game latest. Likely. */
    uint8_t order_rsv[5];   /* 0x07: zero. Likely. */
    uint16_t id;            /* 0x0C: owner tag 0x0101 from ROM footer. Code 5000:04ea. Confirmed. */
    uint8_t game;           /* 0x0E: game number 0x1E. Code 5000:04ee. Confirmed. */
    uint8_t flags[9];       /* 0x0F: RAM 0A91-0A99 copy. Code 5000:04c9. Confirmed. */
} PACKED ieep_record_t;

#endif
