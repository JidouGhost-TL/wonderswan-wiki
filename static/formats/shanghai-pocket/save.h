/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Shanghai Pocket, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Shanghai Pocket - cartridge SRAM save block layout.
 *
 * Cart SRAM is 32 KiB and doubles as the game's work RAM: 0x0000-0x7DFF is
 * rebuilt on every boot and is NOT save data. The save is a 0x120-byte block
 * at 0x7E00-0x7F1F, edited in place (no separate save routine; the battery
 * keeps SRAM). Restored to factory defaults from ROM when the signature
 * mismatches (save_check_or_format @ 9000:828c). No checksum: only the
 * 4-byte signature is verified. All multibyte fields are little-endian.
 * Internal EEPROM is never touched by this game.
 */
#ifndef SHANGHAI_POCKET_SAVE_H
#define SHANGHAI_POCKET_SAVE_H

#include <stdint.h>

#define SH_SAVE_OFFSET 0x7E00u /* offset of the save block inside cart SRAM */
#define SH_SAVE_SIZE   0x0120u /* 288 bytes */
#define SH_SIG0 'M'
#define SH_SIG1 'S'
#define SH_SIG2 0x01
#define SH_SIG3 0x03

/* One per game mode: 0 = SHANGHAI, 1 = CHALLENGE, 2 = KONG KONG, 3 = GOLD RUSH.
 * Record base = 0x7E04 + mode * 0x12 (option_screen_open @ 8000:CCCF,
 * option_screen_input @ 8000:D180). Modes 1-2 show only BGM + ROWs on the
 * CONFIG screen, mode 3 shows BGM + LEVEL + ROWs, mode 0 shows all
 * (cursor-skip logic @ 8000:D180). */
typedef struct {
    uint16_t bgm;      /* 0=ON, 1=OFF. confirmed: diff + CONFIG screenshot + 8000:D180/7FF1 */
    uint16_t reserved; /* never shown, never copied, always 0. guessed: padding */
    uint16_t time;     /* time limit 5..11 min; 11 = no limit (shows infinity).
                          confirmed: diffs + screenshots + 8000:D180 range 5..11 */
    uint16_t level;    /* 0=Easy, 1=Normal, 2=Hard. confirmed: 1/2 shown on screen;
                          0 by code (tile shuffle @ 8000:6011: 0 none, 1 coin-flip, 2 full) */
    uint16_t row_art[5]; /* ROW1..ROW5 tile faces: 0=standard, 1=alternate.
                          ROW1/ROW2 confirmed by diff+screenshot; ROW3-5 likely (same loop) */
} sh_options_t; /* 0x12 bytes */

typedef struct {
    uint8_t  sig[4];            /* "MS" 01 03. confirmed: 9000:828c + boot reads */
    sh_options_t opt[4];        /* 0x7E04: per-mode CONFIG. [0] confirmed, [1..3] likely */
    uint8_t  cleared[12];       /* 0x7E4C: SHANGHAI zodiac layouts cleared (1=yes).
                                   likely: set @ 8000:67B5, counted @ 8000:6588; order guessed */
    uint16_t chal_stage;        /* 0x7E58: next CHALLENGE stage 0..20 (20=all done).
                                   likely: board=25+stage @ 8000:8304, INC @ 8000:900C,
                                   CMP 20 @ 8000:8107 */
    uint32_t chal_time[25];     /* 0x7E5A: per-stage play time, 20 used. likely: ticks at
                                   36/s (div chain @ 8000:74E8), ++ each tick capped
                                   at 0x3F480 (=2h), cleared @ 8000:805C */
    uint16_t chal_undos[25];    /* 0x7EBE: per-stage undo count, 20 used. likely: INC @
                                   8000:79C8, cleared @ 8000:805C, summed for rank @ 8000:8EF2 */
    uint32_t kong_top[5];       /* 0x7EF0: KONG KONG top 5, descending. likely: load @
                                   9000:67E4, sort+store @ 9000:69A3/6A4D */
    uint16_t kong_ctr[2];       /* 0x7F04: game-end counters. behavior confirmed
                                   (INC @ 9000:68F3, store @ 9000:6910); meaning guessed */
    uint32_t gold_top[5];       /* 0x7F08: GOLD RUSH top 5, descending. likely, same code */
    uint16_t gold_ctr[2];       /* 0x7F1C: game-end counters. guessed meaning, same code */
} sh_save_t; /* 0x120 bytes total */

#endif
