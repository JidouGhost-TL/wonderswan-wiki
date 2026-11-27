/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of SD Gundam G Generation - Gather Beat (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: SD Gundam G Generation - Gather Beat (WonderSwan, Japan).
 * Medium: cartridge SRAM, 32 KiB. Slots at file offsets 0x5000/0x6000/0x7000
 * (segment 0x1500, n*0x1000); 0x0000-0x4FFF is work memory (not saved, but the
 * save is copied from it). All multi-byte values little-endian.
 * Confidence per field: [confirmed] code + observed, [likely] code or strong
 * diff evidence, [guessed] weak evidence. See the save map page on the wiki.
 */
#ifndef GATHER_BEAT_SAVE_H
#define GATHER_BEAT_SAVE_H

#include <stdint.h>

/* All structs map raw save bytes: no padding. */
#if defined(_MSC_VER)
#define GB_PACKED
#pragma pack(push, 1)
#else
#define GB_PACKED __attribute__((packed))
#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif

/* ---- map unit record (58 per battle-layout file) ---- */
typedef struct {
  uint8_t unit_id;      /* [confirmed] caller-assigned id; key into RAM table
                           0x1C9C (alloc 7000:2ec5, rebuilt on load 8000:b7c3).
                           Ship/group keys are > 0x32 (0x33 here). */
  uint8_t x;            /* [confirmed] map column (27da stores spawn coords) */
  uint8_t y;            /* [confirmed] map row; (0xFF,0xFF) = not deployed */
  uint8_t pilot_char;   /* [likely] pilot character id; matches character-list
                           byte 0 (4/4 observed). 0x04 on the pilotless ship. */
  uint8_t unk_04;       /* [unknown] 0-4 on player units, 5/6 by enemy type */
  uint8_t unk_05;       /* [unknown] 1, 2, or 4 */
  uint8_t unk_06;       /* [unknown] 3 or 4 */
  uint8_t spawn_flags;  /* [unknown] bits from spawn spec (7000:27da): bit7 if
                           spec bit5, bit6 if spec bit8. Observed 0x00/80/C0. */
  uint8_t unk_08;       /* [unknown] 1; 3 then 2 on units that fought */
  uint8_t unk_09;       /* [unknown] always 0 observed */
  uint8_t link_0a;      /* [guessed] formation leader unit id: usually own id;
                           stacked enemies shared one id (07, then 06 after
                           unit 07 died); ship holds group id 0x33 */
  uint8_t unk_0b;       /* [unknown] 0 (6 on one damaged enemy) */
  uint8_t unk_0c;       /* [unknown] 0 (8 on one damaged enemy) */
  uint8_t reserved_0d[3]; /* [unknown] always 0 observed */
  uint8_t ammo[4];      /* [confirmed] remaining shots per weapon slot;
                           0xFF = unlimited, 0x00 = no weapon. Matches the
                           battle weapon screen exactly (7/FF/12). */
  uint8_t reserved_14[2]; /* [unknown] always 0 observed */
  uint8_t unk_16;       /* [unknown] 0; 1 on the unit that fought first */
  uint8_t reserved_17[3]; /* [unknown] always 0 observed */
  uint8_t move_guess;   /* [guessed] movement range (players 7-10, enemies 5;
                           static per unit; no code proof yet) */
  uint8_t reserved_1b[2]; /* [unknown] always 0 observed */
  uint16_t hp;          /* [confirmed] current hit points (from unit-data
                           table at spawn 7000:27da; falls in battle) */
  uint16_t flags;       /* bit15 [confirmed] 1 = free record (7000:2ec5);
                           bit14 [confirmed] 1 = deployed (0 while at FF,FF);
                           bit12 [confirmed] RAM-only, cleared on save;
                           bit3 [likely] 1 = destroyed (set on kill, HP 0);
                           bit1 [likely] enemy side; bit0+bit2 ship only;
                           bits 6,7,13 change in battle [unknown] */
  uint16_t flags2;      /* [unknown] bit15 set for some spawn types
                           (7000:27da); bit4 seen on units that fought,
                           bit5 on one enemy */
  uint16_t last_dmg;    /* [likely] damage taken in the last battle
                           (exact max-current after each fight: 314, 204,
                           240; 0 when unhit) */
  uint16_t unk_25;      /* [unknown] 0; nonzero on 3 enemies, rises on death */
  uint16_t unk_27;      /* [unknown] 0; 103/264/265 on 3 enemies */
  uint8_t unk_29;       /* [unknown] 0; 1 (4 after death) on 3 enemies */
  uint8_t unk_2a;       /* [unknown] always 0 observed */
  uint16_t unk_2b;      /* [unknown] 0 (0x47 on one enemy) */
  uint16_t unk_2d;      /* [unknown] always 0 observed */
  uint16_t link_index;  /* [confirmed] owned-unit entry (kind 0) or ROM
                           fixed-unit index (kind 1). RAM holds a far pointer;
                           converted by 7000:9d4d on save, 7000:9d94 on load */
  uint16_t link_kind;   /* [confirmed] 0 = player's unit, 1 = fixed/ROM unit */
} GB_PACKED gb_map_unit; /* 0x33 bytes */

/* ---- player-owned unit entry (64 max) ---- */
typedef struct {
  uint8_t kind;         /* [confirmed] unit kind id (7000:bc32 byte 0) */
  uint8_t level;        /* [confirmed] level 1-30 (7000:bd42 clamps) */
  uint8_t pilot;        /* [confirmed] pilot index into character list,
                           0xFF = none (mutual link, 7000:5baf) */
  uint8_t status;       /* bit7 [confirmed] 1 = in reserve (pilot dropped);
                           bit6 [confirmed] level += force average (7000:bcf8);
                           other bits [unknown] 0 observed */
  uint32_t exp;         /* [confirmed] experience (stage-end shares added in
                           a000:f42f; +352 observed for a kill) */
} GB_PACKED gb_owned_unit; /* 8 bytes */

/* ---- character/pilot entry (128 max) ---- */
typedef struct {
  uint8_t char_id;      /* [confirmed] id from ROM table (7000:de21) */
  uint8_t unit;         /* [confirmed] assigned owned-unit index,
                           0xFF = unassigned (7000:5baf/7000:dde6) */
  uint8_t group;        /* [likely] owning group id, 0xFF = none
                           (set from group byte 0 in 7000:5baf) */
} GB_PACKED gb_character; /* 3 bytes */

/* ---- group entry (4 max) ---- */
typedef struct {
  uint8_t group_id;     /* [confirmed] id; lookup key (7000:4cb9) */
  uint8_t unk_01;       /* [unknown] 0x04, set once at new game (7000:041c) */
  uint8_t members;      /* [confirmed] member count (7000:4b5e/5baf) */
  uint8_t ship;         /* [confirmed] mothership owned-unit index
                           (7000:b5bd; 0xFF = none) */
  uint8_t member[5];    /* [likely] member character indexes (7000:5baf) */
} GB_PACKED gb_group; /* 9 bytes */

/* ---- battle-layout save file (turn byte != 0), 0x1000 bytes ---- */
typedef struct {
  char magic[2];        /* [confirmed] "GV" (written "ST" until CRC stored) */
  uint8_t stage;        /* [confirmed] stage number (1 = STAGE01 Side 7) */
  uint8_t turn;         /* [confirmed] battle turn 1-99; 0 selects the
                           between-stages short layout instead */
  uint16_t owned_count; /* [confirmed] owned_units used (from 0x0F28) */
  uint32_t supply;      /* [confirmed] supply points, cap 999999 */
  uint32_t bonus_b;     /* [likely] second per-stage supply bonus, added to
                           income at stage end (a000:f42f/f569); cleared at
                           stage start (7000:05cc); 0 in all saves seen */
  gb_map_unit map[58];  /* [mixed] +0x0E, see above */
  gb_owned_unit owned[64]; /* [confirmed] +0xB9C, from work 0x0F3A */
  uint16_t char_count;  /* [confirmed] +0xD9C characters used (max 128) */
  gb_character chars[128]; /* [mixed] +0xD9E, from work 0x1B1A */
  gb_group groups[4];   /* [mixed] +0xF1E, from work 0x2C58 */
  uint8_t stocks[44];   /* [likely] owned counts of 44 item types (shop buy
                           +1 via 7000:e143 cap 9, sell -1; a000:3ba3).
                           All 0 in saves seen. From work 0x0716. */
  uint8_t event_flags[96]; /* [likely] 768 story/event flag bits; byte 0
                           changed after a story kill. Bit 726 feeds the
                           file summary (7000:cd3f). From work 0x03A2. */
  uint8_t group_count;  /* [confirmed] +0xFCE groups used (max 4) */
  uint8_t view_x;       /* [likely] map scroll column (internal RAM 0x01B0) */
  uint8_t view_y;       /* [likely] map scroll row (internal RAM 0x01B2) */
  uint8_t cursor_x;     /* [likely] map cursor column (RAM 0x01A8) */
  uint8_t cursor_y;     /* [likely] map cursor row (internal RAM 0x01AA) */
  uint8_t list_c_count; /* [likely] +0xFD3 ids used below (max 15) */
  uint8_t list_c[15];   /* [guessed] one-byte ids (7000:e17d/e1aa); buying a
                           pilot removes one (a000:3ba3). Empty in all saves.
                           Possibly the shop pilot roster. */
  uint32_t stage_earn;  /* [likely] per-stage supply earnings, added to
                           supply at stage end (a000:f42f/f569); computed at
                           map setup in versus mode (7000:5672/596b);
                           always 0 in story mode. From work 0x0408. */
  uint16_t avg_level;   /* [confirmed] ceiling of average level of deployed
                           units (a000:dfdf); scales new/extra units
                           (7000:2f4a/7000:bcf8). Work 0x0756 u8 -> u16. */
  uint8_t cleared;      /* [likely] 1 = game cleared (4000:2e63); file list
                           shows an extra mark (8000:b4dd) */
  uint8_t mode;         /* [likely] 0 story, 1 link battle (4000:3320),
                           2 forced for stage 0x1B (8000:b7c3) */
  uint8_t entry_name[16]; /* [likely] name-entry buffer, default "##"
                           (7000:029e init, 7000:e1f5 name screen) */
  uint8_t unused[3];    /* [confirmed] not written; zero */
  uint16_t crc;         /* [confirmed] CRC-16/X-25 over +0x002..+0xFFD */
} GB_PACKED gb_battle_file; /* 0x1000 bytes */

/* Between-stages layout (turn == 0): same values packed in 0x800 bytes
 * (header +0..+0xD, owned +0x0E, chars +0x20E, groups +0x390, stocks +0x3B4,
 * flags +0x3E0, group_count +0x440, view/cursor +0x441..444, list_c +0x445,
 * stage_earn +0x455, avg_level +0x459, cleared +0x45B, mode +0x45C,
 * entry_name +0x45D, CRC-16/X-25 over +0x002..+0x7FD at +0x7FE), written
 * twice (+0x000 and +0x800; loader falls back to copy 2). [likely] from
 * code only (8000:c00c/8000:bab6): never observed in play. */

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif
