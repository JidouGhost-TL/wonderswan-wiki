/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kurupara!, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Kurupara! cartridge-EEPROM save image.
 * Medium: 16Kbit serial EEPROM (2048 bytes = 1024 little-endian u16 words),
 * accessed one word at a time through hardware ports.
 * Only words 0x00-0x20 are used. Byte offset of word W = W*2.
 * There is NO checksum; boot validates magic + 3 signed range checks and
 * re-initializes all defaults on any failure (5000:0000).
 */
#ifndef KURUPARA_SAVE_H
#define KURUPARA_SAVE_H

#include <stdint.h>

#define KURUPARA_EEPROM_SIZE   2048
#define KURUPARA_MAGIC         0x1911  /* word 0x00 */
#define KURUPARA_N_PROBLEMS    80      /* progress range 1..80 */
#define KURUPARA_N_RANKS       18      /* rank index range 0..17 */
#define KURUPARA_N_SCORES      5
#define KURUPARA_NAME_CHARS    5       /* Shift-JIS chars */

/* One high-score record. Scores live at words 0x08-0x0C, the attribute
 * pairs at words 0x0D-0x11 (packed lo=attr0, hi=attr1). */
typedef struct {
    uint16_t score;  /* confirmed: u16 score (defaults 200/150/100/50/30) */
    uint8_t  attr0;  /* unknown: attribute byte 0 (defaults 5/6/2/0/3) */
    uint8_t  attr1;  /* unknown: attribute byte 1 (defaults 2/0/2/1/0) */
} kurupara_score_t;  /* evidence: boot init/load 5000:004A-0094,00F2-015B,0277-02E0; */
                     /* runtime save/load 4000:C913/4000:C98A; reset 7000:B063 */

typedef struct {
    /* word 0x00, bytes 0x00-0x01: validity magic.
     * confirmed: must equal 0x1911 or boot re-inits (5000:0010). */
    uint16_t magic;                       /* default 0x1911 */

    /* words 0x01-0x05, bytes 0x02-0x0B: option-derived constants.
     * likely: recomputed by 7000:2690 from option bytes 0xC9B-0xC9F via
     * preset table 7000:26EF {16,32,64,128,2}; exact per-option gameplay
     * meaning unknown. RAM mirrors (note order): [0x107D],[0x1081],
     * [0x1083],[0x107F],[0x1085]. Resettable by 7000:B1F6. */
    uint16_t opt0;                        /* default 16 */
    uint16_t opt1;                        /* default 32 */
    uint16_t opt2;                        /* default 64 */
    uint16_t opt3;                        /* default 128 */
    uint16_t opt4;                        /* default 2 */

    /* word 0x06, bytes 0x0C-0x0D. */
    uint8_t  opt_cycle;  /* likely: 6-state cycling counter 0-5, advanced by
                          * the 75x30-tick timer 7000:CDA7 which re-saves this
                          * word; purpose unknown. Default 0. */
    uint8_t  opt_toggle; /* likely: boolean option flag, toggled by the
                          * options menu (7000:3E9D) and read by game logic
                          * (7000:3C9F, 7000:3CD7, 4000:D2F6); exact option
                          * unknown. Default 1. */

    /* word 0x07, bytes 0x0E-0x0F: problem-collection progress.
     * confirmed: current problem number 1-80; boot requires (signed)<=80
     * (5000:0262); INCed + saved on each clear by 7000:9DF0 (autosave),
     * clamped to 80 at 7000:9E2A; reset to 1 by New-Game paths
     * (7000:33C4/3425/348D); menu +/-1 and +/-10 adjust at 7000:0BCE-0C2C.
     * Proven by a save-to-save diff (1->2) + RAM watch (writer 7000:9E1C). */
    uint16_t progress;                    /* default 1 */

    /* words 0x08-0x0C + 0x0D-0x11, bytes 0x10-0x23: high scores.
     * Scores likely (descending defaults, rank-mode score manager at
     * 4000:C7BF/C7CE); attribute-byte meanings unknown. */
    kurupara_score_t scores[KURUPARA_N_SCORES];

    /* word 0x12, bytes 0x24-0x25: rank-exam certificate, rank index.
     * likely: 0-17 selecting one of 18 rank plates via dispatchers
     * 4000:5C46 and 7000:A652; boot requires (signed)<=18 (5000:02F0). */
    uint16_t rank_index;                  /* default 0 */

    /* words 0x13-0x19, bytes 0x26-0x33: rank-exam stats.
     * unknown: always zero in saves seen; written by rank-mode code
     * (5000:72xx/74xx/76xx/82xx/95xx clusters, 5000:99EC). */
    uint16_t rank_stats[7];               /* default 0 */

    /* words 0x1A-0x1E, bytes 0x34-0x3D: rank holder name.
     * confirmed: 5 x 2-byte Shift-JIS chars (byte-pair order);
     * written by 5000:9DDA (5-word loop from stack scratch 0xE3D9);
     * observed "ああ"+3xU+3000 (a rank-exam save). */
    uint8_t  rank_name[KURUPARA_NAME_CHARS * 2];

    /* word 0x1F, bytes 0x3E-0x3F: rank-exam field.
     * unknown: always zero in saves seen; boot requires (signed)<=18
     * (5000:0305). */
    uint16_t rank_field_1f;               /* default 0 */

    /* word 0x20, bytes 0x40-0x41: exam/chapter progress.
     * likely: highest tier cleared, 0-3; raised by tier-clear handlers
     * 7000:EB40 (->1), 6000:A0A0 (->2), 6000:A650 (->3) and read by
     * dispatcher 6000:8950. Default 0. */
    uint16_t stage;                       /* default 0 */

    /* words 0x21-0x22, bytes 0x42-0x45: reserved, always zero.
     * confirmed: covered by erase loops (4000:6588, 5000:AA30) but never
     * assigned a meaning; no accessor references them. */
    uint16_t reserved_21_22[2];

    /* words 0x23-0x3FF, bytes 0x46-0x7FF: unused, always zero.
     * confirmed: exhaustive ROM scan for EEPROM accessors (168 call sites)
     * shows no code touches these words. */
    uint16_t unused[0x400 - 0x23];
} kurupara_save_t;

#endif /* KURUPARA_SAVE_H */
