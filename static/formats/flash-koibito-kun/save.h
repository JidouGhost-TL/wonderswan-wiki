/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Flash Koibito-kun, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image layout: Flash Koibito-kun, WonderSwan cartridge EEPROM.
 *
 * Medium: 2 KB (16 Kbit) cartridge EEPROM, word-addressed. The game only uses
 * words 0x000-0x100 (bytes 0x0000-0x0201); bytes 0x0202-0x07FF are never
 * touched (all zero in every recorded save; no caller addresses above word
 * 0x100 -- callers of the EEPROM primitives 4000:05c3/0669 enumerated by
 * static analysis: caef, ca3d, cceb, ccbf, cc65, ca1e, cbc7, 0807).
 * Multi-byte integers are little-endian. Word N of the game area = bytes 2*N.
 *
 * The save holds two independent halves (boy/girl); byte 0x34 selects which
 * half is active. There is no save menu: single words are written in place
 * when the hero is picked, a stage starts, a stage result beats the stored
 * best, or an attract demo starts. Word 0x100 (bytes 0x200-0x201) is a
 * checksum: sum16 of words 0x000-0x0FF.
 */

#ifndef FLASH_KOIBITO_SAVE_H
#define FLASH_KOIBITO_SAVE_H

#include <stdint.h>

#define FK_SAVE_SIZE      2048u   /* full cart EEPROM image               */
#define FK_GAME_WORDS     256u    /* checksummed words (0x000-0x0FF)      */
#define FK_CHECKSUM_WORD  0x100u  /* word index of the checksum           */
#define FK_STAGE_COUNT    15u     /* normal stages 0-14; index 15 exists  */
#define FK_RECORD_COUNT   27u     /* records per half (only 0-15 addressable) */

/* One per-stage record: 8 bytes. Updated only when the new score beats the
 * stored one (5000:2ce4 calls 5000:a2a3; returns 1 iff new > stored). */
typedef struct {
    uint16_t time_lo;   /* +0: low word of a u32 little-endian frame counter:
                         *     elapsed stage time in frames. Source RAM 00d5,
                         *     incremented every gameplay tick at 4000:3957
                         *     with carry into time_hi; saturates at
                         *     0x29:0x3295. Confirmed (code). */
    uint16_t time_hi;   /* +2: high word of the frame counter. Source RAM
                         *     00d3. NOTE: byte 0x74 (boy stage-6 record,
                         *     this word) is also read at boot as the RNG
                         *     seed (4000:caef BX=0x3a -> RAM 05b0); only its
                         *     low byte is used, doubled into both seed
                         *     bytes. Likely the game meant byte 0x3a (demo
                         *     number) -- see the save map page on the wiki. Confirmed mechanism,
                         *     mix-up likely. */
    uint16_t score_lo;  /* +4: low word of the 32-bit packed-BCD stage score
                         *     (8 decimal digits, max 09999999). Source RAM
                         *     00db/00dd, accumulated with DAA at 4000:967f,
                         *     saturating at 0x999:0x9999. Confirmed (code:
                         *     DAA chain + saturation + TEST 0x1000). */
    uint16_t score_hi;  /* +6: high word of the packed-BCD score. Source RAM
                         *     00dd. Confirmed. */
} fk_stage_record;

/* Whole 2 KB image. */
typedef struct {
    /* -- best clear rank per stage (written by 5000:2ce4, read by 5000:2087)
     * value = best stage_result ever: 0 = never cleared, 1-3 = clear rank
     * (hearts; computed at 4000:958c-95c4 from a threshold compare, 3 = full
     * marks). A new result is stored only if higher (5000:2d07 JBE).
     * 5000:201b treats nonzero as "cleared" when picking the continue stage;
     * 5000:9aed tests all-3 for the all-perfect path. All zero in every
     * recorded save (no stage was ever cleared in a real save). Layout
     * confirmed (code); rank semantics likely. */
    uint8_t  best_boy[16];    /* 0x0000: stages 0-15, boy. Index 15 reached
                               * only via the all-clear path (5000:201b).
                               * RAM mirror 00ad. */
    uint8_t  best_girl[16];   /* 0x0010: stages 0-15, girl. RAM mirror 00bd. */

    uint8_t  unused_0020[16]; /* 0x0020: never read or written (words
                               * 0x10-0x17; no caller; zero everywhere).
                               * Confirmed unused. */

    /* -- stages reached (bit n = stage n has started; set at stage START,
     * not on clear: 4000:14df/14f5 OR 1<<stage then write via 4000:cc65).
     * DATA screen: bit 0 unlocks the first panel (verified-save screenshot
     * shows the dojo panel open with mask 0x0001). */
    uint16_t reached_boy;     /* 0x0030. Confirmed: diff + code + screenshot. */
    uint16_t reached_girl;    /* 0x0032. Confirmed: diff (girl run) + code. */

    /* -- last chosen hero: 0 = none (opening story plays), 1 = boy,
     * 2 = girl. Written at the title pick (4000:0df8/0e0d), selects which
     * half is loaded (4000:caef/ca3d). */
    uint16_t character;       /* 0x0034. Confirmed: diffs + code + boot-verify
                               * (saved game opens DATA screen; blank plays
                               * the opening). */

    /* -- flag words, one per half. Loaded to RAM 00cf (boy/girl by active
     * half). Bit 1 is tested at 5000:2eb6/2ee2 when all 15 best ranks are 3
     * (selects an alternate result row). No gameplay writer exists anywhere
     * in ROM (full-instruction scan for [0x2f]: only the two loaders write
     * it), so it is always 0 in practice. Mechanism confirmed; purpose of
     * the flag stays guessed. */
    uint16_t extra_boy;       /* 0x0036. Likely. */
    uint16_t extra_girl;      /* 0x0038. Likely. */

    /* -- attract-demo number 0-9: which of the 10 demos plays next. +1 mod 10
     * at every demo start (4000:0807), triggered after 1500 idle frames on
     * the title screen (4000:0d98-0da4), then demo data is copied from ROM
     * bank F2 over RAM 00a0-05cf. */
    uint16_t demo_no;         /* 0x003a. Confirmed: idle-triggered natural
                               * save shows 0001 + demo screenshot + code. */

    uint8_t  unused_003c[4];  /* 0x003c: never read or written (words
                               * 0x1e-0x1f). Confirmed unused. */

    /* -- per-stage records, boy (27 x 8 bytes; indices 0-15 addressable,
     * 16-26 never written: stage index caps at 15 -- 5000:2087 returns
     * 0xffff above 15, 4000:15f6 wraps at 15). RAM mirror 00df. */
    fk_stage_record rec_boy[27];   /* 0x0040-0x0117. Likely (code-only; all
                                    * zero in every save). */

    /* -- per-stage records, girl (+0xd8 word offset in code). RAM mirror
     * 00df (same mirror, active half only). */
    fk_stage_record rec_girl[27];  /* 0x0118-0x01ef. Likely. */

    uint8_t  unused_01f0[16]; /* 0x01f0: never read or written (words
                               * 0xf8-0xff) but inside the checksummed range.
                               * Confirmed unused. */

    /* -- checksum: sum16 (mod 0x10000) of the 256 LE words at 0x0000-0x01ff.
     * Maintained by delta-adjust on every write (4000:cc65) or full recompute
     * (4000:ccbf); verified at boot (4000:cceb) -- mismatch erases words
     * 0x000-0x100 via 4000:ca1e. */
    uint16_t checksum;        /* 0x0200. Confirmed: recomputed over every save
                               * image seen (all match). */

    uint8_t  unused_0202[1534]; /* 0x0202-0x07ff: never touched. Confirmed. */
} fk_save;

#endif /* FLASH_KOIBITO_SAVE_H */
