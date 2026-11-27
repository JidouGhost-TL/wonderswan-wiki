/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Final Fantasy IV, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Final Fantasy IV - cartridge SRAM save layout.
 *
 * Medium: cartridge SRAM, 32 KiB (256 Kbit), header save code 02.
 * The console's internal EEPROM is not used by this game.
 * SRAM is visible to the CPU at segment 0x1000 (offsets below are raw
 * image offsets, equal to segment-0x1000 offsets).
 * All multi-byte integers are little-endian. Text uses the game's own
 * font-page codes (not ASCII, not Shift-JIS), documented where known.
 *
 * Evidence key: code addresses are CS:IP with CS=segment (2000 runs with
 * ROM bank F2 mapped, i.e. ROM file offset 0x320000). "diff" = observed
 * difference between natural saves. Confidence: confirmed / likely / guessed.
 */

#ifndef FF4_JAPAN_SAVE_H
#define FF4_JAPAN_SAVE_H

#include <stdint.h>

/* All structs are byte-packed: they mirror the raw SRAM image exactly. */
#if defined(_MSC_VER)
#define FF4_PACKED
#pragma pack(push, 1)
#else
#define FF4_PACKED __attribute__((packed))
#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif

#define FF4_SRAM_SIZE   0x8000u   /* 32 KiB raw image */
#define FF4_RECORD_SIZE 0x0807u   /* one game record: 2055 bytes */
#define FF4_NFILES      4u        /* save-point files */
#define FF4_NCHARS      12u       /* character records per game record */
#define FF4_NNAMES      13u       /* name slots per game record */
#define FF4_NINV        128u      /* inventory entries per game record */
#define FF4_NEVFLAGS    272u      /* event-flag bytes (2176 flag bits) */

/* ------------------------------------------------------------------ */
/* One playable-character record (69 bytes, 0x45).                     */
/* ------------------------------------------------------------------ */
typedef struct {
    uint16_t hp;          /* +0x00 current HP. confirmed: menu shows value; 2000:307f */
    uint16_t max_hp;      /* +0x02 maximum HP. confirmed: file list 2000:334e */
    uint16_t mp;          /* +0x04 current MP. confirmed: 2000:3085 */
    uint16_t max_mp;      /* +0x06 maximum MP. confirmed: 2000:3088 */
    uint8_t  unk_08[2];   /* +0x08 unknown (00 in every natural save). guessed */
    uint8_t  char_id;     /* +0x0a character number 0-11. confirmed: 2000:3068 writes loop index */
    uint8_t  level;       /* +0x0b level. confirmed: file list prints it, 2000:32fc */
    uint8_t  stats[5];    /* +0x0c five base stats from starting table. likely: 2000:308b..30a7 */
    uint8_t  unk_11[17];  /* +0x11 unknown battle values (set by 8000:7da0/7e79/437f stat calc). guessed */
    uint8_t  weapon_sel;  /* +0x22 weapon-selection value 0/1/2: battle code 8000:88f2
                             branches on it to pick which equipment word is the
                             active weapon. likely (exact meaning of each value unknown) */
    uint16_t equip[5];    /* +0x23 five equipment words from starting table (+0xf..+0x18).
                             Low byte is used as the item number by battle code
                             (8000:8904: item lookup 8000:86c2, type/range checks).
                             likely equipment slots */
    uint8_t  unk_2d[9];   /* +0x2d unknown (mostly 00). guessed */
    uint16_t unk_36[4];   /* +0x36 four words from ROM table 2000:315a (one 8-byte
                             row per character; written only if nonzero). guessed */
    uint8_t  battle_pos;  /* +0x3e this character's battle position (index into
                             party_formation). likely: 2000:55f6/5618 */
    uint32_t exp;         /* +0x3f experience, capped at 9999999 (0x98967F).
                             likely: 4000:64d0 adds and caps */
    uint16_t flags;       /* +0x43 status bits; bit 0 cleared when the character
                             leaves the party. guessed: 2000:561b */
} FF4_PACKED ff4_char_t;             /* sizeof = 0x45 */

/* ------------------------------------------------------------------ */
/* One game record (2055 bytes). Stored in each file slot and as the   */
/* head of the suspend area. In RAM it lives at 0x1c8b.                */
/* Offsets below are relative to the record start.                     */
/* ------------------------------------------------------------------ */
typedef struct {
    uint8_t  minutes;     /* +0x000 play-time minutes 0-59. confirmed: TIME 00:06/00:07
                             on screen matches; ticked by 5000:0174 every 4500 frames */
    uint8_t  hours;       /* +0x001 play-time hours, stops at 99. confirmed: 5000:018e cap 0x63 */
    uint8_t  formation[5];/* +0x002 character number per battle position, 0xff = empty.
                             confirmed: new game 2000:31f1 = ff ff 00 ff ff; 2000:55fa */
    uint8_t  newgame[11]; /* +0x007 values set at new game
                             (00 0c 00 0a 00 03 03 02 00 09 01); meaning unknown.
                             guessed: 2000:320a..322f */
    ff4_char_t chars[12]; /* +0x012 character records. confirmed: 2000:3052 builds
                             them from the starting table */
    /* +0x34e (0x45ba in suspend): */
    uint8_t  names[13][8];/* +0x34e 13 names x 8 bytes: font-page byte (0x02) then
                             character codes, terminated by 0xff.
                             confirmed: 2000:2fd0 copies at new game, 2000:32d0 prints.
                             First name 02 7e 7c 99 = Cecil. The code->glyph
                             mapping is not decoded, so codes are kept raw. */
    uint8_t  leader_pos;  /* +0x3b6 battle position of the map leader.
                             likely: 2000:54eb picks first filled position */
    uint8_t  leader_char; /* +0x3b7 character number of the map leader.
                             likely: 2000:323f, 4000:0614 */
    uint8_t  spells[382]; /* +0x3b8 spell/ability lists (lists of spell numbers,
                             0 = empty). Shows runs 01..18 and 19..35 in natural
                             saves. guessed: content only, no code read yet */
    struct {              /* +0x536 inventory: 128 (item, count) pairs. */
        uint8_t item;     /*   item number. likely */
        uint8_t count;    /*   count. likely */
    } inv[128];           /*   confirmed new-game markers fe 00 ff 00 (2000:31df) */
    uint16_t map;         /* +0x636 map number. likely: stashed from field map
                             0x26ae by 4000:054e, restored by 4000:34cc */
    uint16_t travel;      /* +0x638 travel mode (new game = 1 walking; other values
                             for vehicles, 5000:2bdd sets 8/10/20/28/40).
                             guessed: 0x0000 in natural saves (ship interior) */
    uint8_t  pos_x;       /* +0x63a party x tile. likely: 4000:0530..054b from
                             field object position (pixel >> 4) */
    uint8_t  pos_y;       /* +0x63b party y tile. likely: same */
    uint8_t  map_ret[18]; /* +0x63c nearby map values read/written by field code
                             (previous map / vehicle positions). guessed:
                             5000:054f/0561, 7000:0da9 */
    uint8_t  facing;      /* +0x64e leader facing. likely: 4000:0545 from field
                             object byte 0x103c; restored by 4000:34d8 */
    uint8_t  progress[163];/* +0x64f remaining progress bytes (counters, vehicle
                             data, flags). guessed: partly nonzero in saves */
    uint8_t  rng_index;   /* +0x6f2 random-table index; seeded from the frame
                             counter at new game (2000:3242) and load (4000:4401).
                             likely: read by 2000:4f8a */
    uint32_t gil;         /* +0x6f3 money, capped at 9999999. confirmed: 2000:5621
                             adds and caps; 0 in natural saves matches screen */
    uint8_t  evflags[272];/* +0x6f7 event/story flags, bit n at byte n/8.
                             likely: 4000:9b19 set / 9b3d clear / 9b5e test */
} FF4_PACKED ff4_record_t;           /* sizeof = 0x807 */

/* ------------------------------------------------------------------ */
/* Whole SRAM image.                                                   */
/* ------------------------------------------------------------------ */
typedef struct {
    uint8_t  work_lo[0xFF];     /* 0x0000 scratch memory used during play (changes
                                   constantly; not save data). likely: diffs */
    uint8_t  unused_00ff[0x1F01];/* 0x00ff zero in every save seen. likely */
    char     sig1[16];           /* 0x2000 "FINAL FANTASY IV". confirmed */
    uint8_t  palette[512];      /* 0x2010 palette backup while field menu open
                                   (256 x u16 colours, from RAM 0xfe00).
                                   confirmed: 4000:0568/05e9 */
    uint8_t  work_2210[64];     /* 0x2210 scratch cleared/used during play.
                                   likely: 4000:0602, diffs */
    ff4_record_t files[4];      /* 0x2250 four save-point files (slots 0-3).
                                   likely: 2000:33ed/3495/3249; empty in this save */
    ff4_record_t suspend;       /* 0x426c suspended game record (slot 4).
                                   confirmed: 2000:33ed via 4000:4672 */
    uint8_t  map_tiles[8100];   /* 0x4a73 live map tile layers, built and changed
                                   in the chip during play (not copied by the save
                                   routine but inside the suspend checksum).
                                   likely: 7000:0362, 5000:2845 */
    uint16_t susp_sys1;         /* 0x6a17 copy of flags word 0x011a, restored on
                                   resume. confirmed: 2000:3447, 4000:495a */
    uint16_t susp_sys2;         /* 0x6a19 copy of flags word 0x011c. confirmed:
                                   2000:344e, 4000:4961 */
    uint8_t  susp_fx[8];        /* 0x6a1b copy of blink/colour counters 0x2706-0x270d.
                                   NOTE: resume reads main memory 0:6a1b instead
                                   (DS=0 at 4000:4968), so these are never really
                                   restored (game bug). likely */
    uint8_t  field_obj[2963];   /* 0x6a23 field object table backup (RAM 0x1000-0x1b92:
                                   party sprite, people, objects).
                                   confirmed: 4000:0559/05c1 */
    uint8_t  field_state[966];  /* 0x75b6 field engine state (RAM 0x2724-0x2ae9 copy).
                                   confirmed: 2000:3438, 4000:4985; contents guessed */
    uint32_t file_sums[4];      /* 0x797c u32 byte-sum per file; 0 = empty,
                                   0xffffffff = failed check at power-on.
                                   confirmed: 2000:3407/3540 */
    uint32_t suspend_sum;       /* 0x798c u32 byte-sum of 0x426c-0x797b; 0 = no
                                   suspended game; cleared on resume (one-shot).
                                   confirmed: recomputed on 7 natural saves */
    uint8_t  last_file;         /* 0x7990 file last written/loaded (0-3).
                                   likely: 2000:3420/34a0 */
    uint8_t  unk_7991[17];      /* 0x7991 zero in all states. guessed */
    uint8_t  tempcopy;          /* 0x79a2 1 = temporary record copy present in the
                                   suspend area (no checksum). likely: 2000:6ff6 */
    uint8_t  unused_79a3[1581]; /* 0x79a3 zero. likely */
    char     version[5];        /* 0x7fd0 "0129" + zero, written at format, never
                                   checked. confirmed: 2000:2f92 */
    uint8_t  unused_7fd5[11];   /* 0x7fd5 zero. likely */
    char     sig2[16];          /* 0x7fe0 "2001SQUARE/STING". confirmed */
    uint8_t  unused_7ff0[16];   /* 0x7ff0 zero. likely */
} FF4_PACKED ff4_sram_t;                   /* sizeof = 0x8000 */

#endif
