/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Pocket no Naka no Doraemon, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Pocket no Naka no Doraemon - cartridge EEPROM save layout.
 *
 * Medium: cartridge EEPROM, 16 Kbit = 2048 bytes, all little-endian.
 * The game keeps TWO copies of one 0x2C0-byte (704-byte, 352-word) block which
 * mirrors RAM 0x0ce6-0x0fa5 byte for byte (writer d000:9dfb, loader d000:68ef):
 *   copy A ("chapter" copy) at EEPROM 0x000-0x2BF (EEPROM word addr 0x000)
 *   copy B ("resume" copy)  at EEPROM 0x400-0x6BF (EEPROM word addr 0x200)
 * Bytes 0x2C0-0x3FF and 0x6C0-0x7FF are never written (always 0x00).
 * The console internal EEPROM (.ieep) is not used by this game.
 *
 * Protection: magic 01 02 03 04 at +0x00; at +0x04 a 16-bit sum of all 352
 * little-endian words of the copy, computed with the checksum word itself
 * counted as zero (writer d000:9dfb, checker d000:6938).
 *
 * Confidence: confirmed = code + save diffs agree; likely = one strong kind of
 * evidence; guessed = weak or single hint. Offsets below are within a copy;
 * add 0x000 (A) or 0x400 (B) for the EEPROM address, 0x0ce6 for the RAM mirror.
 */
#ifndef POCKET_DORAEMON_SAVE_H
#define POCKET_DORAEMON_SAVE_H

#include <stdint.h>

#define PD_SAVE_COPY_SIZE  0x2C0u
#define PD_SAVE_MAGIC0 0x01u
#define PD_SAVE_MAGIC1 0x02u
#define PD_SAVE_MAGIC2 0x03u
#define PD_SAVE_MAGIC3 0x04u
#define PD_EEPROM_COPY_A 0x000u
#define PD_EEPROM_COPY_B 0x400u
#define PD_RAM_MIRROR 0x0ce6u

typedef struct {
    uint8_t magic[4];            /* +0x00: signature 01 02 03 04; without it the
                                    copy is treated as empty. code d000:9e0e
                                    writes, d000:6938/d000:6a11 check. confirmed */
    uint16_t checksum;           /* +0x04: 16-bit word sum over the whole copy
                                    with this word counted as 0. recomputed OK
                                    on every complete copy examined. confirmed */
    uint8_t title_menu_flag;     /* +0x06: header flag; selects 3- vs 4-item
                                    title menu (d000:6a00, d000:58f0). 0 in all
                                    saves. likely */
    uint8_t current_scene;       /* +0x07: room/scene number, 0xFF = none; row
                                    into scene table f000:0e45 (f000:0bc0),
                                    re-shown on resume (d000:6730). seen
                                    FF/00/01/08. confirmed */
    uint8_t unk_08[2];           /* +0x08: unknown; first byte cleared at new
                                    game (f000:2729 writes 0x0cee). always 0.
                                    guessed */
    uint8_t birthday[4];         /* +0x0A: player birthday, one decimal digit
                                    per byte: month tens/units, day tens/units.
                                    default 09/24 (f000:2729); entry screen
                                    changed 09/24 -> 01/01; feeds star-sign
                                    table f000:3ebb. confirmed */
    uint8_t date_text[11];       /* +0x0E: fixed date-prompt text copied from
                                    ROM (d000:a85f, 15 bytes incl. the birthday
                                    slots above), game char codes, ends 0xFF;
                                    bytes match ROM exactly. not player data.
                                    confirmed */
    uint8_t unk_19;              /* +0x19: unknown, always 0. guessed */
    uint8_t chapter;             /* +0x1A: story chapter / script group; index
                                    into autosave rule table d000:9f74
                                    (d000:9f43); 0 at new game (f000:26c8);
                                    always 0 in observed saves. likely */
    uint8_t checkpoint;          /* +0x1B: checkpoint number in chapter, taken
                                    from the script at each checkpoint
                                    (f000:5c16 op f000:6d7d) which then saves
                                    copy B. increases through play. confirmed */
    uint8_t scene_resource;      /* +0x1C: live scene resource number
                                    (backdrop/music id); 0xFF at new game, seen
                                    15/36 later (diff); written by e000:0456.
                                    exact asset kind unproven. likely */
    uint8_t scene_resource_ckpt; /* +0x1D: copy of +0x1C taken at the last
                                    checkpoint (f000:7051); replayed on resume
                                    (d000:6730 -> d000:a060). likely */
    uint8_t scene_resource_c2;   /* +0x1E: second copy of +0x1C, taken by the
                                    checkpoint script op (f000:5c16). likely */
    uint8_t unk_1f[34];          /* +0x1F: unknown (0x22 bytes); bytes +0x21 and
                                    +0x31 both became 02 at one checkpoint,
                                    rest always 0. guessed */
    uint8_t saved_mode_main;     /* +0x41: saved game main mode (copy of RAM
                                    0x0770, f000:78b2); restored by f000:78bf.
                                    00 -> 02 in diffs. likely */
    uint8_t saved_mode_sub;      /* +0x42: saved game sub mode (copy of
                                    0x0771). 00 -> 01 in diffs. likely */
    uint8_t scene_resource_c3;   /* +0x43: third copy of +0x1C (d000:5d30,
                                    d000:9da0, f000:6eae). likely */
    uint8_t unk_44[21];          /* +0x44: unknown (0x15 bytes), always 0;
                                    +0x54 cleared at new game (f000:2729 writes
                                    0x0d3a) and at every checkpoint
                                    (f000:6d8a). guessed */
    uint8_t ret_chapter[3];      /* +0x59: return stack: chapter bytes of 3
                                    nested-script slots (f000:78cc push,
                                    f000:78e5 pop). likely */
    uint8_t ret_checkpoint[3];   /* +0x5C: return stack: checkpoint bytes;
                                    slot 0 tracks the live checkpoint with a
                                    one-save lag. likely */
    uint8_t script_state;        /* +0x5F: script run state (1/2/4); forced to
                                    2 when resuming from a checkpoint
                                    (d000:6730); always 2 in saves. likely */
    uint16_t script_off;         /* +0x60: story script offset ... } */
    uint16_t script_seg;         /* +0x62: ... and segment (always 0x4000):
                                    current script position; new game starts at
                                    f8:4000 (d000:59f8); offset advances at
                                    every checkpoint. confirmed */
    uint8_t script_callstack[29];/* +0x64: saved nested-script positions
                                    (0x1D bytes, 4 bytes each +); only +0x69/
                                    +0x6A ever changed. read by d000:9e9d.
                                    likely */
    uint8_t script_depth;        /* +0x81: call-stack depth; cleared on load
                                    (d000:6730); written by f000:5bf2. likely */
    uint8_t unk_82;              /* +0x82: unknown flag, alternates 0/1 between
                                    saves; compared against 3 by f000:3550.
                                    guessed */
    uint8_t unk_83[36];          /* +0x83: unknown (0x24 bytes), always 0;
                                    +0x83 is a mode flag set to 0/1/2 by
                                    several routines (d000:79de, d000:6ae0,
                                    f000:3550). guessed */
    uint8_t names[32][8];        /* +0xA7: 32 name slots of 8 game-char codes,
                                    0xFF ends/pads; all-FF at new game
                                    (f000:2729); only slot 0 ever filled (6
                                    codes at the name-entry step); read as
                                    0x0d8d+n*8 (d000:65be, f000:429c). char
                                    encoding not decoded. likely */
    uint8_t unk_1a7;             /* +0x1A7: unknown, always 0x00. guessed */
    uint8_t screen_layout;       /* +0x1A8: last screen layout id loaded
                                    (f000:7ed0); seen 0x27 then 0x26. likely */
    uint8_t unk_1a9;             /* +0x1A9: unknown, always 0. guessed */
    uint8_t action_active;       /* +0x1AA: Doraemon action flag: e000:0170
                                    runs the +0x1AD behaviour only when set;
                                    cleared at new game (f000:2729 writes
                                    0x0e90); 0 in all saves. likely */
    uint16_t action_param;       /* +0x1AB: value set with +0x1AD by a script
                                    command (f000:5c16); tracks +0x1AD in
                                    diffs (00/03/e8/19). guessed */
    uint16_t action_state;       /* +0x1AD: Doraemon behaviour state, index
                                    into jump table e000:01ae run each frame
                                    by e000:0170; seen 02/07/e9/19. likely */
    uint8_t action_sub;          /* +0x1AF: sub-state for +0x1AD (e000:1e33,
                                    e000:0471); 00/02. guessed */
    uint8_t unk_1b0[11];         /* +0x1B0: unknown (0xB bytes), always 0.
                                    guessed */
    uint8_t action_timer;        /* +0x1BB: action timer decayed by e000:0170;
                                    0 in all saves. likely */
    uint8_t unk_1bc;             /* +0x1BC: unknown, always 0. guessed */
    uint16_t meter_1;            /* +0x1BD: mood meter 1, 0-100; with meter 2
                                    decides the mood (a000:00e2 thresholds
                                    36/65/100); presets from table a000:0186
                                    (a000:0168). 0 -> 50 in diffs. confirmed */
    uint16_t meter_2;            /* +0x1BF: mood meter 2, 0-100, +5 per action
                                    capped at 100 (a000:00b6 via a000:0048).
                                    confirmed */
    uint8_t unk_1c1[3];          /* +0x1C1: unknown (3 bytes), always 0;
                                    +0x1C1 cleared on scene entry (d000:670d
                                    writes 0x0ea7): transient. guessed */
    uint8_t mood;                /* +0x1C4: Doraemon mood class 0-4 from the
                                    two meters (a000:00e2, unless lock 0x0cd2);
                                    recomputed at each checkpoint (f000:6df1).
                                    4 -> 0 in diffs. confirmed */
    uint8_t spr1_shown;          /* +0x1C5: character 1 shown flag at checkpoint
                                    (copy of live flag 0x0c93, f000:5c16) } */
    uint16_t spr1_x;             /* +0x1C6: char 1 X (from sprite table 0x0101) } */
    uint16_t spr1_y;             /* +0x1C8: char 1 Y (from 0x0103) } */
    uint8_t spr1_extra;          /* +0x1CA: char 1 extra byte (from 0x010b);
                                    restored on resume (d000:6730). likely */
    uint8_t spr2_shown;          /* +0x1CB: character 2 shown flag (copy of
                                    0x0c94) } */
    uint16_t spr2_x;             /* +0x1CC: char 2 X (from 0x0128) } */
    uint16_t spr2_y;             /* +0x1CE: char 2 Y (from 0x012a) } */
    uint8_t spr2_extra;          /* +0x1D0: char 2 extra byte (from 0x0132);
                                    all zero in every save. likely */
    uint8_t chapter_save_count;  /* +0x1D1: incremented by the chapter-save
                                    call d000:9dd5 right after it writes;
                                    reset at new game (d000:59f8); read by
                                    d000:6d4d; 0 in all saves. likely */
    uint8_t resume_snap_flag;    /* +0x1D2: resume flag: if 1, resume forces
                                    character-1 X to 0xb8 (d000:6730); 0 in all
                                    saves. likely */
    uint8_t unk_1d3[26];         /* +0x1D3: unknown (0x1A bytes), constant since
                                    new game (+0x1D3=01, +0x1D7/+0x1D8=23 23,
                                    +0x1E7=01, +0x1EC=4F). guessed */
    uint8_t unk_1ed[155];        /* +0x1ED: unknown (0x9B bytes), always 0.
                                    guessed */
    uint16_t ckpt_script_off;    /* +0x288: checkpoint script offset ... } */
    uint16_t ckpt_script_seg;    /* +0x28A: ... and segment (0x4000): script
                                    position of the last checkpoint
                                    (f000:7051); Continue from copy A restarts
                                    here (d000:6730); tracks +0x60. confirmed */
    uint8_t scene_transient[14]; /* +0x28C: transient scene state (0xE bytes),
                                    cleared on scene entry (d000:670d zeroes
                                    +0x28C and +0x28E..+0x293); +0x28E became
                                    01 once play began. likely */
    uint8_t text_buf_1[10];      /* +0x29A: short script text string, 0xFF ends
                                    it (empty = FF + zeros); FF at new game
                                    (f000:26c8); copied into messages by
                                    f000:3550. char codes not decoded. likely */
    uint8_t text_buf_2[10];      /* +0x2A4: second short script text string,
                                    same encoding/lifecycle. likely */
    uint8_t unk_2ae[4];          /* +0x2AE: unknown, always 0. guessed */
    uint8_t pend_jump_flag;      /* +0x2B2: pending-jump flag: while 1, button
                                    bit 0x200 makes the script jump to the
                                    saved position below then clears it
                                    (f000:8600); 0 in all saves. likely */
    uint16_t pend_jump_off;      /* +0x2B3: pending-jump script offset } */
    uint16_t pend_jump_seg;      /* +0x2B5: ... and segment (0x4000); stale
                                    value (e.g. 0f41:4000) left after firing.
                                    likely */
    uint8_t unk_2b7[9];          /* +0x2B7: unknown, always 0. guessed */
} pd_save_copy_t;

typedef struct {
    pd_save_copy_t copy_a;       /* EEPROM 0x000-0x2BF: chapter copy */
    uint8_t unused_a[0x140];     /* 0x2C0-0x3FF: never written */
    pd_save_copy_t copy_b;       /* EEPROM 0x400-0x6BF: resume copy */
    uint8_t unused_b[0x140];     /* 0x6C0-0x7FF: never written */
} pd_eeprom_t;

#endif
