/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Makaimura for WonderSwan, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Makaimura for WonderSwan - cartridge SRAM save image layout.
 *
 * Medium: 256 Kbit (32768 byte) battery-backed cartridge SRAM, mapped at
 * segment 0x1000 (bank 0x44 selected at boot by 4000:0490). The game keeps
 * its progress and LIBRARY data directly in SRAM and updates it in place;
 * there are no slots, no backup copy, no checksum - only the 9-byte
 * signature at 0x0000 guards the image (checked by 4000:093b at boot;
 * mismatch wipes everything via 4000:053f).
 *
 * Conventions below: u8/u16le/u16be, s/m/h = seconds/minutes/hours bytes,
 * "sat" = saturating counter (stops at 0xFFFF, wraps to 0xFFFF on overflow).
 * Confidence: CONFIRMED (two or more evidence kinds), LIKELY (code + order,
 * or single strong evidence), GUESSED (wiped at creation, no reader/writer).
 */
#ifndef MAKAIMURA_WS_SAVE_H
#define MAKAIMURA_WS_SAVE_H

#include <stdint.h>

/* Packed: several u16 fields sit at odd SRAM offsets. */
#if defined(__GNUC__) || defined(__clang__)
#define MAKAIMURA_PACKED __attribute__((packed))
#else
#define MAKAIMURA_PACKED
#pragma pack(push, 1)
#endif

#define MAKAIMURA_SRAM_SIZE 32768u
#define MAKAIMURA_SRAM_USED 0x0285u /* bytes 0x0285+ are never written */

/* Tile-code text: bytes 0x0B..0x24 = 'A'..'Z' (ascii = code + 0x36),
 * 0x00 = end/padding. Signature "MAKAIMURA" =
 * 17 0B 15 0B 13 17 1F 1C 0B (compared with ROM 4000:c970). */
#define MAKAIMURA_SIG_LEN 9

/* Monster book: 42 entries (index < 0x2A enforced by d000:03f6/0420).
 * Reaching/studying a monster sets seen=1 (d000:0407). */
typedef struct {
    uint8_t seen;       /* 1 = met; entry 0 (Zombie) set on first encounter */
    uint16_t unknown_a; /* GUESSED: no writer found; always 0 in this play */
    uint16_t count_shown; /* LIKELY: the tally printed on the book page
                             (read by 4000:33f2), +1 by d000:0431, sat */
    uint16_t count_b;   /* LIKELY: second per-monster tally, +1 by d000:044c,
                           sat; also read by the book page, use unclear */
} MAKAIMURA_PACKED makaimura_demon_entry; /* 7 bytes */

/* Item book: entries 0..21 (22 entries, 0x14A..0x18B). Entry 22 would
 * overlap times_hit at 0x18D so it cannot exist. id 0 = Lance, flagged at
 * NEW GAME (d000:05a4). Picking up item id 6 also sets byte 0x183, which is
 * exactly entry 19's seen flag (d000:054e/05a4, reason unknown). */
typedef struct {
    uint8_t seen;       /* 1 = found */
    uint16_t count;     /* LIKELY: times picked up, +1 by d000:054e, sat */
} MAKAIMURA_PACKED makaimura_item_entry; /* 3 bytes */

typedef struct {
    uint8_t min;        /* minutes */
    uint8_t sec;        /* seconds */
} MAKAIMURA_PACKED makaimura_best_time; /* 2 bytes; 8 entries: STAGE1, STAGE2, STAGE3A,
                           STAGE3B, STAGE4, STAGE5 + 2 rows whose stage names
                           were not readable (all 00:00 here, none cleared) */

typedef struct {
    uint8_t sec;        /* seconds, 0..59 */
    uint8_t min;        /* minutes, 0..59 */
    uint8_t hour;       /* hours byte */
} MAKAIMURA_PACKED makaimura_hms; /* 3 bytes */

typedef struct {
    uint8_t tile;       /* sprite tile number */
    uint8_t attr;       /* sprite attributes */
    uint8_t y;          /* y position */
    uint8_t x;          /* x position (entries step +8: a line of text) */
} MAKAIMURA_PACKED makaimura_sprite; /* 4 bytes; built by d000:1279 from ROM text */

typedef struct {
    /* ---- header / session (0x0000-0x001B) ---- */
    uint8_t  signature[MAKAIMURA_SIG_LEN]; /* CONFIRMED 0x0000: "MAKAIMURA" in
        tile codes; diff against a blank save (written at first power-on); code 4000:093b
        compares with ROM 4000:c970, mismatch -> 4000:053f wipes all */
    uint8_t  practice_active;     /* CONFIRMED 0x0009: 1 while a stage is
        played from LIBRARY practice; real progress restored on return.
        Code d000:112a sets, d000:1153 clears+restores, d000:11ba reads */
    uint16_t practice_backup_area; /* CONFIRMED 0x000A: area held aside during
        practice (0..17, range-checked at boot). d000:112a/1153, 4000:053f */
    uint8_t  practice_backup_map;  /* CONFIRMED 0x000C: map held aside during
        practice (back to current_map). Code d000:112a/1153 */
    uint8_t  practice_backup_section; /* CONFIRMED 0x000D: section held aside
        during practice (back to current_section). Code d000:112a/1153 */
    uint8_t  current_map;        /* LIKELY 0x000E: current stage map number
        (0x0A at NEW GAME; 0x14/0x1F/0x20/0x28/0x32 later). Diff between saves
        0x00->0x0A; code 4000:05be, 4000:6be3..; readers a000:a00f/a09a */
    uint8_t  current_section;     /* LIKELY 0x000F: section within the map
        (0 at each map start). Code 4000:05be, 4000:6b90..6da8 */
    uint8_t  option_level;        /* CONFIRMED 0x0010: OPTION LEVEL
        0=EASY 1=NORMAL(default) 2=HARD. Diff between saves 1->2 (HARD on
        screen); code 4000:1279 draws the label from it */
    uint8_t  option_players;      /* CONFIRMED 0x0011: OPTION PLAYER count
        (default 3); game starts with value-1 in reserve. Diff between saves
        3->4; code 4000:07ab default, 4000:05be lives=value-1 */
    uint8_t  option_buttons;      /* CONFIRMED 0x0012: OPTION BUTTON CONFIG
        0=jump A/shot B, 1=swapped. Diff between saves 0->1; code 4000:06f6
        picks jump/shot masks from it */
    uint8_t  unk_0013;            /* GUESSED 0x0013: cleared at creation
        (4000:07ab); no other writer/reader found */
    uint16_t checkpoint_weapon;   /* LIKELY 0x0014: weapon held at the last
        checkpoint (low byte 0..7; 6 opens the true final area).
        4000:e422 copies from RAM 1a1e; 4000:053f loads (>7->0);
        4000:e2e9 routes on 1a1e==6. Always 0 in this play */
    uint16_t checkpoint_area;     /* CONFIRMED 0x0016: area at the last
        checkpoint (0..17); CONTINUE restarts here. Written by 4000:e422 /
        d000:1194 / 9000:1194 from RAM 1b74; loaded by 4000:053f+d000:11ba;
        boot read 4000:055d; verified save resumes a stage from it */
    uint8_t  score_resume_flag;   /* CONFIRMED 0x0018: 1 set at area start
        (4000:6b78), 0 when a life is lost (4000:83fe/8ca5); when 1 the
        checkpoint score is restored too (d000:11ba). Diffs between saves
        1->0 on death, and 0->1 at area start */
    uint16_t checkpoint_score;    /* CONFIRMED 0x0019: score at the last
        checkpoint (0..9999). 4000:e422/d000:1194 copy from RAM 1e90;
        d000:11ba restores; 4000:e45b zeroes on game over. Always 0 here */
    uint8_t  checkpoint_lives;    /* CONFIRMED 0x001B: lives in reserve at the
        last checkpoint (0..8). From RAM 1e2a (4000:e422/d000:1194);
        4000:0653 loads (>8->PLAYER-1); 4000:1279 refreshes from OPTION.
        Diffs between saves 2->3, and 0->2 */

    /* ---- monster book (0x001C-0x0141) + tail ---- */
    makaimura_demon_entry demons[42]; /* 0x001C + n*7. CONFIRMED seen flag
        (diff against a blank save, entry 0 at first Zombie; screen lists No.0001 Zombie;
        code d000:0407). Counts LIKELY (writers d000:0431/044c; count_shown
        printed by 4000:33f2). unknown_a GUESSED (no writer) */
    uint8_t  book_tail[8];        /* CONFIRMED-unused 0x0142-0x0149: wiped by
        4000:075f (44-entry clear overruns past entry 41) then never
        touched; zero in every save examined */

    /* ---- item book (0x014A-0x018B) + pad ---- */
    makaimura_item_entry items[22]; /* 0x014A + n*3. CONFIRMED seen (diff
        between saves, entry 0 at NEW GAME; screen No.0001 Lance; code d000:054e /
        05a4). count LIKELY (d000:054e +1, screen shows it) */
    uint8_t  unk_018c;            /* LIKELY-unused 0x018C: padding between the
        item table and times_hit; zero in every save examined */

    /* ---- Arthur records (0x018D-0x01AC) ---- */
    uint16_t times_hit;           /* CONFIRMED 0x018D: times Arthur was hit
        (not shown in LIBRARY), sat. Code 4000:84e2 +1 per hit; diffs
        between saves; value 66 = 2x33 deaths here */
    uint16_t deaths;              /* CONFIRMED 0x018F: deaths. Screen 33;
        diff between saves +1 on death; code 4000:83fe/8ca5 */
    uint16_t jumps;               /* CONFIRMED 0x0191: jumps. Screen 156;
        diff between saves on A presses; code 4000:a06d */
    uint16_t crouches;            /* CONFIRMED 0x0193: crouches. Screen 1;
        diff between saves; code 4000:7f57 */
    uint16_t ladder_climbs;       /* LIKELY 0x0195: ladder climbs. Screen 0
        (list order); code 4000:7f71 */
    uint16_t walks;               /* CONFIRMED 0x0197: times walked. Screen
        77; code 4000:86e5 */
    uint16_t armor_lost_count;    /* CONFIRMED 0x0199: times reduced to
        underwear (armour lost). Screen 33; code 4000:84e2 +1 when hit in
        armored form; diff between saves */
    makaimura_hms underwear_time; /* CONFIRMED 0x019B: total time in
        underwear. Screen 00h02m (bytes 2B 02 00); commit d000:0fab copies
        the running timer; diff between saves */
    uint16_t baby_count;          /* LIKELY 0x019E: times turned into a baby.
        Screen order (value 0); debug fill 4000:3efe order */
    makaimura_hms baby_time;      /* LIKELY 0x01A0: time as a baby.
        Commit d000:0fab from 0x0211 */
    uint16_t oldman_count;        /* LIKELY 0x01A3: times turned into an old
        man. Screen order (value 0) */
    makaimura_hms oldman_time;    /* LIKELY 0x01A5: time as an old man.
        Commit d000:0fab from 0x020D */
    uint16_t woman_count;         /* LIKELY 0x01A8: times turned into a woman.
        Screen order (value 0) */
    makaimura_hms woman_time;     /* LIKELY 0x01AA: time as a woman, ticked
        in place by 4000:b0a4 (form 2) */

    /* ---- TIPS book (0x01AD-0x01DE) ---- */
    uint8_t  tips_unlocked[50];   /* LIKELY 0x01AD: one byte per tip, 1 =
        unlocked. Commit d000:0fab unpacks bits of 0x022A-0x0230 LSB-first
        (disasm: 8+8+6+8+8+8+3 = 49 calls; 022C bits 1,5 skipped; tip 49
        only via direct set); 4000:5283 sets one tip directly. All 0 here */

    /* ---- system records (0x01DF-0x01F8) ---- */
    uint8_t  play_time_s;         /* CONFIRMED 0x01DF: play time seconds.
        Screen 00h09m with bytes 1E 09; commit d000:0fab from 0x0219 */
    uint8_t  play_time_m;         /* CONFIRMED 0x01E0: play time minutes */
    uint16_t play_time_h;         /* LIKELY 0x01E1: play time hours (commit
        caps at 99h59m). From 0x021B; value 0 here */
    uint16_t new_game_count;      /* CONFIRMED 0x01E3: NEW GAME count, sat; 0
        means no game ever started and CONTINUE acts as NEW GAME. Screen 1;
        diff between saves; code 4000:0f3f +1, 4000:0e7e gate */
    uint16_t high_score;          /* CONFIRMED 0x01E5: HI-SCORE (best score,
        stored 0..9999, shown x100: "000000"). Screen; code 4000:e66b and
        d000:0fab keep max of RAM 1e90; 4000:40d9 format 3 appends "00" */
    uint16_t continue_count;      /* CONFIRMED 0x01E7: CONTINUE count, sat
        (menu CONTINUE + continue after game over). Screen 10; diff
        between saves +1; code 4000:0e7e/0f09 */
    makaimura_best_time stage_best[8]; /* LIKELY 0x01E9: fastest clear per
        stage (min,sec), all 00:00 here. Screen page 2 (STAGE1..STAGE5 + 2
        more rows); read 4000:40d9 items 6..13; written 4000:b56f on stage
        clear when faster (mask 0x0244 bit per stage) */

    /* ---- hidden tip counters (0x01F9-0x020C) ---- */
    uint8_t  tip_counter_a;       /* LIKELY 0x01F9: hidden counter; at 10
        sets pending-tip bit 022A.0 (6000:c857) */
    uint8_t  tip_counter_b;       /* LIKELY 0x01FA: hidden counter; at 100
        sets bit 022A.1 and touches item entry 20 (6000:c86f->d000:0473) */
    uint8_t  zone_counters[7];    /* LIKELY 0x01FB: one counter per area
        group; +1 when jumping inside that group's zone, reset outside;
        at 10 sets an area tip bit 022A/022B (4000:a06d). 7 counters match
        the 7 area groups in code */
    uint8_t  hit_this_area;       /* CONFIRMED 0x0202: 1 once Arthur was hit
        in this area (flag, not a counter). 4000:84e2 sets, 4000:6996
        clears at area start; b680 tests ==0 for the no-hit tip. Diffs
        between saves 0->1, 1->0, 0->1 */
    uint8_t  true_final_reached;  /* LIKELY 0x0203: 1 after the last boss is
        beaten holding weapon 6 (routed to area 0x11). Code 4000:e2e9 */
    uint8_t  unk_0204;            /* GUESSED 0x0204: wiped at creation; no
        writer/reader found; always 0 */
    uint8_t  no_weapon_change;    /* LIKELY 0x0205: 1 at NEW GAME (4000:05be),
        cleared when the weapon changes (4000:b7bf); gates tip bits in
        4000:b796. Diff between saves 0->1 */
    uint8_t  unk_0206[6];         /* GUESSED 0x0206-0x020B: wiped at creation;
        no writer/reader found; always 0 */
    uint8_t  game_start_counter;  /* CONFIRMED 0x020C: NEW GAME + CONTINUE
        starts (1 new + 10 continues = 11 here); at 250 sets bit 022D.6
        (6000:cc0d). Diffs between saves +1 */

    /* ---- running timers (0x020D-0x021C), committed by d000:0fab ---- */
    makaimura_hms oldman_timer;   /* LIKELY 0x020D: running time as old man;
        tick 4000:b0a4 (form 4), commit to 0x01A5 */
    uint8_t  unk_0210;            /* GUESSED 0x0210: wiped at creation; no
        writer/reader found; always 0 */
    makaimura_hms baby_timer;     /* LIKELY 0x0211: running time as baby;
        tick 4000:b0a4 (form 3), commit to 0x01A0 */
    uint8_t  unk_0214;            /* GUESSED 0x0214: always 0, no code refs */
    makaimura_hms underwear_timer; /* CONFIRMED 0x0215: running time in
        underwear; tick 4000:b0a4 (form 1), commit to 0x019B. Diff
        between saves copied 0x2B to 0x019B; another +2 */
    uint8_t  unk_0218;            /* GUESSED 0x0218: always 0, no code refs */
    uint8_t  play_timer_s;        /* CONFIRMED 0x0219: running play seconds;
        +2 per tick call (disasm 4000:b0d8/b0dd double INC - quirk);
        commit to 0x01DF. Diffs between saves +2, and +6 */
    uint8_t  play_timer_m;        /* CONFIRMED 0x021A: running play minutes;
        commit to 0x01E0. Diff between saves (minute rollover) */
    uint16_t play_timer_h;        /* LIKELY 0x021B: running play hours u16
        (low byte rolls at 0xFF into 0x021C); commit to 0x01E1 */
    uint8_t  unk_021d[3];         /* GUESSED 0x021D-0x021F: always 0 */
    uint8_t  tip_counter_c;       /* LIKELY 0x0220: hidden counter; at 10
        sets bit 022F.1 (6000:cc25) */
    uint8_t  unk_0221[3];         /* GUESSED 0x0221-0x0223: always 0 */
    uint8_t  tip_counters_d[6];   /* LIKELY 0x0224: six hidden event counters;
        at 30 each sets its tip bit (022F.5,6,7 / 0230.0,1,2) (6000:c732) */
    uint8_t  tips_pending[7];     /* LIKELY 0x022A: tip bits earned in play,
        unpacked to 0x01AD by d000:0fab. Set by 4000:a06d (zone),
        4000:b0a4/b680/b796 (time/no-hit/weapon), 6000:c7xx/c86f/cc0d/cc25
        (counters); 4000:5283 sets one directly */
    uint8_t  owner_name[12];      /* CONFIRMED 0x0231: console owner's name
        copied from the WonderSwan settings (internal EEPROM 0x60) at boot
        (4000:08f2); tile codes, zero padded ("WONDERSWAN" here). Diff
        against a blank save; byte-identical to the console settings */
    uint8_t  owner_profile[6];    /* LIKELY 0x023D: owner's birthday/profile
        copied from console settings (4000:08f2 writes 0x023D-0x0242);
        all 0 here, as in the console */
    uint8_t  game_clear_state;    /* LIKELY 0x0243: set after the last boss:
        1 = route to area 0 / true final, 2 = sent back to area 15
        (4000:e2e9); cleared at NEW GAME (4000:05be). Always 0 here */
    uint8_t  stage_record_mask;   /* LIKELY 0x0244: one bit per stage whose
        clear time is still unrecorded this run; 0xFF at NEW GAME
        (4000:05be); a bit clears when 4000:e361+b56f record that stage
        and save. Diff between saves 0->FF */
    uint16_t sprite_text_count;   /* LIKELY 0x0245: on-screen text sprite
        count (9 at the game-over screen here) + count x makaimura_sprite
        (4 bytes each). Work buffer rebuilt by d000:1279 from ROM, not
        progress. Diff between saves filled at game over */
    makaimura_sprite sprites[15]; /* 0x0247-0x0282: text sprite list (up to
        15 fit before 0x0283) */
    uint8_t  tail[2];             /* 0x0283-0x0284: wiped at creation, zero */
} MAKAIMURA_PACKED makaimura_sram; /* total used: 0x0285 bytes; rest of the 32 KiB unused */

#endif
