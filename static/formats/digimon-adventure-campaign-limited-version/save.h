/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digimon Adventure Campaign, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image layout: Digimon Adventure Campaign.
 *
 * Medium: cartridge SRAM, 32 KiB. The game executes out of SRAM, so bytes
 * 0x0000-0x5FFF are live work memory, NOT the save. The save itself is two
 * identical framed copies at 0x6000 (copy 1) and 0x6B29 (copy 2, backup),
 * plus a 16-byte gift tag + 72-byte gift record at 0x7800/0x7810.
 * Internal EEPROM is unused by this game (byte-identical to blank).
 *
 * Each copy: u8 start=0x02 | u16le len (always 0x0B1F) | u8 data[len] |
 *            u8 end=0x03 | u8 crc_lo, crc_hi (CRC-16/KERMIT over len+data+end,
 *            stored low byte first) | 4 pad bytes (stride between copies 0xB29).
 *
 * Confidence scale: confirmed = code + save evidence agree; likely = strong
 * single-kind evidence; guessed = shape known, meaning inferred/unknown.
 */
#ifndef DIGIMON_CAMPAIGN_SAVE_H
#define DIGIMON_CAMPAIGN_SAVE_H

#include <stdint.h>

#pragma pack(push, 1) /* On-disk layout: no padding. */

#define SAVE_SRAM_SIZE   0x8000u
#define SAVE_COPY1_OFF   0x6000u
#define SAVE_COPY2_OFF   0x6B29u
#define SAVE_COPY_STRIDE 0x0B29u
#define SAVE_DATA_LEN    0x0B1Fu
#define SAVE_TAG         "\xD3\xDD\xD3\xDD\xC3\xDE\xBC\xDE\xD3\xDD\x20\x56\x30\x30\x32\x00"
/* Tag text (Shift-JIS half-width katakana + ASCII): "ﾓﾝﾓﾝﾃﾞｼﾞﾓﾝ V002" + NUL. */
#define SAVE_GIFT_OFF    0x7800u

/* One Digimon party record: 72 bytes, 30 slots. Only slots below the
 * Digimon count are used. (confirmed: stride/packing in save_game/load_game;
 * in-use + species confirmed; walk counters likely; rest guessed) */
typedef struct {
    uint8_t in_use;      /* +0x00: 1 = slot holds a Digimon. confirmed */
    uint8_t species;     /* +0x01: species number. confirmed */
    uint8_t base[16];    /* +0x02: copied from a ROM table when a story event
                            gives the Digimon (base data/name); 0xFF at +0x02
                            in empty slots. likely */
    uint8_t stats_a[18]; /* +0x0C: unknown, probably battle stats. guessed */
    uint8_t walk[2];     /* +0x18: two counters rising together while walking
                            on the map (1->5 between two saves). likely */
    uint8_t stats_b[34]; /* +0x1A: unknown; +0x26/+0x2F/+0x30 cleared at new
                            game. guessed */
} digimon_record_t; /* sizeof = 72 */

/* Saved data block: 0x0B1F bytes, packed from live RAM by save_game
 * (d000:5513) via staging buffer 1000:1938. Live-RAM source of each field
 * is noted. SRAM offset of a field = 0x6003 + data offset (copy 1). */
typedef struct {
    uint8_t  tag[16];              /* +0x000: fixed ROM tag (see SAVE_TAG);
                                      copies with a wrong tag are rejected.
                                      confirmed */
    uint8_t  resume_mode;          /* +0x010 (live 0A54): 0 = resume on field
                                      map, 1 = resume inside card battle,
                                      2 = second save path. likely */
    uint8_t  unk_0a4c[4];          /* +0x011 (live 0A4C): zero. guessed */
    uint32_t battle_counter;       /* +0x015 (live 094C, u32le): grows +1/+3
                                      in card battles, capped at 10000; a
                                      story event resets it. likely */
    digimon_record_t digimon[30];  /* +0x019 (live 0ACA): party list. confirmed */
    uint8_t  unk_list_2a68[32];    /* +0x889 (live 2A68): 32-byte list, all
                                      0xFF at new game. guessed */
    uint8_t  unk_count_2a90;       /* +0x8A9 (live 2A90): probably used-entry
                                      count of the previous list. guessed */
    uint8_t  digimon_count;        /* +0x8AA (live 2A92): used records in the
                                      party list. confirmed */
    uint8_t  unk_0a30[3];          /* +0x8AB (live 0A30): 0xFF x3. guessed */
    uint8_t  unk_0a34;             /* +0x8AE (live 0A34): zero. guessed */
    uint8_t  unk_0a2e;             /* +0x8AF (live 0A2E): zero. guessed */
    uint8_t  event_triggers[18];   /* +0x8B0 (live 0934): a value of 1 starts
                                      the matching story event once. likely */
    uint8_t  digimon_capacity;     /* +0x8C2 (live 0A4A): max Digimon held; 8
                                      at new game, raised by events. likely */
    uint8_t  species_table[113];   /* +0x8C3 (live 1340): 2 = species owned;
                                      new game pre-marks all 113 as 2 in this
                                      edition. likely */
    uint8_t  unk_table_13b2[73];   /* +0x934 (live 13B2): new game sets all
                                      entries to 2 in this edition. guessed */
    uint8_t  species_counters[113];/* +0x97D (live 0A56): per-species counter,
                                      +1 capped at 100. likely */
    uint8_t  unk_records_0950[3][72]; /* +0x9EE (live 0950): 3 records of 72
                                      bytes like a Digimon record, all zero.
                                      Saved but NOT restored on load. guessed */
    uint8_t  unk_0a36[11];         /* +0xAC6 (live 0A36): zero. guessed */
    uint8_t  map_number;           /* +0xAD1 (live 2838): current map. likely */
    uint8_t  player_x;             /* +0xAD2 (live 2848): X on the map. confirmed */
    uint8_t  player_y;             /* +0xAD3 (live 284A): Y on the map. likely */
    uint8_t  order_table[18];      /* +0xAD4 (live 2864): bytes 00..11, index
                                      table used by field code. likely */
    uint8_t  flag_2858;            /* +0xAE6 (live 2858): set to 1 by a story
                                      event. guessed */
    uint8_t  event_done[12];       /* +0xAE7 (live 282C): 1 = story event
                                      played. likely */
    uint8_t  flag_2958;            /* +0xAF3 (live 2958): set to 1 by one
                                      routine. guessed */
    uint8_t  unk_437c[20];         /* +0xAF4 (live 437C): one routine scans it
                                      for 0xFF. guessed */
    uint8_t  unk_2a10;             /* +0xB08 (live 2A10): zero. guessed */
    uint8_t  story_29f4;           /* +0xB09 (live 29F4): 0x1E at new game;
                                      events set 0x1F/0x20. guessed */
    uint8_t  chapter_number;       /* +0xB0A (live 0A2C): card-battle chapter;
                                      Continue in mode 1 dispatches on it.
                                      likely */
    uint8_t  stage_number;         /* +0xB0B (live 0A2A): stage in chapter;
                                      battle-time save stores +1. likely */
    uint16_t unk_0946[3];          /* +0xB0C (live 0946): zero. guessed */
    uint16_t unk_133a[3];          /* +0xB12 (live 133A): zero. guessed */
    uint8_t  unk_42f2[3];          /* +0xB18 (live 42F2): 0xFF x3. guessed */
    uint32_t unk_287e;             /* +0xB1B (live 287E): zero. guessed */
} save_data_t; /* sizeof = 0x0B1F */

/* One framed copy on the cartridge (0xB29 bytes on disk). */
typedef struct {
    uint8_t    start;   /* 0x02. confirmed */
    uint16_t   len;     /* 0x0B1F, little-endian. confirmed */
    save_data_t data;   /* Framed payload. */
    uint8_t    end;     /* 0x03. confirmed */
    uint8_t    crc_lo;  /* CRC-16/KERMIT low byte first. confirmed */
    uint8_t    crc_hi;
    uint8_t    pad[4];  /* Unused gap (zero). confirmed */
} save_copy_t; /* sizeof = 0x0B29 */

/* Whole 32 KiB cartridge SRAM image. */
typedef struct {
    uint8_t    work[0x5FD7]; /* Live game memory, not save data. confirmed */
    uint8_t    stack[0x29];  /* Written every boot, never read first. likely */
    save_copy_t copy1;       /* 0x6000. confirmed */
    save_copy_t copy2;       /* 0x6B29 backup. confirmed */
    uint8_t    gap[0x1AE];   /* 0x7652: unused (zero). likely */
    uint8_t    gift_tag[16]; /* 0x7800: equals SAVE_TAG when a gift record is
                                waiting. likely */
    digimon_record_t gift_record; /* 0x7810: appended to the party on load
                                when the tag matches. likely */
    uint8_t    tail[0x7A8];  /* 0x7858: unused (zero). likely */
} save_image_t; /* sizeof = 0x8000 */

#pragma pack(pop)

_Static_assert(sizeof(digimon_record_t) == 72, "record size");
_Static_assert(sizeof(save_data_t) == 0x0B1F, "data size");
_Static_assert(sizeof(save_copy_t) == 0x0B29, "copy size");
_Static_assert(sizeof(save_image_t) == 0x8000, "image size");

#endif /* DIGIMON_CAMPAIGN_SAVE_H */
