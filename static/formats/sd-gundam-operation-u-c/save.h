/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of SD Gundam - Operation U.C., from the JidouGhost-TL ghidra-wonderswan research wiki. */
/* SD Gundam - Operation U.C. save image layout.
 *
 * Medium: cartridge SRAM, 32 KiB (256 Kbit), SRAM bank 0. The console's
 * internal EEPROM (2 KiB) is never touched by the game.
 *
 * Two records, each stored 3 times back to back (2-of-3 vote on load):
 *   record 0 "SD_GUNDAM_UC G0 "  resume save   0x21 bytes/slot at 0x1010/0x1031/0x1052
 *   record 2 "SD_GUNDAM_UC SYS"  system record 0x36 bytes/slot at 0x1400/0x1436/0x146c
 * (record 1 "G1" exists only as a descriptor-table entry at ROM 2000:1a09; the
 * game never saves or loads it, and SRAM 0x1200-0x1262 stays zero.)
 *
 * Record layout: u16le checksum, 16-byte ASCII signature, payload.
 * Checksum = sum mod 0x10000 of the little-endian u16 words covering signature
 * + payload, i.e. record bytes [0x02, len) (2000:1cb6; resume: 15 words over
 * 0x02-0x1F, system: 26 words over 0x02-0x35).
 *
 * The writer (2000:1a21) copies len/2 words per slot, so the last byte of each
 * 0x21-byte resume slot (+0x20) is never written and never read.
 *
 * Confidence tags: confirmed = code + diffs agree; likely = strong code
 * evidence, thin diff evidence; unknown = no evidence of meaning.
 */
#ifndef SD_GUNDAM_UC_SAVE_H
#define SD_GUNDAM_UC_SAVE_H

#include <stdint.h>

/* All structs are byte-packed: on-disk layout, no padding. */
#if defined(__GNUC__) || defined(__clang__)
#define SD_PACKED __attribute__((packed))
#else
#define SD_PACKED
#endif

/* --- Resume record payload (record byte +0x12, SRAM copy1 0x1022) --- */
typedef struct SD_PACKED {
    /* Story id in progress. Menu writes 0x00-0x13 (3000:126e-19ea);
     * 0 = first story with suit 0 (Gundam), 1 = second story with suit 9
     * (Zeta Gundam); diff: 0 in one save vs 1 in another. [confirmed] */
    uint8_t scenario;
    /* Chapter reached within the story, counts up from 0 (2000:136f reset,
     * 0xFE stage-list entry increments at 2000:4f49; diff 0/1/2). [confirmed] */
    uint8_t chapter;
    /* Index into the chapter's stage list where play resumes; the 0xF8
     * save-point entry saves with step advanced past the marker(s)
     * (2000:4fe7-500a; diff 1/4/5/6). [confirmed] */
    uint8_t step;
    /* Lives left including the current suit: 3 at story start (2000:097d,
     * 2000:1389, 2000:0aba), -1 per lost suit (2000:8fba), game over when a
     * suit is lost at 1 (2000:8f9e-8fb9; diff 3/2/1). [confirmed] */
    uint8_t lives;
    /* Never packed by 2000:18c7 (it stores only +0x12-0x15 and +0x19-0x1A);
     * zero in all 205 images observed. [confirmed] */
    uint8_t unused1[3];
    /* Mobile suit id, u16le, from RAM 0c00:006e (2000:18fb). Menu pairs it
     * with the scenario (0,1..6,9,0xb,0xd..0x13,0x56 seen in code);
     * stage script 0xF9 can change it mid-story (2000:4f9d); the loader
     * rebuilds the player unit from it (2000:606f via 2000:1942).
     * Diff: 0 everywhere except one save (9, Zeta). [confirmed] */
    uint16_t suit;
    /* Never packed; zero in all 205 images observed (record +0x1B..+0x20). [confirmed] */
    uint8_t unused2[6];
} sd_resume_payload_t; /* 15 bytes: record +0x12..+0x20 (last byte +0x20 unwritten) */

/* --- One resume slot (0x21 bytes) --- */
typedef struct SD_PACKED {
    uint16_t checksum;      /* sum16 of words at +0x02..+0x1F [confirmed] */
    char     magic[16];     /* "SD_GUNDAM_UC G0 " [confirmed] */
    sd_resume_payload_t payload;
} sd_resume_slot_t;

/* --- System record payload (record byte +0x12, SRAM copy1 0x1412) --- */
typedef struct SD_PACKED {
    /* 128 completion flags (8 u16le words, bit i = flag i), from RAM
     * 0c00:046b (2000:197b/19cf). Tested by 2000:de5c (via id table
     * 2000:dc18, used by unit-availability logic 2000:dcef) and set by
     * 3000:081b from the stage-clear recorder (3000:07e9, id table
     * 3000:07d7: stage index -> {8,39,107,108,103,92,109,110,50}).
     * The 12-button cheat fills it with 0xFFFF (3000:0e57-0e63). Blank in
     * all 205 images observed, so per-bit meaning is unobserved. [likely] */
    uint16_t completion[8];
    /* Menu unlock bitflags, from RAM 0c00:047b (2000:198e/19e2). Each bit
     * gates extra entries in the mode/story menus, e.g. word [047b] bits
     * 0x0008-0x2000 (3000:0055,0f47,1110-119a,1329-1409), byte [047c] bits
     * 0x40/0x80, byte [047d] bits 0x01/0x02/0x04/0x08 (3000:160c-16cc,
     * 18b1), byte [047e] bit 0x01 (3000:1d77,2028). Written after story
     * end (2000:4fd7) or the menu cheats (3000:0e4b: ffff/f0f; 3000:0e9e:
     * 0007/0000). Blank in all images observed. [likely] */
    uint8_t unlocks[4];
    /* Second 16-byte block, from RAM 0c00:048c (2000:199e/19f2). Zeroed by
     * the 5-button cheat (3000:0ed3-0edf); no other accessor found in the
     * disassembled code; blank in all images observed. [unknown] */
    uint8_t block_b[16];
} sd_system_payload_t; /* 36 bytes: record +0x12..+0x35 */

/* --- One system slot (0x36 bytes) --- */
typedef struct SD_PACKED {
    uint16_t checksum;      /* sum16 of words at +0x02..+0x35 [confirmed*] */
    char     magic[16];     /* "SD_GUNDAM_UC SYS" [confirmed] */
    sd_system_payload_t payload;
} sd_system_slot_t;
/* * same proven routine (2000:1cb6 via 2000:19b1); no non-blank sample exists. */

/* --- Whole 32 KiB SRAM image (compile-time layout check below) --- */
typedef struct SD_PACKED {
    uint8_t unused_pre[0x1010];     /* 0x0000-0x100F, zero [confirmed] */
    sd_resume_slot_t resume[3];     /* 0x1010/0x1031/0x1052 [confirmed] */
    uint8_t unused_mid0[0x1200 - 0x1073]; /* 0x1073-0x11FF, zero [confirmed] */
    /* 0x1200-0x1262: reserved slot for record 1 ("G1"); descriptor entry
     * exists (ROM 2000:1a11) but no caller passes id 1; zero [likely] */
    uint8_t g1_reserved[0x63];
    uint8_t unused_mid1[0x1400 - 0x1263]; /* 0x1263-0x13FF, zero [confirmed] */
    sd_system_slot_t system[3];     /* 0x1400/0x1436/0x146c [confirmed] */
    uint8_t unused_post[0x8000 - 0x14A2]; /* 0x14A2-0x7FFF, zero [confirmed] */
} sd_sram_t;

_Static_assert(sizeof(sd_resume_slot_t) == 0x21, "resume slot");
_Static_assert(sizeof(sd_system_slot_t) == 0x36, "system slot");
_Static_assert(sizeof(sd_sram_t) == 0x8000, "sram image");
_Static_assert(__builtin_offsetof(sd_sram_t, resume) == 0x1010, "resume at");
_Static_assert(__builtin_offsetof(sd_sram_t, system) == 0x1400, "system at");

#endif /* SD_GUNDAM_UC_SAVE_H */
