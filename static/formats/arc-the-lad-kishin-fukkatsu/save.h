/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Arc the Lad - Kishin Fukkatsu, from the
 * JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Arc the Lad - Kishin Fukkatsu, WonderSwan.
 * Cartridge SRAM 32 KiB (256 Kbit). No data in internal EEPROM.
 *
 * Layout: signature at 0x0010, three save files at 0x0020/0x0598/0x0B10
 * (each 0x578 bytes: 8-byte marker + 0x56E data + u16 checksum), a suspend
 * slot at 0x1088 (0x68D bytes: marker + 0x683 data + checksum), signature
 * copy at 0x7FE0. File data is a verbatim copy of RAM 0x0800-0x0D6D;
 * suspend data is RAM 0x0800-0x0E82.
 *
 * RAM address of a file byte = sram_offset - file_base - 8 + 0x0800.
 * Confidence: confirmed = code + diff/screen agree; likely = strong code
 * or diff evidence; guessed = weak/single evidence; unknown = no evidence.
 */
#ifndef ARC_KISHIN_SAVE_H
#define ARC_KISHIN_SAVE_H

#include <stdint.h>

#pragma pack(push, 1) /* on-disk layout: no padding */

#define ARC_SRAM_SIZE   0x8000u
#define ARC_SIG         " sweet-and-sour "   /* 16 bytes, at 0x0010 and 0x7FE0 */
#define ARC_FILE_MAGIC_0 "CHONGARA"           /* file 1 marker */
#define ARC_FILE_MAGIC_1 "DIECBECK"           /* file 2 marker */
#define ARC_FILE_MAGIC_2 "TEO(^o^)"           /* file 3 marker */
#define ARC_SUSPEND_MAGIC ".SHANTE."          /* suspend marker */

#define ARC_FILE_BASE_0 0x0020u
#define ARC_FILE_BASE_1 0x0598u
#define ARC_FILE_BASE_2 0x0B10u
#define ARC_FILE_SIZE   0x0578u               /* marker + data + sum */
#define ARC_FILE_DATA   0x056Eu               /* bytes of RAM 0800-0D6D */
#define ARC_SUSP_BASE   0x1088u
#define ARC_SUSP_SIZE   0x068Du               /* marker + data + sum */
#define ARC_SUSP_DATA   0x0683u               /* bytes of RAM 0800-0E82 */

/* One 86-byte (0x56) character record. 8 records per file. confirmed */
typedef struct {
    uint8_t  pad;          /* +0x00: 0 (in record 0, high byte of the entry_no word). unknown */
    uint8_t  level;        /* +0x01: level shown in save list/status. confirmed */
    uint16_t unk02;        /* +0x02: 0 in all records. unknown */
    uint16_t exp;          /* +0x04: experience; bar vs level table 9000:baa1. confirmed */
    uint16_t max_hp;       /* +0x06: HP bar maximum (b000:9f82/a108). confirmed */
    uint16_t max_mp;       /* +0x08: MP bar maximum (b000:9f9b/a11d). confirmed */
    uint16_t stat_a;       /* +0x0A: base stat + bonus_a, shown clamped 0-999. likely */
    uint16_t stat_b;       /* +0x0C: base stat + bonus_b, shown clamped 0-999. likely */
    uint8_t  stat_c;       /* +0x0E: base stat + bonus_c, shown clamped 0-99. likely */
    uint16_t stat_d;       /* +0x0F: base stat + bonus_d, shown clamped 0-999
                              (high byte +0x10 is 0). likely */
    uint8_t  unk11;        /* +0x11: per-character byte (0x0D-0x20). unknown */
    uint8_t  unk12;        /* +0x12: per-character byte (0x1E-0x2D). unknown */
    uint8_t  unk13;        /* +0x13: per-character byte. unknown */
    uint8_t  unk14;        /* +0x14: small per-character byte. unknown */
    uint8_t  unk15;        /* +0x15: small per-character byte. unknown */
    uint8_t  unk16;        /* +0x16: 0x05 in every record. unknown */
    uint16_t hp;           /* +0x17: current HP shown in list/status. confirmed */
    uint16_t mp;           /* +0x19: current MP shown in list/status. confirmed */
    uint8_t  equip_a;      /* +0x1B: icon id shown on status page (8000:b8bb),
                              probably equipped item. likely */
    uint8_t  equip_b;      /* +0x1C: as above. likely */
    uint8_t  equip_c;      /* +0x1D: as above. likely */
    uint16_t bonus_a;      /* +0x1E: added to stat_a for display. likely */
    uint16_t bonus_b;      /* +0x20: added to stat_b for display. likely */
    uint8_t  bonus_c;      /* +0x22: added to stat_c for display. likely */
    uint16_t bonus_d;      /* +0x23: added to stat_d for display. likely */
    uint8_t  unk25[7];     /* +0x25: zero. unknown */
    uint8_t  char_no;      /* +0x2C: equals the record index 0-7. likely */
    uint8_t  unk2d[13];    /* +0x2D: zero. unknown */
    uint8_t  char_no_copy; /* +0x3A: equals the record index. likely */
    uint8_t  unk3b[6];     /* +0x3B: zero. unknown */
    uint8_t  unk41[6];     /* +0x41: 0xFF x6 in every record. guessed */
    uint8_t  unk47[15];    /* +0x47: zero. unknown */
} arc_char_t;              /* sizeof = 0x56 */

/* File payload: the 0x56E bytes copied from RAM 0800-0D6D. */
typedef struct {
    uint16_t location;     /* +0x00 (RAM 0800): map id, hi = area, lo = room.
                              Area feeds the place-name number (8000:bed2). confirmed */
    uint16_t unk0802;      /* +0x02 (RAM 0802): 0; never read by known code. unknown */
    uint16_t music_id;     /* +0x04 (RAM 0804): track id stored by f000:8c61
                              before (re)starting music. likely */
    uint8_t  story[96];    /* +0x06 (RAM 0806-0865): nearly all zero; one byte
                              set in real saves. Probably story flags. guessed */
    uint8_t  table3x3[9];  /* +0x66 (RAM 0866-086E): 3 entries of 3 bytes,
                              searched by first byte (f000:3496/34b7). likely */
    uint8_t  unk086f[4];   /* +0x6F (RAM 086F-0872): zero. unknown */
    uint16_t unk0873;      /* +0x73 (RAM 0873): 0xFFFF default, no reader found. unknown */
    uint8_t  unk0875;      /* +0x75 (RAM 0875): 0xFF default, no reader found. unknown */
    uint8_t  unk0876[7];   /* +0x76 (RAM 0876-087C): zero. unknown */
    uint8_t  end_block_flag; /* +0x7D (RAM 087D): when set, end_block is shown
                              with the save-list entry. confirmed */
    uint16_t timer_step;   /* +0x7E (RAM 087E): default 0x100; subtracted from
                              actor timers (f000:69f6/6a25/6bb3/6bf1). likely */
    uint16_t window_colour;/* +0x80 (RAM 0880): window colour 0x0RGB, copied
                              into the palette (f000:755d). confirmed */
    uint8_t  flags;        /* +0x82 (RAM 0882): bit 2 changes menu behaviour
                              (b000:498a, b000:b1b5). likely */
    uint8_t  disp_sel;     /* +0x83 (RAM 0883): 7 at new game, 1 in real save;
                              read when drawing party panels (b000:433b). guessed */
    uint16_t party[3];     /* +0x84 (RAM 0884): 3 party slots, character
                              record number or 0xFFFF = empty. confirmed */
    uint8_t  items[256];   /* +0x8A (RAM 088A-0989): item counts by item id,
                              0-99 (add caps at 99: b000:03a3; get b000:0397;
                              remove b000:040b). confirmed */
    uint8_t  unk098a[238]; /* +0x18A (RAM 098A-0A77): zero, no refs. unknown */
    uint16_t money_hi;     /* +0x278 (RAM 0A78): money high part 0-9999. confirmed */
    uint16_t money_lo;     /* +0x27A (RAM 0A7A): money low part 0-999. confirmed */
    /* money value = money_hi * 1000 + money_lo, max 9,999,999 */
    uint8_t  hours;        /* +0x27C (RAM 0A7C): play-time hours. confirmed */
    uint8_t  minutes;      /* +0x27D (RAM 0A7D): minutes 0-59. confirmed */
    uint8_t  seconds;      /* +0x27E (RAM 0A7E): seconds 0-59. confirmed */
    uint8_t  frames;       /* +0x27F (RAM 0A7F): 1/76 s ticks 0-75. confirmed */
    uint8_t  tile_x;       /* +0x280 (RAM 0A80): party map column (px/24). confirmed */
    uint8_t  tile_y;       /* +0x281 (RAM 0A81): party map row (px/24). confirmed */
    uint8_t  unk0a82;      /* +0x282 (RAM 0A82): 0, no refs. unknown */
    uint8_t  entry_no;     /* +0x283 (RAM 0A83): map-entry variant 0-5, copied
                              from RAM 0F81 (d000:1134); written as a word so
                              the high byte overlaps records[0].pad. confirmed */
    arc_char_t chars[8];   /* +0x284 (RAM 0A84-0D35). confirmed */
    uint16_t unk0d34;      /* +0x534 (RAM 0D34): zero. unknown */
    uint8_t  end_block[56];/* +0x536 (RAM 0D36-0D6D): shown with the save-list
                              entry when end_block_flag is set; zero in real
                              saves. confirmed mechanism, unknown meaning */
} arc_file_data_t;         /* sizeof = 0x56E */

/* One save file on cartridge SRAM. */
typedef struct {
    char marker[8];        /* file magic; file counts as present only if the
                              marker AND the checksum match (f000:31a0 op 0) */
    arc_file_data_t data;  /* copy of RAM 0800-0D6D (f000:31a0 op 4) */
    uint16_t checksum;     /* plain 16-bit sum of every byte from marker
                              through end_block (f000:32fa). confirmed */
} arc_file_t;              /* sizeof = 0x578 */

/* Whole SRAM image. */
typedef struct {
    uint8_t  unused0[16];  /* 0x0000: never written. likely */
    char     sig[16];      /* 0x0010: " sweet-and-sour ". confirmed */
    arc_file_t file0;      /* 0x0020: file 1 "CHONGARA". confirmed */
    arc_file_t file1;      /* 0x0598: file 2 "DIECBECK". confirmed */
    arc_file_t file2;      /* 0x0B10: file 3 "TEO(^o^)". confirmed */
    char     susp_marker[8]; /* 0x1088: ".SHANTE.". likely */
    uint8_t  susp_data[0x683]; /* 0x1090: RAM 0800-0E82 when suspended
                              (file layout + 0x115 extra battle bytes).
                              No writer found in disassembled code. likely */
    uint16_t susp_sum;     /* 0x1713: checksum over 0x1088-0x1712. likely */
    uint8_t  unused1[0x68CB]; /* 0x1715-0x7FDF: never written. likely */
    char     sig_copy[16];/* 0x7FE0: second signature copy. confirmed */
    uint8_t  unused2[16];  /* 0x7FF0: never written. likely */
} arc_sram_t;              /* sizeof = 0x8000 */

#pragma pack(pop)

#endif /* ARC_KISHIN_SAVE_H */
