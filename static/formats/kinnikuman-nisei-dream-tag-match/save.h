/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kinnikuman Nisei: Dream Tag Match, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image: Kinnikuman II-Sei - Dream Tag Match
 * Medium: 128-byte cart EEPROM (1Kbit); internal EEPROM unused.
 * Only bytes 0004-004b are touched; the rest is never read or written.
 * All multi-byte values are little-endian words (EEPROM is word-addressed).
 */
#ifndef KINNIKUMAN_DM_SAVE_H
#define KINNIKUMAN_DM_SAVE_H

#include <stdint.h>

#define KIN_EEPROM_SIZE 128
#define KIN_SIGNATURE "KINNIKUMAN TAG VERSION 000000001" /* 32 bytes */

/* EEPROM 0024: unlock flags (low byte kept on load; high byte dropped) */
#define KIN_UNLOCK_STORY_CLEAR 0x80 /* story mode cleared (all 13 stages) */
#define KIN_UNLOCK_W0 0x40 /* tag course cleared with player wrestler 0 */
#define KIN_UNLOCK_W1 0x20 /* tag course cleared with player wrestler 1 */
#define KIN_UNLOCK_W2 0x10 /* tag course cleared with player wrestler 2 */
#define KIN_UNLOCK_W3 0x08 /* tag course cleared with player wrestler 3 */
#define KIN_UNLOCK_W4 0x04 /* tag course cleared with player wrestler 4 */
#define KIN_UNLOCK_W5 0x02 /* tag course cleared with player wrestler 5 */
#define KIN_UNLOCK_W6 0x01 /* tag course cleared with player wrestler 6, or 10 link wins */

/* EEPROM 0026: options */
#define KIN_OPT_BONUS    0x01 /* post-story-clear bonus (random) mode, ON/OFF */
#define KIN_OPT_AUTOSAVE 0x02 /* auto save ON (default); OFF freezes progress */

/* EEPROM 0044: continue flags */
#define KIN_CONT_STORY 0x01 /* story mode offers CONTINUE */
#define KIN_CONT_TAG   0x02 /* tag match mode offers CONTINUE */

#pragma pack(push, 1)
typedef struct {
    uint8_t  unused0[4];      /* 0000: never accessed (confirmed: code+diff) */
    char     signature[32];   /* 0004: must equal KIN_SIGNATURE (confirmed) */
    uint8_t  unlocks;         /* 0024: unlock flags, see KIN_UNLOCK_* (confirmed) */
    uint8_t  unlocks_hi;      /* 0025: written, dropped on load (likely) */
    uint8_t  options;         /* 0026: KIN_OPT_* bits (confirmed) */
    uint8_t  options_hi;      /* 0027: unused high byte (likely) */
    uint8_t  story_stage;     /* 0028: story stage to resume at, 0-12 (confirmed) */
    uint8_t  tag_match;       /* 0029: next tag match number, 0-9 (confirmed) */
    uint8_t  tag_len;         /* 002a: tag course length, always 10 (confirmed) */
    uint8_t  tag_var;         /* 002b: tag match modifier, cycles 0-4 (likely) */
    uint8_t  player_w1;       /* 002c: player team wrestler 1 id (likely) */
    uint8_t  player_w2;       /* 002d: player team wrestler 2 id (likely) */
    uint8_t  foe_w1;          /* 002e: current foe team wrestler 1 id (likely) */
    uint8_t  foe_w2;          /* 002f: current foe team wrestler 2 id (likely) */
    uint8_t  beaten[10][2];   /* 0030-0043: beaten foe pairs per match (likely) */
    uint8_t  cont;            /* 0044: continue flags KIN_CONT_* (confirmed) */
    uint8_t  cont_hi;         /* 0045: unused (likely) */
    uint16_t link_wins;       /* 0046: link battle wins, cap 999 (likely) */
    uint16_t link_losses;     /* 0048: link battle losses, cap 999 (likely) */
    uint16_t checksum;        /* 004a: sum16 of 19 words at 0024-0049 (confirmed) */
    uint8_t  unused1[52];     /* 004c-007f: never accessed (confirmed) */
} kin_save_t;
#pragma pack(pop)

#endif /* KINNIKUMAN_DM_SAVE_H */
