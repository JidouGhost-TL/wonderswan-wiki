/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Engacho! for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Engacho! for WonderSwan — cartridge EEPROM save image (128 bytes).
 *
 * The cartridge holds a 1-Kbit (64-word) serial EEPROM. The game uses it as
 * ONE fixed 128-byte record: a 6-byte magic, a 120-byte payload copied
 * verbatim from RAM 0B80-0BF7, and a 2-byte checksum. The console's internal
 * EEPROM is never touched by this game (identical in every save observed).
 *
 * Write order (f000:0a68): word0, word1, word2=0 (invalidate), words 3-62,
 * word63 = checksum, then word2=0x4B59 (commit). A torn write fails the
 * magic test at boot and the game silently uses defaults.
 */
#ifndef ENGACHO_SAVE_H
#define ENGACHO_SAVE_H

#include <stdint.h>

#define ENGACHO_SAVE_SIZE 128
#define ENGACHO_RAM_SAVE_BASE 0x0B80  /* payload mirrors RAM 0B80-0BF7 */

/* Checksum: over the 60 payload words (bytes 0x06-0x7D):
 *   lo = sum of the 60 low bytes  (mod 256)
 *   hi = XOR of the 60 high bytes
 * stored little-endian at 0x7E. Loader f000:0ac8 recomputes and compares. */
static inline uint16_t engacho_checksum(const uint8_t *img)
{
    unsigned lo = 0, hi = 0;
    int i;
    for (i = 3; i < 63; i++) {
        lo = (lo + img[2 * i]) & 0xFF;
        hi ^= img[2 * i + 1];
    }
    return (uint16_t)(lo | (hi << 8));
}

#pragma pack(push, 1)
typedef struct {
    /* 0x00: magic "NAC0YK" (words 0x414E,0x3043,0x4B59). Third word is the
     * commit marker, written last. Evidence: diff blank->save; writer
     * f000:0a68, loader f000:0ac8 compare all three. confirmed */
    char magic[6];
    /* 0x06: PUZZLE mode progress: highest stage cleared, 0-100 (100 opens the
     * hidden 5th menu mode). u8. Evidence: code f000:2bb5 max-update from
     * RAM 0B80; menu tests at f000:1946/1b4f; 0 in all saves. likely */
    uint8_t puzzle_cleared;
    /* 0x07: hidden-mode progress: highest stage cleared, 0-100. u8.
     * Evidence: code f000:3dbd max-update from RAM 0B81. likely */
    uint8_t hidden_mode_cleared;
    /* 0x08: VS COM progress: highest opponent cleared, 0-100. u8.
     * Evidence: code f000:3ee0 max-update from RAM 0B82. likely */
    uint8_t vscom_cleared;
    /* 0x09: unknown, always 0; zeroed by save_defaults, no readers found.
     * Evidence: code f000:1172 only. guessed */
    uint8_t unk_09;
    /* 0x0A: PUZZLE best-move records, one byte per stage 1-100; 0xFF =
     * uncleared. u8[100]. Evidence: code f000:2ba2-2ba8 min-update from
     * move counter RAM 027E; defaults 0xFF; all 0xFF in all saves. likely */
    uint8_t puzzle_best_moves[100];
    /* 0x6E: unknown/unused 7 bytes, 0 in all saves. Evidence: zeroed by
     * f000:1172; no readers. guessed */
    uint8_t unk_6E[7];
    /* 0x75: control style: 0 = move with A (default), 1 = move with X. u8.
     * Evidence: diff (X selected, kept after power-off); toggle f000:40da;
     * read in play f000:1e11. confirmed */
    uint8_t control_style;
    /* 0x76: match length n: best-of-(2n+1), 0-9; default 2 (5 rounds). u8.
     * Evidence: diff (5->7 rounds: 2->3); cycle f000:40e7/4247; match end
     * f000:3929. confirmed */
    uint8_t match_length;
    /* 0x77: unknown, 0 in all saves. Evidence: zeroed by f000:1172. guessed */
    uint8_t unk_77;
    /* 0x78: COM strength 0-4; 0 weakest, 4 strongest (default). u8.
     * Evidence: diff (4->0 alone in new save); cycle f000:40fd/4258;
     * level cap f000:3e83. confirmed */
    uint8_t com_level;
    /* 0x79: sound test tune 0-41; 0 = title (default). u8.
     * Evidence: diff (kept after power-off); cycle f000:4269/42c0;
     * play f000:410d. confirmed */
    uint8_t sound_test;
    /* 0x7A: unknown/unused 4 bytes, 0 in all saves. Evidence: zeroed by
     * f000:1172. guessed */
    uint8_t unk_7A[4];
    /* 0x7E: checksum (u16le): lo = sum of low bytes, hi = XOR of high
     * bytes over words 3-62. Evidence: recomputed OK on all 36 valid
     * saves; writer f000:0aa1-0aa3, loader f000:0af7-0af9. confirmed */
    uint16_t checksum;
} engacho_save_t;
#pragma pack(pop)

#endif /* ENGACHO_SAVE_H */
