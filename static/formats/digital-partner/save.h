/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digital Partner, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Digital Partner — cartridge SRAM save layout.
 *
 * Image: raw SRAM bytes. The emulator exposes 32 KiB; the game itself uses
 * offsets up to 0x7859. (The ROM header save-size byte reads 64 Kbit, but
 * the new-game clear covers 0x0000-0x77FF and the save lives at 0x6000, so
 * the real part must be bigger — likely 256 Kbit. Still open.)
 *
 * Three regions matter:
 *  1. char_lists at 0x0010: 11 x 170 x 9-byte FIFO queues, written straight
 *     to SRAM (seg 0x1001), NOT checksummed.
 *  2. save_block at 0x6000: 16-byte magic + 0x146-byte RAM image + u16 sum.
 *  3. album area at 0x7800: second magic + 72 unlock flags, survives new
 *     games, NOT checksummed.
 * Everything else is work RAM (sprites 0x6400, RNG 0x650C, misc 0x7000+)
 * or zero padding.
 *
 * Confidence tags: [confirmed] code + diffs/screenshot agree,
 * [likely] code reads/writes understood, [guessed] single weak hint.
 */

#ifndef DIGITAL_PARTNER_SAVE_H
#define DIGITAL_PARTNER_SAVE_H

#include <stdint.h>

#pragma pack(push, 1)   /* on-cart layout: no padding */


/* One 9-byte character-list entry (SRAM 0x0010 + ch*1530 + n*9). [likely:
 * code 4000:B260/B23A/B30D/BE33/BFCD; all-FF in every observed save] */
typedef struct {
    uint8_t kind;        /* entry type/id; 0xFF = empty slot [likely: BE33] */
    uint8_t payload[7];  /* unknown payload [unknown] */
    uint8_t life;        /* shifts remaining; 0xFF = never expires [likely:
                          * B30D decrements unless FF; BFCD pushes FF] */
} dp_list_entry;         /* 9 bytes */

/* One 19-byte character record (save_block.chars[i], RAM 0x0109+i*0x13). */
typedef struct {
    uint8_t flags;       /* bit0 = waiting group (records 7-11), bit1 = joined,
                          * bit2 = joined-twice: while set, autosave is
                          * skipped (031D); 0xFF = no character [likely:
                          * 0D20/0D75/0FF9/0327] */
    uint8_t char_id;     /* fixed per record: 00 04 08 0C 10 14 18 1D 20 23 26
                          * (ROM table 0D5F) [likely: 0D20, status 1AF3] */
    uint8_t daily_a;     /* 5 each morning, 0 once joined, drifts back toward
                          * 5 while waiting (107C) [likely: 0D75/0FF9/107C] */
    uint8_t points;      /* bonus points: +1..+9 at 26/51/76/102/126/150/176/
                          * 201/226 (0FAE); reset each morning; shown on the
                          * status screen [likely: 0FAE/0D75/1AF3] */
    uint8_t list_count;  /* used entries (0-170) in this char's list; shown on
                          * the status screen [likely: 1055/106A/0F7F/1AF3] */
    uint8_t album_bits;  /* bits 0-2 of records 0-6 unlock album flags via ROM
                          * table 34E9 (3495); kept across days [likely] */
    uint8_t daily_b;     /* reset to 0 each morning; no other use found
                          * [guessed: 0D91 only] */
    uint8_t stat_a;      /* shown on the status screen; reset each morning
                          * [likely: 1AF3/0D75] */
    uint8_t stat_b;      /* shown on the status screen; reset each morning
                          * [likely: 1AF3/0D75] */
    uint8_t order;       /* order/slot 0-10 (ROM table 104A), renumbered on
                          * join, 0xFF = none [likely: 0D20/0FF9] */
    uint8_t init_10;     /* 10 at new game, kept across days; meaning unknown
                          * [guessed: 0D50 only] */
    uint8_t daily_c;     /* reset to 0 each morning; no other use found
                          * [guessed: 0D9A only] */
    uint8_t wait_sec;    /* waiting seconds 0-59 (wraps) for unjoined waiting-
                          * group chars [confirmed: 107C + diffs 00->13->1C->
                          * 2E->32->34 across saves] */
    uint8_t wait_cycle;  /* counts 10->0, one per wait_sec wrap, then back to
                          * 10 [likely: 107C 0x10F2-0x10F7] */
    uint8_t with_sec_a;  /* seconds 0-59 while with the player; on wrap the
                          * with_cd countdown drops by 1 [likely: 107C] */
    uint8_t with_cd;     /* counts down to 0 while with the player [likely] */
    uint8_t with_sec_b;  /* seconds 0-59 while with the player; on wrap the
                          * with_min minutes rise by 1 [likely: 107C] */
    uint16_t with_min;   /* minutes with the player, saturates at 0xFFFF,
                          * reset each morning [likely: 107C/0D75] */
} dp_char;               /* 19 = 0x13 bytes */

/* One item pair: id + count. */
typedef struct {
    uint8_t id;          /* item number; 0xFF = empty slot [likely: 11DB] */
    uint8_t count;       /* 1-99 [likely: 11DB caps at 99, 1215 clears at 0] */
} dp_item;               /* 2 bytes */

/* The checksummed save block (SRAM 0x6000-0x6157, RAM image 0x0100-0x0245). */
typedef struct {
    char magic[16];      /* "-DIGITALPARTNER-" [confirmed: 02DF/0380] */
    uint8_t gender;      /* 0/1; default 1 iff console owner is female
                          * (internal EEPROM via FA00 fn 3), flipped with
                          * left/right [likely: 2027/230A; 0 in all saves] */
    uint8_t name[8];     /* player name in game codes, 0xFF-padded (charset
                          * not decoded) [likely: 221C copies 0DCA] */
    dp_char chars[11];   /* 0x6019, 19 bytes each [see dp_char] */
    uint8_t clock_flags; /* bit0 = clock running, bit7 = day ended (continue
                          * starts a new day at 8:00) [confirmed: 00DF/185E/
                          * 25B0; 00 in all observed saves] */
    uint8_t clock_frames;/* frames left in this second, 75..0 [confirmed] */
    uint8_t clock_secs;  /* seconds left in this minute, 59..0 [confirmed] */
    uint16_t mins_left;  /* minutes left today, 480 at 8:00; 479 = 07:59 on
                          * the clock widget [confirmed: code + screenshots] */
    uint16_t mins_played;/* minutes played today [confirmed: diffs 0->1] */
    uint16_t events;     /* one bit per first-time event [likely: 0F97] */
    uint8_t counter_a;   /* ++ until 20, then record 4 joins waiting group
                          * (F000:7271) [likely; 0 in all saves] */
    uint8_t counter_b;   /* ++ by an event scene (6CC4); past 9, record 5
                          * joins waiting group (F000:7289) [likely; 0 seen] */
    uint8_t option;      /* low 7 bits 0-4 (menu, default 2) + bit7 switch;
                          * consumer maps (v+1)*2 into RAM 05E5 [likely:
                          * 0380/1F54/12CE; 02 in all saves] */
    uint8_t partners[2]; /* record numbers 0-10 with the player, 0xFF = empty
                          * [likely: 5226/107C; FF FF in all saves] */
    dp_item items[11];   /* sorted by id, empties last [likely: 11DB/122E;
                          * all empty in all saves] */
    uint8_t unk_610e[2]; /* FF-filled with items at new game; no use found
                          * [unknown] */
    uint8_t names[10][7];/* recent-names history, most recent first, entries
                          * 0xFF-padded [likely: 9377
                          * prepends+dedups, 8D8C offers as presets; all FF
                          * in every observed save] */
    uint16_t checksum;   /* sum of bytes 0x6000-0x6155 mod 0x10000, LE
                          * [confirmed: writer 0348-035F, checker 0308-0315;
                          * recomputed OK on real saves made by playing] */
} dp_save_block;         /* 0x158 = 344 bytes */

/* Whole-image view (offsets are SRAM addresses). */
typedef struct {
    uint8_t zero_0000[16];            /* 0x0000: zero [guessed] */
    dp_list_entry lists[11][170];     /* 0x0010, 16830 bytes */
    uint8_t zero_41ce[0x6000 - 0x41ce]; /* 0x41CE: zero [guessed] */
    dp_save_block save;               /* 0x6000 */
    uint8_t zero_6158[0x2A8];         /* 0x6158: zero [guessed] */
    uint8_t work_6400[0x10C];         /* 0x6400: sprite/work tables [likely] */
    uint8_t rng[55];                  /* 0x650C-0x6542: RNG state [confirmed:
                                       * 0290 shuffles, 0266 regens] */
    uint8_t rng_extra;                /* 0x6543: frame-counter seed byte, also
                                       * regenned by 0266 [likely] */
    uint16_t rng_pos;                 /* 0x6544: RNG position 1..0x37 [likely] */
    uint8_t work_6546[0x12BA];        /* 0x6546-0x77FF: misc work [guessed] */
    char magic2[16];                  /* 0x7800: "-DIGITALPARTNER-"
                                       * [confirmed: 0421] */
    uint8_t album[72];                /* 0x7810: 1 = unlocked [likely: 3495/
                                       * 2E23/3362; all 0 in all saves] */
    uint16_t unk_7858;                /* 0x7858: zeroed with marker2, no other
                                       * use found [unknown] */
} dp_sram;                            /* 0x785A bytes used of the image */

#pragma pack(pop)

#endif
