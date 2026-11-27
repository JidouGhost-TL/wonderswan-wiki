/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Ring Infinity, from the JidouGhost-TL ghidra-wonderswan research wiki. */
/* Ring Infinity - cartridge EEPROM save layout.
 *
 * 2 KB (16 Kbit) EEPROM, 1024 x 16-bit words. The game keeps one 0x1A0-byte
 * block in RAM at 0B97-0D36 and stores it twice: bytes 0000-019F (copy 1)
 * and 01A0-033F (copy 2, backup). Bytes 0340-07FF are never written.
 * The console internal EEPROM is not touched by this game.
 *
 * Protection: each copy is 26 groups of 8 words; the 8th word of every
 * group is the 16-bit sum of the 7 words before it. All multi-byte values
 * below are little-endian. Some 16-bit fields sit at odd addresses.
 *
 * Confidence scale: confirmed = code + diff/proof; likely = code path
 * mapped, exact in-game effect not exhaustively played; guessed = weak.
 */
#ifndef RING_INFINITY_SAVE_H
#define RING_INFINITY_SAVE_H

#include <stdint.h>

#define RING_SAVE_MAGIC0 0xF3u
#define RING_SAVE_MAGIC1 0xA1u
#define RING_SAVE_MAGIC2 0x1Fu
#define RING_SAVE_MAGIC3 0x5Fu
#define RING_SAVE_COPY_LEN 0x1A0u
#define RING_SAVE_GROUPS 26u

/* One 0x1A0-byte copy. Packed: several 16-bit fields sit at odd addresses. */
#if defined(__GNUC__) || defined(__clang__)
#define RING_PACKED __attribute__((packed))
#else
#pragma pack(push, 1)
#define RING_PACKED
#endif
typedef struct RING_PACKED {
    uint8_t  magic[4];        /* 0000: F3 A1 1F 5F. confirmed: loader 4000:80D0, title 4000:BA98; blank->save diff */
    uint8_t  bookmark;        /* 0004: 1 = bookmark stored, title offers Continue. confirmed: set 4000:B50C, cleared 4000:2EE9, title 4000:BA62; blank->save 0->1 */
    uint8_t  progress;        /* 0005: story unlock level, raised at endings. likely: ending 4000:2E8C, compared 4000:C531/C6F8/C710 */
    uint16_t scene;           /* 0006: bookmarked scene (story file). likely: bookmark 4000:B4F9, ending 4000:2E74, restored 4000:5471 */
    uint16_t section;         /* 0008: bookmarked section; resume is at section start, not exact page. likely: jump 4000:2A0E, bookmark 4000:B508; save identical 7 pages later */
    uint8_t  text_speed;      /* 000A: 0 fastest,1 fast,2 normal,3 slow. confirmed: menu 4000:B5FA, timing 4000:2BE2; save diff 2->1 */
    uint8_t  one_hand;        /* 000B: 0 on, 1 off. confirmed: menu 4000:B606, input 4000:2CC6; save diff 1->0 */
    uint8_t  extra_menu_b;    /* 000C: 1 = title shows 6th entry. likely: set 4000:C7D8, title 4000:BB1A */
    uint8_t  extra_index;     /* 000D: extra event/bonus reached (0 none; 16-1F run special scenes). likely: set 4000:C7B2, title 4000:BAF3, dispatch 4000:C1FE/C47C */
    uint16_t cksum0;          /* 000E: sum16 of the 7 words at 0000-000C. confirmed: recomputed on all saves */
    uint16_t overlay_pic;     /* 0010: overlay picture at bookmark (FFFF none). likely: snapshot 4000:818F, redraw 4000:5142 */
    uint16_t bg_pic;          /* 0012: background picture (FFFF none). likely: snapshot 4000:818F, redraw 4000:50CE */
    uint16_t bg_param;        /* 0014: background drawing value. likely: snapshot 4000:818F, redraw 4000:50E2 */
    uint16_t char1_pic;       /* 0016: character slot 1 picture (FFFF none). likely: snapshot 4000:818F, redraw 4000:50F0 */
    uint16_t char1_param;     /* 0018: character slot 1 drawing value. likely: snapshot 4000:818F, redraw 4000:510B */
    uint16_t char2_pic;       /* 001A: character slot 2 picture (FFFF none). likely: snapshot 4000:818F, redraw 4000:5119 */
    uint16_t char2_param;     /* 001C: character slot 2 drawing value. likely: snapshot 4000:818F, redraw 4000:5134 */
    uint16_t cksum1;          /* 001E: sum16 of words at 0010-001C. confirmed */
    uint16_t story_var[7];    /* 0020: story counters/flags 0-6 (var1 = last ending id if it was in group 12-14, else 0). likely: script cmd 4000:3897, ending 4000:2E9F */
    uint16_t cksum2;          /* 002E. confirmed */
    uint16_t story_var2[7];   /* 0030: story counters/flags 7-13. likely: script cmd 4000:39AC */
    uint16_t cksum3;          /* 003E. confirmed */
    uint16_t story_var14;     /* 0040: story counter/flag 14. likely: script cmd 4000:39D7 */
    uint8_t  extra_gate_a;    /* 0042: extra dispatch gate (0 = extra pending, 1 = settled; default 1). likely: 4000:C7B6/C2F0 vs 4000:C48B/C1E0 */
    uint8_t  extra_gate_b;    /* 0043: extra settle flag (0 = new extra recorded since bookmark, 1 = settled; default 1). likely: 4000:C30B/B518/2EF5 vs 4000:C483 */
    uint16_t endings_total;   /* 0044: times any ending reached. likely: ending 4000:2E5C */
    uint16_t endings_g1;      /* 0046: endings 0-6 reached (caps at FFFF). likely: ending 4000:2E61, read 4000:38EA */
    uint16_t endings_g2;      /* 0048: endings 7-11 reached. likely: ending 4000:2E61, read 4000:391E */
    uint16_t endings_g3;      /* 004A: endings 12-14 reached. likely: ending 4000:2E61, read 4000:3952 */
    uint16_t effect;          /* 004C: running screen-effect handler (FFFF none), restarted on load. likely: 4000:875F/818F/5204 */
    uint16_t cksum4;          /* 004E. confirmed */
    uint8_t  text_pace;       /* 0050: script-set text timing base (story start sets 3). likely: set 4000:248F/script 4000:26EA, used 4000:2B6A->2BC0 */
    uint8_t  save_present;    /* 0051: 1 = save holds data (enables Delete Data). confirmed: set 4000:B512/2EEF, cleared 4000:C09F, title 4000:BAB4 */
    uint16_t used_ep_a[6];    /* 0052: no-repeat bits for episodes 00-5F (bit e&15 of word e>>4). likely: 4000:5324/5279; all 11 list entries match a real save made by playing */
    uint16_t cksum5;          /* 005E (bit logic skips it). confirmed */
    uint16_t used_ep_b[2];    /* 0060: no-repeat bits for episodes 60-7F. likely: 4000:5324/5279; all 6 entries match a real save made by playing */
    uint8_t  episode[10];     /* 0064: random episode list slots 1-10 (range 00-5F). likely: rolled 4000:5224, read 4000:4BA5 */
    uint16_t cksum6;          /* 006E (list skips it). confirmed */
    uint8_t  episode2[7];     /* 0070: slots 11 (00-5F) and 12-17 (60-7F); slot 17 kept across ending re-roll. likely: 4000:5224/2EB5 */
    uint8_t  extra_seen[4];   /* 0077: seen bits for extra items (unaligned words at 077/079). likely: marked 4000:C2E0 */
    uint16_t layer_count;     /* 007B: extra picture layers at 0150 (0-8; unaligned). likely: snapshot 4000:818F, redraw 4000:5182 */
    uint8_t  next_extra;      /* 007D: next extra-event table index (default 1). likely: set 4000:C7C0, dispatch 4000:C49C via table CS:C771 */
    uint16_t cksum7;          /* 007E. confirmed */
    /* 0080-014B: section history, one byte per visited section, 180 entries
     * max; the 13 checksum words at 008E..013E are skipped by the push/pop
     * code. confirmed: push 4000:54B3, page 4000:4450/4501; natural save holds 00 01 09 */
    uint8_t  history_skip0[14]; uint16_t cksum8;
    uint8_t  history_skip1[14]; uint16_t cksum9;
    uint8_t  history_skip2[14]; uint16_t cksum10;
    uint8_t  history_skip3[14]; uint16_t cksum11;
    uint8_t  history_skip4[14]; uint16_t cksum12;
    uint8_t  history_skip5[14]; uint16_t cksum13;
    uint8_t  history_skip6[14]; uint16_t cksum14;
    uint8_t  history_skip7[14]; uint16_t cksum15;
    uint8_t  history_skip8[14]; uint16_t cksum16;
    uint8_t  history_skip9[14]; uint16_t cksum17;
    uint8_t  history_skip10[14]; uint16_t cksum18;
    uint8_t  history_skip11[14]; uint16_t cksum19;
    uint8_t  history_last[12];  /* 0140-014B */
    uint16_t history_len;     /* 014C: number of history entries. confirmed: 4000:54B3/5492; value 3 = 3 entries */
    uint16_t cksum20;         /* 014E. confirmed */
    /* 0150-0197: up to 8 picture layers x 8 bytes (picture + 3 drawing
     * values), skipping checksums at 015E/016E/017E/018E. likely: snapshot
     * 4000:818F, script 4000:82E7, redraw 4000:5192; all 0 in natural saves */
    uint8_t  layers_grp0[14]; uint16_t cksum21; /* 0150/015E */
    uint8_t  layers_grp1[14]; uint16_t cksum22; /* 0160/016E */
    uint8_t  layers_grp2[14]; uint16_t cksum23; /* 0170/017E */
    uint8_t  layers_grp3[14]; uint16_t cksum24; /* 0180/018E */
    uint8_t  layers_grp4[8];  /* 0190-0197 */
    uint8_t  pad[6];          /* 0198-019D: no code references it; zero in all saves. likely unused padding */
    uint16_t cksum25;         /* 019E. confirmed */
} ring_save_copy_t;

typedef struct RING_PACKED {
    ring_save_copy_t copy1;   /* 0000-019F */
    ring_save_copy_t copy2;   /* 01A0-033F: backup, written right after copy 1. confirmed: writer 4000:7F76, copies identical */
    uint8_t  unused[0x4C0];   /* 0340-07FF: never written, zero. confirmed: writer covers words 000-19F only; all saves zero */
} ring_save_image_t;

#if !defined(__GNUC__) && !defined(__clang__)
#pragma pack(pop)
#endif

#endif
