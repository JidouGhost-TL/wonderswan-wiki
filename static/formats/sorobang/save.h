/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Sorobang, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Sorobang cartridge SRAM save image (32 KiB).
 * Only offsets 0x0000-0x0149 are used; the rest is always zero.
 * Confidence: confirmed = code + diff/screenshot evidence; likely = strong
 * single-kind evidence; guessed = weak inference. See the save map page on the wiki. */
#ifndef SOROBANG_SAVE_H
#define SOROBANG_SAVE_H

#include <stdint.h>

/* Packed: entries are 14 bytes with unaligned u32/u16 fields. */
#if defined(_MSC_VER)
#define SOROBANG_PACKED
#pragma pack(push, 1)
#else
#define SOROBANG_PACKED __attribute__((packed))
#endif

/* One ranking entry, 14 bytes. Games store records base-first at SRAM 0x16
 * with score at +2 (writer at 4000:3903, insert at 4000:9345). */
typedef struct {
    uint8_t new_flag;   /* +0: bit0 = 1 while entry is new (set by insert
                           4000:9345, cleared by ranking display 4000:93d9);
                           0 in settled saves. Other bits reserved. (confirmed) */
    uint8_t level0;     /* +1: level reached, 0-based (displayed +1: 0 shows
                           "Lv 1"); copied from RAM 0x0A76 at insert.
                           (likely: code + ranking screenshots) */
    uint32_t score;     /* +2: score, little-endian. (confirmed: matches
                           on-screen PTS values exactly) */
    uint16_t name[3];   /* +6: 3 initials, code = ASCII + 0xB8; middle dot is
                           stored as 0x5B + 0xB8 = 0x0113 and renders as '.'.
                           Insert default is 0xF9 ('A'). (confirmed for
                           observed codes; writer 4000:3903 + ROM table
                           4000:3877 + ranking screenshots) */
    uint16_t reserved;  /* +12: 0x0000 in defaults; insert writes 0x00F9.
                           Meaning unknown. (unknown) */
} SOROBANG_PACKED sorobang_rank_entry; /* sizeof = 14 */

/* One top-5 table, 70 bytes. Bases from ROM table at 4000:92F0. */
typedef struct {
    sorobang_rank_entry rank[5];
} sorobang_rank_table; /* sizeof = 70 */

typedef struct {
    uint8_t unused0[0x10];      /* 0x0000: always zero. (confirmed: all saves) */
    char magic[6];              /* 0x0010: "SHIINA", checked at boot by
                                   4000:3903; rewritten with defaults when the
                                   check or checksum fails. (confirmed) */
    /* NOTE: table[0].rank[0] starts at file offset 0x16: its new_flag/
     * level0 bytes are 0x16-0x17, its score is at 0x18. */
    sorobang_rank_table table[4]; /* 0x0016: [0] time attack top 5,
                                   [1] endless/easy, [2] endless/normal,
                                   [3] endless/hard. Table = difficulty + 1
                                   for endless (4000:14FD/2C7D), 0 for time
                                   attack (4000:1D72). (confirmed) */
    uint8_t controls;           /* 0x012E: 0 = A type, 1 = B type; remaps the
                                   option/game cursor buttons (4000:3B41).
                                   (confirmed: option edit + screenshot) */
    uint8_t block_type;         /* 0x012F: block set 0-13 shown as A-N;
                                   passed to block renderers (4000:72FF etc.).
                                   (confirmed: option edit + screenshot) */
    uint8_t difficulty;         /* 0x0130: 0 easy, 1 normal, 2 hard; endless
                                   colour count = +2; selects endless ranking
                                   table. (confirmed: option edit + screenshot
                                   + verified save) */
    uint8_t sound_select;       /* 0x0131: endless BGM 0-14, default 8;
                                   resolves bgm_ptr from ROM table 4000:3BA6.
                                   (confirmed: option edit + code) */
    uint8_t sound_test;         /* 0x0132: sound test 0-30. (confirmed: option
                                   edit + screenshot) */
    uint16_t bgm_off;           /* 0x0133: BGM routine offset, e.g. 0x6858 for
                                   select 8. Called via SRAM pointer by
                                   4000:12CC. (confirmed: code + diff) */
    uint16_t bgm_seg;           /* 0x0135: BGM routine segment, 0x6000.
                                   (confirmed) */
    uint16_t checksum;          /* 0x0137: u16 sum of bytes 0x0010-0x0136.
                                   Verified at boot (4000:3A15), recomputed
                                   after every edit (4000:39EE). (confirmed:
                                   holds on all 268 valid saves) */
    uint8_t unused1[0x10];      /* 0x0139-0x0148: always zero. (confirmed) */
    uint8_t last_mode;          /* 0x0149: mode-select cursor 0-4
                                   (0 time attack, 1 endless, 2 ranking,
                                   3 versus, 4 option); restored on entering
                                   mode select, cleared to 0 at boot, NOT
                                   checksummed. (confirmed: code + diffs) */
    uint8_t unused2[0x7EB6];    /* 0x014A-0x7FFF: always zero. (confirmed) */
} SOROBANG_PACKED sorobang_save; /* sizeof = 32768 */

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif
