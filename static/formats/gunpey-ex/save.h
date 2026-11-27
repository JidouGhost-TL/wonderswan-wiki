/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Gunpey EX, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* GunPey EX - cartridge EEPROM save image layout (2048 bytes).
 * The console's internal EEPROM is unused by this game (all zero in every
 * observed save). The cartridge EEPROM is accessed as 16-bit words; every
 * word write is retried up to 3 times (ROM e000:464e / e000:10eb).
 * There is no checksum; integrity rests on two text markers (see below).
 */
#ifndef GUNPEY_EX_JAPAN_SAVE_H
#define GUNPEY_EX_JAPAN_SAVE_H

#include <stdint.h>

/* Packed: several 32/64-bit fields sit at odd alignments (e.g. the counter
 * copy at 0x28c), matching the game's unaligned word accesses. */
#if defined(__GNUC__) || defined(__clang__)
#define GPX_PACKED __attribute__((packed))
#else
#define GPX_PACKED
#endif

/* Best record for a score-based mode (ENDLESS/STAGE/TIME ATTACK/FREE).
 * Kept in RAM at 12e4/12ec/12fa/1302 and written by e000:4226. */
typedef struct {
    uint32_t score;   /* best score in units of 100 (screen shows value*100). confirmed: diff game-over save 500pts->5; code f000:5e06 etc. */
    uint16_t sub;     /* ENDLESS/TIME/FREE: panels erased (0-9999, code f000:34a2 cap); STAGE: stage reached (RAM 0eba). confirmed(likely per-mode): code + diff for ENDLESS. */
    uint16_t rank;    /* performance rank 0-6 from score/stage thresholds (code f000:5996 etc.), shown as icons (code f000:5bfb table CS:6b92). confirmed-by-code (never nonzero in observed saves). */
} GPX_PACKED gpx_best_score_t; /* 8 bytes */

/* Best record for PUZZLE mode (RAM 12f4, written by e000:4226). */
typedef struct {
    uint16_t puzzle_no; /* highest puzzle number reached; new record when >= stored (code f000:5fb2). likely: code-only. */
    uint8_t  sec;       /* clear-time seconds, low byte of RAM 0eb2 (timer code f000:398e/39ca). likely: code-only. */
    uint8_t  min;       /* clear-time minutes, low byte of RAM 0eb0. likely: code-only. */
    uint16_t rank;      /* performance rank 0-6 (code f000:5a74; rank 6 needs puzzle>=100, 60:00). confirmed-by-code. */
} GPX_PACKED gpx_best_puzzle_t; /* 6 bytes */

/* One history-ring entry: entries are 0x20 apart (index*0x20, code e000:43ea),
 * but only 24 bytes are used (value at +0, data at +8..+23). The 8-byte gap
 * after entries 0-8 is unused; after entry 9 there is no gap: the scene flags
 * begin immediately at 0x210. Written by e000:43ea from RAM 1158/135e. */
typedef struct {
    uint16_t value;     /* outcome code 0-3, shown as an icon (setters f000:83e3..9b43; display f000:b98c masks &3). likely: always 0 in observed saves. */
    uint8_t  _pad0[6];  /* never written. likely. */
    uint8_t  data[16];  /* 16 detail bytes from RAM 135e (shown by f000:b9f8). guessed: never observed nonzero. */
} GPX_PACKED gpx_history_t; /* 24 bytes used */
typedef struct {
    gpx_history_t e;
    uint8_t _gap[8];    /* +24..+31: never written. likely. */
} GPX_PACKED gpx_history_gap_t; /* 32 bytes stride */

typedef struct {
    /* 0x000: format marker. If it mismatches at boot (e000:40c0, called from
     * f000:011c), the game rewrites it and wipes/re-creates everything. confirmed. */
    char magic[16]; /* "HENO_EX_VER_00.3" (ROM e000:4126). */

    /* 0x010: ENDLESS best. confirmed: code f000:5e06 + diff (game over: score 5, panels 5). */
    gpx_best_score_t endless;
    uint8_t _pad_endless[24]; /* cleared by e000:4136, never otherwise written. confirmed. */

    /* 0x030: STAGE best. likely: code f000:5edc (no diff observed). */
    gpx_best_score_t stage;
    uint8_t _pad_stage[24]; /* confirmed zero (e000:4136). */

    /* 0x050: PUZZLE best. likely: code f000:5fb2 (no diff observed). */
    gpx_best_puzzle_t puzzle;
    uint16_t _pad_puzzle0;    /* part of cleared 0x20 block. confirmed zero. */
    uint8_t  _pad_puzzle[24]; /* confirmed zero (e000:4136). */

    /* 0x070: TIME ATTACK best. likely: code f000:606e (no diff observed). */
    gpx_best_score_t time_attack;
    uint8_t _pad_time[24]; /* confirmed zero. */

    /* 0x090: FREE best. likely: code f000:6144 (no diff observed). */
    gpx_best_score_t free;
    uint8_t _pad_free[24]; /* confirmed zero. */

    /* 0x0b0: total play counter, 64-bit (RAM 0ea6, +1 per game-loop tick in
     * six loops f000:6bcc..82ec; saved by e000:4226 with records).
     * likely: diffs show growth after games (2505, 7897). */
    uint64_t play_counter;
    uint8_t _pad_counter[24]; /* 0x0b8: zero; live code saves only 8 bytes (16-byte fns e000:4484/4493 are dead, no callers). likely. */

    /* 0x0d0: history ring index (next slot 0-9, RAM 0e6e). confirmed: code e000:43ea/443e. */
    uint16_t history_index;
    uint8_t _pad_hist[6]; /* 0x0d2: zero. likely. */
    gpx_history_gap_t history[9]; /* 0x0d8-0x1f7: ring entries 0-8 with gaps. */
    gpx_history_t history_last; /* 0x1f8-0x20f: ring entry 9 (no trailing gap). */

    /* 0x210: scene-unlocked flags, 1 byte per scene (1 = available).
     * Defaults: scenes 0,5,10,15,20 set (e000:4192). Set by e000:44a4
     * (caller e000:653a), tested by e000:44c8. confirmed: code + boot diff. */
    uint8_t scene_unlocked[32];

    /* 0x230: current background scene per mode (ENDLESS,STAGE,PUZZLE,TIME,FREE).
     * Defaults 0,5,10,15,20. Set by e000:44fa (callers f000:a863 mode=RAM 0e90-6,
     * f000:b461), read by e000:451e. confirmed: code + diffs (ENDLESS 05->0a->0f; STAGE 05->0a). */
    uint8_t mode_scene[5];
    uint8_t _pad_scene[3];  /* 0x235: written zero with the block. confirmed. */
    uint8_t _pad_238[8];    /* 0x238: never written. likely. */

    uint8_t _pad_240[32];   /* 0x240: cleared by e000:4218; no other writer/reader found. guessed (unused). */

    /* 0x260: suspend marker "EXIST_CONTINUE_D" (ROM e000:457a). Present =
     * CONTINUE offered on title (checked e000:4536 from e000:5d6f); written
     * after the data by e000:4558 (from f000:ad9b SAVE>YES); erased after a
     * resume by e000:420a (from f000:addd), so a suspend resumes once.
     * confirmed: code + diff + reviewer CONTINUE test. */
    char continue_marker[16];

    /* 0x270-0x46d: suspended game: 255 RAM words copied by the 98-entry table
     * at ROM e000:49f0 (writer e000:458a, loader e000:45ec), 0xFFFF-terminated. */
    uint16_t rng_a;         /* 0x270: RNG state word 1 (RAM 0e0a; gen e000:0b08). confirmed. */
    uint16_t rng_b;         /* 0x272: RNG state word 2 (RAM 0e0c). confirmed. */
    uint16_t game_state;    /* 0x274: program state (RAM 0e8e, low byte used). likely. */
    uint16_t mode;          /* 0x276: game mode + 6 (6 ENDLESS..10 FREE; RAM 0e90; used f000:a85a). confirmed: STAGE save = 7. */
    uint16_t sub_state;     /* 0x278: sub-state (RAM 0e92). likely. */
    uint16_t state_aux;     /* 0x27a: state value (RAM 0e94). guessed. */
    uint16_t scene;         /* 0x27c: background scene (RAM 0e96). confirmed: =5 castle, matches 0x231. */
    uint16_t unk_27e;       /* 0x27e: game var (RAM 0e98; 4 in save). guessed. */
    uint32_t score;         /* 0x280: score x100, cap 999999 (RAM 0e9a; f000:347c). confirmed: 0 = SCORE 00000000. */
    uint16_t score_gain;    /* 0x284: points added for current clear (RAM 0e9e; f000:347c). likely. */
    uint16_t panels;        /* 0x286: panels erased, cap 9999 (RAM 0ea0; f000:34a2). confirmed-by-code (0 in save). */
    uint16_t unk_288;       /* 0x288: (RAM 0ea2). guessed. */
    uint16_t unk_28a;       /* 0x28a: (RAM 0ea4). guessed. */
    uint64_t counter_copy;  /* 0x28c: copy of play counter (RAM 0ea6; 677 in save). confirmed. */
    uint16_t panel_no;      /* 0x294: PANEL number on screen (RAM 0eae; f000:34d9/3c39). confirmed: 15 = "PANEL 015". */
    uint16_t minutes;       /* 0x296: game timer minutes 0-100 (RAM 0eb0; f000:398e/39ca). likely: code-only (0 in save). */
    uint16_t seconds;       /* 0x298: game timer seconds 0-59 (RAM 0eb2). likely: code-only. */
    uint16_t frames;        /* 0x29a: game timer frames 0-74 75Hz (RAM 0eb4). likely: code-only. */
    uint16_t countdown;     /* 0x29c: nonzero = timer counts down (RAM 0eb6; f000:39ca). likely: code-only. */
    uint16_t rank;          /* 0x29e: current performance rank 0-6 (RAM 0eb8; f000:5996 etc.). confirmed-by-code (0 in save). */
    uint16_t stage_no;      /* 0x2a0: stage/puzzle number (RAM 0eba; inc f000:3c3e). confirmed: 1 = "STAGE 1". */
    uint16_t level;         /* 0x2a2: level, +1 each time panel progress crosses threshold (RAM 0ebc; f000:34c5). likely: code-only. */
    uint16_t panel_thresh;  /* 0x2a4: panels per level, init 12 every mode (RAM 0ebe; inits f000:6ebc..8b70). likely: 12 in save. */
    uint16_t panel_prog;    /* 0x2a6: panel progress toward next level (RAM 0ec0; f000:34b7). likely: code-only. */
    uint16_t vars_2a8[6];   /* 0x2a8: RAM 0ec2-0ecd (6 words via 2 table entries). guessed. */
    uint16_t unk_2b4;       /* 0x2b4: (RAM 0ece). guessed. */
    uint16_t unk_2b6;       /* 0x2b6: (RAM 0ed0). guessed. */
    uint16_t vars_2b8[2];   /* 0x2b8: (RAM 0ed2-0ed5; 0x0105,0 in save). guessed. */
    uint16_t vars_2bc[2];   /* 0x2bc: (RAM 0ed6-0ed9; 1,0 in save). guessed. */
    uint16_t unk_2c0;       /* 0x2c0: (RAM 0eda). guessed. */
    uint16_t unk_2c2;       /* 0x2c2: (RAM 0edc). guessed. */
    uint16_t vars_2c4[16];  /* 0x2c4: RAM 0ede-0efd game vars (0x74fc,0xf0,... in save). guessed. */
    uint16_t unk_2e4;       /* 0x2e4: (RAM 0efe). guessed. */
    uint16_t unk_2e6;       /* 0x2e6: (RAM 0f04). guessed. */
    uint16_t unk_2e8;       /* 0x2e8: (RAM 0f06). guessed. */
    uint16_t unk_2ea;       /* 0x2ea: (RAM 0f08; 1 in save). guessed. */
    uint16_t board_a[48];   /* 0x2ec: playfield array 1 (RAM 0f0e). likely: code table; cell encoding unknown. */
    uint16_t board_b[48];   /* 0x34c: playfield array 2 (RAM 0fce). likely. */
    uint16_t board_c[48];   /* 0x3ac: playfield array 3 (RAM 108e). likely. */
    uint16_t vars_40c[4];   /* 0x40c: RAM 10f6-10fd. guessed. */
    uint16_t vars_414[4];   /* 0x414: RAM 10fe-1105. guessed. */
    uint16_t unk_41c;       /* 0x41c: (RAM 1106). guessed. */
    uint16_t unk_41e;       /* 0x41e: (RAM 1108). guessed. */
    uint16_t unk_420;       /* 0x420: (RAM 110a; 1 in save). guessed. */
    uint16_t unk_422;       /* 0x422: (RAM 110c; 0x1e7=487 in save). guessed. */
    uint16_t vars_424[8];   /* 0x424: RAM 110e-111d. guessed. */
    uint16_t vars_434[4];   /* 0x434: RAM 111e-1125. guessed. */
    uint16_t vars_43c[2];   /* 0x43c: RAM 1126-1129. guessed. */
    uint16_t unk_440;       /* 0x440: (RAM 112a). guessed. */
    uint16_t panel_dec;     /* 0x442: subtracted from PANEL count on score add (RAM 112c; f000:34d9). likely: code-only. */
    uint16_t panels_clear;  /* 0x444: panels erased by current clear; added to total then zeroed (RAM 112e; f000:34a2/34d0). likely. */
    uint16_t vars_446[3];   /* 0x446: RAM 1130-1135. guessed. */
    uint16_t clear_aux;     /* 0x44c: per-clear value zeroed with the score add (RAM 1136; f000:34d3). likely: code-only. */
    uint16_t vars_44e[8];   /* 0x44e: RAM 1138-1147. guessed. */
    uint16_t unk_45e;       /* 0x45e: (RAM 1148; 0x02a4=676 in save). guessed. */
    uint16_t unk_460;       /* 0x460: (RAM 114a). guessed. */
    uint16_t unk_462;       /* 0x462: (RAM 114c). guessed. */
    uint16_t unk_464;       /* 0x464: (RAM 114e; 0xd382 in save). guessed. */
    uint16_t vars_466[4];   /* 0x466: RAM 1150-1157. guessed. */

    uint8_t _pad_46e[18];   /* 0x46e-0x47f: never written. likely. */

    /* 0x480: WonderGate (online-feature) data, 9 words (EEPROM words 0x240-0x248).
     * Read by f000:c81e into RAM 15d9 (caller f000:bab0 copies to live RAM 13d0),
     * written by f000:c7ea from RAM 13d0 (callers f000:c7a9 commit, f000:c95a clear).
     * likely: code paths confirmed; all zero in every observed save (no adapter). */
    uint16_t wg_id;         /* 0x480: id/mode word (only low 4 bits used: bab0 masks &0xf into RAM 13d0). */
    uint16_t wg_data[8];    /* 0x482: payload (RAM 13d2-13e0). */

    uint8_t _pad_tail[878]; /* 0x492-0x7ff: never written. likely. */
} GPX_PACKED gpx_save_t;

_Static_assert(sizeof(gpx_save_t) == 2048, "save image is 2048 bytes");
_Static_assert(sizeof(gpx_best_score_t) == 8, "score record is 8 bytes");
_Static_assert(sizeof(gpx_best_puzzle_t) == 6, "puzzle record is 6 bytes");
_Static_assert(sizeof(gpx_history_t) == 24, "history entry uses 24 bytes");
_Static_assert(sizeof(gpx_history_gap_t) == 32, "history stride is 32 bytes");

#endif
