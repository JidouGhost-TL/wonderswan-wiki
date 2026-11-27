/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Moero!! Pro Yakyuu Rookies (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Moero!! Pro Yakyuu Rookies (WonderSwan, pennant-race season save).
 *
 * Medium: cartridge SRAM, 32 KiB. The console internal EEPROM is untouched
 * (identical before/after saving; confirmed by diff of blank vs saved memory).
 *
 * Three season slots at 0x0233, 0x0633, 0x0A33 (0x400 apart, 0x283 used bytes
 * each). Each slot is checksummed independently. Live season data also lives
 * in SRAM outside the slots (0x0003-0x0232 stats, 0x0E33-0x0E55 lineup) and is
 * copied into the slot on save, restored on load.
 *
 * Confidence scale: confirmed (code + independent diff/data evidence),
 * likely (code or strong data evidence, minor gap), guessed (weak evidence).
 */

#ifndef MOERO_ROOKIES_SAVE_H
#define MOERO_ROOKIES_SAVE_H

#include <stdint.h>

/* Packed: multi-byte fields sit at odd offsets (e.g. the tables at +0x2B),
 * so the structs must not be padded. (GCC/Clang syntax.) */
#if defined(__GNUC__) || defined(__clang__)
#define MOERO_PACKED __attribute__((packed))
#else
#define MOERO_PACKED
#endif

#define MOERO_SRAM_SIZE   0x8000u
#define MOERO_SLOT_COUNT  3u
#define MOERO_SLOT_STRIDE 0x400u
#define MOERO_SLOT_BASE(n) (0x0233u + (n) * MOERO_SLOT_STRIDE)
#define MOERO_SLOT_USED   0x283u          /* bytes covered by the checksum+body */
#define MOERO_SLOT_CKSUM_LEN 0x281u       /* bytes summed by the checksum */

/* Batting-line record: one per roster player (records 0-24). The 10 pitchers
 * (roster 8-17) have a batting line here AND a pitching line below. */
typedef struct {
    uint16_t avg;   /* batting average x1000, floor(h*1000/ab), max 1000, 0 if ab==0 (confirmed: b000:f12f, b000:df81; recomputed on data) */
    uint16_t ab;    /* at-bats (confirmed: 4000:102a/10ee INC, 4000:105d; recompute) */
    uint16_t h;     /* hits (confirmed: c000:37d3 INC in home-run handler; recompute) */
    uint16_t hr;    /* HOME RUNS (confirmed: c000:3845/3883 INC alongside hits; box score cross-check) */
} MOERO_PACKED moero_batter_rec; /* size 8 */

/* Pitching-line record: records 25-34 map to roster players 8-17. */
typedef struct {
    uint16_t era;   /* ERA x100, floor(er*2700/outs), max 9999; 9999 if pitcher appeared with 0 outs, 0 if never used (confirmed formulas b000:e086; 9999/0 rule likely: data + store path b000:f272) */
    uint16_t outs;  /* outs recorded (confirmed: recompute; 27 = complete game) */
    uint16_t er;    /* earned runs (confirmed: c000:37d3 charges runs; recompute) */
    uint16_t zero;  /* always 0 (confirmed: b000:f272 writes 0) */
} MOERO_PACKED moero_pitcher_rec; /* size 8 */

/* One 35-record season stat table (own or opponent side). */
typedef struct {
    moero_batter_rec  bat[25];  /* records 0-24: batting lines, roster order (confirmed: b000:df81 loop 0x19) */
    moero_pitcher_rec pit[10];  /* records 25-34: pitching lines, roster 8-17 (confirmed: b000:e086, 0403=024d/0271) */
} MOERO_PACKED moero_stats_table; /* size 0x118 */

/* One save slot (0x283 used bytes at MOERO_SLOT_BASE(n)). Writer b000:dddf
 * copies the fields in order while accumulating the checksum; loader b000:de6f
 * copies them back. Multi-byte integers are little-endian. */
typedef struct {
    uint16_t checksum;      /* +0x000: sum of bytes +0x002..+0x282 mod 0x10000 (confirmed: b000:e1fa; slot valid iff equal and nonzero, c000:7c40) */
    uint8_t  team;          /* +0x002: your team index 0-11 (0=D Dragons ... 11=BU Buffaloes; letters confirmed via team-select screen, order likely; from RAM 022a) */
    uint8_t  games;         /* +0x003: games played, shown as N戦 (confirmed: code 4000:31d4 INC; slot list shows 1戦) */
    uint8_t  wins;          /* +0x004: games won, shown as N勝 (confirmed: code 4000:2e7d/2e94 INC on win, reset 4000:3bcf; result screen 0勝) */
    uint8_t  reserved05;    /* +0x005: reserved, always 0 in all saves (confirmed constant: 0 in every slot of every save image; no increment site in code; reset 4000:3bd4/3ce5; purpose unknown) */
    uint8_t  day;           /* +0x006: season day counter, 1 after the first game (confirmed: code 4000:3164 INC per calendar day; value 1 in natural save) */
    uint8_t  same_opp;      /* +0x007: 1 = next game is against the same opponent (series continues), 0 = different opponent (confirmed: code b000:f2bc compares schedule vs RAM 022b; loader b000:df13 refreshes opponent data when 0) */
    uint8_t  batting_order[9];  /* +0x008: stat-record number (0-24) of the player batting in each slot (likely: code copies SRAM 0e33; natural save holds the pre-game snapshot) */
    uint8_t  rest_of_roster[17];/* +0x011: record numbers of the remaining roster (bench + pitchers, 8-24); starts with the starting pitcher (likely: code copies SRAM 0e3c) */
    uint8_t  positions[9];      /* +0x01A: fielding position per batting slot, scorebook numbers 1-9 (P,C,1B,2B,3B,SS,LF,CF,RF) (confirmed: equals lineup numbers 7 6 8 5 4 3 9 2 1 on result screen) */
    moero_stats_table own;  /* +0x02B: your team's season stats, copy of live SRAM 0x0003 (confirmed) */
    moero_stats_table opp;  /* +0x143: opponent-side season stats, copy of live SRAM 0x011B (confirmed; baseline synthesized by b000:df2a on opponent change + live updates) */
    uint16_t stamina_own[10];   /* +0x25B: condition of your 10 pitchers, roster 8-17 (likely: code copies RAM 0408; filled from ROM roster by b000:f3aa, recovered daily by b000:f481, drained by pitching) */
    uint16_t stamina_opp[10];   /* +0x26F: condition of the opponent 10 pitchers (likely: code copies RAM 041c) */
} MOERO_PACKED moero_slot; /* size 0x283 */

/* Partial map of the SRAM image (documented regions only, in file order; it is
 * NOT a full 0x8000-byte image struct: gaps are match/scratch bytes). */
typedef struct {
    uint8_t  work0000[3];       /* 0x0000: scratch (guessed: 0000-0001 cleared at season start b000:f33c; 0002 never touched; always 0 in saves) */
    moero_stats_table live_own; /* 0x0003: LIVE your-team stats, updated in place during games (confirmed: b000:f1e7/f272 write; diffs during matches) */
    moero_stats_table live_opp; /* 0x011B: LIVE opponent-side stats (confirmed) */
    moero_slot slot[3];         /* 0x0233/0x0633/0x0A33: season slots (confirmed) */
    /* 0x0E33: live lineup snapshot (35 bytes: 9 batting + 17 rest + 9 positions), written pre-game by b000:ddb1 (confirmed) */
    /* 0x0E56-0x0EB2: cleared at season start, never otherwise used (guessed) */
    /* 0x0FDE, 0x10C1-0x10F6: match scratch, change only during games (guessed) */
} moero_sram;

#endif /* MOERO_ROOKIES_SAVE_H */
