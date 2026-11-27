/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of SD Gundam - Emotional Jam, WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki. */
/* Save image layout: SD Gundam - Emotional Jam (Rev 3), WonderSwan.
 * Medium: cartridge SRAM, 32 KiB (256 Kbit). Internal EEPROM (128 B) is unused.
 * All multi-byte integers are little-endian. Text is JIS X 0201
 * (ASCII + half-width katakana); see sdg_text_* in parse_save.py.
 *
 * Confidence scale: confirmed (code + diff/screen agree), likely (strong
 * single-kind evidence), guessed (pattern only), unknown (no evidence).
 */
#ifndef SDG_EMOTIONAL_JAM_SAVE_H
#define SDG_EMOTIONAL_JAM_SAVE_H

#include <stdint.h>

#define SDG_SRAM_SIZE        0x8000
/* ROM reference copies (segment 0xE000 file offsets +0x100000): */
#define SDG_ROM_MAGIC        "e000:cba1"   /* 10-byte resume marker source */
#define SDG_ROM_SIGNATURE    "e000:c94c"   /* 20-byte format marker source */
#define SDG_ROM_ENTRY_TABLE  "e000:c9ff"   /* 18-word entry-record offsets */

/* ---- Battle-resume save: SRAM 0x5E60-0x7AFF + snapshot copies ----
 * Written by save_battle_resume (e000:cb17), read back by load_battle_resume
 * (e000:cbab). No checksum; validity = resume_magic match (check_resume_magic
 * e000:caed). Magic is written LAST, so a torn save is never offered. */

/* 0x5E60, 10 bytes. 'ｺﾝﾃｨﾆｭｰ･OK' (Continue OK). confirmed. */
#define SDG_RESUME_MAGIC_OFF  0x5E60
#define SDG_RESUME_MAGIC_LEN  10
/* Expected bytes: BA DD C3 A8 C6 AD B0 A5 4F 4B */

/* 0x5E6A, 6 bytes. Never written by the save routine (stays 0). confirmed. */
#define SDG_RESUME_PAD0_OFF   0x5E6A
#define SDG_RESUME_PAD0_LEN   6

/* 0x5E70: game-state number to resume into; saved from RAM 0x06F0 (set to 2
 * when the map menu confirms, f000:8808), restored into RAM 0x0602 on load.
 * 2 in every natural save. u16le. confirmed. */
typedef struct {
    uint16_t resume_screen;   /* 0x5E70 */
    uint8_t  pad_5e72[14];    /* 0x5E72-0x5E7F, never written. confirmed. */
} sdg_resume_state_t;

/* 0x5E80-0x5EAD: verbatim copy of RAM 0x06C2-0x06EF (46 bytes, e000:cb2b).
 * Only the bytes below are interpreted; the rest are preserved verbatim. */
typedef struct {
    uint16_t unk_06c2;        /* 0x5E80: RAM 06C2, zero in all saves. guessed. */
    uint8_t  game_mode;       /* 0x5E82: RAM 06C4. 0 = story path (f000:4a2e). likely. */
    uint8_t  game_submode;    /* 0x5E83: RAM 06C5, used when mode != 0. guessed. */
    uint8_t  scenario_number; /* 0x5E84: RAM 06C6. 0 = first scenario. confirmed. */
    uint8_t  scenario_phase;  /* 0x5E85: RAM 06C7. 1 = pre-map, 2 = map live. likely. */
    uint8_t  camp_06c8[8];    /* 0x5E86: RAM 06C8-06CF, zeros (06CE = entry index). guessed. */
    uint8_t  unk_06d0[2];     /* 0x5E8E: RAM 06D0-06D1, side-enable flags (f000:760a). likely. */
    uint16_t funds_side0;     /* 0x5E90: RAM 06D2, side 0 war funds /100. confirmed. */
    uint16_t funds_side1;     /* 0x5E92: RAM 06D4, side 1 war funds /100. likely. */
    uint16_t funds_side2;     /* 0x5E94: RAM 06D6, side 2 funds (0, unused). likely. */
    uint16_t pos_06d8[4];     /* 0x5E96: RAM 06D8-06DF; words change per round,
                                 [0]==[2] in every save. guessed. */
    uint8_t  unk_06e0[16];    /* 0x5E9E: RAM 06E0-06EF, zeros. guessed. */
} sdg_campaign_vars_t;        /* 0x5E80-0x5EAD, 46 bytes */

/* 0x5EAE-0x5EFF (82 bytes). Never written. confirmed. */
#define SDG_RESUME_PAD1_OFF  0x5EAE
#define SDG_RESUME_PAD1_LEN  0x52

/* 0x5F00-0x5F7D: copy of RAM 0x0700-0x077D (126 bytes, e000:cb3e).
 * 8-entry table of 16-byte records searched by id word at +8; all zero in
 * every natural save. guessed. */
typedef struct {
    uint8_t  entry[8][16];    /* 0x5F00 */
} sdg_table700_t;

/* 0x5F7E-0x5FFF (130 bytes). Never written. confirmed. */
#define SDG_RESUME_PAD2_OFF  0x5F7E
#define SDG_RESUME_PAD2_LEN  0x82

/* 0x6000-0x61FF: copy of RAM 0x0C00-0x0DFF (512 bytes, e000:cb51). */
typedef struct {
    uint8_t  x_lo, x_hi;      /* screen pixel coords (words at +0,+2) */
    uint8_t  tile_lo, tile_hi;
    uint8_t  attr0, attr1;
    uint8_t  y_lo, y_hi;      /* +8,+10 words */
    uint8_t  rest[6];
} sdg_sprite_t;               /* 16-byte on-screen object record. likely. */

typedef struct {
    uint8_t  type;            /* +0: 0x2B '+' pays 10, 0x2D '-' pays 5, 0 = unused */
    uint8_t  unk_01[4];       /* +1: unknown */
    uint8_t  owner_side;      /* +5: side index credited (matches CL). confirmed. */
    uint8_t  unk_06[2];       /* +6: unknown */
    uint8_t  sram_idx[4];     /* +8: indexes (x3) into SRAM 0x01D7 counters, 0xFF = none */
    uint8_t  unk_0c[4];       /* +12: unknown */
} sdg_income_t;               /* 16-byte income structure. confirmed. */

typedef struct {
    sdg_sprite_t sprites[24]; /* 0x6000-0x617F: sprite table; map cursor is the
                                 word at 0x6022 (RAM 0x0C22, f000:ebd9). likely. */
    uint8_t  gap_6180[4];     /* 0x6180-0x6183, unknown. */
    sdg_income_t income7[7];  /* 0x6184-0x61F3: income records 0-6. confirmed. */
    uint8_t  income7_trunc[12]; /* 0x61F4-0x61FF: record 7 WITHOUT its last 4
                                 bytes (RAM 0x0E00-0x0E03 is past the 0x200-byte
                                 copy window, so it is never saved). confirmed. */
} sdg_screen_block_t;         /* 0x6000-0x61FF, 512 bytes */

/* 0x6200-0x71FF: snapshot of live battle block SRAM 0x0000-0x0FFF
 * (e000:cb65 / e000:cbfc). Save offset 0x6200+x mirrors live byte x. */
typedef struct {
    uint8_t  head_zero[0x1FB];/* 0x6200-0x63FA: zero in every save. guessed. */
    uint8_t  current_side;    /* 0x63FB: live 0x01FB, side to move. likely. */
    uint8_t  side_count;      /* 0x63FC: live 0x01FC, sides on map (2). likely. */
    uint8_t  unk_63fd[4];     /* 0x63FD-0x6400, zeros. unknown. */
    uint8_t  turns_left;      /* 0x6401: live 0x0201, turns left (screen ターン). confirmed. */
    uint8_t  unk_6402[19];    /* 0x6402-0x6414. unknown. */
    uint8_t  side_bounds[3];  /* 0x6415: live 0x0215, unit-record bounds per side
                                 (side n owns records [n]..[n+1]). likely. */
    uint8_t  tail_6418[0xBE8];/* 0x6418-0x6FFF: mostly unknown; 0x6500 block all
                                 zero; 0x6600 = 4-byte deploy entries. mixed. */
} sdg_battle_copy1_t;

/* Live 0x0400-0x05FF (save 0x6600-0x67FF): deploy list, 4-byte entries
 * (unit-type word + 2 position bytes), filled from ROM at map setup
 * (f000:7458). guessed. */
typedef struct {
    uint16_t unit_type;       /* +0 */
    uint8_t  pos_a, pos_b;    /* +2: map position bytes */
} sdg_deploy_t;

/* Live 0x0600-0x0FFF (save 0x6800-0x71FF): 160 unit records of 16 bytes. */
typedef struct {
    uint8_t  active;          /* +0: 0 = deployed unit, 1 = empty slot. likely. */
    uint8_t  unk_01;          /* +1 */
    uint8_t  status_flags;    /* +2: bit 7 kept, low bits (acted flags) cleared
                                 at side start (f000:8431). likely. */
    uint8_t  unk_03[2];       /* +3 */
    uint16_t hp_word;         /* +5: 3000/2000-class values, likely hit points. likely. */
    uint8_t  unk_07;          /* +7 */
    uint8_t  unk_08;          /* +8: changes during enemy phase. unknown. */
    uint8_t  unk_09[3];       /* +9 */
    uint8_t  seq_0c[4];       /* +12: 01 02 03 04 style sequence / FF fill. guessed. */
} sdg_unit_t;                 /* likely. */

/* 0x7200-0x7AFF: snapshot of live block SRAM 0x1800-0x20FF (e000:cb78).
 * Zero until the first enemy phase, then AI/move data. confirmed. */
typedef struct {
    uint8_t  ai_work[0x900];  /* 0x7200-0x7AFF. unknown contents. */
} sdg_battle_copy2_t;

/* ---- Between-scenario area: SRAM 0x7BFF-0x7F7F ----
 * Written by save_between_scenarios (e000:ca68 + e000:caa4) and
 * save_entry_record (e000:c9c9). Empty in all natural saves (no scenario
 * completed), so all evidence is code-only. */
typedef struct {
    uint8_t  best_scenario;   /* 0x7BFF: max scenario number reached. likely. */
    uint8_t  campaign[0x100]; /* 0x7C00: snapshot of live SRAM 0x0300-0x03FF. likely. */
    uint8_t  load_scenario;   /* 0x7D00: scenario to continue; 0 = none. likely. */
    uint16_t camp_words[90];  /* 0x7D01: 90 words from SRAM 0x0405 stride 4. likely. */
    uint8_t  unlock[3];       /* 0x7DB5: 17 bit flags for the 17-entry list
                                 (bit n of byte n/8); 0x03 after format. confirmed. */
    uint8_t  entries[0x1C8];  /* 0x7DB8: 17 variable-length records; byte
                                 offsets from ROM e000:c9ff (end 0x1C8). likely. */
} sdg_between_t;              /* 0x7BFF-0x7F7F */

/* 0x7F80-0x7FEB (108 bytes). Never written. confirmed. */
#define SDG_PAD3_OFF  0x7F80
#define SDG_PAD3_LEN  0x6C

/* 0x7FEC, 20 bytes. 'SDｶﾞﾝﾀﾞﾑ･ｴﾓｰｼｮﾅﾙｼﾞｬﾑ'. Checked at reset (e000:c920);
 * mismatch wipes all 32 KiB (e000:c960). confirmed. */
#define SDG_FORMAT_SIG_OFF  0x7FEC
#define SDG_FORMAT_SIG_LEN  20
/* Expected bytes: 53 44 B6 DE DD C0 DE D1 A5 B4 D3 B0 BC AE C5 D9 BC DE AC D1 */

#endif /* SDG_EMOTIONAL_JAM_SAVE_H */
