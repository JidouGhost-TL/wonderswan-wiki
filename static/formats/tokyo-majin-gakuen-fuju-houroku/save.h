/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Tokyo Majin Gakuen - Fuju Houroku, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Tokyo Majin Gakuen - Fuju Houroku (WonderSwan, Japan).
 * Medium: cartridge SRAM, 32 KiB raw image. Internal EEPROM is unused.
 * Single save slot stored as TWO redundant records (A at 0x1028, B at 0x1EA4),
 * each 3708 bytes: live-workspace copies + a header copy, checksummed.
 * All multi-byte integers are little-endian. Text is Shift-JIS.
 */
#ifndef TOKYO_MAJIN_SAVE_H
#define TOKYO_MAJIN_SAVE_H

#include <stdint.h>

/* ---- global header / record-tail header (40 bytes) -----------------------
 * Global instance at SRAM 0x1000; copies at 0x1E7C (record A tail) and
 * 0x2CF8 (record B tail). At save time the writer copies the global header
 * from 0x1000 into both record tails (copy-table entry 7, ROM 4000:35D0).
 */
typedef struct {
    uint16_t flag;          /* +0x00: bit0 = save present; bit1 cleared by save
                               writer (4000:34DB/34DF), both cleared when the
                               second save system fails validation (4000:36A9).
                               evidence: code + boot diff. confirmed */
    uint16_t progress;      /* +0x02: story progress; 0x0000 at save menu,
                               0x0002 once the battle tutorial starts.
                               evidence: save-to-save diff. confirmed-change,
                               exact code points likely */
    uint8_t  reserved_04[8];/* +0x04-0x0B: zero (writer 4000:232C-233A). confirmed */
    uint8_t  unk_0c;        /* +0x0C: 0x00. unknown (zeroed at boot 4000:065A) */
    uint8_t  unk_0d;        /* +0x0D: 0x00. unknown (zeroed at boot 4000:0652) */
    uint8_t  chapter;       /* +0x0E: 0x01; set by boot when no save (4000:064E).
                               likely story chapter = 1. likely */
    uint8_t  unk_0f;        /* +0x0F: 0x00. unknown (zeroed at boot 4000:0656) */
    char     name[12];       /* +0x10-0x1B: protagonist name, Shift-JIS:
                               2 family-name kanji + space + 2 given-name kanji
                               + space (default "Hiyuu Ryuma").
                               evidence: code default + screenshot. confirmed */
    uint8_t  name_pad[2];   /* +0x1C-0x1D: 0x00 (name padding). confirmed */
    uint8_t  birth_month;   /* +0x1E: birthday month, default 1 (4000:233D).
                               evidence: code + creation note. likely */
    uint8_t  birth_day;     /* +0x1F: birthday day, default 1 (4000:2341). likely */
    uint8_t  creation[4];   /* +0x20-0x23: 0x00; hometown / blood-type choices
                               live here or in CPU RAM only (no diff: playthrough
                               kept every default). unknown */
    uint16_t table_slots;   /* +0x24: 0x003C = 60; default from 4000:2351.
                               likely capacity of the 60-entry slot tables. likely */
    uint16_t checksum;      /* +0x26: NEG16(sum of the other 1853 words of the
                               record); 0x0000 in the global header right after
                               saving (writer zeroes it, 4000:34E5), record
                               checksum transiently after loading. confirmed */
} tm_save_header; /* sizeof = 40 */

/* ---- one save record (3708 = 0xE7C bytes) ---------------------------------
 * Record A at 0x1028, record B at 0x1EA4. The writer (4000:34C5) copies the
 * workspace slices below, then stores NEG16(word sum) at checksum.
 * Validation: u16 word sum over the whole record == 0 (loader 4000:354C).
 */
typedef struct {
    uint8_t  char_block[0xC00];  /* +0x000: SRAM 0x0140 workspace copy (3072 B):
                               0x000-0x0B3 stats/pairs, 0x0B4-0x127 triple
                               card/skill records, rest 0xFF fill. likely */
    uint8_t  flags_dac[0x14];    /* +0xC00: SRAM 0x0DAC copy (20 B flag bytes,
                               e.g. +0x06/+0x08). likely */
    uint8_t  flags_dc0[0x20];    /* +0xC14: SRAM 0x0DC0 copy (32 B; last byte is
                               a tutorial progress flag). confirmed-change */
    uint8_t  param_table[0xA0];  /* +0xC34: SRAM 0x0DE0 copy (160 B parameter
                               table derived at character creation). likely */
    uint8_t  slot_table_0[0x80]; /* +0xCD4: SRAM 0x0E80 copy: 8-B label
                               ("Shinjin"+space default) + 60x u16 0..59. likely */
    uint8_t  slot_table_1[0x80]; /* +0xD54: SRAM 0x0F00 copy: 8-B zero +
                               60x u16 0xFFFF (empty). likely */
    uint8_t  slot_table_2[0x80]; /* +0xDD4: SRAM 0x0F80 copy: same as above. likely */
    tm_save_header tail;    /* +0xE54: header copy; tail.checksum holds this
                               record's checksum. confirmed */
} tm_save_record; /* sizeof = 3708 */

/* ---- whole SRAM image ---------------------------------------------------- */
typedef struct {
    uint8_t  unused_0000[0x125]; /* 0x0000-0x0124: zero. confirmed */
    uint8_t  title_state;   /* 0x0125: 0x01 after title input; exact meaning
                               guessed (menu/title state). guessed */
    uint8_t  unused_0126[0x12];  /* 0x0126-0x0137: zero. confirmed */
    uint16_t rng[4];        /* 0x0138-0x013F: RNG seeds, x = swap16(x*0x80D+7)
                               (4000:253A/2556), ticked every frame. confirmed */
    uint8_t  ws_char[0xC00];     /* 0x0140-0x0D3F: live character workspace
                               (source of record char_block). confirmed */
    uint8_t  gap_0d40[0x36C];    /* 0x0D40-0x0DAB: zero gap. confirmed */
    uint8_t  ws_flags_dac[0x14]; /* 0x0DAC-0x0DBF: live flag bytes. likely */
    uint8_t  ws_flags_dc0[0x20]; /* 0x0DC0-0x0DDF: live flag bytes. likely */
    uint8_t  ws_param[0xA0];     /* 0x0DE0-0x0E7F: live parameter table. likely */
    uint8_t  ws_slot_0[0x80];    /* 0x0E80-0x0EFF: live slot table 0. likely */
    uint8_t  ws_slot_1[0x80];    /* 0x0F00-0x0F7F: live slot table 1. likely */
    uint8_t  ws_slot_2[0x80];    /* 0x0F80-0x0FFF: live slot table 2. likely */
    tm_save_header header;  /* 0x1000-0x1027: global header. confirmed */
    tm_save_record rec_a;   /* 0x1028-0x1EA3: record A. confirmed */
    tm_save_record rec_b;   /* 0x1EA4-0x2D1F: record B. confirmed */
    uint8_t  gap_2d20[0x7A];     /* 0x2D20-0x2D99: zero gap. confirmed */
    uint8_t  sys2_2d9a[0x2C];    /* 0x2D9A-0x2DC5: 2nd-system primary (44 B,
                               zero in this save). confirmed */
    uint8_t  gap_2dc6[0x83A];    /* 0x2DC6-0x35FF: zero gap. confirmed */
    uint8_t  nameentry[0x2C];    /* 0x3600-0x362B: name-entry work buffer
                               (live only, never checksummed). likely */
    uint8_t  gap_362c[0x9D4];    /* 0x362C-0x3FFF: zero gap. confirmed */
    uint8_t  sys2_4000[0x2F0];   /* 0x4000-0x42EF: 2nd-system primary (zeros) */
    uint8_t  sys2_42f0[0x2F0];   /* 0x42F0-0x45DF: 2nd-system primary (zeros) */
    uint8_t  sys2_45e0[0x168];   /* 0x45E0-0x4747: 2nd-system primary (zeros) */
    uint8_t  gap_4748[0x1878];   /* 0x4748-0x5FBF: zero gap. confirmed */
    uint8_t  sys2_backup[0x165C];/* 0x5FC0-0x761B: 2nd-system backup (zeros:
                               never written in this playthrough). confirmed */
    uint8_t  gap_761c[0x9A4];    /* 0x761C-0x7FBF: zero gap. confirmed */
    uint32_t boot_tag;      /* 0x7FC0: 0x00000015, written every boot
                               (4000:0661). confirmed */
    char     title_tag[28]; /* 0x7FC4: "TokyoMajinGakuen Hujuhouroku";
                               compared at boot (4000:05F6), rewritten on
                               mismatch with a full SRAM format. confirmed */
    uint8_t  gap_7fe0[0x1E];     /* 0x7FE0-0x7FFD: zero. confirmed */
    uint16_t entry_misc;    /* 0x7FFE: 0x004E; touched during name entry.
                               guessed */
} tm_sram_image; /* sizeof = 32768 */

#endif
