/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digital Monster Ver. WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Digital Monster Ver. WonderSwan.
 *
 * Cartridge SRAM is 32 KiB. Bytes 0000-6FFF are working memory and stack
 * (wiped to zero at every power-on by d000:0047), so only 7000-76B9 can
 * hold a save, plus unused 76BA-7FFF. The game never touches the console's
 * internal EEPROM. All multi-byte integers are little-endian.
 *
 * Confidence per field: confirmed / likely / guessed (see evidence notes).
 */

#ifndef DMWS_SAVE_H
#define DMWS_SAVE_H

#include <stdint.h>

/* One creature record: 0x43 bytes. Eight records live back to back at
 * save offset 0x7145 (work RAM 0934 + n*0x43). All eight are created
 * identically at a new game (d000:44a4 mode 2); only the two random stats
 * differ between them. */
typedef struct {
    uint16_t state;      /* +00: mode word. 0 after new-game creation; the
                          * create routine defaults it to 8 and modes 0/3/4
                          * set 0x6c. Code d000:44a4. guessed. */
    uint16_t unk02[4];   /* +02: four words, zero at creation. d000:44a4.
                          * guessed. */
    uint16_t word0a;     /* +0A: word, always 1 at creation. d000:44a4.
                          * guessed. */
    uint8_t  unk0c;      /* +0C: zero at creation. d000:44a4. guessed. */
    uint8_t  species;    /* +0D: creature kind number; indexes the 27-byte
                          * rows of the ROM table at b819:0000. New game: 0.
                          * Code d000:44a4. likely. */
    uint8_t  name[8];    /* +0E: up to 8 id bytes copied from species-table
                          * row bytes +3.. (0xFF in the table becomes 0;
                          * copying stops before the 2D 38 terminator).
                          * New game kind 0: 4D 1A 00... Code d000:49df.
                          * likely. */
    uint8_t  marker16;   /* +16: always 0xFF after creation. d000:44a4.
                          * likely. */
    uint8_t  unk17;      /* +17: zero at creation. d000:44a4. guessed. */
    uint8_t  param18;    /* +18: copied from species-table row byte +2
                          * (kind 0: 5). d000:457f. guessed. */
    uint8_t  unk19[2];   /* +19: zero at creation. d000:44a4. guessed. */
    uint8_t  param1b;    /* +1B: copied from species-table row byte +0xF
                          * (kind 0: 5). d000:45d2. guessed. */
    uint8_t  birth_hour; /* +1C: clock hour when the record was made (new
                          * game: 12). Copied from work 0EC9 by d000:45f9.
                          * Diff: 0C in every natural save. confirmed. */
    uint8_t  birth_min;  /* +1D: clock minute when the record was made (new
                          * game: 0). Copied from work 0EC8 by d000:460f.
                          * confirmed. */
    uint8_t  unk1e[3];   /* +1E: zero at creation; +20 is read back (clamped
                          * to 99) by d000:b885. guessed. */
    uint8_t  param21;    /* +21: copied from species-table row byte +0x10
                          * (kind 0: 1). d000:4664. guessed. */
    uint8_t  stat1[3];   /* +22: species-table row byte +0x11 plus a random
                          * 0-15, stored three times (current/max/base of one
                          * stat; kind 0: 24 + rand). d000:468e + RNG
                          * d000:0376. Diff: differs per record. likely. */
    uint8_t  unk25;      /* +25: zero at creation. d000:44a4. guessed. */
    uint8_t  timer26;    /* +26: 25 (0x19) when the kind-class test
                          * f000:452f returns 0, else 180 (0xB4).
                          * Code d000:4710. guessed. */
    uint8_t  unk27[5];   /* +27: zero at creation. d000:44a4. guessed. */
    uint8_t  const2c;    /* +2C: always 59 (0x3B) at creation. d000:47ba.
                          * likely. */
    uint16_t stat2;      /* +2D: species-table row byte +0x15 plus a random
                          * 0-15 (kind 0: 4 + rand). d000:47d1 + RNG.
                          * Diff: differs per record. likely. */
    uint8_t  unk2f[3];   /* +2F: zero at creation (modes 0/3/4 set +2F/+30
                          * to 0x14). d000:44a4. guessed. */
    uint16_t unk32[3];   /* +32: three words, zero at creation. d000:44a4.
                          * guessed. */
    uint8_t  param38;    /* +38: copied from species-table row byte +0x16
                          * (kind 0: 0x14). d000:4881. guessed. */
    uint8_t  kindlist[6];/* +39: kind number again, then five 0xFF (empty)
                          * entries. d000:48a5. guessed. */
    uint8_t  group3f;    /* +3F: group from kind: kind/14 while kind < 0x38,
                          * 4 for kinds 0x38-0x4B, else 5. d000:4903.
                          * likely. */
    uint16_t unk40;      /* +40: word, zero at creation. d000:44a4. guessed. */
    uint8_t  unk42;      /* +42: zero at creation. d000:44a4. guessed. */
} dmws_record; /* 0x43 bytes */

/* Ten 25-byte records at save offset 0x7040 (work 0F03 + n*0x19). */
typedef struct {
    uint8_t  head[10];   /* bytes 0-9: set to 0xFF at a new game. d000:4c80.
                          * confirmed (values), guessed (meaning). */
    uint8_t  mid[9];     /* bytes 10-18: never written; zero only because
                          * power-on wipes work memory. d000:4c80 writes
                          * nothing here. confirmed. */
    uint8_t  tail[6];    /* bytes 19-24: set to 0xFF at a new game.
                          * confirmed (values), guessed (meaning). */
} dmws_record_c; /* 25 bytes */

/* Header part of the save data: 0x142 bytes at save offset 0x7003
 * (work RAM 0EC6-1007). */
typedef struct {
    uint8_t  clk_ticks;  /* ticks 0-74 (75 per game second). f000:1bb1.
                          * Diffs + clock shown on screen. confirmed. */
    uint8_t  clk_sec;    /* seconds 0-59. f000:1bc5. confirmed. */
    uint8_t  clk_min;    /* minutes 0-59. f000:1be2. confirmed. */
    uint8_t  clk_hour;   /* hours 0-23; new game starts at 12. f000:1bf2,
                          * d000:4bd1. confirmed. */
    uint8_t  clk_step;   /* ticks added per clock update (new game: 30);
                          * sets clock speed. f000:1bb1, d000:4c38.
                          * Diff: always 30. likely. */
    uint32_t wins;       /* battle counter A: +1 after a match when the mode
                          * flag at work 15E2 is clear. e000:c247. Shown with
                          * counter B on a record screen (f000:5f1e). Which
                          * of wins/losses it counts is open. likely. */
    uint32_t losses;     /* battle counter B: +1 after a match when the mode
                          * flag at work 15E2 is set. e000:c23b. likely. */
    uint32_t hours;      /* in-game hours elapsed; +1 at each hour rollover.
                          * f000:1c02. Diff 0 -> 1 at 13:00. confirmed. */
    uint8_t  unk0ed7;    /* cleared at new game; no other use found.
                          * d000:4c2e. guessed. */
    uint8_t  flags0ed8;  /* bit flags (tests for 0x1F, bits 0x08/0x10).
                          * d000:4c33, d000:b86f. Diff: always 0. likely. */
    uint8_t  list_a[5];  /* five id bytes, 0xFF = empty; refilled from work
                          * 17DC by e000:0378. likely. */
    uint8_t  list_a_n[5];/* values paired with list A (0-4); with the menu
                          * index they pick the reward-table row (money and
                          * item won). e000:c820, e000:c96a. likely. */
    uint16_t money;      /* money, capped at 60000; battle reward is
                          * (table + rand) * 10. e000:c9c7. Diff: always 0.
                          * likely. */
    uint8_t  list_b[30]; /* thirty item bytes, 0xFF = empty slot; a used
                          * entry is consumed back to 0xFF. e000:c73c.
                          * Diff: all 0xFF. likely. */
    dmws_record_c rec_c[10]; /* ten 25-byte records; meaning unknown.
                              * Diff: unchanged in all saves. guessed. */
    uint8_t  flags[10];  /* collection/event bit flags 0-79, set with OR by
                          * f000:4439, counted by f000:5f1e. Diff: always 0.
                          * likely. */
    uint8_t  flags80;    /* bits 0-1: flags 80-81; bits 2-7: constant 1
                          * (new-game value 0xFC). f000:4439, f000:5f1e.
                          * confirmed. */
} dmws_header; /* 0x142 bytes */

/* Whole save block at SRAM 0x7000 (0x360 bytes). */
typedef struct {
    uint8_t     stx;     /* 0x7000: always 02; loader rejects anything else
                          * (error 1). d000:6713 writes, d000:6854 checks.
                          * confirmed. */
    uint16_t    len;     /* 0x7001: data length, always 0x035A. confirmed. */
    dmws_header hdr;     /* 0x7003: header (0x142 bytes). */
    dmws_record rec[8];  /* 0x7145: eight creature records. */
    uint8_t     etx;     /* 0x735D: always 03 (error 2). confirmed. */
    uint8_t     crc_lo;  /* 0x735E-0x735F: CRC-16/KERMIT over 0x7001-0x735D,
                          * low byte first. d000:051E. Recomputed on every
                          * natural save. confirmed. */
    uint8_t     crc_hi;
} dmws_block; /* 0x360 bytes */

#endif
