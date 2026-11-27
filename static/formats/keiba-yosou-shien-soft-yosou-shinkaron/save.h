/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Keiba Yosou Shien Soft - Yosou Shinkaron, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Keiba Yosou Shien Soft - Yosou Shinkaron (WonderSwan) save image.
 * Medium: 32 KiB cartridge SRAM. Save occupies 0x0000-0x5FFE.
 * 0x6000-0x7FFF is scratch work RAM (never read at boot, changes constantly).
 * Console internal EEPROM is not used by this game.
 * All multi-byte integers little-endian. Evidence codes: CS:IP in bank 8000.
 */
#ifndef KEIBA_SAVE_H
#define KEIBA_SAVE_H

#include <stdint.h>

#if defined(__GNUC__) || defined(__clang__)
#define KEIBA_PACKED __attribute__((packed))
#else
#define KEIBA_PACKED
#pragma pack(push, 1)
#if !defined(__GNUC__) && !defined(__clang__)
#pragma pack(pop)
#endif

#endif

#define KEIBA_MAGIC "YS91"   /* expected bytes at 0x0000 */
#define KEIBA_SAVE_LEN 0x5FFE /* checksum covers [0, KEIBA_SAVE_LEN) */
#define KEIBA_LOGIC_SLOTS 3
#define KEIBA_LOGIC_LINES 21
#define KEIBA_LOGIC_WORDS 84 /* u16 words per line */
#define KEIBA_RACES 14
#define KEIBA_RUNNERS 18

/* Game text codes (horse names, grade table, sex strings). The screen printer
 * 8000:52ca stops at 0x00, draws 0x01-0x9F as single tile 0x8XX, and draws
 * 0xA0-0xBF as base tile 0x8(XX-0x40) plus dakuten tile 0x98, 0xC0+ as base
 * 0x8(XX-0x60) plus handakuten tile 0x99. Decoded mapping (confirmed: all 145
 * sample names decode to real 1999 racehorses; unknown codes never observed):
 *   0x20-0x5F ASCII (space, digits, "GI", "OPEN" ...); 0x00 NUL terminator
 *   0x60-0x8D katakana ア-ン (48); 0x8E-0x97 ァィゥェォャュョッー (10)
 *   0x9E 万 (likely, from prize table "1600万" etc.); 0x98-0x9D,0x9F unknown
 *   0xA2 ヴ; 0xA5-0xB3 ガ-ド (15); 0xB9-0xBD バ-ボ; 0xD9-0xDD パ-ポ
 *   0xA0,0xA1,0xA3,0xA4,0xB4-0xB8,0xBE-0xD8,0xDE-0xFF unknown (never observed)
 * Venue names use a separate ROM kanji table (9000:56D0, 2 tiles per venue),
 * not these codes: 1 東京 2 中山 3 京都 4 阪神 7 中京 (confirmed, screenshots);
 * 5 福島 6 新潟 8 小倉 (likely: remaining mainland JRA courses in code order).
 */

/* One past-performance block: 12 bytes inside runner data (3 per runner).
 * Empty slot = 12 zero bytes (confirmed: 13/435 blocks, none half-filled). */
typedef struct {
    uint16_t w0; /* bits 0-3: last-race grade 1-11 (confirmed: 8000:6b31 prints
                    5-char class from ROM 9000:56E4: 1 GI, 2 GII, 3 GIII,
                    4 OPEN, 5 1600万, 6 900万S, 7 900万, 8 500万S, 9 500万,
                    10 新馬, 11 未勝利; 0 = no race); bits 4-15 unknown */
    uint16_t w1; /* unknown */
    uint16_t w2; /* bits 6-10: finish position 1-18 (likely: 8000:6ca3 prints it
                    next to the grade; distribution 1>>2>3... rules out
                    field size); other bits unknown */
    uint16_t w3; /* unknown */
    uint16_t w4; /* unknown */
    uint16_t w5; /* unknown */
} KEIBA_PACKED keiba_past_t; /* sizeof 12 */

/* One runner: 9-byte name + 39 bytes data = 0x30 bytes. */
typedef struct {
    uint8_t name[9]; /* horse name, game codes, NUL-padded (confirmed) */
    uint8_t attr0;   /* bits 6-7: sex 1 牡 2 牝 3 セ (confirmed: 8000:6a5f tile
                        0x8B0+sex plus "(オス)/(メス)/(セン)" from ROM
                        9000:572B); bits 3-5: age-2 (confirmed: 8000:6a93
                        shows digit bits+2; all race0 = 4yo); bits 0-2:
                        prediction mark, 0 = none (likely: 8000:bbfc/bc7f read
                        placed runners' marks, tile 0x8DA+mark, hit iff the
                        two marks sum < 5; 0 in all samples) */
    uint8_t attr1;   /* bits 0-5: burden weight (confirmed: 8000:6c56 prints
                        (bits+95)/2 kg, ".5" when odd; samples 53-58 kg);
                        bits 6-7: unknown flag (0 except bit7 in 2 runners) */
    uint8_t attr2;   /* body weight = value+349 kg (likely: 8000:6c95 prints
                        value+349 in 3 digits; samples give 408-542 kg) */
    keiba_past_t past[3]; /* last 3 runs, newest first (order likely) */
} KEIBA_PACKED keiba_runner_t; /* sizeof 0x30 */

/* One race card: 0x369 bytes. Slot empty iff (w0>>4)==0 (8000:87c1/8878). */
typedef struct {
    uint16_t w0;   /* bits 0-3: race number (confirmed: 8000:6b03 prints + "R");
                      bits 4-8: day of month (confirmed: 8000:897e);
                      bits 9-15: months since Jan Heisei 10: year = /12+10
                      (Heisei), month = %12+1 (confirmed: 8000:897e div 12) */
    uint16_t w2;   /* bit 0: unknown (0 in all samples);
                      bits 1-5: distance: (v+9)*100 m (confirmed: 8000:6b72);
                      bits 6-7: surface tile 0x89B+v (likely 1 = turf: all
                      samples turf, all show 芝); bits 8-11: venue 1-8
                      (confirmed: 8000:6ade 2-char table); bits 12-15:
                      unknown (1 in all samples; no reader) */
    uint8_t nrun;  /* bits 0-4: runner count (confirmed: 8000:6f42 loops it);
                      bits 5-7: unknown (1 in all samples) */
    uint8_t res0;  /* with res1: u16 result word (little-endian) */
    uint8_t res1;
    /* result word bits (confirmed: 8000:bbfc/bc7f; all 9 match real 1999 GI
     * results: Oka Sho, Satsuki Sho, Tenno Sho, NHK Mile, Oaks, Derby,
     * Yasuda Kinen, Takarazuka Kinen): bits 11-15: 1st-place horse number
     * (1-18); bits 6-10: 2nd-place horse number; bits 4-5: unknown (0, no
     * reader); bits 0-3: payout high nibble (likely: 8000:538b takes it
     * with the payout; 0 in all samples) */
    uint16_t payout; /* winner's win dividend in yen (likely: values 200-6730
                        all fit win payouts; quinella would not pay 200) */
    keiba_runner_t runner[KEIBA_RUNNERS]; /* first `nrun` valid */
} KEIBA_PACKED keiba_race_t; /* sizeof 0x369 */

/* One prediction-logic slot header: 16 bytes. Slot empty iff name[0:2]==0 and
 * used==0 (8000:aedb shows a placeholder then). */
typedef struct {
    uint8_t name[12]; /* slot name, ASCII, NUL-padded (confirmed; factory
                         "SAMPLE-1/2/3" from ROM 9000:0004) */
    uint16_t used;    /* nonzero u16 word count over the slot (confirmed:
                         8000:856a recounts; recomputed 353 = stored) */
    uint16_t reserved; /* unknown (0; copied by 8000:b244, cleared by
                          8000:b2a6, never individually read/written) */
} KEIBA_PACKED keiba_logic_hdr_t; /* sizeof 0x10 */

/* One rule line: 84 u16 words (confirmed). Word semantics unknown: high bytes
 * seen 0x00/0x10/0x20/0x40 only; low byte 0x14 is an END marker (likely:
 * 8000:95d0 scans the first line counting low-byte-0x14 words); the sample
 * line 0 mixes 6-stride singles, (10xx 20xx 40xx) triples and END at word 63.
 * The evaluator is a bytecode VM (entry 8000:95d0, stack in work RAM 6000+). */
typedef struct {
    uint16_t word[KEIBA_LOGIC_WORDS];
} KEIBA_PACKED keiba_logic_line_t; /* sizeof 0xA8 */

/* Whole save image (SRAM 0x0000-0x5FFE). */
typedef struct {
    uint8_t magic[4];      /* "YS91" (confirmed: 8000:0231 compares with ROM
                              9000:0000; mismatch rebuilds the save) */
    uint8_t active_slot;   /* active logic slot 0-2 (confirmed: 8000:0184
                              loads to RAM 012d at boot; 8000:ae05 writes) */
    uint8_t gap_0005[11];  /* unknown (0; no reader/writer found) */
    keiba_logic_hdr_t lhdr[3]; /* slot headers at 0x0010 (confirmed) */
    struct {
        keiba_logic_line_t line[KEIBA_LOGIC_LINES];
    } lslot[3];            /* rule slots at 0x0040+0xDC8*slot (confirmed) */
    keiba_race_t race[KEIBA_RACES]; /* race cards at 0x2998+0x369*n */
    uint8_t unused[0x6A8]; /* 0x5956-0x5FFD, zero (likely padding) */
    uint16_t checksum;     /* 16-bit byte sum of 0x0000-0x5FFD (confirmed:
                              written 8000:02b3, checked 8000:0265) */
} KEIBA_PACKED keiba_save_t; /* sizeof 0x6000 */

#endif
