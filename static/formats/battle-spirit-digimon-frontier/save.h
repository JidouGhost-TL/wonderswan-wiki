/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Battle Spirit: Digimon Frontier, from the
 * JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Battle Spirit: Digimon Frontier - cartridge SRAM save layout.
 *
 * Medium: 32 KB battery-backed cartridge SRAM, CPU window 1000:0000-7FFF.
 * Only bytes 0x078-0x147 (208 bytes) are the save; the rest of the SRAM is
 * working memory. RAM mirror of the save: 0C00:3930 (linear 0xF930).
 * Writer: 4000:FC73 (sanitize 4000:FB1D, sort 4000:FD53, REP MOVSB 0xD0 bytes).
 * Loader: 4000:F97B (magic check, else reset to defaults). No checksum.
 */

#ifndef BS_DIGIMON_FRONTIER_SAVE_H
#define BS_DIGIMON_FRONTIER_SAVE_H

#include <stdint.h>

/* Save block offsets, relative to SRAM base (block = SRAM 0x078). */
#define BS_SAVE_OFF   0x078
#define BS_SAVE_LEN   0x0D0  /* 208 bytes */
#define BS_SRAM_LEN   0x8000 /* 32 KB */
#define BS_MAGIC      "DIMPS Ver0.72   " /* 16 bytes, space-padded */
#define BS_MAGIC_CMP  8      /* only the first 8 bytes are compared at boot */

/* Match-time option (saved at +0xCA): value -> seconds shown on OPTION. */
#define BS_MATCH_90   0
#define BS_MATCH_120  1  /* default */
#define BS_MATCH_180  2
/* Difficulty option (saved at +0xCC): 0=kantyan, 1=futsuu, 2=muzukashii. */
#define BS_DIFF_EASY   0
#define BS_DIFF_NORMAL 1  /* default */
#define BS_DIFF_HARD   2

/* One ranking entry: 8 bytes, 10 entries. */
typedef struct {
    uint8_t flag;     /* entry flag: copied from work SRAM 0x059 (set on the
                         character-select screen from UI var 0x116; exact
                         meaning unknown). Entry 0 is masked with 1 on save,
                         entries 1-9 with 0x0F in practice (4000:FB47 quirk).
                         evidence: insert code 5000:FED4 (ROM file 0x35FED4);
                         defaults ROM 0x34F95B. confidence: likely */
    uint8_t kind;     /* character used, 0-5 (values 6-7 kept, 8+ reset to 0
                         by 4000:FB1D). evidence: 5000:FED4 stores BH=work
                         0x058 (selected character). confidence: confirmed */
    char    name[4];  /* 3 letters (bytes 0x20-0x5F or 0) + NUL; any invalid
                         letter replaces the whole name with "DMP" (4000:FB1D,
                         fallback text ROM file 0x34FB17). confidence: confirmed */
    uint16_t score;   /* 0-9999 (negative becomes 200, >9999 becomes 9999);
                         table kept sorted descending (4000:FD53).
                         confidence: confirmed */
} bs_rank_entry; /* sizeof = 8 */

/* One link-opponent record: 4 bytes, up to 10, count at +0x64. */
typedef struct {
    uint16_t id_hi;   /* first id word: ((obj[0x3BA] & 3) << 8) | (obj[0x3B8] >> 8).
                         confidence: likely (writer 4000:FA94 confirmed;
                         id semantics guessed) */
    uint16_t id_lo;   /* second id word: obj[0x3B8] & 0xFF. confidence: likely */
} bs_link_record; /* sizeof = 4 */

/* Per-character versus record: 4 bytes x 6 characters. */
typedef struct {
    uint16_t wins;    /* matches won with this character. confidence: likely
                         (writer 6000:C6B1; never exercised in any played save) */
    uint16_t matches; /* matches played with this character, capped at 999.
                         confidence: likely */
} bs_char_record; /* sizeof = 4 */

/* Whole 208-byte save block (SRAM 0x078-0x147). */
typedef struct {
    char     magic[16];        /* +0x00 (SRAM 0x078): "DIMPS Ver0.72   ".
                                 evidence: boot check 4000:F97B vs ROM file
                                 0x34F94A. confidence: confirmed */
    uint16_t cleared_mask;     /* +0x10 (0x088): one bit per character (bits
                                 0-5), set when that character clears 1-player
                                 mode; only low 8 bits kept (4000:FB1D).
                                 evidence: 6000:AEA7 sets 1<<work[0x058].
                                 confidence: likely (zero in every played save) */
    uint16_t flags_8a;         /* +0x12 (0x08A): 3-bit flags (AND 7 on save);
                                 each bit gates one unlock bit in 6000:AEFE /
                                 6000:AF8C / 4000:FA94 (an unlock bit is set
                                 only if the matching bit here is clear).
                                 Exact events unknown.
                                 confidence: likely */
    bs_rank_entry rank[10];    /* +0x14 (0x08C): ranking table. Defaults: KEN
                                 500, RYO 400, LEE 300 then filler flag=3
                                 kind=3 "DMP" 3 (filler emerges: reset copies
                                 ROM row flag 3, sanitize replaces the invalid
                                 name; 4000:F97B + 4000:FB1D).
                                 confidence: confirmed */
    uint16_t link_dex_count;   /* +0x64 (0x0DC): number of link-opponent records
                                 stored (0-10; AND 0x1F on save). Nonzero also
                                 selects alternate OPTION graphics (7000:1D47)
                                 and count-1 (max 4) picks an animation
                                 (7000:2F38). evidence: writer 4000:FA94.
                                 confidence: likely (zero in every played save) */
    bs_link_record link_dex[10]; /* +0x66 (0x0DE): distinct link-opponent id
                                 pairs, deduplicated by 4000:FA94.
                                 confidence: likely */
    bs_char_record chars[6];   /* +0x8E (0x106): per-character wins/matches.
                                 evidence: 6000:C6B1 increments [char*4].
                                 confidence: likely (zero in every played save) */
    uint8_t  unknown_11e[14];  /* +0xA6 (0x11E): zero in all 377 played saves,
                                 no code use found. confidence: guessed */
    uint16_t link_data[2];     /* +0xAE (0x126): two words copied from a match
                                 object when a countdown expires (6000:E786);
                                 cleared if byte +0xB1 (SRAM 0x129) nonzero
                                 (4000:FB1D). Purpose unknown.
                                 confidence: likely */
    uint16_t level_counters[11]; /* +0xB2 (0x12A): link-battle level counters,
                                 0-9 each. Win: +1 at the played level with
                                 carry (7000:AE82); loss: -1 at the highest
                                 held level (7000:ADEC). Highest nonzero level
                                 picks the title emblem (7000:ADB8/6125).
                                 confidence: likely (zero in every played save) */
    uint16_t wins;             /* +0xC8 (0x140): win total, 0-999, shown on the
                                 title as "000 WIN(S)" (7000:6125, clamp
                                 4000:FB1D). No incrementing code exists
                                 anywhere in this ROM revision (exhaustive
                                 opcode search), so it stays 0.
                                 confidence: confirmed */
    uint16_t match_time;       /* +0xCA (0x142): 0=90, 1=120, 2=180 seconds.
                                 NOTE: the range check in 4000:FB1D is dead
                                 code (compare with no store), values >2 pass
                                 through. evidence: diffs across several
                                 saves + OPTION screenshots. confidence: confirmed */
    uint8_t  difficulty;       /* +0xCC (0x144): 0=easy, 1=normal, 2=hard
                                 (same dead range check as match_time).
                                 evidence: diffs across saves + screenshots.
                                 confidence: confirmed */
    uint8_t  unknown_145;      /* +0xCD (0x145): always zero. confidence: guessed */
    uint16_t unlock_flags;     /* +0xCE (0x146): low byte used. Bit 0: 2+
                                 characters cleared (6000:AEFE) or link
                                 records started (4000:FA94) or event
                                 (6000:AF8C). Bits 1-2: all six cleared with
                                 score 800+ (char group 0/2/3 vs 1/4/5), or
                                 5+ link records. confidence: likely */
} bs_save; /* sizeof = 0xD0 */

/* Work-SRAM bytes that feed the save (NOT part of the save; init at boot). */
#define BS_WORK_DIFFICULTY  0x05D /* working difficulty -> +0xCC (index 9) */
#define BS_WORK_MATCH_TIME  0x05E /* working match time (u16) -> +0xCA */
#define BS_WORK_UNLOCK      0x066 /* working unlock flags -> +0xCE (index 10) */
#define BS_WORK_FLAGS_8A    0x067 /* working flags_8a -> +0x12 (index 2) */
#define BS_WORK_CLEARED     0x06A /* working cleared mask (u16) -> +0x10 (index 1) */

#endif
