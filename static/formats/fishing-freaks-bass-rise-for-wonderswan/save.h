/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Fishing Freaks: Bass Rise for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Fishing Freaks: Bass Rise (WonderSwan, Japan) - cartridge SRAM save layout.
 *
 * The 32 KiB SRAM doubles as work RAM. The save record lives at 0x4E5C-0x52AD:
 * one 8-byte signature plus two identical copies (A at 0x4E64, B at 0x5089).
 * Each copy = status byte + 0x223 data bytes + xor8 check byte.
 * Check: status XOR all 0x223 data bytes must equal the stored check byte
 * (writer 4000:efcf seeds with constant 1; checker 4000:eeb8).
 * Offsets below are copy-relative (add 0x4E64 for copy A, 0x5089 for copy B).
 * Confidence per field: CONFIRMED / LIKELY / GUESSED (see evidence). */

#ifndef BASS_RISE_SAVE_H
#define BASS_RISE_SAVE_H

#include <stdint.h>

/* Byte-packed: the 8086 code reads/writes these fields unaligned. */
#if defined(__GNUC__) || defined(__clang__)
#define BASS_PACKED __attribute__((packed))
#else
#define BASS_PACKED
#endif

#define BASS_MAGIC_OFF   0x4E5C
#define BASS_COPY_A_OFF  0x4E64
#define BASS_COPY_B_OFF  0x5089
#define BASS_COPY_STRIDE 0x225
#define BASS_DATA_LEN    0x223

/* One 12-byte catch record (20 in catch_records, 5 in best_catches).
 * Sorted best-first by +2 or +4 depending on mode flags (f000:e145).
 * All records are empty (all zero) in both natural saves, so inner
 * meanings come from the builder 4000:af5d and sort/display code. */
typedef struct {
    uint8_t kind;       /* +0 fish kind/class 1-6+ (low 4 bits used, ea4d). LIKELY */
    uint8_t mode;       /* +1 copy of mode flags at catch time. LIKELY */
    uint16_t size1;     /* +2 size value 1 (u16le); ranking key, summed by f000:de30. LIKELY */
    uint16_t size2;     /* +4 size value 2 (u16le); alternate ranking key. LIKELY */
    uint8_t lure;       /* +6 equipped lure id 0-15 at catch time. LIKELY */
    uint8_t color;      /* +7 equipped lure color 0-7 at catch time. LIKELY */
    uint8_t map;        /* +8 map index 0-4. LIKELY */
    uint8_t day;        /* +9 contest day / random value. LIKELY */
    uint8_t period;     /* +10 time period from hour: 0 morn / 1 midday / 2 evening. LIKELY */
    uint8_t weather;    /* +11 weather 0-2. LIKELY */
} BASS_PACKED bass_record_t; /* 12 bytes */

/* Lure ids 0-15 (names in ROM at file offset 0xCE375):
 * 0 popper, 1 swisher, 2 pencil bait, 3 suspend minnow, 4 floating minnow,
 * 5 deep crank, 6 shallow crank, 7 vibration S, 8 vibration L, 9 spinnerbait,
 * 10 buzzbait, 11 paddle tail, 12 craw, 13 grub, 14 straight worm, 15 stick bait.
 * Color ids 0-7 (names in ROM at file offset 0xA47CF):
 * 0 kinkuro, 1 hot tiger, 2 ayu, 3 oikawa, 4 watermelon, 5 smoke,
 * 6 lime chart, 7 motor oil. */

typedef struct {
    /* --- player name (RAM 4E1E, 11 bytes) --- */
    uint8_t name[10];   /* +0x00 5 SJIS chars; unused pairs are blank 81 51. CONFIRMED */
    uint8_t name_tail;  /* +0x0A always 0x00; end mark 0x0E is written after the
                           last char inside the 10 bytes above. CONFIRMED */
    /* --- tackle box block (RAM 4956, 0x81 bytes) --- */
    uint8_t box_setting;    /* +0x0B always 3 (init 93da); no other refs. GUESSED */
    uint8_t slot_lure[48];  /* +0x0C lure id per slot, 0xFF = empty. CONFIRMED */
    uint8_t slot_color[48]; /* +0x3C color id per slot, 0xFF = empty. CONFIRMED */
    uint8_t owned_colors[16]; /* +0x6C owned-color bitmask per lure (bit i = color i). CONFIRMED */
    uint8_t rod_flags[4];   /* +0x7C tackle availability flags, all 1. LIKELY */
    uint8_t flag_49cb;      /* +0x80 unknown flag; bit0 picks a graphics table (9934). GUESSED */
    uint8_t equipped_rod;   /* +0x81 equipped rod/tackle index (0 = POWER LIGHT). CONFIRMED */
    uint8_t equipped_lure;  /* +0x82 equipped lure id. CONFIRMED */
    uint8_t equipped_color; /* +0x83 equipped lure color. CONFIRMED */
    uint8_t equipped_rig;   /* +0x84 lure rig/option 0-4, 0 = none. LIKELY */
    uint8_t box_cursor_mode;/* +0x85 box screen entry mode (8615). CONFIRMED */
    uint8_t box_cursor_slot;/* +0x86 last selected box slot. CONFIRMED */
    uint8_t box_count;      /* +0x87 add/remove counter: 1 at new game, +1 per add
                               (even overwriting), -1 per removal. CONFIRMED */
    uint8_t pad_49d3[4];    /* +0x88 no code refs, always 0; likely unused. LIKELY */
    /* --- play state block (RAM 49D7, 0x6B bytes) --- */
    uint8_t mode_flags; /* +0x8C bit7 tournament, bit6 lecture, bit5 contest,
                           low 2 bits contest division. CONFIRMED */
    uint8_t contest_day;/* +0x8D contest day index 0-2 (tournament 3-5). CONFIRMED */
    uint8_t contest_wins; /* +0x8E championship bits, one per division (d55b). LIKELY */
    uint8_t contest_busy; /* +0x8F 1 = saved between contest days. CONFIRMED */
    uint8_t flag_49db;  /* +0x90 stuck at 1 (never cleared); gates a 10% bonus (46d6). LIKELY */
    uint8_t day_value;  /* +0x91 contest-day copy (tournament: random 0-3). LIKELY */
    uint8_t start_hour; /* +0x92 outing start hour: 6, 10 or 16. CONFIRMED */
    uint8_t unused_49de;/* +0x93 only zero-writes; unused. LIKELY */
    uint8_t weather;    /* +0x94 weather 0-2 (1 = cloudy, seen on map). LIKELY */
    uint8_t map_point;  /* +0x95 selected map point (9fd8). LIKELY */
    uint8_t map_index;  /* +0x96 map index 0-4 (0 = wild pond; free/lecture fixed 0). LIKELY */
    uint8_t time_slot;  /* +0x97 time slot 0/1/2 (morning/midday/evening). CONFIRMED */
    uint16_t best5_total;   /* +0x98 sum of size1 over the best-5 list (f000:de30). CONFIRMED */
    uint16_t contest_total; /* +0x9A contest cumulative total. LIKELY */
    uint8_t catches;    /* +0x9C catches this outing (b08e increments). CONFIRMED */
    uint16_t tournament_total; /* +0x9D tournament total. LIKELY */
    uint8_t byte_49ea;  /* +0x9F always 0x0E (= text terminator value); role unknown. GUESSED */
    uint8_t byte_49eb;  /* +0xA0 unknown; 0 in both saves. GUESSED */
    uint8_t unused_49ec[9]; /* +0xA1 no code refs, always 0. LIKELY */
    uint16_t score_baseline;/* +0xAA tournament baseline, constant 700. CONFIRMED value */
    uint16_t tournament_cumul; /* +0xAC tournament cumulative total. LIKELY */
    uint8_t unused_49f9;/* +0xAE no code refs, always 0. LIKELY */
    uint16_t standings[10]; /* +0xAF 10-word results/standings buffer. GUESSED */
    uint16_t table20[20];   /* +0xC3 20-word results table. GUESSED */
    uint16_t unused_4a36;   /* +0xEB no code refs, always 0. LIKELY */
    uint16_t tournament_phase; /* +0xED tournament phase (6/5, d892/dabd). LIKELY */
    uint8_t won_flag;   /* +0xEF 1 = contest/tournament won (bb4b/d55b). LIKELY */
    uint8_t unlocked_lure; /* +0xF0 lure idx just unlocked (0xFF = none, bdb7). LIKELY */
    uint8_t unused_4a3c[2]; /* +0xF1 no code refs, always 0. LIKELY */
    uint8_t anim[4];    /* +0xF3 sprite animation timers; transient, no game meaning. CONFIRMED */
    /* --- record lists --- */
    bass_record_t records[20]; /* +0xF7 20 catch records, sorted best first. LIKELY */
    bass_record_t best[5];     /* +0x1E7 5 best catches, same layout. LIKELY */
} BASS_PACKED bass_data_t; /* 0x223 bytes */

typedef struct {
    uint8_t magic[8];   /* 0x4E5C "BASSSAVE". CONFIRMED */
    uint8_t status_a;   /* 0x4E64 1 valid, 0 erased, 2 not loadable. CONFIRMED */
    bass_data_t a;      /* 0x4E65 copy A data. */
    uint8_t xor_a;      /* 0x5088 statusA XOR all copy-A data bytes. CONFIRMED */
    uint8_t status_b;   /* 0x5089 same as status A. CONFIRMED */
    bass_data_t b;      /* 0x508A copy B data (mirror of A). CONFIRMED */
    uint8_t xor_b;      /* 0x52AD statusB XOR all copy-B data bytes. CONFIRMED */
} BASS_PACKED bass_save_t; /* 0x4E5C-0x52AD */

#endif
