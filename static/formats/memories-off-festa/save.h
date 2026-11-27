/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Memories Off Festa, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Save image layout: Memories Off Festa, WonderSwan Color.
 *
 * Medium: cart SRAM, 32 KiB (256 Kbit). Two independent blocks, each stored
 * twice (main + backup) with a 2-byte header (sum8, xor8 of the payload).
 * Writer: script opcode 0x27 mode 10 at f000:2855; loader/checker: mode 11
 * at f000:2874. Internal EEPROM is never touched by the game.
 *
 * RAM mirror: story payload <-> 0x2b10-0x2b14, collection payload <->
 * 0x2b3a-0x2b7d. Save scripts at ROM 0x1c8190 (both blocks), 0x1c8203
 * (collection only); load scripts at 0x1c81c8 (story) and 0x1c821f
 * (collection, with validity scan).
 */
#ifndef MEMOFF_FESTA_SAVE_H
#define MEMOFF_FESTA_SAVE_H

#include <stdint.h>

#define MEMOFF_SRAM_SIZE 32768

/* ---- story block (5 payload bytes + 2 header bytes) ---- */
#define MEMOFF_STORY_ADDR      0x0020  /* main copy header */
#define MEMOFF_STORY_BAK_ADDR  0x0080  /* backup copy header */
#define MEMOFF_STORY_LEN       5

typedef struct {
    uint8_t sum;  /* sum8 of payload (confirmed: f000:2866; sweep 1114/0) */
    uint8_t xor_; /* xor8 of payload (confirmed: f000:2868; sweep 1114/0) */
    uint8_t chapter;
    /* chapter: story chapter to resume at (Continue). 0 = no story.
     * Arcs have 9-12 chapters (arc1: 1-10, arc2: 1-10, arc3: 1-12,
     * arc4/5/7/8: 1-9, arc6: 1-10). Resume dispatch: per-arc switch on
     * RAM 0x2b10 (e.g. ROM 0x1c1da0). Evidence: diff across saves, steps
     * 01->0a; ~80 chapter-start scripts set it then CALL the save-all
     * routine. Confidence: confirmed. */
    uint8_t match_adjust;
    /* match_adjust: loss counter for adaptive story branching. Starts at
     * 10 every route (set beside each chapter-1 script); +1 after each lost
     * card match (match-adjust routine ROM 0x1c82df; a second +1 / a -1 on
     * wins exist but are gated on work bytes 0x2b08/0x2b0a which stay > 0:
     * init 200 at ROM 0x1bdc62/68, decremented during matches). Each route's
     * ending branches on it (< 11 / < 14 / < 17, e.g. ROM 0x1c7b2c), i.e.
     * the epilogue varies with losses. Evidence: code + diff (stays 0x0a,
     * our play won every match). Confidence: likely. */
    uint8_t heroine;
    /* heroine: 1-based heroine number of this story (select position + 1,
     * ROM 0x1c08ad). 2 = Ayaka (verified save; reviewer). Routes:
     * 1->ROM arc at 0x1e3820, 2->0x1c1da0 (Ayaka), 3->0x1cee10,
     * 4->0x1c8f40, 5->0x1d62a0, 6->0x1dc3d0, 7->0x1e90b0, 8->0x1ec6f0
     * (heroine switch ROM 0x1c0598/0x1c08ba). 6 portraits shown on the
     * select screen; heroine 6 confirmed via an extra natural save.
     * Confidence: confirmed (numbering); likely (arc map from switch). */
    uint8_t story_flag;
    /* story_flag: arc-3-only mid-arc marker. Set 0 at arc3 chapter 1
     * (ROM 0x1cee4f), set 1 right after the chapter-3 save (ROM 0x1d0504);
     * tested once (chapter-6 post-match, ROM 0x1d24cb: == 1 jumps into the
     * late chapter-9 script). Always 1 at the test in practice (0 only in
     * chapter 1-3 saves); other arcs never touch it. 0 in all our saves.
     * Confidence: likely (mechanism confirmed, intent inferred). */
    uint8_t last_match_result;
    /* last_match_result: result of the last card match: 1 = won, 0 = lost.
     * Copied from work byte 0x2417 at save time (ROM 0x1c8190), copied back
     * at load (ROM 0x1c81fc). Evidence: diff between saves (00->01 after our first
     * won match). Confidence: confirmed. */
} memoff_story_payload; /* use memoff_block5 below for on-image layout */

/* ---- collection block (68 payload bytes + 2 header bytes) ---- */
#define MEMOFF_COLL_ADDR      0x0100  /* main copy header */
#define MEMOFF_COLL_BAK_ADDR  0x0200  /* backup copy header */
#define MEMOFF_COLL_LEN       68

typedef struct {
    uint8_t sum;          /* sum8 of the 68 payload bytes (confirmed) */
    uint8_t xor_;         /* xor8 of the 68 payload bytes (confirmed) */
    uint8_t heroine_clear[8];
    /* heroine_clear[i]: route of heroine i+1 finished (0/1). Each set to 1
     * by exactly one ending script (ROM 0x1e81ff, 0x1c7b27, 0x1d5bd3,
     * 0x1ce83c, 0x1dbe99, 0x1e0f82, 0x1ec194, 0x1ef612) and flippable by
     * records-menu toggle stanzas (ROM 0x1b83fe..0x1b8459, ^= 1). Loader
     * accepts 0-3 (ROM 0x1c8286) but nothing ever writes 2-3. Evidence:
     * diff between saves (index 1 at Ayaka's ending). Confidence: likely
     * (0/1 semantics confirmed; 2-3 unused). */
    uint8_t yaku_record[27];
    /* yaku_record[i]: hand-collection entry i (0-3, 0 = not earned). Read
     * one by one by two record screens (ROM 0x1c1491.., 0x1bb4d4..) with
     * per-hand text ids; loader rejects > 3 (ROM 0x1c8286); cleared by the
     * erase menu (ROM 0x1c1c9c). No direct writer found in ROM; candidates
     * are the indirect store at ROM 0x1bab0c (writes collection block then
     * saves, but decoded flows target clear flags) or native card-engine
     * code. All 0 in every save (287+ saves incl. 9+ won matches), so wins
     * alone do not record: likely rare/special hands only. Confidence:
     * guessed. */
    uint8_t last_heroine;
    /* last_heroine: heroine picked most recently (same numbering as the
     * story heroine); survives new games. Set from the select cursor
     * (ROM 0x1c0671/0x1c082e) or copied from an in-progress story on
     * Continue (ROM 0x1c0516), then the collection block is saved.
     * Evidence: diff between saves (00->02), another extra save (06). Used by the
     * records-screen dispatch (ROM 0x1c13c0). Confidence: confirmed. */
    uint8_t album_flags[32];
    /* album_flags[i]: album picture i unlocked (0/1). Each set to 1 by one
     * story scene (31 distinct setters; index 15 / SRAM 0x135 has NO
     * setter: index 7 is set by two arcs instead), each immediately
     * followed by a collection-only save. Loader accepts only 0/1
     * (ROM 0x1c82ab). Evidence: diff between saves (index 4). Confidence:
     * likely (index-15 gap noted). */
} memoff_coll_block;

/* ---- whole image ---- */
typedef struct {
    uint8_t  unused0[0x20];    /* 0x0000: never written (confirmed) */
    uint8_t  story_sum;        /* 0x0020 */
    uint8_t  story_xor;        /* 0x0021 */
    uint8_t  story[MEMOFF_STORY_LEN]; /* 0x0022, see memoff_story_payload */
    uint8_t  unused1[0x80 - 0x27];    /* 0x0027: never written */
    uint8_t  story_bak_sum;    /* 0x0080 */
    uint8_t  story_bak_xor;    /* 0x0081 */
    uint8_t  story_bak[MEMOFF_STORY_LEN]; /* 0x0082: backup copy */
    uint8_t  unused2[0x100 - 0x87];  /* 0x0087: never written */
    uint8_t  coll_sum;         /* 0x0100 */
    uint8_t  coll_xor;         /* 0x0101 */
    uint8_t  heroine_clear[8]; /* 0x0102 */
    uint8_t  yaku_record[27];  /* 0x010a */
    uint8_t  last_heroine;     /* 0x0125 */
    uint8_t  album_flags[32];  /* 0x0126 */
    uint8_t  unused3[0x200 - 0x146]; /* 0x0146: never written */
    uint8_t  coll_bak_sum;     /* 0x0200 */
    uint8_t  coll_bak_xor;     /* 0x0201 */
    uint8_t  coll_bak[MEMOFF_COLL_LEN];  /* 0x0202: backup copy */
    uint8_t  unused4[0x1102 - 0x246];    /* 0x0246: never written */
    uint16_t scratch_hand_check;
    /* 0x1102: NOT save data. Card hand-check loop counter (native code
     * f000:1494 writes it every pass; last value 0x1b). Never read back
     * by the game, first appears when the first card game starts (diff
     * between saves). Confidence: confirmed. */
    uint8_t  unused5[MEMOFF_SRAM_SIZE - 0x1104]; /* never written */
} memoff_save;

#endif
