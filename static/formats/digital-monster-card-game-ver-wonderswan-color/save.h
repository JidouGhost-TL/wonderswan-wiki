/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digital Monster Card Game, Ver. WonderSwan Color, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image: Digital Monster Card Game, Ver. WonderSwan Color.
 *
 * Medium: cartridge 93C86-type EEPROM, 2 KB, accessed a 16-bit word at a time
 * (little-endian in dumps) via ports C4/C6/C8. One file, no slots. Validity =
 * magic word 0x1452 at word 0 plus end marker 0x0710 at word 0x1a0. There is
 * NO checksum. The console's internal EEPROM is never touched by the game.
 *
 * Confidence scale: confirmed (code + diff/screen), likely (strong code or
 * diff evidence, one link of the chain inferred), guessed (weak evidence).
 */
#ifndef DMCG_SAVE_H
#define DMCG_SAVE_H

#include <stdint.h>

#define DMCG_SAVE_SIZE   2048
#define DMCG_MAGIC       0x1452u
#define DMCG_ENDMARK     0x0710u
#define DMCG_NCARDS      256
#define DMCG_NDECKS      8
#define DMCG_DECK_CARDS  30
#define DMCG_NOPPS       26

/* One 52-byte deck slot. RAM mirror: 0xD254 + 0x34*slot. confirmed */
typedef struct {
    uint8_t  pad0;              /* +0x00: always 0; never cleared or read. confirmed */
    uint8_t  state;             /* +0x01: 0 = empty, 2 = story battle deck. Code 8000:f337
                                   returns it; story picks state==2 (8000:7ebe). likely */
    uint16_t name_codes[10];    /* +0x02: deck name, game-internal 16-bit codes, zero-padded.
                                   Starter deck = 89 79 73 7e = Guilmon (profile screen
                                   shows Guilmon Deck). Full table unknown. likely */
    uint8_t  cards[30];         /* +0x16: 30 card numbers (same numbering as card_counts).
                                   starter-deck multiset == card_counts exactly. confirmed */
} dmcg_deck_t;                  /* 52 bytes; EEPROM word 0x93 + 0x1a*slot */

/* Whole story/record block, bytes 0x2d4-0x33f. RAM mirror 0xD40A-0xD475. */
typedef struct {
    uint8_t  story_started;     /* 0x2d4: 0 = play intro, 1 = continue+profile.
                                   8000:6e45/8000:aee3 branch on it; 0->1 diff at story
                                   start; blank-save boots to intro. confirmed */
    uint8_t  unk_0x2d5;         /* 0x2d5: always 0; read only by profile packer (8000:88fa),
                                   written only by link setter (8000:8c7c). guessed */
    uint16_t story_resume_point;/* 0x2d6: script resume = story_position+2 (story cmd 0x0f),
                                   restored by cmd 0x1c; changes every save. likely */
    uint8_t  wins_per_opp[26];  /* 0x2d8: per-opponent wins; summed for profile totals
                                   (8000:7073), drawn above losses (8000:7b9d), INC'd on
                                   battle_outcome==1 (8000:0ceb, saturating). likely */
    uint8_t  losses_per_opp[26];/* 0x2f2: per-opponent losses; same readers; INC'd on
                                   battle_outcome!=1 (8000:0d03, saturating). likely */
    uint8_t  opp_unlocked[24];  /* 0x30c: 1 = opponent available; [0] set entering story
                                   menu (8000:6d78), read by menu gate (8000:6c7e).
                                   Only [0]==1 observed. likely */
    uint8_t  story_event_pending;/* 0x324: one-shot set by story_begin (8000:7e50),
                                   consumed/cleared at 8000:82a4. 0 in all saves. likely */
    uint8_t  story_gate_flags[4];/* 0x325: ff ff fe fe once story runs (8000:7e50 et al);
                                   read by gates (8000:8320/82e1). likely */
    uint16_t story_position;    /* 0x329: story script cursor; INC/ADD by readers
                                   (8000:81b8/81c1); new value every save. confirmed */
    uint8_t  story_chapter;     /* 0x32b: chapter 0..4; set by 8000:79c9 branches,
                                   dispatched by 8000:7b62, drawn via 8000:768d. likely */
    uint16_t link_words[4];     /* 0x32c: always 0; link setter 8000:8c8a / reader 8000:8906
                                   only. guessed */
    uint8_t  story_selector;    /* 0x334: lookup(story_char)+1 at story_begin (8000:7e89);
                                   1 in story saves; opponent index at results. likely */
    uint8_t  unk_0x335[3];      /* 0x335: always 0; no code users found. guessed */
    uint8_t  story_mode_step;   /* 0x338: 2 = fresh story, 0 = continue, 1/0x63 = post-battle
                                   resets (8000:9e9f/8000:a9f2); save-and-battle dispatch
                                   (8000:9f08) branches on it. confirmed */
    uint8_t  battle_outcome_saved;/* 0x339: RAM D46D saved value; live flag: 1 -> wins table
                                   INC'd (8000:0cdd). 0 at every save seen. likely */
    uint8_t  battle_setup_a;    /* 0x33a: set by story cmds (1/3/4); values seen 3,4. guessed */
    uint8_t  battle_flag_0x33b; /* 0x33b: always 0; zeroed post-battle (8000:45ce). guessed */
    uint8_t  battle_setup_b;    /* 0x33c: set by story cmds (3/4) and give-card (=6);
                                   values seen 5,3. guessed */
    uint8_t  unk_0x33d[3];      /* 0x33d: always 0; loaded, no users. guessed */
} dmcg_story_t;                 /* 108 bytes; words 0x16a..0x19f via 8000:ec97 */

typedef struct {
    uint16_t magic;             /* 0x000: 0x1452. Missing -> game writes it, shows a screen,
                                   builds fresh file (c000:1c32/1d7b). confirmed */
    uint16_t stamp_lo;          /* 0x002: low word of 3-byte battle stamp (RAM 0xD130);
                                   compared+s stored by 8000:d8c0 block, saved on change.
                                   0 in all saves; exact game meaning open. likely */
    uint8_t  change_counter;    /* 0x004: low byte of word 2 (RAM 0xD133): ++ when the stamp
                                   changes (8000:d8cc/d8d2); read in profile draw
                                   (8000:7d0a) and link send (8000:8900). likely */
    uint8_t  stamp_hi;          /* 0x005: high byte of word 2 (RAM 0xD132): stamp 3rd byte.
                                   likely */
    uint8_t  card_found_flags[32];/* 0x006: bit n (LSB first) = card n ever owned; bit 0 never
                                   set (8000:f2b6 early-out). Gallery feed. confirmed */
    uint8_t  card_counts[256];  /* 0x026: copies owned per card, max 9 (8000:f21e); card 0
                                   unused. Fresh-file histogram == ROM table exactly;
                                   starter deck multiset == counts exactly. confirmed */
    dmcg_deck_t decks[8];       /* 0x126: 8 deck slots; slots 2-8 empty in all saves. */
    uint8_t  option_toggle;     /* 0x2c6: settings toggle (mirror of live D081, saved by
                                   8000:e179/ec74); checked at 8000:e0cb. 0 observed.
                                   Never reloaded into RAM (loader skips word 0x163). likely */
    uint8_t  unused_0x2c7;      /* 0x2c7: high byte of word 0x163, preserved on write. likely */
    uint16_t menu_work_list[6]; /* 0x2c8: six words, 0xFFFF = empty; first two became 1 at
                                   name-entry confirm; copied to work buffer by story
                                   cmd 0x20. guessed */
    dmcg_story_t story;         /* 0x2d4: story/record block. */
    uint16_t end_marker;        /* 0x340: 0x0710; cleared first, written last by new_save_file
                                   (8000:edff); mismatch -> corrupt-data screen (c000:1d4c).
                                   confirmed */
    uint8_t  unused[1206];      /* 0x342: no readers/writers; zero in all 185 saves. likely */
    uint16_t extra_words[4];    /* 0x7f8: checked by 9000:1b97 vs (nonzero,0x141,0x237,0x37);
                                   zero in all saves; in-game writers store 0. guessed */
} dmcg_save_t;                  /* 2048 bytes total */

#endif /* DMCG_SAVE_H */
