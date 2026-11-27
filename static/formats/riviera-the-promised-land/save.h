/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Riviera - Yakusoku no Chi Riviera, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Riviera (WSC, Japan Rev 1) cartridge-SRAM save format.
 * SRAM image: 32768 bytes, CPU 0x10000-0x17FFF (file offset + 0x10000).
 * Internal EEPROM (2048 bytes) is unused by this title (22 constant factory
 * bytes, identical in all 269 captures including the power-on baseline).
 *
 * Evidence key: code addresses are linear (ram:SEG:OFF); diffs are between
 * natural saves (DATA 1 written in one; DATA 2 written in a later one, same
 * progress).
 */
#ifndef RIVIERA_SAVE_H
#define RIVIERA_SAVE_H

#include <stdint.h>

#define RIVIERA_SRAM_SIZE   32768u
#define RIVIERA_MAGIC_OFF   0x20D0u   /* 16 bytes */
#define RIVIERA_FLAGS_OFF   0x20E0u   /* 1 byte  */
#define RIVIERA_SLOT_LEN    0x0C24u   /* 3108 data bytes per slot */
#define RIVIERA_SLOT_STRIDE 0x0C28u   /* data + u32 checksum */
#define RIVIERA_NSLOTS      3u
/* Slot bases (fixed ROM table 4000:0356): 0x20E2, 0x2D0A, 0x3932. */
#define RIVIERA_SLOT0_OFF   0x20E2u
#define RIVIERA_REGION3_OFF 0x455Au   /* 4th region base (table[3]) */
#define RIVIERA_REGION3_LEN 0x1220u   /* 4640 data bytes */
#define RIVIERA_WORK_OFF    0x577Eu   /* mirror of last-saved slot (data+cksum) */
#define RIVIERA_WORK3_OFF   0x63A6u   /* mirror of region 3 (data+cksum) */
#define RIVIERA_SYS_OFF     0x75CAu   /* system block (options/UI state) */
#define RIVIERA_SYS_LEN     0x018Cu   /* 396 bytes; checksum never maintained */
#define RIVIERA_STAMP_OFF   0x7FF0u   /* 16 bytes */

/* Header at 0x20D0. */
typedef struct {
    /* "WANDER SWAN RIVI" ASCII. Written by save_init (ROM_72:43C2) on first
     * boot when missing; checked by boot_check (2000:4381). [confirmed] */
    char     magic[16];
    /* Slot flags. Low nibble: bit i = DATA i+1 holds a valid save.
     * High nibble: last-saved slot + 1 (0 = none). E.g. 0x11 = only DATA 1,
     * 0x23 = DATA 1+2, last DATA 2. Set by save_slot (4000:0387), rebuilt at
     * boot by slotflag_rebuild (4000:0D3B). Bits 3,7 always 0 (cleared on
     * save and load). [confirmed: code + a later-save diff 0x11->0x23] */
    uint8_t  slot_flags;
    /* Always 0x00 in all captures; 1-byte gap before slot 0. [unknown] */
    uint8_t  _pad_E1;
} riviera_header_t; /* 18 bytes at 0x20D0; slot 0 starts at 0x20E2 */

/* One save slot: 3108 data bytes + u32 checksum, contiguous. */
typedef struct {
    /* +0x00 hours (binary, 0-255). With MM/SS matches Continue clock. [confirmed] */
    uint8_t  time_hh;
    /* +0x01 minutes (binary; 0x0E = 14 matches Continue 00:14:33). [confirmed] */
    uint8_t  time_mm;
    /* +0x02 seconds (binary; advanced 0x1E->0x21->0x25 across saves). [confirmed] */
    uint8_t  time_ss;
    /* +0x03 sub-second tick (values 0x2A/0x1B/0x25 seen; <60: likely 1/60 s
     * frames; unit not proven). [confirmed present/likely frames] */
    uint8_t  time_ff;
    /* +0x04 area/location id (0x03 at "road to the grotto", AREA 1-2).
     * Drives AREA label + location text via a ROM table (table not traced).
     * [guessed] */
    uint8_t  location_id;
    /* +0x05 0x10. [unknown] */
    uint8_t  unk_05;
    /* +0x06 0x03 (same value as location_id here). [unknown] */
    uint8_t  unk_06;
    /* +0x07 0x00. [unknown] */
    uint8_t  unk_07;
    /* +0x08 0x24 (36). Possibly score/100 (36*100 = 3600 SCORE on Continue).
     * No code link; unproven. [guessed] */
    uint8_t  score_hi_guess;
    /* +0x09..0x0B zero. [unknown] */
    uint8_t  _pad_09[3];
    /* +0x0C.. rest: party/progress/flags/records, mostly sparse.
     * Notable clusters (offsets relative to slot base, from a DATA 1 save):
     *  +0x116..: 02 10 0A 10 08 10 (three X/0x10 pairs) [unknown]
     *  +0x226..: 17/25/05, +0x23E: 3E, +0x257: 7D [unknown]
     *  +0x2A2..: FF x8 then 01 01 (8 empty + 2 filled record flags?) [guessed]
     *  +0x30E..0x369: dense stats block incl. 0x64 (100) values [unknown]
     *  +0x369: 06 (TURN=6? one of two 0x06 bytes in slot; other at +0x8DB)
     *    [guessed]
     *  +0x465..0x488: party/status flags w/ FF holes [unknown]
     *  +0x475: volatile byte (00->05->00 across the three saves; same
     *    progress: menu cursor/tick/RNG, not progress) [unknown]
     *  +0x510..0x530: FF x33 (33 empty slots?) [guessed]
     *  5 records, stride 0x9C, first bytes 07 0B 0F 13 17
     *    (per-character records? party of 5) [guessed]
     *  +0x8D8..: 01 01 01 06 ... (6th record? turn?) [unknown]
     *  +0x8DE..: bitmask-ish groups (A8/86/8D-prefixed triplets + FF) [unknown]
     *  tail +0xB38..: AF/32, 09 57 55 5F 6F, C6 FF, FF 01 (battle log?) [unknown]
     */
    uint8_t  body[RIVIERA_SLOT_LEN - 12];
} riviera_slot_data_t; /* 3108 bytes */

/* Whole SRAM image (save-relevant parts; scratch areas summarized, not structed). */
typedef struct {
    uint8_t  scratch0[0x20D0];      /* 0x0000: graphics-ish/work (not a save) */
    riviera_header_t header;        /* 0x20D0 */
    struct {                        /* 3 slots back to back */
        riviera_slot_data_t data;   /* 3108 bytes */
        /* 32-bit sum of data bytes, u32 LE. Computed by checksum32
         * (4000:0CE1), stored by checksum_store (4000:0D14: MOV ES:[DI],AX /
         * MOV ES:[DI+2],BX). Verified at boot/Continue; mismatch erases the
         * slot. [confirmed: recomputed on all valid slots] */
        uint32_t checksum;
    } slots[RIVIERA_NSLOTS];        /* 0x20E2, 0x2D0A, 0x3932 */
    /* 0x455A: 4th region, 4640 bytes + u32 sum at 0x577A. All zeros in every
     * capture (game never saved it here); save_slot BL=3 path exists.
     * Slot saves zero its first 4 bytes. Purpose unknown. [layout confirmed] */
    uint8_t  region3[RIVIERA_REGION3_LEN];
    uint32_t region3_checksum;
    /* 0x577E: mirror of last-saved slot (3108+4), 0x63A6: mirror of region3
     * (4640+4). Written by save_slot (4000:040D, slot->work copy). Not read
     * at boot/Continue; staging area, not authoritative. [confirmed] */
    uint8_t  work_mirror[3112];
    uint8_t  work3_mirror[4644];
    /* 0x75CA: system block (options + UI/menu state), 396 bytes. Checksum
     * routines exist (4000:0D9D/0DC0/0DCD) but store/verify have NO callers
     * in ROM (dead code); stored u32 at 0x7756 is 0/stale. Unprotected.
     * [confirmed unprotected; per-byte meanings mostly unknown] */
    uint8_t  sysblock[RIVIERA_SYS_LEN];
    uint32_t sysblock_checksum_stale;
    uint8_t  sysgap[0x7FF0 - 0x775A]; /* 0x775A: misc state bytes [unknown] */
    /* "2002BANDAI/STING" ASCII. Written with magic on first boot; checked at
     * 2000:4394. [confirmed] */
    char     stamp[16];
} riviera_sram_t;

#endif
