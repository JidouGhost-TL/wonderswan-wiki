/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Detective Conan - Yuugure no Oujo (WonderSwan, Japan),
 * from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Detective Conan - Yuugure no Oujo (WonderSwan, Japan).
 * Cartridge SRAM, 32 KiB (bank 0), little-endian. The console's internal
 * EEPROM is never touched. No checksum: boot accepts the save when the
 * signature matches and the own card is not empty (2000:0485).
 *
 * Conventions: u16 glyph ids are game text codes (0x00-0x09 digits,
 * 0x0A-0x59 hiragana, 0x5A-0xA9 katakana, 0xAB 'ー', 0xAC blank,
 * 0xAD-0xC6 latin A-Z, 0x100-0x1CB kanji-ish, 0xCF dash, 0xD0 unknown
 * phone filler, 0xDD male, 0xDE female, 0xE0 blood AB?, 0xFFFF unused).
 */
#ifndef CONAN_YUUGURE_SAVE_H
#define CONAN_YUUGURE_SAVE_H

#include <stdint.h>

/* One 140-byte profile card. Same layout for cast, friend and own cards.
 * Confirmed: writer 2000:AB50, loader 2000:AA7A, text-insert table
 * 2000:1EB0 (12 entries: code -> field offset, count), matcher 2000:35CE. */
typedef struct {
    /* +0x00: FFFF empty (profile) / fresh-from-ROM (cast); FFFE registered;
     * 0000 case started; high byte = 1-based cast card this profile fills
     * (2000:35BA). Confirmed: diff register + case start; 2000:AB7E. */
    uint16_t status;
    uint16_t family_name[5];    /* +0x02: confirmed (register diff + screen) */
    uint16_t given_name[5];     /* +0x0C: confirmed (register diff + screen) */
    /* +0x16: birthday day (tens,ones); one-digit day = (digit,FFFF) for
     * player cards, (blank,digit) on built-in cards; FFFF,FFFF = not entered.
     * Confirmed: splitter 2000:AC86; cast values 1..30. */
    uint16_t birth_day[2];
    uint16_t birth_month[2];    /* +0x1A: same form, 1..12. Confirmed. */
    /* +0x1E: blood type letter glyph (AD=A, AE=B, BB=O, E0=AB?);
     * FFFF = not entered. Likely: writer 2000:ABBA; cast uses only A/B/O/E0. */
    uint16_t blood_type;
    /* +0x20: gender glyph (DD male, DE female); bit 15 set on the own card
     * (slot 20) and preserved on cards that had it. Confirmed: register diff
     * chose male (80DD on screen); 2000:ABC8; loader 2000:AADA. */
    uint16_t gender;
    /* +0x22: phone number, 13 glyphs. Likely: writer 2000:ABEC from edit
     * buffer 0x192E; cast cards show a 3-4-4 pattern with 0xCF separators but
     * the digit glyphs (0x11D/0x184/0x1B0/0xD0) are not identified. */
    uint16_t phone[13];
    uint16_t fav_food[8];       /* +0x3C: confirmed (udon/ramen/curry text) */
    uint16_t fav_celebrity[8];  /* +0x4C: likely (person/band names) */
    uint16_t fav_colour[8];     /* +0x5C: confirmed (moss green/lavender/...) */
    uint16_t fav_sport[8];      /* +0x6C: confirmed (golf/marathon/...) */
    uint16_t nickname[8];       /* +0x7C: likely (diminutives) */
} conan_card_t; /* 0x8C bytes */

/* One 5-byte calendar stamp: year u16le, month, day, stamp id.
 * First word FFFF = free entry (0x0000 = never formatted).
 * Confirmed: writer 2000:D4E1 + natural save (2001-04-08 mark 3 on screen). */
typedef struct __attribute__((packed)) {
    uint16_t year;
    uint8_t month, day, mark;
} conan_mark_t;

/* One 34-byte calendar memo: date + 30 bytes of memo glyphs (encoding
 * presumed same u16 glyph ids, 15 chars; never observed filled).
 * Likely: writer 2000:E334 region, search 2000:E49F. */
typedef struct {
    uint16_t year;
    uint8_t month, day;
    uint8_t text[30];
} conan_memo_t;

typedef struct __attribute__((packed)) {
    /* 0x0000: never written in any save examined; no code reference. Likely unused. */
    uint8_t unused_head[0x0E00];
    /* 0x0E00: 32 cast cards, rebuilt from ROM bank E1 offset 0xD3D4
     * (file 0x21D3D4) by 2000:345E; bodies byte-identical to ROM, status
     * forced FFFF. Bodies overwritten with registered-profile fields where
     * 2000:35EF matches (never observed in saves: only status flips). */
    conan_card_t cast_cards[32];
    /* 0x1F80: 128-byte gap (cast table ends 0x1F80, profiles start 0x2000);
     * zero in every save; never written by 2000:345E (fill/copy end at
     * 0x1F80). Likely unused. */
    uint8_t unused_gap[0x80];
    /* 0x2000: friend slots 0-19 (all empty in every save seen).
     * Likely: same layout (store/load/erase 2000:AB50/AA7A/A8B4). */
    conan_card_t friend_cards[20];
    conan_card_t own_card;      /* 0x2AF0: the player's card. Confirmed. */
    /* 0x2B7C: zero in every save examined; no code reference. Likely unused. */
    uint8_t unused_mid[0x6000 - 0x2B7C];
    /* 0x6000: suspend copy of RAM 0x0100-0x03FF (2000:43FA), restored by
     * 2000:4414 when the marker is valid. Likely (never exercised in saves). */
    uint8_t suspend_snapshot[0x300];
    /* 0x6300: cleared with the snapshot area (2000:4CA9 clears 0x6000-0x636F).
     * Likely unused. */
    uint8_t unused_snap_tail[0x70];
    /* 0x6370: 30 best results (u16le seconds = frames/75) for games 12-41;
     * FFFF = no record; only a higher value replaces (2000:938C).
     * Likely: writer + reader 2000:8CEC; never observed filled. */
    uint16_t best_records[30];
    uint8_t unknown_63ac[4];    /* 0x63AC: zero; no access found. Unknown. */
    /* 0x63B0: 1 on WonderSwan Color, 0 on mono; rewritten every boot from
     * port 0xA0 bit 1 (2000:0111). Confirmed: 0->1 entering Color mode. */
    uint8_t colour_hw_flag;
    /* 0x63B1: 3 scenario flags (0/1) set by the script command 2000:1445
     * (flag index = script byte). Likely (all zero in saves). */
    uint8_t story_flags[3];
    /* 0x63B4: 10 case-file bytes, bit 0 = listed on FILE screen.
     * Confirmed: 0->1 opening case 1, shown as FILE1; list loop 2000:0A3F;
     * cleared by 2000:393F. */
    uint8_t case_files_open[10];
    /* 0x63BE: 2 availability flags for the minigame menus (tested at
     * 2000:8A2C/8AE8/8F64 before listing a game). Likely. */
    uint8_t minigame_flags[2];
    uint8_t unknown_63c0[0x10]; /* 0x63C0: zero; no access found. Unknown. */
    /* 0x63D0: 12 best ranks, 0=A..5=F (5 = none yet); only a lower value
     * replaces (2000:0353); displayed as glyph 0xAD+rank (2000:0A0D:
     * FILE1:F). Confirmed. */
    uint8_t case_ranks[12];
    uint8_t unknown_63dc[4];    /* 0x63DC: zero; no access found. Unknown. */
    /* 0x63E0: ASCII 'WONDERSWANCONAN3' (from ROM 2000:4362, file 0x204362);
     * compared at boot (2000:43B2). Confirmed. */
    char signature[16];
    /* 0x63F0: same signature, written after a suspend (2000:4382); valid =
     * snapshot restored at boot (2000:43E2). Byte 0 zeroed to invalidate
     * (2000:345E/0CAC). Likely (zero in saves; code clear). */
    char suspend_marker[16];
    /* 0x6400: 7x6 stamp grid (rows of 7: ((y-0x18)>>4)*7+((x-0x28)>>4)),
     * cell = stamp id, FF = empty. Guessed purpose (a notebook page that is
     * not the calendar: calendar stamps go to 0x6600, grid untouched);
     * layout confirmed by store/read/clear/draw 2000:CE22/CE62/CEFC/D148. */
    uint8_t stamp_grid[42];
    uint8_t unknown_642a[0x1D6]; /* 0x642A: FF fill; no access. Unknown. */
    conan_mark_t calendar_marks[1024]; /* 0x6600: confirmed. */
    conan_memo_t calendar_memos[32];   /* 0x7A00: likely (never filled). */
    uint8_t unknown_7e40[0x1BD];       /* 0x7E40: FF fill; no access. Unknown. */
    /* 0x7FFD: calendar page last set (year u16le, month u8); read with
     * defaults year 2001 (when FFFF/0/>9999) and month April (2000:DA29),
     * written from the cursor date (2000:DA6E). Likely (FF in saves). */
    uint16_t calendar_year;
    uint8_t calendar_month;
} conan_save_t;

#endif
