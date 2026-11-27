/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Uzumaki: Noroi Simulation, from the JidouGhost-TL ghidra-wonderswan research wiki. */

/* Uzumaki - Noroi Simulation: cartridge EEPROM save layout.
 * Medium: 2 KB serial EEPROM (1024 words, chip type 5 = 16 Kbit).
 * All multi-byte integers are little-endian. Evidence/confidence per field
 * in the save map page on the wiki; checksum algorithm in the save map page on the wiki.
 */
#ifndef UZUMAKI_NOROI_SAVE_H
#define UZUMAKI_NOROI_SAVE_H

#include <stdint.h>

#define UZ_SAVE_SIZE        2048u   /* cart EEPROM image size in bytes */
#define UZ_FORMAT_MARK      0x52F6u /* expected word at offset 0x0000 (confirmed) */
#define UZ_ERASE_MARK       0x52F7u /* transient mark written by erase-all (confirmed) */
#define UZ_SLOT_COUNT       3u
#define UZ_SLOT_LEN         0xDAu   /* 218 bytes = 109 words per slot (confirmed) */
#define UZ_SLOT_STRIDE      0x200u  /* slot n (0-based) lives at (n+1)*0x200 (confirmed) */
#define UZ_SNAIL_OFF        0x0004u /* snail-raising record offset (confirmed) */
#define UZ_SNAIL_LEN        0x2Eu   /* 46 bytes = 23 words (confirmed) */

/* One story-mode save slot: a verbatim copy of RAM 04e1-05ba (confirmed). */
typedef struct {
    uint8_t  mark[2];            /* +00 "UZ"; slot without it reads as empty (confirmed) */
    uint16_t checksum;           /* +02 sum16 of all 109 slot words with this word as 0 (confirmed) */
    uint8_t  scenario;           /* +04 scenario counted from 0 (0 = scenario 1); 6 = finished (confirmed) */
    uint8_t  location;           /* +05 town-map location id (0=Tonbo Pond, 8=Kurouzu Hospital,
                                    13=Kurouzu Station) (confirmed) */
    uint8_t  scenario_step;      /* +06 event step inside the scenario (likely) */
    uint8_t  unk_07;             /* +07 reset at new game; exact meaning unknown (guessed) */
    uint8_t  lives;              /* +08 remaining lives shown as icons; 0 = game over (confirmed) */
    uint8_t  gauge[14];          /* +09 per-location gauge 0-100; 100 triggers an event (likely) */
    uint8_t  items[64];          /* +17 item table: lo nibble state (1=held,2=used),
                                    hi nibble location where used (likely) */
    uint8_t  items_checkpoint[64]; /* +57 item table copy from scenario start, for retry (confirmed) */
    uint16_t unk_97;             /* +97 cleared at game start; no other use seen (guessed) */
    uint16_t look_progress[16];  /* +99 per-location Look-script resume offset (likely) */
    uint16_t unk_B9;             /* +B9 no use seen; zero in saves (guessed) */
    uint16_t script_pos;         /* +BB running script read position (likely) */
    uint16_t script_word_BD;     /* +BD script engine word (guessed) */
    uint16_t script_base;        /* +BF running script start, from scenario/location table (confirmed) */
    uint8_t  look_location;      /* +C1 location whose Look script ran last (likely) */
    uint8_t  look_location_saved;/* +C2 copy of +C1 kept while a script runs (likely) */
    uint16_t script_word_C3;     /* +C3 script engine word, starts FFFF (guessed) */
    uint8_t  script_byte_C5;     /* +C5 script engine byte, starts 1 (guessed) */
    uint8_t  script_byte_C6;     /* +C6 script engine byte, starts 0 (guessed) */
    uint8_t  script_bytes_C7[2]; /* +C7 starts 02 0B (guessed) */
    uint8_t  unk_C9[6];          /* +C9 zero in saves (guessed) */
    uint16_t script_word_CF;     /* +CF script engine word, starts 2 (guessed) */
    uint8_t  unk_D1[2];          /* +D1 zero in saves (guessed) */
    uint16_t script_word_D3;     /* +D3 script engine word, 0x194 in saves (guessed) */
    uint8_t  script_bytes_D5[3]; /* +D5 starts 02 0B 00 (guessed) */
    uint8_t  unk_D8[2];          /* +D8 zero in saves (guessed) */
} uz_slot_t;

/* Snail-raising mode record: a copy of RAM 04b1-04de (confirmed by code).
 * No natural record exists (mode never played in any save image), so the
 * data bytes below are unmapped (guessed); mark and checksum are likely. */
typedef struct {
    uint8_t  mark[2];            /* +00 "MY" (confirmed) */
    uint16_t checksum;           /* +02 sum16 of all 23 record words with this word as 0 (likely) */
    uint8_t  in_use;             /* +04 nonzero = record in use (guessed) */
    uint8_t  pad_05[12];         /* +05 unmapped (guessed) */
    uint16_t stats[6];           /* +10 stats; new-record defaults 100,0,10000,100,5000,100 (guessed) */
    uint16_t unk_1C[9];          /* +1C unmapped; zeroed at new record (guessed) */
} uz_snail_t;

#endif
