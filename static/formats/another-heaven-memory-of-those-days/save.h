/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Another Heaven - Memory of those Days, from the
 * JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Another Heaven - Memory of those Days
 * Medium: cartridge EEPROM, 16 Kbit = 2048 bytes, word-addressed.
 * The console internal EEPROM is unused (identical to power-on state).
 *
 * Layout:
 *   0x000  u16   format mark 0x1234
 *   0x002  u16   unused
 *   0x004  32 B  shared settings record ("SY" + sum16 + marks/time/choices/code)
 *   0x024  60 B  unused
 *   0x060  32 B  seen-story-file bits (shared by all slots)
 *   0x080  384 B seen-scene bits, 4 bytes per story file (shared by all slots)
 *   0x200  32 B  slot 1 (search note 1: "AH" + sum16 + position + screen state)
 *   0x400  32 B  slot 2 (same record)
 *   0x600  32 B  slot 3 (same record)
 *   rest   unused (zero)
 *
 * Checksum: each 32-byte record stores a 16-bit sum of its 16 little-endian
 * words with the check word itself counted as 0 (i.e. marker + words 2..15).
 * Writers: settings 4200:800d, slots 4200:7e77. Checkers: 4200:8093, 4200:7f0f.
 * Proven by recompute: settings 234/234 images OK, slots 11/11 OK, 0 bad.
 *
 * Confidence tags: confirmed (code + diff/screenshot), likely (code, no
 * observed variation), guessed/unknown.
 */
#ifndef ANOTHER_HEAVEN_SAVE_H
#define ANOTHER_HEAVEN_SAVE_H

#include <stdint.h>

#pragma pack(push, 1)   /* on-disk layout: no padding */

/* ---- shared settings record, EEPROM 0x004-0x023, RAM 0200-021f ---- */
typedef struct {
    uint8_t  magic[2];      /* "SY". confirmed: written 4200:800d, checked 4200:8093 */
    uint16_t check;         /* sum16 of the 16 words, this word as 0. confirmed */
    uint32_t story_marks;   /* 32 shared story marks, bit n-1 = mark n (mark 1 = LSB).
                             * Set/cleared by script cmd 0x31 (4200:450b), tested by
                             * cmds 0x32/0x33 (4200:455c/45b1) and 4200:7fc7 (mark 20).
                             * likely (always 0 in observed saves; mechanism read from code) */
    uint16_t play_minutes;  /* total play minutes, cap 5999 (99h59m). confirmed:
                             * ticked by 4200:8ce6, copied to slots, shown as 00hour10min */
    uint16_t play_frames;   /* frames toward next minute, 0-4500 (wraps past 0x1194),
                             * counted only while RAM 02ac==1. confirmed: 4200:8ce6 + diffs */
    uint8_t  menu_choice_a;  /* remembered cursor of options screen 4200:35ea (picture
                             * 0x514+n shown; restored by 4200:3455). likely, always 0 */
    uint8_t  menu_choice_b;  /* remembered 0-2 choice of options screen 4200:3876
                             * (mapped to music 0x0b-0x0d by 4200:3733). likely, always 0 */
    char     dial_code[15];  /* NUL-terminated code typed on the dial-pad screen
                             * (digits, '*', '#'; default "##"), entered via options
                             * menu 4200:3100 item 3 -> 4200:4800 -> 4200:53f1, stored
                             * by 4200:53f1 + settings save. likely (always default
                             * in observed saves; entry screen + charset decoded) */
    uint8_t  reserved[3];    /* 0x021-0x023: always 0, no code found using them. unknown */
} ah_sys_record; /* 32 bytes */

/* ---- save slot record, 32 bytes at 0x200/0x400/0x600, RAM 0222-0241 ---- */
typedef struct {
    uint8_t  magic[2];      /* "AH". confirmed: written 4200:7e77, checked 4200:7f0f */
    uint16_t check;         /* sum16 of the 16 words, this word as 0. confirmed */
    uint16_t minutes;       /* play_minutes copied at save time (RAM 0208->0226 by
                             * 4200:7e77); shown in the slot list. confirmed */
    uint16_t story_file;    /* story file number (1 = new game start; 0x5c/0x5d are
                             * other entries). confirmed: writers 4200:3a3a/3ade/
                             * 3b74/3c09/443c/60f0 + diffs */
    uint16_t scene;         /* scene inside the story file. confirmed: scene-jump
                             * script cmds + script reader 4200:3df2; matches seen bit */
    uint16_t script_pos;    /* read position inside the scene script. likely:
                             * 4200:3df2 fetches from table+022c, jumps reset to 0 */
    uint16_t resume_pos;    /* read position restored into script_pos after load
                             * (4200:1209, 4200:3c91). likely, 0 in observed saves */
    uint8_t  background;    /* background picture number. likely: set by script
                             * cmd 4200:4670, redrawn on load by 4200:3ce2 */
    uint8_t  pad_0f;        /* RAM 0231: no reader/writer in code. unknown (always 0) */
    uint8_t  portrait;      /* character picture (0xFF = none; <0x80 = shown).
                             * likely: set by 4200:41ec/468b, load draws 10000+n */
    uint8_t  picture2;      /* second picture (0xFF = none). likely: set by 4200:4620 */
    uint8_t  picture2_pos[2]; /* second picture position/params. likely: 4200:4620,
                             * passed to 4200:714b on load */
    uint8_t  text_speed;    /* 0 = fast, 1 = normal, 2 = slow. confirmed: live
                             * notebook 4200:1cae + slot diffs (1 vs 2) + screenshots */
    uint8_t  music;         /* music track playing (0 = none), restarted on load.
                             * likely: set by script cmd 4200:4403 */
    uint8_t  extra_flag;    /* RAM 0238: if nonzero at load, restore runs extra step
                             * 4200:86e1; cleared at every story start. likely
                             * (setter not found in disassembled code; always 0) */
    uint8_t  palette_toggle; /* RAM 0239: 2-state display toggle (reader 4200:6abc
                             * picks palette 0x3210/0x5320). Only writer is dead
                             * menu code 4200:1481 (no caller, 0 bytes executed);
                             * always 0 live. likely */
    uint8_t  window_mode;   /* text window mode (0/1, default 1). likely: script
                             * cmd 4200:4606 selects layout 4200:5972/5a92 */
    uint8_t  window_pos[2];  /* text window layout (default 0x19,0x0f). likely:
                             * copied to RAM 02a9/02aa on load */
    uint32_t slot_marks;    /* per-slot 32-bit mark bank (bit n-1 = mark n), tested
                             * by script cmds 0x2f/0x30 (4200:4465/44ba), cleared at
                             * new game. likely (setter not found; always 0) */
    uint8_t  pad_1f;        /* RAM 0241: no reader/writer in code. unknown (always 0) */
} ah_slot_record; /* 32 bytes */

typedef struct {
    uint16_t init_mark;     /* 0x000: 0x1234; missing -> full clear + reformat
                             * at power-on (4200:7cf0). confirmed */
    uint16_t unused_002;    /* 0x002: never written. confirmed */
    ah_sys_record sys;      /* 0x004-0x023 */
    uint8_t  unused_024[60]; /* 0x024-0x05f: never written. confirmed */
    uint8_t  seen_files[32]; /* 0x060-0x07f: bit n of byte n/8 = story file n seen
                             * (set 4200:818d, tested 4200:81c1 for contents page).
                             * confirmed: diff + code */
    uint8_t  seen_scenes[384]; /* 0x080-0x1ff: 4 bytes per story file; word at
                             * file*4 holds scenes 0-15 as bits (set 4200:8157,
                             * tested 4200:81e8). Scenes 16+ set bit (scene>>8)
                             * of the second word (code quirk). confirmed */
    uint8_t  unused_200gap[0]; /* (no gap: slots follow at 0x200) */
    ah_slot_record slot1;   /* 0x200-0x21f */
    uint8_t  unused_220[480]; /* 0x220-0x3ff. confirmed zero */
    ah_slot_record slot2;   /* 0x400-0x41f */
    uint8_t  unused_420[480]; /* 0x420-0x5ff. confirmed zero */
    ah_slot_record slot3;   /* 0x600-0x61f */
    uint8_t  unused_620[480]; /* 0x620-0x7ff. confirmed zero */
} ah_eeprom; /* 2048 bytes */

#pragma pack(pop)

#endif
