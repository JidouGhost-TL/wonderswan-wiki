/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Super Robot Taisen Compact (WonderSwan Color, Japan), from
 * the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Super Robot Taisen Compact (WonderSwan Color, Japan).
 * Medium: cartridge SRAM, 32 KiB (0x0000-0x7FFF). The console internal EEPROM
 * is unused (identical across blank/map-save images). Multi-byte integers are
 * little-endian; checksum words start at odd addresses (unaligned).
 *
 * Map: 0x0000-0x33E6 live work memory (not a save, not checksummed);
 *   0x33E7 magic, 0x33E9 global checksum; slot 0 (map save) 0x33EB-0x53C3;
 *   slot 1 0x53C4-0x63A8; slot 2 0x63A9-0x738D; records 0x738E-0x7429;
 *   mirrors 0x742A/0x742C; 0x742E-0x7FFF unused (zero).
 */
#ifndef COMPACT_SAVE_H
#define COMPACT_SAVE_H

#include <stdint.h>

/* All structs are byte-packed (odd offsets occur). */

/* ---- record types shared by all slots ---- */

/* 17 bytes: robot roster entry. count=96. (confirmed: code d000:ab4e loop 0x60,
 * addr f000:5b32 = SRAM 0x24D1+n*0x11; new-game fill d000:95e6) */
typedef struct {
    uint8_t active;         /* +0x00: 1 = owned/active (8 set in map-1 save); 0 = not. confirmed */
    uint8_t robot_no;       /* +0x01: robot number. confirmed (matches pilots' robot_id) */
    uint8_t form;           /* +0x02: current form (same as robot_no at start). likely */
    uint8_t unk03[7];       /* +0x03..0x09: zero except rec41 (33 33 03 00..). unknown */
    uint8_t pilot_no;       /* +0x0A: number of pilot aboard (0xFF-ish/0 if none?
                             * 8 owners match roster pilot numbers exactly). confirmed */
    uint8_t partners[5];    /* +0x0B..0x0F: combine/transform partners, 0xFF = none
                             * (Getter triplets 0F 13 / 13 12 / 0C 0D 0E; 0x6D self-link). likely */
    uint8_t one;            /* +0x10: always 1 (all 96). confirmed */
} __attribute__((packed)) robot_entry_t;            /* sizeof = 17 */

/* 9 bytes: pilot roster entry. count=80. (confirmed: code d000:abf9 loop 0x50,
 * addr f000:5b92 = SRAM 0x2CFC+n*9; new-game fill d000:97b5) */
typedef struct {
    uint8_t flags;          /* +0x00: bit0 tested with group mask in c000:70e3 team-level
                             * average (none set on map 1); bit3 set on 4 records. likely */
    uint16_t robot_id;      /* +0x01: robot number occupied, 0xFFFF = none
                             * (10 pilots aboard in map-1 save). confirmed */
    uint8_t pilot_no;       /* +0x03: pilot number. confirmed (map pilots +2 match) */
    uint8_t exp[3];         /* +0x04..0x06: experience, 24-bit (pilot 1 = 3500). confirmed */
    uint8_t unk07;          /* +0x07: always 0 in map-1 save. unknown */
    uint8_t group;          /* +0x08: group mask; shares a bit with team_mask => in team
                             * (code c000:70fa; all 0x01 here, mask 0xFF). confirmed */
} __attribute__((packed)) pilot_entry_t;            /* sizeof = 9 */

/* 58 bytes: map unit (map save only). count=54. (confirmed: code d000:a85b loop
 * 0x36, addr f000:5aec = SRAM 0x1515+n*0x3A; restored d000:add6) */
typedef struct {
    uint8_t raw[58];        /* per-field layout not decoded (HP-like pairs visible). unknown */
} __attribute__((packed)) map_unit_t;

/* 14 bytes: pilot on map (map save only). count=64. (confirmed: code d000:a9b0
 * loop 0x40, addr f000:5b66 = SRAM 0x2151+n*0x0E) */
typedef struct {
    uint8_t side;           /* +0x00: 0 normally, 1 on some records (side?). guessed */
    uint8_t unk01;          /* +0x01: 0. unknown */
    uint8_t pilot_no;       /* +0x02: pilot number (rec0-2 match roster exp exactly). likely */
    uint8_t unk03;          /* +0x03. unknown */
    uint8_t exp[3];         /* +0x04..0x06: experience 24-bit (rec1 = 3500 = pilot 1). likely */
    uint8_t sp;             /* +0x07: 100 on all live records (spirit/energy?). likely */
    uint8_t unk08[6];       /* +0x08..0x0D. unknown */
} __attribute__((packed)) map_pilot_t;

/* ---- slot 0: map (mid-battle) save, 0x33EB-0x53BF + mark/cksum ---- */
typedef struct {
    uint32_t funds;             /* +0x0000 @0x33EB: money, cap 9999999 (code f000:9818;
                                 * save screenshot shows 0). confirmed */
    uint32_t funds_total;       /* +0x0004 @0x33EF: lifetime earnings (code f000:cd81/
                                 * ce35: total += funds - funds_at_map_start). likely */
    uint32_t funds_at_map_start;/* +0x0008 @0x33F3: funds when map began (map save only;
                                 * code d000:3a09 sets from funds). likely */
    uint16_t turn;              /* +0x000C @0x33F7: turn counter, 0-based (code f000:ce72
                                 * increments; save shows 0 while screen shows 1). likely */
    uint16_t map_state;         /* +0x000E @0x33F9: map state bits; loader ORs 0x400
                                 * (code d000:ad45). guessed */
    uint16_t var_242;           /* +0x0010 @0x33FB: from IRAM 0x242. unknown */
    uint8_t  map_event_flags[32];/* +0x0012 @0x33FD: event flags, cleared at map end
                                 * (code f000:cde4/ce79); 2 set in map-1 save. likely */
    uint8_t  cursor_row;        /* +0x0032 @0x341D: map cursor row (0x1A). likely */
    uint8_t  cursor_col;        /* +0x0033 @0x341E: map cursor column; 0x19->0x1B across
                                 * two saves 2 steps apart (diff). confirmed */
    uint16_t map_vars[6];       /* +0x0034 @0x341F: from IRAM 0x17B-0x186, all 0. unknown */
    uint16_t counter_240;       /* +0x0040 @0x342B: from IRAM 0x240 (new game clears,
                                 * map-end code d000:3a04 increments if nonzero). guessed */
    uint8_t  story[32];         /* +0x0042 @0x342D: scenario progress; byte 0 indexes
                                 * scenario table (code f000:ce94); all 0 = map 1. likely */
    uint8_t  tag[16];           /* +0x0062 @0x344D: letter-code text (0x0B='A'..0x24='Z',
                                 * NUL-terminated): reads "WONDERSWANCOLOR" (code =
                                 * 0x0B + (c-'A') verified on all 15 bytes). encoding
                                 * confirmed; purpose unknown. guessed */
    uint16_t var_94b;           /* +0x0072 @0x345D: from IRAM 0x94B (used d000:a147/
                                 * a21a). unknown */
    uint8_t  vars_94d[4];       /* +0x0074 @0x345F: from IRAM 0x94D-0x950. unknown */
    map_unit_t units[54];       /* +0x0078 @0x3463. confirmed shape, opaque fields */
    map_pilot_t map_pilots[64]; /* +0x0CB4 @0x409F. confirmed shape, key offsets likely */
    robot_entry_t robots[96];   /* +0x1034 @0x441F. confirmed */
    uint8_t  gap1[0x1CB];       /* +0x1694 @0x4A7F: never written (zero), checksummed.
                                 * confirmed */
    pilot_entry_t pilots[80];   /* +0x185F @0x4C4A. confirmed */
    uint8_t  gap2[0x87];        /* +0x1B2F @0x4F1A: never written (zero), checksummed.
                                 * confirmed */
    uint16_t table_3053[448];   /* +0x1BB6 @0x4FA1: from SRAM 0x3053; values are high-
                                 * byte-only (init d000:983a); 205 nonzero. guessed */
    uint8_t  table_33d3[20];    /* +0x1F36 @0x5321: from SRAM 0x33D3 (all zero here;
                                 * init d000:9865, use c000:7144). unknown */
    uint8_t  table_0ec9[136];   /* +0x1F4A @0x5335: from SRAM 0x0EC9 (all zero here).
                                 * unknown */
    uint8_t  team_mask;         /* +0x1FD2 @0x53BD: active pilot group mask (0xFF here;
                                 * NOT covered by slot sum, only global). likely */
    uint16_t var_1e1;           /* +0x1FD3 @0x53BE: from IRAM 0x1E1 (0x0FFF here; NOT
                                 * covered by slot sum). unknown */
    /* NOTE: struct size must be 0x1FD5; team_mask/var_1e1 overlap oddly on purpose
     * (var_1e1 starts at +0x1FD3). Encode sequentially instead of using this tail:
     * after table_0ec9 comes u8 team_mask then u16 var_1e1. */
} __attribute__((packed)) slot0_data_t;                 /* 0x33EB-0x53BF = 0x1FD5 bytes */

/* ---- slots 1-2: between-map saves (same field order, no map-only parts) ---- */
typedef struct {
    uint32_t funds;             /* +0x0000 */
    uint32_t funds_total;       /* +0x0004 */
    uint16_t counter_240;       /* +0x0008 */
    uint8_t  story[32];         /* +0x000A */
    uint8_t  tag[16];           /* +0x002A */
    uint16_t var_94b;           /* +0x003A */
    uint8_t  vars_94d[4];       /* +0x003C */
    robot_entry_t robots[96];   /* +0x0040 */
    uint8_t  gap1[0x1CB];       /* +0x06A0: zero, checksummed */
    pilot_entry_t pilots[80];   /* +0x086B */
    uint8_t  gap2[0x87];        /* +0x0B3B: zero, checksummed */
    uint16_t table_3053[448];   /* +0x0BC2 */
    uint8_t  table_33d3[20];    /* +0x0F42 */
    uint8_t  table_0ec9[136];   /* +0x0F56 */
    uint8_t  team_mask;         /* +0x0FDE */
    uint16_t var_1e1;           /* +0x0FDF */
} __attribute__((packed)) slotN_data_t;                 /* 0xFE1 bytes; slot1 @0x53C4, slot2 @0x63A9.
                                 * Offsets verified against ROM tables d000:a72c-a78e. */

/* 39 bytes on disk: 35 data + mark + checksum. count=4 @0x738E. */
typedef struct {
    uint8_t  data_a[26];  /* from SRAM 0x0EFF (code c000:72df). unknown */
    uint8_t  data_b[9];   /* from IRAM 0x0926 (code c000:72fb). unknown */
    uint16_t mark;        /* 0x7B = holds a record, 0xFFFF = empty (code c000:730f,
                           * tables c000:6f02). confirmed */
    uint16_t checksum;    /* sum of first 17 LE words of data (code c000:7230).
                           * confirmed */
} __attribute__((packed)) record_t;                   /* rec0 @0x738E, rec1 @0x73B5, rec2 @0x73DC, rec3 @0x7403 */

/* ---- whole image ---- */
typedef struct {
    uint8_t  live_work[0x33E7]; /* 0x0000-0x33E6: live work memory, not checksummed */
    uint16_t magic;             /* 0x33E7: 0x7B format mark (code d000:b258). confirmed */
    uint16_t global_checksum;   /* 0x33E9: word sum 0x33EB-0x741A (d000:b3c2 /
                                 * c000:7230). confirmed */
    uint8_t  slot0[0x1FD5];     /* 0x33EB-0x53BF: slot0_data_t */
    uint16_t slot0_mark;        /* 0x53C0: 0x7B used / 0xFFFF empty. confirmed */
    uint16_t slot0_checksum;    /* 0x53C2: word sum 0x33EB-0x53BA. confirmed */
    uint8_t  slot1[0xFE1];      /* 0x53C4-0x63A4: slotN_data_t */
    uint16_t slot1_mark;        /* 0x63A5 */
    uint16_t slot1_checksum;    /* 0x63A7: word sum 0x53C4-0x63A3. confirmed */
    uint8_t  slot2[0xFE1];      /* 0x63A9-0x7388+1: slotN_data_t */
    uint16_t slot2_mark;        /* 0x738A */
    uint16_t slot2_checksum;    /* 0x738C: word sum 0x63A9-0x7388. confirmed */
    record_t records[4];        /* 0x738E-0x7429 */
    uint16_t magic_copy;        /* 0x742A: mirror of magic. confirmed */
    uint16_t global_copy;       /* 0x742C: mirror of global checksum. confirmed */
    uint8_t  unused[0xBD2];     /* 0x742E-0x7FFF: never written. likely */
} __attribute__((packed)) compact_save_t;               /* 0x8000 bytes */

#endif
