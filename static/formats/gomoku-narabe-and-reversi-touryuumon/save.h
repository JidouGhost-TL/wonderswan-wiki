/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Gomoku Narabe & Reversi - Touryuumon, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image: Gomoku Narabe & Reversi - Touryuumon, WonderSwan.
 * Medium: cartridge SRAM, 32 KiB (256 Kbit), battery-backed.
 * The game also runs its stack/data segment in SRAM (8000:000B sets
 * ES=SS=DS=1000h, SP=5AB0), so bytes 0x0000-0x7CFF are live work RAM that
 * changes every frame; only 0x7D00-0x7F5D is save data. Proof: tracing boot-time
 * reads against a real save shows only 0x7D00-0x7DED read before being written.
 * Internal EEPROM (128 B) is console owner data the
 * game never writes (identical at boot and after real play).
 * Protection: none -- only a 4-byte signature at 0x7D00, see the save map page on the wiki.
 */
#ifndef TOURYUUMON_SAVE_H
#define TOURYUUMON_SAVE_H

#include <stdint.h>

#define TOURYUUMON_SRAM_SIZE 0x8000u
#define TOURYUUMON_SAVE_OFF  0x7D00u
#define TOURYUUMON_SAVE_END  0x7F5Eu   /* one past last used byte */

/* Signature bytes, must equal ROM a29b:000e..0011 ("MS" 01 03). */
#define TOURYUUMON_SIG0 0x4Du
#define TOURYUUMON_SIG1 0x53u
#define TOURYUUMON_SIG2 0x01u
#define TOURYUUMON_SIG3 0x03u

/* ---- options (effective values; written by options screen 8000:B11B and by
 * the defaults writer 8000:5241 when opt_saved==0) ---- */

typedef struct {
    uint8_t bgm;        /* 0x7D04: 1=ON, 0=OFF. code 8000:B129 (stored inverted
                         * from menu), read 8000:008F before BGM; a diff across
                         * real saves confirms it
                         * (default 1 written on entering main menu). CONFIRMED */
    uint8_t se;         /* 0x7D05: 1=ON, 0=OFF. code 8000:B130, read 8000:009F;
                         * confirmed by a diff across real saves (01->00). CONFIRMED */
    uint8_t cursor;     /* 0x7D06: 0=frame, 1=arrow, 2=hand. code 8000:B121,
                         * read 8000:6266 (gomoku cursor draw); diff across real
                         * saves shows 00->02; hand cursor visible on screen. CONFIRMED */
    uint8_t saved;      /* 0x7D07: 1 once options confirmed on the options
                         * screen; while 0 the game (re)writes defaults.
                         * code 8000:B133 set, 8000:077B check, 8000:0775
                         * clear; confirmed by a diff across real saves (00->01). CONFIRMED */
} touryuumon_options_t;

/* ---- gomoku slot header (free match and tournament share the writer) ---- */

typedef struct {
    uint8_t level;      /* 0=beginner, 1=intermediate, 2=advanced. From game
                         * object+0x0A (8000:606E); set from settings menu
                         * row 0x11 (8000:6A76) or round data (8000:6A30).
                         * a real save shows 0, and the matching screenshot shows beginner. CONFIRMED */
    uint8_t turn;       /* side to move: 1=black, 0=white. Always equals the
                         * player's colour (autosave triggers on the player's
                         * turn, 8000:768A). From object+0x15 (8000:607C);
                         * black stones are written only when nonzero
                         * (8000:6CC6). CONFIRMED */
    uint8_t colour;     /* player colour: 1=black, 0=white. From object+0x17
                         * (8000:6076); menu choice inverted 8000:6A6C, random
                         * in tournament 8000:6A1E. One real save = 1 (screenshot: black),
                         * another with round=0 (white). CONFIRMED */
    uint8_t rule;       /* 1=plain gomoku, 2=renju. From [0x32D8] (8000:607F);
                         * menu choice+1 (8000:6A4A), forced 2 in tournament
                         * (8000:6A18); selects forbidden-masks 0x3F vs 0x07
                         * at 8000:6B00. Menu order 五目/連珠 confirmed on screen. CONFIRMED */
} touryuumon_gomoku_hdr_t;

/* ---- reversi slot header ---- */

typedef struct {
    uint8_t level;      /* 0=beginner, 1=intermediate, 2=advanced. From
                         * object+0x0A (8000:7A31); menu row 0x11 (8000:89B1)
                         * or round data (8000:8994). A real save shows 0 with beginner
                         * selected (matching screenshot). CONFIRMED */
    uint8_t turn;       /* side to move: 0=black, 1=white (== player colour at
                         * save time). This polarity is OPPOSITE to gomoku's.
                         * From [0x067E] (8000:7A3C), toggled after every move
                         * (8000:920A/92D8/93B9), init 0 = black first
                         * (8000:8A00). A real save shows 0, black (1P) to move. CONFIRMED */
    uint8_t colour;     /* player colour: 0=black, 1=white. From object+0x15
                         * (8000:7A36); menu row 0x10 stored directly, no
                         * inversion (8000:89AA; default index 0 = black, matching
                         * screenshot), random in tournament (8000:8985). Compared
                         * against [0x067E] for the human/COM dispatch
                         * (8000:9882) and the autosave trigger (8000:924B).
                         * A real save shows 0, 1P black. CONFIRMED */
} touryuumon_reversi_hdr_t;

/* ---- full save area (offsets relative to SRAM base) ---- */

typedef struct {
    uint8_t sig[4];             /* 0x7D00: "MS" 01 03. CONFIRMED */
    touryuumon_options_t opt;   /* 0x7D04. CONFIRMED */

    /* --- gomoku free match vs COM --- */
    uint8_t gf_saved;           /* 0x7D08: 1=unfinished game stored (menu offers
                                 * start over / continue). Set 8000:609F,
                                 * cleared 8000:60F4/0789, checked 8000:078F.
                                 * Diffs across real saves show it set and cleared in turn,
                                 * and set with a verified resume. CONFIRMED */
    touryuumon_gomoku_hdr_t gf; /* 0x7D09. CONFIRMED */
    uint8_t gf_board[225];      /* 0x7D0D: 15x15 row-major, idx=row*15+col:
                                 * 0=empty, 1=black, 2=white. Displayed as-is
                                 * (identity verified 7/7 black stones in a real save).
                                 * board[0]==3 means "no resumable board"
                                 * (loader 8000:613F refuses). Copy loop
                                 * 8000:6034, from work board words at
                                 * 0x2788+2*(0x28+r*19+c). CONFIRMED */

    /* --- reversi free match vs COM --- */
    uint8_t rf_saved;           /* 0x7DEE: 1=stored. Set 8000:7A5C, cleared
                                 * 8000:7AB1/079D, checked 8000:07A3.
                                 * Confirmed by a diff across real saves (0->1). CONFIRMED */
    touryuumon_reversi_hdr_t rf;/* 0x7DEF. CONFIRMED (a real save = 00 00 00) */
    uint8_t rf_board[64];       /* 0x7DF2: 8x8 in WORK-board order,
                                 * idx=work_row*8+work_col: 0=empty, 2=black,
                                 * 1=white (INVERTED vs gomoku). The on-screen
                                 * board is TRANSPOSED (screen row = work
                                 * column; 10/10 stones verified across real saves).
                                 * board[0]==3 means "no resumable board"
                                 * (8000:7AFB). Copy loop 8000:79F2 from the
                                 * 10x10 work board at 0x115C. Verified by real
                                 * play. CONFIRMED */

    /* --- gomoku tournament (勝ち抜き戦) --- */
    uint8_t gt_active;          /* 0x7E32: 1=tournament can be continued. Set
                                 * 8000:B51C/6098, cleared 8000:5A35/07B1,
                                 * checked 8000:07BC/5878. Confirmed by a diff
                                 * across real saves.
                                 * CONFIRMED */
    touryuumon_gomoku_hdr_t gt; /* 0x7E33: rule always 2 (renju) here; colour
                                 * random per round (00 seen in one real save, 01 in another).
                                 * CONFIRMED */
    uint8_t gt_board[225];      /* 0x7E37: as gf_board. First cell 3 = between
                                 * rounds (8000:60EE/B50D); menu hides continue
                                 * for it (8000:587F). Seen in a real save. CONFIRMED */
    uint8_t gt_wins;            /* 0x7F18: tournament rounds won. Inc after a
                                 * won round 8000:7798, reset 8000:B512/07B1/
                                 * 5A30, shown 8000:B503/6C3A, handicap store
                                 * 8000:B735. Always 0 in the saves examined (no round won).
                                 * LIKELY */

    /* --- reversi tournament --- */
    uint8_t rt_active;          /* 0x7F19: 1=can be continued. Set 8000:B549/
                                 * 7A55, cleared 8000:5A29/07CA, checked
                                 * 8000:07D5/590D. Code only, never played.
                                 * CONFIRMED (code) */
    touryuumon_reversi_hdr_t rt;/* 0x7F1A: as rf header. Code only (writer
                                 * tournament branch 8000:79EA). LIKELY */
    uint8_t rt_board[64];       /* 0x7F1D: as rf_board; first cell 3 = between
                                 * rounds (8000:7AAB/B53A, check 8000:5914).
                                 * Code only, always 0 in the saves examined. LIKELY */
    uint8_t rt_wins;            /* 0x7F5D: rounds won. Inc 8000:99C7, reset
                                 * 8000:B53F/07CF/5A24, shown 8000:B530/8C53,
                                 * store 8000:B73D. Always 0 in the saves examined. LIKELY */
} touryuumon_save_t;

/* 0x7F5E-0x7FFF: unused, always zero, no code references. LIKELY. */

/* The save area above is contiguous from 0x7D00 to 0x7F5D (606 bytes). */
_Static_assert(sizeof(touryuumon_save_t) == 0x25E, "save area size");
_Static_assert(__builtin_offsetof(touryuumon_save_t, rf_saved) == 0xEE, "7DEE");
_Static_assert(__builtin_offsetof(touryuumon_save_t, gt_active) == 0x132, "7E32");
_Static_assert(__builtin_offsetof(touryuumon_save_t, gt_wins) == 0x218, "7F18");
_Static_assert(__builtin_offsetof(touryuumon_save_t, rt_active) == 0x219, "7F19");
_Static_assert(__builtin_offsetof(touryuumon_save_t, rt_wins) == 0x25D, "7F5D");

#endif
