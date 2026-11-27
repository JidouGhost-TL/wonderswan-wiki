/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Tetris, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Tetris - cart EEPROM save image.
 *
 * Medium: cartridge EEPROM, 1 Kbit = 64 words = 128 bytes (save type 0x10,
 * selected by routines 4000:005f/4000:0106 with type id 1, words 0x00-0x3f).
 * The console's internal EEPROM (.ieep file) is never written by the game:
 * it is byte-identical from boot through every save made.
 *
 * Layout: one slot, no magic. Bytes 0x00-0x71 are data (57 words), mirrored
 * in RAM at 054e-05bf. Word 0x39 (bytes 0x72-0x73) is skipped: writer
 * 4000:7a8d and reader 4000:7a41 both place the check word at index
 * count+1 = 0x3a (bytes 0x74-0x75). Bytes 0x76-0x7f are never written.
 *
 * Checksum (bytes 0x74-0x75, u16le): XOR of the 57 data words XOR the 8
 * u16 words of ROM text "Vanguard" (UTF-16LE) at 5000:0d62 (net 0x003c).
 * Computed by 4000:7b0c, verified by 4000:7ad7 (returns 0 when valid).
 * A bad checksum makes the loader 4000:72cb silently install defaults.
 *
 * Saved on two events only (both call 4000:77b6): leaving the OPTION screen
 * via EXIT (4000:6151) and confirming the 3rd ranking initial (4000:3bb7).
 * Loaded once at boot by 4000:72cb (called from 4000:0cfe).
 *
 * Confidence tags: confirmed = code + save diff or recomputation;
 * likely = code only or single-source.
 */
#ifndef TETRIS_JAPAN_SAVE_H
#define TETRIS_JAPAN_SAVE_H

#include <stdint.h>

#define TJSAVE_SIZE        128u
#define TJSAVE_DATA_WORDS   57u   /* words 0x00-0x38 */
#define TJSAVE_CHECK_WORD   0x3au /* word index of the checksum */
#define TJSAVE_RAM_MIRROR   0x054eu

/* Letter codes for ranking initials. confirmed (name_entry 4000:3bb7):
 * selectable codes are 0-25 and 30-44 (26-29 are skipped by the picker);
 * ranking screen glyph tile = code*2+1 (4000:6870), name-entry sprite =
 * code*2+200. The code->character alphabet was not recovered. likely. */
typedef uint8_t tj_letter_t;

/* ---- options (bytes 0x00-0x05) ---- */
typedef struct {
    uint8_t ghost;  /* 0x00: GHOST PIECE, 0 = ON, 1 = OFF. confirmed:
                     * diff (GHOST toggled, byte 0->1); writer 4000:77ce
                     * from RAM 0429; menu 4000:6151 item 1 xor 1. */
    uint8_t hold;   /* 0x01: HOLD, 0 = ON, 1 = OFF. confirmed:
                     * diff (HOLD toggled, byte 0->1); writer 4000:77d7
                     * from RAM 042a; menu item 2 xor 1. */
    uint8_t next;   /* 0x02: NEXT PIECE count, 0 = OFF, 1-3 (default 3).
                     * confirmed: diffs (default 3 -> OFF -> 01); writer
                     * 4000:77dd from RAM 0426; menu item 0 cycles 0..3. */
    uint8_t cursor; /* 0x03: OPTION cursor position (0-9, 9 = EXIT) at save
                     * time. Loaded but reset to 0 when the menu opens, so
                     * not a real setting. confirmed: 9 in every EXIT save;
                     * writer 4000:77e3 from RAM 042d. */
    uint8_t bgm;    /* 0x04: music, 0 = ON, 1 = OFF. confirmed:
                     * diff (BGM toggled, byte 0->1); writer 4000:77e9
                     * from RAM 042b; menu item 3 xor 1 (starts/stops music). */
    uint8_t se;     /* 0x05: sound effects, 0 = ON, 1 = OFF. confirmed:
                     * diff (SE toggled, byte 0->1); writer 4000:77ec
                     * from RAM 042c; menu item 4 xor 1; effect calls are
                     * skipped while nonzero. */
} tjsave_options_t;

/* ---- Marathon ranking entry (14 bytes, 3 places at 0x06/0x14/0x22) ----
 * Packed from the 0x22-byte RAM record at 0x288 (only these bytes are
 * saved; the digit bytes used for display are rebuilt at load by 4000:4b07).
 * Ranked by score, ties by lines (4000:4c20). confirmed. */
typedef struct {
    tj_letter_t name[3]; /* record +0x00: initials. likely (letter codes). */
    uint8_t  pad0;       /* always 0 (image cleared before build). confirmed. */
    uint32_t score;      /* record +0x0c, u32le, max 999999999. confirmed. */
    uint8_t  hours;      /* record +0x16. confirmed. */
    uint8_t  minutes;    /* record +0x17. confirmed. */
    uint8_t  seconds;    /* record +0x18. confirmed. */
    uint8_t  pad1;       /* always 0. confirmed. */
    uint16_t lines;      /* record +0x20, u16le. confirmed. */
} tjsave_marathon_t;

/* ---- 40-lines ranking entry (12 bytes, 3 places at 0x30/0x3c/0x48) ----
 * From RAM record at 0x222. Ranked by minutes, then seconds, then score
 * (4000:4c20); only minutes+seconds are stored on a new result (4000:4e6b),
 * so the hours byte keeps the replaced record's value. confirmed. */
typedef struct {
    tj_letter_t name[3]; /* record +0x00. likely. */
    uint8_t  pad0;       /* always 0. confirmed. */
    uint32_t score;      /* record +0x0c, u32le. confirmed. */
    uint8_t  hours;      /* record +0x16 (stale, see above). confirmed. */
    uint8_t  minutes;    /* record +0x17. confirmed. */
    uint8_t  seconds;    /* record +0x18. confirmed. */
    uint8_t  pad1;       /* always 0. confirmed. */
} tjsave_40lines_t;

/* ---- 3-minutes ranking entry (10 bytes, 3 places at 0x54/0x5e/0x68) ----
 * From RAM record at 0x2ee. Ranked by score, ties by lines (4000:4c20). */
typedef struct {
    tj_letter_t name[3]; /* record +0x00. likely. */
    uint8_t  pad0;       /* always 0. confirmed. */
    uint32_t score;      /* record +0x0c, u32le. confirmed. */
    uint16_t lines;      /* record +0x20, u16le. confirmed. */
} tjsave_3min_t;

/* ---- whole image (128 bytes) ---- */
typedef struct {
    tjsave_options_t  options;      /* 0x00-0x05 */
    tjsave_marathon_t marathon[3];  /* 0x06-0x2f */
    tjsave_40lines_t  lines40[3];   /* 0x30-0x53 */
    tjsave_3min_t     min3[3];       /* 0x54-0x71 */
    uint16_t unused_word;           /* 0x72-0x73: skipped word 0x39, always 0.
                                     * confirmed (code writes check at 0x3a). */
    uint16_t checksum;              /* 0x74-0x75: XOR of words 0x00-0x38 and
                                     * ROM key "Vanguard" @5000:0d62. confirmed
                                     * (recomputed on 6 natural saves). */
    uint8_t  unused[10];            /* 0x76-0x7f: never written. confirmed. */
} tjsave_image_t;

#endif /* TETRIS_JAPAN_SAVE_H */
