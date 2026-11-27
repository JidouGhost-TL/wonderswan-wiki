/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Final Fantasy, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Final Fantasy (WonderSwan, Japan) - cartridge SRAM save format.
 *
 * 32 KiB SRAM image. Header texts at 0x10/0x20, eight 0x300-byte slots at
 * 0x30+n*0x300, per-slot word-sums at 0x1bb2, a one-shot suspend record at
 * 0x1830 with its sum at 0x1bc2, last-used-slot byte at 0x1bca.
 * Each slot is "F1" + a raw copy of RAM 0x0600..0x08ba (0x2bb bytes,
 * last byte never written) + zero padding.
 * The console's internal EEPROM is not used by this game.
 *
 * Confidence per field: confirmed / likely / guessed (see evidence notes).
 */
#ifndef FF1_WSC_SAVE_H
#define FF1_WSC_SAVE_H

#include <stdint.h>

/* All structs map byte-exact onto the image: no padding allowed. */
#if defined(_MSC_VER)
#define FF1_PACKED
#pragma pack(push, 1)
#else
#define FF1_PACKED __attribute__((packed))
#endif

/* One party member: 0x58 bytes. Member k of a slot lives at
 * slot+0x15d+(k-1)*0x58. NOTE: the last byte of member 4 (RAM 0x08ba) is
 * never written to the card (the writer copies whole 16-bit words). */
typedef struct {
    uint8_t job;            /* +0x00: job id (0 = fighter, 1 = thief seen).
                               confirmed: drives list sprite (b000:4012:
                               index*0x58 -> class -> sprite c000:8b5c);
                               screen shows green thieves / red fighters and
                               stats match the classic job base values. likely
                               for the id mapping itself (one save). */
    uint16_t status;        /* +0x01: status condition bits, 0 = healthy. likely:
                               code tests bit 2 (testw $4 at member+1). */
    uint8_t level;          /* +0x03: level (1 in the natural save). likely:
                               matches LV 1 on screen; no level-up code traced. */
    uint32_t exp;           /* +0x04: probably experience points (0 at start).
                               guessed: zero in every record seen. */
    uint16_t hp;            /* +0x08: current HP. confirmed: matches the HP
                               numbers on screen; battle code decrements
                               member+8 (decw 0x763(si)). */
    uint16_t max_hp;        /* +0x0a: maximum HP. likely: equals HP at full
                               health on screen. */
    uint8_t str_;           /* +0x0c: strength. likely: thief 5 / fighter 20 */
    uint8_t agi;            /* +0x0d: agility. likely: thief 10 / fighter 5 */
    uint8_t int_;           /* +0x0e: intelligence. likely: thief 5 / fighter 1 */
    uint8_t vit;            /* +0x0f: vitality. likely: thief 5 / fighter 10 */
    uint8_t luck;           /* +0x10: luck. likely: thief 15 / fighter 5.
                               (All five match the classic job start values.) */
    uint8_t attack;         /* +0x11: attack power. likely */
    uint8_t hit_rate;       /* +0x12: hit rate. likely */
    uint8_t defence;        /* +0x13: defence. likely */
    uint8_t evasion;        /* +0x14: evasion. likely */
    uint8_t magic_def;      /* +0x15: magic defence. likely:
                               (thief 2,5,0,58,15; fighter 10,10,0,53,15 -
                               values derived from the stats.) */
    uint8_t name[4];        /* +0x16: name, 4 chars game text code
                               (0x00 = hiragana A, 0xFB = blank).
                               confirmed: bytes match the names on screen for
                               all four members; ROM defaults use 00/01/02/03. */
    uint8_t name_end;       /* +0x1a: 0xFF end mark. confirmed: present in all
                               4 natural + 4 ROM-default records. */
    uint8_t unk_1b;         /* +0x1b: 0x02 for mage jobs in the ROM defaults,
                               0 otherwise. guessed: possibly starting magic. */
    uint8_t unk_1c_22[7];   /* +0x1c: zero in every record seen. guessed. */
    uint8_t unk_23;         /* +0x23: 0x02 for mage jobs in the ROM defaults,
                               0 otherwise. guessed: possibly starting magic. */
    uint8_t unk_24_47[0x24];/* +0x24: zero at LV1 with no equipment or magic;
                               probably equipment, spells and MP. guessed. */
    uint8_t empty_marks[16];/* +0x48: sixteen 0xFF bytes (empty-entry marks,
                               probably a spell list). guessed. */
} FF1_PACKED ff1_member;               /* sizeof = 0x58 */

/* Save slot body = RAM 0x0600..0x08ba (0x2bb bytes). The writer copies whole
 * words (0x15d words = 0x2ba bytes), so the very last byte (member 4's final
 * 0xFF mark) is never written and always reads 0 in the file. */
typedef struct {
    uint8_t world_x;        /* RAM 0600: world-map X. likely: 0x92 at new
                               game, 0x91 in the Cornelia save; read by map
                               code 7000:69c2; script variable. */
    uint8_t world_y;        /* RAM 0601: world-map Y. likely: 0x99 -> 0x9c. */
    uint8_t map_id;         /* RAM 0602: current map number (0 at new game,
                               0x3b = Cornelia town in the save). confirmed:
                               read as the map number by ~10 sites in bank
                               7000 and fed to the place-name display
                               (b000:3fe8 -> 8000:5366). */
    uint8_t unk_603;        /* RAM 0603: unknown (0). guessed: script var. */
    uint8_t map_x;          /* RAM 0604: X inside the current map. confirmed:
                               step handler reads/writes it with bounds checks
                               (f000:7f89..8121); place-name input. */
    uint8_t map_y;          /* RAM 0605: Y inside the current map. confirmed:
                               same handler (0x0c,0x09 in the save). */
    uint8_t unk_606;        /* RAM 0606: unknown (0). guessed. */
    uint8_t vehicle_xy[4];  /* RAM 0607-060a: two coordinate pairs, unchanged
                               since new game (0xcb,0x92 / 0xd6,0xe6);
                               probably ship and airship positions. guessed. */
    uint8_t unk_60b;        /* RAM 060b: unknown (0), but read together with
                               the map id/position to pick the displayed place
                               name (b000:3fff). likely a place selector. */
    uint8_t chest_flags[0x20]; /* RAM 060c: 256 opened-chest bits, flag k =
                               byte k/8 bit k%8. confirmed: tested by the
                               coordinate-matching routine f000:3ca1, set
                               right before the item grant f000:4e5c. */
    uint8_t event_flags[0x20]; /* RAM 062c: 256 story/event bits, same layout.
                               confirmed: test 8000:69dc / set-clear 8000:6a02
                               fully decoded; flag 199 set in the save; shop
                               sets flag 0x2a (8000:f16f). Per-flag meanings
                               mostly unknown. */
    uint8_t settings[0x10]; /* RAM 064c: settings; byte 0 bit flags (0xa7 at
                               new game; bit 0 set by boot defaults, bit 3
                               tested by menu/battle code), then 03 02 00 07
                               01, rest 0. likely. */
    uint8_t unk_65c[2];     /* RAM 065c: unknown (0). guessed. */
    uint16_t text_colour;   /* RAM 065e: text colour 0x0fff (white, 4 bits per
                               R/G/B), set by 7000:073d. likely. */
    uint8_t unk_660;        /* RAM 0660: setting byte, 0 at new game, read by
                               screen code (f000:8516, c000:3adf). guessed. */
    uint16_t window_palette[8]; /* RAM 0661: window palette, 4 bits per R/G/B,
                               from the ROM default (0000 0332 ... 0339).
                               likely: copied by 7000:073d. */
    uint8_t key_items[0x20];/* RAM 0671: key item ids (< 0x20), 0 = free.
                               confirmed: add 7000:0be0 / remove 7000:0c47. */
    struct FF1_PACKED { uint8_t id, count; } bag[86]; /* RAM 0691: item bag, ids >= 0x20,
                               count capped at 99, id 0 = free. confirmed:
                               same add/remove routines (cap 0x63). */
    uint32_t gil;           /* RAM 073d: money. confirmed: 370 on screen (400
                               at new game minus the 30-gil inn fee); add
                               7000:0b99 / subtract 7000:0bc5 cap 999999;
                               script take/give opcodes f000:5d15/5d26. */
    uint32_t steps;         /* RAM 0741: steps walked (53 in the save).
                               confirmed: incremented once
                               per map step (f000:8007/8121 -> 8141), capped
                               at 999999 like gil; shown with a ポ suffix. */
    uint8_t time_h;         /* RAM 0745: play-time hours 0-99. confirmed. */
    uint8_t time_m;         /* RAM 0746: minutes. confirmed: 00:02 on screen. */
    uint8_t time_s;         /* RAM 0747: seconds. confirmed. */
    uint8_t time_f;         /* RAM 0748: 1/75 s ticks. confirmed: tick
                               f000:102c (75/60/60/99 rollover); the only
                               bytes differing between two saves 590 frames
                               apart (5 s 30 f -> 13 s 20 f). */
    uint8_t vehicle_cache;  /* RAM 0749: bit flags caching 4 story flags for
                               the world-map vehicle icons (flag 0x13 -> bit
                               0, 0x11 -> bit 1, 0x22 -> bit 2, 0x1d -> bit
                               3; d000:1f9a). likely. 0 in the save. */
    uint8_t unk_74a;        /* RAM 074a: unknown (0). guessed. */
    uint8_t table_74b[0x10];/* RAM 074b: 16-byte table copied whole to/from a
                               work area (f000:d8e0/d8ff); new-game bytes 2, 5
                               and 8 are 2, 4, 6. guessed. */
    ff1_member party[4];    /* RAM 075b: four party members. confirmed. */
} FF1_PACKED ff1_slot_body;            /* sizeof = 0x2bb (last byte unwritten) */

typedef struct {
    char magic[2];          /* "F1" = used slot; 00 00 = EMPTY. confirmed. */
    ff1_slot_body body;     /* Copy of RAM 0600..08ba (last byte: see above). */
    uint8_t pad[0x43];      /* Zero padding. confirmed. */
} FF1_PACKED ff1_slot;                 /* sizeof = 0x300 */

typedef struct {
    uint8_t unused_head[0x10]; /* 0x0000: always zero. confirmed. */
    char signature[0x10];   /* 0x0010: "FF1_SAVE_VER_008", checked at power-on;
                               mismatch wipes and re-formats. confirmed. */
    char cart_id[0x10];     /* 0x0020: "FF1DG-SRAM_ID/01", second power-on
                               check. confirmed. */
    ff1_slot slots[8];      /* 0x0030: eight slots. confirmed. */
    struct {
        char magic[2];      /* 0x1830: "F1" when a suspend record exists. */
        uint8_t data[0x368];/* 0x1832: longer game-state copy (from RAM 0x3800,
                               loaded back to RAM 0x0600, erased after load).
                               likely: code paths decoded, never seen with
                               data in a natural save. */
        uint8_t pad[0x16];  /* Zero padding. */
    } FF1_PACKED suspend;              /* sizeof = 0x380 */
    uint16_t header_check;  /* 0x1bb0: word sum of 0x0020..0x1baf, written only
                               when formatting (always 0x0125); NO code checks
                               it (f000:12cc has zero callers). confirmed. */
    uint16_t slot_checks[8];/* 0x1bb2: per-slot word sums over the full 0x300
                               bytes including "F1". confirmed: recomputed on
                               every valid slot seen. */
    uint16_t suspend_check; /* 0x1bc2: word sum of 0x1830..0x1baf. confirmed. */
    uint8_t unk_1bc4[6];    /* 0x1bc4: always zero, no writer. guessed. */
    uint8_t last_slot;      /* 0x1bca: slot number 0-7 of the last save; the
                               lists open with the cursor on it. confirmed:
                               written after each save (f000:11d6), read for
                               the cursor (f000:11c2 <- b000:06d5). */
    uint8_t unused_tail[0x6435]; /* 0x1bcb: always zero. confirmed. */
} FF1_PACKED ff1_sram;                 /* sizeof = 0x8000 */

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif
