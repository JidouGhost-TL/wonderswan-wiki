/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kakutou Ryouri Densetsu Bistro Recipe - Wonder Battle Hen, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Kakutou Ryouri Densetsu Bistro Recipe - Wonder Battle Hen (WonderSwan).
 * One 2 KB slot in cartridge SRAM at 0x0000-0x07FF; the game plays on a working
 * copy with the same layout at SRAM 0x0800-0x0FFF. All multi-byte values
 * little-endian. Text uses the game's own 1-byte kana code (see decode table
 * in parse_save.py): hiragana gojuon 0x01-0x2E, katakana gojuon
 * 0x38-0x65, small kana 0x2F-0x37/0x66-0x6E, voiced 0x6F-0x96, pa-row
 * 0x98-0xA1, 0xC7 = prolonged mark, 0xFF/0x00 = end. Confidence per field:
 * confirmed / likely / guessed. Evidence: code addresses are ROM CS:IP. */
#ifndef BISTRO_RECIPE_SAVE_H
#define BISTRO_RECIPE_SAVE_H

#include <stdint.h>

/* Other map character, packed from a sprite slot at save time. confirmed
 * layout (writer 4000:BE92 words +0x0A/+0x0C/+0x0E/+0x14 of slots 0x0E58+n*0x18;
 * restored by 4000:BF0B), likely meaning. */
typedef struct {
    uint16_t x;      /* position across the map, pixels */
    uint16_t y;      /* position down the map, pixels */
    uint16_t pose;   /* facing/animation value */
    uint16_t state;  /* sprite state word (+0x14) */
} map_character_t; /* 8 bytes */

/* One held item kind. confirmed (lister 4000:06F7 scans 0x28 entries, skips
 * count==0; id is a 1-based index into the ROM name table at B000:8A38
 * (file 0xA8A38): 15=tamago, 53=kome, 62=ketchup, 67=shio in this save). */
typedef struct {
    uint8_t id;      /* item number, 1-based ROM name index; 0 = entry empty */
    uint8_t count;   /* how many held, up to 4 */
} item_entry_t; /* 2 bytes */

/* One Foodon (cooking monster) record. confirmed container (join routine
 * 4000:9762: kind==0 means empty, copies 0x20 bytes into first free slot). */
typedef struct {
    uint8_t  cook[8];     /* +0x00 cook name (player name, 0xFF-padded). confirmed:
                             written from the name buffer, shown as ryourinin */
    uint16_t id_number;   /* +0x08 copy of save id_number. likely (4000:0198) */
    uint8_t  name[6];     /* +0x0A Foodon name, game text code. confirmed
                             (status screen: omuressaa, chaaman) */
    uint8_t  kind;        /* +0x10 kind number; 0 = record empty. likely
                             (tested by 4000:9762 join scan, 5000:80A4 counter) */
    uint8_t  unk_11;      /* +0x11 unknown. guessed (0 in this save) */
    uint16_t fp;          /* +0x12 FP. likely (60 = FP 60 on status screen) */
    uint8_t  moves[3];    /* +0x14 move ids, 1-based ROM move-name index, 0 = none.
                             likely (id 6 = 6th name hunwarinage, shown with 2
                             empty rows on the move list screen) */
    uint8_t  evade;       /* +0x17 kai stat. likely (43 on status screen) */
    uint8_t  luck;        /* +0x18 un stat. likely (51) */
    uint8_t  defence;     /* +0x19 bou stat. likely (22) */
    uint8_t  level;       /* +0x1A level. likely (LV 1) */
    uint8_t  unk_1b[5];   /* +0x1B unknown, probably experience/flavour.
                             guessed (differs per record) */
} foodon_t; /* 0x20 bytes */

typedef struct {
    /* ---- event flags ---------------------------------------------- */
    uint8_t event_flags[0xC0]; /* 0x000: story/event bits, flag n = bit n%8 of
        byte n/8. likely extent (mechanism confirmed: set/clear/test routine
        4000:08C4 live / 4000:08B0 saved; title tests flag 0x1D1 in the slot) */
    /* ---- play time ------------------------------------------------- */
    uint8_t ticks;     /* 0x0C0: 1/76 s, 0-75. confirmed (4000:01AB) */
    uint8_t seconds;   /* 0x0C1: 0-59. confirmed (load box 00:02:06) */
    uint8_t minutes;   /* 0x0C2: 0-59. confirmed */
    uint8_t hours;     /* 0x0C3: caps at 99. confirmed */
    uint8_t res_0c4[8];/* 0x0C4: unknown, always 0, no code refs. guessed */
    /* ---- map and position ------------------------------------------ */
    uint16_t map;      /* 0x0CC: map number (0x1B here). confirmed (packed by
        4000:BEBC from RAM 0594, restored 5000:7E8A, place name on load box) */
    uint16_t player_x; /* 0x0CE: pixels, sprite X + 4. confirmed */
    uint16_t player_y; /* 0x0D0: pixels, sprite Y + 8. confirmed */
    uint16_t player_pose; /* 0x0D2: facing/animation. likely */
    map_character_t map_chars[15]; /* 0x0D4: other characters. likely */
    uint8_t res_14c[8];/* 0x14C: unknown, always 0, no code refs. guessed */
    /* ---- player ----------------------------------------------------- */
    uint8_t name[6];   /* 0x154: player name, game text. confirmed (load box) */
    uint8_t unk_15a;   /* 0x15A: map-setup selector from a ROM table. likely
        (picked at 4000:0F65, read as table index at 4000:B711/B7C4) */
    uint8_t item_kinds;/* 0x15B: distinct items held, max 40. likely */
    item_entry_t items[40]; /* 0x15C: item list. confirmed layout+ids */
    uint8_t blank_cards; /* 0x1AC: blank cards. confirmed (menu shows 5) */
    uint8_t foodon_count;/* 0x1AD: party size. confirmed (load box shows 2) */
    uint16_t money;    /* 0x1AE: cash, max 9999. confirmed (event add/cap/
        subtract commands 4000:0BB0/0BD7; field menu shows it) */
    uint16_t id_number;/* 0x1B0: per-game number. likely (4000:0190) */
    uint8_t collection[50]; /* 0x1B2: sorted entry list, 0 = empty. guessed
        meaning (added by 4000:1147, listed by 4000:0749) */
    uint8_t res_1e4[8];/* 0x1E4: unknown, battle-compare refs. guessed */
    /* ---- Foodon ------------------------------------------------------ */
    foodon_t party[15];  /* 0x1EC: party records. confirmed */
    foodon_t kept[25];   /* 0x3CC: stored records, same layout. likely
                            (counted by 5000:8096, shown in brackets) */
    /* ---- protection --------------------------------------------------- */
    uint16_t format_mark[0x89]; /* 0x6EC: words 0..0x88. confirmed
        (written 4000:07D4, checked 4000:078B; rejects blank memory) */
    uint16_t checksum; /* 0x7FE: 16-bit sum of words 0x000-0x7FD. confirmed
        (computed 4000:07E6, checked 4000:076F) */
} bistro_save_t; /* 0x800 bytes; static assert below */

typedef char bistro_save_size_check[(sizeof(bistro_save_t) == 0x800) ? 1 : -1];

#endif
