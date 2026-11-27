/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Dokodemo Hamster, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Dokodemo Hamster - cartridge SRAM save image (32 KiB, 1 slot).
 * Evidence key: code addresses are CS:IP in segment 8000.
 * Confidence: CONFIRMED / LIKELY / GUESSED per field.
 */
#ifndef DOKODEMO_HAMSTER_SAVE_H
#define DOKODEMO_HAMSTER_SAVE_H

#include <stdint.h>

#pragma pack(push, 1)   /* on-disk layout: no padding */

#define HAM_SAVE_SIZE   0x8000
#define HAM_WORD_MAX    80
#define HAM_TRICKS      20
#define HAM_MAILBOX     6
#define HAM_QUEUE_SAVED 7   /* queue slot 7 (RAM 0305) is never saved */

/* Game kana byte: 0x01-0x50 hiragana in Unicode order (U+3040+code),
 * 0x51 = NN, 0x52 = WO, 0xFE = end/pad. >=0x53: katakana/symbols, unmapped. */

/* One known word. CONFIRMED: written by 8000:43C9 (presets) / 8000:42DE
 * (taught); diffs new-game (54 records) and teach-word (+1 record). */
typedef struct {
    uint8_t  text[6];    /* word, FE-padded. CONFIRMED */
    uint16_t meaning;    /* bits 15-10 group, 9-0 number. CONFIRMED */
    uint8_t  pad[2];     /* always 0 (cleared by 8000:1C68). CONFIRMED */
} ham_word_t;

/* One mailbox letter (15 bytes). Newest first; only slots < mailbox_count
 * are current, the rest are stale. Insert 8000:09DE, remove 8000:0897. */
typedef struct {
    uint16_t letter_id;  /* which letter text. LIKELY */
    uint8_t  name[6];    /* hamster name copied at arrival (8000:0A65). CONFIRMED */
    uint8_t  pad[6];     /* never written, always 0. CONFIRMED */
    uint8_t  arrival_bcd_hour; /* BCD hour of delivery (8000:053D/0567 clock read). LIKELY */
} ham_letter_t;

/* RAM 0100-016E image: hamster state, clock, names, tricks. */
typedef struct {
    uint8_t  unk_0100;          /* 0 in all saves. GUESSED */
    uint8_t  fullness;          /* 0-127, 45 new; -2/game-min (8000:56CC). CONFIRMED */
    uint8_t  happiness;         /* 0-127, 64 new; +3 petted (8000:2C5C). CONFIRMED */
    uint8_t  unk_0103;          /* 30 (0x1E) new and in saves; read 8000:5891/4BE3. GUESSED */
    uint8_t  timer_0104;        /* -1/game-min (8000:56CC); ROM-table-indexed use. GUESSED */
    uint8_t  timer_0105;        /* -2/game-min (8000:56CC). GUESSED */
    uint8_t  unk_0106[4];       /* 0 in all saves; 0106/0107 read once. GUESSED */
    uint8_t  room_dirt;         /* +3/game-min, cleaning lowers; picture=dirt/26 (8000:6250). CONFIRMED */
    uint8_t  tendencies[4];     /* action scores; +ROM 8000:716A (8000:1D1C), max 127. LIKELY */
    uint8_t  flags_010f;        /* low 3 bits: 1-based top tendency (8000:1D3E, day 20);
                                   top 2 bits: illness check enable (8000:5376). LIKELY */
    uint8_t  unk_0110[5];       /* no code access found; 0 in saves. GUESSED */
    uint16_t list_count_0115;   /* scrolling-list length (8000:270B/6C3A); 1 new, 2 seen. GUESSED */
    uint16_t clock_ticks;       /* 16 ticks/game-min, 0x5A00/day (8000:51DE/53D5). CONFIRMED */
    uint8_t  day;               /* 1 new, +1 at midnight; on save/status screens. CONFIRMED */
    uint8_t  stress;            /* illness risk; raised by hunger/dirt/sadness (8000:56CC). LIKELY */
    uint16_t event_timer;       /* countdown to timed event (8000:5310). LIKELY */
    uint8_t  name_2[6];         /* taught name, meaning group 0x15 (8000:4374). LIKELY */
    uint8_t  hamster_name[6];   /* taught name, group 0x16; on screens, in letters. CONFIRMED */
    uint8_t  tricks_learned[HAM_TRICKS];  /* >=1 = learned; counted (8000:6C61). CONFIRMED */
    uint8_t  trick_progress[HAM_TRICKS];  /* training values, 0x1E new (8000:03CB/1D68). LIKELY */
    uint8_t  seen_letters[17];  /* bitmask: letter ids 0x296-0x31B seen (8000:09B0). CONFIRMED */
    uint8_t  transient_0162[13];/* anim/UI state (0165/0166/0167+); 0 at save time. LIKELY */
} ham_block_a_t; /* 111 bytes (0x6F) */

/* RAM 0299-0304 image: mailbox and letter queue. */
typedef struct {
    ham_letter_t mailbox[HAM_MAILBOX]; /* 90 bytes. LIKELY/CONFIRMED per field */
    uint16_t mail_total;    /* letters delivered ever; on save screen (8000:4A4C). CONFIRMED */
    uint8_t  mailbox_count;  /* letters in mailbox, max 6 (8000:09DE/0897). LIKELY */
    uint8_t  mail_pending;   /* queued letters waiting, max 8 (8000:417F/4423). CONFIRMED */
    uint16_t mail_queue[HAM_QUEUE_SAVED]; /* newest first; only slots < pending valid. CONFIRMED */
} ham_block_b_t; /* 108 bytes (0x6C) */

typedef struct {
    ham_word_t   words[HAM_WORD_MAX]; /* 0x000-0x31F, live in SRAM. CONFIRMED */
    uint8_t      marker[5];           /* 0x320: 2F 40 19 1F F7 from ROM 8000:7043. CONFIRMED */
    uint8_t      word_count;          /* 0x321+4: records used, 54 new, cap 100. CONFIRMED */
    ham_block_a_t a;                  /* 0x326-0x394, from RAM 0100 (8000:1C97). */
    ham_block_b_t b;                  /* 0x395-0x400, from RAM 0299 (8000:1C97). */
    uint8_t      load_overrun[2];     /* 0x401: never written; loader reads into queue slot 7. CONFIRMED */
    uint8_t      unused[0x7BFD];      /* 0x403+: always 0. CONFIRMED */
} ham_save_t; /* 0x8000 bytes */

#pragma pack(pop)

#endif
