/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Sennou Millennium, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Sennou Millennium - cart EEPROM save image layout.
 * Medium: cartridge EEPROM, 128 bytes = 64 little-endian 16-bit words.
 * The console internal EEPROM is NOT written by this game (see the save map page on the wiki).
 * Every stored word n (0-63) is scrambled; see ee_scramble (ROM c000:1460):
 *   stored = scramble(value, n): value ^= 0x55AA, then n times
 *     { t = (value & 0x40); value = rol16(value,1); if (!t) value ^= 1; }
 * All fields below are UNSCRAMBLED values (descramble with c000:1475 first).
 * Confidence: confirmed = natural-save diff + code; likely = code write+read
 * paths verified but zero in every natural save; guessed = single code hint.
 */
#ifndef SENNOU_MILLENNIUM_SAVE_H
#define SENNOU_MILLENNIUM_SAVE_H

#include <stdint.h>

#define SENNOU_SAVE_WORDS 64
#define SENNOU_SAVE_SIZE 128

/* Raw image as stored (scrambled words, little-endian). */
typedef struct {
    uint16_t w[SENNOU_SAVE_WORDS];
} sennou_save_raw;

/* Unscrambled view of the 128 bytes. Multi-byte integers little-endian. */
typedef struct {
    /* 0x00: online ranking number A. u32. Shown as 8 digits on the records
     * screen when the hidden option is on, "????????" when zero. Written
     * from the parsed server reply (c000:e315); cleared to 0 whenever a new
     * endless record is set (c000:2363) or via clear (c000:d8b2). [likely:
     * code write+display paths; 0 in all saves; exact rank-vs-entrants
     * meaning unconfirmed] */
    uint32_t ranking_value_a;   /* words 0-1 */

    /* 0x04: online ranking number B. u32. Same handling as value A (c000:e315,
     * display c000:cd22). [likely] */
    uint32_t ranking_value_b;   /* words 2-3 */

    /* 0x08: ranking date/time: month, day, hour, minute, one byte each,
     * parsed from the server reply "date=" field (c000:e187), shown as
     * MM/DD hh:mm (format string c000:cd88 "%02d/%02d %02d:%02d"). [likely] */
    uint8_t rank_month, rank_day, rank_hour, rank_minute; /* words 4-5 */

    /* 0x0c: network ID (phone number for the ranking service), 8 bytes:
     * low nibble of byte 0 = digit count (0-15); high nibble of byte 0 =
     * first digit; following bytes each hold two digits (low then high
     * nibble), 15 digits max. Digit values 0-11 = "0123456789*#"
     * (table c000:e76c). Packed by c000:c597, unpacked by c000:c573,
     * saved by c000:c512 (words 6-9). [likely] */
    uint8_t net_id[8];          /* words 6-9 */

    /* 0x14: endless-mode ("play forever") best score. u32, max 99999999
     * (score saturates at 0x5F5E0FF, c000:65d0). A new result replaces it
     * when new >= stored (c000:230c, from RAM 0x680). [confirmed: write
     * path + compare + records-screen display c000:cbed; 0 in all saves] */
    uint32_t endless_best_score; /* words 0xa-0xb */

    /* 0x18: endless record play time in seconds, u16 (max 35999 = 9:59:59).
     * Shown as hh:mm:ss. [confirmed: 243 s and 131 s in natural saves,
     * matching the result/records screens; code c000:2342] */
    uint16_t endless_best_time; /* word 0xc */

    /* 0x1a: level reached in the endless record, u8 (3 digits on screen).
     * [confirmed: 0 with screen "000"; code c000:2358] */
    uint8_t endless_best_level;

    /* 0x1b: portrait of the endless record: high nibble = first scale 0-9
     * (RAM 0x628), low nibble = second scale 0-4 (RAM 0x627); new games
     * start at 4 and 1 (c000:f427). [confirmed: 0x41 in natural saves] */
    uint8_t endless_portrait;   /* word 0xd with endless_best_level */

    /* 0x1c: second scoring mode best score. u32, replaced when new >= stored
     * (c000:32ff, from RAM 0x680). [likely] */
    uint32_t mode2_best_score;  /* words 0xe-0xf */

    /* 0x20: second-mode record play time in seconds, u16 (hh:mm:ss).
     * [likely: code c000:3335 + display c000:d26d] */
    uint16_t mode2_best_time;   /* word 0x10 */

    /* 0x22: second-mode highest level ever, u8; kept as the maximum across
     * games (c000:32dd) and offered as the starting level (c000:23cf,
     * c000:2dde). [likely] */
    uint8_t mode2_max_level;

    /* 0x23: level reached in the stored second-mode record, u8 (c000:3340).
     * [likely] */
    uint8_t mode2_record_level; /* word 0x11 with mode2_max_level */

    /* 0x24: course progress: 4 bytes, best stage reached per course/set
     * (c000:7393 updates only when the new stage is higher; writes one word
     * of 0x12-0x13 at c000:73a6). [likely] */
    uint8_t course[4];          /* words 0x12-0x13 */

    /* 0x28: versus matches played, u16, stops at 9999 (c000:28e4).
     * [likely] */
    uint16_t versus_played;     /* word 0x14 */

    /* 0x2a: versus matches won, u16, stops at 9999. The screen shows
     * played-minus-won as losses and won*10000/played as the rate
     * (c000:cf0b). Incremented in the same branch that sets the history
     * result bit (c000:2905: result flag [SI+0xc]==0). [likely] */
    uint16_t versus_won;        /* word 0x15 */

    /* 0x2c: versus history slot to overwrite next, 0-4, advances mod 5
     * after each match (c000:2958). [likely] */
    uint8_t versus_history_slot;

    /* 0x2d: versus history results, bit i = outcome of history slot i
     * (1 = won, 0 = lost), updated together with the won counter
     * (c000:2943). [likely] */
    uint8_t versus_history_bits; /* word 0x16 with versus_history_slot */

    /* 0x2e: versus history names: 5 entries of 12 bytes; each holds a 16-
     * character opponent name packed 6 bits per character, little-endian
     * bit order (c000:9e55 packs RAM 0x1486 into 0x3a3; c000:28e4 saves
     * 6 words per entry; c000:d054 unpacks). Character set
     * " 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ[]+-?." (tables c000:d0b1,
     * c000:d94b); indices 43-47 render as space, 48-63 are undefined.
     * [likely: pack+unpack verified; all zero in saves] */
    uint8_t versus_names[5][12]; /* words 0x17-0x34 */

    /* 0x6a: unused, 10 bytes. No code in the ROM reads or writes words
     * 0x35-0x39 (all 74 EEPROM call sites audited); zero in every save.
     * [confirmed unused] */
    uint8_t unused_6a[10];      /* words 0x35-0x39 */

    /* 0x74: hidden option flag, 0 or 1. Toggled by holding Y1+Y4+A+B while
     * the game starts (c000:01ff, key mask 0x0c09). When on, menus and the
     * records screen use the alternate layout showing the online ranking
     * items. [confirmed: toggled to 1 in a natural boot experiment] */
    uint8_t hidden_option;

    /* 0x75: high byte of the option word, always written as 0 (c000:0219).
     * [confirmed] */
    uint8_t option_high;        /* word 0x3a with hidden_option */

    /* 0x76: unused, 8 bytes (words 0x3b-0x3e); same audit as above.
     * [confirmed unused] */
    uint8_t unused_76[8];       /* words 0x3b-0x3e */

    /* 0x7e: checksum = NOT(XOR of unscrambled words 0-62), stored scrambled.
     * Verified at boot (c000:137c), written by c000:144f. [confirmed:
     * recomputed over all 124 valid save images] */
    uint16_t checksum;          /* word 0x3f */
} sennou_save;

#endif
