/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Rockman EXE N1 Battle (WonderSwan, Japan Rev 1), from the JidouGhost-TL ghidra-wonderswan research wiki. */
/* Rockman EXE N1 Battle (WonderSwan) - cartridge SRAM save layout.
 *
 * 32 KB SRAM. Two save blocks, each kept as two copies (A/B) with a
 * 12-byte header. Copy A is tried first; copy B is the fallback.
 *   game save (block 0): A @0x2000, B @0x1000, payload 0x466 bytes
 *   system data (block 1): A @0x5800, B @0x4800, payload 0xef0 bytes
 * Everything else in SRAM is never written (stays zero).
 * Internal EEPROM is not used by this game.
 *
 * Address formula in code (2000:0cf3/0ea2/10dd): SRAM window 1000:((block +
 * 2*copy) * 0x3800) + 0x2000; the 32 KB SRAM mirrors in the 64 KB window.
 *
 * Confidence key: confirmed / likely / guessed / unknown (see the save map page on the wiki).
 */
#ifndef ROCKMAN_EXE_N1_BATTLE_SAVE_H
#define ROCKMAN_EXE_N1_BATTLE_SAVE_H

#include <stdint.h>

/* 12-byte block header. confirmed: code 2000:0cf3 checks, 2000:10dd writes. */
typedef struct {
    char sig[4];        /* "INTI". confirmed: compared vs ROM text, code 2000:0d6c */
    uint16_t checksum;  /* 16-bit sum of payload bytes (u16le). confirmed: 2000:1188
                           writes, 2000:0db6 checks; recomputed over every save seen */
    uint16_t length;    /* Payload length (u16le): 0x0466 game, 0x0ef0 system.
                           confirmed: must equal requested size, code 2000:0d9f */
    uint8_t format1;    /* Always 1; checked. confirmed: code 2000:0d81 */
    uint8_t format2;    /* Always 2; written, not checked. confirmed: code 2000:11c7 */
    uint8_t block_no;   /* 0 = game save, 1 = system data. confirmed: code 2000:11cf */
    uint8_t valid_flag; /* Always 1; checked. confirmed: code 2000:0d90 */
} save_header_t; /* 12 bytes */

/* One chip-folder entry. confirmed: code 6264:07c8 inits 30x (0,FF);
 * swap diff between two saves moved pairs (01 01)/(04 02); writer 6264:0ab5/0ac6. */
typedef struct {
    uint8_t chip_id;   /* Chip id (1=Cannon, 4=Shotgun, 16=Mini bomb, 23=Sword,
                          119=Recovery-50 on screen). 0 in empty entries. */
    uint8_t deck_slot; /* Program-deck slot this entry is placed in, FF = none. */
} folder_entry_t; /* 2 bytes */

/* Game-save payload: 0x466 bytes = RAM 0c00:337c-37e1 (linear F37C-F7E1).
 * Saved by 2000:0ea2/10dd from callers 3000:a9c4 (save menu), 2000:f2c7,
 * 3000:3749; loaded by 2000:0fb6/12ee (continue path 2000:a1d6). */
typedef struct {
    uint8_t navi_value;      /* +0x000 (200c) Value stored with navi id (50 in
                                natural save). guessed: set with id by 6264:0819 */
    uint8_t navi_id;         /* +0x001 (200d) Navi in use; ids >= 200 are navis,
                                200 in natural save. likely: gate at 6264:0819,
                                init 0 at 6264:06e8, confirmed by a live RAM watch */
    uint8_t deck_slots[12];  /* +0x002 (200e) Program deck: folder-entry number
                                per slot, FF = empty. confirmed: init FF at
                                6264:06e1, setter 6264:071a, swap diff + watch */
    folder_entry_t folder[30]; /* +0x00e (201a) Chip folder. confirmed: screen
                                shows the same 7 chips in the same order */
    uint8_t folder_bytes[2]; /* +0x04a (2056) Cleared with folder. unknown:
                                code 6264:080a/0812, zero in all saves */
    uint8_t unk_2058;        /* +0x04c (2058) Cleared at new game. unknown:
                                code 6264:14f8, confirmed by a live RAM watch */
    uint8_t unk_2059;        /* +0x04d (2059) Zero in all saves. unknown: diff */
    uint8_t collection[249]; /* +0x04e (205a) One byte per chip id 0-248:
                                bit7 = seen (Data Library), bits0-6 = count
                                (cap 9, cap 1 for ids >= 200). confirmed:
                                code 6264:016a/0189/01bc/01da/0196; matches
                                folder in natural save */
    uint8_t pack_list[249];  /* +0x147 (2153) Chip ids present in pack, id
                                order, rest FF. likely: rebuilt by 6264:02ab;
                                all FF in saves (pack empty) */
    uint8_t pack_counts[249];/* +0x240 (224c) Chips per id held in pack.
                                likely: cleared 6264:0267, read by 6264:02ab;
                                all 0 in saves */
    uint8_t unk_2345[14];    /* +0x339 (2345) Zero in all saves. unknown:
                                head of record handled at 6264:1573 */
    uint16_t navi_record_a[4]; /* +0x347 (2353) Four values copied from a
                                record (39,0,0,0). guessed: 6264:15f3-1638 */
    uint16_t record_a_end;   /* +0x34f (235b) 0x8000 = not set. likely:
                                code 6264:1643 */
    uint8_t unk_235d;        /* +0x351 (235d) Set to 0. unknown: 6264:1650 */
    uint8_t unk_235e;        /* +0x352 (235e) Set to 1. unknown: 6264:165c */
    uint8_t unk_235f[78];    /* +0x353 (235f) Zero in all saves. unknown: diff */
    uint8_t list1[6];        /* +0x3a1 (23ad) 6-entry list, FF = empty;
                                holds 01 02 03. likely: FF-fill 6264:0004 via
                                6264:1599, appends 1-3 at 6264:1661 */
    uint8_t list2[6];        /* +0x3a7 (23b3) 6-entry list, FF = empty;
                                holds 00. likely: FF-fill, one append */
    uint16_t navi_record_b[5]; /* +0x3ad (23b9) Five values, 0x8000 = not set
                                (39,0,0,0,8000). guessed: init 0x8000 at
                                60f8:00c1-0100 via ptr RAM 0c00:2802, confirmed by a live RAM watch */
    uint8_t unk_23c3[111];   /* +0x3b7 (23c3) Zero in all saves. unknown: diff;
                                RAM 0c00:3733 used as struct ptr at 2000:c071 */
    uint8_t maxmin_pair[2];  /* +0x426 (2432) Max/min tracked values (compared
                                and stored together). likely: 3000:0960-0997
                                max/min store, 3000:9ebe tier compare vs 29/19 */
    uint8_t counter_99;      /* +0x428 (2434) Counter capped at 99. likely:
                                code 2000:fe8a */
    uint8_t unk_2435;        /* +0x429 (2435) Zero in all saves. unknown: diff */
    uint16_t counters_999[2];/* +0x42a (2436) Two counters capped at 999.
                                likely: code 3000:0761, 3000:07a8 */
    uint8_t unk_243a[4];     /* +0x42e (243a) Read for display (first byte:
                                0 shows one glyph, else value+0x38). likely:
                                code 3000:2b0f-2d1a, 3000:64ea-65cd; second
                                byte is max-tracked at 3000:6536 */
    uint8_t counters_99a[4]; /* +0x432 (243e) Four counters capped at 99.
                                likely: code 3000:4b12-4b95 */
    uint8_t counters_99b[4]; /* +0x436 (2442) Four counters capped at 99.
                                likely: code 3000:684e-68d1 */
    uint16_t counters_999x8[8]; /* +0x43a (2446) Eight counters capped at 999,
                                added into system records. likely:
                                code 3000:5a60-5cfd, 3000:349b-35d6 */
    uint16_t totals_9999[4]; /* +0x44a (2456) Four running totals capped at
                                9999. likely: code 3000:650f-660a */
    uint16_t money_raw;      /* +0x452 (245e) Money in hundreds of zenny
                                (30 = 3000z on screen). confirmed: x100 at
                                display 2000:960e, screen shows 3000z */
    uint16_t unk_2460;       /* +0x454 (2460) 39 in natural save. unknown: no
                                code refs found */
    uint8_t unk_2462[8];     /* +0x456 (2462) Zero in all saves. unknown: diff */
    uint16_t playtime_ticks; /* +0x45e (246a) Tick counter; at 2100 resets and
                                adds a minute. confirmed: code 2000:99ba;
                                diff between two saves 0x045e->0x062c */
    uint16_t playtime_minutes; /* +0x460 (246c) Play minutes, stops at 5999
                                (99:59). likely: code 2000:99de-9a02 */
    uint8_t message_seen;    /* +0x462 (246e) Set to 1 after one-time message
                                (text 0x418) shows. likely: 2000:cabc/cae7 */
    uint8_t unk_246f[3];     /* +0x463 (246f) Zero in all saves. unknown: diff */
} game_payload_t; /* 0x466 bytes */

/* One 26-byte system record. likely/guessed: record size 0x1a at 3000:0c66;
 * 28 records taken at first power-on (3000:0bb9-0d69); in-use records
 * 100-126 hold structured table data, record 127 is FF-filled. */
typedef struct {
    uint8_t flags[2];     /* +0x00: 00 ff in filled records, ff ff in rec 127 */
    uint8_t zero2[2];     /* +0x02: always 0 (set at pool-take, 3000:0c6e) */
    uint8_t ffff[2];      /* +0x04: always ff in filled records */
    uint16_t w6;          /* +0x06: 0x003e in filled records */
    uint16_t w8;          /* +0x08: 0x0017 in filled records */
    uint16_t wa;          /* +0x0a: 0x001e in filled records */
    uint16_t id;          /* +0x0c: descending id (0x6f..0x02) */
    uint16_t wc8;         /* +0x0e: 0x32c8 in filled records */
    uint8_t rest[10];     /* +0x10: per-record data from ROM tables
                             (60f8:134f area via 3000:0bb9 loop) */
} sys_record_t; /* 26 bytes */

/* System-data payload: 0xef0 bytes = RAM 0084:0002-08f1 (linear 0842-1731).
 * Created at first power-on when no valid block exists (3000:0bb9-0d69),
 * also saved from 3000:4145, 3000:46ac, 3000:51d5. */
typedef struct {
    uint8_t in_use[128];  /* +0x000 (580c) Record numbers in use, in order
                             (28 at first power-on: 7f down to 64), rest 0.
                             likely: code 3000:0c27-0c4f */
    uint8_t pool[128];    /* +0x080 (588c) Pool 00-7f; free numbers taken from
                             its end. likely: code 3000:0c0c-0c3b */
    uint8_t records_used; /* +0x100 (590c) Records in use (0x1c = 28).
                             likely: code 3000:0bf6, 3000:0c43 */
    uint8_t pool_size;    /* +0x101 (590d) Free numbers left (0x64 = 100).
                             likely: code 3000:0bff, 3000:0c27 */
    sys_record_t records[128]; /* +0x102 (590e) 128 x 26-byte records.
                             likely: size/loop at 3000:0c66/0d55 */
    uint8_t tail[238];    /* +0xd02 (660e) Mostly FF with values near the end
                             (matches record 100 bytes 6-25: scratch copy?).
                             unknown: unchanged in all saves */
} system_payload_t; /* 0xef0 bytes */

#endif
