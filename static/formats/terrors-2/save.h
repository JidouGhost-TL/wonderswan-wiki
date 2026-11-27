/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Terrors 2, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Save image layout for Terrors 2, WonderSwan cartridge EEPROM.
 *
 * The game keeps ONE bookmark (no slots) in a 2 KiB serial EEPROM image:
 * two identical 0x180-byte copies back to back, then 0x500 unused bytes.
 * Each copy is 24 groups of 16 bytes; every group is 14 data bytes followed
 * by 1 check word (u16le) = sum of the 7 data words mod 0x10000.
 * Copy 1 lives at 0x000, copy 2 (backup) at 0x180; unused space at 0x300.
 * The console internal EEPROM is never touched by this game.
 *
 * In RAM the same 0x180 bytes sit at 0:0BB6-0:0D35 (save offset + 0xBB6).
 * The writer (4000:8f18) streams that RAM block to both EEPROM copies,
 * replacing every 8th word with the running 16-bit sum; the loader
 * (4000:8fec) verifies each group while reading and falls back to copy 2
 * for an early bad group (see the save map page on the wiki).
 *
 * The structs below are packed and little-endian (some 16-bit fields sit
 * at odd addresses in the image). They are documentation plus a portable
 * parse aid; every field carries meaning, encoding, evidence (code address
 * and/or diff) and confidence (confirmed/likely/guessed).
 */
#ifndef TERRORS2_SAVE_H
#define TERRORS2_SAVE_H

#include <stddef.h>
#include <stdint.h>

#define TERRORS2_MAGIC0 0xA1F1u /* save signature, word 0 */
#define TERRORS2_MAGIC1 0x5F12u /* save signature, word 1 */
#define TERRORS2_PIC_NONE 0xFFFFu /* "no picture" marker for picture ids */

#if defined(__GNUC__) || defined(__clang__)
#define T2_PACKED __attribute__((packed))
#else
#define T2_PACKED /* unaligned u16 members need a packed-capable compiler */
#endif

/* One extra picture layer: an id plus a parameter. */
typedef struct T2_PACKED {
    uint16_t id;    /* picture id, FFFF = none. evidence: 4000:9155 copies,
                       4000:4c8d redraws. confirmed */
    uint16_t param; /* per-layer parameter (picture-specific). likely */
} t2_pic_layer_t;

/* One sprite/overlay record: 4 words passed as draw arguments (d36/d38/d3a/
 * d3c) to the picture dispatcher 4000:69a0. Only the first sprite_count
 * records are live; the rest is leftover. */
typedef struct T2_PACKED {
    uint16_t w0_picture; /* first draw argument (picture id). likely */
    uint16_t w1;         /* second draw argument (draw mode?). guessed */
    uint16_t w2;         /* third draw argument (position/variant?). guessed */
    uint16_t w3;         /* fourth draw argument (flags?). guessed */
} t2_sprite_rec_t;

/* One 0x180-byte bookmark copy, group by group. Data bytes are named per
 * field; chk_NN is group NN's check word (sum of its 7 data words). */
typedef struct T2_PACKED {
    /* group 0x00: identity + options */
    uint16_t magic0;      /* 0x00 save signature 0xA1F1. set 4000:8e06,
                             checked 4000:909e; every save. confirmed */
    uint16_t magic1;      /* 0x02 save signature 0x5F12. confirmed */
    uint8_t bookmark_present; /* 0x04 1 once bookmarked; adds the title-menu
                             continue option (cursor starts on it). set
                             4000:d2e2, read 4000:d85b; blank-vs-bookmark diff;
                             reviewer-verified. confirmed */
    uint16_t chapter;     /* 0x05 story chapter (script block 0-13) of the
                             bookmarked page; title stories start at 0/3/9/12.
                             from 0x0B0E at 4000:d2d2; resume 4000:d94c;
                             advance 4000:3923. confirmed */
    uint16_t scene;       /* 0x07 scene inside the chapter of the bookmarked
                             page. diff across save files (values 0, then 3, then 4); 4000:d2de,
                             4000:394c. confirmed */
    uint8_t text_speed;   /* 0x09 text speed 0-3 (0 fastest, 2 normal default,
                             3 slow). diff 2 vs 3 (slow) / 1 (fast); menu cap
                             4000:d3c3; timing 4000:2884. confirmed */
    uint8_t one_hand_mode; /* 0x0A one-hand mode: 0 on, 1 off (default 1).
                             diff 1 vs 0; menu cap 4000:d3cf; page handlers
                             4000:2906/3da3. confirmed */
    uint8_t extra_menu_unlocked; /* 0x0B when 1 the title menu shows an extra
                             selectable item instead of a locked one. read
                             4000:d813; NO writer in ROM (full-program scan);
                             0 in every save. likely */
    uint16_t reserved_00c; /* 0x0C padding, 0 in every save; no code reference
                             in full-program scan; zeroed by 4000:8e06.
                             likely (padding) */
    uint16_t chk_00;      /* 0x0E check for bytes 0x00-0x0D. confirmed */

    /* group 0x01: pictures */
    uint16_t background_picture; /* 0x10 background picture id at the bookmark
                             (FFFF none); redrawn on resume. diff 0x56 vs 0xC9;
                             4000:9156 save, 4000:4d0e redraw. confirmed */
    t2_pic_layer_t layers[3]; /* 0x12,0x16,0x1A three extra picture layers
                             (id+param). 4000:915e-9186 save, 4000:4c9a-4ce5
                             redraw. likely */
    uint16_t chk_01;      /* 0x1E check for bytes 0x10-0x1D. confirmed */

    /* groups 0x02-0x04: story variables (7 words + check each) */
    uint16_t vars_0_6[7]; /* 0x20 vars 0-6. script op 4000:3670 (ALU 4000:386a:
                             1 add, 2 sub saturating at 0, 3 set, 4-7 compare
                             without storing). cleared at new story 4000:8e85.
                             diff: var 1 went 0->1 while reading on. confirmed */
    uint16_t chk_02;      /* 0x2E check for bytes 0x20-0x2D. confirmed */
    uint16_t vars_7_13[7]; /* 0x30 vars 7-13; cleared at new story; 0 in every
                             save. confirmed */
    uint16_t chk_03;      /* 0x3E check for bytes 0x30-0x3D. confirmed */
    uint16_t vars_14_20[7]; /* 0x40 vars 14-20. NOT cleared at new story
                             (clear range ends at var 15): var 15 = system
                             timer value sampled at story start/resume
                             (4000:e20b/4000:db76 from 0x0AA5); vars 17/18/19
                             bias how vars 0/1/2 are TESTED in chapter ranges
                             0-2/3-8/9-11 (4000:36bf etc.). 0 in every save.
                             confirmed (layout), likely (var roles) */
    uint16_t chk_04;      /* 0x4E check for bytes 0x40-0x4D. confirmed */

    /* group 0x05: resume state */
    uint16_t resume_script; /* 0x50 script routine rerun on resume (code
                             address, FFFF none). copied 4000:918e, resume
                             4000:4dd0; FFFF in every save. likely */
    uint8_t text_delay_base; /* 0x52 base char delay (always 3). set at story
                             start 4000:e1ed; combined with text_speed into
                             delay ticks 4000:2884. confirmed */
    uint8_t bookmarked_once; /* 0x53 set to 1 by every bookmark 4000:d2e8;
                             blank vs bookmark diff. likely */
    uint16_t sprite_count; /* 0x54 live sprite records 0-8. copied 4000:91ab,
                             resume loop 4000:4d4e, cap 8 at 4000:9290;
                             0 in every save. likely */
    uint8_t reserved_056[8]; /* 0x56 padding, 0 everywhere; no code reference.
                             likely (padding) */
    uint16_t chk_05;      /* 0x5E check for bytes 0x50-0x5D. confirmed */

    /* groups 0x06-0x11: scene history (14 data bytes + check each) */
    struct T2_PACKED { uint8_t data[14]; uint16_t check; } hist[12];
                             /* 0x60-0x11F read-back log of visited scenes,
                             one byte per entry. append 4000:4e5c and
                             step-back 4000:3fa3 skip the check bytes. diff:
                             1 entry, then 5, then 6 while reading on.
                             confirmed */
    /* group 0x12: history tail + write position */
    uint8_t hist_tail[12];    /* 0x120-0x12B history bytes 192-203 (zero until
                             the log grows past 192 raw bytes). confirmed */
    uint16_t history_pos;     /* 0x12C write position into the history (raw
                             bytes incl. skipped check slots). 4000:4e5c/
                             4000:3fa3; diff 1/5/6. confirmed */
    uint16_t chk_12;          /* 0x12E check for bytes 0x120-0x12D. (NOT a
                             field: it only equals history_pos while the
                             history tail is zero.) confirmed */
    /* groups 0x13-0x16: sprite records (14 data bytes + check each) */
    struct T2_PACKED { uint8_t data[14]; uint16_t check; } spr[4];
                             /* 0x130-0x16F sprite record data (8 records x
                             4 words = 64 bytes here + 8 in group 0x17).
                             leftover data in saves (count 0). likely */
    /* group 0x17: sprite tail + trailing padding */
    uint16_t spr_tail[4];     /* 0x170-0x177 sprite data words 28-31 = record 7.
                             likely */
    uint8_t reserved_178[6];  /* 0x178-0x17D trailing padding, 0 everywhere;
                             no code reference. likely (padding) */
    uint16_t chk_17;          /* 0x17E check for bytes 0x170-0x17D. confirmed */
} t2_copy_head_t;

#undef T2_PACKED

/* Byte-exact raw view of one copy: 24 groups x (7 data words + check). */
typedef struct {
    struct { uint16_t data[7]; uint16_t check; } group[24];
} t2_copy_raw_t;

/* Whole 2 KiB cartridge-EEPROM image. */
typedef struct {
    t2_copy_raw_t copy1; /* 0x000 first bookmark copy. confirmed */
    t2_copy_raw_t copy2; /* 0x180 backup copy, same layout/checks. read only
                            when copy 1 fails a check in bytes 0x000-0x14F
                            (4000:9041). confirmed */
    uint8_t unused[0x500]; /* 0x300 not used, zero in every save; the writer
                            only covers 0x000-0x2FF. confirmed */
} t2_eeprom_t;

/* Offsets of the fields above plus the tail of the copy. */
enum {
    T2_OFF_HISTORY_POS = 0x12C,   /* u16 write position into the history (raw
                             bytes incl. skipped check slots). code 4000:4e5c/
                             4000:3fa3; diff 1/5/6. confirmed */
    /* 0x12E is group 0x12's check word (NOT a field: it only equals the
     * history length while the history tail is zero). confirmed */
    T2_OFF_SPRITES = 0x130,       /* 8 t2_sprite_rec_t to 0x177 (check words
                             inside skipped). leftover data in saves (count 0).
                             likely */
    T2_OFF_SPRITES_END = 0x178,
    T2_OFF_RESERVED_178 = 0x178,  /* 6 bytes trailing padding, 0 everywhere;
                             no code reference. likely (padding) */
    T2_COPY_SIZE = 0x180,
    T2_IMAGE_SIZE = 0x800
};

_Static_assert(sizeof(t2_copy_raw_t) == 0x180, "copy size");
_Static_assert(sizeof(t2_eeprom_t) == 0x800, "image size");
_Static_assert(offsetof(t2_eeprom_t, copy2) == 0x180, "copy2 off");
_Static_assert(offsetof(t2_eeprom_t, unused) == 0x300, "unused off");
_Static_assert(offsetof(t2_copy_head_t, chk_00) == 0x0E, "chk_00 off");
_Static_assert(offsetof(t2_copy_head_t, background_picture) == 0x10, "bg off");
_Static_assert(offsetof(t2_copy_head_t, vars_0_6) == 0x20, "vars0 off");
_Static_assert(offsetof(t2_copy_head_t, chk_02) == 0x2E, "chk_02 off");
_Static_assert(offsetof(t2_copy_head_t, vars_7_13) == 0x30, "vars7 off");
_Static_assert(offsetof(t2_copy_head_t, chk_03) == 0x3E, "chk_03 off");
_Static_assert(offsetof(t2_copy_head_t, vars_14_20) == 0x40, "vars14 off");
_Static_assert(offsetof(t2_copy_head_t, chk_04) == 0x4E, "chk_04 off");
_Static_assert(offsetof(t2_copy_head_t, resume_script) == 0x50, "resume off");
_Static_assert(offsetof(t2_copy_head_t, sprite_count) == 0x54, "sprcount off");
_Static_assert(offsetof(t2_copy_head_t, chk_05) == 0x5E, "chk_05 off");
_Static_assert(offsetof(t2_copy_head_t, hist) == 0x60, "history off");
_Static_assert(offsetof(t2_copy_head_t, history_pos) == 0x12C, "histpos off");
_Static_assert(offsetof(t2_copy_head_t, chk_12) == 0x12E, "chk_12 off");
_Static_assert(offsetof(t2_copy_head_t, spr) == 0x130, "sprites off");
_Static_assert(offsetof(t2_copy_head_t, reserved_178) == 0x178, "res178 off");
_Static_assert(offsetof(t2_copy_head_t, chk_17) == 0x17E, "chk_17 off");
_Static_assert(sizeof(t2_copy_head_t) == 0x180, "copy head size");

#endif /* TERRORS2_SAVE_H */
