/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Trump Collection 2: Bottom-Up Teki Sekai Isshuu no Tabi, from the JidouGhost-TL ghidra-wonderswan research wiki. */

/* Save image: Trump Collection 2 (WonderSwan internal EEPROM, 128 bytes).
 *
 * The console's 1-Kbit internal EEPROM is shared between games through a
 * small slot library (8000:0b70): 7 slots of 6 words at word 6*n (n = 1..7),
 * each holding a 1-word owner key plus 5 data words. Bytes 0x00-0x06 hold
 * one age byte per slot (0 = most recently used); a game with no slot takes
 * the oldest one. This game uses key 0x0017 (maker number) and a game-marker
 * data byte of 2. There is no checksum: the loader (8000:0465) accepts any
 * slot whose key matches and whose marker is 2.
 */
#ifndef TRUMP2_SAVE_H
#define TRUMP2_SAVE_H

#include <stdint.h>

/* On-disk layout is byte-packed (exp sits at an odd offset). */
#if defined(__GNUC__) || defined(__clang__)
#define TR2_PACKED __attribute__((packed))
#else
#define TR2_PACKED
#pragma pack(push, 1)
#endif

/* House rules from the OPTION screen (record byte 1, RAM 00c1). New game: 0x1c. */
#define TR2_RULES_JOKERS_MASK 0x03u /* bits 0-1: Jokers in the deck (0, 1, 2) */
#define TR2_RULES_FORCED_TAKE 0x04u /* bit 2, set = forced take off (なし) */
#define TR2_RULES_JOKER_ALONE 0x08u /* bit 3, set = joker alone cannot be played (NO) */
#define TR2_RULES_WRAP_AK     0x10u /* bit 4, set = A-K wrap-around off (NO) */
#define TR2_RULES_INPUT_STYLE 0x20u /* bit 5: in-match 4-choice input scheme */

/* The 10 data bytes of this game's slot, overlaid on slot.data. */
typedef struct {
    uint8_t marker;  /* confirmed: 2 = this game, 1 = Trump Collection 1;
                        loader rejects other values (code 8000:0435 write,
                        8000:0472 check) */
    uint8_t rules;   /* confirmed bits 0-4 (code 8000:5fe5 toggles +
                        redraw 8000:6077; save diffs isolating each bit);
                        likely bit 5 (code 8000:6169 toggle, 8000:84e9
                        consumer), unknown bits 6-7 (always 0) */
    uint8_t country; /* likely: world-tour country 0-10, 0 = Japan
                        (code 8000:51e0 +1 per 6 levels, 8000:1ae3/3bc4
                        end-of-tour check vs 10, 8000:31a2 shows +1);
                        0 in every save */
    uint32_t exp;    /* confirmed: experience points, u32le, new game 100
                        (diff EXP 100 -> 80 after a lost match; code
                        8000:2d68 copy-back, 8000:3b92 display) */
    uint8_t level;   /* likely: level 0-60, indexes the NEXT EXP table at
                        ROM 8000:1a69 (150..50000; code 8000:1a5e lookup,
                        8000:5113 increment, 8000:3ba2 display);
                        0 in every save */
    uint8_t unused[2]; /* likely unused: no code references RAM 00c8-00c9
                          in the full disassembly sweep; 0 in every image */
} TR2_PACKED tr2_record_t;

typedef struct {
    uint8_t age[7];    /* confirmed: slot ages, 0 = newest; game sets all to 6
                          when all read 0 (code 8000:0d01; diff blank->saved:
                          00 00.. -> 00 06 06 06 06 06 06) */
    uint8_t age_pad;   /* confirmed: rewritten with the age words, unused;
                          0 in every image (code 8000:0d01 reads/writes words
                          0-3 through the caller's buffer) */
    uint8_t reserved[4]; /* confirmed: never touched by the slot code
                            (records start at 0x0c); 0 in every image */
    struct {
        uint16_t key;    /* confirmed: owner key, u16le; this game seeks 0x0017
                            (code 8000:0cd6 scan, 8000:015e/0172 pass 0x17) */
        uint8_t data[10]; /* this game's slot: a tr2_record_t (see above);
                             other slots: raw bytes of other games */
    } TR2_PACKED slots[7]; /* slots[0] is library slot 1 at file offset 0x0c */
    uint8_t owner[32];   /* confirmed: console owner profile, read-only for
                            games (code 8000:0bfa-0c91); identical in every
                            image of this console */
} TR2_PACKED tr2_ieep_t;

#if !defined(__GNUC__) && !defined(__clang__)
#pragma pack(pop)
#endif

#endif
