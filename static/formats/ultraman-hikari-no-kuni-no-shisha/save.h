/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Ultraman: Hikari no Kuni no Shisha, from the JidouGhost-TL ghidra-wonderswan research wiki. */

/* Save format: Ultraman - Hikari no Kuni no Shisha, WonderSwan.
 *
 * Medium: 32 KiB cartridge SRAM. Only 0x4062-0x413F holds saves; every other
 * SRAM byte is working memory (the game uses SRAM as extra RAM) and the
 * 2048-byte internal EEPROM is unused (all zero in boot and every state).
 *
 * Every block is stored twice back to back: copy A at the base address,
 * copy B at base + 4 + data length. Layout of one copy:
 *   +0  u16le check  (low = 8-bit sum, high = 8-bit XOR over the data bytes)
 *   +2  char magic[2] = "UM" (block counts as present only when this matches)
 *   +4  data bytes
 * On load the game checks magic + check per copy (e000:0f6d); if exactly one
 * copy is good it overwrites the bad one (e000:0f1b). At boot, settings and
 * story blocks with no good copy are reset to defaults (e000:0x1220).
 *
 * Confidence words below: confirmed = code + observed play data agree;
 * likely = code + one observed value or menu label; guessed = inferred.
 */
#ifndef ULTRAMAN_HIKARI_SAVE_H
#define ULTRAMAN_HIKARI_SAVE_H

#include <stdint.h>

/* ---- block copies (envelope) ---- */

#define UL_SAVE_MAGIC0 'U'
#define UL_SAVE_MAGIC1 'M'

/* Settings block copies at 0x4062 (A) and 0x4070 (B). Evidence: e000:0f93
 * writes both, e000:0f1b repairs; byte-identical in every save checked.
 * Confidence: confirmed. */
typedef struct {
    uint16_t check;   /* (xor8 << 8) | sum8 over data; e.g. 0x012d */
    char magic[2];    /* "UM" */
    uint8_t data[10]; /* struct ul_settings */
} ul_settings_copy;

/* Story block copies at 0x407E (A) and 0x40A3 (B), 33 data bytes.
 * Evidence: e000:0x10d3 saves, e000:0x10e8 loads; confirmed by diffing saves.
 * Confidence: confirmed. */
typedef struct {
    uint16_t check;   /* e.g. 0x0004 defaults, 0x0006 after a story save, 0x0305 Hard */
    char magic[2];    /* "UM" */
    uint8_t data[33]; /* struct ul_story */
} ul_story_copy;

/* Training slot copies: slot1 @0x40C8/0x40DC, slot2 @0x40F0/0x4104,
 * slot3 @0x4118/0x412C, 16 data bytes each. Evidence: slot table in
 * e000:0x1185/1154/11b9/11ed; slot 2 filled by playing. Slots 1/3 share the
 * same code path but were never filled in play. Confidence: confirmed
 * (layout), likely (slot1/3 contents mirror slot 2). */
typedef struct {
    uint16_t check;   /* e.g. 0x1519 in a filled slot 2 */
    char magic[2];    /* "UM" when the slot holds data, else 00 00 (NO DATA) */
    uint8_t data[16]; /* struct ul_train */
} ul_train_copy;

/* ---- decoded data ---- */

/* Play level option coding. Evidence: option menu shows these three rows
 * (the option menu shows kids, normal, hard); selecting Hard wrote 2 to 0x4082
 * (confirmed by diffing saves). Confidence: confirmed. */
enum ul_play_level {
    UL_LEVEL_KIDS = 0,   /* kids (easiest) */
    UL_LEVEL_NORMAL = 1, /* normal (default) */
    UL_LEVEL_HARD = 2    /* hard */
};

/* 10-byte button assignment table (settings data @0x4066).
 * Default is the identity 0..9 (e000:0x110d). The button setup menu
 * (e000:0x8a37) offers: punch<->kick swap of bytes 0-1 (xorb 1 at
 * e000:0x8b57), special<->move swap of bytes 2-5 with 6-9 (e000:0x8df2 /
 * 0x8e27), and save (e000:0x112a). Both swaps were played and saved
 * (confirmed by diffing saves) and the menu diagram updated to match.
 * Confidence: confirmed (swap behavior + group meaning); likely (which
 * physical buttons each byte drives; input mapping code not analyzed). */
typedef struct {
    /* Action on the upper-right button: 0 = punch, 1 = kick. Default 0. */
    uint8_t button_a_action;
    /* Action on the lower-right button: 0 = punch, 1 = kick. Default 1. */
    uint8_t button_b_action;
    /* Upper-left group, default 2,3,4,5 = special-move buttons. */
    uint8_t special_group[4];
    /* Lower-left group, default 6,7,8,9 = move buttons. */
    uint8_t move_group[4];
} ul_settings;

/* 33-byte story record (story data @0x4082, RAM mirror @0x4031).
 * Writers: game-over save e000:0x9379, ending record d000:0x7628,
 * option select e000:0xd6e1, defaults e000:0x1040. Reader: continue
 * e000:0x1408. Confidence: confirmed except where noted. */
typedef struct {
    /* Play level option, enum ul_play_level. Written by the option menu
     * (e000:0xd6e1 stores cursor-1) and saved at once; new games start at
     * this level (e000:0x13c8). Default 1. */
    uint8_t play_level;
    /* Play level of the saved run, restored on Continue (e000:0x1408). */
    uint8_t saved_run_level;
    /* Stage to continue from; 0 = no story save (Continue/Delete Data are
     * then hidden, e000:0xd418 case 0). New games start at stage 1. Stage
     * 14 is clamped to 13 plus cleared flags at save (e000:0x9379). */
    uint8_t continue_stage;
    /* 1 once the story has been finished. Set at the ending on any
     * level except Kids (d000:0x7656 checks level != 0), or by the
     * stage-14 clamp (e000:0x93a9). Never set in any save checked.
     * Confidence: likely. */
    uint8_t cleared;
    /* 15 flags, index = stage 0..14; 1 = stage reached/opened. Stages 0-1
     * start opened (e000:0x1040); flag[current stage] is set at the
     * game-over save when battle phase == 1 (e000:0x9386). Last byte also
     * set at clear on Hard (e000:0x93ae, d000:0x766c). */
    uint8_t stages_reached[15];
    /* 14 flags, index = stage 0..13; 1 = stage scene already shown, so the
     * scene is skipped on replay (set d000:0x7e73, read e000:0x6c1f: play
     * scene only when flag == 0). */
    uint8_t stage_events[14];
} ul_story;

/* Statistic order in the training record. Evidence: results screen lists
 * top to bottom PUNCH KICK DEFENCE SPECIAL ENERGY (shown on the results screen) and
 * the saved 3rd EXP value 20 matched the shown Defence EXP 20.
 * Confidence: confirmed. */
enum ul_stat {
    UL_STAT_PUNCH = 0,
    UL_STAT_KICK = 1,
    UL_STAT_DEFENCE = 2,
    UL_STAT_SPECIAL = 3,
    UL_STAT_ENERGY = 4,
    UL_STAT_COUNT = 5
};

/* 16-byte training record (slot data +0, RAM mirror @0x4052).
 * Saved by e000:0x1185 from the train-save menus (d000:0xdbfa, 0xd060);
 * initialized by e000:0x9c98 (char 0xFF = none, levels 1, exp 0).
 * Confidence: confirmed (slot 2 data), likely (char values beyond 0). */
typedef struct {
    /* Trained character: 0 = Ultraman (only value ever saved). */
    uint8_t character;
    /* Skill levels in enum ul_stat order; all start at 1. */
    uint8_t levels[UL_STAT_COUNT];
    /* Experience points in enum ul_stat order, u16le each. */
    uint16_t exp[UL_STAT_COUNT];
} ul_train;

#endif /* ULTRAMAN_HIKARI_SAVE_H */
