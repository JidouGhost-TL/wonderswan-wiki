/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Nazo Ou Pocket, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Nazo Ou Pocket - cartridge EEPROM save image layout.
 * Medium: 16 Kbit serial EEPROM = 2048 bytes = 1024 little-endian 16-bit words.
 * One save, no slots, no checksum; word 0x2A must be 0x0710 or the game
 * treats the save as absent (marker check 4000:bff8, save writer 4000:bf2c).
 * Evidence/confidence per field; see the save map page on the wiki.
 */
#ifndef NAZO_OU_POCKET_SAVE_H
#define NAZO_OU_POCKET_SAVE_H

#include <stdint.h>

/* One quiz genre: questions asked + answered correctly. percent = correct*100/asked
 * (routine 4000:516c; stored copies computed at 4000:7302). confirmed */
typedef struct {
    uint16_t asked;    /* questions asked in this genre (RAM 0x106/0x10A/0x10E/0x112/0x116) */
    uint16_t correct;  /* answered correctly (RAM 0x108/0x10C/0x110/0x114/0x118) */
} __attribute__((packed)) quiz_genre_t;

/* One of 15 question categories: working count + last question picked.
 * Question picker 4000:0370. likely */
typedef struct {
    uint16_t remaining;   /* working count of unasked questions in this category */
    uint16_t last_picked; /* last question number picked in this category */
} __attribute__((packed)) quiz_cat_t;

typedef struct {
    /* ---- words 0x00-0x28: 41 scattered RAM variables (pointer table 4000:bed4) ---- */
    uint16_t hp;            /* +0x00 current life (first number of 生 50/50). confirmed */
    uint16_t hp_max;        /* +0x02 max life; new game sets 50 (4000:6535). confirmed */
    uint16_t map_id;        /* +0x04 current map/room number; start lookup 4000:1d71. likely */
    uint16_t area_id;       /* +0x06 area/scene; low 5 bits index table 4000:51f3 on load. likely */
    uint16_t map_state;     /* +0x08 small map state 0-3 (set 4000:1d8f,2764,397c,399f). guessed */
    uint16_t flags_12a;     /* +0x0A bit flags, per-place masks (test 4000:2738, or 4000:27cb). guessed */
    uint16_t flags_7c4;     /* +0x0C bit flags set during map events (or 4000:1e62). guessed */
    uint16_t flag_130;      /* +0x0E on/off flag (set 4000:1d96,27e5,3998). guessed */
    uint16_t flags_7b2;     /* +0x10 two-bit flags (=3 at 4000:26f5, bits cleared 4000:1e9e/1ea8). guessed */
    uint16_t state_7ac;     /* +0x12 general game state word (~70 code references). guessed */
    uint16_t flags_132;     /* +0x14 bit field (masked/merged 4000:3c96/3c9d). guessed */
    uint16_t count_136;     /* +0x16 counter shown on status page (inc 4000:1e6e, print 4000:468a). likely */
    uint16_t value_138;     /* +0x18 value read by room setup (4000:02be). guessed */
    uint16_t story_flags;   /* +0x1A story event bits 0x0100-0x4000 (or-sites incl 4000:7302). likely */
    uint16_t item_11e;      /* +0x1C item count, +5 at 4000:55e9, used one at a time (4000:2246). likely */
    uint16_t item_120;      /* +0x1E item count, +5 at 4000:55f2, used one at a time (4000:2246). likely */
    uint16_t item_122;      /* +0x20 healing item: use restores life to max (4000:4f40/2246). likely */
    uint16_t item_124;      /* +0x22 item/counter shown on status page (4000:468a). likely */
    uint16_t mask_126;      /* +0x24 bit mask, 0x00FF on new game (4000:6544), bits cleared. likely */
    uint16_t state_7c2;     /* +0x26 state 0/1/2 (set 4000:254c,3967,39a9); picks start table. guessed */
    uint16_t sages_count;   /* +0x28 counter capped at 7 (cmp 4000:1db5/1ecc, inc 4000:1ed4). guessed */
    uint16_t player_x;      /* +0x2A X in pixels; new game 0x280; from object 0x60C. confirmed */
    uint16_t player_y;      /* +0x2C Y in pixels; new game 0x288; from object 0x610. confirmed */
    uint32_t play_time;     /* +0x2E frames (~75.5/s); /4528=min; cap 0x019F0000; shown h:mm. confirmed */
    uint16_t value_75e;     /* +0x32 index/counter used by an event script (inc 4000:cea0). guessed */
    quiz_genre_t quiz_sports;      /* +0x34 スポーツ asked/correct. confirmed */
    quiz_genre_t quiz_arts;        /* +0x38 芸能 asked/correct. confirmed */
    quiz_genre_t quiz_science;     /* +0x3C 科学 asked/correct. confirmed */
    quiz_genre_t quiz_society;     /* +0x40 社会 asked/correct. confirmed */
    quiz_genre_t quiz_lit_hist;    /* +0x44 文学・歴史 asked/correct. confirmed */
    uint16_t percent_sports;    /* +0x48 stored sports % (written 4000:730f-7337). likely */
    uint16_t percent_arts;      /* +0x4A stored arts %. likely */
    uint16_t percent_science;   /* +0x4C stored science %. likely */
    uint16_t percent_society;   /* +0x4E stored society %. likely */
    uint16_t percent_lit_hist;  /* +0x50 stored literature/history %. likely */
    uint16_t unused_52;     /* +0x52 never written, always 0. confirmed */
    uint16_t magic;         /* +0x54 save marker, must be 0x0710 (check 4000:bff8). confirmed */
    uint16_t unused_56[21]; /* +0x56-0x7E never written, always 0. confirmed */
    /* ---- words 0x40-0x108: RAM 0x140-0x2D1, quiz history (kept across new games) ---- */
    quiz_cat_t quiz_cat[15];     /* +0x80 15 categories x 4 bytes. likely */
    uint16_t quiz_bitmaps[165];  /* +0xBC used-question bitmaps, 1 bit per question (set 4000:0453).
                                    word index 0x44 of this array (file 0x190) doubles as the
                                    clear marker 0x0222 (write 4000:c020, read 4000:c036). likely */
    uint16_t quiz_cycle_flags;   /* +0x206 one bit per category, toggled on category reset (xor 4000:03e1). likely */
    uint16_t quiz_cycle_once;    /* +0x208 categories finished once (or 4000:03ed). likely */
    uint16_t quiz_cycle_twice;   /* +0x20A categories finished twice (or 4000:03fc). likely */
    uint16_t questions_seen;     /* +0x20C different questions met, cap 5000 (inc 4000:0468). likely */
    uint16_t clear_flag;         /* +0x20E set to 2 by the special save (4000:c02e/c063). guessed */
    uint16_t value_2d0;          /* +0x210 last word of kept block, no other use found. guessed */
    /* ---- words 0x109-0x3FE: never written, always 0. confirmed ---- */
    uint16_t unused_212[758];    /* +0x212-0x7FC */
    uint16_t test_word;          /* +0x7FE routines 4000:be7c/bead touch it but nothing calls them. guessed */
} __attribute__((packed)) nazo_save_t;

_Static_assert(sizeof(nazo_save_t) == 2048, "save image is 2048 bytes");

#endif
