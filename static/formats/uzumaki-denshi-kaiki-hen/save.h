/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Uzumaki: Denshi Kaiki Hen, from the JidouGhost-TL ghidra-wonderswan research wiki. */

/* Save format for Uzumaki - Denshi Kaiki Hen (WonderSwan, Japan Rev 4).
 *
 * Medium: cartridge EEPROM, 1 Kbit = 128 bytes = 64 little-endian 16-bit words.
 * The console's internal EEPROM is never touched by this game (byte-identical
 * across every save checked, including power-on with no save).
 *
 * Layout:
 *   word  0x00 : format mark (0xF32D once the game has formatted the chip)
 *   words 0x01-0x0B : the single story save record (magic + state + checksum)
 *   words 0x0C-0x2E : unused, always zero
 *   word  0x2F : best result of the hidden bonus mode
 *   words 0x30-0x3F : "pages read" bitflags, one bit per story page
 *
 * Evidence shorthand in the comments below: "code AAAA:OOOO" = ROM routine,
 * "diff" = bytes compared between two natural saves made by playing.
 */
#ifndef UZUMAKI_SAVE_H
#define UZUMAKI_SAVE_H

#include <stdint.h>

#define UZUMAKI_EEPROM_SIZE   128u
#define UZUMAKI_FORMAT_MARK   0xF32Du
#define UZUMAKI_SAVE_MAGIC0   'U'   /* byte at 0x02 */
#define UZUMAKI_SAVE_MAGIC1   'Z'   /* byte at 0x03 */

/* Words 0x01-0x0A (bytes 0x02-0x15): checksummed story state. */
typedef struct {
    uint8_t  magic[2];      /* 0x02 "UZ": a story save exists. code 4000:5c6f
                               writes it, 4000:5dd2 checks it. confirmed */
    uint16_t page;          /* 0x04 current story page (scene) number; shown in
                               the in-game menu (20 in the verified save).
                               code 4000:5c7d saves it from RAM 0x0643,
                               4000:5d39 loads it. confirmed */
    uint16_t read_pos;      /* 0x06 byte position inside the page's script.
                               code 4000:5c8c saves it from RAM 0x0645;
                               advanced per script byte at 4000:35f9.
                               confirmed */
    uint16_t resume_pos;    /* 0x08 script position of the last "wait for
                               button" line; Continue restarts reading here.
                               code 4000:5c9b saves it from RAM 0x0647, set
                               from read_pos-1 at 4000:376d. confirmed */
    uint8_t  music;         /* 0x0A music track playing (0xFF = none),
                               restarted on Continue. code 4000:5caa saves it
                               from RAM 0x0649; set by script at 4000:3844.
                               likely (0x74 in verified save; exact track list
                               not mapped) */
    uint8_t  text_speed;    /* 0x0B text speed: 0 fast, 1 normal, 2 slow.
                               code 4000:5caf saves it from RAM 0x064a; menu
                               at 4000:2f27 changes it. diff: a save made
                               after choosing fast shows 0 here vs 1.
                               confirmed */
    uint8_t  text_col;      /* 0x0C screen column where the page text starts.
                               code 4000:5cbe saves it from RAM 0x064d; set by
                               script at 4000:3790/38f6. likely */
    uint8_t  text_row;      /* 0x0D screen row where the page text starts.
                               code 4000:5cc3 saves it from RAM 0x064e. diff:
                               later save in the same page shows 0x0f vs 0x0d.
                               likely */
    uint8_t  ambient;       /* 0x0E looping sound effect playing (0 = none),
                               restarted on Continue. code 4000:5cd2 saves it
                               from RAM 0x064b; script sets it at 4000:3b59.
                               likely (0 in every observed save) */
    uint8_t  brightness;    /* 0x0F background brightness: 0 light, 1 dark.
                               code 4000:5cd7 saves it from RAM 0x064c; menu
                               at 4000:2f9d changes it. diff: a save made
                               after choosing dark shows 1 here vs 0.
                               confirmed */
    uint8_t  mark1;         /* 0x10 story branch mark (0/1); later picks page
                               12 or 13. code 4000:5ce6 saves it from RAM
                               0x064f; set at 4000:390b/3916. likely */
    uint8_t  mark2;         /* 0x11 story branch mark (0/1); decides page 29
                               and picks page 43 or 44. code 4000:5ceb saves
                               it from RAM 0x0650. likely */
    uint8_t  mark3;         /* 0x12 story branch mark (0/1); decides page 33
                               and picks page 51 or 52. code 4000:5cfa saves
                               it from RAM 0x0651. likely */
    uint8_t  mark4_spare;   /* 0x13 spare story mark: saved/restored with the
                               others but no scenario command sets or reads
                               it. code 4000:5cff save, 4000:5dad load only.
                               guessed */
    uint8_t  mark5;         /* 0x14 story branch mark (0/1); picks page 86 or
                               89. code 4000:5d0e saves it from RAM 0x0653.
                               likely */
    uint8_t  mark6;         /* 0x15 story branch mark (0/1); picks pages
                               96/97 and 98/99. code 4000:5d13 saves it from
                               RAM 0x0654. likely */
} uzumaki_story_state_t;    /* 20 bytes: words 0x01-0x0A */

/* Whole 128-byte cartridge EEPROM image. Multi-byte integers little-endian. */
typedef struct {
    uint16_t format_mark;   /* 0x00 0xF32D once formatted. code 4000:5b88
                               checks it; if missing the game clears all 64
                               words and writes it. diff: zero before first
                               boot, F32D after. confirmed */
    uzumaki_story_state_t story; /* 0x02 story record (see above). */
    uint16_t checksum;      /* 0x16 16-bit sum (carry dropped) of the ten
                               little-endian words at 0x02-0x15. code
                               4000:5c73 accumulates it while writing,
                               4000:5ddc recomputes it on check. verified by
                               recomputation on every save holding "UZ".
                               confirmed */
    uint8_t  unused[70];    /* 0x18-0x5D never written by any save routine;
                               zero in every save checked. guessed */
    uint16_t bonus_record;  /* 0x5E best result of the hidden bonus mode
                               (title menu ??? option); rewritten when a new
                               result is at least as high. code 4000:5f1c
                               writes it, 4000:4f70 compares RAM 0x0680.
                               likely (0 in every save checked: the mode
                               was never played) */
    uint8_t  pages_read[32];/* 0x60-0x7F one bit per story page: bit n (byte
                               n/8, bit n%8) is set the first time page n is
                               shown. Written immediately while reading, not
                               by the save, and outside the checksum. code
                               4000:5ec1 sets, 4000:5ef5 tests; the menu's
                               page-jump only offers pages already read. diff:
                               bits grow as the story advances.
                               confirmed */
    /* Bit 7 of the byte at 0x71 (page-flag 0x8F) is the "ending reached"
     * flag: set by the scenario at an ending (code 4000:35b3); while set,
     * the title menu enables the ??? option (code 4000:4688). likely
     * (never set in any save checked). */
} uzumaki_eeprom_t;

#endif /* UZUMAKI_SAVE_H */
