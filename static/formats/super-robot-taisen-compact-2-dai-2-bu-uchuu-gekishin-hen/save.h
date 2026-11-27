/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Super Robot Taisen Compact 2 Dai-2-bu: Uchuu Gekishin Hen, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image: Super Robot Taisen Compact 2 Part 2 (WonderSwan, cart SRAM 32 KiB).
 *
 * Battery memory holds live game state in 0x0000-0x33E6 plus the save area
 * 0x33E7-0x7427: one battle save ("suspend", resumed via Continue), two
 * numbered Data slots (intermission saves, loaded via Load), and four clear
 * records (next-part transfer data). Each slot/record ends with a
 * marker (0x007B = in use, 0xFFFF = empty) and a 16-bit checksum.
 * The whole area is guarded by a signature (0x007B) and an area checksum,
 * each stored twice (head and tail).
 *
 * All multi-byte integers are little-endian. Comment tags:
 *   confirmed = two independent kinds of evidence (code + diff/screenshot)
 *   likely    = one solid kind (code or diff), consistent with the rest
 *   guessed   = weak or single-sample evidence, or inherited from the
 *               sibling Part 3 analysis and consistent here
 */
#ifndef SRT_COMPACT2_P2_SAVE_H
#define SRT_COMPACT2_P2_SAVE_H

#include <stdint.h>

#pragma pack(push, 1) /* on-disk layout: no padding */

#define SRT_SAVE_SIG      0x007Bu  /* in-use marker / area signature */
#define SRT_SAVE_EMPTY    0xFFFFu  /* empty marker */
#define SRT_SAVE_SIZE     0x8000u  /* 32 KiB cartridge SRAM */

/* ---- shared record layouts ------------------------------------------- */

/* One on-map battle unit, 58 bytes. Copied from work SRAM 0x1515
 * (54 records) by d000:a4ac; restored by d000:aa08. confirmed (copy). */
typedef struct {
    uint8_t  status;        /* +00: status flags (bit 0x20 flips when the unit
                             * acts or dies; dies -> whole record cleared
                             * except +06..+08 = FF. guessed) */
    uint8_t  flags1;        /* +01: more flags (0x83 here; bit 0x20 cleared
                             * on one unit between saves. guessed) */
    uint8_t  unk_02[4];     /* +02: zero here. unknown */
    uint8_t  group[4];      /* +06: unit class/side info (shared per group,
                             * +09 = group index 0..4. guessed) */
    uint8_t  unk_0a[6];     /* +0A: FF FF FF 00 00 00 here (hero unit has
                             * 3A FF 01 00 00 00). unknown */
    uint8_t  unk_10;        /* +10: zero here. unknown */
    uint8_t  col_x;         /* +11: map column (x). likely: equals the cursor
                             * column of the inspected unit (status screen
                             * HP match ties the record to the cursor) */
    uint8_t  row_y;         /* +12: map row (y). likely: same evidence */
    uint16_t hp;            /* +13: current HP. confirmed (status screen
                             * H 1727/3600 == record bytes BF 06/10 0E) */
    uint16_t en;            /* +15: current energy. confirmed (E 110/110) */
    uint16_t hp_max;        /* +17: max HP. confirmed (same screen) */
    uint16_t en_max;        /* +19: max energy. confirmed (same screen) */
    uint8_t  unk_1b[4];     /* +1B: zero here. unknown */
    uint8_t  w_1f;          /* +1F: small value (14h/08h). guessed */
    uint8_t  unk_20[8];     /* +20: mostly zero (hero unit: 00 13 00 14
                             * 00 00 00 00). unknown */
    uint8_t  unk_28[2];     /* +28: zero here. unknown */
    uint8_t  w_2a;          /* +2A: small counter (06->0E on the hero unit
                             * over one turn). guessed */
    uint8_t  unk_2b[5];     /* +2B: zero here. unknown */
    uint8_t  ff_30[5];      /* +30: FF bytes. confirmed (constant) */
    uint8_t  w_35;          /* +35: small value (01h/07h). guessed */
    uint8_t  w_36;          /* +36: action counter (07->00 after the unit
                             * acts). guessed (single sample) */
    uint8_t  w_37;          /* +37: small value (00h/04h). guessed */
    uint8_t  unk_38[2];     /* +38: zero here. unknown */
} srt_battle_unit;          /* 58 bytes */

/* One battle map object, 14 bytes. Copied from work SRAM 0x2151
 * (64 records) by d000:a4ac; restored by d000:aa08. confirmed (copy). */
typedef struct {
    uint8_t  b0, b1;        /* +00: 01 00 here (00 00 on record 0/9/13..).
                             * unknown */
    uint16_t marker;        /* +02: FFFF = empty record (record 9). likely */
    uint8_t  unk_04[3];     /* +04. unknown */
    uint8_t  counter;       /* +07: increments by 1 per saved turn
                             * (64->65, 65->66). likely an age/turn counter */
    uint8_t  unk_08[6];     /* +08. unknown */
} srt_battle_obj;           /* 14 bytes */

/* One owned-unit (robot) record, 17 bytes. Copied from work SRAM 0x24D1
 * (123 records) by d000:a726; restored by d000:ac94. confirmed (copy).
 * Inner fields from the sibling Part 3 code analysis, consistent with
 * the column values here: likely. */
typedef struct {
    uint8_t  flags;         /* +00: bit0 = in army (01 on 6 units here;
                             * one more record holds 6B). likely */
    uint8_t  index;         /* +01: equals the record number. confirmed */
    uint8_t  unit_type;     /* +02: unit type id. likely */
    uint8_t  upgrades[3];   /* +03: upgrade levels, one nibble each
                             * (zero = unupgraded here). likely */
    uint8_t  zero_06[4];    /* +06: zero. confirmed (zero) */
    uint8_t  pilot;         /* +0A: assigned pilot (FF = none). likely */
    uint8_t  parts[5];      /* +0B: equipped parts (FF = none). likely */
    uint8_t  group_mask;    /* +10: story-group mask (01 here). likely */
} srt_unit_rec;             /* 17 bytes */

/* One pilot record, 9 bytes. Copied from work SRAM 0x2CFC (95 records)
 * by d000:a726; restored by d000:ac94. confirmed (copy). Inner fields
 * from the sibling Part 3 analysis, consistent here: likely. */
typedef struct {
    uint8_t  in_army;       /* +00: 08 on the 4 pilots in the army. likely */
    uint16_t unit_ridden;   /* +01: unit ridden (FFFF = none here). likely */
    uint8_t  pilot_id;      /* +03: pilot id. likely */
    uint16_t points;        /* +04: points (5500/7000/10000/10500 here).
                             * likely */
    uint16_t unk_06;        /* +06: zero here. unknown */
    uint8_t  avail;         /* +08: availability flags (01 here). likely
                             * (name kept from Part 3) */
} srt_pilot_rec;            /* 9 bytes */

/* Six pilot/unit name strings, 136 bytes, game text codes (FF-terminated,
 * FE = newline, FD xx = substitution, F0+base = voiced kana; katakana
 * 0x3D+gijuon index, 0xBD = long vowel, 0xC0 = '='). Renderer f000:550c.
 * Defaults in ROM d000:b89c, copied by d000:b924. Order: male pilot
 * first. confirmed (bytes decode to the setup-screen names). */
typedef struct {
    uint8_t unit_male[27];  /* +00: male pilot unit (default アルトアイゼン) */
    uint8_t unit_female[27];/* +1B: female pilot unit (default
                             * ヴァイスリッター) */
    uint8_t full_male[26];  /* +36: male pilot full name (default
                             * キョウスケ=ナンブ). Second string starts at
                             * +26 in the sample (likely fixed, unconfirmed) */
    uint8_t full_female[26];/* +50: female pilot full name (default
                             * エクセレン=ブロウニング) */
    uint8_t short_male[13]; /* +6A: male pilot nickname (default キョウスケ).
                             * Second string starts at +13 in the sample
                             * (likely fixed, unconfirmed) */
    uint8_t short_female[17];/* +77: female pilot nickname (default
                              * エクセレン) */
} srt_names;                /* 136 bytes */

/* ---- campaign fields shared by all 3 slots (written by d000:a726) ----- */

typedef struct {
    uint32_t money;         /* funds (資金). confirmed (screen 500/1000,
                             * RAM 0244 via f000:8b5b, cap 9,999,999) */
    uint32_t counter;       /* second 32-bit counter (RAM 096b); 0 here,
                             * no other writer found. guessed */
    uint16_t total_turns;   /* total turns; screen shows +1. confirmed
                             * (screen 3/4 vs 2/3, RAM 0240) */
    uint8_t  story[32];     /* story progress block (RAM 08FC); all zero on
                             * the first map. likely */
    uint8_t  owner_name[16];/* console owner name codes (0x0B-0x24 = A-Z,
                             * NUL padded). confirmed (WONDERSWAN; reader
                             * d000:9ffe words 0x30-0x37) */
    uint16_t birth_year;    /* owner birth year (console word 0x38, BCD->int
                             * by d000:9dd8; 0 here). likely */
    uint8_t  birth_month;   /* console word 0x39 lo (0 here). likely */
    uint8_t  birth_day;     /* console word 0x39 hi (0 here). likely */
    uint8_t  sex;           /* console word 0x3A lo (0 here). likely */
    uint8_t  blood;         /* console word 0x3A hi (0 here). likely */
    srt_unit_rec  units[123];  /* owned units. confirmed (copy) */
    srt_pilot_rec pilots[95];  /* pilots. confirmed (copy) */
    uint16_t words[448];    /* 448 values used as upgrade nibbles capped
                             * at 10 (reader near d000:9xxx). likely */
    uint8_t  stock[20];     /* 20 small counters (0 here). guessed */
    srt_names names;        /* pilot/unit names. confirmed */
    uint8_t  group_flags;   /* story-route/party flags (RAM 0960, 01 here,
                             * set by d000:9518). likely */
} srt_campaign;             /* 4063 bytes (0xFDF) */

/* ---- battle-save-only head (written by d000:a4ac) --------------------- */

typedef struct {
    uint16_t battle_a;      /* 33F3: from RAM 096F; 0 here. guessed */
    uint16_t battle_b;      /* 33F5: from RAM 0971; 0 here. guessed */
    uint16_t map_index;     /* 33F7: from RAM 0248; 0 on the first map; used
                             * as a data-table index (d000:68b0, d000:b736).
                             * likely the 0-based map/stage number */
    uint16_t battle_flags;  /* 33F9: from RAM 024A (1000h here); resume ORs
                             * 0400h (d000:aa08); e000:f144 keeps low 3 bits.
                             * likely (bits partly unknown) */
    uint16_t map_turn;      /* 33FB: turns on this map from 0 (RAM 0242,
                             * cleared by c000:004e). likely (diff 2->3 over
                             * one played turn) */
    uint8_t  battle_work[32]; /* 33FD: RAM 08DC dump; only byte +0x13 (file
                             * 0x3410) nonzero (=3). guessed */
    uint8_t  cursor_row_y;  /* 341D: map cursor row from RAM 02FC (0 top,
                             * down+). confirmed (axis: c000:1310/03d8 scroll
                             * math; diff: vertical walks change this byte) */
    uint8_t  cursor_col_x;  /* 341E: map cursor column from RAM 02FB (0 left,
                             * right+). confirmed (same evidence) */
    uint16_t battle_vals[6];/* 341F: RAM 0179-0184; zero here. guessed */
} srt_battle_head;          /* 64 bytes (0x33F3-0x3432, interleaved with the
                             * campaign head; see srt_suspend) */

/* ---- full slots ------------------------------------------------------- */

/* Battle save 0x33EB-0x53C1 + marker/sum. valid = marker == SIG and the
 * stride word-sum over [0x33EB, 0x33EB+0x1FD0) matches (d000:b0a6 AX=0).
 * Resumed by コンティニュー (Continue) on the title screen. */
typedef struct {
    uint32_t money;         /* 33EB: funds. confirmed */
    uint32_t counter;       /* 33EF: second counter. guessed */
    srt_battle_head head;   /* 33F3-3432 (via a4ac) */
    uint16_t total_turns;   /* 342B: total turns. confirmed */
    uint8_t  story[32];     /* 342D: story progress. likely */
    uint8_t  owner_name[16];/* 344D. confirmed */
    uint16_t birth_year;    /* 345D. likely */
    uint8_t  birth_month;   /* 345F. likely */
    uint8_t  birth_day;     /* 3460. likely */
    uint8_t  sex;           /* 3461. likely */
    uint8_t  blood;         /* 3462. likely */
    srt_battle_unit bunits[54]; /* 3463: on-map units. confirmed (copy) */
    srt_battle_obj  bobjs[64];  /* 409F: map objects. confirmed (copy) */
    srt_unit_rec  units[123];   /* 441F. confirmed (copy) */
    srt_pilot_rec pilots[95];   /* 4C4A. confirmed (copy) */
    uint16_t words[448];    /* 4FA1. likely (upgrade nibbles) */
    uint8_t  stock[20];     /* 5321. guessed */
    srt_names names;        /* 5335. confirmed */
    uint8_t  group_flags;   /* 53BD. likely */
    uint16_t marker;        /* 53BE: 007B in use / FFFF empty. confirmed */
    uint16_t checksum;      /* 53C0: stride word-sum. confirmed */
} srt_suspend;              /* 0x1FD7 bytes */

/* Numbered Data slot (intermission save) 0xFDF data bytes + marker/sum.
 * Data 1 at 0x53C2, Data 2 at 0x63A5. valid = marker == SIG and the
 * stride word-sum over [base, base+0xFD0) matches (d000:b0a6 AX=1/2).
 * Never written in the observed play (empty); layout from the pointer
 * tables d000:a43c.. and the shared writer: likely. */
typedef struct {
    srt_campaign body;      /* slot data */
    uint16_t marker;        /* 007B in use / FFFF empty. likely */
    uint16_t checksum;      /* stride word-sum. likely */
} srt_data_slot;

/* Clear record (next-part transfer data), 35 data bytes + marker/sum.
 * Name = the hero full name (RAM 0F19 dialogue buffer); summary bits
 * 0-9 = total turns, bits 10-19 = funds/5000 (readers c000:4e73/4e94).
 * Checksum = plain sum of the 17 words at the record start (c000:4d5a).
 * Never written in the observed play; layout from code: likely. */
typedef struct {
    uint8_t  name[26];      /* hero full name in game text codes. likely */
    uint8_t  summary[9];    /* packed turns/funds (+5 unknown bytes). likely */
    uint16_t marker;        /* 007B written / FFFF empty. likely */
    uint16_t checksum;      /* 17-word sum. likely */
} srt_clear_rec;            /* 39 bytes */

/* ---- whole image ------------------------------------------------------ */

typedef struct {
    uint8_t  work[0x33E7];  /* live game state (unit/pilot/name/map work);
                             * the slots are copies of parts of it. confirmed */
    uint16_t signature;     /* 33E7: 007B. confirmed (d000:af3c) */
    uint16_t area_sum;      /* 33E9: stride word-sum over [0x33EB, 0x741B).
                             * confirmed (recomputed on 302 saves) */
    srt_suspend suspend;    /* 33EB-53C1. */
    srt_data_slot data1;    /* 53C2-63A4. */
    srt_data_slot data2;    /* 63A5-7387. */
    srt_clear_rec clear[4]; /* 7388-7423. */
    uint16_t signature_copy;/* 7424. confirmed */
    uint16_t area_sum_copy; /* 7426. confirmed */
    uint8_t  unused[0xBD8];  /* 7428-7FFF: zero. likely unused */
} srt_save_image;

#pragma pack(pop)

/* layout self-checks */
_Static_assert(sizeof(srt_battle_unit) == 58, "battle unit");
_Static_assert(sizeof(srt_battle_obj) == 14, "battle obj");
_Static_assert(sizeof(srt_unit_rec) == 17, "unit rec");
_Static_assert(sizeof(srt_pilot_rec) == 9, "pilot rec");
_Static_assert(sizeof(srt_names) == 136, "names");
_Static_assert(sizeof(srt_campaign) == 0xFDF, "campaign");
_Static_assert(sizeof(srt_suspend) == 0x1FD7, "suspend");
_Static_assert(sizeof(srt_data_slot) == 0xFE3, "data slot");
_Static_assert(sizeof(srt_clear_rec) == 39, "clear rec");
_Static_assert(sizeof(srt_save_image) == 0x8000, "image");
_Static_assert(offsetof(srt_save_image, suspend) == 0x33EB, "susp off");
_Static_assert(offsetof(srt_save_image, data1) == 0x53C2, "d1 off");
_Static_assert(offsetof(srt_save_image, data2) == 0x63A5, "d2 off");
_Static_assert(offsetof(srt_save_image, clear) == 0x7388, "clr off");

#endif /* SRT_COMPACT2_P2_SAVE_H */
