/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of SD Gundam G Generation - Mono-Eye Gundams, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: SD Gundam G Generation - Mono-Eye Gundams.
 *
 * Medium: cartridge SRAM, 32 KiB (0x0000-0x7FFF). The console internal EEPROM
 * is never touched (identical in all 197 save images checked).
 * SRAM 0x0000-0x2FFF is a live work area (unit tables etc.); it is not a save
 * and is not read back at power-on. Three save slots of 0x1AA4 bytes live at
 * 0x3000, 0x4AA4, 0x6548. Each slot ends with a CRC-16/X-25 over the bytes
 * before it. All multi-byte integers are little-endian.
 *
 * Confidence tags: CONFIRMED (code + diff/screen), LIKELY (code + one diff),
 * GUESSED (code copy seen, meaning unclear).
 *
 * Code addresses are CS:IP as seen at runtime. Addresses in the 4c6c bank
 * equal ram:4000:(off) = 4c6c:(off-0xc6c0).
 */
#ifndef MONOEYE_SAVE_H
#define MONOEYE_SAVE_H

#include <stdint.h>

#define SAVE_SRAM_SIZE   0x8000u
#define SAVE_WORK_END    0x3000u        /* live work area: 0x0000-0x2FFF */
#define SAVE_SLOT_BASE   0x3000u
#define SAVE_SLOT_STRIDE 0x1AA4u
#define SAVE_SLOT_COUNT  3
#define SAVE_SLOT_CRC_OFF 0x1AA2u      /* u16 CRC-16/X-25 over slot[0..0x1AA1] */
#define SAVE_UNIT_COUNT  100
#define SAVE_UNIT_SIZE   0x22u
#define SAVE_T140_COUNT  140
#define SAVE_T140_SIZE   12u

/* One 0x22-byte unit record inside a slot (slot+0x1E, 100 entries).
 * Written by 4c6c:1b5e from the 0x26-byte live records at SRAM 1000:1a52;
 * read back by 4c6c:21b8. Live bytes +0x10/+0x11 (a per-unit constant),
 * +0x15 (forced to 0xFF on load) and +0x21 are NOT stored. */
typedef struct {
    uint8_t  team_pos;    /* +0x00: index of this unit inside its team (0-3),
                             0xFF = no team. Computed at save time; used on
                             load (4c6c:2320) to rebuild team lists. LIKELY */
    uint16_t team_key;    /* +0x01: team id, index into team table 1000:0f24;
                             0xFFFF = none. Computed at save time. LIKELY */
    uint16_t flags;       /* +0x03: bit 8 = unit in use; bits 12-14 = state
                             (1 = before first move, 2 = on map, 3 = destroyed);
                             low byte 0x10 = player side, 0x01 = enemy side.
                             Loader tests 0x100/0x7000/0x400 (4c6c:22ee).
                             LIKELY (side: GUESSED) */
    uint16_t type;        /* +0x05: unit (mobile suit) type number; matches the
                             type in the 12-byte table record. LIKELY */
    uint8_t  ammo[4];     /* +0x07: rounds left per weapon slot (99 = infinite).
                             Fell 6->5, 5->3 after counterattacks. LIKELY */
    uint8_t  unk_0b[5];   /* +0x0B: copied from live record; 0xFF for every unit
                             seen. GUESSED */
    uint8_t  index;       /* +0x10: record number (0,1,2...). LIKELY */
    uint16_t hp;          /* +0x11: current hit points (1000->854, 700->328,
                             700->0 destroyed). LIKELY */
    uint16_t battle_stat; /* +0x13: 0 except 372/378 on the two enemy units that
                             took damage (live+0x12). GUESSED */
    uint8_t  unk_15;      /* +0x15: 0x11 on one unit per save, 0 elsewhere;
                             moved between units between saves. GUESSED */
    uint8_t  unk_16;      /* +0x16: copied from live record; 0 everywhere seen.
                             GUESSED */
    uint8_t  counts[6];   /* +0x17: counts[0] rose by 1 per enemy destroyed
                             (01->02, 00->01): likely kill count; counts[1..5]
                             always 0. GUESSED */
    uint8_t  unk_1d;      /* +0x1D: per-unit constant (01/03/05 by unit).
                             GUESSED */
    uint8_t  turn_mark;   /* +0x1E: 0x00 in the turn-1 save, 0xFF in all 100
                             records in the turn-2 save (live+0x22). GUESSED */
    uint8_t  tail_b;      /* +0x1F: copied from live+0x23. GUESSED */
    uint16_t tail_w;      /* +0x20: copied from live+0x24. GUESSED */
} monoeye_unit_t; /* sizeof = 0x22 */

/* One 12-byte record of the 140-entry table (slot+0xD66).
 * Written by 4c6c:1cb8 from 14-byte live records at SRAM 1000:0676 with the
 * last three words rotated (saved+6 = live+10, saved+8 = live+6,
 * saved+10 = live+8); read back by 4c6c:2394. Records 0-9 mirror the 10 used
 * units; empty records are 00 00 00 00 FF 00... CONFIRMED (structure). */
typedef struct {
    uint8_t  unk_00;      /* +0x00: 0 in all records seen. GUESSED */
    uint8_t  active;      /* +0x01: 1 on records of units in use, 0 on unused
                             units and empty records. LIKELY */
    uint16_t unk_02;      /* +0x02. GUESSED */
    uint8_t  unit_index;  /* +0x04: unit record number, 0xFF when empty.
                             LIKELY */
    uint8_t  unk_05;      /* +0x05. GUESSED */
    uint16_t unit_type;   /* +0x06: same type number as the matching unit
                             (live+10). LIKELY */
    uint32_t points;      /* +0x08: grows in battle (+1, +43, +89 seen);
                             likely experience/score. GUESSED */
} monoeye_t140_t; /* sizeof = 12 */

/* One 3-byte cell of the 5x3 table (slot+0x175F, 5 rows x 3 cols).
 * Copied by 4c6c:1e1d from SRAM 1000:2ada. All cells read FF 00 00
 * (empty) in every save seen. LIKELY (shape). */
typedef struct {
    uint8_t  id;          /* 0xFF = empty. LIKELY */
    uint16_t unk;         /* 0 when empty. GUESSED */
} monoeye_cell5x3_t;

/* One full save slot (0x1AA4 bytes). Written by 4c6c:1844 (called from the
 * save menu c000:08fe), verified + restored by 4c6c:1ec7. A slot is valid
 * when magic == "WV", valid_flag == 0 and the CRC matches (c000:00f6). */
typedef struct {
    char     magic[2];    /* +0x0000: "WV"; else the slot shows NO DATA.
                             CONFIRMED */
    uint8_t  valid_flag;  /* +0x0002: 0 in a good slot. CONFIRMED */
    uint8_t  turn;        /* +0x0003: turn number in the file list ("1ターン").
                             CONFIRMED */
    uint8_t  area;        /* +0x0004: map/area number; picks the area name
                             (1 = space patrol area); 0x35 after game clear.
                             CONFIRMED */
    uint8_t  option_flags;/* +0x0005: bit flags from SRAM 1000:19e8; bits 0-1
                             toggled by the options routine 8000:6ec4; 0 in all
                             saves seen. GUESSED */
    uint8_t  map_view[4]; /* +0x0006: map cursor/view position from RAM
                             0000:0616 (scroll steps of 3 at 8000:877f).
                             LIKELY */
    uint32_t play_time;   /* +0x000A: play time in frames (75/s, 4500/min),
                             capped at 100h (0x019BFCC0); list shows hours and
                             minutes (c000:0045/0098; 31097 frames = 6 min).
                             CONFIRMED */
    uint32_t supply_points; /* +0x000E: supply points (0-999999) from SRAM
                             1000:19ea; changed by 4c6c:0df5. CONFIRMED */
    uint32_t stage_counter_a; /* +0x0012: from SRAM 1000:0406; cleared at stage
                             start (a000:0c9a); 0 in all saves seen. GUESSED */
    uint32_t stage_counter_b; /* +0x0016: from SRAM 1000:0402; cleared at stage
                             start; added into the supply tally (4c6c:0df5).
                             GUESSED */
    uint32_t stage_counter_c; /* +0x001A: from SRAM 1000:1324; cleared at stage
                             start; added to by 7000:92c7 and into the supply
                             tally. GUESSED */
    monoeye_unit_t units[SAVE_UNIT_COUNT]; /* +0x001E, 100 x 0x22. CONFIRMED */
    monoeye_t140_t t140[SAVE_T140_COUNT];  /* +0x0D66, 140 x 12. CONFIRMED */
    uint8_t  block_13f6[0x12]; /* +0x13F6: from SRAM 1000:0432; all 0.
                             GUESSED */
    uint8_t  byte_1408;   /* +0x1408: from SRAM 1000:2db0; 0. GUESSED */
    uint8_t  byte_1409;   /* +0x1409: from SRAM 1000:2dae; 0. GUESSED */
    uint8_t  block_140a[0x1AF]; /* +0x140A: from SRAM 1000:292a; only bytes
                             +0xd3/+0xdf/+0x197 set (01), rest 0. GUESSED */
    uint8_t  block_15b9[0x14]; /* +0x15B9: from SRAM 1000:040a (word copy);
                             all 0. GUESSED */
    uint8_t  unused_15cd[0x14]; /* +0x15CD: never written; 0. CONFIRMED */
    uint8_t  block_15e1[0x28]; /* +0x15E1: from SRAM 1000:193c; all 0.
                             GUESSED */
    uint8_t  block_1609[0x20]; /* +0x1609: from RAM 0000:0558; all 0xFF.
                             GUESSED */
    uint8_t  unused_1629[0x0C]; /* +0x1629: never written; 0. CONFIRMED */
    uint8_t  block_1635[0x80]; /* +0x1635: from SRAM 1000:1964; all 0.
                             GUESSED */
    uint8_t  byte_16b5;   /* +0x16B5: from RAM 0000:020a; 0. GUESSED */
    uint8_t  byte_16b6;   /* +0x16B6: from RAM 0000:020b; 0. GUESSED */
    uint16_t word_16b7;   /* +0x16B7: flags from RAM 0000:020c (0x0420; bit 15
                             tested by 4c6c:0df5). GUESSED */
    uint8_t  byte_16b9;   /* +0x16B9: from RAM 0000:021b; 1. GUESSED */
    uint8_t  byte_16ba;   /* +0x16BA: from RAM 0000:021c; 1. GUESSED */
    uint8_t  block_16bb[0x64]; /* +0x16BB: from RAM 0000:04b8; all 0, but byte
                             +0x44 of this block is the difficulty in the file
                             list (0 = normal; c000:021f/02e9). LIKELY */
    uint8_t  flags_171f[0x40]; /* +0x171F: 64 on/off flags from RAM 0000:022b;
                             4 set in turn 1, 13 in turn 2. GUESSED */
    monoeye_cell5x3_t cells_5x3[5][3]; /* +0x175F: 5x3 x 3 bytes. LIKELY */
    uint8_t  block_178c[9]; /* +0x178C: from RAM 0000:0182
                             (23 04 17 01 22 04 00 00 20). GUESSED */
    uint8_t  selected_unit; /* +0x1795: from RAM 0000:01e6 (0x22 -> 0x21;
                             0xFF on reset). GUESSED */
    uint16_t word_1796;   /* +0x1796: flags from RAM 0000:020e; 0. GUESSED */
    uint8_t  block_1798[0x40]; /* +0x1798: from RAM 0000:026b; all 0.
                             GUESSED */
    uint8_t  clear_flag;  /* +0x17D8: game-clear mark from RAM 0000:0100; set
                             with area 0x35 (c000:1314); adds a list label
                             (c000:04f1). LIKELY */
    uint8_t  byte_17d9;   /* +0x17D9: from RAM 0000:1b20; 0. GUESSED */
    uint8_t  block_17da[5]; /* +0x17DA: from RAM 0000:083c; all 0. GUESSED */
    uint8_t  byte_17df;   /* +0x17DF: from RAM 0000:0211; 0. GUESSED */
    uint8_t  byte_17e0;   /* +0x17E0: from RAM 0000:0212; 0. GUESSED */
    uint32_t stage_counter_d; /* +0x17E1: from SRAM 1000:19e4; cleared at stage
                             start; added to by 4c6c:2f04; subtracted in the
                             supply tally. GUESSED */
    uint8_t  unused_17e5[0x2BD]; /* +0x17E5: never written; 0. CONFIRMED */
    uint16_t crc;         /* +0x1AA2: CRC-16/X-25 over slot[0..0x1AA1].
                             CONFIRMED */
} monoeye_slot_t; /* sizeof = 0x1AA4 */

/* Whole 32 KiB cartridge SRAM image. */
typedef struct {
    uint8_t       work[ SAVE_WORK_END ];              /* live state, not a save */
    monoeye_slot_t slots[SAVE_SLOT_COUNT];            /* 0x3000/0x4AA4/0x6548 */
    uint8_t       unused_tail[0x14];                  /* 0x7FEC: never written */
} monoeye_sram_t; /* sizeof = 0x8000 */

#endif /* MONOEYE_SAVE_H */
