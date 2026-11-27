/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Inuyasha - Fuuun Emaki, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Inuyasha - Fuuun Emaki.
 *
 * One save block in cartridge SRAM at 0x5000-0x545F (file offset == SRAM
 * address; the .sram image is 32 KiB). No slots. Everything else in SRAM is
 * working memory; the console internal EEPROM (.ieep) is never written.
 *
 * Writer 4000:834d copies live variables to the block and stores the check
 * word; loader 4000:84f8 copies back and verifies. All fields little-endian.
 * Confidence per field: confirmed / likely / guessed.
 */
#ifndef INUYASHA_SAVE_H
#define INUYASHA_SAVE_H

#include <stdint.h>

#define INU_SAVE_ADDR   0x5000u
#define INU_SAVE_LEN    0x0460u          /* 0x5000-0x545F */
#define INU_SRAM_LEN    0x8000u
#define INU_CHECK_SEED  0x17EFu
#define INU_NCHARS      5
#define INU_NENTRIES    20
#define INU_NPOINTS     40

/* Save-type flags (0x5000). Only bits 0x30 are stored or checksummed. */
#define INU_FLAG_STORY  0x10u   /* story save: Continue resumes on chapter map */
#define INU_FLAG_CLEAR  0x20u   /* cleared save: story restarts, unlocks kept */

/* Map-point flags. */
#define INU_PT_PRESENT  0x01u   /* point exists / cursor can select it */
#define INU_PT_DONE     0x10u   /* event finished (choosing it does nothing) */
#define INU_PT_SPECIAL  0x20u   /* special point: runs mode-0xB script (talk/save) */
#define INU_PT_NOEVENT  0x40u   /* created with no event value */

/* Per-character tech-flag masks (routine 4000:5135). */
static const uint16_t INU_TECH_MASK[INU_NCHARS] = { 0x1FF, 0x1F, 0x03, 0x07, 0x0F };

/* One character record in the save block (0x24 bytes; gaps are zero fill). */
typedef struct {
    uint8_t  gap0[4];       /* +00: not saved, zero. confirmed. */
    uint16_t level;         /* +04: character level, 1-30. confirmed:
                             * level-up 4000:5e0e/5eb9 (cap 30, XP table 0x8982),
                             * battle setup 4000:23a2, stat recalc 4000:634b. */
    uint8_t  gap1[8];       /* +06..+0D: not saved (derived scratch, recomputed
                             * from level/table/bonuses by 4000:634b). confirmed. */
    uint16_t xp_to_next;    /* +0E: XP still needed for next level (new game 50).
                             * confirmed: decremented by 5e0e/5eb9, refilled
                             * from ROM table on level-up. */
    uint16_t unk_10;        /* +10: unknown, always 0; no code reads it. guessed. */
    uint16_t equip[4];      /* +12: equipped entry per slot (0-19, 0xFFFF empty).
                             * likely: 4000:7b64 maps slot->entry->counter. */
    uint16_t techniques;    /* +1A: unlocked-move bits (per-char mask above).
                             * likely: ORed by script cmd 4000:2910. */
    uint16_t stat_bonus[4]; /* +1C: bonuses added to fight stats (+1C cap 100).
                             * likely: 4000:23d2/7cc8 add them at battle setup. */
} inu_char_rec;             /* live twin: SRAM 0x6000 + 0x24*k */

/* One chapter-map point in the save block (stride 0x0C). */
typedef struct {
    uint16_t flags;         /* +00: INU_PT_* bits. likely. */
    uint16_t x, y;          /* +02/+04: map position, ROM tile value * 128
                             * (1/16 pixel). likely: 4000:6900-6912. */
    uint16_t event;         /* +06: scene started when chosen; 0 = done.
                             * likely: 4000:7473 runs it as script 60b8. */
    uint16_t sprite;        /* +08: NOT saved data: live sprite handle. Always
                             * 0xFFFF in the image, excluded from the check.
                             * confirmed: writer skips it, loader forces FFFF. */
    uint16_t id;            /* +0A: point id (ROM table key). likely. */
} inu_point_save;           /* live twin: SRAM 0x6870 + 0x0C*k */

/* Whole save block. */
typedef struct {
    uint16_t save_flags;        /* 0x5000: INU_FLAG_* (rest of word always 0).
                                 * confirmed: writer/loader mask 0x30, title
                                 * menu 4000:3cb7/3dba/3e22 unlocks 3rd item. */
    uint16_t entry_flags[2];    /* 0x5002: obtained-entry bits 0-19 + story
                                 * switches (upper bits gate tech unlocks in
                                 * 4000:2910). likely. */
    uint16_t entry_count[INU_NENTRIES]; /* 0x5006: use count per entry, cap
                                 * 0x1000; shown as entry level. likely:
                                 * 4000:713c increments, 4000:7b64 displays. */
    uint16_t return_mode;       /* 0x502E: remembered screen/mode (low byte);
                                 * loader restores it as current mode. likely. */
    uint16_t map_layout;        /* 0x5030: chapter-map layout (ROM table key).
                                 * likely: set by script 4000:269f. */
    uint16_t event_no;          /* 0x5032: pending choice-menu number: with the
                                 * mode it selects the ROM row of destinations
                                 * offered (4000:7284). likely. */
    uint16_t area_no;           /* 0x5034: area/scene number for story branches.
                                 * likely: script cmd 4000:3a6e. */
    uint16_t map_location;      /* 0x5036: map point the party stands on (0-39).
                                 * confirmed: d-pad 4000:748a-74bd, diff. */
    uint16_t console_byte;      /* 0x5038: first byte of a 10-byte console-memory
                                 * block read at new game; NOT checksummed and
                                 * never read back. guessed (likely unused). */
    uint16_t checksum;          /* 0x503A: sum of saved words + 0x17EF mod 2^16.
                                 * confirmed: writer 4000:84ef, loader check
                                 * 4000:869c; proven on 155/155 saves. */
    uint8_t  reserved1[0xC4];   /* 0x503C-0x50FF: never written, zero. */
    inu_char_rec chars[INU_NCHARS]; /* 0x5100-0x51B3. */
    uint8_t  reserved2[0xCC];   /* 0x51B4-0x527F: never written, zero. */
    inu_point_save points[INU_NPOINTS]; /* 0x5280-0x545F: 40 map points. */
} inu_save_block;

#endif /* INUYASHA_SAVE_H */
