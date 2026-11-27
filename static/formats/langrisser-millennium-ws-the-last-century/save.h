/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Langrisser Millennium WS: The Last Century, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Langrisser Millennium WS - The Last Century - cart SRAM layout.
 * SRAM is 32 KiB. The game runs with ds=ss=es=0x1000, so SRAM 0000-3FFF is its
 * live main memory (stack top 0x4000); saving copies the state block at 0000
 * verbatim into a slot. All multi-byte integers are little-endian (x86).
 */
#ifndef LANGRISSER_MILLENNIUM_SAVE_H
#define LANGRISSER_MILLENNIUM_SAVE_H

#include <stdint.h>

#define SRAM_SIZE        0x8000u
#define SAVE_MAGIC       "LANG"   /* slot signature, from ROM 0x40000 */

/* Slot geometry (SRAM offsets). Slot 1 holds the full record; slots 2/3 hold
 * only the first 0x6ED bytes (no sortie table, no map units). */
#define SLOT1_OFF        0x4000u
#define SLOT1_DATA_LEN   0x0CF2u
#define SLOT2_OFF        0x4CF8u
#define SLOT3_OFF        0x53EBu
#define SLOT23_DATA_LEN  0x06EDu
#define MIRROR_DELTA     0x1ADEu  /* backup copy of 4000-5ADD lives at +0x1ADE */
#define MIRROR_OFF       0x5ADEu

/* One item entry: sorted ascending by id; 0xFFFF = empty. Newly added items are
 * stored as (id, 0xFF); the only observed held item reads (0x01, 0x01), so the
 * second byte is probably an owner/status value, not decoded. (confirmed: code
 * 4000:6D1C insert / 4000:6D54 remove; likely/guessed: byte meanings) */
typedef struct {
    uint8_t id;     /* item id; 0xFF = empty */
    uint8_t sub;    /* 0xFF when newly added; 0x01 seen on the held item */
} lm_item_t;

/* Battle tally entry (7 bytes), built by 4000:6495 from each sortie record
 * whose +0x1C has bit 7 set. (confirmed: code + diffs) */
typedef struct {
    uint8_t flags;      /* copy of sortie record +0x1C */
    uint8_t char_id;    /* copy of sortie record +0x00 */
    uint8_t defeats;    /* starts 0; updated by 4000:643F/6457 during battle */
    uint8_t merc_type;  /* copy of sortie record +0x10 */
    uint8_t merc_count; /* copy of sortie record +0x11 */
    uint8_t unit_b1;    /* byte +1 of this commander's map unit (via +0x12) */
    uint8_t unk_1b;     /* copy of sortie record +0x1B (meaning unknown) */
} lm_tally_t;

/* Character record (58 bytes), shared by the roster and the sortie table;
 * records are moved between the two with 58-byte copies (4000:72A1/72CC/73A5).
 * (confirmed: size/count/code; likely: id/class/merc/ptr/flags/level; guessed:
 * equip bytes; rest unknown) */
typedef struct {
    uint8_t char_id;    /* +0x00 character id (1 Shion, 2 Tiana, 3 Rukman...) */
    uint8_t unk_01[2];  /* +0x01 always 0 in saves seen */
    uint8_t class_;     /* +0x03 class id (0x83 Fighter, 0x86 Royal Guard...) */
    uint8_t unk_04[4];  /* +0x04 bitfield-ish, not decoded */
    uint8_t unk_08[4];  /* +0x08 not decoded */
    uint8_t unk_0c[4];  /* +0x0C not decoded */
    uint8_t merc_type;  /* +0x10 mercenary type hired (0 none, 1 soldier, 7 pike) */
    uint8_t merc_count; /* +0x11 mercenaries hired */
    uint16_t unit_ptr;  /* +0x12 SRAM-live address of this commander's map unit */
    uint8_t unk_14[4];  /* +0x14 0xFF while benched? not decoded */
    uint8_t has_item;   /* +0x18 1 on the commander holding the item, else 0 */
    uint8_t unk_19[2];  /* +0x19 not decoded */
    uint8_t unk_1b;     /* +0x1B copied to tally byte 6, meaning unknown */
    uint8_t flags;      /* +0x1C bit 7 = record takes part in battle */
    uint8_t stats[5];   /* +0x1D..0x21 per-stat bytes, not decoded */
    uint8_t unk_22[2];  /* +0x22 0xFF 0xFF in saves seen */
    uint8_t level;      /* +0x24 level (matches the commander screen) */
    uint8_t equip;      /* +0x25 equipped item id (0 none; 1 after item 01 given) */
    uint8_t unk_26[20]; /* +0x26..0x39 zero in saves seen */
} lm_char_t;

/* Map unit (13 bytes): battlefield pieces. Byte layout not decoded beyond the
 * links below. (likely: table role/code; guessed: pointer fields) */
typedef struct {
    uint8_t raw[13];
} lm_unit_t;

/* Full game-state record: the live bytes at SRAM 0000 and the data stored in
 * slot 1 (0xCF2 bytes). Slots 2/3 store only the header..roster prefix
 * (0x6ED bytes). (confirmed: code + recomputation) */
typedef struct {
    uint8_t  scenario;      /* +0x000 scenario number (1 on a new game) */
    uint16_t turn;          /* +0x001 battle turn (0xFFFF = not set yet) */
    uint8_t  option1;       /* +0x003 options toggle (message speed), 0/1 */
    uint8_t  option2;       /* +0x004 options toggle, 0/1, exact meaning unknown */
    uint8_t  music_off;     /* +0x005 bit0 = background music off */
    uint16_t money;         /* +0x006 money in 10P units, cap 9999 */
    uint8_t  hero_quiz[7];  /* +0x008 opening-question results, shape unknown */
    uint8_t  item_count;    /* +0x00F items held, max 64 */
    lm_item_t items[64];    /* +0x010 item list, sorted, 0xFFFF empty */
    uint8_t  event_flags[128]; /* +0x090 1024 event bits; bit n = word
                                [(n/16)*2] bit (n%16) */
    lm_tally_t tally[32];   /* +0x110 per-commander battle tally */
    uint8_t  tally_count;   /* +0x1F0 entries used in tally */
    lm_char_t roster[22];   /* +0x1F1 benched/owned characters (last often empty) */
    lm_char_t sortie[12];   /* +0x6ED commanders of the current scenario */
    lm_unit_t units[65];    /* +0x9A5 map units to resume a battle */
} lm_record_t;

#endif
