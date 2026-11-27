/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Super Robot Taisen Compact 2 Dai-1-bu: Chijou Gekidou Hen, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Super Robot Taisen Compact 2 Dai-1-bu (WonderSwan, cart SRAM 32 KiB).
 * Evidence key: "code S:O" = ROM routine; "diff" = natural-save diffs; "val" = observed values.
 * Confidence: confirmed / likely / guessed.
 */

#include <stdint.h>

#define SRT_C2_SIG 0x007BU   /* save-area signature, SRAM 404A + copy 7D84 */

/* ---- battle-map unit record (58 bytes), SRAM 40C6 + i*58, 54 entries ---- */
typedef struct {
    uint8_t  side;          /* +00: 00 = player, 09 = enemy. confirmed (val: 7 player + 9 enemy) */
    uint8_t  flags;         /* +01: bit7 = unit present; bits 0x30 set after acting. likely (diff: 80->B0 after move) */
    uint8_t  unk_02[4];     /* +02..05: unknown. guessed (all zero here) */
    uint8_t  unit_type;     /* +06: unit (robot) type id. likely (val: distinct ids per side) */
    uint8_t  unk_07[2];     /* +07..08: unknown. guessed */
    uint8_t  index;         /* +09: unit index. likely (val: sequential per type group) */
    uint8_t  pilot;         /* +0A: pilot id (FF = none/enemy). likely (val: player pilot==type) */
    uint8_t  unk_0b;        /* +0B: unknown. guessed */
    uint8_t  moves_left;    /* +0C: moves left this turn. likely (diff: 1->0 after move) */
    uint8_t  unk_0d[4];     /* +0D..10: unknown. guessed */
    uint8_t  col;           /* +11: map column (X). confirmed (code 5000:7834, c000:1085; diff 0F->0D) */
    uint8_t  row;           /* +12: map row (Y). confirmed (code 5000:7834, c000:1085) */
    uint16_t hp;            /* +13: current HP. likely (val: == max_hp, undamaged) */
    uint16_t en;            /* +15: current EN. likely (val: == max_en, small like 200/120) */
    uint16_t max_hp;        /* +17: max HP. likely (val: thousands, e.g. 7000) */
    uint16_t max_en;        /* +19: max EN. likely (val: hundreds, e.g. 200) */
    uint8_t  unk_1b[23];    /* +1B..31: unknown (weapons/status?). guessed */
    uint8_t  tail_32[8];    /* +32..39: unknown, FF/00 pattern. guessed */
} srt_c2_map_unit;          /* sizeof = 58 (0x3A); count 54; code d000:a36e via f000:5136 */

/* ---- battle-map pilot record (14 bytes), SRAM 4D02 + i*14, 64 entries ---- */
typedef struct {
    uint8_t  unk_00[2];     /* +00..01: flags (00 00 player, 01 00 enemy?). guessed */
    uint8_t  pilot_id;      /* +02: pilot id. guessed */
    uint8_t  unk_03;        /* +03: unknown. guessed */
    uint16_t unk_04;        /* +04: u16 value (morale-like, e.g. 2000). guessed */
    uint8_t  unk_06[2];     /* +06..07: unknown. guessed */
    uint8_t  sp_a;          /* +08: spirit-points-like value. guessed (val: equals +0B before acting) */
    uint8_t  unk_09[2];     /* +09..0A: unknown. guessed */
    uint8_t  sp_b;          /* +0B: second copy, cleared after acting. guessed (diff: 50->00) */
    uint8_t  unk_0c[2];     /* +0C..0D: unknown. guessed */
} srt_c2_map_pilot;         /* sizeof = 14 (0x0E); count 64; code d000:a36e via f000:51b0 */

/* ---- roster unit record (17 bytes), battle save 5082 / Data1 5F64 / Data2 6E46, 110 entries ---- */
typedef struct {
    uint8_t  flags;         /* +00: bit0 = in your army. likely (val: 8 set) */
    uint8_t  index;         /* +01: roster index. likely */
    uint8_t  unit_type;     /* +02: unit type id. likely */
    uint8_t  unk_03[7];     /* +03..09: unknown. guessed */
    uint8_t  pilot;         /* +0A: assigned pilot (FF = none). likely */
    uint8_t  parts[5];      /* +0B..0F: equipped parts (FF = none). likely */
    uint8_t  group;         /* +10: story-group mask. likely (val: 01 == story flags 095d) */
} srt_c2_unit;              /* sizeof = 17 (0x11); count 110; code d000:a5e8 via f000:517c */

/* ---- roster pilot record (9 bytes), battle save 57D0 / Data1 66B2 / Data2 7594, 91 entries ---- */
typedef struct {
    uint8_t  flag;          /* +00: flag. guessed */
    uint16_t unit;          /* +01: unit ridden (FFFF = none). likely */
    uint8_t  pilot_id;      /* +03: pilot id. likely */
    uint16_t points;        /* +04: experience-like points. likely (val: 2500/7000) */
    uint8_t  unk_06[2];     /* +06..07: unknown. guessed */
    uint8_t  avail;         /* +08: availability flag. likely */
} srt_c2_pilot;             /* sizeof = 9; count 91; code d000:a5e8 via f000:51dc */

/* ---- shared slot body (Data slots; battle save prepends the battle header) ---- */
typedef struct {
    uint32_t money;         /* +00: money (funds), cap 9999999. confirmed (code d000:a5e8/b1b4; val 0 shown) */
    uint32_t counter2;      /* +04: second 32-bit counter. guessed (code a5e8; always 0) */
    uint16_t turns;         /* +08: total turns; screen shows +1. confirmed (code d000:a5e8/b0ce) */
    uint8_t  story[32];     /* +0A: story progress: +0 scene index, +2 cleared-map bits. likely (code d000:b026) */
    uint8_t  owner_name[16];/* +2A: owner name, console codes (A=0x0B), zero-padded. confirmed (code d000:9cee; val WONDERSWAN) */
    uint16_t birth_year;    /* +3A: birth year from console profile (0 = unset). confirmed (code d000:9cee) */
    uint8_t  birth_month;   /* +3C: birth month. confirmed */
    uint8_t  birth_day;     /* +3D: birth day. confirmed */
    uint8_t  sex;           /* +3E: sex from profile. confirmed */
    uint8_t  blood;         /* +3F: blood type from profile. confirmed */
    srt_c2_unit  units[110];/* +40: roster units. likely */
    srt_c2_pilot pilots[91];/* +78E: roster pilots. likely */
    uint16_t words[448];    /* +AC1: 448 upgrade-like values. guessed */
    uint8_t  items[20];     /* +E41: 20 item counters. guessed (all zero) */
    uint8_t  names[136];    /* +E55: name strings, game codes, FF-terminated. likely */
    uint8_t  story_flags;   /* +EDD: story/party flags (1 at new game). likely (code d000:94a2) */
} srt_c2_slot_body;         /* sizeof = 0xEDE (3806); Data1 @5F24, Data2 @6E06 */

/* ---- battle-save header (SRAM 404E..40C5), ahead of the shared body ---- */
typedef struct {
    uint32_t money;         /* 404E: money. confirmed */
    uint32_t counter2;      /* 4052: second counter. guessed */
    uint16_t battle_w0;     /* 4056: battle value <- RAM 096C. guessed (code a36e/a8ca) */
    uint16_t battle_w1;     /* 4058: battle value <- RAM 096E. guessed */
    uint16_t battle_w2;     /* 405A: battle value <- RAM 0248. guessed */
    uint16_t battle_mode;   /* 405C: battle mode bits; loader sets bit 0x0400. guessed (val 1000) */
    uint16_t battle_w3;     /* 405E: battle value <- RAM 0242. guessed */
    uint8_t  battle_work[32];/* 4060: battle work block <- RAM 08DA. guessed */
    uint8_t  cursor_row;    /* 4080: map cursor row <- RAM 02FC. confirmed (code 5000:7834; diff) */
    uint8_t  cursor_col;    /* 4081: map cursor col <- RAM 02FB. confirmed */
    uint16_t battle_w4[6];  /* 4082: six battle values <- RAM 0179. guessed */
    uint16_t turns;         /* 408E: total turns (+1 shown). confirmed */
    uint8_t  story[32];     /* 4090: story progress. likely */
    uint8_t  owner_name[16];/* 40B0: owner name. confirmed */
    uint16_t birth_year;    /* 40C0: birth year. confirmed */
    uint8_t  birth_month;   /* 40C2: birth month. confirmed */
    uint8_t  birth_day;     /* 40C3: birth day. confirmed */
    uint8_t  sex;           /* 40C4: sex. confirmed */
    uint8_t  blood;         /* 40C5: blood type. confirmed */
    srt_c2_map_unit  map_units[54];  /* 40C6: units on the map. likely */
    srt_c2_map_pilot map_pilots[64]; /* 4D02: pilots on the map. guessed */
    /* then srt_c2_slot_body roster part (units..story_flags) at 5082..5F1F */
} srt_c2_battle_head;       /* battle save = head + slot body roster; marker 5F20, sum 5F22 */

/* ---- carry-over record (39 bytes), SRAM 7CE8/7D0F/7D36/7D5D ---- */
typedef struct {
    uint8_t  name[26];      /* +00: 26 bytes from names area (SRAM 1CFF). confirmed (code c000:282a) */
    uint8_t  packed[9];     /* +1A: 9 packed bytes <- RAM 0923 (turns/money bits). guessed */
    uint16_t marker;        /* +23: 007B = valid, FFFF = empty. confirmed (code c000:282a) */
    uint16_t checksum;      /* +25: word sum of +00..+21. confirmed (code c000:27a2) */
} srt_c2_carry;             /* sizeof = 39 (0x27); 4 records; empty in all saves seen */
