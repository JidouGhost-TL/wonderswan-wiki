/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of X - Card of Fate, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* X - Card of Fate: cartridge EEPROM save image.
 *
 * Medium: cart EEPROM 2 KB (0x400 words), one slot = whole chip.
 * The image is a byte copy of RAM 2000-27ff, written by 5000:8cc5 via the
 * word writer 4000:327e, read at power-on by 5000:8c84 to RAM 3000-37ff.
 * No checksum: validity = signature "C of F X" at 0x7f6 (checked 5000:1e9c
 * against ROM 5000:c269) plus word 0x55AA at 0x7fe (checked 5000:8c84).
 * Link/versus mode (5000:7137 -> 5000:7ebc(1)) rewrites only 202c-27f3.
 */
#ifndef X_CARD_OF_FATE_SAVE_H
#define X_CARD_OF_FATE_SAVE_H

#include <stdint.h>

#define XCOF_CHARS   14   /* playable characters / decks */
#define XCOF_WARDS   23   /* Tokyo wards: 0-11 East, 12-22 West */
#define XCOF_SLOTS   70   /* card slots per deck */
#define XCOF_SIG     "C of F X"
#define XCOF_MARKER  0x55AA

/* One card slot (u16le). Encoding confirmed by deal (b000:2160), sort
 * (b000:4e4f), flag rebuild (4000:dd78) and battle fusion (4000:c469-c49c):
 * bit 15 = slot in use; bits 12-14 = kind 0-5 (fusion attribute, chart at
 * ROM 4c00:0599); bits 8-11 = level 1-10 (dealt 10, profile cards 7; fusion
 * adds levels clamped 1-10); low byte = card number 0-255. */
typedef uint16_t xcof_card_t;
#define XCOF_CARD_USED   0x8000
#define XCOF_CARD_NUM(w) ((w) & 0x00FF)
#define XCOF_CARD_LVL(w) (((w) >> 8) & 0x0F)
#define XCOF_CARD_KIND(w) (((w) >> 12) & 0x07)

/* Ward occupant values (confirmed: deal 5000:3d8a, finish 5000:56f3,
 * battle deck select b000:4ec9 id<14 saved deck else b000:231b random). */
#define XCOF_WARD_FINISHED 0xFF  /* event/battle done */
#define XCOF_WARD_GENERIC0 14    /* generic opponent, random battle deck */
#define XCOF_WARD_GENERIC1 15    /* generic opponent, random battle deck */

typedef struct {
    /* 0x000: scene running at save time (10 = save screen). Loader
     * overwrites it; confirmed via scene dispatch 4000:0000 + diffs. */
    uint8_t scene;
    /* 0x001: scene to resume (4 = map). 5000:7d31 sets scene = this. */
    uint8_t return_scene;
    /* 0x002: map half shown: 0 East, 1 West. Code 5000:3e8e sets
     * (selected_ward > 11); proven by West save (was 0, now 1). */
    uint8_t map_page;
    /* 0x003: cursor row 0-7 in the 8-visible-ward list. Diffs. */
    uint8_t ward_list_row;
    /* 0x004: 0 while playing, 0xFF when no ward left (5000:5702);
     * loader clears it and starts next round. Code-only: likely. */
    uint8_t round_finished;
    /* 0x005: ward under cursor 0-22 (0xFF after final round). Diffs. */
    uint8_t selected_ward;
    /* 0x006: one byte per ward: 0-13 story character (each once),
     * 14/15 generic opponents, 0xFF finished. */
    uint8_t ward_occupant[XCOF_WARDS];
    /* 0x01d: player character 0-13, indexes decks[]. LOAD screen. */
    uint8_t player_character;
    /* 0x01e: maximum life (350 here). b000:2595 loads battle max from it;
     * +10 after a won battle (b000:0410). */
    uint16_t life_max;
    /* 0x020: current life. b000:2595 loads battle current HP from it;
     * refreshed from life_max after a win. Always equal in saves seen. */
    uint16_t life_current;
    /* 0x022: bit n = game completed with character n (bits 0-13).
     * Set 5000:3e1d / test 5000:3df9 via bit helper 4000:0705. */
    uint16_t characters_completed;
    /* 0x024: reserved, always zero (zero in 113 saves; no code references
     * it except the boot zero-fill; carried only by image copies). */
    uint8_t reserved[6];
    /* 0x02a: 16 story-event-seen flags; b000:0000 picks a random unseen
     * event and sets its bit. Save diffs show bits 14 then 2. */
    uint16_t events_seen;
    /* 0x02c: bit n = card number n is in the current character's deck.
     * Rebuilt by 4000:dd78 from the deck; verified equal on 4 saves. */
    uint8_t card_flags[32];
    /* 0x04c: 14 decks x 70 slots, sorted by card number, empties last.
     * Dealt by b000:2160: 48 + 6 profile cards (from console owner data). */
    xcof_card_t decks[XCOF_CHARS][XCOF_SLOTS];
    /* 0x7f4: unused, always zero (not even restored at boot). */
    uint8_t unused[2];
    /* 0x7f6: signature, compared with ROM 5000:c269 at boot. */
    char signature[8];
    /* 0x7fe: valid marker 0x55AA, checked at power-on. */
    uint16_t valid_marker;
} xcof_save_t;

#endif
