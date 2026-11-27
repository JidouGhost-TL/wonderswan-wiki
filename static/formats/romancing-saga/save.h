/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Romancing Sa-Ga (WonderSwan Color, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki. */
/* Romancing Sa-Ga (WonderSwan Color, Japan) - cartridge SRAM save format.
 *
 * 32 KB SRAM image. Bytes 0x10-0x3AEF hold the save data (header + 4 slots);
 * 0x0000-0x000F and 0x3AF0-0x3FFF are unused; 0x4000-0x7FFF is game work
 * memory (map buffers etc.), not save data. The console's internal EEPROM
 * is not used by this game. All multi-byte integers are little-endian.
 *
 * Each slot is a verbatim copy of the 0xEAC-byte game-state block kept in
 * work RAM at 0000:C60E-0000:D4B9 (writer c000:02d2, loader c000:036f).
 * Per-slot checksum: 16-bit sum of the 0xEAC slot bytes (c000:02d2/c000:1328
 * loop), stored at header offset 0x22+4n.
 *
 * Confidence tags: CONFIRMED (code + observed), LIKELY (code or strong
 * diff), GUESSED (pattern only). Evidence cites ROM CS:IP addresses.
 */
#ifndef ROMANCING_SAGA_SAVE_H
#define ROMANCING_SAGA_SAVE_H

#include <stddef.h>
#include <stdint.h>

#define RS_SRAM_SIZE   0x8000u
#define RS_SLOT_SIZE   0xEACu
#define RS_SLOT_COUNT  4u
#define RS_SIGNATURE   "ROMASAGA-R-1.0.0"

/* 1-byte game charset (partially decoded). Known pairs, proven against
 * on-screen text (save screen shows name + place):
 *   0x74=U+30D9 ベ  0x8A=U+3042 あ  0xBC=U+30A2 ア  0xBD=U+30A4 イ
 *   0xC8=U+30B9 ス  0xCF=U+30C8 ト  0xDA=U+30DE マ  0xE4=U+30EB ル
 * 0xFF pads/terminates names. All other bytes are not yet mapped. */

/* One character (party member or roster entry), 0x6C bytes. LIKELY/see below. */
typedef struct __attribute__((packed)) {
    uint8_t name[10];      /* +0x00 character name, game charset, 0xFF-padded
                              (roster copies from ROM may show 00 00 in the
                              last 2 bytes instead of FF FF). CONFIRMED */
    uint8_t char_id;       /* +0x0A character number; load list draws the
                              portrait from it (c000:04fe). LIKELY */
    uint8_t flags_b;       /* +0x0B flag bits (seen 0x00/0x40/0x80/0xC0).
                              GUESSED */
    uint16_t flags;        /* +0x0C status flags; bit 0x4000 is shown as a
                              marker in the load list (c000:056d). LIKELY */
    uint16_t hp;           /* +0x0E current HP (c000:0505). CONFIRMED */
    uint16_t hp_max;       /* +0x10 maximum HP (c000:050c). CONFIRMED */
    uint8_t unk_12[4];     /* +0x12 small per-character values. GUESSED */
    uint8_t stat_base[8];  /* +0x16 base attributes: strength, vitality,
                              dexterity, agility, intelligence, spirit, love,
                              charm (creation screen order; CONFIRMED) */
    uint8_t stat_cur[8];   /* +0x1E current attributes, restored from base by
                              c000:13c5. LIKELY */
    uint8_t unk_26[0x1F];  /* +0x26 zero for normal characters; record 18
                              (char 28) carries data here. GUESSED */
    uint16_t equip[12];    /* +0x45 equipment/carried items, 0xFFFF = empty;
                              exact slot/count layout not identified.
                              GUESSED */
    uint8_t unk_5d[9];     /* +0x5D 6x 0xFF, 2 zero bytes (10 10 / 0A 0A on
                              chars 16/17), 1 count-like byte. GUESSED */
    uint8_t tail[6];       /* +0x66 per-character values, first 2 bytes vary
                              (rest usually 0); cleared to 0 by c000:13c5 but
                              nonzero in saves. GUESSED */
} rs_char;

/* One save slot, 0xEAC bytes = RAM 0000:C60E-0000:D4B9. */
typedef struct __attribute__((packed)) {
    uint8_t y_assign[4];   /* +0x00 custom Y-button functions for Y1-Y4,
                              1-8 (1 menu, 2 items, 3 save, 4 reorder,
                              5 settings, 6 status, 7 map display, 8 map
                              move; default 7,8,1,6). Setter c000:0d16.
                              CONFIRMED */
    uint8_t unk_04[6];     /* +0x04 per-index value table (c000:0d4b read,
                              c000:0d63 write); all 0. GUESSED */
    uint8_t opt_sound;     /* +0x0A sound: 0 stereo, 1 mono (c000:0dab).
                              CONFIRMED */
    uint8_t opt_b_button;  /* +0x0B B-button walk speed: 0 normal, 1 fast
                              (c000:0ddf). CONFIRMED */
    uint8_t opt_y_layout;  /* +0x0C Y-button layout: 0 default, 1 custom
                              (c000:0e03). CONFIRMED */
    uint8_t unk_0d[0x13];  /* +0x0D zero. GUESSED */
    rs_char party[6];      /* +0x20 party members (c000:0595); unused zero.
                              CONFIRMED */
    rs_char roster[24];    /* +0x2A8 other characters (c000:05b4); index 19
                              empty. LIKELY */
    uint8_t order[6];      /* +0xCC8 formation number per party member
                              (c000:0625). LIKELY */
    uint16_t gold;         /* +0xCCE money, cap 9999 (c000:05ff). CONFIRMED */
    uint8_t jewels;        /* +0xCD0 jewels, cap 199 (e000:6d92). LIKELY */
    uint16_t map_id;       /* +0xCD1 map number; load list shows the place
                              name via ROM table (c000:04c7/e000:08ca).
                              CONFIRMED */
    uint8_t pos_x;         /* +0xCD3 map X (from F03D, e000:04e1). LIKELY */
    uint8_t pos_y;         /* +0xCD4 map Y (from F03F, e000:04e1). LIKELY */
    uint8_t unk_cd5[0x10]; /* +0xCD5 zero. GUESSED */
    uint16_t bag[64];      /* +0xCE5 item bag, 0xFFFF = empty (c000:11d4/
                              11ee). LIKELY */
    uint8_t event_flags[0xA0]; /* +0xD65 event/progress bits; bit 0x40 of
                              +0xD7A shown in load list (c000:055b). LIKELY */
    uint16_t map_e05;      /* +0xE05 map word from RAM E07B. LIKELY */
    uint8_t map_e07[2];    /* +0xE07 map bytes from RAM E07D/E07E. LIKELY */
    uint8_t unk_e09;       /* +0xE09. GUESSED */
    uint8_t msg_speed;     /* +0xE0A battle-message speed 0-9, default 5
                              (c000:0d7b). CONFIRMED */
    uint8_t unk_e0b[4];    /* +0xE0B. GUESSED */
    uint8_t map_obj[31][3];/* +0xE0F map objects from table E089 (+0x54/
                              +0x56/+0x59, stride 0x7B). LIKELY */
    uint8_t unk_e6c;       /* +0xE6C. GUESSED */
    uint8_t facing;        /* +0xE6D facing from RAM F042. LIKELY */
    uint8_t unk_e6e[0x17]; /* +0xE6E. GUESSED */
    uint8_t party_count;   /* +0xE85 party size, max 6 (c000:0625/04a1).
                              CONFIRMED */
    uint32_t play_time;    /* +0xE86 play time in frames, 75/s, cap
                              26999999 (c000:0f3d). CONFIRMED */
    uint8_t unk_e8a;       /* +0xE8A. GUESSED */
    uint8_t map_e8b;       /* +0xE8B map byte from RAM E07F. LIKELY */
    uint8_t map_obj2[31];  /* +0xE8C per-object byte (table +0x5A). LIKELY */
    uint8_t unk_eab;       /* +0xEAB last slot byte. GUESSED */
} rs_slot;

/* Whole SRAM image header + slots (offsets are file offsets). */
typedef struct __attribute__((packed)) {
    uint8_t unused_head[0x10]; /* 0x0000 zero. CONFIRMED */
    char signature[16];    /* 0x0010 "ROMASAGA-R-1.0.0"; mismatch wipes the
                              save area (c000:1257/1296). CONFIRMED */
    uint8_t last_slot;     /* 0x0020 last slot saved/loaded 0-3, list cursor
                              default (c000:034f/03f1/0408). CONFIRMED */
    uint8_t pad_21;        /* 0x0021 0xCC fill. CONFIRMED */
    struct __attribute__((packed)) { /* 0x0022 4 x (sum, used flag, pad). CONFIRMED */
        uint16_t checksum; /* byte sum of the 0xEAC slot bytes */
        uint8_t used;      /* 1 = holds a save */
        uint8_t pad;       /* 0xCC */
    } table[4];
    uint8_t pad_32[0x0E];  /* 0x0032 0xCC fill. CONFIRMED */
    rs_slot slots[4];      /* 0x0040 slots. CONFIRMED */
    uint8_t tail[0x510];   /* 0x3AF0 unused. CONFIRMED */
    uint8_t work[0x4000];  /* 0x4000 game work memory, NOT save data:
                              changes during play, never checksummed.
                              CONFIRMED */
} rs_sram;

#endif
