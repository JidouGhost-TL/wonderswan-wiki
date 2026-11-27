/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Tekken Card Challenge, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Tekken Card Challenge -- cart SRAM save image layout.
 *
 * Medium: SRAM 64 Kbit (8 KB); emulator files are padded to 32 KB.
 * The game keeps ONE save with three checksummed block groups; every other
 * byte is zero. Internal EEPROM is never touched. All multi-field comment
 * tags: meaning / encoding / evidence / confidence (confirmed/likely/guessed).
 */
#ifndef TEKKEN_CARD_CHALLENGE_SAVE_H
#define TEKKEN_CARD_CHALLENGE_SAVE_H

#include <stdint.h>

#define TCC_CHAR_COUNT   21
#define TCC_RECORD_LEN   0x22
#define TCC_CARD_TYPES   15

/* Character numbers are even: number = index*2 (0x00..0x28).
 * Names: 0 JIN (confirmed: reviewer-verified unlock), 1 XIAOYU (likely),
 * 2 HWOARANG (likely; reviewer named the first-time trio in cursor order),
 * 3-15,17-19 regulars unknown, 16+20 = the two secret characters (bit
 * positions confirmed by f000:ac17/7cd6, identities unknown). */
static const char *const TCC_CHAR_NAMES[TCC_CHAR_COUNT] = {
    "JIN", "XIAOYU", "HWOARANG", "ch3", "ch4", "ch5", "ch6", "ch7",
    "ch8", "ch9", "ch10", "ch11", "ch12", "ch13", "ch14", "ch15",
    "secret16", "ch17", "ch18", "ch19", "secret20"
};

/* ---- options block, SRAM 0x100-0x103 ---- */
typedef struct {
    /* rank/badge index shown on the battle menu as one of nine icons;
     * moved +-1 (clamped 0..8) after battles of one mode. Default 4.
     * u8 0-8 / code f000:9ce2+9cd0 (step), f000:694b (post-battle writer),
     * f000:7263+7255+5f65 (badge display, opponent rank from RAM 0x19b9);
     * value 4 in every save / likely (icon use confirmed, "rank" inferred). */
    uint8_t  rank;
    /* Always zero; covered by the checksum.
     * zero x2 / code f000:9aea (clears, only sets rank) / confirmed. */
    uint8_t  reserved[2];
    /* Check byte: (rank+reserved[0]+reserved[1]+0x32) & 0xff.
     * sum8+0x32 / code f000:9a70,9aea,9ce2; recomputed on all valid saves
     * (e.g. 04 00 00 -> 0x36) / confirmed. */
    uint8_t  check;
} tcc_options_t;

/* ---- adventure block, SRAM 0x180-0x19d ---- */
typedef struct {
    /* Character the adventure was last started with (number = index*2);
     * 0xFF = never started (first-time 3-character choice is shown).
     * u8 (index*2, FF=none) / diff FF->00/02/04 on the three choices;
     * code f000:7a06 (write), f000:80a9 (FF test), f000:7178 (grid cursor);
     * reviewer-verified grid fill / confirmed. */
    uint8_t  current_char;
    /* One bit per character (bit n of byte[n/8]): set when that character
     * finishes the adventure (DL=1 path of 9c92 from ending a1a0). Zero in
     * all saves (no ending reached). When all regular bits are set, the two
     * secret characters can be challenged (f000:ac17; mask 0x0E on byte 2
     * excludes chars 16+20).
     * bitflags 21 bits / code f000:9c92,a1a0,ac17 / likely. */
    uint8_t  cleared[3];
    /* Unused byte (always zero). Only touched by the block copies
     * (9c77/9c92); no other code references RAM 0x1a5b at all.
     * u8 / zero in every save + no code refs / confirmed unused. */
    uint8_t  unused;
    /* One bit per character: shown in the CHARACTER SELECT grid. Set for
     * the starting character (84a6), opponents met (7c6e on RAM copy),
     * secret pair via 0x187 |= 0x11 (7cd6).
     * bitflags 21 bits / diffs on all three choices; code f000:84a6,7c6e,
     * 7cd6; reader f000:7165; reviewer-verified JIN in grid / confirmed. */
    uint8_t  available[3];
    /* One byte per character (index order): 0-100 progress toward joining;
     * 100 = playable. Starter set to 100 (84bc); wins add 50/100 from the
     * ROM table at f000:3e0e (4968 via 34e8).
     * u8 x21 0-100 / diffs (0x188/0x189/0x18a = 0x64); code f000:84bc,4968
     * / likely (no mid-range value observed in a save yet). */
    uint8_t  join[TCC_CHAR_COUNT];
    /* Check byte over 0x180-0x19c: (sum+0x32) & 0xff.
     * sum8+0x32 / code f000:9a70,7a06,9c92,9ad1; e.g. JIN image 0x97,
     * third-char image 0x9e / confirmed. */
    uint8_t  check;
} tcc_adventure_t;

/* ---- character record, SRAM 0x200+n*0x22, 21 records ---- */
typedef struct {
    /* Stage number minus 1 (map shows value+1: 0 = STAGE 01). 10 stars
     * advance it by one (9f7c); reaching 8 earns the extra route (bit2).
     * Reused as battle-side state mid-battle (set to 8/2 at battle setup
     * 4de5/801b); adventure-map value is stage-1 (00 after battles).
     * u8 stage-1 / code f000:1ee2 (STAGE display), f000:9f7c (carry);
     * screenshot STAGE 01 with 00 / confirmed. */
    uint8_t  stage_minus1;
    /* Star count toward the next stage (10 stars = stage clear, see 9f7c:
     * stars-=10, stage++). Shown raw next to STAGE (03 in the shrine shot).
     * u8 / code f000:1ee2 (display), f000:9f7c (carry); RAM 03 unsaved
     * mid-stage vs saved 00 / confirmed counter, label likely (star icon
     * read from a screenshot). */
    uint8_t  stars;
    /* Four card numbers forming the battle deck (default 1,2,3,4). Values
     * are card ids as listed on the deck screen (4 slots).
     * u8 x4 / code f000:9a88 (defaults), f000:8edf (4-at-0x19f2 display);
     * deck edits change RAM only until a save point / likely. */
    uint8_t  deck[4];
    /* Owned count per card type (15 types; default 0,2,2,2,2,0...). +1 per
     * won card up to 15 (25b3); time-out loses a quarter of each (85ec,
     * keeping >=1 of types 1-4 when the total is < 4). Types 12-14 are
     * special cards used as owned/not-owned flags (8a4c bitmask).
     * u8 x15 / code f000:25b3,85ec,8a4c; RAM-vs-SRAM diff after a battle
     * (count[4] 2->4 unsaved) / likely (type identities unknown). */
    uint8_t  counts[TCC_CARD_TYPES];
    /* Card numbers of the 2-card combo (default 1,1).
     * u8 x2 / code f000:9aa8 (defaults), f000:8edf (2-at-0x1a05) / likely. */
    uint8_t  combo2[2];
    /* Card numbers of the 3-card combo (default 1,1,1).
     * u8 x3 / code f000:8edf (3-at-0x1a07) / likely. */
    uint8_t  combo3[3];
    /* Card numbers of the 4-card combo (default 1,1,1,1).
     * u8 x4 / code f000:8edf (4-at-0x1a0a) / likely. */
    uint8_t  combo4[4];
    /* bit0 = adventure finished with this character (set at ending a18a,
     * clears bit1); bit1 = on the extra route (areas 0x19-0x1d, picks map
     * set 5 at 1cfa); bit2 = extra route earned (set when stage hits 8 at
     * 9fa4; converted to bit1 + area 0x18 at the next stage goal 27a6).
     * bitflags / code f000:a18a,27a6,9c03,9fa4; always 0 in saves / likely
     * (no flag set in any save yet; transitions are code-only). */
    uint8_t  flags;
    /* Map area of the next stage (0x00-0x1d; area/5 = map set 0-5, set 5 =
     * extra route). 0xFF = never played. First set from the ROM table at
     * f000:3d95 (7a31), +1 per stage goal with wrap (9bdf).
     * u8 (FF=never) / diffs FF->05/00/0a = table entries 0/1/2; code
     * f000:7a31,9bdf,1cfa / confirmed. */
    uint8_t  area;
    /* Character level minus 1 (shown as Lv value+1; +1 per stage goal up
     * to 0x62 = Lv 99).
     * u8 level-1 / code f000:1f32 (Lv display), f000:9c23 (+1 cap 0x62);
     * Lv 1 shown with 00 / confirmed. */
    uint8_t  level_minus1;
    /* Check byte over the 0x21 data bytes: (sum+0x32) & 0xff (fresh
     * record 0x4c; JIN-after-start 0x52; third char 0x57).
     * sum8+0x32 / code f000:9a70,9c30,7a31; recomputed on every record of
     * every valid save / confirmed. */
    uint8_t  check;
} tcc_record_t;

/* ---- whole image ---- */
typedef struct {
    uint8_t        unused0[0x100];   /* zero; never read (boot trace) */
    tcc_options_t  options;         /* 0x100-0x103 */
    uint8_t        unused1[0x7c];    /* zero */
    tcc_adventure_t adventure;      /* 0x180-0x19d */
    uint8_t        unused2[0x62];    /* zero */
    tcc_record_t   records[TCC_CHAR_COUNT]; /* 0x200-0x4c9 */
    /* 0x4ca-0x1fff: zero in every save checked (rest of SRAM). */
} tcc_save_t;

#endif
