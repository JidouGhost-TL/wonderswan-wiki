/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Hunter X Hunter: Greed Island, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Hunter X Hunter: Greed Island - cart SRAM save layout.
 * Medium: 256 Kbit (32 KB) cartridge SRAM. The console's internal EEPROM
 * holds no game data (identical bytes in blank and saved images).
 * Slot copies are verbatim images of game RAM 0x0500-0x0863.
 */
#ifndef HXH_GREEDISLAND_SAVE_H
#define HXH_GREEDISLAND_SAVE_H

#include <stdint.h>

/* One 30-byte character record (13 per save). Offsets are relative to the
 * record start; the array lives at slot payload +0x4E. */
typedef struct {
    uint8_t level;      /* +0x00 LV (status screen prints it, caps at 99;
                           code c000:7132/c000:720f; a real save shows 10,10,22,20,25..).
                           confirmed */
    uint8_t binder;     /* +0x01 card-binder index for this character: the
                           template init (d000:1d44) stores it here, then
                           indexes the binder pointer table 0x41a4 with it
                           and clears/fills that binder. A real save shows chars 0-3 ->
                           binders 0-3, chars 4-12 -> binder 4. likely */
    uint8_t r02;        /* +0x02 template byte, copied by d000:1d44, all zero
                           in both natural saves; no reader found. guessed */
    uint8_t r03;        /* +0x03 template byte, copied by d000:1d44, all zero
                           in both natural saves; no reader found. guessed */
    uint8_t growth;     /* +0x04 experience-curve id: passed with the level to
                           d000:1fa8 (experience needed for next level).
                           likely */
    uint8_t r05;        /* +0x05 template byte, copied by d000:1d44, all zero
                           in both natural saves; no reader found. guessed */
    uint16_t hp;        /* +0x06 HP (status field 3; template 0xFFFF means
                           "compute" via d000:1f48). likely */
    uint16_t hpMax;     /* +0x08 max HP (written together with HP). likely */
    uint16_t ap;        /* +0x0A AP (status field 7; template 0xFFFF computed
                           via d000:1f7c). likely */
    uint16_t apMax;     /* +0x0C max AP. likely */
    uint16_t power;     /* +0x0E Power (level-up adds at c000:7014). likely */
    uint16_t speed;     /* +0x10 Speed (c000:701a). likely */
    uint16_t skill;     /* +0x12 Skill (c000:7020). likely */
    uint16_t luck;      /* +0x14 Luck (c000:7026). likely */
    uint32_t r16;       /* +0x16 four template bytes (d000:1d44 movsb x4), all
                           zero in both natural saves; no reader found.
                           guessed */
    uint16_t exp;       /* +0x1A experience (c000:721b subtracts it from the
                           next-level need; template 0xFFFF becomes 0).
                           likely */
    uint8_t face;       /* +0x1C portrait/sprite id (status screen passes it
                           to d000:161c). likely */
    uint8_t title;      /* +0x1D hunter-title text id (table at 7000:a600);
                           load screen shows it (d000:26ea reads slot+0x6B);
                           0 = Novice Hunter, seen on screen. confirmed */
} HxhChar; /* 30 bytes */

/* One 58-byte card binder (6 per save) at slot payload +0x1D4 + 58*n. */
typedef struct {
    uint8_t designated[13]; /* designated pocket: bit i = card i+1 owned
                               (cards 1-100 fit 13 bytes; d000:1e9a sets
                               bit (id-1) for ids < 101). likely */
    uint8_t free[45];       /* free pocket: 45 card ids (id = table index+1);
                               a real save's binder 3 holds 14 spell ids
                               0x97,0x98,0x99,0x9A,0x9B,0xA1,0xA9,0xAF,0xB1,
                               0xB2,0xB3,0xB4,0xB7,0xBD). likely */
} HxhBinder; /* 58 bytes */

/* The 0x362 game-state bytes of one slot copy (= RAM 0x0500-0x0861). */
typedef struct {
    uint8_t fieldMode;  /* +0x000 field/scene mode 0/1/2 (c000:0000, c000:1790;
                           c000:12ce tests ==2; seen as 2 in a real save). likely */
    uint8_t menuOpen;   /* +0x001 open menu/window id, 0xFF = none (c000:3aa8
                           sets it; seen as 0x0F in a real save). likely */
    uint8_t month;      /* +0x002 calendar month (c000:4532 writes; load
                           screen shows it; seen as 9 = September in a real save). confirmed */
    uint8_t day;        /* +0x003 calendar day (seen as 11 in a real save). confirmed */
    uint32_t flags2;    /* +0x004 flag field 2: bits 0-24 are the world-map
                           places unlocked (map screen c000:4960 skips
                           places whose bit is clear; seen as bits 0,1 in a real save).
                           likely */
    uint8_t location;   /* +0x008 current location (event MOVE op writes it;
                           seen as 9 in a real save). likely */
    uint8_t locationHi; /* +0x009 high byte of the location word. likely */
    uint16_t place;     /* +0x00A world-map place index 0-24 (map screen
                           c000:4960 sets it; load screen shows its name via
                           d000:26ea; seen as 0 = Shiso Tree in a real save). confirmed */
    uint16_t areaEntry; /* +0x00C sub-location / entry id. likely */
    uint16_t playerX;   /* +0x00E player X (copied from RAM 0x2612). likely */
    uint16_t playerY;   /* +0x010 player Y (copied from RAM 0x2614). likely */
    uint8_t facing;     /* +0x012 facing / entry nibble (from 0x2611).
                           likely */
    uint8_t party[3];   /* +0x013 party character ids, 0xFF = empty (load
                           preview d000:2690 copies them as portraits;
                           a real save shows Gon + 2 empty, seen on screen). confirmed */
    uint8_t eventFlags[52]; /* +0x016 event flags, bit i = flag i
                               (COND kind 0 reads bit [0x0516 + i>>3]).
                               likely */
    uint32_t money;     /* +0x04A money in units of 10,000 Jenny, capped at
                           999999 (c000:44ce clamps to 0xF423F; load screen
                           shows 100 as "100万J", seen on screen).
                           confirmed */
    HxhChar chars[13];  /* +0x04E character records. likely */
    HxhBinder binders[6]; /* +0x1D4 card binders. likely */
    uint8_t locationState[50]; /* +0x330 per-location state table (passed as
                                  a pointer to the location handlers
                                  c000:12ce/c000:1790). likely */
} HxhPayload; /* 0x362 bytes */

/* One saved slot copy: payload + checksum (= RAM 0x0500-0x0863). */
typedef struct {
    HxhPayload state;   /* Game state. */
    uint16_t checksum;  /* +0x362 little-endian 16-bit sum of the 0x362
                           payload bytes (writer d000:2086; recomputed OK on
                           4 slot copies across 2 natural saves). An all-zero
                           copy counts as empty. confirmed */
} HxhSlotCopy; /* 0x364 bytes */

/* Whole 32 KB SRAM image. Slot base addresses come from the ROM tables at
 * f000:61b0 (main: 53E2 5746 5AAA 5E0E) and f000:61b8 (backup: 6172 64D6
 * 683A 6B9E), verified in the ROM file. */
typedef struct {
    uint8_t untouched[0x10];   /* 0x0000 never touched (zero everywhere).
                                  likely */
    uint8_t work[0x53D0];      /* 0x0010 scratch: zeroed at power-on when the
                                  signature is good (f000:419b); format fill
                                  word 0x1000. Not save data. confirmed */
    uint8_t lastSaved;  /* 0x53E0 bits 0-1 = FILE number saved last (1-3),
                           bit 7 = AUTO file saved (writer d000:2113-212a;
                           00->01 saving FILE 01, 00->02 saving FILE 02).
                           confirmed */
    uint8_t newGameFlag; /* 0x53E1 OR-ed into eventFlags[0] by new-game setup
                            (d000:1d19); only written by the format fill, so
                            a formatted card holds 0x10 and every new game
                            starts with event flag bit 4 set. likely */
    HxhSlotCopy main[4];   /* 0x53E2 slot 0 = AUTO, 1-3 = FILE 01-03. */
    HxhSlotCopy backup[4]; /* 0x6172 second copies, repaired from/to at boot
                              (f000:4160). confirmed */
    uint8_t tail[0xDE];    /* 0x6F02 fill only. likely */
    char signature[16];    /* 0x6FE0 "HUNTERxHUNTER IV"; mismatch formats the
                              card (f000:417f). confirmed */
    char programVer[8];    /* 0x6FF0 "rom0329-", rewritten every boot.
                              confirmed */
    char layoutVer[8];     /* 0x6FF8 "ram0307-"; mismatch also formats (old
                              text kept at 0x7008). confirmed */
    uint8_t unused[0x1000]; /* 0x7000 never written. likely */
} HxhSram; /* 0x8000 bytes */

#endif
