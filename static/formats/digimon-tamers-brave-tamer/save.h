/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digimon Tamers - Brave Tamer, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Digimon Tamers - Brave Tamer: cartridge EEPROM save image.
 * 16Kbit (2KB) serial EEPROM, word access. One save slot.
 * Writer: b000:df4c builds 0x6B2 bytes at RAM 0x3000, b000:ddc3 frames it
 * (02 marker, length, 03 marker, CRC), b000:dd2a writes words that differ.
 * Loader: b000:e159 via b000:de73/b000:dead. All multibyte ints little-endian.
 */
#ifndef BRAVETAMER_SAVE_H
#define BRAVETAMER_SAVE_H
#include <stdint.h>

#define BRAVETAMER_BODY_LEN 0x6AC
#define BRAVETAMER_IMG_LEN  0x6B2
#define BRAVETAMER_MAGIC    "BRAVETAMER_V001"

/* 3 party-follower records; occupancy = active!=0 && id_word!=0. Rest of the
 * 109-byte layout is not decoded (zero in all natural saves). confirmed? no:
 * structure likely, interior guessed. */
typedef struct {
  uint8_t  active;      /* +0x00: nonzero when this follower slot is used (confirmed: cleared at new game b000:c2ac, tested e000:2919/e000:41dc/f000:ce0f) */
  uint8_t  unk_01[11];  /* +0x01..0x0B: unknown (guessed) */
  uint16_t id_word;     /* +0x0C: nonzero when slot is used (likely: partner id? tested for zero at e000:292e/e000:41ea/f000:ce24) */
  uint8_t  unk_0e[91];  /* +0x0E..0x68: unknown; c000:0285 compares words at +0/+4/+0xA/+0xE, bytes +0x10..+0x16, bit3 of +0x1D (guessed) */
} bt_party_record;      /* 109 bytes */

/* 15 records of 65 bytes; no code in the disassembled set reads them except
 * save/load/init. Entirely unknown (guessed). */
typedef struct {
  uint8_t flag0;        /* +0x00: cleared at new game (confirmed: b000:c2ac) */
  uint8_t unk_01[64];   /* +0x01..0x40: unknown (guessed) */
} bt_unknown_record;    /* 65 bytes */

typedef struct {
  /* --- frame --- */
  uint8_t  start_marker;    /* 0x000: always 2; loader rejects anything else (confirmed: b000:ddc3 writes, b000:dead checks) */
  uint16_t body_length;     /* 0x001: always 0x06AC (confirmed) */
  char     magic[16];       /* 0x003: "BRAVETAMER_V001\0" from ROM 9828:000C; loader compares first 15 bytes (confirmed) */
  /* --- RAM 0xCA86 block (0x134 bytes) --- */
  uint16_t unknown_a86;     /* 0x013: zeroed at new game, no users found (guessed) */
  uint16_t unknown_a88;     /* 0x015: zeroed at new game (guessed) */
  uint16_t id_list[51];     /* 0x017: up to 50 owned-entry numbers, 0xFFFF=empty; ids split into 4 kinds by range (likely items/cards; c000:14fa/1504/1548/003f) */
  uint8_t  id_list_count;   /* 0x07D: used entries, max 50 (confirmed: c000:1504/1548) */
  uint16_t unknown_af1[2];  /* 0x07E: zeroed at new game (guessed) */
  uint8_t  unknown_af5[24]; /* 0x082: unknown (guessed) */
  uint8_t  unknown_b0d;     /* 0x09A: zeroed at new game (guessed) */
  uint8_t  unknown_b0e[19]; /* 0x09B: unknown (guessed) */
  uint8_t  player_name[6];  /* 0x0AE: tamer name in game text code, 0xFF-terminated; default from ROM 9825:0006, inserted into dialogue at marker 0xFA by e000:4a8a (confirmed; byte->glyph mapping unknown) */
  uint8_t  unknown_b27[147];/* 0x0B4: unknown; byte 0x28 read by field code e000:2bd2, byte 0x92 set/compared (=8) by title code d000:d4e3 (guessed) */
  /* --- party records, RAM 0xC932 --- */
  bt_party_record party[3]; /* 0x147: one record per party follower (likely) */
  uint8_t  party_follow_flag; /* 0x28E: RAM 0xCA7A; when 0 the followers render as the default type (likely: e000:416f) */
  /* --- unknown records, RAM 0xF2D8 --- */
  bt_unknown_record unk15[15]; /* 0x28F: unknown purpose (guessed) */
  /* --- RAM 0xF9FC block (0x23 bytes) --- */
  uint8_t  block_head16[16];/* 0x65E: 16 bytes from ROM ABD1:0006 (23 23 then zeros); purpose unknown (guessed) */
  uint8_t  menu_mode;       /* 0x66E: 0 = 2-entry menu, nonzero = 7-entry menu (likely: f000:7701/f000:77e2) */
  uint8_t  menu_slots9[9];  /* 0x66F: nine slots, 0xFF=empty (likely: f000:7975) */
  uint8_t  tail_byte;       /* 0x678: unknown (guessed) */
  uint8_t  lookup_key8[8];  /* 0x679: 8-byte key matched against an 8-entry table of stride 26 (likely: f000:7b97) */
  /* --- single fields --- */
  uint8_t  map_id;          /* 0x681: current area number, values 0-14 seen in comparisons (likely: e000:0143) */
  uint8_t  story_progress;  /* 0x682: story counter/state; init 0, advanced by story dispatcher f000:c880 which switches on it (confirmed) */
  uint8_t  event_flags;     /* 0x683: event bits; bits 5-7 tested e000:02f1, masked by scripted save f000:da4b (likely) */
  uint8_t  view_x;          /* 0x684: map view left edge in tiles (likely: e000:0fee, map draw e000:3f5d 28x18) */
  uint8_t  view_y;          /* 0x685: map view top edge in tiles, new game 22 (likely) */
  uint8_t  saved_view_x;    /* 0x686: return-point view X kept by events (likely: e000:1c95) */
  uint8_t  saved_view_y;    /* 0x687: return-point view Y, new game 22 (likely: e000:1c9b) */
  uint8_t  party_x[4];      /* 0x688: X in view of the 4 party characters, leader first (confirmed: code + walk diffs) */
  uint8_t  party_y[4];      /* 0x68C: Y in view of the 4 party characters (confirmed: code + walk diffs) */
  uint8_t  field_mode;      /* 0x690: field state; while set, a once-per-minute countdown runs (likely: b000:4ee3) */
  uint8_t  unknown_f110;    /* 0x691: compared with 9 and 10 by field code (guessed) */
  uint8_t  unknown_f10c;    /* 0x692: read by field code (guessed) */
  uint8_t  flags_5[5];      /* 0x693: flag bytes, cleared with story reset (guessed) */
  uint8_t  flags_7[7];      /* 0x698: flag bytes, one toggled by XOR e000:28c6 (guessed) */
  uint16_t event_flag_word; /* 0x69F: story-script bit flags (confirmed: f000:c880 ORs single bits) */
  uint8_t  timer_seconds;   /* 0x6A1: play-time seconds 0-59, +1 each 75 frames (confirmed: b000:4e98 + diffs) */
  uint16_t timer_minutes;   /* 0x6A2: play-time minutes, cap 300 (confirmed: b000:4ed0 + diffs) */
  uint8_t  padding[11];     /* 0x6A4: zeros (confirmed) */
  uint8_t  end_marker;      /* 0x6AF: always 3 (confirmed: b000:ddc3 writes, b000:dead checks) */
  uint16_t checksum;        /* 0x6B0: CRC-16/KERMIT over 0x001-0x6AF, low byte first (confirmed: b000:1f28; recomputed on 3 natural saves) */
} bt_save_image;            /* 0x6B2 bytes; EEPROM past this is zero (0x700-0x70F cleared after each save by b000:e3f5) */

#endif
