/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Alchemist Marie & Elie - Futari no Atelier, from the
 * JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Alchemist Marie & Elie - Futari no Atelier.
 * Medium: 32 KB cartridge SRAM (no use of the internal EEPROM).
 * Slots: 3 x 0x9A8 bytes, each stored in triplicate (copies A/B/C).
 * Global record: 0x406 bytes, also triplicate (extras + item album).
 * All multi-byte integers are little-endian. Every record ends with an
 * 8-bit wrapping sum over all preceding record bytes plus a constant
 * 0x63 marker byte (the marker is never checked).
 */
#ifndef MARIE_ELIE_SAVE_H
#define MARIE_ELIE_SAVE_H

#include <stdint.h>

/* All structs are byte-packed: several fields sit at odd offsets. */
#if defined(_MSC_VER)
#define MARIE_PACKED
#pragma pack(push, 1)
#else
#define MARIE_PACKED __attribute__((packed))
#endif
#if defined(_MSC_VER)
#pragma pack(pop)
#endif

/* ---- per-character record: 30 bytes (chars 0=Marie, 1=Elie) ---- */
typedef struct {
    uint16_t hp;            /* +0x00 current HP (Marie 119). confirmed */
    uint16_t max_hp;        /* +0x02 maximum HP. confirmed */
    uint16_t mp;            /* +0x04 current MP (Marie 179, matches synthesis screen). confirmed */
    uint16_t max_mp;        /* +0x06 maximum MP. confirmed */
    uint16_t exp;           /* +0x08 experience-like counter (Marie 1368). likely */
    uint8_t  unk_0a[2];     /* +0x0A unknown (00 00 on Marie). guessed */
    uint8_t  stats_a[3];    /* +0x0C three attribute bytes. guessed */
    uint8_t  stats_b[3];    /* +0x0F three attribute bytes. guessed */
    uint8_t  unk_12[4];     /* +0x12 unknown (01 32 00 00 on Marie). guessed */
    uint8_t  unk_16[4];     /* +0x16 unknown (04 00 17 09 on Marie). guessed */
    uint8_t  carried[4];    /* +0x1A up to 4 carried item ids, 0xFF = empty.
                               diff equip event: 18,FF -> 00,18. confirmed */
} MARIE_PACKED MarieChar;                /* sizeof = 30 (0x1E) */

/* ---- item table entry: 6 bytes, 200 entries ---- */
typedef struct {
    uint8_t knowledge;      /* +0 knowledge flags 0..3 (album keeps the max). likely */
    uint8_t count;          /* +1 number held (matches shop/equip screens). confirmed */
    uint8_t props[4];       /* +2..+5 four property codes, 0xFF = none. likely */
} MARIE_PACKED MarieItem;                /* sizeof = 6 */

/* ---- offer/request entry: 8 bytes ---- */
typedef struct {
    uint16_t id;            /* +0 offer/request id. likely */
    uint8_t  tag;           /* +2 type tag: 0 = empty; 0x34 = list A kind;
                               0x15 = list B kind. Filters in c000:52e3. confirmed */
    uint8_t  unk_03;        /* +3 unknown (00 here). guessed */
    int16_t  days;          /* +4 day counter: counted down per day while in
                               (-30, 200) by advance_day b000:e835. likely */
    uint16_t unk_06;        /* +6 unknown (reward/flags?). guessed */
} MARIE_PACKED MarieOffer;               /* sizeof = 8 */

/* ---- one slot record: 0x9A8 bytes ---- */
typedef struct {
    char     magic[2];      /* +0x000 "ME" = used slot. confirmed */
    uint8_t  table_648[0x8C]; /* +0x002 ROM-template table (RAM 0x648), unchanged. guessed */
    MarieChar chars[20];    /* +0x08E character records (RAM 0x3F0). likely */
    uint8_t  block_394[0x5C]; /* +0x2E6 zero block (RAM 0x394). guessed */
    uint8_t  block_6d4[0x24]; /* +0x342 zero block (RAM 0x6D4). guessed */
    uint32_t money;         /* +0x366 silver coins, 0..99999 (new game 5000,
                               add_money c000:31a6 clamps). confirmed */
    uint8_t  money_pad[4];  /* +0x36A zero. guessed */
    uint16_t unk_710;       /* +0x36E new-game constant 0x1FC0 (RAM 0x710). guessed */
    uint8_t  pad_712[0x0C]; /* +0x370 zero. guessed */
    MarieOffer accepted[4]; /* +0x37C accepted requests (RAM 0x71E); entry with
                               tag == 0 is empty. confirmed */
    uint8_t  block_73e[0x54]; /* +0x39C ROM-template block (RAM 0x73E),
                                 15 bytes change after the intro. guessed */
    MarieItem items[200];   /* +0x3F0 item table (RAM 0x792). likely */
    MarieOffer offers_a[5]; /* +0x8A0 generated offer list A (RAM 0xC42),
                               tag 0x34 (written c000:3717). likely */
    MarieOffer offers_b[4]; /* +0x8C8 generated offer list B (RAM 0xC6A),
                               tag 0x15 (written c000:3AF1). likely */
    uint16_t mode_flags;    /* +0x8E8 bit 3 = save-mode menu (saved set),
                               bit 10 = extras available (title c000:0819). likely */
    uint8_t  event_flags[0x64]; /* +0x8EA 800 event flags, flag n = bit n%8 of
                                   byte n/8 (c000:311c/3144/317c). confirmed */
    uint8_t  table_26a[0x40]; /* +0x94E nibble/byte table (RAM 0x26A); tail bytes
                                 include daily counters (c000:BB8D uses 0x28B+,
                                 partly in this block). likely */
    uint32_t money_snapshot; /* +0x98E money minus previous value: period
                                earnings snapshot (c000:BB89 writes money -
                                old). likely */
    uint8_t  unk_992[12];   /* +0x992 zero. guessed */
    uint16_t days_left;     /* +0x99E days left, 1079 at new game, -1/day
                               (b000:e839). Date is derived, not stored. confirmed */
    uint16_t bitmask_35e;   /* +0x9A0 bit flags, 0x2F at new game, bits ORed
                               from a ROM table (c000:408E). guessed */
    uint16_t request_count; /* +0x9A2 DERIVED at save time = list_entries(2):
                               accepted requests with tag != 0. confirmed */
    uint16_t flag_32e;      /* +0x9A4 0/1 word (RAM 0x32E). guessed */
    uint8_t  checksum;      /* +0x9A6 sum8 of +0x000..+0x9A5. confirmed */
    uint8_t  end_marker;    /* +0x9A7 constant 0x63, never checked. confirmed */
} MARIE_PACKED MarieSlot;                /* sizeof = 0x9A8 */

/* ---- global record: 0x406 bytes (RAM 0xCA00) ---- */
typedef struct {
    char    magic[2];       /* +0x000 "ME". confirmed */
    uint8_t extras[10];     /* +0x002 extras unlock bytes (1 = unlocked); title
                               counts +0x02..+0x08 (c000:0819). likely */
    uint8_t event_seen[16]; /* +0x00C event-seen bytes; +0x00C set in the intro
                               (update_global_record kind 1). likely */
    uint8_t album_knowledge[200]; /* +0x01C per-item max knowledge ever (kind 2
                                     merge keeps max of item+0). confirmed */
    uint8_t album_props[200][4]; /* +0x0E4 per-item ever-seen property codes,
                                    0xFF = none. confirmed */
    uint8_t checksum;       /* +0x404 sum8 of +0x000..+0x403. confirmed */
    uint8_t end_marker;     /* +0x405 constant 0x63, never checked. confirmed */
} MARIE_PACKED MarieGlobal;              /* sizeof = 0x406 */

/* ---- whole 32 KB SRAM image ---- */
typedef struct {
    uint8_t     unused_head[0x100]; /* 0x0000 zero. confirmed */
    MarieSlot   slots_a[3];         /* 0x0100 copy A. confirmed */
    MarieSlot   slots_b[3];         /* 0x1DF8 copy B. confirmed */
    MarieSlot   slots_c[3];         /* 0x3AF0 copy C. confirmed */
    uint16_t    last_slot;          /* 0x57E8 last saved/loaded slot 0..2
                                       (from RAM 0x38E). confirmed */
    uint8_t     unused_gap[0x316];  /* 0x57EA zero. likely */
    MarieGlobal globals[3];         /* 0x5B00/0x5F06/0x630C copies. confirmed */
    /* NOTE: globals[3] as a C array is contiguous (0x5B00,0x5F06,0x630C are
     * contiguous: 0x5B00+0x406 = 0x5F06, +0x406 = 0x630C, +0x406 = 0x6712). */
    uint8_t     unused_tail[0x18EE]; /* 0x6712 zero. likely */
} MARIE_PACKED MarieSram;                /* sizeof = 0x8000 */

#endif
