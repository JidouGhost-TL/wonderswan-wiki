/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Sotsugyou for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Sotsugyou for WonderSwan (Rev 1) — cartridge SRAM, 32 KiB.
 *
 * The game keeps its whole live state in SRAM 0x0000-0x056D ("Graduation"
 * signature at 0x0002, six 0x40-byte person records at 0x000C, a before-period
 * copy at 0x018C, date/schedule/misc at 0x030C-0x035B) and saves by copying
 * that block into one of four slots at 0x0573 + n*0x800 (n = 0..3), preceded
 * by a 16-bit check word: 1 + byte sum of slot+0x002..slot+0x56E (0x56D
 * bytes; the last byte lies one past the 0x56E-byte copy and is always 0).
 * Code: save f000:1832, load f000:185e, sum f000:188b, slot check f000:4ae7.
 * Outside the slots (unchecked): gallery flags 0x2574-0x2592, new-game
 * counter 0x2593. The console internal EEPROM (.ieep) is not used by this
 * game (identical in every save seen so far).
 */
#ifndef SOTSWAN_SAVE_H
#define SOTSWAN_SAVE_H

#include <stdint.h>

#if defined(__GNUC__) || defined(__clang__)
#define SOT_PACKED __attribute__((packed))
#else
#define SOT_PACKED
#endif

/* One person: record 0 = teacher, records 1..5 = the five students.
 * Live at 0x000C + r*0x40; in a slot at slot+0x00C + r*0x40. */
typedef struct {
    uint16_t flags;         /* +0x00 bit flags (bit0 set at f000:6ae6, bit1 cleared;
                               bit5 cleared f000:0d00/0d05, bit6 tested f000:696d,
                               bit7 skips daily cycle f000:696d) — likely */
    uint16_t basic;         /* +0x02 study/basic x10 (screen /10, f000:5372) — confirmed */
    uint16_t applied;       /* +0x04 study/applied x10 (f000:537f) — confirmed */
    uint16_t memory;        /* +0x06 study/memory x10 (f000:5399) — confirmed */
    uint16_t languages;     /* +0x08 study/languages x10 (f000:538c) — confirmed */
    uint16_t popularity;    /* +0x0A popularity (f000:534b) — confirmed */
    uint16_t refinement;    /* +0x0C refinement x10 (f000:5358) — confirmed */
    uint16_t stamina;       /* +0x0E stamina; students x10, teacher raw
                               (f000:533e/53cf; init 40) — confirmed */
    uint16_t hp;            /* +0x10 HP, falls with activities (f000:5331; init 40) — confirmed */
    uint16_t charm;         /* +0x12 charm; students x10, teacher raw
                               (f000:5365/53e9; init 60) — confirmed */
    uint16_t hidden_a;      /* +0x14 hidden stat (checked >=80/90 at f000:0778/08ad/08c6;
                               squared into event chance at f000:6ad1) — likely */
    uint16_t hidden_b;      /* +0x16 hidden stat (checked >=80 at f000:08cc;
                               read in date-gated branch f000:6c1b) — likely */
    uint16_t partner_a;     /* +0x18 partner student number 1..5 (0 = none); constant
                               per student (4,1,2,5,3); indexes schedule at f000:67df — likely */
    uint16_t partner_b;     /* +0x1A second partner student number; always 0 observed
                               but read the same way at f000:67b7 — likely */
    uint16_t cycle_strength;/* +0x1C 29-day cycle strength: subtracted from condition
                               late in cycle, added back x2 at reset (f000:6981-6996) — likely */
    uint16_t student_no;    /* +0x1E student number 1..5 (0 = teacher); used as schedule
                               index at f000:6793 — confirmed */
    uint16_t cycle_day;     /* +0x20 29-day countdown, reset to 29 at 0 (f000:6987-698c) — confirmed */
    uint16_t rating;        /* +0x22 rating; teacher slot holds class total = sum of the
                               five students, capped at 999 (f000:52f5-5310) — confirmed */
    uint16_t rest_timer;    /* +0x24 rest/recovery countdown: set to 10+rng/8 at f000:6c70,
                               decremented at f000:6d11/0f0d — likely */
    uint16_t condition;     /* +0x26 condition: moved by 29-day cycle, +5 at f000:0552,
                               set to 51 at f000:0d00, 0 at f000:6bf3/6d5f — likely */
    uint16_t event_id;      /* +0x28 pending event id (0 = none; set f000:08e3, cleared
                               f000:0904; fires message 0x43+id, rating -10) — likely */
    uint16_t event_timer;   /* +0x2A event countdown, set to 60 (f000:08e6), ticks down
                               at f000:08eb; fires at 0 — likely */
    uint16_t activity_count;/* +0x2C activity attempt counter (incremented f000:6741;
                               compared >=20/>=15 at f000:6b0d/6c4f; teacher slot holds
                               focused student no., f000:6736) — likely */
    uint16_t activity_result;/* +0x2E activity result: 1 = pending (f000:6747), 0 = match/ok
                               (f000:6808/158a), 2 = mismatch (f000:6801) — likely */
    uint16_t activity;      /* +0x30 current activity code, low byte (stored f000:6744,
                               compared to schedule f000:67a9, >=9 branch f000:6d59) — likely */
    uint16_t reserved_32;   /* +0x32 always 0 in every save seen; no code references — likely unused */
    uint16_t contest_points;/* +0x34 contest/exam points: +10 (f000:1586) / -10 (f000:1598),
                               set 80 at f000:6071 — likely */
    uint16_t round_score;   /* +0x36 round score = activity/2 - rng/4, min 0
                               (computed f000:153f-1554) — likely */
    uint16_t money;         /* +0x38 teacher only: money (f000:53c2; init 100; += wealth
                               on day 1 at f000:11ff) — confirmed */
    uint16_t intellect;     /* +0x3A teacher only: intellect (f000:5403; init 50) — confirmed */
    uint16_t wealth;        /* +0x3C teacher only: wealth, monthly income (f000:53dc/120d;
                               init 100) — confirmed */
    uint16_t persuasion;    /* +0x3E teacher only: persuasion (f000:53f6; init 50) — confirmed */
} SOT_PACKED sot_person_t; /* 0x40 bytes */

/* Whole live-state block 0x0000-0x056D; each slot is a copy of this. */
typedef struct {
    uint16_t checksum;      /* +0x000 check word: 1 + sum of bytes +0x002..+0x56E
                               (f000:188b; verified f000:4ae7) — confirmed */
    char     signature[10]; /* +0x002 "Graduation"; boot wipes SRAM if missing
                               (f000:1a56) — confirmed */
    sot_person_t people[6]; /* +0x00C teacher + five students — confirmed */
    sot_person_t before[6]; /* +0x18C copy at period start (f000:0638); panel shows
                               change vs current — confirmed */
    uint16_t record_table[6];/* +0x30C record offsets 0x000C,0x004C..0x014C
                               (f000:1904) — confirmed */
    uint8_t  day;           /* +0x318 day of month (init 8) — confirmed */
    uint8_t  month;         /* +0x319 month (init 4 = April) — confirmed */
    uint16_t weekday;       /* +0x31A 0 = Sunday (init 1; +1/day mod 7 f000:696d) — confirmed */
    uint8_t  event_today;   /* +0x31C school event code today, 0 = ordinary day
                               (calendar f000:1da7 via f000:0611) — confirmed */
    uint8_t  event_tomorrow;/* +0x31D event code tomorrow (f000:116c) — confirmed */
    uint8_t  event_after;   /* +0x31E event code day after tomorrow (f000:1180) — confirmed */
    uint8_t  cursor_index;  /* +0x31F menu cursor; reused as student loop index 1..5
                               (f000:696d/1536/6a1c) — confirmed */
    uint8_t  sel_student;   /* +0x320 selected student/event target 0..2 observed
                               (read with index at f000:0552/05ba/0c4e/0e75/0f28) — likely */
    uint8_t  unused_321[7]; /* +0x321 always 0 — likely unused */
    uint16_t day_step;      /* +0x328 schedule step counter (reset f000:0950,
                               incremented f000:05ef/060c) — likely */
    uint8_t  schedule[15];  /* +0x32A schedule codes being planned, 5 students x 3
                               (f000:0964; indexed via student_no f000:6793) — likely */
    uint16_t schedule_ptr;  /* +0x339 pointer into schedule 0x032A..0x0339
                               (f000:0967) — confirmed */
    uint8_t  schedule_confirmed[15]; /* +0x33B confirmed schedule copy
                               (f000:0999/09f1) — guessed */
    uint16_t music;         /* +0x34A music number for main screen
                               (f000:0506/162e -> f000:0391) — likely */
    uint8_t  rng_index;     /* +0x34C random position; +1 per frame and per draw
                               (f000:25a8/26f1, table f000:25da) — confirmed */
    uint16_t teacher_type;  /* +0x34D teacher type (1 = rich type; set f000:4d66,
                               shown on slot list f000:4a6c) — confirmed */
    uint16_t const_5;       /* +0x34F always 5 (set f000:02c6) — guessed */
    uint16_t const_4;       /* +0x351 always 4 (set f000:02c6) — guessed */
    uint8_t  student_marks[5];/* +0x353 per-student marks, cleared at run start
                               (f000:1215), copied to work mem (f000:11e3) — likely */
    uint8_t  flag_358;      /* +0x358 flag byte, always 0 observed (set f000:1269,
                               tested f000:09d2) — guessed */
    uint16_t scene;         /* +0x359 scene/mode number (stored f000:1635, !=3 branch
                               f000:46de; saved/restored f000:135d) — guessed */
    uint16_t play_number;   /* +0x35B playthrough number "N回目" (from 0x2593 at
                               new game f000:00a7; shown f000:4aa9) — confirmed */
    uint8_t  tail[0x211];   /* +0x35D rest of block; always 0 — confirmed */
} SOT_PACKED sot_slot_t; /* 0x56E bytes */

/* Full cartridge SRAM image (32 KiB). */
/* One on-disk slot entry: 0x56E used bytes + zero gap to the 0x800 stride. */
typedef struct {
    sot_slot_t data;
    uint8_t  gap[0x292];
} SOT_PACKED sot_entry_t; /* 0x800 bytes */

typedef struct {
    sot_slot_t live;        /* 0x0000 live state (lead word recomputed at save) */
    uint8_t  gap0[5];       /* 0x056E last checksum byte (always 0) + 4 gap bytes */
    sot_entry_t slots[4];   /* 0x0573 slot n at 0x0573 + n*0x800, ends 0x2573 */
    uint8_t  boot_flags;    /* 0x2573 work flags, reset every boot (f000:1a7b) */
    uint8_t  gallery[0x1F]; /* 0x2574 collection unlock flags, all games/slots
                               (set f000:40dc.., shown f000:3ab7..) — likely */
    uint16_t newgame_count; /* 0x2593 games started (f000:00a7; -> play_number) — confirmed */
    uint8_t  snd_scratch[12];/* 0x2595 6 words preserved across sound calls
                               (f000:82a9); always 0 in saves — likely */
    uint8_t  work[0x5A5F];  /* 0x25A1 working memory, not save data — likely */
} SOT_PACKED sot_sram_t;

#endif
