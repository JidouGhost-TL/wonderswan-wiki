/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Nihon Pro Mahjong Renmei Kounin - Tetsuman (WonderSwan, Japan, Rev 2), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Nihon Pro Mahjong Renmei Kounin - Tetsuman (WS, Rev 2).
 * Cartridge SRAM is 32 KiB; the game also runs its data segment, stack and
 * screen buffers out of it, so only a small part is save data: two
 * alternating 0x1D4-byte record copies plus a triple newest-copy index.
 * A live working copy at 0x1E94 is the source of every save and the target
 * of every load. The console internal EEPROM is not used.
 */
#ifndef TETSUMAN_SAVE_H
#define TETSUMAN_SAVE_H

#include <stddef.h>
#include <stdint.h>

#define TETSUMAN_SRAM_SIZE  0x8000u  /* 32 KiB cartridge SRAM image */
#define TETSUMAN_REC_LEN    0x1D4u   /* save record length in bytes */
#define TETSUMAN_REC_WORDS  0xEAu    /* record length in u16 words */
#define TETSUMAN_COPY_A     0x0010u  /* record slot A */
#define TETSUMAN_COPY_B     0x01E4u  /* record slot B (= A + REC_LEN) */
#define TETSUMAN_WORK_REC   0x1E94u  /* live working record */
#define TETSUMAN_INDEX      0x0410u  /* newest index, u16 x3 at +0/+2/+4 */
#define TETSUMAN_MAGIC      0x5200u  /* record marker at rec+0x1D0 */

/* Newest-copy index values. */
#define TETSUMAN_IDX_NONE 0u  /* no save */
#define TETSUMAN_IDX_B    1u  /* copy B is newest */
#define TETSUMAN_IDX_A    2u  /* copy A is newest */

/* Checksum: word at rec+0x1D2 = -(sum of all other u16LE words), so the whole
 * record sums to 0 mod 0x10000. Computed by save_record 4800:1d51, checked by
 * load_record 4800:1cbb (which also requires the working copy to sum to 0). */
static inline uint16_t tetsuman_checksum(const uint8_t *rec)
{
    uint32_t sum = 0;
    size_t i;
    for (i = 0; i < TETSUMAN_REC_WORDS; i++) {
        if (i == 0xE9u) continue;   /* skip the checksum word itself */
        sum += (uint16_t)(rec[i * 2] | ((uint16_t)rec[i * 2 + 1] << 8));
    }
    return (uint16_t)(0u - (sum & 0xFFFFu));
}

/* Whole-record word sum; a stored record is intact iff this is 0. */
static inline uint16_t tetsuman_wordsum(const uint8_t *rec)
{
    uint32_t sum = 0;
    size_t i;
    for (i = 0; i < TETSUMAN_REC_WORDS; i++)
        sum += (uint16_t)(rec[i * 2] | ((uint16_t)rec[i * 2 + 1] << 8));
    return (uint16_t)(sum & 0xFFFFu);
}

/* One save record (offsets relative to record start; copy A lives at file
 * offset 0x0010, copy B at 0x01E4, working copy at 0x1E94).
 * Confidence: confirmed = code + played-diff/screen; likely = strong code
 * evidence, value never seen changed; guessed = site known, meaning unclear.
 */
typedef struct __attribute__((packed)) {
    /* +0x00 player_name[8]: player name in game char codes (hiragana 0x90..
     * etc.; 0x01 = space, 0x00 = unused). Written by name entry 4800:1f07
     * from ROM tables (hiragana 0xE0350, katakana 0xE03C8, alnum 0xE0440).
     * Evidence: code + typed name in played saves + main-menu display.
     * Confidence: confirmed. */
    uint8_t player_name[8];
    /* +0x08 player_gender: 0 = male, 1 = female; picks player portrait
     * (portrait loader 4800:7c49). Written by 4800:1de6 from menu cursor.
     * Evidence: code + value 0 in played saves (1 never chosen). confirmed. */
    uint8_t player_gender;
    /* +0x09 menu_flags: bit i (1<<menu cursor) OR-ed after confirming item i
     * of a 4-item master-match menu (4800:31ab: test 4800:31fc, set 4800:347e).
     * Always 0 in played saves (master match never reached that menu).
     * Confidence: guessed. */
    uint8_t menu_flags;
    /* +0x0A opt_bgm: BGM 1 = on, 0 = off. +0x0B opt_alarm: 3 = auto, 1 = on,
     * 0 = off, cycles 3->1->0->3. +0x0C opt_tsumo: 1 = auto, 0 = manual.
     * +0x0D opt_after_riichi: 0 = manual, 1 = auto. +0x0E opt_warning: 3/1/0
     * like alarm. +0x0F opt_key_layout: key layout 0..3 (sub-screen).
     * Written by settings menu 4800:62ef, saved after every change.
     * Evidence: code + played diffs for BGM/alarm/tsumo/after-riichi/warning
     * (each flipped by playing the settings screen) + screen labels; key
     * layout sub-screen seen, only value 0 played. Confidence: confirmed,
     * except opt_key_layout likely (values 1..3 unplayed) and alarm/warning
     * value 0 unplayed. */
    uint8_t opt_bgm;
    uint8_t opt_alarm;
    uint8_t opt_tsumo;
    uint8_t opt_after_riichi;
    uint8_t opt_warning;
    uint8_t opt_key_layout;
    /* +0x10 rules[16]: rule settings, index = column*8+line on the rules
     * screen (4800:772d): 0 open-tanyao, 1 ura-dora, 2 kan-dora, 3 kan-ura,
     * 4 double-ron, 5 ippatsu, 6 ippatsu-loss, 7 two-han minimum, 8 no-ten
     * penalty, 9 tsumo-pinfu, 10 seven-pairs fu, 11 open-pinfu fu,
     * 12 ryanpeikou han, 13 consecutive-triplets, 14 placement bonus (0..3),
     * 15 starting points (0..3); others are 0/1 toggles. Defaults from ROM
     * 0x581A4 via 4800:73fb. Only the new-game rules screen writes the saved
     * copy; free-match rules edit a stack buffer (match-local).
     * Evidence: code + default-rules screen + played save with rule 0 off +
     * played free-match toggle of rule 8. rule_00/rule_08 confirmed, rest
     * likely (non-default values unplayed). */
    uint8_t rules[16];
    /* +0x20 suspend_table[28]: master-match table snapshot (round/hand
     * counters; four scores in units of 100 at +0x14), copied from live
     * table state 0x3278 by the writer when match mode < 6, restored by
     * 4800:1b88. All zero in played saves (free match only). likely. */
    uint8_t suspend_table[28];
    /* +0x3C suspend_context[74]: master-match progress snapshot, copied from
     * 0x1E48 by the writer (mode < 6), restored by 4800:1b96. Byte 0 is the
     * progress state (0 none, 1 run, 4 game under way, 8 decided). Zero in
     * played saves. likely. */
    uint8_t suspend_context[74];
    /* +0x86 suspend_hand[256]: packed hand snapshot for resume: 4 setup bytes,
     * 136-byte wall order, 1 packed byte, 115 packed move-log bytes. Packed
     * by 5000:3aa6 when progress state is 4. Zero in played saves. The
     * unpack side was not traced. likely. */
    uint8_t suspend_hand[256];
    /* +0x186 mm_opponents[4]: seat opponents saved/restored by 4800:1bcf /
     * 4800:1bea for resume. Zero in played saves. likely. */
    uint8_t mm_opponents[4];
    /* +0x18A mm_tickets_at_start: ticket count copied on entering a
     * master-match run (4800:1bae). Zero in played saves. likely. */
    uint8_t mm_tickets_at_start;
    /* +0x18B tickets: tickets 0..99, shown on main menu (4800:3282 / 4800:1779),
     * reset at league entry, earned per result/hand, capped at 99
     * (4800:443c, 4800:6ce2). Evidence: code + main menu shows 0 = byte 0.
     * confirmed. */
    uint8_t tickets;
    /* +0x18C master_titles: final-match wins 0..99 (INC + cap 99 at
     * 4800:4693; shown on main menu 4800:1779). Zero in played saves. likely. */
    uint8_t master_titles;
    /* +0x18D leagues_cleared: bit per cleared league, 0x0F = all four
     * (set 4800:4626, tested 4800:4633/4800:1779). Zero in played saves.
     * likely. */
    uint8_t leagues_cleared;
    /* +0x18E mm_flags2: master-match bit flags (read 4800:3873, OR 4800:39e5).
     * Meaning unclear; zero in played saves. guessed. */
    uint8_t mm_flags2;
    /* +0x18F mm_per_entry[4]: per-entry bytes (indexed write 4800:39f2, read
     * 4800:371a). Meaning unclear; zero in played saves. guessed. */
    uint8_t mm_per_entry[4];
    /* +0x193 mm_stage: resume stage (0..3 leagues, 4 final; main menu branches
     * on <5). Saved/restored by 4800:1bbd/4800:1bdb. Zero in played saves.
     * likely. */
    uint8_t mm_stage;
    /* +0x194 mm_state_a: set to 4 by result flow (4800:467a/4800:4785).
     * Meaning unclear; zero in played saves. guessed. */
    uint8_t mm_state_a;
    /* +0x195 mm_state_b: set to 3 then counted down while rotating beaten
     * opponents (4800:4779/4800:47d9). Exact meaning unclear; zero in played
     * saves. guessed. */
    uint8_t mm_state_b;
    /* +0x196 opponent_order[6]: upcoming pro opponents; shuffled 4..9 at new
     * game (4800:1c83), reset to 0..3 for the final, rotated as stages
     * complete (4800:443c). Evidence: code + two distinct shuffles in played
     * saves. confirmed. */
    uint8_t opponent_order[6];
    /* +0x19C player_rating u16LE: strength 40..100, default 70 (4800:1c47),
     * adjusted after master games (4800:44d1), given to seats at game start
     * (4800:3b3b). Only 70 in played saves. likely. */
    uint16_t player_rating;
    /* +0x19E league_tries[4]: per-league challenge counts before first title
     * (4800:45f9), shown as 挑戦 on records page 2 (4800:2316). Zero in played
     * saves. confirmed (label + code; nonzero values unplayed). */
    uint8_t league_tries[4];
    /* +0x1A2 league_clear_games[4] u16LE: games-played snapshot when each
     * league was cleared (4800:4611), shown on records page 2 once the league
     * bit is set. Zero in played saves. likely. */
    uint16_t league_clear_games[4];
    /* +0x1AA mm_games u16LE: master-match games completed (INC 4800:456a;
     * rating-formula input with stat_games). Zero in played saves. likely. */
    uint16_t mm_games;
    /* +0x1AC stat_games u16LE: games played (半荘回数, +1 at 4800:3c14).
     * +0x1AE stat_points_total s32LE: score sum (半荘平均 base, 4800:3c1c).
     * +0x1B2 stat_riichi u16LE: riichi hands (立直率 base, 4800:3a16).
     * +0x1B4 stat_called u16LE: open hands (副露率 base, 4800:3a28).
     * +0x1B6 stat_hands u16LE: hands played (+1/hand 4800:3ab6; rate divisor).
     * +0x1B8 stat_places[4] u16LE: 1st/2nd/3rd/4th finishes (4800:3c10).
     * +0x1C0 stat_wins u16LE: player wins (和了率 base, 4800:3a61).
     * +0x1C2 stat_deal_ins u16LE: deal-ins (放銃率 base, 4800:3a8e).
     * +0x1C4 stat_win_points u32LE: points won (平均和了点 base, 4800:3a76).
     * +0x1C8 stat_deal_in_points u32LE: points paid (平均放銃点, 4800:3aa7).
     * +0x1CC stat_best_top_streak: longest 1st-place run (連続トップ).
     * +0x1CD stat_best_no_last_streak: longest no-last run (連続ラスなし).
     * +0x1CE stat_top_streak: current 1st-place run. +0x1CF stat_no_last_streak.
     * Evidence: writer code 4800:3a0d/4800:3bfa + records-screen labels
     * 4800:2316 (all labels seen; all values 0 in played saves). Labels
     * confirmed; stat_hands/current streaks (no on-screen label) likely. */
    uint16_t stat_games;
    int32_t stat_points_total;
    uint16_t stat_riichi;
    uint16_t stat_called;
    uint16_t stat_hands;
    uint16_t stat_places[4];
    uint16_t stat_wins;
    uint16_t stat_deal_ins;
    uint32_t stat_win_points;
    uint32_t stat_deal_in_points;
    uint8_t stat_best_top_streak;
    uint8_t stat_best_no_last_streak;
    uint8_t stat_top_streak;
    uint8_t stat_no_last_streak;
    /* +0x1D0 magic u16LE = 0x5200 (record marker; load requires it).
     * +0x1D2 checksum u16LE (negated word sum). confirmed. */
    uint16_t magic;
    uint16_t checksum;
} tetsuman_record_t;

_Static_assert(sizeof(tetsuman_record_t) == 0x1D4, "record size");

/* Whole SRAM image (offsets are file offsets). */
typedef struct __attribute__((packed)) {
    uint8_t unused_head[0x10];       /* 0x0000: always zero. confirmed. */
    tetsuman_record_t copy_a;        /* 0x0010: record slot A. confirmed. */
    tetsuman_record_t copy_b;        /* 0x01E4: record slot B. confirmed. */
    uint8_t unused_gap[0x58];        /* 0x03B8: always zero. confirmed. */
    /* 0x0410 newest_copy_index u16LE x3: 2 = A, 1 = B, 0 = none; repaired by
     * majority vote at load (4800:1cbf). confirmed by code + played flips. */
    uint16_t newest_index[3];
    /* 0x0416 play_counter u32LE: per-frame counter / RNG state (4800:05d4,
     * 4800:1b37, 4800:7fe1); persistent but not save data. likely. */
    uint32_t play_counter;
    uint8_t work_memory_1[0x1A7A];   /* 0x041A: data segment/stack. likely. */
    tetsuman_record_t working;       /* 0x1E94: live record. confirmed. */
    uint8_t work_memory_2[0x5F98];   /* 0x2068: tables, logs, buffers. likely. */
} tetsuman_sram_t;

_Static_assert(sizeof(tetsuman_sram_t) == 0x8000, "sram size");
_Static_assert(offsetof(tetsuman_sram_t, copy_b) == 0x01E4, "copy_b off");
_Static_assert(offsetof(tetsuman_sram_t, working) == 0x1E94, "working off");

#endif
