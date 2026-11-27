/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Pro Mahjong Kiwame for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki. */
/* Pro Mahjong Kiwame for WonderSwan - cartridge SRAM layout.
 * 8 KB chip (offsets 0x0000-0x1FFF). Files are usually padded to 32 KB;
 * bytes past 0x1FFF are padding, not on the chip (ROM header save type 01).
 * SRAM is mapped at segment 0x1000. No checksum: validity is the magic "KW".
 */
#ifndef KIWAME_SAVE_H
#define KIWAME_SAVE_H

#include <stdint.h>

/* Game character code: u16le index into the game's kana/kanji table.
 * Only 0x0030 = U+306A NA is confirmed (see screenshots); 0x0000 = empty. */
typedef uint16_t kw_char;

/* 3-byte big-endian BCD score in hundreds of points (00 02 50 = 25000). */
typedef uint8_t kw_score_bcd[3];

/* One 8-byte turn-log record (sources: RAM 041D,0418,0415,04E6,042F,0416,014B,014C).
 * Byte meanings are not identified; observed shapes are 07 02 02 00 ... (first
 * record of a hand) and 07 02 0D 80 ... with occasional 00 FF 0D 80 ... */
typedef uint8_t kw_turn_rec[8];

/* Suspend slot: snapshot of one unfinished hand plus its turn log.
 * Slots: 0x0C00 type A, 0x0F00 type B, 0x1200/0x1500/0x1800/0x1B00 kept hands,
 * 0x1E00 kept-hand replay (only 0x200 bytes fit before the chip end; the log
 * is never written there). Size 0x300. */
typedef struct {
    uint8_t  suspend_valid;      /* 0x00: 1 = unfinished hand here, offers continue */
    uint8_t  game_step;          /* 0x01: game sequence step (RAM 0480); 4 during a hand */
    uint8_t  opponents[3];       /* 0x02: computer opponent ids (RAM 0491-0493) */
    uint8_t  random_1;           /* 0x05: random 0-3 drawn at deal (RAM 04B0) */
    uint8_t  random_2;           /* 0x06: random 0-3 drawn at deal (RAM 04B2) */
    uint8_t  seat_order[4];      /* 0x07: shuffled seating 0-3 (RAM 0494-0497) */
    uint8_t  match_setting;      /* 0x0B: match setting (RAM 012E) */
    uint8_t  match_type;         /* 0x0C: match type (RAM 0122); 0 = type A */
    kw_score_bcd scores_start[4];/* 0x0D: scores when the hand began (RAM 019B-01A6) */
    uint8_t  round_0127;         /* 0x19: round/deposit state (RAM 0127) */
    uint8_t  round_0128;         /* 0x1A: (RAM 0128) */
    uint8_t  round_0129;         /* 0x1B: (RAM 0129) */
    uint8_t  hand_0484;          /* 0x1C: hand state (RAM 0484) */
    uint8_t  hand_048a[2];       /* 0x1D: hand state (RAM 048A-048B) */
    uint8_t  hand_04a6;          /* 0x1F: hand state (RAM 04A6) */
    uint8_t  hand_04ea;          /* 0x20: hand state (RAM 04EA) */
    uint8_t  hand_012f[4];       /* 0x21: hand state (RAM 012F-0132) */
    uint8_t  hand_04e9;          /* 0x25: hand state (RAM 04E9) */
    uint8_t  wall[136];          /* 0x26: tile wall in draw order (RAM 0367-03EE) */
    uint8_t  wall_end;           /* 0xAE: always 0xFF */
    /* 0xAF: turn log: kw_turn_rec records back to back, ended by FF FF. */
    uint8_t  turn_log[0x300 - 0xAF];
} kw_suspend_slot;

typedef struct {
    uint8_t  magic[2];           /* 0x0000: "KW"; anything else wipes 0000-1FFF */
    kw_char  player_name[4];     /* 0x0002: player name (RAM 03F0-03F7) */
    uint8_t  player_level;       /* 0x000A: level-1 (RAM 0120 & 0x7F); 0 = LEVEL 1 */
    uint8_t  level_progress;     /* 0x000B: progress value (RAM 0121) */
    uint8_t  best_A[2];          /* 0x000C: best score type A, 2-byte BE BCD hundreds */
    uint8_t  best_B[2];          /* 0x000E: best score type B */
    uint8_t  record2_A;          /* 0x0010: best of counter 0120, type A */
    uint8_t  record2_B;          /* 0x0011: best of counter 0121, type B */
    uint8_t  record3_A;          /* 0x0012: best of BCD counter 0122, type A */
    uint8_t  record3_B;          /* 0x0013: best of BCD counter 0123, type B */
    uint8_t  option_0014;        /* 0x0014: setting (RAM 012D); new player = 7 */
    uint8_t  tips_seen[100];     /* 0x0015: tip page n seen flag at 0x0015+n-1 */
    uint8_t  kept_status[4];     /* 0x0079: kept-hand slots: 2 = empty, 1 = in use */
    kw_char  kept_titles[4][8];  /* 0x007D: kept-hand slot titles, 8 chars each */
    uint16_t table_A[6];         /* 0x00BD: six u16 values, type A (use unknown) */
    uint16_t table_B[6];         /* 0x00C9: same, type B */
    uint8_t  reserved_00d5[0x44];/* 0x00D5: no reader/writer; zero in all saves */
    uint8_t  menu_choice_A;      /* 0x0119: last menu choice type A (RAM 0486) */
    uint8_t  menu_choice_B;      /* 0x011A: last menu choice type B */
    uint8_t  setting_011b;       /* 0x011B: menu setting (use unknown) */
    uint8_t  setting_011c;       /* 0x011C: menu setting (use unknown) */
    uint8_t  reserved_011d;      /* 0x011D: no access found; zero in all saves */
    uint8_t  progress_011e[2];   /* 0x011E: per-type progress pair (use unknown) */
    uint8_t  progress_0120[2];   /* 0x0120: per-type counter; best kept at 0010/0011 */
    uint8_t  progress_0122[2];   /* 0x0122: per-type BCD counter; best at 0012/0013 */
    uint8_t  progress_0124;      /* 0x0124: cleared on level-up (use unknown) */
    uint8_t  turn_A;             /* 0x0125: turn number type A, BCD (1 = 1巡目) */
    uint8_t  turn_B;             /* 0x0126: turn number type B, BCD */
    uint16_t match_A1[4];        /* 0x0127: four values (RAM 018A-0191), type A */
    uint16_t match_B1[4];        /* 0x012F: same, type B */
    uint8_t  match_0137[2];      /* 0x0137: one byte per type (RAM 04E6) */
    uint8_t  pend_best_A[3];     /* 0x0139: 0x80 + 2-byte BCD score awaiting announcement */
    uint8_t  pend_best_B[3];     /* 0x013C: same, type B */
    uint8_t  pend_rec2[4];       /* 0x013F: pending flags for record 2 */
    uint8_t  pend_rec3[4];       /* 0x0143: pending flags for record 3 */
    kw_score_bcd scores_A[4];    /* 0x0147: live match scores type A (RAM 019B-01A6) */
    uint8_t  state_A[4];         /* 0x0153: match state type A (RAM 012F-0132) */
    uint8_t  byte_A_0157;        /* 0x0157: match byte type A (RAM 04A6) */
    uint8_t  reserved_0158;      /* 0x0158: no access found; zero in all saves */
    kw_score_bcd scores_B[4];    /* 0x0159: live match scores type B */
    uint8_t  state_B[4];         /* 0x0165: match state type B */
    uint8_t  bytes_B_0169[2];    /* 0x0169: match bytes type B (2nd use unseen) */
    uint8_t  byte_016b[2];       /* 0x016B: one byte per type (RAM 014D) */
    uint8_t  pair_016d[2];       /* 0x016D: menu value pair (use unknown) */
    uint8_t  flag_016f;          /* 0x016F: 0x80 set/cleared around match start */
    uint8_t  seat_0170;          /* 0x0170: random seat 0-3 for next match setup */
    uint8_t  oppdata_A[6];       /* 0x0171: opponent bytes type A (RAM 0162-0166,04E6) */
    uint8_t  oppdata_B[6];       /* 0x0177: same, type B */
    uint8_t  reserved_017d[0x83];/* 0x017D: no access found; zero in all saves */
    uint8_t  work_tasks[0x100];  /* 0x0200: NOT SAVE DATA: parked task slots */
    uint8_t  work_screen[0x800]; /* 0x0300: NOT SAVE DATA: background tile backup */
    uint8_t  work_sprite[0x100]; /* 0x0B00: NOT SAVE DATA: sprite table backup */
    kw_suspend_slot slot_A;      /* 0x0C00: suspended hand, type A */
    kw_suspend_slot slot_B;      /* 0x0F00: suspended hand, type B */
    kw_suspend_slot kept[4];     /* 0x1200: kept hands 1-4 */
    /* 0x1E00: replay slot (0x200 bytes to chip end; same layout, log unused) */
    uint8_t  replay[0x200];
} kw_save;

#endif
