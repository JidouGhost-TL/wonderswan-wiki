/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Wild Card, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Wild Card cartridge-SRAM layout, 32 KiB.
 *
 * Evidence: decompilation of bank f000 (writer f000:0889 table
 * f000:f1ef, suspend f000:09c2 table f000:f183, loader f000:081c, verify
 * f000:095a/0af5/4436, format f000:0d7a), ROM tables dumped from the fixed bank,
 * diffs across 118 natural save images, screenshots of the file list / battle.
 * Confidence per field: confirmed / likely / guessed.
 */
#ifndef WILDCARD_SAVE_H
#define WILDCARD_SAVE_H

#include <stdint.h>

#define WC_SRAM_SIZE   0x8000
#define WC_FILE_BASE(n) (0x0050u + (n) * 0x0E00u)   /* n = 0..2 */
#define WC_SIG        "WILDCARDSD927Ver"  /* confirmed: checked at boot */
#define WC_TAG_USED   "THISAREAISUSED!!"  /* confirmed */
#define WC_TAG_EMPTY  "THISAREAISEMPTY!"  /* confirmed */
#define WC_ALBUM_TAG  "INITIALIZEDforGC"  /* confirmed */

/* One game file (0xE00 bytes). Checksum covers +0x000..+0xDEF (0x6F8 u16le
 * words, tag included); magic+"CS" + 48-bit sum live at +0xDF8. */
typedef struct {
    /* +0x000 tag: USED/EMPTY. confirmed (written f000:08fe / format f000:0d7a,
     * tested by verify f000:095a via tag compare f000:0e58). */
    char     tag[16];
    /* +0x010 copy of RAM c400-c4ff: 256 script-progress variables (read/written
     * by script opcodes 0x30/0x31, f000:2f09). The file-list name/level/deck
     * shown for the file derive from here; individual bytes unidentified.
     * layout confirmed (table f000:f1ef entry 0); meaning guessed. */
    uint8_t  progress_c400[256];
    /* +0x110 RAM ca00-cdff, nibble-packed (byte = RAM[2k]&F | RAM[2k+1]&F<<4,
     * f000:0889; inverse f000:081c/0b48). Nearly all zero in every save.
     * layout confirmed; meaning unknown. */
    uint8_t  packed_ca00[512];
    /* +0x310 twenty 0x80-byte records = RAM d300-e6ff nibble-packed (table
     * entry 2). Each unpacked 0x100-nibble record carries small values 1..5 at
     * offsets 0xD0-0xD8 and a 1 at 0x8A; identical in all saves of this play,
     * so static per playthrough (probably new-game personality-quiz results:
     * one record per character/card). layout confirmed; meaning guessed. */
    uint8_t  packed_records[20][128];
    /* +0xD10 RAM e700-e77f: 1024 per-file seen flags, bit n = byte n/8,
     * mask 0x80>>(n%8). Set together with the shared album bit by f000:2c41
     * (id < 0x400 from script data) and script opcode 0x53. confirmed. */
    uint8_t  seen_flags[128];
    /* +0xD90 RAM e780-e784: five member slots, 0xFF = empty (here: 02 FF..).
     * f000:155c builds one 16-byte screen object at 0800+16*i per non-empty
     * slot; f000:11d6/210f scan it. likely. */
    uint8_t  party_ids[5];
    /* +0xD95 RAM e785-e789: second five-entry list, 0xFF = empty. Cleared by
     * f000:2070, searched by f000:2129. guessed. */
    uint8_t  second_list[5];
    /* +0xD9A RAM e78a-e793: 10 bytes copied at new game from a ROM-bank-0xF9
     * table picked by ROM word f000:f370 (f000:152a; row seen in ROM file at
     * 0x19D838). source likely; meaning unknown. */
    uint8_t  start_table[10];
    /* +0xDA4 play time from RAM 0670: frames 0-74, seconds, minutes, hours;
     * ticked at 75 Hz by the timer handler f000:1e38, stops at 99:59:59.
     * Shown on the file list (00:00:42 here). confirmed. */
    uint8_t  time_frames, time_sec, time_min, time_hours;
    /* +0xDA8 RAM 0674 (here 0x0184): set from ROM word f000:f378 at new game
     * (f000:1f53), stored by f000:16d2; 0xFFFF skips a scene step in f000:056e.
     * guessed. */
    uint16_t var_0674;
    /* +0xDAA RAM 06fc-06ff (here 13 00 00 00); 06fd-06ff zeroed at new game.
     * guessed. */
    uint8_t  var_06fc[4];
    /* +0xDAE unwritten, zero, but inside the checksummed range. confirmed. */
    uint8_t  unused[0x42];
    /* +0xDF0 unwritten, zero, outside the checksummed range. confirmed. */
    uint8_t  unused_tail[8];
    /* +0xDF8 "CS" (0x5343) + 48-bit word sum (low, carry, carry-of-carry).
     * confirmed (f000:0911 write, f000:095a check). */
    uint16_t check_magic;
    uint16_t check_lo, check_mid, check_hi;
} wc_file_t;

/* Suspend snapshot 0x2A50-0x7F4F (17 RAM blocks per ROM table f000:f183).
 * Written with tag USED when the in-play Y menu opens (f000:09c2, requested
 * via RAM 06f8 bit 0, dispatched each frame by f000:3df9); tag set back to
 * EMPTY on resume / after Continue loads it (f000:0de4, script op 0xa2);
 * choosing Suspend keeps it. Checksum covers 0x2A50-0x7F3F (0x2A78 words);
 * Continue is offered only if tag + checksum verify (f000:0af5 via f000:4436).
 * All block layouts confirmed; per-block meanings below. */
typedef struct {
    char     tag[16];            /* +0x000 USED/EMPTY. confirmed. */
    uint8_t  ram_0600[0x200];    /* +0x010 game vars incl. play time. likely. */
    uint8_t  ram_0980[0x14];     /* +0x210 game vars. likely. */
    uint8_t  ram_0800[0x100];    /* +0x224 16 screen objects x16 B. likely. */
    uint8_t  ram_0a00[0x80];     /* +0x324 8 actor slots x16 B. likely. */
    uint8_t  ram_c000[0x400];    /* +0x3A4 work area. unknown. */
    uint8_t  ram_c400[0x100];    /* +0x7A4 progress block (as file). likely. */
    uint8_t  ram_c500[0x100];    /* +0x8A4 battle/script work. unknown. */
    uint8_t  ram_c600_packed[0x200]; /* +0x9A4 work (nibble-packed). unknown. */
    uint8_t  ram_ca00_packed[0x200]; /* +0xBA4 (as file). likely. */
    uint8_t  ram_ce00_packed[0x280]; /* +0xDA4 work (nibble-packed). unknown. */
    uint8_t  ram_d300_packed[0xA00]; /* +0x1024 records (as file). likely. */
    uint8_t  ram_e700[0x80];     /* +0x1A24 seen flags (as file). likely. */
    uint8_t  ram_e780[0x0A];     /* +0x1AA4 two 5-entry lists. likely. */
    uint8_t  ram_e78a[0x0A];     /* +0x1AAE start table. likely. */
    uint8_t  ram_4600[0x3400];   /* +0x1AB8 video tile RAM. likely. */
    uint8_t  ram_ea00[0x400];    /* +0x4EB8 work area. unknown. */
    uint8_t  ram_fc00[0x200];    /* +0x52B8 palette work copy. likely. */
    uint8_t  unused[0x38];       /* +0x54B8 zero, checksummed. confirmed. */
    uint8_t  unused_tail[8];     /* +0x54F0 zero, not checksummed. confirmed. */
    uint16_t check_magic;        /* +0x54F8 "CS". confirmed. */
    uint16_t check_lo, check_mid, check_hi; /* +0x54FA 48-bit sum. confirmed. */
} wc_suspend_t;

typedef struct {
    uint8_t  unused_head[16];    /* 0x0000 zero. confirmed. */
    char     signature[16];      /* 0x0010 WILDCARDSD927Ver. confirmed. */
    uint16_t last_file;          /* 0x0020 last saved file 0..2. confirmed. */
    uint8_t  sig_pad[14];        /* 0x0022 zero. confirmed. */
    char     build_date[16];     /* 0x0030 "00/12/1916:14:36". confirmed. */
    uint8_t  unused_hdr[16];     /* 0x0040 zero. confirmed. */
    wc_file_t files[3];          /* 0x0050/0x0E50/0x1C50. confirmed. */
    wc_suspend_t suspend;        /* 0x2A50. confirmed. */
    char     album_tag[16];      /* 0x7F50 INITIALIZEDforGC. confirmed. */
    /* 0x7F60 shared 1024 seen flags, same bit numbering, no checksum.
     * Set with the per-file bit (f000:2c41, opcode 0x53); tested by f000:6c95
     * and opcode 0xac; feeds the Album screen. confirmed. */
    uint8_t  album_flags[128];
    uint8_t  unused_chk[16];     /* 0x7FE0 zero; INITforCHK test disabled
                                    (ROM f000:ffe0 = 01, f000:0cc4). confirmed. */
    uint8_t  unused_end[16];     /* 0x7FF0 zero. confirmed. */
} wc_sram_t;

#endif
