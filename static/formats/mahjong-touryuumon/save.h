/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Mahjong Touryuumon, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Mahjong Touryuumon - cartridge SRAM save layout.
 *
 * The game's data segment IS cartridge SRAM (DS=0x1000), so the save is edited
 * in place: there is no RAM copy and no explicit save step. Bytes 0x7E00-0x7FFD
 * are persistent; 0x0000-0x7DFF is work memory rewritten at every power-on.
 * The internal EEPROM (.ieep) is identical in every recorded save: unused.
 * Protection: none besides the 2-byte magic "MS" (no checksum).
 *
 * Evidence key: code addresses are ram:4000:xxxx unless noted.
 * Confidence: confirmed / likely / guessed / unknown (see the save map page on the wiki).
 */
#ifndef MAHJONG_TOURYUUMON_SAVE_H
#define MAHJONG_TOURYUUMON_SAVE_H

#include <stdint.h>

#define SAVE_MAGIC0 'M'          /* 0x7E00, confirmed */
#define SAVE_MAGIC1 'S'          /* 0x7E01, confirmed */
#define SAVE_HEADER_OFF 0x7E00u
#define SAVE_FILE_OFF(n) (0x7E06u + (n) * 0xA8u)  /* n = 0..2, confirmed */
#define SAVE_FILE_SIZE 0xA8u

/* ---- header: 0x7E00-0x7E05 ------------------------------------------- */
typedef struct {
    uint8_t magic[2];   /* "MS". If missing at boot, game formats save area.
                           evidence: code 4000:102c; diff against a blank save. confirmed */
    uint8_t opt_bgm;    /* BGM on/off (1=on). evidence: code 4000:f260 clamp,
                           4000:00b9 gate; diff between two saves. confirmed */
    uint8_t opt_se;     /* Sound effects on/off (1=on). evidence: code 4000:f260
                           clamp, 4000:00cd gate. confirmed */
    uint8_t opt_match_bgm; /* In-match music 0..2 (track 1..3). evidence: code
                           4000:f260 (%3), 4000:ab12; diff between two saves. confirmed */
    uint8_t header_pad; /* Always 0; copied from template, no reader found.
                           evidence: code 4000:102c copies 4 default bytes;
                           0 in every save examined. unknown */
} save_header_t; /* 6 bytes at 0x7E00 */

/* ---- rule set: 14 bytes. 4 sets per file -------------------------------
 * Byte 0 = editable flag (1 = rule screen accepts changes; tournament set
 * has 0 which locks it: code 4000:e92f tests it). Bytes 1..12 = the 12 rules
 * shown on the rule screen in order; byte 13 is never shown (4000:e51e skips
 * index 0xC) and never consumed (4000:2467/4000:94e6 read bytes 1..12 only).
 */
typedef struct {
    uint8_t editable;    /* 1 = player may change this set. likely */
    uint8_t kuitan;      /* Open tanyao: 0=no 1=yes. confirmed */
    uint8_t sanrenkou;   /* Three consecutive triplets yaku. confirmed */
    uint8_t tsumo_pinfu; /* Pinfu on self-draw allowed. confirmed */
    uint8_t ippatsu;     /* Ippatsu yaku. confirmed */
    uint8_t south_noten; /* S-round noten: 0=dealer passes 1=dealer stays. confirmed */
    uint8_t dobon;       /* Bust-out ends game. confirmed */
    uint8_t west_round;  /* Play into West round. confirmed */
    uint8_t two_han_min; /* Two-han minimum. confirmed */
    uint8_t ura_dora;    /* Ura dora. confirmed */
    uint8_t kan_ura;     /* Kan ura dora. confirmed */
    uint8_t uma;         /* 0=none 1=5-10 2=1-2 3=1-3. confirmed */
    uint8_t start_points;/* 0=25000 1=26000 2=27000 3=30000. confirmed */
    uint8_t pad;         /* Always 0; no reader. likely (unused/padding) */
} rule_set_t; /* 14 bytes; evidence: rule screenshots + code 4000:e51e,
                 4000:e92f, 4000:2467, 4000:94e6 */

/* ---- match record: 16 bytes. 4 records per file -------------------------
 * Index: 0 free match, 1 tournament, 2 versus (current opponent),
 * 3 versus lifetime totals. Writers: 4000:dda9 (games), 4000:de36 (hands),
 * 4000:df4a (scores/places). Reader: record screen 4000:d6b1.
 */
typedef struct {
    uint16_t games;      /* Hanchans played; cap 999. confirmed */
    uint16_t hands;      /* Hands (kyoku) played; cap 999. confirmed */
    uint8_t place1;      /* 1st-place finishes; cap 99. confirmed */
    uint8_t place2;      /* 2nd-place finishes; cap 99. confirmed */
    uint8_t place3;      /* 3rd-place finishes; cap 99. confirmed */
    uint8_t place4;      /* 4th-place finishes; cap 99. confirmed */
    int16_t score_total; /* Sum of final scores, thousands of pts (signed);
                            average = this/games*1000; upper clamp +9999,
                            no lower clamp. confirmed */
    int16_t score_best;  /* Best single hanchan score, thousands; only rises,
                            starts 0. confirmed */
    uint16_t hands_won;  /* Hands won by player; win rate = *10000/hands;
                            cap 999. confirmed */
    uint8_t beat_seat3;  /* Hanchans finishing above opposite seat; cap 99.
                            confirmed */
    uint8_t lost_seat3;  /* Hanchans opposite seat finished above; cap 99.
                            confirmed */
} match_record_t; /* 16 bytes; evidence: diffs between saves, code */

/* ---- player file: 168 (0xA8) bytes at 0x7E06 + n*0xA8 ------------------ */
typedef struct {
    uint16_t name[6];    /* Player name, 6 chars x u16le. Kana = 0xFF + half-
                            width katakana byte (0xFFB1 etc.), shown as
                            hiragana; 0 = unused. evidence: code 4000:f5e9
                            copy from 0x07B4, 4000:f938 draw; diff between saves;
                            file screenshot. confirmed */
    uint32_t money;      /* Prize money, 万円; tournament winnings added
                            (4000:55ef), cap 9999; shown on file screen.
                            confirmed */
    uint16_t games_total;/* Hanchans started, all modes; cap 9999.
                            evidence: code 4000:dda9; diff between saves. confirmed */
    uint16_t in_use;     /* 1 = file holds a player, 0 = empty (NO DATA).
                            evidence: code 4000:f5e9 set, 4000:f938 test;
                            diff between saves. confirmed */
    rule_set_t rules_tournament; /* Rules for Tournament mode; editable=0
                            (locked). likely */
    rule_set_t rules_free;       /* Rules for Free match; editable=1. confirmed */
    rule_set_t rules_set2;       /* Rule set 2, selected by 4000:2445 (menu
                            0x287); purpose untested. guessed */
    rule_set_t rules_versus;     /* Rules for Versus link play, received from
                            opponent (4000:ee0a). likely */
    match_record_t rec_free;     /* Free-match record. confirmed */
    match_record_t rec_tournament; /* Tournament record, same layout. likely */
    match_record_t rec_versus;   /* Versus record vs current opponent; cleared
                            on new link (4000:ee0a). likely */
    match_record_t rec_versus_total; /* Versus lifetime totals; never cleared.
                            likely */
    uint8_t unlocks[16]; /* Opponent 9+i unlocked (1) or not (0) for the
                            free-match select (opponents 0-8 always open).
                            Set when winning tournament t (4000:55ef):
                            t0->flags 4,5,6; t1->7,8,9,10; t2->1,2,3;
                            t3->11,12,13; t4->14,15; t5->0.
                            evidence: write code 4000:55ef, read code
                            4000:6040/4000:5b38; all 0 in every save examined. confirmed */
    uint16_t versus_name[6]; /* Last link opponent's name, same encoding as
                            name. evidence: write 4000:ee0a, read 4000:d6b1;
                            never observed. likely */
} player_file_t; /* evidence: stride 0x7E06+n*0xA8 in every accessor */

/* ---- whole persistent image -------------------------------------------- */
typedef struct {
    save_header_t header;  /* 0x7E00 */
    player_file_t files[3];/* 0x7E06, 0x7EAE, 0x7F56 */
    uint8_t tail_unused[2];/* 0x7FFE: never addressed, 0 in every save examined. unknown */
} mahjong_save_t; /* 0x7E00-0x7FFF */

#endif
