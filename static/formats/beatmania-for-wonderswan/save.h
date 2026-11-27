/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of beatmania for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* beatmania for WonderSwan - cartridge SRAM save layout (32 KiB).
 *
 * Medium: cart SRAM, 256 Kbit (header save type 02), always bank 0
 * (every OUT to port C1 in the ROM writes 0; DS/ES = 0x1000 at all
 * save accesses). Only bytes 0x0000-0x021C are ever used; 0x021D is
 * written once by dead-ish link code, 0x021E-0x7FFF are zero in all
 * 186 observed saves. There is no checksum and no slot copy: the
 * game uses SRAM directly as work memory, so "saving" = the
 * in-place state after each stage result (e000:6b46). Validity =
 * magic "Beat" at 0x0002, checked at boot (f000:ff00).
 *
 * The console's internal EEPROM (128 B owner profile) is NEVER
 * written by this game (identical in all 186 saves); it is only
 * read through the system call f000:f800 (op 1, words 30-37) to get
 * the owner name for ranking entries (e000:6fa6).
 *
 * Confidence key: confirmed = seen changing between saves AND
 * explained by code; likely = code-read with exact semantics but
 * never seen non-zero (or only one kind of evidence);
 * guessed = weak code hint only; unknown = no evidence.
 */
#ifndef BEATMANIA_WS_SAVE_H
#define BEATMANIA_WS_SAVE_H

#include <stdint.h>

/* Letter codes for rank_name / entered_name (e000:6fa6 descramble +
 * ROM defaults at file 0xFE7030, copied by boot to 0x012C).
 * 1-26 = A-Z, 27 = symbol, 0 = undocumented (appears in the default
 * "RED?" entry as [18,5,4,0]). confirmed (defaults decode). */
#define RANK_LETTER_A 1
#define RANK_LETTER_Z 26
#define RANK_LETTER_SYMBOL 27

/* One ranking record: 18 bytes (0x12). confirmed. */
typedef struct {
    uint8_t  name[4];      /* player name, letter codes above */
    uint32_t score;        /* whole-game total score, u32le */
    uint16_t judge[4];     /* whole-game GREAT, GOOD, BAD, POOR totals */
    uint8_t  grade;        /* grade, same scale as grade below */
    uint8_t  mark;         /* 1 = link-cable game or EXPERT course 3/4 */
} beatmania_rank_t;        /* writers: e000:6ea7 insert, boot defaults */

/* One ranking table: 3 records, best first. confirmed. */
typedef struct {
    beatmania_rank_t row[3];
} beatmania_rank_table_t;

typedef struct {
    /* ---- header ---- */
    uint8_t  pad_0000[2];  /* 0x0000: unknown, always zero */
    char     magic[4];     /* 0x0002: "Beat" (42 65 61 74); boot wipes and
                            * re-inits the save if missing. confirmed:
                            * code f000:ff00 check + write; diff
                            * blank->first-start. */
    uint8_t  pad_0006[0x7a]; /* 0x0006-0x007F: unknown, cleared at first
                              * start (f000:ff00), always zero. */

    /* ---- options (OPTION menu; ranges from loader clamps) ---- */
    uint8_t  option_a;     /* 0x0080: OPTION setting, stored 0-2, game
                            * uses value+1 (loader 7000:1774 clamps the
                            * +1 value to <=3). likely: code 7000:10a9
                            * write, 7000:17bd load; zero in all saves
                            * (OPTION screen never reached in observed
                            * play; on-screen label unknown). */
    uint8_t  option_b;     /* 0x0081: OPTION setting 0-1 (clamp <=1);
                            * also sent to link partner. likely:
                            * code 7000:1244, 7000:17cc, e000:031a. */
    uint8_t  option_c;     /* 0x0082: OPTION setting 0-1 (clamp <=1).
                            * likely: code 7000:124b, 7000:17d9. */
    uint8_t  option_d;     /* 0x0083: OPTION setting 0-2 (clamp <=2);
                            * when non-zero the song rebuild logic and
                            * the ranking insert behave differently
                            * (6a14 masks songs, 6ea7 skips insert).
                            * likely: code 7000:1252, 7000:17e6. */

    /* ---- unlocks ---- */
    uint16_t songs_unlocked; /* 0x0084: song unlock bits, u16le, bit n =
                              * song n+1 unlocked. ORed with each cleared
                              * song (e000:6d50) and with 5 at every boot
                              * (songs 1+3). confirmed: diff
                              * blank->first-start (=5); code f000:ff00,
                              * e000:6b46. Power-on combo can set 0x3FF. */
    uint16_t extras_unlocked; /* 0x0086: extra unlock bits (5 used), u16le;
                               * expanded to 0x0212-0x0216 by e000:69bd
                               * (bits 0-1 forced on). likely: code
                               * e000:6781/6793; zero in all saves. */
    uint8_t  pad_0088[2];  /* 0x0088-0x0089: unknown, always zero. */
    uint8_t  extra_unlock_flag; /* 0x008A: set to 1 with a special clear
                                 * once all ten base songs are unlocked.
                                 * likely: code e000:6787 write,
                                 * 7000:18d5 load; zero in all saves. */
    uint8_t  practice_progress; /* 0x008B: PRACTICE progress: 0 none,
                                 * 1 started, 2 passed with full gauge
                                 * (loader tests ==2). likely: code
                                 * e000:680d/6827, 7000:18c5. */
    uint8_t  link_state;   /* 0x008C: link-cable work byte, rewritten at
                            * every start. guessed: code e000:0023/0374;
                            * zero in all saves. */
    uint8_t  pad_008d;     /* 0x008D: unknown, always zero. */
    uint8_t  expert_course1_clear; /* 0x008E: EXPERT course 1 cleared flag.
                                    * likely: code e000:6760. */
    uint8_t  expert_course2_clear; /* 0x008F: EXPERT course 2 cleared flag.
                                    * likely: code e000:676e. */
    uint8_t  normal_all_clear; /* 0x0090: NORMAL game cleared flag.
                                * likely: code e000:6799/6a57. */
    uint8_t  link_clear;   /* 0x0091: set to 1 when a stage result is
                            * recorded in a link-cable game (writer
                            * tests play_type == 2). likely: code
                            * e000:6b46 (decompiled); zero in all saves
                            * (no link play observed). */
    uint8_t  continue_chosen; /* 0x0092: 1 when CONTINUE was picked on the
                               * main menu (0 for a new game). likely:
                               * code 7000:0a7a (MOV ES:[0x92],1, then
                               * sequencer e000:6630), readers e000:6651;
                               * zero in all saves (no CONTINUE
                               * playthrough observed). */
    uint8_t  stage_in_progress; /* 0x0093: 1 while a stage is being played,
                                 * 0 once its result is recorded; on
                                 * CONTINUE an unfinished stage drops the
                                 * running total. confirmed: diff (0->1 at
                                 * stage start, 1->0 at result screen);
                                 * code e000:6890 (=1), e000:6b46 (=0). */
    uint8_t  link_session; /* 0x0094: link-cable session flag, cleared at
                            * every power-on. likely: code f000:ff00
                            * (=0), e000:02f7; zero in all saves. */
    uint8_t  game_mode;    /* 0x0095: mode of the game in progress: 0 none,
                            * 1 PRACTICE, 2 NORMAL, 3 EXPERT. The main
                            * menu offers CONTINUE when non-zero. Set at
                            * mode pick, cleared when the game ends or
                            * the player backs out of the menu.
                            * confirmed: diff (0->2 on NORMAL pick,
                            * 2->0 on back-out); code 7000:0e4e write,
                            * 7000:17f5 menu load; verified save shows
                            * CONTINUE enabled. */
    uint8_t  course;       /* 0x0096: sound/course choice of the game in
                            * progress (picks songs and ranking table;
                            * course 5 / odd / even select the EXPERT
                            * table). likely: code 7000:55d2 write,
                            * e000:6ea7/6f81/7003 reads; zero in all
                            * saves (NORMAL play leaves it 0). */
    uint8_t  play_type;    /* 0x0097: 0 single player, 1 or 2 link-cable
                            * play (boot sets 1, or 2 when the link
                            * hardware answers). likely: code e000:0065/
                            * 007b write, readers e000:6b46 (==2 sets
                            * 0x0091), e000:6f81 (==2 sets rank mark);
                            * zero in all saves. */
    uint8_t  current_song; /* 0x0098: song number of the current stage
                            * (1-based). likely: diff (0->1 at stage
                            * start); code 7000:544c write (disassembled),
                            * e000:6b46 read (unlock bit + stage slot). */
    uint8_t  current_stage; /* 0x0099: stage number of the game in progress
                             * (1-based; PRACTICE=3, NORMAL=4, EXPERT=5
                             * stages per MODE SELECT screen). confirmed:
                             * diff (0->1); code 7000:5c45 write,
                             * e000:6b46 read/increment. */
    uint8_t  pad_009a;     /* 0x009A: unknown, always zero. */
    uint8_t  final_stage;  /* 0x009B: 1 when the current stage is the last
                            * one of the mode (writer then ends the game
                            * instead of advancing the stage). likely:
                            * code e000:66e2/6d6b read, e000:6b46 test. */
    uint16_t songs_cleared_this_game; /* 0x009C: bits of songs cleared in
                            * the current game, u16le (same bit layout as
                            * songs_unlocked; excluded from the pickable
                            * list by e000:6a14). likely: code e000:6b46
                            * (OR unlock bit when gauge ok), e000:690e
                            * reset; zero in all saves (gauge rule). */

    /* ---- last stage result (written by e000:6b46) ---- */
    uint32_t stage_score;  /* 0x009E: score of the last finished stage,
                            * u32le; binary of the 6-digit on-screen
                            * "stage money" (BCD RAM 0x0280 x100 per
                            * byte). confirmed: diff (=1948, screen shows
                            * 001948); code e000:6b46; traced to PCs
                            * e000:6be5/6be9. */
    uint16_t stage_notes;  /* 0x00A2: notes judged in the last stage =
                            * GREAT+GOOD+BAD+POOR of that stage.
                            * confirmed: diff (=426 = 3+1+14+408);
                            * code e000:6b46; traced to PC e000:6b8c. */
    uint32_t total_score;  /* 0x00A4: running total "money" of the game in
                            * progress: previous total + stage score +
                            * clear/full-combo bonuses. Reset to 0 on
                            * retry. confirmed: diff (=1948; reset to 0
                            * on retry); code e000:6b46/692a; traced to PCs
                            * e000:6bf4/6bf8. */
    uint32_t total_before_stage; /* 0x00A8: running total before the last
                            * stage (copy of total_score taken first).
                            * likely: code e000:6b46; traced to PCs
                            * e000:6b92/6b98 (rewrote same value, no net
                            * diff in observed saves). */
    uint8_t  grade;        /* 0x00AC: grade from the running total:
                            * 7 - total/50000 (0 best, 7 lowest; total
                            * halved first when the ranking category is
                            * not NORMAL and course == 5). confirmed:
                            * diff (=7 for total 1948); recomputed;
                            * code e000:6b46; traced to PC e000:6c81. */
    uint8_t  ranking_place; /* 0x00AD: place (1-3) reached in the ranking
                             * at the end of the game (loader clamps
                             * display copy to <=2... code compares down
                             * from 3). likely: code e000:6ea7 (rank =
                             * 4 - remaining); zero in all saves (no
                             * finished game observed). */

    /* ---- whole-game totals (written by e000:6d83 at game end) ---- */
    uint16_t game_notes;   /* 0x00AE: notes judged over the whole game.
                            * likely: code e000:6d83 (sum of game judge
                            * totals); zero in all saves. */
    uint16_t game_judge[4]; /* 0x00B0: whole-game GREAT, GOOD, BAD, POOR
                             * totals (sum of per-stage counts; loader
                             * clamps display copies to <=9999). likely:
                             * code e000:6d83. */
    uint16_t game_percent[4]; /* 0x00B8: whole-game judgement percentages,
                               * rounded half up, max 100. likely: code
                               * e000:6d83 (same formula as stage). */

    /* ---- last stage details ---- */
    uint16_t stage_percent[4]; /* 0x00C0: last-stage GREAT, GOOD, BAD, POOR
                                * percentages: count*100/notes, rounded
                                * half up, capped at 100 (100 when the
                                * count covers all notes or notes == 0).
                                * confirmed: diff (1,0,3,96 of 426 notes);
                                * recomputed; code e000:6b46; traced to PCs
                                * e000:6cae/6cdb/6d08/6d35. */
    uint8_t  stage_song[10]; /* 0x00C8: song number played at each stage
                              * (stages 1-10; loader clamps entries to
                              * <=13). confirmed: diff (stage 1 = song 1);
                              * code e000:6b46; traced to PC e000:6b5d. */
    uint8_t  pad_00d2[2];  /* 0x00D2-0x00D3: unknown padding, always zero. */
    uint16_t stage_judge[10][4]; /* 0x00D4: judgement counts per stage: 10
                              * stages x (GREAT, GOOD, BAD, POOR), u16le.
                              * Order GREAT-first: mashing play piles up
                              * the 4th slot (POOR; judge code e000:4486
                              * shows display id 4). confirmed: diff
                              * stage 1 = (3,1,14,408); second observed
                              * result (0,0,1,158); code e000:6b46 (copies
                              * RAM 0x0260-0x0267 for stage 1); traced to PCs
                              * e000:6b68/6b72/6b7c/6b86; RAM source
                              * proven byte-identical in trace. */
    uint8_t  pad_0124[8];  /* 0x0124-0x012B: unknown, always zero. */

    /* ---- rankings: 4 tables x 3 records x 18 bytes ---- */
    beatmania_rank_table_t rank_normal;  /* 0x012C: PRACTICE/NORMAL table
                                          * (category 1). confirmed: code
                                          * e000:6ea7 pick + insert;
                                          * defaults from ROM. */
    beatmania_rank_table_t rank_expert_odd; /* 0x0162: EXPERT odd courses
                                          * (category 2). likely: code
                                          * e000:6ea7; defaults only. */
    beatmania_rank_table_t rank_expert_even; /* 0x0198: EXPERT even courses
                                          * (category 3). likely. */
    beatmania_rank_table_t rank_expert_c5; /* 0x01CE: EXPERT course 5
                                          * (category 4). likely. */
    /* default rows decode to SWAN/S*KA/FUNK, RED+00/BLUE/WHIT (x2 tables),
     * SWAN/BEAT/MANI at 300000/200000/100000. */

    /* ---- rebuilt pick lists + name ---- */
    uint8_t  song_available[14]; /* 0x0204: one byte per song (14 songs):
                                  * 1 = may be picked. Rebuilt from unlock
                                  * bits by e000:6a14 (14-bit expand; bit
                                  * 13 -> 0x0211). The menu loader reads
                                  * 0x0204-0x0210 as a block and 0x0211
                                  * separately. likely: diff (songs 1-4
                                  * appear); writer decompiled; song 14
                                  * never seen unlocked. */
    uint8_t  extra_available[5]; /* 0x0212: five extra flags rebuilt from
                                  * extras_unlocked OR 3 (first two forced
                                  * on). likely: code e000:69bd; zero in
                                  * all saves. */
    uint8_t  entered_name[4]; /* 0x0217: name entered on the name screen
                               * (letter codes as rank_name); used for the
                               * ranking entry instead of the owner name
                               * when set. likely: code 7000:4de2 write,
                               * e000:6ea7 read; zero in all saves. */
    uint8_t  song_list_ready; /* 0x021B: set to 1 by the extra/song-list
                               * rebuild (e000:69bd), cleared on retry.
                               * The menu loader copies (val != 0) to menu
                               * RAM. likely: code 7000:18ab/7000:17xx
                               * reads, diff (0->1 with song flags,
                               * 1->0 on retry and on replay). */
    uint8_t  ranking_category; /* 0x021C: ranking table of the game in
                                * progress: 1 PRACTICE/NORMAL, 2 EXPERT
                                * odd courses, 3 EXPERT even courses,
                                * 4 EXPERT course 5. confirmed: diff
                                * (0->1 at stage start); code e000:7003
                                * write, e000:6ea7/6f81/7000:188e reads. */
    uint8_t  link_flag;    /* 0x021D: set to 10 when a link-cable session
                            * starts. guessed: code e000:02fc; zero in
                            * all saves. */
    uint8_t  unused[0x7de2]; /* 0x021E-0x7FFF: never written; zero in all
                              * saves. confirmed (union over 186 saves). */
} beatmania_save_t;

#endif
