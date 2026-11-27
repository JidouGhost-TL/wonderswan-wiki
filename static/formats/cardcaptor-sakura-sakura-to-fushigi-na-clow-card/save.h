/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Cardcaptor Sakura - Sakura to Fushigi na Clow Card,
 * from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Cardcaptor Sakura - Sakura to Fushigi na Clow Card (WonderSwan).
 *
 * Medium: cartridge SRAM, 32 KiB raw image. The game also keeps its LIVE work
 * state in SRAM (game block at 0x0ADC, options block at 0x0B4A); only the
 * records below are the stored save. Diary payload == live 0x0ADC block.
 * The console internal EEPROM is never touched by this game (confirmed:
 * identical across all 403 saves examined).
 *
 * Record format (writer d000:8114, loader d000:81fb, check d000:825e):
 *   u8  tag   0x02 = occupied, 0x00 = empty
 *   u16 len   payload length (0x66 diary, 0x14 options)
 *   u8  payload[len]
 *   u8  end   0x03
 *   u16 crc   CRC-16/KERMIT over (len .. end tag), stored little-endian
 * Slots at 0x7000 + slot*0x70: diary 1..3 = slots 0..2, options = slot 3
 * (0x7150). Record body is 0x6C/0x1A bytes; diary slots pad to 0x70.
 */
#ifndef CCS_WS_SAVE_H
#define CCS_WS_SAVE_H

#include <stdint.h>

/* Diary payload: copy of live RAM 1000:0ADC, 0x66 bytes. SRAM 0x7003 etc. */
typedef struct {
    uint8_t event_flags[46];  /* story/calendar event bits; bit 0 set at new
                                 game (d000:7056), more as story advances;
                                 confirmed by comparing saves; confidence: likely */
    uint16_t money;           /* pocket money, starts 1000; shop e000:002e
                                 subtracts price (refuses if short); +700
                                 events cap 3000 (e000:944b); confirmed */
    uint16_t derived_a;       /* (stat1+stat2)*2 - stat5/10, min 4; recomputed
                                 d000:a5c8 (mode 0x12) and d000:cd65; confirmed */
    uint16_t derived_b;       /* (stat3+stat4)*2 - stat5/10, min 4; same;
                                 confirmed */
    uint8_t unk_0b10[4];      /* always 0 in all 403 saves examined; confidence: unknown */
    uint8_t affinity[16];     /* per-character affinity, new game {20,1,...}
                                 (d000:7056), cap 20; event script compares and
                                 adjusts; never changed in observed play;
                                 entry->character order unknown; likely */
    uint16_t bought_items;    /* shop items bought, 1 bit per item: byte =
                                 (id+1)/8, bit = (id+1)%8 of 0xB24 (e000:002e
                                 sets after purchase, e000:944b clears bits
                                 when consumed); new game 0x2001; confirmed */
    uint8_t cards[13];        /* captured Clow Cards, 2 bits per card, 52 cards:
                                 card n = byte n/4, bits 2*(n%4); low bit =
                                 held (e000:1f87 counts/displays it); confirmed */
    uint8_t unk_0b33[2];      /* always 0; padding after card table?; unknown */
    uint8_t ability[4];       /* Sakura ability stats 1-4, new game 5,6,5,7
                                 (d000:7056); raised via card grid d000:cd65;
                                 shown on status screen (d000:a5c8); stat names
                                 not decoded; confidence: likely */
    uint8_t stat5;            /* fifth value, new game 0; stat5/10 lowers both
                                 derived values (d000:a5c8); shown /10 on
                                 status screen; confidence: likely */
    uint8_t unk_0b3a;         /* always 0; confidence: unknown */
    uint8_t month;            /* calendar month 1-12, wraps (d000:df8d);
                                 shown in diary list (e000:1f87); confirmed */
    uint8_t day;              /* day of month; counts up along play, story can
                                 skip days; shown in diary list; confirmed */
    uint8_t weekday;          /* 0=Sunday..6=Saturday; (wd+1)%7 daily
                                 (d000:df8d); 4/18 (Sun) on screen; confirmed */
    uint8_t unk_0b3e;         /* always 0; read by diary menu mode 0x0e
                                 (e000:1f87: nonzero takes another branch);
                                 confidence: guessed (flag, never set) */
    uint8_t week;             /* weeks passed; +1 each Sunday and on special
                                 calendar days (d000:df8d); confirmed */
    uint8_t daily_choice[2];  /* two daily-grid picks, row*3+col, 0xFF = none
                                 (d000:a5c8 writes, d000:cd65 reads); values
                                 00/03/04/07/FF seen; confidence: likely */
} ccs_diary_payload;          /* 0x66 bytes */

/* Options payload: copy of live RAM 1000:0B4A, 0x14 bytes. SRAM 0x7153. */
typedef struct {
    uint8_t album[13];        /* cards ever held in any diary; same 2-bit
                                 layout; each save ORs held cards in
                                 (e000:1f87), scene 0x36 (d000:293a); confirmed */
    uint8_t unk_0b57;         /* always 0 in play; title cheat fills with
                                 album (d000:7056); confidence: unknown */
    uint8_t menu_level;       /* title menu: items = 2+value (0: new/settings;
                                 1: +diary, cursor starts on it; 2: +4th);
                                 0->1 on first save (e000:1f87), 2 via scene
                                 0x36/cheat; reader 8000:62a7; confirmed */
    uint8_t button_layout;    /* index*0x0C into pad-mask table (readers:
                                 8000:62a7, d000:7056, d000:4265); always 0 in
                                 play; confidence: likely */
    uint8_t text_speed;       /* message speed 0/1/2 from settings menu
                                 (8000:62a7), default 1; text window uses
                                 value*4 as glyph delay (d000:617c); confirmed */
    uint8_t cards_per_slot[3];/* held-card count per diary, shown in diary
                                 list (e000:1f87 counts low bits); confirmed */
} ccs_options_payload;        /* 0x14 bytes */

typedef struct {
    uint8_t tag;              /* 0x02 occupied / 0x00 empty (d000:825e: else 1) */
    uint16_t len;             /* 0x0066 */
    ccs_diary_payload data;
    uint8_t end;              /* 0x03 (d000:825e: else 2) */
    uint16_t crc;             /* CRC-16/KERMIT of (len..end), LE (else 3) */
    uint8_t pad[4];           /* never written; slot stride 0x70 */
} ccs_diary_record;           /* 0x70 bytes at 0x7000, 0x7070, 0x70E0 */

typedef struct {
    uint8_t tag;              /* 0x02 (boot 8000:622d: on mismatch, defaults,
                                 rewrite, wipe 0x7000-0x714F) */
    uint16_t len;             /* 0x0014 */
    ccs_options_payload data;
    uint8_t end;              /* 0x03 */
    uint16_t crc;             /* CRC-16/KERMIT of (len..end), LE */
} ccs_options_record;         /* 0x1A bytes at 0x7150 */

#endif
