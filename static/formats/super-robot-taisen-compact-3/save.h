/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Super Robot Taisen Compact 3, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Super Robot Taisen Compact 3 (WonderSwan, Japan Rev 6).
 * Medium: 32 KiB cartridge SRAM (battery-backed). Console internal EEPROM unused.
 * All multi-byte integers are little-endian. Confidence per field:
 * confirmed / likely / guessed (see the save map page on the wiki for evidence).
 */
#ifndef SRT_COMPACT3_SAVE_H
#define SRT_COMPACT3_SAVE_H

#include <stdint.h>

/* Game text: katakana byte 0x3D + gojuon index (0x3D=ア ... 0x6F=ォ),
 * 0xBD=ー, 0xC0='=', 0xF0=dakuten prefix for next kana, 0xFF=terminator. */

/* One battle-map unit: 62 bytes, 42 records. RAM source: e000. (likely) */
typedef struct {
    uint8_t flags;          /* +0x00 status bits; bit 0x20 = acted this turn (likely) */
    uint8_t usage;          /* +0x01 0x80 = record in use (0x00 = empty slot) (likely) */
    uint8_t reserved1[4];   /* +0x02 zeros (guessed) */
    uint8_t template_id;    /* +0x06 unit template id (players small, enemies 0xAx) (likely) */
    uint8_t reserved2;      /* +0x07 zero (guessed) */
    uint8_t template_copy;  /* +0x08 template id again (likely) */
    uint8_t pilot_index;    /* +0x09 index into the 72-record pilot table (likely) */
    uint8_t link_id;        /* +0x0A roster/link id (0xFF for enemies) (guessed) */
    uint8_t sep_ff;         /* +0x0B always 0xFF (guessed) */
    uint8_t phase;          /* +0x0C phase/status byte (guessed) */
    uint8_t reserved3[4];   /* +0x0D zeros (guessed) */
    uint8_t x;              /* +0x11 map column (confirmed) */
    uint8_t y;              /* +0x12 map row (confirmed) */
    uint16_t hp;            /* +0x13 hit points (likely) */
    uint8_t en;             /* +0x15 energy (likely) */
    uint8_t reserved4;      /* +0x16 zero (guessed) */
    uint16_t max_hp;        /* +0x17 max hit points (likely) */
    uint8_t max_en;         /* +0x19 max energy (likely) */
    uint8_t reserved5[4];   /* +0x1A zeros (guessed) */
    uint8_t ammo[8];        /* +0x1E per-weapon ammo counts (likely) */
    uint8_t combat_counter; /* +0x26 rises in combat (experience-ish) (guessed) */
    uint8_t reserved6[5];   /* +0x27 zeros (guessed) */
    uint8_t ff_block[5];    /* +0x2C always 0xFF (guessed) */
    uint8_t turn_order;     /* +0x31 action order on the map (likely) */
    uint8_t wave[4];        /* +0x32 nonzero on idle second-wave enemies (guessed) */
    uint8_t last_opp[2];    /* +0x36 changes after combat (guessed) */
    uint8_t unk_38;         /* +0x38 always 0x0F (guessed) */
    uint8_t side[2];        /* +0x39 0x01,0x01 player / 0x02,0x02 enemy (likely) */
    uint8_t reserved7[3];   /* +0x3B zeros (guessed) */
} srt3_map_unit; /* sizeof = 62 */

/* One pilot on the map: 33 bytes, 72 records. RAM source: ea2c. (likely) */
typedef struct {
    uint8_t unk00[4];       /* +0x00 (guessed) */
    uint8_t exp;            /* +0x04 rises after combat (experience-ish) (guessed) */
    uint8_t unk05[2];       /* +0x05 (guessed) */
    uint8_t morale;         /* +0x07 morale, starts at 100 (likely) */
    uint8_t unk08[25];      /* +0x08 (guessed) */
} srt3_map_pilot; /* sizeof = 33 */

/* Persistent roster A: 20 bytes, 70 records. RAM source: 2a2e. (guessed) */
typedef struct {
    uint8_t present;        /* +0x00 0x01 on joined robots (guessed) */
    uint8_t index;          /* +0x01 own record index (guessed) */
    uint8_t unk02[18];      /* +0x02 (guessed) */
} srt3_roster_a; /* sizeof = 20 */

/* Persistent roster B: 35 bytes, 70 records. RAM source: 2fa6. (guessed) */
typedef struct {
    uint8_t tag;            /* +0x00 0x08 (guessed) */
    uint8_t index;          /* +0x01 record index (guessed) */
    uint8_t unk02[33];      /* +0x02 (guessed) */
} srt3_roster_b; /* sizeof = 35 */

/* Hero/robot names: 0x42 bytes (mech 0x1B, hero 0x1A, nickname 0xD). (confirmed) */
typedef struct {
    uint8_t mech[0x1B];     /* robot name, game charset, 0xFF-terminated (confirmed) */
    uint8_t hero[0x1A];     /* hero full name (confirmed) */
    uint8_t nickname[0x0D]; /* hero nickname (confirmed) */
} srt3_names;

/* In-battle save (file 0): SRAM 0x0004-0x2652. Written by b000:c010 + d000:c8f2. */
typedef struct {
    uint32_t funds;             /* 0x0004 money, cap 9,999,999 (likely) */
    uint32_t total_earned;      /* 0x0008 money earned over the game (likely) */
    uint32_t funds_at_map_start;/* 0x000C money when the map began (likely) */
    uint16_t stage;             /* 0x0010 map/scenario number (guessed) */
    uint16_t stage_flags;       /* 0x0012 map state; bit 0x400 set on resume (guessed) */
    uint16_t turn;              /* 0x0014 map turn, from 0 (likely) */
    uint8_t block_08f2[0x20];   /* 0x0016 battle state from RAM 08f2 (guessed) */
    uint8_t cursor_y;           /* 0x0036 map cursor row (confirmed) */
    uint8_t cursor_x;           /* 0x0037 map cursor column (confirmed) */
    uint8_t block_08af[0x0C];   /* 0x0038 battle state (guessed) */
    uint16_t words_0268[2];     /* 0x0044 two words (guessed) */
    uint8_t view_y;             /* 0x0048 map scroll row (likely) */
    uint8_t view_x;             /* 0x0049 map scroll column (likely) */
    uint8_t block_013c[0x16];   /* 0x004A battle state (guessed) */
    /* 0x004F packs two nibbles: low = RAM 29d1, high = RAM 396b (confirmed) */
    uint8_t block_015f[0x0C];   /* 0x0060 battle state from RAM 015f (guessed) */
    uint16_t total_turns;       /* 0x006C turns over the whole game (likely) */
    uint8_t block_0912[0x20];   /* 0x006E 32-byte block, also in normal saves (guessed) */
    uint16_t scenario;          /* 0x008E scenario number (guessed) */
    srt3_map_unit units[42];    /* 0x0090 map units (likely) */
    srt3_map_pilot pilots[72];  /* 0x0ABC map pilots (likely) */
    srt3_roster_a roster_a[70]; /* 0x1404 persistent roster, likely robots (guessed) */
    srt3_roster_b roster_b[70]; /* 0x197C persistent roster, likely pilots (guessed) */
    uint8_t map_data[0x22D];    /* 0x230E map state from RAM f374 (guessed) */
    uint8_t block_f5a1[0x1C];   /* 0x253B block from RAM f5a1 (guessed) */
    srt3_names names;           /* 0x2557 hero/robot names (confirmed) */
    uint8_t bytes_0963[3];      /* 0x2599 three single bytes (guessed) */
    uint8_t block_2371[0x93];   /* 0x259C battle state (guessed) */
    uint8_t byte_3944;          /* 0x262F from RAM 3944 (guessed) */
    uint8_t byte_39a8;          /* 0x2630 from RAM 39a8 (guessed) */
    uint8_t bytes_0251[3];      /* 0x2631 from RAM 0251-0253 (guessed) */
    uint8_t block_394c[0x1B];   /* 0x2634 27 bytes; last 11 (0x2644-0x264E)
                                   are outside the file sum, inside global (guessed) */
    uint16_t magic;             /* 0x264F 0x007B = present, 0xFFFF = none (confirmed) */
    uint16_t checksum;          /* 0x2651 sum16 of words 0x0004-0x2643 (confirmed) */
} srt3_battle_save;

/* Between-maps save (files 1-3): 0xFA5 bytes at 0x2653/0x35F8/0x459D. Code-only:
 * never observed filled; offsets from ROM tables d000:c860-c8cf. */
typedef struct {
    uint32_t funds;             /* +0x000 money (likely) */
    uint32_t total_earned;      /* +0x004 total earned (likely) */
    uint16_t total_turns;       /* +0x008 total turns (likely) */
    uint8_t block_0912[0x20];   /* +0x00A (guessed) */
    uint16_t scenario;          /* +0x02A scenario number (guessed) */
    srt3_roster_a roster_a[70]; /* +0x02C (guessed) */
    srt3_roster_b roster_b[70]; /* +0x5A4 (guessed) */
    uint8_t block_f5a1[0x1C];   /* +0xF36 (guessed) */
    srt3_names names;           /* +0xF52 (likely) */
    uint8_t bytes_0963[3];      /* +0xF94 (guessed) */
    uint8_t unused[0x0A];       /* +0xF97 never written (likely) */
    uint16_t magic;             /* +0xFA1 0x007B = present (likely) */
    uint16_t checksum;          /* +0xFA3 sum16 of first 0xFA0 bytes (likely) */
} srt3_normal_save;

/* Whole 32 KiB SRAM image. */
typedef struct {
    uint16_t global_magic;      /* 0x0000 format marker 0x007B (confirmed) */
    uint16_t global_checksum;   /* 0x0002 sum16 of 0x0004-0x5533 (confirmed) */
    srt3_battle_save battle;    /* 0x0004 battle save incl. its marker+sum */
    srt3_normal_save files[3];  /* 0x2653 three normal saves */
    uint16_t global_magic_copy; /* 0x5542 second format marker (confirmed) */
    uint16_t global_checksum_copy; /* 0x5544 second global sum (confirmed) */
    uint16_t extra_39b1[8];     /* 0x5546 battle extras, no checksum (guessed) */
    uint8_t extra_08bb_b;       /* 0x5556 battle extra byte (guessed) */
    uint16_t extra_08bb_w[5];   /* 0x5557 battle extra words (guessed) */
    uint8_t work_5561[0x4C9];   /* 0x5561 scratch, not save data (likely) */
    uint8_t flags_5a2a[0x200];  /* 0x5A2A 0xFF-filled flag area (guessed) */
    srt3_names live_names;      /* 0x5C2A live hero/robot names (confirmed) */
    uint8_t work_5c6c[0x2394];  /* 0x5C6C scratch, not save data (likely) */
} srt3_sram;

#endif /* SRT_COMPACT3_SAVE_H */
