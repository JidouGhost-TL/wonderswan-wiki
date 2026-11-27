/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Taikyoku Igo - Heisei Kiin (WonderSwan, Japan), from the
 * JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Taikyoku Igo - Heisei Kiin (WonderSwan, Japan).
 *
 * The game keeps ALL of its variables in cartridge SRAM (DS=SS=0x1000) at all
 * times. "Saving" (in-game menu -> 保存終了) only writes the 32-byte resume_key
 * and halts; the rest of the image IS the live variable block. Power-on
 * compares the key with the ROM copy: match = resume in place (one-shot, the
 * key is wiped to 0xFF right after the check), mismatch = clear and new game.
 * There is no checksum. Internal EEPROM is never touched by this game.
 *
 * SRAM image: 128 KiB file, game uses 0x0000-0xCAD3 (+stack to 0xFAE0).
 * All multi-byte integers are little-endian. Board coordinates: x=0 left,
 * y=0 bottom row as shown on screen; rows are always 19 bytes wide.
 */

#ifndef TAIKYOKU_IGO_SAVE_H
#define TAIKYOKU_IGO_SAVE_H

#include <stdint.h>

/* Packed: the image has unaligned words (e.g. u32 rng at 0x12). */
#if defined(__GNUC__) || defined(__clang__)
#define TAIKYOKU_PACKED __attribute__((packed))
#else
#define TAIKYOKU_PACKED
#pragma pack(push, 1)
#ifndef __GNUC__
#pragma pack(pop)
#endif

#endif

/* Resume marker text (Shift-JIS): ワンダースワン版囲碁のキーワード */
#define TAIKYOKU_RESUME_KEY_LEN 32
extern const uint8_t TAIKYOKU_RESUME_KEY[TAIKYOKU_RESUME_KEY_LEN];

/* ---- small records ---- */

/* Function-menu / board task slot at 0x0A14 (24 bytes). */
typedef struct {
    uint16_t state;      /* task state: 0x0BC2 board cursor, 0x07D0 menu list,
                            0x0A28 confirm dialog, 0x1B58 saved+halted (confirmed) */
    uint16_t unk_02;     /* always 0 in saves (guessed: padding) */
    uint16_t unk_04;     /* always 0 in saves (guessed: padding) */
    uint16_t active;     /* 1 while the menu task runs, 0 during play (confirmed) */
    uint16_t unk_08;     /* always 0 (guessed) */
    uint16_t unk_0a;     /* always 0 (guessed) */
    uint16_t unk_0c;     /* always 0 (guessed) */
    uint16_t unk_0e;     /* always 0 (guessed) */
    uint16_t unk_10;     /* always 0 (guessed) */
    uint16_t menu_flag;  /* 0 in game, 0xFFFF menu open, 0x0020 after save (confirmed) */
    uint16_t menu_tag;   /* 0 in game, 3 while menu open (likely: menu id) */
    uint16_t cursor;     /* cursor item 0-7, 5 = 保存終了 (confirmed) */
} TAIKYOKU_PACKED taikyoku_menu_task_t; /* at 0x0A14 */

/* Stone/skill blink-animation channel A at 0x1578 (12 bytes). */
typedef struct {
    uint16_t enable;     /* 1 while the animation runs (confirmed) */
    uint16_t param1;     /* first selector (likely) */
    uint16_t param2;     /* second selector (likely) */
    uint16_t toggle;     /* flips each trigger (confirmed) */
    uint16_t timer;      /* counts 0x96 down to 0, then reloads (confirmed) */
    uint16_t flag;       /* set when param2 != toggle at trigger (confirmed) */
} TAIKYOKU_PACKED taikyoku_anim_a_t; /* at 0x1578 */

/* Animation channel B at 0x1584 (6 bytes, all zero in every save seen). */
typedef struct {
    uint16_t enable;     /* 1 while running (likely, same code shape as A) */
    uint16_t param;      /* selector (likely) */
    uint16_t timer;      /* counts 0x96 down to 0 (likely) */
} TAIKYOKU_PACKED taikyoku_anim_b_t; /* at 0x1584 */

/* Game setup + clocks at 0x154E. */
typedef struct {
    uint16_t size_ptr_off;  /* offset of board-size ROM record: 0x000C 9 lines,
                               0x001E 13 lines (confirmed) */
    uint16_t size_ptr_seg;  /* always 0xC1BE (confirmed) */
    uint16_t play_mode;     /* 0 vs computer; link mode value unseen (guessed) */
    uint16_t unk_1554;      /* always 0 (guessed) */
    uint16_t music_on;      /* BGM switch, 1 = on (likely, code-gated) */
    uint16_t sfx_on;        /* sound-effect switch, 1 = on (likely, code-gated) */
    uint16_t black_is_com;  /* who plays black: 0 = 1P, 1 = COM (confirmed) */
    uint16_t com_level;     /* COM strength 0-3, shown as level 1-4 (confirmed) */
    uint16_t size_index;    /* 0 = 9 lines, 1 = 13 lines (confirmed) */
    uint16_t handicap_index;/* 0 even(komi 6), 1 no-komi, 2-9 stones (confirmed) */
    uint16_t setting_5;     /* 5th link setting, default 10 (guessed) */
    uint16_t tune;          /* current tune number (likely) */
    uint16_t tune_len;      /* tune length (likely) */
    uint16_t music_copy;    /* copy of the music switch (likely) */
    uint16_t music_timer;   /* countdown to restart tune (likely) */
    uint16_t clock_running; /* 1 while a clock runs (likely) */
    uint16_t clock_side;    /* 0 black, 1 white, 0xFFFF stopped (confirmed) */
    uint32_t black_time;    /* black thinking time, frames (~75/s) (confirmed) */
    uint32_t white_time;    /* white thinking time, frames (confirmed) */
} TAIKYOKU_PACKED taikyoku_settings_t; /* at 0x154E, ends 0x1578 */

/* Live game state at 0x18D8 (32 bytes). */
typedef struct {
    uint16_t side_to_move;  /* 1 black, 2 white (likely) */
    uint16_t unk_18da;      /* 2 during play, 0 before (guessed) */
    uint16_t unk_18dc;      /* 1 during play, 0 before (guessed) */
    uint16_t lines;         /* board size in lines: 9 or 13 (confirmed) */
    uint16_t handicap_stones; /* from handicap table (confirmed) */
    uint16_t komi;          /* whole points: 6 even game, else 0 (confirmed) */
    uint16_t counters[10];  /* cleared at start, [4]=1; captures/pass flags
                               suspected, never varied in saves (guessed) */
} TAIKYOKU_PACKED taikyoku_game_t; /* at 0x18D8, ends 0x18F8 */

/* ---- whole image ---- */

typedef struct {
    uint8_t  init_a[0x12];      /* 0x0000: ROM init data (confirmed) */
    uint32_t rng_seed;          /* 0x0012: main RNG state (confirmed) */
    uint16_t unk_0016;          /* 0x0016: zero (guessed) */
    uint16_t disp_layers[3];    /* 0x0018: screen-layer shadow (confirmed) */
    uint8_t  init_b[0x1C6];     /* 0x001E: ROM init data (likely) */
    uint8_t  resume_key[0x20];  /* 0x01E4: save marker, SJIS text (confirmed) */
    uint8_t  unk_0204[0x10];    /* 0x0204: zero (guessed) */
    uint16_t halted;            /* 0x0214: 1 after 保存終了 (confirmed) */
    uint16_t resumed;           /* 0x0216: 1 if this boot resumed (confirmed) */
    uint8_t  sys_a[0x112];      /* 0x0218: sound/timers/tasks (guessed) */
    uint32_t frame_counter;     /* 0x032A: vblank frames (confirmed) */
    uint16_t tick_counter;      /* 0x032E: interrupt ticks (likely) */
    uint8_t  sys_b[0x6E4];      /* 0x0330: display/input/task records (guessed) */
    taikyoku_menu_task_t menu;  /* 0x0A14: menu/board task slot (confirmed) */
    uint8_t  unk_0a2c[0xBD];    /* 0x0A2C: undecided (guessed) */
    uint8_t  board[361];        /* 0x0AE9: 19x19, 0 empty 1 black 2 white,
                                   0xFF off-board (confirmed) */
    uint8_t  board_guard[60];   /* 0x0C52: 59x 0xFF + 00 while playing (likely) */
    uint8_t  board_copy[361];   /* 0x0C8E: board copy, off-board is 00 (likely) */
    uint8_t  copy1_tail[9];     /* 0x0DF7: zero (likely: padding) */
    uint8_t  unk_0e00[0x74E];   /* 0x0E00: incl. link packets (guessed) */
    taikyoku_settings_t setup;  /* 0x154E (see above) */
    taikyoku_anim_a_t anim_a;   /* 0x1578: blink channel A (likely) */
    taikyoku_anim_b_t anim_b;   /* 0x1584: blink channel B (likely) */
    uint16_t move_count;        /* 0x158A: moves played, passes incl. (confirmed) */
    uint8_t  rec1_head;         /* 0x158C: zero (likely: record tag) */
    uint8_t  rec1_board[361];   /* 0x158D: board copy, off-board 00 (likely) */
    uint8_t  rec1_tail[59];     /* 0x16F6: zero (likely: padding) */
    uint8_t  spare_1731;        /* 0x1731: zero (likely: padding) */
    uint8_t  rec2_head;         /* 0x1732: zero (likely: record tag) */
    uint8_t  last_move[361];    /* 0x1733: highlight board, same 19-wide layout.
                                   After move N: single byte 100+N at the played
                                   point, 0 elsewhere (confirmed on 120 saves).
                                   Move 0 with handicap: handicap stones as
                                   plain 1s until the first move clears them;
                                   move 0 even game: all zero (likely) */
    uint8_t  rec2_tail[59];     /* 0x189C: zero (likely: padding) */
    uint8_t  gap_18d7;          /* 0x18D7: zero (likely: padding) */
    taikyoku_game_t game;       /* 0x18D8 (see above) */
    uint8_t  unk_18f8[0x1C];    /* 0x18F8: zero (guessed) */
    uint16_t com_rng;           /* 0x1914: COM RNG state (confirmed) */
    uint16_t com_rng_calls;     /* 0x1916: draws since seed (confirmed) */
    uint8_t  work[0xB1BC];      /* 0x1918: COM search/move/display work (guessed) */
    uint8_t  unused[0x252C];    /* 0xCAD4: zero (confirmed) */
    uint8_t  stack[0xAE0];      /* 0xF000: leftover stack (confirmed unused) */
    uint8_t  unused_high[0x10520]; /* 0xFAE0: zero (confirmed) */
} TAIKYOKU_PACKED taikyoku_sram_t; /* 128 KiB */

#endif
