/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of One Piece: Niji no Shima Densetsu, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save format: From TV Animation One Piece - Niji no Shima Densetsu (WSC).
 * Cartridge SRAM, 32 KiB. Three logbook slots (logs), each stored 3x
 * (copies A/B/C) for repair; each copy is a verbatim image of RAM
 * 0x0100-0x02E5 plus check words. Field offset in a copy = RAM addr - 0x100.
 * Confidence: confirmed = code + diff/screen proof; likely = code shape
 * clear, exact meaning open; guessed = single weak hint.
 */
#ifndef ONEPIECE_NIJI_SAVE_H
#define ONEPIECE_NIJI_SAVE_H

#include <stdint.h>

/* ---- text code (u16le slots, low byte = code, high byte 0) ----
 * 0x0A-0x37 hiragana あ-ん (likely; の=0x22 confirmed in blank-log text)
 * 0x5A-0x87 katakana ア-ン (confirmed: ア=0x5A screen, ランク=80 87 61 code)
 * 0x88-0x90 small katakana ァィゥェォッャュョ (guessed: order assumed)
 * 0x91-0x95 ガギグゲゴ (confirmed: グ=0x93 in ローグタウン place name)
 * 0x96-0x9A ザジズゼゾ (likely: row position)
 * 0x9B-0x9F ダヂヅデド (confirmed: ド=0x9F in グランドライン/グレートグラウンド)
 * 0xA0-0xA4 パピプペポ (likely: A1=ピ in ウイスキーピーク)
 * 0xA5-0xA9 バビブベボ (likely: A5=バ in シルバーアロー)
 * 0xAB = ー (confirmed), 0xAC = blank/end (confirmed), kanji 0x100+ mostly
 * unmapped (白=0x42A 紙=0x558 航=0x291 海=0xFB 日=0xF2 誌=0x292 confirmed). */

/* One 0x1E6-byte game-state block (= RAM 0x0100-0x02E5). */
typedef struct {
    uint8_t  story_counter;      /* +0x00: event-script progress value (u8).
                                   Writer 2000:192f (+= param); reader 2000:8464
                                   (compare). likely */
    uint8_t  chapter;            /* +0x01: chapter 1-9 (u8). List prints it and
                                   picks place name (2000:30b6/30c8; ch9=ch8).
                                   1=Loguetown. confirmed */
    uint8_t  map_id;             /* +0x02: map/room number 0x00-0x59 (u8). From
                                   chapter table (2000:8a5b) / doors (2000:90a7).
                                   confirmed */
    uint16_t hero_name[4];       /* +0x03: hero name, 4 game-code chars (u16le).
                                   0xAC=blank. List draws +3..+9 (2000:3070);
                                   a real save showed アアアイ = 5A 5A 5A 5B.
                                   confirmed */
    uint8_t  rank[7];            /* +0x0B: pirate rank per char (u8[7]); [0]=hero,
                                   [1-6]=crew. Rank-up 2000:c6ab. confirmed */
    uint16_t fame[7];            /* +0x12: fame points per char (u16le[7]), cap
                                   9999; rank up past threshold (2000:c650).
                                   confirmed */
    uint16_t stamina[7];         /* +0x20: stamina/HP per char (u16le[7]).
                                   rank*step+base (2000:a68c). confirmed */
    uint16_t attack[7];          /* +0x2E: attack per char (u16le[7]). confirmed */
    uint16_t defense[7];         /* +0x3C: defense per char (u16le[7]). confirmed */
    uint16_t knockback[7];       /* +0x4A: knock-back power per char (u16le[7]);
                                   copied from table, never rank-scaled.
                                   confirmed */
    uint16_t endurance[7];       /* +0x58: holding power per char (u16le[7]).
                                   confirmed */
    uint16_t speed[7];           /* +0x66: speed per char (u16le[7]). confirmed */
    uint8_t  techniques[6][7];   /* +0x74: technique ids, slot k of char i at
                                   [k][i]; 0xFF=none; refilled from rank table
                                   (2000:c87b). confirmed */
    uint8_t  flags_19e[8];       /* +0x9E: script on/off flags (u8[8] 0/1).
                                   Writer 2000:19d5/19dc. Exact meaning open.
                                   likely */
    uint16_t player_pos;         /* +0xA6: player tile pointer into map buffer
                                   RAM 0x3900 (0x3900+x+16y) (u16le). Steps
                                   +-1/+-0x10 (2000:9059). Diff between real
                                   saves: 0x3974 vs 0x3939. confirmed */
    uint8_t  table_1a8[16];      /* +0xA8: [0] from chapter table (0x15 in ch1),
                                   rest FF. No readers found; likely unused.
                                   guessed */
    uint8_t  table_1b8[16];      /* +0xB8: [0] from chapter table (0x0D in ch1),
                                   rest FF. No readers found; likely unused.
                                   guessed */
    uint8_t  crew_event_state[6];/* +0xC8: timed crew-event bits per crew member
                                   (bit0 pending, bit1 done) (2000:92db). likely */
    uint8_t  crew_event_timer;   /* +0xCE: frame countdown, reload 16 (u8).
                                   Running counter. confirmed */
    uint8_t  crew_event_delay;   /* +0xCF: second countdown, reload 10 (u8).
                                   confirmed */
    uint8_t  crew_event_index;   /* +0xD0: crew index for the event (u8).
                                   confirmed */
    uint16_t chart_cursor;       /* +0xD1: saved screen pos (x,y) (u16le);
                                   per-chapter default (ch1 0x2048, else 0xB830;
                                   table cs:0x89ED). Reader 2000:a235. likely */
    uint8_t  crew_joined[6];     /* +0xD3: crew 1-6 joined 1/0 (u8[6]). Writer
                                   2000:19f6; gates rank-up msgs (2000:c69a).
                                   All 0 here (status shows hero only). confirmed */
    uint8_t  flag_1d9;           /* +0xD9: script on/off flag (u8). Writer
                                   2000:1a11. likely */
    uint8_t  counters_1da[6];    /* +0xDA: script counters, cap 255 (u8[6]).
                                   Writer 2000:1945. likely */
    uint8_t  counters_1e0[3];    /* +0xE0: script counters, cap 255 (u8[3]).
                                   Writer 2000:198c. likely */
    uint8_t  counters_1e3[3];    /* +0xE3: script counters, wrapped 0-3 by
                                   readers (u8[3]). Writer 2000:1968. likely */
    uint8_t  event_flags[256];   /* +0xE6: event flag bytes, bit0 set by scripts
                                   (2000:195c). All 0 here. confirmed */
} onepiece_log_data_t;           /* 0x1E6 bytes */

/* One stored copy: data + check + pad = 0x200 bytes. */
typedef struct {
    onepiece_log_data_t data;    /* +0x000 */
    uint16_t check_hi;           /* +0x1E6: ~carry (high 16 of 32-bit word sum).
                                   confirmed */
    uint16_t check_lo;           /* +0x1E8: ~low16 of sum. FFFF/FFFF in both =
                                   empty log. confirmed */
    uint8_t  pad[0x16];          /* +0x1EA: never written, stays 0. confirmed */
} onepiece_log_copy_t;           /* 0x200 bytes */

/* Whole 32 KiB SRAM image. */
typedef struct {
    uint8_t  unused_head[0x100]; /* 0x0000: not game data (first-boot quirk
                                   briefly marks 0x01E6..0x11E6). confirmed */
    struct {                     /* log n (0-2) at 0x0100+n*0x600: */
        onepiece_log_copy_t copy[3];  /* A +0x000, B +0x200, C +0x400 */
    } logs[3];                   /* 0x0100-0x12FF. confirmed */
    uint8_t  unused_mid[0x5D00]; /* 0x1300-0x6FFF: always 0. confirmed */
    char     signature[0x15];    /* 0x7000: "TOMCATSYSTEM ONEPIECE". >=4 bad
                                   bytes -> format (2000:046d). confirmed */
    uint8_t  unused_tail[0xFEB]; /* 0x7015-0x7FFF: always 0. confirmed */
} onepiece_sram_t;               /* 0x8000 bytes */

#endif
