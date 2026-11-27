/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Terrors, from the JidouGhost-TL ghidra-wonderswan
 * research wiki.
 */
/* Terrors - WonderSwan cartridge SRAM save format (32 KiB).
 * 6 mirrored copies of a 0x14de-byte image + 0x2cc zero tail.
 * All multi-byte integers are little-endian u16.
 * See the save map page on the wiki for the public field table, the save map page on the wiki for evidence.
 */
#ifndef TERRORS_SAVE_H
#define TERRORS_SAVE_H

#include <stdint.h>

#define TERRORS_SRAM_SIZE   0x8000u
#define TERRORS_COPY_SIZE   0x14deu
#define TERRORS_NUM_COPIES  6
#define TERRORS_NUM_BOOKS   3
#define TERRORS_NUM_CHAPTERS 6
#define TERRORS_BOOK_SIZE   0x6f2u
#define TERRORS_PAGE_SIZE   0x126u
#define TERRORS_MAGIC       0x0114u

/* File header: 8 bytes at image+0x0000. */
/* RAM mirror: 0x0a66 (4 words). Written by 4000:76fd mode 1, sums by 4000:7795. */
typedef struct {
    /* Format mark 0x0114. Boot (4000:7828) wipes any copy without it.
     * Evidence: code 4000:7828/783c; blank-vs-formatted diff. Confirmed. */
    uint16_t magic;
    /* Last open record book 0-2; boot cursor starts here (4000:010c/759b, reset 0329-033f).
     * Player can pick books 0-2 at title (reset 01a3-027d). Always 0 in saves seen.
     * Evidence: code 4000:08e1/759b/010c; value 0 in natural save. Likely. */
    uint16_t last_book;
    /* Last open chapter 0-5; the record book opens on this chapter at power-on.
     * Natural save value 1 = chapter 2 (verified: book opens on later chapter
     * with arrows both sides; blank opens on chapter 1 with only right arrow).
     * Evidence: code 4000:08e9/759b, boot read 4000:79ea; blank-vs-story diff 0->1. Confirmed. */
    uint16_t last_chapter;
    /* Checksum: 16-bit sum of the 3 words above. Checked by 4000:79b8.
     * Natural save: 0x0114+0+1=0x0115 in all six copies.
     * Evidence: code 4000:7795/79b8; recomputed over 136 saves. Confirmed. */
    uint16_t header_sum;
} TerrorsHeader;

/* Book header: 14 bytes at image+0x0008+b*0x6f2. */
/* RAM mirror: 0x0a6e (7 words). Written by 4000:76fd mode 2. */
typedef struct {
    /* Per-chapter result values for chapters 1-5 (index 0-4): stored from the
     * story script at chapter end (4000:1c80 writes 0x0a0c[chapter], packed by
     * 4000:74e8 via 4000:3338). Nonzero = finished; value likely = ending reached.
     * Always zero in saves seen (no chapter finished in any save checked).
     * Evidence: code 4000:1c80/74e8/7504. Likely. */
    uint16_t chapter_results[5];
    /* 1 when all five chapter_results are nonzero (4000:1dfb checks via 4000:75e9,
     * sets via 4000:7610, then saves book header). Unlocks chapter 6 (index 5):
     * max chapter becomes 5 instead of 4 (reset 039f-03c5). Never set in saves seen.
     * Evidence: code 4000:1dfb/75e9/7610. Likely. */
    uint16_t all_chapters_done;
    /* Checksum: 16-bit sum of the 6 words above. Checked by 4000:7926.
     * Evidence: code 4000:7795/7926; recomputed over 136 saves. Confirmed. */
    uint16_t book_header_sum;
} TerrorsBookHeader;

/* Chapter page: 0x126 bytes at book+0x0e+c*0x126 (c=0..5, chapters 1-6).
 * Chapter 6 (index 5) is the final chapter, unlocked after all others (4000:1dfb).
 * RAM mirror: 0x0a7c (0x93 words). Written by 4000:76fd mode 4.
 * Seven blocks, each followed by its 16-bit word-sum (table 4000:728f/7297/72a5,
 * computed 4000:7795, checked 4000:786a). Offsets below are page-relative. */
typedef struct {
    /* --- Block 1: 6 words at +0x00, sum at +0x0c --- */
    /* Times this chapter was started from the beginning. +1 at new story
     * (4000:754a count 0 from 4000:1425; wraps 0xffff->0x100).
     * Natural save book0/ch2: 0->1 at story start.
     * Evidence: code 4000:754a/1425; blank-vs-story diff. Confirmed. */
    uint16_t times_started;
    /* Times this chapter was played to its end (4000:754a count 1 from 4000:1c80).
     * Zero in all saves seen. Decides new-game vs replay prompt when not in progress
     * (4000:dc7b reads via 4000:756c).
     * Evidence: code 4000:754a/1c80/dc7b/756c. Likely. */
    uint16_t times_finished;
    /* 1 while a story is under way (bookmark resumable), 0 after chapter end.
     * Set to 1 at start (4000:1425), 0 at end (4000:1c80) via 4000:7581.
     * Book screen (4000:dc7b) shows resume if 1, else new-game prompt.
     * Natural save: 0->1 at story start; verified save shows no new-game prompt.
     * Evidence: code 4000:7581/1425/1c80/dc7b; blank-vs-story diff. Confirmed. */
    uint16_t in_progress;
    /* Copy of story-state word RAM 0x0a5e (set to 2 at chapter start in 4000:1425),
     * packed by 4000:738b via 4000:32de. Meaning unknown (game-logic state).
     * Natural save: 0->2 at story start.
     * Evidence: code 4000:738b/73ad/32de; blank-vs-story diff. Guessed. */
    uint16_t story_mode_a;
    /* Copy of story-state word RAM 0x0a60 (set to 0 at chapter start),
     * packed the same way. Meaning unknown. Always 0 in saves seen.
     * Evidence: code 4000:738b/73ad/32de. Guessed. */
    uint16_t story_mode_b;
    /* Supposed to hold RAM 0x09e2 (set to 3 at chapter start), but the pack
     * routine 4000:738b reads scratch 0x0c9c while caller 4000:32de puts the
     * value in 0x0c98, so it stores stale scratch (normally 0). Unpack (73ad)
     * loads correctly to 0x09e2. Always 0 in saves seen.
     * Evidence: code 4000:738b vs 4000:32de mismatch. Likely. */
    uint16_t story_mode_c;
    /* Checksum: sum of the 6 words above. Natural save ch2: 1+0+1+2+0+0=4.
     * Evidence: code 4000:7795/786a; recomputed. Confirmed. */
    uint16_t block1_sum;
    /* --- Block 2: 14 words at +0x0e, sum at +0x2a --- */
    /* Screen state at the bookmark (12 words from RAM 0x0a2c-0x0a43 via 4000:3522):
     * background, picture layers, music; restored on resume (4000:3cab).
     * Changes as scenes advance (later story saves show 3 distinct values).
     * Sub-word meanings unknown. Evidence: code 4000:3522/3cab/3ba1/21f6; story diffs. Likely. */
    uint16_t scene_display[12];
    /* Scene number at the bookmark (from RAM 0x0a50 via 4000:3338/7520).
     * Resume uses it as index into scene_table (4000:3a62 via 4000:345c).
     * Always 0 in saves seen (single-scene chapter so far).
     * Evidence: code 4000:7520/7535/3338/3a62. Likely. */
    uint16_t scene_number;
    /* Position in the story script at the bookmark (from RAM 0x0a54).
     * Goes 0,1,2,3,4,5,6,7 across later story saves; resume seeks script to it.
     * Evidence: code 4000:7520/7535/3338/3a62; story diffs. Confirmed. */
    uint16_t story_position;
    /* Checksum: sum of the 14 words above.
     * Evidence: code 4000:7795/786a; recomputed. Confirmed. */
    uint16_t block2_sum;
    /* --- Block 3: 8 words at +0x2c, sum at +0x3c --- */
    /* Eight story variables of the current run (from RAM 0x09f6-0x0a05 via
     * 4000:3338/7478), cleared at chapter start (4000:1425). Always zero seen.
     * Evidence: code 4000:7478/7494/3338/1425. Guessed. */
    uint16_t run_values[8];
    /* Checksum: sum of the 8 words above. Evidence: code; recomputed. Confirmed. */
    uint16_t block3_sum;
    /* --- Block 4: 16 words (32 bytes, 256 flags) at +0x3e, sum at +0x5e --- */
    /* 256 story flags, bit n = byte[n/8] bit (n%8). Set/tested by story script
     * (4000:73ca set, 4000:73ea test via 4000:34a0). Natural save: bit 0 set
     * at story start, never cleared. Evidence: code; blank-vs-story diff. Confirmed. */
    uint8_t story_flags[32];
    /* Checksum: sum of the 16 words above (natural save = 1).
     * Evidence: code; recomputed. Confirmed. */
    uint16_t block4_sum;
    /* --- Block 5: 16 words at +0x60, sum at +0x80 --- */
    /* 256 flags kept across plays: at chapter end, run_flags are ORed here
     * (4000:7624 from 4000:1c80). Likely records branches/endings seen.
     * Zero in all saves seen. Evidence: code 4000:7624/1c80. Likely. */
    uint8_t seen_flags[32];
    /* Checksum: sum of the 16 words above. Evidence: code; recomputed. Confirmed. */
    uint16_t block5_sum;
    /* --- Block 6: 16 words at +0x82, sum at +0xa2 --- */
    /* 256 flags for the current run (4000:740c set, 4000:742c test via 4000:34e0),
     * cleared at chapter start (4000:7648 from 4000:1425), merged to seen_flags
     * at chapter end. Zero in saves seen. Evidence: code. Likely. */
    uint8_t run_flags[32];
    /* Checksum: sum of the 16 words above. Evidence: code; recomputed. Confirmed. */
    uint16_t block6_sum;
    /* --- Block 7: 64 words (128 bytes) at +0xa4, sum at +0x124 --- */
    /* 128 one-byte scene values, indexed by scene_number (4000:744e write with
     * value from RAM 0x09da, 4000:7463 read, via 4000:345c script command).
     * Zero in saves seen. Evidence: code. Likely. */
    uint8_t scene_table[128];
    /* Checksum: sum of the 64 words above. Evidence: code; recomputed. Confirmed. */
    uint16_t block7_sum;
} TerrorsChapterPage;

/* One record book: 0x6f2 bytes. */
typedef struct {
    TerrorsBookHeader header;              /* +0x00, 14 bytes. Confirmed. */
    TerrorsChapterPage chapters[6];        /* +0x0e, 6x0x126. Confirmed. */
} TerrorsBook;

/* One full image: 0x14de bytes. Stored six times. */
typedef struct {
    TerrorsHeader header;                  /* +0x0000, 8 bytes. Confirmed. */
    TerrorsBook books[3];                  /* +0x0008, 3x0x6f2. Confirmed. */
} TerrorsImage;

/* Whole cartridge SRAM: 32 KiB.
 * Copies 1-5 are always identical and checksummed; copy 0 also carries
 * sound-driver corruption (see below) that breaks 7 block sums in 3 pages,
 * so the loader falls back to copy 1 (4000:79b8/7926/786a pick first good).
 * Writer 4000:76fd stores the same data to all six copies (step 0x14de).
 */
typedef struct {
    TerrorsImage copies[6];                /* 0x0000 + n*0x14de, n=0..5. Confirmed. */
    /* 0x7d34-0x7fff (0x2cc): always zero. Evidence: 136 saves scanned. Confirmed. */
    uint8_t unused[0x2cc];
} TerrorsSram;

/* Copy-0-only corruption (NOT save data; overlaps the structs above):
 * - 0x0420-0x043f, 0x0460-0x047f, 0x04a0-0x04bf: silence wave pattern 0x88
 *   (sound handler 4000:54cb writes ES:[0x420/460/4a0...] without setting ES;
 *   when it preempts the save writer with ES=0x1000, bytes land in SRAM copy 0).
 *   Falls in book0/ch4 tail + book0/ch5 head (run_flags/scene_table/counters).
 * - 0x0ba8, 0x0baa: channel states = 3 (4000:54cb: 55a5/57fa).
 * - 0x0bdc-0x0bde: sound counter (4000:54cb sets 1/0x0f; 4000:0f40/1139 DECs
 *   0x0bdc; observed decrementing 0xffc0->0xff3b, 0x0bde=0x0f).
 *   Falls in book1/ch5 head (counters/run_values-sum/story_flags).
 * Corrupts 7 block sums (book0/ch4 blk5-6, book0/ch5 blk0-1, book1/ch5 blk0,2,3)
 * in copy 0 of 86 saves with sound on; copies 1-5 unaffected (higher offsets).
 * Zeroing these bytes makes copy 0 fully checksummed. Loader falls back to copy 1.
 * Note: 4000:512f writes different tables (0x400/440/480) from the main loop
 * with ES=0 and never lands in SRAM (no diffs there in 136 saves).
 * Evidence: code 4000:54cb/0f40/1139 + copy0-vs-copy1 diffs + values. Confirmed.
 */

#endif
