/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kidou Senshi Gundam SEED, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Kidou Senshi Gundam SEED - cartridge SRAM layout.
 *
 * 32 KiB SRAM, bytes 0x0000-0x48b5 used. Two saves share one image:
 *  - a small story record (mission reached, settings, milestones, score),
 *  - a one-shot suspend snapshot of RAM/VRAM/palettes written from the pause menu.
 * There is no checksum; validity = signature "SEED" + u16 0x0870 (5000:eace).
 * SRAM window: segment 0x1000 with port 0xc1 = 0xff. RAM vars live at DS=0x0c00
 * (linear 0xc000+offset) unless noted. All multi-byte integers little-endian.
 */
#ifndef GUNDAM_SEED_SAVE_H
#define GUNDAM_SEED_SAVE_H

#include <stdint.h>

/* Packed: every struct maps 1:1 onto SRAM bytes. */
#if defined(_MSC_VER)
#define SEED_PACKED
#pragma pack(push, 1)
#else
#define SEED_PACKED __attribute__((packed))
#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif

/* Offsets into the 32 KiB SRAM image. */
#define SEED_SRAM_SIZE      0x8000
#define SEED_SAVE_USED_END  0x48b6
#define SEED_SIGNATURE      "SEED"
#define SEED_FORMAT_VERSION 0x0870

/* 0000-000a: header. Written by 5000:eb41; checked at power-on by 5000:eace
 * (called once from 4000:0036). Any mismatch clears all five RAM flags. */
typedef struct {
    char    signature[4];   /* 0000: "SEED". confirmed */
    uint16_t version;       /* 0004: 0x0870. confirmed */
    uint8_t story_present;  /* 0006: 1 = story record at 000b present (RAM c5cc).
                             * Set by 5000:ea35 before writing the record;
                             * cleared by 4000:e593 (menu) and 4000:fbe2 (erase). confirmed */
    uint8_t suspend_present;/* 0007: 1 = snapshot at 0019 present (RAM c5cd).
                             * Set by 5000:eba4 on suspend, cleared by 5000:ed19
                             * right after the snapshot is loaded: one-shot resume.
                             * Proven: resume changed exactly this byte 1->0. confirmed */
    uint8_t game_cleared;   /* 0008: 1 once the ending played (RAM c5ce); gates the
                             * bonus counter (4000:fa5b). Set by 4000:fb01/fb5e in
                             * the ending scene (code flow only). likely */
    uint8_t bonus_rank;     /* 0009: 0-5 from bonus_counter (3/6/9/12/15 thresholds,
                             * 4000:fa72-fa97, never decreases); what it unlocks is
                             * untraced. likely */
    uint8_t bonus_counter;  /* 000a: 20,000-pt milestones earned after clearing, cap 100
                             * (RAM c5d0; 4000:fa62-fa6f). likely */
} SEED_PACKED seed_header_t; /* sizeof = 11 */

/* 000b-0014: story record. Written by 5000:ea20 (after missions via scene 0x16
 * when eff2==2, and at the ending); read by 5000:ea7c (title LOAD).
 * Never yet observed nonzero in a natural save: layout is code-only. */
typedef struct {
    uint8_t mission;        /* 000b: mission to resume at, 0 = first (RAM c652).
                             * LOAD starts a new game when 0 (4000:c49d); special
                             * start modes use 8-12 (4000:c4ba-c517, no score). likely */
    uint8_t settings[4];    /* 000c-000f: four gauges 1-6 in two tradeoff pairs
                             * (each pair sums to 6; start 3,3,3,3; RAM efe4-efe7).
                             * Adjusted at 4000:ca8a-cc35, drawn as four 6-segment
                             * bars at 4000:c8ad-c928; what they control is untraced.
                             * Range/pairing confirmed, purpose guessed. guessed */
    uint8_t milestones;     /* 0010: campaign 20,000-pt milestones, cap 6 (RAM efe8;
                             * 4000:f998-f9a3). likely */
    uint32_t total_score;   /* 0011-0014: campaign score, cap 9,999,999 (RAM f008;
                             * 4000:f949-f976 adds mission points from f004).
                             * Stored as two u16 (low word first). confirmed */
} SEED_PACKED seed_story_t; /* sizeof = 10 */

/* 0015-0018: unused, never read or written (zero in all saves). confirmed */

/* 0019-48b5: suspend snapshot. Written by 5000:eb8c (called from 5000:c000 when
 * c5cb==1, then the game powers off via port 0x62); read back by 5000:ec5d
 * (title CONTINUE, scene 0x1a via 4000:a7b0). Raw RAM/VRAM images. */
typedef struct {
    uint16_t scene;         /* 0019: scene id at suspend, 7 = mission in progress
                             * (RAM c5d1; dispatcher 4000:062c). confirmed */
    uint8_t work1[1059];    /* 001b-043d: mission work RAM c5d3-c9f5; fields unmapped.
                             * 86 bytes differed between two suspends. confirmed */
    uint8_t work2[181];     /* 043e-04f2: work RAM daf0-dba4; unmapped. confirmed */
    uint8_t palettes[512];  /* 04f3-06f2: colour palettes (RAM fe00-ffff, DS=0).
                             * Identical across two suspends. confirmed */
    uint8_t tiles[12288];   /* 06f3-36f2: tile graphics (RAM 4000-6fff, DS=0).
                             * 557 bytes differed after scrolling to a new area. confirmed */
    uint8_t maps[4096];     /* 36f3-46f2: screen maps / sprite area (RAM 0800-17ff).
                             * Role from hardware layout; unchanged across two
                             * suspends at different scroll positions. likely */
    uint8_t objects[440];   /* 46f3-48aa: object list, 40 entries x 11 bytes
                             * (RAM c412-c5c9; walked as 40x11 at 4000:044c).
                             * 28 bytes differed between two suspends. confirmed */
    uint8_t settings[4];    /* 48ab-48ae: copy of story settings (RAM efe4-efe7). confirmed */
    uint8_t milestones;     /* 48af: copy of milestone count (RAM efe8). confirmed */
    uint8_t flag_a;         /* 48b0: mission flag (RAM da93), 0/1; writers in battle
                             * code 4000:70c6/75b9/75c9; meaning untraced. guessed */
    uint8_t flag_b;         /* 48b1: mission flag (RAM daa1), 0-2; writers
                             * 4000:7dda/7ea1/7eb1; meaning untraced. guessed */
    uint32_t total_score;   /* 48b2-48b5: copy of campaign score (RAM f008). confirmed */
} SEED_PACKED seed_suspend_t; /* sizeof = 18589 */

/* 48b6-7fff: unused, never read or written (zero in all saves). confirmed */

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif
