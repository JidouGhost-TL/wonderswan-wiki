/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Uchuu Senkan Yamato, from the JidouGhost-TL ghidra-wonderswan research wiki. */

/* Save format: Uchuu Senkan Yamato.
 * Medium: cartridge SRAM, 32 KiB raw image. Multi-byte integers are
 * little-endian. The console's internal EEPROM is not used by this game
 * (identical in every save checked, including power-on).
 *
 * Save area is 0x0000-0x1393; the rest of the SRAM is the game's working
 * memory (the live variables are copied from there by the save writer).
 * Every struct below is packed with 1-byte alignment.
 */
#ifndef YAMATO_SAVE_H
#define YAMATO_SAVE_H

#include <stdint.h>

#define YAMATO_SRAM_SIZE   0x8000
#define YAMATO_MAGIC       "YAMATO"
#define YAMATO_FILE_LEN    0x1A5   /* one file record incl. check + magic */
#define YAMATO_FILE_BODY   0x1A3   /* bytes covered by a file check word */
#define YAMATO_SUSP_LEN    0xCF0   /* suspend record incl. check + magic */
#define YAMATO_SUSP_BODY   0xCEE   /* bytes covered by the suspend check */
#define YAMATO_BLOCKA_LEN  0xF9    /* main game block (RAM 1000:13DF) */
#define YAMATO_BLOCKB_LEN  0xA4    /* fleet block (RAM 1000:14D8) */
#define YAMATO_BATTLE_LEN  0xB4B   /* battle state (RAM 1000:1697, suspend only) */

/* Check word: low byte = XOR of every covered byte, high byte = 8-bit sum
 * of every covered byte. Proved by recomputation over every save examined;
 * computed by c000:CA85 (files) and c000:CE42 (suspend). */
static inline uint16_t yamato_check(const uint8_t *p, uint32_t n)
{
    uint8_t x = 0, s = 0;
    while (n--) { x ^= *p; s += *p; p++; }
    return (uint16_t)x | ((uint16_t)s << 8);
}

#pragma pack(push, 1)

/* Main game block: file +0x08, 0xF9 bytes = live RAM 1000:13DF-14D7.
 * Saved by c000:CB3D/C000:CE9C, restored by c000:CC4D/c000:CF2B. */
typedef struct {
    uint8_t unk_18;        /* +0x00 (file 0x18): unknown, 0 everywhere [guessed] */
    uint8_t stage;         /* +0x01: stage number, 1-based; 2 shows as STAGE 02-1.
                            * c000:41A0 increments, load screen 4000:84E0 reads [confirmed] */
    uint8_t stage_part;    /* +0x02: part within stage (the "-1"); c000:4327
                            * resets to 1 on stage change [likely] */
    uint8_t unk_1b;        /* +0x03: unknown, 0; cleared by new-game init [guessed] */
    uint8_t unk_1c;        /* +0x04: unknown, set to 1 when a new game starts
                            * (writer 5000:0024 in new-game trace) [guessed] */
    uint16_t turn;         /* +0x05: battle turn, set to 1 at battle start
                            * (6000:218D), counts up; 1->2->3 seen [likely] */
    uint8_t battle_phase;  /* +0x07: battle side flag, 0 at battle start
                            * (6000:2193), toggles 0/1; value 1 seen on a
                            * PLAYER PHASE screen, so polarity unclear [guessed] */
    uint8_t units_active;  /* +0x08: own units still in action, recounted by
                            * c000:BA92 over 49 unit records [likely] */
    uint8_t units_start;   /* +0x09: own units at battle start, counted by
                            * c000:C2A9 during battle setup [likely] */
    uint8_t units_pct;     /* +0x0A: 100*active/start, computed by c000:BAC4 [confirmed] */
    uint8_t unk_23[2];     /* +0x0B: unknown, 0 [guessed] */
    uint8_t unk_25;        /* +0x0D: unknown, 0x20 from new game (5000:0103) [guessed] */
    uint8_t unk_26;        /* +0x0E: unknown, 0x20 from new game (5000:010F) [guessed] */
    uint16_t day_index_a;  /* +0x0F: day counter part A; (A+B) indexes the ROM
                            * calendar table in c000:B9A3 [likely] */
    uint16_t day_index_b;  /* +0x11: day counter part B [likely] */
    uint16_t days_left;    /* +0x13: days left ("after N days" on load screen);
                            * from ROM table b000:05A8 via c000:B9A3 [confirmed] */
    uint16_t year;         /* +0x15: calendar year, e.g. 2199 [confirmed] */
    uint8_t month;         /* +0x17: calendar month [confirmed] */
    uint8_t day;           /* +0x18: calendar day [confirmed] */
    uint8_t unk_31[2];     /* +0x19: unknown, 0 [guessed] */
    uint8_t unk_33;        /* +0x1B: unknown, 0xFF from new-game init [guessed] */
    uint8_t unk_34[0x91];  /* +0x1C: unknown, 0 in every save checked [guessed] */
    uint8_t stage_flags[0x20]; /* +0xAD: per-stage flags; index from ROM table
                            * c000:B8F0[stage] set to 1 by c000:4177; entry 1
                            * is also set by new-game init [likely] */
    uint8_t cleared_flag;  /* +0xCD: game-cleared flag; when set, d000:0822 sets
                            * all 16 unlock flags and menus gain entries [likely] */
    uint8_t unlock_flags[0x10]; /* +0xCE: 16 unlock flags (3 set at new game:
                            * entries 0,1,8) [likely] */
    uint8_t unk_f6[0x19];  /* +0xDE: unknown, 0 [guessed] */
    uint8_t flag_13dd_copy;/* +0xF7 (file 0x10F): copy of live byte 1000:13DD
                            * (always 1), stored by the writer [likely] */
    uint8_t flag_13de_copy;/* +0xF8 (file 0x110): copy of live byte 1000:13DE;
                            * 0 on load triggers extra init 4000:662D [likely] */
} yamato_block_a; /* 0xF9 bytes */

/* Fleet block: file +0x101, 0xA4 bytes = live RAM 1000:14D8-157B. */
typedef struct {
    uint8_t unk_111;       /* +0x00 (file 0x111): unknown, 0xFF from early
                            * stage 1 [guessed] */
    uint16_t materials;    /* +0x01: MATERIALS resource; load screen 4000:8546
                            * shows it, c000:433E reads the live copy [confirmed] */
    uint8_t crew;          /* +0x03: CREW count, 114 at new game (6000:1DC5
                            * stores 0x72); load screen 4000:84EF [confirmed] */
    uint8_t lost;          /* +0x04: LOST count; load screen 4000:851C [confirmed] */
    uint8_t unk_116[0x1A]; /* +0x05: unknown, 0 [guessed] */
    uint8_t unk_130[7];    /* +0x1F: unknown, set to 06 01 00 08 08 08 08 by
                            * new-game init 6000:1DC5 [guessed] */
    uint8_t unk_137[0x66]; /* +0x26: unknown, 0 [guessed] */
    uint8_t ship_slots[0x16]; /* +0x8C: 22-entry ship->unit table, 0xFF = no
                            * unit; c000:BEDF fills 0xFF, c000:C325 assigns [likely] */
    uint16_t unk_1b3;      /* +0xA2: unknown, cleared by c000:4333 [guessed] */
} yamato_block_b; /* 0xA4 bytes */

/* One save file: FILE1 at 0x0010, FILE2 at 0x01B5, backups at 0x035A/0x04FF.
 * Written by c000:CB3D (BL = 0/1), validated by c000:CAC6, loaded by
 * c000:CC4D. Valid only if check matches AND magic is "YAMATO". */
typedef struct {
    uint16_t check;        /* ^XOR | sum<<8 over the 0x1A3 bytes after it [confirmed] */
    char magic[6];         /* "YAMATO" [confirmed] */
    yamato_block_a a;      /* +0x08 [confirmed as a block] */
    yamato_block_b b;      /* +0x101 [confirmed as a block] */
} yamato_file; /* 0x1A5 bytes */

/* Suspend (mid-battle quick save) record at 0x06A4, 0xCF0 bytes.
 * Written by c000:CE9C, validated by c000:CE5A, loaded by c000:CF2B. */
typedef struct {
    uint16_t check;        /* ^XOR | sum<<8 over the 0xCEE bytes after it [confirmed] */
    char magic[6];         /* "YAMATO"; when valid the title offers resume [confirmed] */
    yamato_block_a a;      /* +0x08: same layout as a file [confirmed] */
    yamato_block_b b;      /* +0x101: same layout as a file [confirmed] */
    uint8_t battle[0xB4B]; /* +0x1A5: battle/map state = RAM 1000:1697-21E1
                            * (unit records etc.); internal layout not decoded,
                            * resuming restores the battle [confirmed as a block] */
} yamato_suspend; /* 0xCF0 bytes */

/* Whole cartridge SRAM image. */
typedef struct {
    uint8_t unused_head[0x10]; /* 0x0000: zero, never read (boot trace starts
                                * at 0x0010) [likely] */
    yamato_file file1;     /* 0x0010 [confirmed] */
    yamato_file file2;     /* 0x01B5 [confirmed] */
    yamato_file file1_backup; /* 0x035A: mirror of FILE1 [confirmed] */
    yamato_file file2_backup; /* 0x04FF: mirror of FILE2 [confirmed] */
    yamato_suspend suspend;   /* 0x06A4 [confirmed] */
    uint8_t work_memory[0x6C6C]; /* 0x1394-0x7FFF: not save data; the game's
                                * working memory (live blocks at 0x13DF/0x14D8/
                                * 0x1697) [confirmed] */
} yamato_sram; /* 0x8000 bytes */

#pragma pack(pop)

#endif /* YAMATO_SAVE_H */
