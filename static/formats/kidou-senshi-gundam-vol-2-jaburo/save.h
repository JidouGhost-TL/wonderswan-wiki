/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kidou Senshi Gundam Vol. 2: Jaburo, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image layout: Kidou Senshi Gundam Vol. 2 - Jaburo (WonderSwan).
 *
 * Cartridge SRAM is 32 KiB (256 Kbit). Only 0x0000-0x2AC survives power-on;
 * 0x2AD-0x7FFF is the game's working memory (its data segment lives in SRAM)
 * and is wiped at every boot (boot_check b63c:01ca). Offsets below are file
 * offsets of the raw 32 KiB SRAM image. All multi-byte integers little-endian.
 * SRAM segment in-game is DS=0x1000 (CPU 0x10000+offset).
 *
 * There is no checksum. Integrity = signature + per-record range checks
 * (load_record_and_check faad:021c). See the save map page on the wiki.
 */
#ifndef GUNDAM2_SAVE_H
#define GUNDAM2_SAVE_H

#include <stdint.h>

#define GUNDAM2_SRAM_SIZE   0x8000u
#define GUNDAM2_SIGNATURE   "Gundam2_0716_00"  /* 15 chars + NUL at 0x20 */
#define GUNDAM2_RECORD_LEN  0xCFu              /* 207 bytes per record */
#define GUNDAM2_NSTORYFLAGS 185u

/* One save record (0xCF bytes). SRAM holds three: main @0x30, backup @0xFF
 * (byte copy of main, used to repair a failed main), second @0x1CE (same
 * layout; writable by the same routines but no caller uses it). */
typedef struct {
    uint8_t  in_use;         /* +0x00: 1 while the record holds a game. Title
                                menu starts with the cursor on Load when set
                                (title_menu fa57:0428; verified on hardware
                                screenshots). confidence: confirmed */
    uint8_t  episode;        /* +0x01: current episode, 13-30 (this volume
                                covers 16-30; new game starts at 16).
                                load rejects outside 13-30. confirmed */
    uint8_t  furthest;       /* +0x02: furthest episode reached: 12 = none
                                yet, 16-30, 31 = finished episode 30.
                                load accepts 12 or 16-31. confirmed */
    uint8_t  last_result;    /* +0x03: last end-of-mission branch 0-15;
                                indexes the post-episode handler table
                                (a509:0000) and story scripts. confirmed */
    uint8_t  vol1_bonus;     /* +0x04: 1 when clear data from Vol.1 was found
                                in shared memory at boot; also forced to 1 by
                                the game-clear save. confirmed */
    uint8_t  menu_sel;       /* +0x05: episode-menu selection index (menu byte
                                0x5000) copied at menu confirm; restored to
                                the menu on load. Always 0 in observed play.
                                confidence: likely */
    uint8_t  game_cleared;   /* +0x06: 1 once episode 30 was finished (set only
                                by the clear path of save_record, never copied
                                from play state); loads into work var 0x110F
                                for the story scripts. confirmed */
    uint8_t  clear_exported; /* +0x07: 1 when the clear record was written to
                                console shared memory for the next volume.
                                Record-only (never loaded to work vars); read
                                back at boot. confirmed */
    uint16_t score_a_ep;     /* +0x08: battle score A earned this episode.
                                Awarded per hit/kill when the attack's type
                                bit is 0 (value = target unit byte +0x66,
                                +50 per kill), with a 1.0x-2.0x catch-up
                                bonus while behind score B. Cap 9999.
                                In-game name unknown. confirmed */
    uint16_t score_a_tot;    /* +0x0A: running total of score A (<=9999);
                                committed at episode end. confirmed */
    uint16_t score_b_ep;     /* +0x0C: battle score B, this episode (attack
                                type bit 1; mirror of A). Never awarded in
                                two observed episodes (always 0). confirmed */
    uint16_t score_b_tot;    /* +0x0E: running total of score B. confirmed */
    uint16_t score_c_ep;     /* +0x10: battle score C, this episode: target
                                value, only when attacker flag +0x22 == 0
                                (rare: 1 point in episode 16). confirmed */
    uint16_t score_c_tot;    /* +0x12: running total of score C. confirmed */
    uint16_t crew_trust;     /* +0x14: crew trust gauge 0-100 (starts 50,
                                +30 per kill capped 100, script set/clamp).
                                Shown as TRUST on the battle HUD; >=80 at a
                                mission end sets a bonus story flag. The
                                loader's trust check is a no-op. confirmed */
    uint8_t  story_flags[GUNDAM2_NSTORYFLAGS];
                             /* +0x16: one byte per story flag (0/1).
                                Set by mission-end handlers and story/battle
                                events (e.g. flags 13, 14, 22 by the
                                episode-16 result-0 handler; flag 21 during
                                the Ramba Ral battle). Most individual
                                meanings unknown. block: confirmed */
} gundam2_record;

/* Whole SRAM image (only the save region is modelled in detail). */
typedef struct {
    uint8_t  unused_prefix[0x20];  /* 0x0000: always zero. confirmed */
    char     signature[0x10];      /* 0x0020: "Gundam2_0716_00\0". The first
                                      15 bytes are compared with the ROM
                                      template (4000:0000) at every boot; any
                                      mismatch wipes all of SRAM. confirmed */
    gundam2_record main;           /* 0x0030: main record. confirmed */
    gundam2_record backup;         /* 0x00FF: backup copy of main. confirmed */
    gundam2_record second;         /* 0x01CE: second record area, same layout;
                                      empty in all observed play. confirmed */
    uint8_t  unused_suffix[0x10];  /* 0x029D: always zero. confirmed */
    uint8_t  work[0x7D53];         /* 0x02AD-0x7FFF: working memory, cleared
                                      at boot, not part of the save. confirmed */
} gundam2_sram;

/* Console shared-memory record (8 bytes, key 0x8000, service 0a/0b) exchanged
 * between volumes at game clear; held in work buffer 0x278E, not in SRAM. */
typedef struct {
    uint8_t prev_a;   /* previous volume's score-A total / 100 (>=1 if any).
                          Nonzero also grants the Vol.1 bonus. confirmed */
    uint8_t prev_b;   /* previous volume's score-B total / 100. confirmed */
    uint8_t prev_c;   /* previous volume's score-C total / 100. confirmed */
    uint8_t prev_res; /* previous volume's 4th byte (all-episodes flag by
                          symmetry); never read by this volume. guessed */
    uint8_t this_a;   /* this volume's score-A total / 100 (min 1). confirmed */
    uint8_t this_b;   /* this volume's score-B total / 100 (min 1). confirmed */
    uint8_t this_c;   /* this volume's score-C total / 100 (min 1). confirmed */
    uint8_t this_all; /* 1 when every episode 13-30 has all required flags.
                          confirmed */
} gundam2_shared;

#endif
