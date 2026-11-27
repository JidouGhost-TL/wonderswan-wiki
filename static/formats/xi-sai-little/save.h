/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of XI Little, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout for XI Little.
 * Medium: cartridge SRAM, 32 KiB. The game also uses most of SRAM as work RAM;
 * only the two 0x538-byte blocks below are the save. IEEP (internal EEPROM)
 * is not used by this game.
 *
 * Main block at SRAM 0x3550, identical backup block at SRAM 0x3a88.
 * All multi-byte integers are little-endian.
 */
#ifndef XI_LITTLE_JAPAN_SAVE_H
#define XI_LITTLE_JAPAN_SAVE_H

#include <stdint.h>

/* Letter code used in ranking names: 1=A .. 26=Z, 0=blank.
 * Confirmed: name-entry code stores cursor+1 and 0 for blank (f000:6339,
 * f000:6298, f000:6364); default names spell "SHIFT NOW MAKE THIS GAME XI
 * HAVE FUN" across the ranking rows with A=1. */
#define XI_NAME_BLANK 0

/* One Endless-mode ranking entry: 12 bytes. */
typedef struct {
    uint32_t score;   /* best-first sorted score. Confirmed: insert at
                         f000:7a83-7b23 from game score u32 at work 0x3290;
                         top value 10000 shown as RECORD 010000 in Endless
                         play. */
    uint8_t name[4];  /* player initials, letter codes (see above). Confirmed:
                         copied from entered initials at work 0x3540-0x3543
                         (f000:7af9-7b0e). */
    uint8_t grade[3]; /* result grades 0-4 for score/stat1/stat2, shown on the
                         results screen and stored with the entry. Confirmed:
                         copied from work 0x219c-0x219e (f000:7b11-7b20);
                         thresholds at f000:7840-7969. */
    uint8_t pad;      /* never written by the ranking code; 0. Confirmed by
                         insert code (no store to +0xb). */
} xi_endless_entry; /* 12 bytes */

/* One Time Limited-mode ranking entry: 8 bytes. */
typedef struct {
    uint32_t score;   /* best-first sorted score. Confirmed: insert at
                         f000:7506-7584 from work 0x3290; top value 4210 shown
                         as RECORD 004210 in Time Limited play, matching the
                         mode-select header. */
    uint8_t name[4];  /* player initials, letter codes. Confirmed:
                         from work 0x3540-0x3543 (f000:7581+). */
} xi_timelimit_entry; /* 8 bytes */

/* One entry of the first shared statistics top-3: 8 bytes. */
typedef struct {
    uint16_t value;   /* best value, best-first. Stored value = in-game value
                         minus 1 (both insert paths do DEC AX after loading
                         work u16 0x329e: f000:760c and f000:7b96). Confirmed.
                         WHAT the statistic counts is unknown (small counts:
                         grade thresholds 6/11/31/51 at f000:78b9-78f1). */
    uint8_t pad[2];   /* high word of the 4-byte slot; never written by the
                         insert code (only AX stored). 0 in the natural save. */
    uint8_t name[4];  /* player initials, letter codes. Confirmed. */
} xi_stat1_entry; /* 8 bytes */

/* One entry of the second shared statistics top-3: 8 bytes. */
typedef struct {
    uint32_t value;   /* best value, best-first, full u32 from work 0x32a0
                         (f000:76a7, f000:7c31). Confirmed. WHAT it counts is
                         unknown (grade thresholds 100/250/500/3000 at
                         f000:78f6-7969). */
    uint8_t name[4];  /* player initials, letter codes. Confirmed. */
} xi_stat2_entry; /* 8 bytes */

/* Single best of the third statistic (Endless mode only): 8 bytes. */
typedef struct {
    uint16_t value;   /* best value from work u16 0x3286, replaced only when
                         the new game value is >= the stored best
                         (f000:7c66-7c72). Confirmed. Only the Endless results
                         path updates it (no 0x2288 store in the f000:7489
                         path). WHAT it counts is unknown (default best 30). */
    uint8_t pad[2];   /* never written (f000:7c75 stores initials at +4). 0. */
    uint8_t name[4];  /* player initials, letter codes. Confirmed. */
} xi_stat3_best; /* 8 bytes */

/* One save block (main or backup): 0x538 bytes. */
typedef struct {
    char sig[14];             /* +0x00 "WonderSwan Xi " marking a valid save.
                                 Confirmed: writer copies it from ROM
                                 f000:9154 (f000:845b-847f); loader compares
                                 14 bytes (f000:7fb2); without it the game
                                 boots as if no save exists. */
    uint16_t checksum;        /* +0x0e 16-bit sum of the bytes at +0x10..+0x537
                                 (0x528 bytes). Confirmed: written f000:85f2-
                                 860b, checked f000:80ec-8105; recomputed over
                                 the natural save = 0x5705 = stored. */
    xi_endless_entry endless[8];   /* +0x10 Endless top 8. Confirmed. */
    xi_timelimit_entry timelimit[8]; /* +0x70 Time Limited top 8. Confirmed
                                 (RECORD 004210 in Time Limited play). */
    xi_stat1_entry stat1[3];  /* +0xb0 shared stat top 3 (value = game-1).
                                 Structure confirmed; statistic unidentified. */
    xi_stat2_entry stat2[3];  /* +0xc8 shared stat top 3. Structure confirmed;
                                 statistic unidentified. */
    xi_stat3_best stat3;      /* +0xe0 Endless-only single best. Structure
                                 confirmed; statistic unidentified. */
    uint8_t puzzle_a[100];    /* +0xe8 status byte per puzzle for 100 puzzles.
                                 0xFF = never played (likely: fresh save and
                                 boot defaults are all 0xFF; code tests for
                                 0xFF at f000:4919/4980/4bab/5074/52e8).
                                 Bit 7 tested as a played-state flag
                                 (f000:4924, f000:5143-514d) and counted toward
                                 completion (likely = cleared mark; polarity
                                 likely set=cleared but unresolved). */
    uint8_t puzzle_b[1000];   /* +0x14c status byte per entry for 1000 further
                                 entries. 0xFF = never played (likely, same
                                 evidence; 0xFF-counted at f000:50ae). Bits 7
                                 AND 6 each counted toward completion
                                 (f000:5122-5139), i.e. two flags per entry
                                 (likely two clear marks; meanings unknown). */
    uint8_t start_level;      /* +0x534 starting level cursor 0..unlocked.
                                 Confirmed: level-select code inc/dec clamps
                                 it to [0, unlocked_level] (f000:9de6-9e0c);
                                 natural save value 1 = LEVEL 01 display. */
    uint8_t unlocked_level;   /* +0x535 highest start level unlocked, 2..5.
                                 Confirmed: set to 3/4/5 when all three
                                 Endless grades reach 2/3/4 (f000:796e-79b7);
                                 natural save value 2. */
    uint8_t option;           /* +0x536 menu setting, values 0..4 from a
                                 5-choice menu (cursor stored on confirm at
                                 f000:a030, range clamp f000:9f25-9f2b).
                                 Range confirmed; WHICH setting unknown. */
    uint8_t pad;              /* +0x537 covered by the checksum but never
                                 copied by save or load code (copies end at
                                 +0x536). 0 in the natural save. Confirmed
                                 unused. */
} xi_save_block; /* 0x538 bytes */

#endif
