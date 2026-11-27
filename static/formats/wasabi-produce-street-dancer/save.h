/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Wasabi Produce: Street Dancer, from the JidouGhost-TL ghidra-wonderswan research wiki. */

/* Save format: Wasabi Produce - Street Dancer, WonderSwan.
 *
 * Medium: cartridge SRAM, 32 KiB (0x0000-0x7FFF). The game runs with
 * DS=1000 so its whole working RAM lives inside this SRAM; only the
 * fields below persist meaningfully (they are what the format routine
 * 4000:b764 initialises and what boot/power-on code reads before
 * rewriting). Internal EEPROM (128 B) is never touched by the game.
 *
 * Protection: none besides the 5-byte signature "UCHI!" at 0x958.
 * Boot code 4000:00dd calls 4000:b730 which clears dancer/course/song
 * and compares the signature; any mismatch reformats via 4000:b764.
 * Confidence words below: confirmed / likely / guessed.
 */

#ifndef WASABI_STREET_DANCER_SAVE_H
#define WASABI_STREET_DANCER_SAVE_H

#include <stdint.h>

#define WS_SRAM_SIZE 0x8000u
#define WS_SIG_OFF   0x958u

/* Game alphabet for names/scores: 0x21-0x3A = 'A'-'Z', 0x3B = space.
 * Name entry 4000:870d cycles bytes within 0x21..0x3B; 4000:1c0c draws
 * each byte directly as a glyph id. (confirmed: code + screenshots) */

/* ---- score entry: 6 bytes; 18 groups (2 pages x 9 songs) x 3 ---- */
/* Group base = 0xA24 + page*0xA2 + song*0x12; page 0 = story scores
 * (rank/insert 4000:b4ec/4000:b531), page 1 = free-play scores
 * (rank/insert 4000:cf0a/4000:cf46); display 4000:c511, entry 4000:c48b. */
typedef struct {
    uint16_t score;   /* stage score, 0 = empty slot (confirmed) */
    uint8_t  dancer;  /* dancer 0..3 used (confirmed) */
    uint8_t  name[3]; /* first 3 name-entry letters, default "WZB" (confirmed) */
} ws_score_entry; /* 54 entries at 0xA24, default score 0 / dancer i%3 */

/* ---- step-data (D-DATA) slot: 0x20 bytes; 3 slots at 0xB68 ---- */
/* Save 4000:cb0d (gated by name-entry done 0x6C74==0x64), load 4000:cbf4,
 * display 4000:c6da, best-rating update 4000:cd35. */
typedef struct {
    uint8_t used;      /* 1 = routine stored, 0 = NO-DATA (confirmed) */
    uint8_t song;      /* song 0..8; label sprite id = song+5 (likely) */
    uint8_t dancer;    /* dancer 0..3; face sprite id = dancer+1 (likely) */
    uint8_t rating;    /* best perfect-rate 0..100, shown as 000% (confirmed) */
    uint8_t name[8];   /* name-entry text (confirmed) */
    uint8_t routine[20]; /* move numbers 1..48 (1-based); first 14 used,
                          rest 0 spare (confirmed). Default fill is
                          group*16+1 by song group (4000:344C). */
} ws_step_slot;

/* ---- replay input pair: packed dance, 0xBF6 + up to 0xE20 ---- */
/* Run-length over the per-frame pad log at 0x2BF8 (writer 4000:9F0E):
 * packer 4000:1c7a emits (count,value) u16 pairs + FFFF end, capped at
 * 0x700 bytes; unpacker 4000:1cd3. Save copies 0x710 words (confirmed). */
typedef struct {
    uint16_t frames;  /* repeat count for this pad value (confirmed) */
    uint16_t buttons; /* pad latch bitmask: 0x20 DOWN, 0x80 UP, 0x200 START,
                         0x400 A, 0x800 B, 0x10/0x40 left/right order open
                         (likely: latch 0x922 readers, e.g. 4000:8D76) */
} ws_replay_pair;

/* ---- whole persistent layout (offsets into the 32 KiB image) ---- */
typedef struct {
    uint8_t  work_0000[0x2BA];   /* screen/sprite/input work (confirmed) */
    uint8_t  songs_open[9];      /* 1 = song selectable in free play; song 0
                                  preset, current set on clear 4000:b3EE.
                                  Free select scans this (4000:71F4). (likely) */
    uint8_t  work_02C3[0x68B];   /* menu/dance work incl. save sources
                                  (confirmed work: never read before write) */
    uint16_t frame_counter;      /* 0x94E: +1 every frame, saturates at FFFF,
                                  never reset (confirmed: 4000:00E1) */
    uint8_t  work_0950[8];       /* timing/cursor work (likely) */
    char     signature[5];       /* 0x958 "UCHI!"; mismatch reformats (confirmed) */
    uint8_t  pad_095D;           /* unused, always 0, no code refs (confirmed) */
    uint8_t  moves[4][48];       /* 0x95E: 1 = move unlocked for dancer;
                                  index dancer*0x30+move-1 (reader 4000:621C);
                                  default moves 1,17,33 per dancer (confirmed) */
    uint8_t  level;              /* 0xA1E: 0 EASY, 1 NORMAL, 2 HARD; setup menu
                                  4000:6B80, labels 4000:6A76 (confirmed) */
    uint8_t  pad_0A1F;           /* unused, always 0 (confirmed) */
    uint8_t  extra_mode;         /* 0xA20: cleared at format; while nonzero the
                                  mode menu keeps 2 choices (4000:6690), but no
                                  code ever sets it, so always 0 (likely) */
    uint8_t  pad_0A21;           /* unused, always 0 (confirmed) */
    uint8_t  reserved_0A22;      /* cleared at format, never read (likely) */
    uint8_t  pad_0A23;           /* unused, always 0 (confirmed) */
    ws_score_entry scores[18][3];/* 0xA24: [page*9+song][rank] best-first
                                  (confirmed) */
    ws_step_slot slots[3];       /* 0xB68 step-data slots (confirmed) */
    uint8_t  pad_0BC8;           /* unused, always 0 (confirmed) */
    uint8_t  replay_saved;       /* 0xBC9: 1 = replay stored (confirmed) */
    uint8_t  replay_level;       /* copy of level (confirmed) */
    uint8_t  replay_mode;        /* game mode at record (likely); restored into
                                  0x8F1 for playback, not into mode (confirmed) */
    uint8_t  replay_song;        /* song 0..8 (likely) */
    uint8_t  replay_context;     /* 0xBCD: play context: story course 0..2 or
                                  4 = free play (confirmed: 4000:71F4) */
    uint8_t  replay_dancer;      /* dancer 0..3 (likely) */
    uint8_t  replay_course;      /* course 0..2 (likely) */
    uint8_t  replay_stage;       /* 0xBD0: stage counter at record (likely);
                                  loader quirk: restored into the 0x8F0 flag
                                  while the stage counter is reset (confirmed:
                                  4000:CA3A, byte at 0xBD1 discarded) */
    uint8_t  replay_flag08F0;    /* 0xBD1: dance context at record: 0 story,
                                  1 free (confirmed: readers 4000:9F35 etc.) */
    uint8_t  replay_name[16];    /* name-entry text (confirmed) */
    uint8_t  replay_routine[20]; /* same form as slot routine (confirmed) */
    uint8_t  replay_inputs[0xE20]; /* 0xBF6: ws_replay_pair list + FFFF
                                    (confirmed) */
    uint8_t  work_1A16[0x51E2];  /* pack buffer 0x1BF6, frame log 0x2BF8 etc. */
    uint8_t  continue_saved;     /* 0x6BF8: 1 = CONTINUE offered; set per clear,
                                  cleared at course end (confirmed) */
    uint8_t  continue_stage;     /* stage reached (confirmed) */
    uint8_t  continue_dancer;    /* dancer (likely) */
    uint8_t  continue_course;    /* course: ends after 3/6/8 stages (likely) */
    uint8_t  continue_phase;     /* 0x6BFC: story phase 0..2 from 0x946, drives
                                  scene dispatch 4000:A992 (likely) */
    uint8_t  continue_songs[9];  /* per-song scheduled-stage flags from 0x2C4:
                                  1 = still to dance, cleared per clear;
                                  course picks 3/6/8 of them (likely) */
    uint8_t  dancer_unlock[4];   /* 0x6C06: per-dancer flag: course 2 unlocked
                                  (reader 4000:6F03 caches to 0x951; course
                                  cursor 4000:703B/4000:7061 offers 0..2 only
                                  with it); set as story reward 4000:B5FC
                                  (confirmed code, likely meaning) */
    uint8_t  work_6C0A[0x13F6];  /* name buffer 0x6C78, result % 0x6C50 etc. */
} ws_save_image;

#endif
