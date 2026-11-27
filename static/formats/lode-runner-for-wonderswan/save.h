/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Lode Runner for WonderSwan, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Lode Runner for WonderSwan - cartridge EEPROM save layout.
 * Medium: 16 Kbit serial EEPROM = 1024 x 16-bit words = 2048 bytes,
 * little-endian word order in the raw image. All multi-byte integers u16le.
 * The console internal EEPROM is never written by this game.
 */
#ifndef LODE_RUNNER_WS_SAVE_H
#define LODE_RUNNER_WS_SAVE_H

#include <stdint.h>

#define LRWS_EEPROM_SIZE   0x800   /* 2048 bytes */
#define LRWS_MAP_W         28      /* editor map width in cells (code 8000:624e) */
#define LRWS_MAP_H         18      /* editor map height in cells (code 8000:6253) */
#define LRWS_MAP_CELLS     (28*18) /* 0x1F8 = 504 */
#define LRWS_MARKER_VALID  0x974C  /* block holds data (bytes 4C 97) */
#define LRWS_MARKER_WRITING 0x96B3 /* written first while saving; reads as empty */

/* One edited-map slot. Slot n lives at byte (n+1)*0x200; the editor offers
 * n=0 (MAP 1, 0x200) and n=1 (MAP 2, 0x400). */
typedef struct {
    /* meaning: 28x18 stage cells, row-major from top-left. 0x00=empty,
     * 0x05=frame/solid block (blank-map border), 0x04=brick block;
     * other codes are further tile types (editor offers 23: palette 0 =
     * 04 00 07 05 08 0A 0C 02 06 0E 19 16 10, palette 1 =
     * 09 0B 0D 03 0F 01 1A 17 18 11; ROM 8000:67C9/67D7; valid range
     * 0x00-0x1E per tile-draw clamp at 8000:65A6).
     * encoding: u8 tile code per cell.
     * evidence: diff against blank saves; a block pattern load was
     * confirmed on screen; code 8000:61DA (writer), 8000:6229
     * (loader sets 28x18), 8000:6820 (ROM blank map), 8000:6500 (palette).
     * confidence: confirmed (layout, codes 0/4/5); likely (palette tables);
     * guessed (meanings of other codes). */
    uint8_t tiles[LRWS_MAP_CELLS]; /* +0x000 */
    /* meaning: background music choice for this map, 0-3. Preview tunes
     * 09/1D/1C/1E (ROM table 8000:61B6). Always 0 in recorded saves.
     * encoding: u16le, high byte 0.
     * evidence: code 8000:61EE (store from RAM 0x58D), 8000:627D (restore),
     * menu 8000:60ED..6182. confidence: likely. */
    uint16_t music;                /* +0x1F8 */
    /* meaning: CRC-32 of record bytes +0x000..+0x1F9 (tiles + music word).
     * encoding: u32 stored low word first (u16le pair).
     * evidence: recomputed over every valid map block across the recorded
     * saves (8 MAP1 block images; 138 block instances incl. repeats);
     * code 8000:7AB4. confidence: confirmed. */
    uint16_t crc_lo;               /* +0x1FA */
    uint16_t crc_hi;               /* +0x1FC */
    /* meaning: 0x974C when the slot holds a map; 0x96B3 while a save is in
     * progress (interrupted save reads as empty).
     * encoding: u16le magic.
     * evidence: diff; code 8000:61E2/620B/61D5/6271. confidence: confirmed. */
    uint16_t marker;               /* +0x1FE */
} lrws_map_slot; /* 0x200 bytes */

/* Game settings block, EEPROM words 0-6 (bytes 0x000-0x00D). Never written
 * in any recorded play; layout from code only (writer 8000:6A1A, reader
 * 8000:6A69). */
typedef struct {
    /* meaning: 0x974C when the block holds settings. evidence: code
     * 8000:6A61/6A73. confidence: likely. */
    uint16_t marker;      /* word 0 */
    /* meaning: low byte = RAM 0x335 (stage/score-related: bit set into stage
     * flags by 8000:6C5B on record), high byte = RAM 0x307.
     * evidence: code 8000:6A29/6A7C. confidence: likely (copied bytes);
     * guessed (meanings). */
    uint8_t unk_335;      /* word 1 lo */
    uint8_t unk_307;      /* word 1 hi */
    /* meaning: RAM 0x308/0x309. evidence: code 8000:6A35/6A88.
     * confidence: likely (copied bytes); guessed (meanings). */
    uint8_t unk_308;      /* word 2 lo */
    uint8_t unk_309;      /* word 2 hi */
    /* meaning: RAM 0x315/0x317/0x322/0x324 words. 0x322+0x324 form a 32-bit
     * value compared against the best-record block (8000:6C6F: current must
     * beat stored to update), i.e. a score-like total.
     * evidence: code 8000:6A41..6A5D/6A94..6AAC, 8000:6C53.
     * confidence: likely. */
    uint16_t unk_315;     /* word 3 */
    uint16_t unk_317;     /* word 4 */
    uint16_t score_lo;    /* word 5 = RAM 0x322 */
    uint16_t score_hi;    /* word 6 = RAM 0x324 */
} lrws_options; /* 7 words */

/* Stage-clear flags, EEPROM words 0x20-0x29 (bytes 0x040-0x053). */
typedef struct {
    /* meaning: 0x974C when valid. evidence: code 8000:6B49/6ADD.
     * confidence: likely. */
    uint16_t marker;      /* word 0x20 */
    /* meaning: 144 flag bits (bit n of byte n/8 at 0x591+n/8), one per stage;
     * set/cleared/tested by 8000:6B51/6B70/6B91 with bit index in AL.
     * Default when absent: bit 0 set, rest clear (8000:6AF3).
     * evidence: code 8000:6B2A/6AD3/6B51/6B70/6B91, 8000:71E9 (counts set
     * bits among first 125). confidence: likely. */
    uint16_t bits[9];     /* words 0x21-0x29 */
} lrws_stage_flags; /* 10 words */

/* Best-record block, EEPROM words 0x30-0x32 (bytes 0x060-0x065). */
typedef struct {
    /* meaning: 0x974C when valid. evidence: code 8000:6BF5/6BB4.
     * confidence: likely. */
    uint16_t marker;      /* word 0x30 */
    /* meaning: 32-bit best record (score-like); RAM 0x591/0x593 are reused as
     * the staging area. Updated only when the current 32-bit value at RAM
     * 0x322 beats it (8000:6C53 wrapper: set stage bit, load, compare,
     * conditional save).
     * evidence: code 8000:6BD7/6BAA/6C53. confidence: likely. */
    uint16_t record_lo;   /* word 0x31 */
    uint16_t record_hi;   /* word 0x32 */
} lrws_best_record; /* 3 words */

/* Name/record block, EEPROM words 0x50-0x5A (bytes 0x0A0-0x0B5). */
typedef struct {
    /* meaning: 0x974C when valid. evidence: code 8000:6C4A/6C07.
     * confidence: likely. */
    uint16_t marker;      /* word 0x50 */
    /* meaning: 20-byte name/record text (RAM 0x68C); default when absent is
     * "##" + NUL (8000:6C1D). Copied to 0x6A0 for display after load
     * (8000:73F9). Written by 8000:6C2D (caller 8000:778D).
     * encoding: game text bytes (ASCII subset observed for default).
     * evidence: code 8000:6C2D/6BFD/73F6/778D. confidence: likely. */
    uint8_t text[20];     /* words 0x51-0x5A */
} lrws_name_block; /* 11 words */

typedef struct {
    lrws_options     options;     /* 0x000: settings (words 0-6) */
    uint8_t          unused_00e[0x32]; /* 0x00E-0x03F: never touched, zero */
    lrws_stage_flags stage_flags; /* 0x040: words 0x20-0x29 */
    uint8_t          unused_054[0x0C]; /* 0x054-0x05F: never touched, zero */
    lrws_best_record best;        /* 0x060: words 0x30-0x32 */
    uint8_t          unused_066[0x3A]; /* 0x066-0x09F: never touched, zero */
    lrws_name_block  name;        /* 0x0A0: words 0x50-0x5A */
    uint8_t          unused_0b6[0x14A]; /* 0x0B6-0x1FF: never touched, zero */
    lrws_map_slot    map1;        /* 0x200: MAP 1 */
    lrws_map_slot    map2;        /* 0x400: MAP 2 */
    uint8_t          unused_600[0x200]; /* 0x600-0x7FF: never touched, zero;
                                      * slot formula (n+1)*0x200 admits it but
                                      * the editor only offers MAP 1/2
                                      * (slot cursor toggles 0/1, 8000:5F5B) */
} lrws_eeprom; /* 0x800 bytes */

#endif
