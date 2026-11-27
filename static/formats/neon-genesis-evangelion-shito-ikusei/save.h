/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Neon Genesis Evangelion - Shito Ikusei (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Neon Genesis Evangelion - Shito Ikusei (WonderSwan, Japan).
 *
 * Cartridge SRAM is 32 KiB. The game runs its live state in SRAM
 * 0x0000-0x5FFF; the persistent save is one 0x461-byte block stored TWICE:
 * copy A at SRAM 0x6000 and copy B at SRAM 0x6800. The live copy of the
 * block sits at SRAM 0x101E. Saving copies live -> A then live -> B
 * (4000:2918); loading uses the first copy whose check byte matches
 * (4000:284f/28c4). The console internal EEPROM is unused (all zeros).
 * All multi-byte values are little-endian u16.
 */
#ifndef SHITO_IKUSEI_SAVE_H
#define SHITO_IKUSEI_SAVE_H

#include <stdint.h>

#define SHITO_SAVE_LIVE_ADDR   0x101E  /* live copy in SRAM work area */
#define SHITO_SAVE_COPY_A_ADDR 0x6000  /* first stored copy */
#define SHITO_SAVE_COPY_B_ADDR 0x6800  /* backup copy */
#define SHITO_SAVE_LEN         0x461   /* block size incl. check byte */
#define SHITO_SAVE_CHECK_OFF   0x460   /* check byte offset in block */

/* One save block (0x461 bytes). Comment per field: meaning, encoding,
 * evidence (code address and/or diff), confidence. Packed: the block is an
 * exact byte image with an odd length. */
typedef struct __attribute__((packed)) {
    /* +0x00 save_kind: save type. 1 = normal (autosave after a scheduled
     * event at 4000:4507; save-and-quit YES at 4000:45c6), 4 = scene save
     * (resume_scene holds the scene; written at 4000:ab09), 5 = run-end
     * save (raising run over, game resets; 4000:2c2a/ee60). u16le.
     * Evidence: code 4000:2900/28f1/2909; diff: 1 in all 11 natural saves.
     * Confidence: confirmed (values); likely (meanings of 4/5). */
    uint16_t save_kind;
    /* +0x02 resume_scene: scene id to resume when save_kind == 4 (copied
     * from live scene id at SRAM 0x14a7); 0 otherwise. u16le.
     * Evidence: code 4000:28f7-28fa; diff: 0 in all saves. Likely. */
    uint16_t resume_scene;
    /* +0x04 clock_flags: bit0 clock running, bit1 minute elapsed, bit2 hour
     * elapsed, bit3 it is 9:00, bit4 it is 21:00, bit5 alarm hour reached.
     * Bits 1-2 are transient (cleared each frame at 4000:33cf tail), so
     * saves normally hold 0. bitflags16.
     * Evidence: code 4000:33cf-344a, 4000:3916-396e; diff: 0. Confirmed. */
    uint16_t clock_flags;
    /* +0x06 clock_speed: added to clock_subtick each frame (default 0x38);
     * picked from a ROM table by a menu choice (4000:da7d, index SRAM
     * 0x1661). u16le. Evidence: code 4000:2951/da7d/33db; diff: 0x38.
     * Likely. */
    uint16_t clock_speed;
    /* +0x08 clock_subtick: sub-second accumulator; wraps at 75 (subtract
     * 75, one tick) at 4000:33d8-33e7. u16le. Evidence: code + varies
     * across saves. Confirmed. */
    uint16_t clock_subtick;
    /* +0x0a clock_ticks: game-second counter: +1 per tick, i.e. elapsed
     * game seconds since 9:00 (delta between two real saves: 2443 = 40*60+43 exactly).
     * Bit3 blinks the clock colon (4000:3468). u16le.
     * Evidence: code 4000:33ec/3468; diff. Confirmed. */
    uint16_t clock_ticks;
    /* +0x0c clock_seconds 0-59. u16le. Code 4000:33f0-33fc; diff.
     * Confirmed. */
    uint16_t clock_seconds;
    /* +0x0e clock_minutes 0-59. u16le. Code 4000:3407-3413, display
     * 4000:3453; diff matches screenshots (44 at 09:44, 51 at 09:51,
     * 10/11/13 at 10:xx). Confirmed. */
    uint16_t clock_minutes;
    /* +0x10 clock_hours 0-23; the raising day runs 9:00-21:00. u16le.
     * Code 4000:341e-342a/345c/38f7; diff: 9 then 10, matches screen.
     * Confirmed. */
    uint16_t clock_hours;
    /* +0x12 clock_day: +1 at midnight (4000:3430); indexes the day's
     * scheduled-event table (4000:3972). u16le. Diff: 1. Confirmed. */
    uint16_t clock_day;
    /* +0x14 attr_words[6]: parameter block. New game sets
     * 2240/2440/FFFF/FFFF/FFFF/FFFF (4000:296c-2985). Copied as a group
     * into new record entries (words 1-6, 4000:ecb4), into a work struct
     * (4000:f002) and into the creature-display struct (4000:be3d); also
     * touched indexed via DI (4000:842f/a33b/a400/bfb3). Values look like
     * tile/attribute words. u16le x6. Diff: constant. Likely. */
    uint16_t attr_words[6];
    /* +0x20 event_select: scheduled-event/scene selector. Event dispatch
     * clamps it to 8..30 and jumps through table 4000:ee6d (4000:ee04);
     * two menus use it as cursor (ranges 0-24 at 4000:cece and 8-30 at
     * 4000:caed); the facility routine mirrors eval_result into it
     * (4000:47c4/484f, gated to 25-30); eval kinds 3-4 read it
     * (4000:3a33/3a7e). u16le. Diff: 0 in all saves. Likely. */
    uint16_t event_select;
    /* +0x22 growth_stage: creature growth-stage index; indexes per-stage
     * tables (decay 4000:37b3, checks 4000:37bd/3793/37a3, hourly
     * 4000:35f0/36a1/36db/3b5a/47f0). u16le. Diff: 0. Likely. */
    uint16_t growth_stage;
    /* +0x24 condition_flags: simulation bits: bit0 minute_count_180 filled
     * (4000:3723), bit2 timed random event (4000:3771), bit3 (4000:359d),
     * bit4 between 10:00-20:00 via a stage-gated hourly roll when meter_d
     * is empty (4000:36cf), bit6 (4000:3871/4297). bitflags16.
     * Diff: 0. Likely (bits), guessed (in-game meanings). */
    uint16_t condition_flags;
    /* +0x26 selected_item: index into item_table (+0x90); 0 in all saves.
     * u16le. Code 4000:4748/4781/478b/39c5/3a54; diff: 0. Likely. */
    uint16_t selected_item;
    /* +0x28 modifier_flags: meter modifiers: bit0 halves meter_d decay
     * (4000:36e6), bit1 freezes meter_c, bit4/bit6 freeze/boost meter_a,
     * bit5/bit7 freeze/boost meter_b (4000:34a5-3514); written at
     * 4000:3332/33c6. bitflags16. Diff: 0.
     * Confirmed (use), guessed (in-game meaning). */
    uint16_t modifier_flags;
    /* +0x2a meter_d: meter 0-0xA00. Decays every game minute by the
     * per-stage amount (25/min at stage 0, halved by modifier bit0;
     * 4000:36d5-3705); +0x200 per action (4000:384c). In-game name
     * unknown. u16le. Diff: 0/0x200/0x400/0x18/0/0x200/0x3ce across
     * saves; a real save verifies +0x200 and -25/min exactly.
     * Confirmed (mechanics), guessed (name). */
    uint16_t meter_d;
    /* +0x2c counter_2c: 0-15; -1 each hour (4000:373f), +1 mod 16 per
     * stats_gain call (4000:387f tail), also +1 at 4000:38f3. u16le.
     * Diff: 0. Likely. */
    uint16_t counter_2c;
    /* +0x2e random_2e: random 0-59 latched when condition bit2 fires
     * (4000:378f/387b, RNG 4000:0c1d). u16le. Diff: 0. Likely. */
    uint16_t random_2e;
    /* +0x30 action_count: +1 per action (4000:384f), -1 at 4000:3812;
     * while >2, minute_count_180 runs at +2/min. u16le.
     * Diff: 0,1,2,3,4 across saves. Likely. */
    uint16_t action_count;
    /* +0x32 minute_count_180: +1/min (+2 when action_count > 2) to 180,
     * then sets condition bit0 and restarts (4000:3719-372b). Equals
     * minutes since 9:00 while action_count <= 2. u16le. Diff tracks the
     * clock (40/41/44/51/70/71/75). Confirmed. */
    uint16_t minute_count_180;
    /* +0x34 minutes_meter_d_empty: +1/min while meter_d == 0, reset
     * otherwise (4000:368b-368f/36d5). u16le. Diff exact: 3 at 09:44,
     * 10 at 09:51, 29/30 at 10:10/10:11 (meter_d hit 0 at 09:41).
     * Confirmed. */
    uint16_t minutes_meter_d_empty;
    /* +0x36 stat_1: stat 0-400; each stats_gain call adds the gain to all
     * three stats, doubled for the one selected by growth_type
     * (stat_1 when type == 1; 4000:387f-38a3). In-game name unknown.
     * u16le. Diff: 0. Likely. */
    uint16_t stat_1;
    /* +0x38 stat_2: as stat_1, doubled when growth_type == 3
     * (4000:38a6-38c6). u16le. Diff: 0. Likely. */
    uint16_t stat_2;
    /* +0x3a stat_3: as stat_1, doubled when growth_type == 2
     * (4000:38c9-38e9). u16le. Diff: 0. Likely. */
    uint16_t stat_3;
    /* +0x3c meter_a: meter 0-25600 (starts 12800), changed every game
     * minute 9:00-21:00 by a rate from ROM table 4000:3563/3569 picked
     * by mode_a (-21/min at mode 2; 4000:34c6-34ff). In-game name
     * unknown. u16le. Diff: 0x3200 -> 0x2c03 decay. Confirmed
     * (mechanics), guessed (name). */
    uint16_t meter_a;
    /* +0x3e meter_b: as meter_a, tables 4000:356f/3575, mode_b
     * (4000:3502-353d); equals meter_a in all saves (same mode/table).
     * u16le. Confirmed (mechanics), guessed (name). */
    uint16_t meter_b;
    /* +0x40 meter_c: meter 0-25600 (starts 0), +42 every game minute
     * unless frozen (4000:34a2-34c3); +0xA00 (4000:3854) and -0x1400
     * (4000:3816) by actions. In-game name unknown. u16le. Diff exact:
     * +42/min verified over 1/2/3/7/19-minute spans. Confirmed
     * (mechanics), guessed (name). */
    uint16_t meter_c;
    /* +0x42 mode_a: rate selector 0-2 for meter_a (default 2;
     * 4000:29c7/34c6). u16le. Diff: 2. Likely. */
    uint16_t mode_a;
    /* +0x44 mode_b: rate selector 0-2 for meter_b (default 2;
     * 4000:29cc/3502). u16le. Diff: 2. Likely. */
    uint16_t mode_b;
    /* +0x46 hourly_totals[3]: each hour adds the high byte of meter_a,
     * meter_b, meter_c (4000:3549-355e); consumed by eval kinds 2/4
     * (4000:39c5/3a54). u16le x3. Diff: 0 until the 10:10 save, then
     * 0x2d/0x2d/0x09 (high bytes of the meters). Confirmed. */
    uint16_t hourly_totals[3];
    /* +0x4c eval_kind: which evaluation produced eval_result: 1 = fixed
     * (4000:39b8), 2 = from hourly totals of meters A+B (4000:39c5),
     * 3 = from event_select (4000:3a33), 4 = 2-D classification of
     * hourly totals against ROM tables 4000:3aea/3af4/3afe picked by
     * event_select (4000:3a54), 5 = keep (4000:3b2c). u16le.
     * Diff: 0 (no evaluation reached in these saves). Likely. */
    uint16_t eval_kind;
    /* +0x4e eval_result: evaluation outcome: small ids (kinds 1-3: 1-7;
     * kind 4: ROM table values 8-30, scene/event ids). Compared against
     * event_select by the facility routine (4000:4795/482a, gated to
     * 25-30). u16le. Diff: 0. Likely. */
    uint16_t eval_result;
    /* +0x50 flags_50[8]: bit flags via helpers 4000:7cc1/7cd5/7d10.
     * Diff: 0. Likely. */
    uint8_t flags_50[8];
    /* +0x58 entry_states[56]: one byte per entry: 0 = untouched, 1 = set
     * by a script opcode (4000:7fd3), 2 (4000:3342/7ff6 paths), 0xFF =
     * cleared (4000:7ff6); tested at 4000:3301/333b/7f98/8020. Diff: 0.
     * Likely. */
    uint8_t entry_states[56];
    /* +0x90 item_table[48]: indexed by selected_item; first byte 0x84 at
     * new game (4000:2a4c), top bit set on use (4000:4781-478b),
     * managed at 4000:7da5-7e3f. Diff: byte0 0x84, rest 0. Likely. */
    uint8_t item_table[48];
    /* +0xc0 entry_rolls[12]: per-entry rolled values (indexed by entity
     * slot at 4000:8fc6/9002): 0 = unrolled; rolled once from RNG
     * (4000:0c1d) against a ROM table, then kept. Cleared/filled at
     * 4000:3329/33bd/8012. Diff: 0. Likely. */
    uint8_t entry_rolls[12];
    /* +0xcc event_flags_cc: start of a byte-indexed bit-flag area for
     * the flag helper 4000:7c1a (set 4000:7c37, clear 4000:7c4e, test
     * 4000:7c65; users 4000:331e/3358). u16le (low word). Diff: 0.
     * Likely. */
    uint16_t event_flags_cc;
    /* +0xce growth_type: 1/2/3 (3 at new game, 4000:2a61); selects which
     * stat gains double (4000:387f) and branches item code
     * (4000:7d2d/7d4a). u16le. Diff: 3. Likely. */
    uint16_t growth_type;
    /* +0xd0 script_select[2]: script-selected entry (id + sub-index):
     * set from the event-script stream by a script opcode (4000:7fce/
     * 7fdc; also marks entry_states), tested by a branch opcode
     * (4000:7f86-7fad; mismatch hangs at 4000:7feb), reset to (0xFF,0)
     * at 4000:3310/3316/7ffb/8025. u16le x2. Diff: 0xFF,0. Likely. */
    uint16_t script_select[2];
    /* +0xd4 seen_flags[4]: bit flags set by scheduled-event code
     * (4000:ee5c) after testing (4000:ee31/80e1). Diff: 0. Likely. */
    uint8_t seen_flags[4];
    /* +0xd8 script_counter: event-script counter: compared (4000:80fc),
     * set from the script stream (4000:8277) and +1 after a scene call
     * (4000:f4fe). u16le. Diff: 0. Likely. */
    uint16_t script_counter;
    /* +0xda ending_counter: +1 per new scheduled event (4000:ee37-ee3b);
     * at 23 the run ends (4000:ee3e+) and a type-5 save resets the game
     * (4000:ee60/2c2a); also settable from scripts (4000:8285) and read
     * at 4000:8117. u16le. Diff: 0. Likely. */
    uint16_t ending_counter;
    /* +0xdc run_count: raising runs started: +1 at New Game (4000:2d93),
     * adjusted around the type-5 reset save (4000:2dae/2c26). u16le.
     * Diff: 1. Likely. */
    uint16_t run_count;
    /* +0xde records[32][14]: 32 record slots of 14 words (28 bytes).
     * Word 0 = entry id, 0 = free slot: the loader builds pointer
     * tables over non-empty slots (4000:e7cb, title menu state 2 vs 1
     * at 4000:2871) and insertion scans for the first free slot
     * (4000:edb7); new entries are copied (14 words) from the staging
     * buffer at SRAM 0x15df (4000:edf2), staged at 4000:eca0 as:
     * w0 id, w1-w6 attr_words copy, w7-w9 stat levels (stat/50, 0-8),
     * w10 min(stat1,stat2,stat3)/50 clamped 1-8, w11+ more stat-derived
     * values. u16le x14 x32. Diff: all zero in every save (no entry
     * recorded yet). Likely (structure), guessed (payload semantics). */
    uint16_t records[32][14];
    /* +0x45e save_counter: snapshot of the per-frame system counter
     * (SS:0x042a, +1 each frame at 4000:0276) taken at save time
     * (4000:2918-291c); grows with every save (re-save of identical
     * state bumps only this + check). u16le. Diff: strictly rising
     * 0x21b6..0x4d72. Confirmed. */
    uint16_t save_counter;
    /* +0x460 check: XOR of bytes +0x000..+0x45F, XOR 0x04 (4000:2a8c);
     * verified on mismatch at 4000:2855/2861 (probe) and 4000:28ca/
     * 28d6 (load). Recomputed and proven on all 97 valid save images
     * (11 distinct blocks). u8. Confirmed. */
    uint8_t check;
} shito_save_block_t;

_Static_assert(sizeof(shito_save_block_t) == 0x461, "save block size");

#endif
