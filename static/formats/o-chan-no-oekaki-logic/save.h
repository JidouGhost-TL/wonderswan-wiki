/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Ou-chan no Oekaki Logic, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Ou-chan no Oekaki Logic - cartridge EEPROM save image (2048 bytes).
 *
 * The chip is a 16Kbit serial EEPROM (1024 words). The game only ever reads
 * and writes EVEN word numbers, so live data sits at chip bytes 4k..4k+1 and
 * bytes 4k+2..4k+3 of every group are always zero. All words little-endian.
 * There is no checksum; integrity is the OEKAKI marker, erased first and
 * rewritten last on every save (8000:61ea/8000:6174), checked at 8000:990b.
 */
#ifndef OEKAKI_SAVE_H
#define OEKAKI_SAVE_H

#include <stdint.h>

#define OEKAKI_SAVE_SIZE 2048

/* One live game word plus its never-used padding word. */
typedef struct {
    uint16_t val;   /* live data (game word) */
    uint16_t pad;   /* always 0: odd chip words are never addressed */
} oe_word_t;        /* confirmed: code uses even word numbers only; all saves */

/* Settings word (chip 0x010, game word 8). */
#define OE_BGM_MASK        0x0007  /* 0-5 music tune, 6 = music off (likely:
                                     8000:4110 skips BGM start when 6;
                                     options menu 8000:2d80 cycles 0-6) */
#define OE_SE_MASK         0x0018  /* sound effects 0-2, 2 = off (likely:
                                     8000:6056/8000:60cf skip sound when 2) */
#define OE_ASSIST_BIT      0x0020  /* clue auto-mark: 0 = on, 1 = off (likely:
                                     8000:4b30/6930/7622 draw completion
                                     markers only when 0) */
#define OE_RESUME_LOGIC    0x0040  /* unfinished logic puzzle stored (confirmed:
                                     set in a real save + Resume offered; cleared on
                                     completion at 8000:682a) */
#define OE_RESUME_STORY    0x0080  /* unfinished story puzzle stored (likely:
                                     code 8000:62a5/65e4/6858; no story save
                                     observed) */
#define OE_CHAPTER_MASK    0x0F00  /* story chapter 1-8 (likely: (n-1)*9 indexes
                                     story flags; 8000:5eee picks gfx set) */
#define OE_UNUSED_HI       0xF000  /* kept from old value, never set (likely) */

/* Puzzle categories for cleared-bit / best-time numbering. */
#define OE_CAT0_BASE 0     /* shown as 初級 (confirmed on screen) */
#define OE_CAT0_COUNT 89   /* confirmed: 8000:6123, screen shows 000/089 */
#define OE_CAT1_BASE 89
#define OE_CAT1_COUNT 90   /* confirmed: 8000:6123 */
#define OE_CAT2_BASE 179
#define OE_CAT2_COUNT 70   /* confirmed: 8000:6123 */
#define OE_CAT3_BASE 249
#define OE_CAT3_COUNT 51   /* confirmed: 8000:6123 */
#define OE_STORY_BASE 300  /* story puzzles (confirmed: 8000:50d0 base 300) */
#define OE_STORY_COUNT 72  /* 8 chapters x 9 (confirmed: 8000:b4f2 loop) */

/* Grid cell marks (2 bits per square). */
#define OE_MARK_EMPTY 0
#define OE_MARK_CROSS 1    /* confirmed: in a real save, cell (2,1) holds 1, shows X */
#define OE_MARK_DOT   2    /* confirmed: in a real save, cells (3,1),(3,4) hold 2 */
#define OE_MARK_FILL  3    /* confirmed: in a real save, cells match filled squares */

typedef struct {
    /* 0x000: "OE" (game word 0). Commit marker, written last. confirmed. */
    oe_word_t magic0;
    /* 0x004: "KA" (game word 2). confirmed. */
    oe_word_t magic1;
    /* 0x008: "KI" (game word 4). confirmed. */
    oe_word_t magic2;
    /* 0x00c: bit0 logic save exists, bit8 story save exists (game word 6).
       confirmed: 8000:6174 sets by mode; 8000:94dc gates Continue on them. */
    oe_word_t exists;
    /* 0x010: settings, see OE_* bits above (game word 8). */
    oe_word_t settings;
    /* 0x014-0x070: solved-puzzle bits, 24 words, bit n of word k =
       puzzle 16k+n (game words 10..56 step 2). confirmed: 8000:6343 packs
       RAM 0459; a byte diff between two real saves sets bit 0 after clearing puzzle 0. */
    oe_word_t cleared[24];
    /* 0x074-0x084: never written. confirmed. */
    oe_word_t unused_074[5];
    /* 0x088: unfinished logic puzzle: lo = category 0-3, hi = index
       (game word 0x44). confirmed: in a real save, 0x0000 = 初級 No.001 on screen. */
    oe_word_t resume_logic_puzzle;
    /* 0x08c: elapsed time on it, BCD mm:ss (game word 0x46). confirmed:
       in a real save, 0x0122, screen shows 01:22. */
    oe_word_t resume_logic_time;
    /* 0x090-0x160: its grid, 2 bits/square, row-major, 25x15 (game words
       0x48.., 53 words; only the first 47 hold grid, rest stale buffer).
       confirmed: a real save decodes to the 8 filled squares on screen. */
    oe_word_t resume_logic_grid[53];
    /* 0x164: unfinished story puzzle: lo = 4, hi = story index
       (game word 0xb2). likely: code only, no story save observed. */
    oe_word_t resume_story_puzzle;
    /* 0x168: time left on it, BCD mm:ss, counts down from 30:00
       (game word 0xb4). likely: code only. */
    oe_word_t resume_story_time;
    /* 0x16c-0x23c: its grid, same packing (game words 0xb6.., 53 words).
       likely: code only. */
    oe_word_t resume_story_grid[53];
    /* 0x240-0x6ec: best clear time per logic puzzle 0-299, BCD mm:ss,
       0xFFFF = none (game words 0x120.., 300 words). confirmed: in a real save,
       word 0 = 0x0005 after a 00:05 clear. */
    oe_word_t best_time[300];
    /* 0x6f0: story map cursor column 0-2 (game word 0x378). likely:
       8000:b4f2 moves 0-2 by d-pad; 8000:b006 draws cursor from it.
       Written only when saving in story mode. */
    oe_word_t story_cursor_col;
    /* 0x6f4: story map cursor row 0-2 (game word 0x37a). likely: same. */
    oe_word_t story_cursor_row;
    /* 0x6f8: chapter-clear sequence state, high byte
       (0/0x100/0x200/0x300); low byte always 0 (game word 0x37c).
       likely: 8000:b4f2 transitions. */
    oe_word_t story_chapter_seq;
    /* 0x6fc: story play-time, +1 about every minute (game word 0x37e).
       likely: 8000:589a +1 per 4441 ticks at 75 ticks/s. */
    oe_word_t story_play_minutes;
    /* 0x700-0x7ff: never written (highest word used is 0x37e). confirmed. */
    oe_word_t unused_700[64];
} oekaki_save_t;

#endif /* OEKAKI_SAVE_H */
