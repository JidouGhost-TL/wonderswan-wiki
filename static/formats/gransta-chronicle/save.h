/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Gransta Chronicle, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Gransta Chronicle - cartridge SRAM save layout.
 *
 * Medium: 32 KiB cartridge SRAM. Bytes 0x0000-0x4E1F are the game's live
 * working memory (not save data). The save occupies 0x4E20-0x7EFB:
 * one marker word + three checksummed blocks. Each block is a verbatim
 * byte copy of part of the live work area lower in the same SRAM.
 *
 *   save range   size   copy of work area   checksum (u16le, right after block)
 *   0x4E20-21    2      marker 0x0100       -
 *   0x4E22-6C35  7700   0x0000-0x1E13       0x6C36  (field snapshot)
 *   0x6C38-70E7  1200   0x1DF0-0x229F       0x70E8  (event state)
 *   0x70EA-7EF9  3600   0x3E80-0x4C8F       0x7EFA  (party / money / items)
 *   0x7EFC-7FFF  260    unused (zero)
 *
 * Checksum: (sum of all block bytes + 0xFF) & 0xFFFF, little-endian.
 * Save: e000:0FC3 (via e000:10F8, e000:2AB8, e000:F980).
 * Check: e000:0FE2 -> e000:1121, e000:2AE1, e000:F9A9. Load: e000:0FA7.
 *
 * All multi-byte integers are little-endian. Confidence per field:
 * confirmed / likely / guessed (see the save map page on the wiki for evidence).
 */
#ifndef GRANSTA_SAVE_H
#define GRANSTA_SAVE_H

#include <stdint.h>

#if defined(_MSC_VER)
#define GRANSTA_PACKED
#pragma pack(push, 1)
#else
#define GRANSTA_PACKED __attribute__((packed))
#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif

#define GRANSTA_SRAM_SIZE   0x8000u
#define GRANSTA_SAVE_MARKER 0x0100u

/* ---- character record: 0xE2 bytes, used by party[5] and stock[10] ---- */
typedef struct {
    uint16_t char_no;      /* +0x00: character number (1 = hero). confirmed */
    uint8_t  name[32];     /* +0x02: name, game text codes, zero-padded.
                            * 1-byte ASCII for letters/space; 2-byte kana
                            * with first byte 0xAA (two code points known:
                            * AAA2 = U+3042 HIRAGANA A, AABF = U+3066 HIRAGANA TE).
                            * confirmed (encoding of other kana: unknown) */
    uint16_t hero_flag;    /* +0x22: 2 = hero/essential: kept in party at 0 HP
                            * (others are dropped by e000:1E2C). from ROM
                            * char table +0x24. likely */
    uint16_t unk_24;       /* +0x24: unknown (0 for hero). from ROM table +0x20.
                            * no readers found; guessed unused/class-related */
    uint16_t level;        /* +0x26: level 1..99. confirmed (d000:0BFA/0BC0) */
    uint32_t exp;          /* +0x28: experience towards next level. confirmed */
    uint32_t exp_next;     /* +0x2C: exp needed for next level (from ROM exp
                            * table CS:0xDB6[(level-1)]; level 1 = 100).
                            * confirmed */
    uint16_t unk_30;       /* +0x30: unknown (4 for hero). from ROM table +0x26.
                            * no readers found; guessed */
    uint16_t unk_32;       /* +0x32: unknown (0 for hero). from ROM table +0x28.
                            * no readers found; guessed */
    uint16_t base[4];      /* +0x34: four base stats (30,25,10,10 for hero).
                            * raised by bonus_stat_pts, equipment (d000:0FB6)
                            * and checked against equip requirements
                            * (d000:0D38). fed into derived[] by d000:11CE.
                            * confirmed mechanical, names guessed */
    uint16_t hp;           /* +0x3C: current HP. confirmed */
    uint16_t max_hp;       /* +0x3E: max HP. confirmed */
    uint16_t mp;           /* +0x40: current MP. confirmed */
    uint16_t max_mp;       /* +0x42: max MP. confirmed */
    uint16_t derived[5];   /* +0x44: derived combat stats, each <= 999.
                            * derived[0,1] += base[0]/5 + level/3;
                            * derived[2] += base[1]/5 + level/5;
                            * derived[3] += base[2]/5 + level/4;
                            * derived[4] += base[3]/5 + level/2;
                            * plus equipment bonuses plus magic passives
                            * (d000:11CE/13CF). read by battle damage code
                            * (f000:41AD/5DE7). confirmed mechanical,
                            * individual names guessed */
    uint16_t resist[4];    /* +0x4E: secondary stats, clamped to [-99,+80].
                            * base from ROM table, +level/2, equipment and
                            * magic bonuses; checked vs item+0x4E.. by
                            * d000:0D38. confirmed mechanical, names guessed */
    uint16_t weapon_attr;  /* +0x56: equipped-weapon attribute (low byte must
                            * match spell school 1..6 for passive bonus);
                            * bit 8 (0x100) = equipped weapon's stat
                            * requirement not met. set by d000:0FB6, cleared
                            * by d000:10D8. likely */
    uint16_t prof_mask;    /* +0x58: proficiency bitmask; bit (n-1) allows
                            * weapon class n (d000:0D55). hero = 0x0D23.
                            * from ROM table +0x60. likely */
    uint16_t equip[8];     /* +0x5A: equipped item ids, 8 slots, 0 = empty.
                            * slots 1-6 apply stat bonuses (d000:0F05/0FB6).
                            * confirmed */
    uint16_t magic_stat[10]; /* +0x6A: derived magic stats, each <= 999.
                            * equipment bonuses (d000:0FB6) + spell-6 passive
                            * (d000:13CF). confirmed mechanical, names guessed */
    uint16_t magic_id[16]; /* +0x7E: known magic ids (0 = empty slot).
                            * hero: 1,3,5,7,23,20,32,9,41,52. confirmed */
    uint16_t magic_lv[16]; /* +0x9E: per-slot magic level, 0 = unusable,
                            * 1..20 (d000:0902 caps at 0x14). multiplies
                            * passive bonuses and MP discounts (d000:12E5).
                            * confirmed */
    uint16_t bonus_magic;  /* +0xBE: unspent bonus magic points (hero: 3).
                            * confirmed (d000:0902/0BFA) */
    uint16_t bonus_stat;   /* +0xC0: unspent bonus stat points (hero: 10).
                            * confirmed (d000:0902/0BFA) */
    uint8_t  gfx[32];      /* +0xC2: graphics set name, ASCII, zero-padded
                            * (hero: "hr_fighter01"). confirmed */
} GRANSTA_PACKED gransta_char_t; /* sizeof = 0xE2 */

/* ---- block A: field snapshot (work 0x0000-0x1E13 -> save 0x4E22) ---- */
typedef struct {
    uint16_t header;       /* +0x00: header word (0 in tested saves). guessed */
    uint16_t map_seg;      /* +0x02: map data segment (0xAD63; equals event
                            * block word 0). guessed */
    uint16_t handler_off;  /* +0x04: field handler offset. likely */
    uint16_t handler_seg;  /* +0x06: field handler segment (E000:2A84).
                            * called by e000:1793 after load. likely */
    uint16_t unk_08[4];    /* +0x08: unknown words. guessed */
    uint16_t field_var[87];/* +0x10: field variables (script space base 0x10).
                            * var[5] (off 0x1A) = frame counter;
                            * var[8] (off 0x20) = field mode (4 after save).
                            * likely */
    uint8_t  figure[30][0x56]; /* +0xBE: figure table, 30 records; record 0 =
                            * player; box left/top/right/bottom (u16le) at
                            * +2..+9. likely */
    uint16_t unk_AD2;      /* +0xAD2: unknown word (0). guessed */
    uint8_t  table_AD4[0x57A];  /* +0xAD4: script table. guessed */
    uint8_t  table_104E[0x52A]; /* +0x104E: script table. guessed */
    uint8_t  table_1578[0x3E0]; /* +0x1578: script table. guessed */
    uint8_t  table_1958[0x372]; /* +0x1958: script table. guessed */
    uint16_t screen[147];   /* +0x1CCA: scroll/screen state. guessed */
    uint8_t  overlap[36];  /* +0x1DF0: first 36 bytes of event block, saved
                            * twice; event copy wins on load. confirmed */
} GRANSTA_PACKED gransta_field_t; /* sizeof = 0x1E14 (7700) */

/* ---- block B: event state (work 0x1DF0-0x229F -> save 0x6C38) ---- */
typedef struct {
    uint16_t script_seg;   /* +0x00: event-script data segment. confirmed */
    uint16_t script_entry; /* +0x02: script entry word. likely */
    uint16_t script_pos;   /* +0x04: script position. likely */
    uint16_t script_tmp;   /* +0x06: script scratch. likely */
    uint16_t event_var[512]; /* +0x08: story variables. likely */
    uint16_t local[10];    /* +0x408: script locals. likely */
    uint8_t  unk_220C[8];  /* +0x41C: unknown (zero). guessed */
    uint8_t  script_work[0x7C]; /* +0x424: cleared on script start. guessed */
    uint8_t  unk_2290[16]; /* +0x4A0: unknown tail (zero). guessed */
} GRANSTA_PACKED gransta_event_t; /* sizeof = 0x4B0 (1200) */

/* ---- block C: party block (work 0x3E80-0x4C8F -> save 0x70EA) ---- */
typedef struct {
    uint16_t restart_count;/* +0x00: story-restart counter (e000:1037).
                            * likely */
    uint16_t party_count;  /* +0x02: party size 0..5. confirmed */
    gransta_char_t party[5];  /* +0x04: party records. confirmed */
    uint16_t stock_count;  /* +0x46E: stored-character count 0..10. likely */
    gransta_char_t stock[10]; /* +0x470: stored characters. likely */
    uint16_t money;        /* +0xD44: money, new game = 300, cap 65535.
                            * confirmed */
    uint16_t item_count;   /* +0xD46: item list length 0..60. likely */
    uint16_t items[60];    /* +0xD48: item ids. likely */
    uint8_t  unk_4C40[80]; /* +0xDC0: unknown tail (zero). guessed */
} GRANSTA_PACKED gransta_party_t; /* sizeof = 0xE10 (3600) */

/* ---- whole save image ---- */
typedef struct {
    uint8_t  work[0x4E20]; /* live game memory, not save data. confirmed */
    uint16_t marker;       /* 0x4E20: 0x0100 = save present. confirmed */
    gransta_field_t field; /* 0x4E22 */
    uint16_t field_sum;    /* 0x6C36: checksum of field. confirmed */
    gransta_event_t event; /* 0x6C38 */
    uint16_t event_sum;    /* 0x70E8: checksum of event. confirmed */
    gransta_party_t party; /* 0x70EA */
    uint16_t party_sum;    /* 0x7EFA: checksum of party. confirmed */
    uint8_t  unused[0x104];/* 0x7EFC: unused (zero). likely */
} GRANSTA_PACKED gransta_save_t; /* sizeof = 0x8000 */

#endif
