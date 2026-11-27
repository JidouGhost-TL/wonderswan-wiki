/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Sangokushi for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Sangokushi for WonderSwan.
 * Medium: cartridge SRAM, 32 KiB (0x0000-0x7fff). EEPROM is unused
 * (all 128 bytes identical across every observed state, including boot).
 * Three independent slots of 0xd22 (3362) bytes at 0x2120/0x2e42/0x3b64.
 * No checksum: a slot is valid when its 8-byte header matches
 * (writer 9545:023b, checker 9545:000e, loader 9545:016b).
 * Confidence per field: confirmed / likely / guessed (see the save map page on the wiki).
 */
#ifndef SANGOKUSHI_WS_SAVE_H
#define SANGOKUSHI_WS_SAVE_H

#include <stdint.h>

/* On-disk layout is byte-packed (e.g. population is an unaligned u32). */
#if defined(_MSC_VER)
#define SANGOKUSHI_PACKED
#pragma pack(push, 1)
#else
#define SANGOKUSHI_PACKED __attribute__((packed))
#endif

#define SANGOKUSHI_SRAM_SIZE   0x8000u
#define SANGOKUSHI_SLOT_COUNT  3u
#define SANGOKUSHI_SLOT_SIZE   0xd22u
#define SANGOKUSHI_SLOT_BASE   0x2120u
#define SANGOKUSHI_PROVINCES   19u
#define SANGOKUSHI_OFFICERS    198u
#define SANGOKUSHI_FORCES      19u

/* ---- slot header: valid iff magic=="KOEI", maker==4, game==2, format==0x10 */
typedef struct {
    char    magic[4];   /* "KOEI" (confirmed: 9545:000e checks, 9545:0076 writes) */
    uint16_t maker_code;/* always 4 = publisher id in ROM header (confirmed) */
    uint8_t  game_code; /* always 2 = game id in ROM header (confirmed) */
    uint8_t  format_code;/* always 0x10 (confirmed) */
} SANGOKUSHI_PACKED sangokushi_slot_header; /* 8 bytes */

/* ---- one province record (24 bytes), copy of SRAM work table 0x11c8-0x138f */
typedef struct {
    uint8_t  officer_list;  /* +0x00 first officer of the serving-officers list, 0xff=none (likely: chain 6->7->43.. in prov 12; setter 9000:58b7 range<198) */
    uint8_t  free_list;     /* +0x01 first officer of the ronin-in-province list, 0xff=none (likely: prov15->0x2e force 0xff; setter 9000:5960) */
    uint32_t gold;          /* +0x02 gold, 0..60000 (confirmed: screen 687; setter 9000:5a11 clamps 0xea60; my save: 687->678 after develop order) */
    uint32_t food;          /* +0x06 food, 0..60000 (confirmed: screen 9640; setter 9000:5ac1) */
    uint16_t soldiers;      /* +0x0a soldiers, 0..999 (confirmed: screen 90; setter 9000:5b6d clamps 0x3e7) */
    uint8_t  land;          /* +0x0c land development bar (confirmed: screen 9; my save: 9->21 after develop order; setter 9000:5bea) */
    uint8_t  flood_control; /* +0x0d flood-control bar (confirmed: screen 63; setter 9000:5c63) */
    uint8_t  people_loyalty;/* +0x0e people-loyalty bar (confirmed: screen 53; setter 9000:5cdc) */
    uint32_t population;    /* +0x0f population, 0..50000, stored unaligned (confirmed: screen 1046; setter 9000:5d59 clamps 0xc350) */
    uint8_t  army;          /* +0x13 army bar (training/arms), 0..100 (likely: screen 50; setter 9000:5e05 clamps 100; label from icon) */
    uint8_t  owner_force;   /* +0x14 owning force 0..18, 0xff=none (confirmed: prov12=0x0b player force; clear-all 9000:6361) */
    uint8_t  governor;      /* +0x15 governor officer, 0xff=none (confirmed: screen governor = officer 6; setter 9000:5ef7) */
    uint16_t changed_flags; /* +0x16 dirty bits ORed by every setter, e.g. 0x0800 on gold change (likely: setter code; exact use untraced) */
} SANGOKUSHI_PACKED sangokushi_province; /* 24 bytes */

/* ---- one officer record (12 bytes), copy of SRAM work table 0x0698-0x0fdf */
typedef struct {
    uint8_t  next_officer;  /* +0x00 next officer in province list, 0xff=end (likely: officer 77 linked after joining force 0; setter 9000:6867) */
    uint8_t  health;        /* +0x01 health 0..100; monthly tick drains 5/10 while ill, event at 0 (likely: setter 9000:6da2 clamps 100; tick 9000:0477) */
    uint8_t  force;         /* +0x02 serving force 0..18, 0xff=ronin (confirmed: officer 6 = 0x0b; officer 77 ff->0 on joining) */
    uint8_t  illness;       /* +0x03 illness/injury months left; decremented by the monthly health tick (likely: 9000:6e94 decrements; tick drains health while 1..2, event at 0) */
    uint8_t  experience;    /* +0x04 experience 0..200, += per command (confirmed: officer screen shows けいけん 5 = byte 5; my save: officer 193 +2 after one develop order; adder 9000:6f54) */
    uint8_t  rank;          /* +0x05 0..3, 0xff for most rulers (guessed: setter 9000:6fda limit 3; 4 officers changed in 5 months) */
    uint8_t  status;        /* +0x06 status class: 0 ruler, 1 serving, 3/4/5 ronin stages (likely: setter limit 7; 77: 4->1 on joining; 46: 4->3) */
    uint8_t  misc_counter;  /* +0x07 0..3, incremented only (guessed: 9000:6aea increments while <3; zero changes in 5 months of play) */
    uint8_t  province;      /* +0x08 province 0..18 where the officer is (confirmed: officer 6 = 12 Xinye) */
    uint8_t  transient_ref; /* +0x09 province/force ref or 0xff; 0xff for all 198 officers here (guessed: setter 9000:6bf2 limit 0x13/0xff, clearer 9000:6bae; looks transient) */
    uint16_t changed_flags; /* +0x0a dirty bits, 0x1000 ORed by every setter (likely: setter code) */
} SANGOKUSHI_PACKED sangokushi_officer; /* 12 bytes */

/* ---- one force record (25 bytes), copy of SRAM work table 0x0fec-0x11c6 */
typedef struct {
    uint8_t  ruler;         /* +0x00 ruler officer, 0xff=force not in play (confirmed: force 11 = officer 6 shown as ruler) */
    uint8_t  relations[19]; /* +0x01 attitude toward forces 0..18, 0..100, 50 at start, 0xff self/unused (likely: setter 9000:7a18 caps 100; decays 50->16/32/34 over 5 months) */
    uint8_t  ally;          /* +0x14 allied force, 0xff=none; always set symmetrically on both records (likely alliance: maker 9000:777e pairs A<->B, breaker 9000:782d clears both) */
    uint8_t  ally_months;   /* +0x15 alliance months left, set to 36 (3 years) when made, decremented monthly (likely: 9000:7731 decrements; called from monthly tick 9000:2194) */
    uint8_t  order_sheets;  /* +0x16 remaining order sheets (命令書) 0..7: -1 per command issued (confirmed: screen "uses 1 order sheet"; my save force 11: 3->2; setter cap 7) */
    uint8_t  force_number;  /* +0x17 own force number = record index (likely: 0..0x12 in order) */
    uint8_t  changed_flags; /* +0x18 dirty bits, 0x04 ORed by every setter (likely: setter code) */
} SANGOKUSHI_PACKED sangokushi_force; /* 25 bytes */

/* ---- game progress/settings (35 bytes), copy of WRAM 0x04c1-0x04e3 */
typedef struct {
    uint16_t screen_id;     /* +0x00 current screen/phase number (likely: getter 8000:6364, setter 8000:636e shifts old to +0x02) */
    uint16_t prev_screen_id;/* +0x02 previous screen/phase (likely: 8000:637d) */
    uint8_t  flags;         /* +0x04 bit0 = two-player resume mode, bit7 = second player to move (likely: loader 8000:6276 branches on both) */
    uint8_t  year;          /* +0x05 years since scenario start (confirmed: shown year = start + this; 9000:229f year+1 on month wrap) */
    uint8_t  month;         /* +0x06 month 1..12 (confirmed: screen 6月; 9000:229f month+1, wraps after 12) */
    uint8_t  game_speed;    /* +0x07 speed 0..5 shown as 1..6, default 3 (confirmed: speed menu diff; new-game init 8000:5654 sets 3) */
    uint8_t  unk_08;        /* +0x08 10 at new game, 0x28 here (guessed) */
    uint8_t  scenario;      /* +0x09 scenario 0 (start year 190) / 1 (start year 200) (confirmed: ROM years at file 0x51850/0x52132 via 97ee:0005) */
    uint8_t  unk_0a;        /* +0x0a 0 at new game, 1 here (guessed) */
    uint8_t  player1_force; /* +0x0b force played by player 1 (confirmed: 0x0b = Yuan Shu force on screen; loader 8000:62ce) */
    uint8_t  player2_force; /* +0x0c player 2 force, 0xff = one-player game; slot list shows 1/2 PLAY from this (confirmed: 9545:0133) */
    uint8_t  turn_force;    /* +0x0d force whose turn it is (confirmed: loader compares with +0x0b/+0x0c and swaps via 8000:625c) */
    uint8_t  menu_result;   /* +0x0e last menu result code, stored just before saving (likely: 9000:51b1 writes it from the menu struct; value 0x0c here) */
    uint8_t  flags_0f;      /* +0x0f flags; bit7 cleared when a one-player game loads (likely: 8000:62f2) */
    uint8_t  tick_counter;  /* +0x10 0xfe/0xfd, changes between back-to-back saves (likely a frame counter or RNG state) */
    uint8_t  unk_11[4];     /* +0x11 zero here (guessed) */
    uint8_t  unk_15;        /* +0x15 7 at new game, 6 here; small countdown (guessed) */
    uint8_t  unk_16;        /* +0x16 zero here; set with +0x15 by one 16-bit init write (guessed) */
    uint16_t words[6];      /* +0x17 six 16-bit values, cleared at new game; words[4..5] also cleared on month ticks (guessed: init 8000:5654, month tick 9000:229f) */
} SANGOKUSHI_PACKED sangokushi_game_state; /* 35 bytes */

/* ---- six (officer, province) pairs, copy of SRAM work table 0x0fe0-0x0feb */
typedef struct {
    uint8_t  officer;       /* officer number or 0xff (guessed: accessors range-check <198 / =0xff) */
    uint8_t  province;      /* province number or 0xff (guessed: accessors range-check <19 / =0xff) */
} SANGOKUSHI_PACKED sangokushi_pair; /* 2 bytes; whole table purpose unknown (guessed) */

/* ---- full slot (3362 bytes) */
typedef struct {
    sangokushi_slot_header header;              /* +0x000 (8) */
    sangokushi_province    provinces[19];       /* +0x008 (456) */
    sangokushi_officer     officers[198];       /* +0x1d0 (2376) */
    sangokushi_force       forces[19];          /* +0xb18 (475) */
    sangokushi_game_state  state;               /* +0xcf3 (35) */
    sangokushi_pair        pairs[6];            /* +0xd16 (12) */
} SANGOKUSHI_PACKED sangokushi_slot; /* 0xd22 bytes */

/* ---- whole SRAM image (relevant regions) */
typedef struct {
    uint8_t         work_area[0x2000];          /* 0x0000: live game tables while playing (confirmed: not slots; save copies 0x0698-0x138f minus 0x11c7 out of it) */
    uint8_t         unused_pre[0x120];          /* 0x2000: always zero (confirmed) */
    sangokushi_slot slots[3];                   /* 0x2120/0x2e42/0x3b64 (confirmed) */
    uint8_t         unused_post[0x377a];        /* 0x4886: always zero (confirmed) */
} SANGOKUSHI_PACKED sangokushi_sram;

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif
