/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of One Piece: Treasure Wars 2: Buggy Land e Youkoso, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save format: From TV Animation One Piece - Treasure Wars 2 - Buggy Land e Youkoso.
 * Cart SRAM 32 KiB, used 0x0000-0x2B4B. Internal EEPROM holds no save data.
 * All multi-byte integers little-endian. All block offsets/sizes verified against
 * ROM disassembly (seg 4000 file base 0x740000): writers 4000:00fa/0182/031a,
 * loaders 4000:0144/0238/03bc, seal 4000:00bc, verify 4000:008e, merge 4000:0494,
 * dispatchers 5000:2f38/2f9a, boot 6000:09be; cross-checked over all 89 SRAM images.
 * RAM addrs below are the copy source/dest used by the store/load routines. */

#ifndef TW2_BUGGY_SAVE_H
#define TW2_BUGGY_SAVE_H

#include <stdint.h>

/* All structs are byte-packed: the ROM copies raw byte runs (REP MOVSB), so
 * u16 fields also sit at odd offsets (e.g. char.ram_ptr at +0x19). */
#if defined(__GNUC__) || defined(__clang__)
#define TW2_PACKED __attribute__((packed))
#else
#define TW2_PACKED
#pragma pack(push, 1)
#endif

#define TW2_SRAM_SIZE   0x8000u  /* cart SRAM size */
#define TW2_MAGIC       "- OnePiece TW2 -" /* 16-byte tag at 0x10, checked by 4000:0000 */
#define TW2_MAGIC_OFF   0x10u
#define TW2_HDR_OFF     0x20u    /* header block */
#define TW2_HDR_LEN     0x9cu
#define TW2_SLA0_OFF    0xBCu    /* type-A slot 0 (stage-start snapshot) */
#define TW2_SLA1_OFF    0xB7Bu   /* type-A slot 1 (in-play; CONTINUE reads this) */
#define TW2_SLA_LEN     0xABFu
#define TW2_SLB0_OFF    0x163Au  /* type-B slots (empty in all 89 saves) */
#define TW2_SLB1_OFF    0x20C3u
#define TW2_SLB_LEN     0xA89u
#define TW2_USED_END    0x2B4Cu  /* first unused byte; 0x2B4C+ is zero */

/* Checksum: u16 word at block start = ~sum16 of the bytes AFTER the word
 * (8-bit values added with 16-bit wrap; i.e. NOT16(sum)). Covers the whole
 * block except the check word itself. Empty sealed block reads 0xFFFF. */

/* ---- header block @0x20, len 0x9C (store 4000:00fa, load 4000:0144) ---- */
typedef struct {
    uint16_t check;      /* @0x00: NOT16(sum of bytes 0x02..0x9B) */
    uint8_t  reserved[16]; /* @0x02 (file 0x22): always zero in all saves */
    uint8_t  shuffle[30];  /* @0x12 (file 0x32, RAM 0x0aaa): fixed table, permutation
                              of 0x00..0x18 then zeros; byte-identical in all saves */
    uint8_t  progress[96]; /* @0x30 (file 0x50, RAM 0x0a12): shared progress bits;
                              later saves set [0x08]=02,[0x10]=01; word [0] merges into RAM
                              on load keeping RAM bits 0,13-15 (merge 4000:0494:
                              RAM=(RAM&0xE001)|(SRAM&0x1FFE)) */
    uint8_t  sys[12];      /* @0x90 (file 0xB0, RAM 0x2580): system flags; later saves read
                              17 05 00 c0 00.. (the value changes across several saves at format/boot) */
} TW2_PACKED tw2_header_t; /* sizeof = 0x9C */

/* ---- session block, 0x26 bytes (slot A @slot+0x04 from RAM 0x0db0;
 * slot B @slot+0x06). Byte 0 is the game-mode/type byte itself. ---- */
typedef struct {
    uint8_t  mode;       /* +0x00 ([0xdb0]): 0 = story/type-A path (all saves);
                            1 would select the type-B slot writer */
    uint8_t  resume_a;   /* +0x01 ([0xdb1]): resume setting, latched from RAM [0x0113]
                            when saved with AX&1 (A1: 0x39; A0, saved with AX=0: 0x53) */
    uint8_t  resume_b;   /* +0x02 ([0xdb2]): second latch of RAM [0x0113] (0x39 both) */
    uint8_t  misc;       /* +0x03 ([0xdb3]): session misc (A1: 00->01->ff over the run) */
    uint8_t  pad0405[2]; /* +0x04: always zero */
    uint8_t  unk06;      /* +0x06 ([0xdb6]): 00 in A0, 01 in A1 */
    uint8_t  counter;    /* +0x07 ([0xdb7]): counts up over the run (00->02->06 in A1) */
    uint16_t db8_word;   /* +0x08 ([0xdb8]): 0x4000 whenever slot in use, else 0.
                            Stored bytes 00 40 (slot+0x0C). db8 is cleared by game
                            init (5000:009e); db9=0x40 writer unknown. NOT the
                            session flags (those live at +0x10). */
    uint8_t  cnt_a;      /* +0x0A ([0xdba]): 00 early in a run, then 05 later */
    uint8_t  cnt_b;      /* +0x0B ([0xdbb]): 00 early in a run, then 04 later */
    uint8_t  pad0c0d[2]; /* +0x0C: always zero */
    uint8_t  unk0e;      /* +0x0E ([0xdbe]): 01 whenever slot in use */
    uint8_t  phase;      /* +0x0F ([0xdbf]): ff early, 01 later in the run */
    uint16_t flags;      /* +0x10 ([0xdc0]): session flags, 0x1701 in every in-use
                            slot (slot+0x14, e.g. file 0xB8F). Writer copies RAM
                            0xdb0+0x10=0xdc0 here (4000:0182 SI=0xdb0->slot+0x04),
                            and 5000:2e8e rebuilds exactly this value from the sys
                            word 0x0517: (0x17<<8)|1. Bit 0x400 set = saves
                            allowed; 0x4000 clear = load picks subslot 1; 0x80
                            clear in the file (set live after a load). */
    uint8_t  dc2;        /* +0x12 ([0xdc2]): sys bits 8-9 (0x01 from 0x0517,
                            written by 5000:2e8e) */
    uint8_t  dc3;        /* +0x13 ([0xdc3]): sys bits 10-11 (0x01 from 0x0517,
                            written by 5000:2e8e) */
    uint8_t  unk14[4];   /* +0x14: 07 07 07 07 whenever slot in use */
    uint8_t  pad18[3];   /* +0x18: always zero */
    uint8_t  unk1b;      /* +0x1B: 00, except 07 in some A1 saves partway through a run */
    uint16_t step_cur;   /* +0x1C: resume flow step, current (A0: 2; A1: 0x1F) */
    uint16_t step_prev;  /* +0x1E: resume flow step, previous (A0: 1; A1: 0x1E) */
    uint8_t  pad20[4];   /* +0x20: always zero */
    uint8_t  tail[2];    /* +0x24: 01 01 whenever slot in use */
} TW2_PACKED tw2_session_t; /* sizeof = 0x26 */

/* ---- character record, 0xF3 bytes, 7 per slot (slot A @slot+0x2A+i*0xF3
 * from RAM 0x0dd6; slot B @slot+0x2C). Field roles from diffs across several
 * real saves; screen tie: one save's rec0 HP 15/15 TP 8/8 shown in pause menu. ---- */
typedef struct {
    uint8_t  char_id;    /* +0x00: character id (03 Luffy/human, 00/01/02/04 CPU,
                            05/06 unused in this run) */
    uint8_t  roster[3];  /* +0x01: static per-char triple (order/rank params?) */
    uint8_t  hp_base;    /* +0x04: HP base value */
    uint8_t  tp_base;    /* +0x05: TP base value */
    uint8_t  hp_cur;     /* +0x06: HP current (wounds show here: one save's rec1 0a->08) */
    uint8_t  tp_cur;     /* +0x07: TP current */
    uint8_t  hp_max;     /* +0x08: HP maximum */
    uint8_t  tp_max;     /* +0x09: TP maximum */
    uint8_t  pair_ab[2]; /* +0x0A: static per-char pair */
    uint8_t  active;     /* +0x0C: 01 party member, 00 unused record */
    uint8_t  pad0d;      /* +0x0D: always zero */
    uint8_t  board_pos;  /* +0x0E: board position (00 START; matches map screenshots) */
    uint8_t  unk0f;      /* +0x0F: 0x30 (0x35 on rec4) */
    uint8_t  controller; /* +0x10: 01 human, 0xFF CPU, 00 unused */
    uint8_t  slot_num;   /* +0x11: record index 0..6 */
    uint8_t  ff7[7];     /* +0x12: 0xFF fill (7 bytes) */
    uint16_t ram_ptr;    /* +0x19: 0x40xx per active char (RAM-pointer-like),
                            0xFFFF when unused */
    uint8_t  body[0xD8]; /* +0x1B..0xF2: sparse per-char state; item/equip-like fill
                            appears at +0xA7..+0xC9 (a 26-byte delta between two saves'
                            rec0, seen across 8 runs); per-byte meanings open */
} TW2_PACKED tw2_char_t; /* sizeof = 0xF3 */

/* ---- type-A slot @0xBC/@0xB7B, len 0xABF (store 4000:0182, load 4000:0238,
 * in-use test 4000:02f8). Fully contiguous; field order = copy order. ---- */
typedef struct {
    uint16_t   check;      /* +0x000: block checksum (NOT16 of bytes +0x002..) */
    uint16_t   in_use;     /* +0x002: 1 = slot holds a save, 0 = empty */
    tw2_session_t session; /* +0x004, 0x26: session/mode block (RAM 0x0db0) */
    tw2_char_t chars[7];   /* +0x02A, 0x6A5: party records (RAM 0x0dd6) */
    uint8_t    board_magic;/* +0x6CF (RAM 0x147b): stage/step counter, first board
                              byte (00->01->02->03 across several saves through a run) */
    uint8_t    board[0x97];/* +0x6D0: board state; progress marks near +0x49
                              (file 0x1293 area); per-byte meanings open */
    uint8_t    prog_copy[0x60]; /* +0x767: snapshot of RAM 0x0a12 progress at save
                              time (mirrors the header copy: one save has [0x08]=02,
                              [0x10]=01 in both; A0's copy is frozen zeros) */
    uint8_t    ext1[0x10]; /* +0x7C7: RAM 0x0a72 block (progress extension; zero
                              in all saves but really copied) */
    uint8_t    ext2[0x28]; /* +0x7D7: RAM 0x0a82 block (same note) */
    uint8_t    map1[0x100];/* +0x7FF: map layer 1 (RAM 0x1593; all zero in saves) */
    uint8_t    map2[0x100];/* +0x8FF: map layer 2 (RAM 0x1693; static stage map,
                              byte-identical in every in-use slot) */
    uint8_t    ev_flags[0x20]; /* +0x9FF: event flags (RAM 0x285d; bits accumulate) */
    uint8_t    ev_log[0xA0];   /* +0xA1F: event log (RAM 0x28c9), 40 x u8[4]
                              append-only records (kinds 01xxxxxx events,
                              03000000 separators); zero-padded */
} TW2_PACKED tw2_slot_a_t; /* sizeof = 0xABF */

/* ---- type-B slot @0x163A/@0x20C3, len 0xA89 (store 4000:031a, load 4000:03bc,
 * in-use test 4000:0472, unreferenced). Same shape as A minus ext1/ext2 and
 * with a sys word ahead of the session. UNOBSERVED: in-use==0 in all 89 saves,
 * so inner offsets come from disassembly only (verified contiguous). ---- */
typedef struct {
    uint16_t   check;      /* +0x000: block checksum */
    uint16_t   in_use;     /* +0x002: 1 in use, 0 empty (always 0 observed) */
    uint16_t   sys_word;   /* +0x004: word copy of RAM [0x2580] */
    tw2_session_t session; /* +0x006, 0x26: session block (RAM 0x0db0) */
    tw2_char_t chars[7];   /* +0x02C, 0x6A5: party records (RAM 0x0dd6) */
    uint8_t    board[0x98];/* +0x6D1: board state (RAM 0x147b) */
    uint8_t    prog_copy[0x60]; /* +0x769: progress snapshot (RAM 0x0a12) */
    uint8_t    map1[0x100];/* +0x7C9: map layer 1 (RAM 0x1593) */
    uint8_t    map2[0x100];/* +0x8C9: map layer 2 (RAM 0x1693) */
    uint8_t    ev_flags[0x20]; /* +0x9C9: event flags (RAM 0x285d) */
    uint8_t    ev_log[0xA0];   /* +0x9E9: event log (RAM 0x28c9) */
} TW2_PACKED tw2_slot_b_t; /* sizeof = 0xA89 */

#endif
