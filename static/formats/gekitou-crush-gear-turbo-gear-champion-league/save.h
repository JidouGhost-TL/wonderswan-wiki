/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Gekitou! Crush Gear Turbo: Gear Champion League, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Gekitou Crash Gear Turbo - Gear Champion League: cart SRAM layout.
 * 32 KiB SRAM. One game record stored twice (main at 0x20, backup at 0xABC,
 * each 0x8EA data bytes copied verbatim from RAM 0000:CE02-D6EB plus a
 * 16-bit negated byte-sum at +0xA9A). Signature at 0x10. Internal EEPROM unused.
 * Writer a000:0C00, loader a000:0C34, checksum a000:0B6A, boot validate a000:09D0.
 */
#ifndef GEKITOU_CRASH_GEAR_TURBO_SAVE_H
#define GEKITOU_CRASH_GEAR_TURBO_SAVE_H

#include <stdint.h>

/* All structs below are packed: the save image has no alignment padding. */
#if defined(__GNUC__) || defined(__clang__)
#define CRASH_PACKED __attribute__((packed))
#else
#define CRASH_PACKED
#pragma pack(push, 1)
#endif

/* Part entry: one slot in an owned-parts list. */
typedef struct CRASH_PACKED {
    uint8_t gear;   /* which of the 5 gears the part is fitted to (1-5); 0 = spare in stock.
                     * confirmed: search at 9000:3798 compares byte 0 with gear number;
                     * shop buy adds entry with 0 (seen as list1 entry1 = 00 12 in a real save). */
    uint8_t part;   /* part number. List ranges: list0 0x01-0x0F, list1 0x10-0x1F,
                     * list2 0x40-0x4F, list3 0x20-0x3F, list4 0x50-0x8F, list5 0x90-0xCF
                     * (9000:37B4). Starting parts 01/10/40/20/51/91; bought 0x12 =
                     * High Custom Chassis. confirmed. */
    uint8_t unk2;   /* unknown, always 0 in the real saves examined. */
    uint8_t unk3;   /* unknown, always 0 in saves seen. */
} crash_part_entry; /* 4 bytes; 50 per list; 6 lists. */

/* Gear build record: one of the player's 5 gears. */
typedef struct CRASH_PACKED {
    uint16_t name[7];   /* 7 words, likely the gear name in game font codes (guessed).
                         * gear1 in a real save: 00ea 00e4 00f4 00bd 010e 00ec 00e4; gears 2-5 zero.
                         * No font table decoded; left as raw words. */
    uint8_t pad_0e[18]; /* +0x0E..+0x1F: zero in saves seen. */
    uint8_t in_use;     /* +0x20: non-zero = gear exists (a real save's gear1 = 1, rest 0).
                         * confirmed: 9000:372E skips gears with +0x20 == 0; 9000:3828 sets it. */
    uint8_t link[6];    /* +0x21..+0x26: 1-based position of the fitted part in each parts
                         * list (order: list2,list1,list3,list4,list5,list0? see note).
                         * a real save's gear1 = all 1. Written by 9000:372E from list search.
                         * confirmed shape; per-index list order likely, index order in
                         * 372E is d00c->+0x22, d19c->+0x21, d0d4->+0x23, d264->+0x24,
                         * d32c->+0x25, cf44->+0x26. */
} crash_gear_build; /* 0x27 bytes; 5 gears. */

/* Game record: 0x8EA bytes, verbatim RAM CE02-D6EB. Offsets below are absolute
 * SRAM offsets within the main copy (0x20 base); backup copy adds 0xA9C. */
typedef struct CRASH_PACKED {
    uint8_t event_flags[0xFE];  /* 0x0020: story/event flag bits, flag n = bit (0x80>>(n&7))
                                 * of byte n>>3. Flag 1 (0x40 at 0x20) = game started;
                                 * Load offered only if set and main check OK (a000:0BDC).
                                 * Monthly flags 0x313/0x314/0x315 accumulate Jan/Feb/Mar
                                 * (confirmed across successive real saves: 0x82 = 10->18->1C); year wrap clears
                                 * 0x313-0x31E (9000:6BE0). Feb story flag 0x11B at 0x43;
                                 * shop flag 0x303 at 0x80 (seen in a real save). confirmed (per-flag
                                 * meanings beyond these likely/guessed; extent past 0x90
                                 * sparsely observed). */
    uint8_t unk_011e[2];        /* 0x011E: unknown, zero in all saves. */
    uint8_t save_kind;          /* 0x0120: kind of save: 0 = club menu save, 1 = alternate
                                 * save point. Writer sets RAM cf02 before save (0 at
                                 * 9000:6BE0/a000:6701, 1 at 9000:7140 case 5); loader
                                 * a000:0C34 returns carry if == 1. All saves seen = 0.
                                 * likely (alternate path not reached in play). */
    uint16_t title_mode;        /* 0x0121: title menu state when saved (a real save = 1).
                                 * Rewritten every boot (9000:292C), so saved value has
                                 * no effect. likely. */
    uint8_t unk_0123[7];        /* 0x0123-0x0129: small counters, zero in saves.
                                 * 0x127/0x129 (RAM cf09/cf0b) reset with monthly counters
                                 * at 9000:0D2C/135E/10BC. guessed. */
    uint8_t part_display[0x24]; /* 0x012A: six 6-byte entries (00 6e 00 01 44 14, ...),
                                 * set at game start. Readers at 9000:4178/4298 use
                                 * cf0d/cf1f as part-sprite buffers, testing part-number
                                 * ranges 0x50-0x8F/0x90-0xCF/0x20-0x3F. Likely part
                                 * display/selection working data, not progress. likely. */
    uint8_t battle_vars[0x14];  /* 0x014E-0x0161: battle working values inside the saved
                                 * block (RAM cf30-cf43): side flag at +0x02 (cf32, used
                                 * by a000:0CFD to pick player/opponent record), arena
                                 * limits as 8.8 fixed 4/10/3/6 at +0x06..+0x0C
                                 * (a000:0CFA-0FB3). Not progress. likely. */
    crash_part_entry parts[6][50]; /* 0x0162: owned parts, six lists of 50x4 bytes at
                                 * 0x162/0x22A/0x2F2/0x3BA/0x482/0x54A (RAM cf44/d00c/
                                 * d0d4/d19c/d264/d32c; bounds 9000:36BA). See
                                 * crash_part_entry. likely (byte0/byte1 confirmed by
                                 * a shop purchase diff; bytes 2-3 unknown). */
    crash_gear_build gears[5];  /* 0x0612: five gear records (RAM d3f4; imul 0x27 at
                                 * 9000:367E). likely (name guessed). */
    uint8_t gear_status[3][0x8B]; /* 0x06D5/0x0760/0x07EB: three 0x8B working records
                                 * (RAM d4b7/d542/d5cd): player gear, opponent gear
                                 * (selected by side flag cf32), plus third (b000:0870).
                                 * Battle working data. likely. */
    uint8_t tournament[0x54];   /* 0x0876-0x08C9: tournament/rival setup buffer (RAM
                                 * d658-...): +0 count/flags (9000:8184 writes d658 from
                                 * 7E44), +2 mode 0-3 (from d658 value 2/4/8), +4 fixed 5,
                                 * then 15 generated part numbers (0x30+/0x40+/0x50+/
                                 * 0x60+ via RNG 9000:191C) with shuffle, 8 cleared words
                                 * at +0x24 (d67c). Zero in saves (no tournament played).
                                 * Clears flag 0x302. likely. */
    uint16_t tourn_mask_a;      /* 0x08CA (RAM d6ac): per-entry bitmask over tournament
                                 * table (set/clear/test 9000:D9FA/D9EB/D927 indexed by
                                 * entry-d658). Zero in saves. likely. */
    uint16_t tourn_mask_b;      /* 0x08CC (RAM d6ae): second per-entry bitmask (set/clear/
                                 * test 9000:DA2E/DA42/DA1A). Zero in saves. likely. */
    uint32_t money;             /* 0x08CE (RAM d6b0): money in yen, u32le. 5000 at start
                                 * (screen matches); shop buy 1600 -> 3400 (seen in a real save);
                                 * +1,000,000 prize path at a000:66D6 (adds 0xF4240).
                                 * confirmed. */
    uint16_t month_ctr_a;       /* 0x08D2 (RAM d6b4): monthly counter, reset at month
                                 * start / new game / post-tournament (9000:0D2C/135E/
                                 * 10BC). Zero in saves. guessed. */
    uint16_t month_ctr_b;       /* 0x08D4 (RAM d6b6): second monthly counter, same resets.
                                 * Zero in saves. guessed. */
    uint8_t month;              /* 0x08D6 (RAM d6b8): current month 1-12 (screen N月).
                                 * Increment/wrap 13->1 at 9000:6BE0/7140; new-game init
                                 * = 1 (9000:9970). Confirmed across successive real saves: month
                                 * increments 1,2,3. */
    uint8_t stage;              /* 0x08D7 (RAM d6b9): story phase (3 in saves; set to 3 at
                                 * new game 9000:0D2C/107D/1133/1186/1389). Month+stage
                                 * jointly index the event table (9000:7DBE scans
                                 * 7000:7C90 for matching month+stage); stage 1 + month
                                 * 12 ends the segment (9000:12FE returns -1); stage != 3
                                 * fills a list from stage-indexed tables (9000:4F92).
                                 * guessed (phase numbering unconfirmed). */
    uint8_t unk_08d8[0x32];     /* 0x08D8-0x0909: zero in saves; cleared (0x19 words) at
                                 * new game (9000:9970). Unknown. */
} crash_game_record; /* 0x8EA bytes. */

/* One protected copy: data + gap + check. */
typedef struct CRASH_PACKED {
    crash_game_record data;     /* copy+0x000: 0x8EA bytes. */
    uint8_t unused[0x1B0];      /* copy+0x8EA: not covered by copy or check; zero. */
    uint16_t check;             /* copy+0xA9A: -(sum of 0x8EA data bytes) mod 0x10000,
                                 * u16le (a000:0B6A: add al,[di]; adc ah,0; loop; neg ax).
                                 * Sum of bytes + word == 0 mod 0x10000. */
} crash_protected_copy; /* 0xA9C bytes. */

typedef struct CRASH_PACKED {
    uint8_t unused_head[0x10];  /* 0x0000: unused; zero. */
    char signature[0x10];       /* 0x0010: "CRASHGEARTURBO_0". Written at first power-on
                                 * (a000:0A64); compared (8 words vs ROM a000:0A8A) at
                                 * a000:0A42. */
    crash_protected_copy main;  /* 0x0020: main copy (check at 0x0ABA). */
    crash_protected_copy backup;/* 0x0ABC: backup copy = previous save (check at 0x1556).
                                 * Writer copies old main here first (a000:0B1E); boot
                                 * restores main from it if main is bad (a000:0ADA, 4
                                 * tries) and refreshes it from good main. */
    uint8_t unused_tail[0x6AA8];/* 0x1558-0x7FFF: unused; zero (wiped by a000:0B88 when
                                 * both copies are bad). */
} crash_sram; /* 0x8000 bytes. */

#if !defined(__GNUC__) && !defined(__clang__)
#pragma pack(pop)
#endif

#endif
