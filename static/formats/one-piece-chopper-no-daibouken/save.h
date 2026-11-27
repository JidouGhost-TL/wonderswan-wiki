/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of One Piece: Chopper no Daibouken, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image layout: From TV Animation One Piece - Chopper no Daibouken.
 * Cartridge SRAM, 32768 bytes. All multi-byte integers little-endian.
 * Slot address table: ROM bank 0x3A offset 0x20 (seen as a000:0020), 5 x
 * (main far ptr, backup far ptr) into SRAM segment 0x1000.
 * Record writer a000:00c0, checksum a000:0230, loader a000:01ba.
 */
#pragma once
#include <stdint.h>

/* All structs below are byte-packed (no padding). */
#if defined(_MSC_VER)
#define CHOPPER_PACKED
#pragma pack(push, 1)
#else
#define CHOPPER_PACKED __attribute__((packed))
#endif

#define CHOPPER_MAGIC "WscActRpgChopperAdventure2003^^;"
#define CHOPPER_MAGIC_LEN 32
#define CHOPPER_REC_LEN 0x23D
#define CHOPPER_SUM_OFF 0x20
#define CHOPPER_SUM_START 0x22
#define CHOPPER_SUM_LEN 0x21B
#define CHOPPER_NSLOTS 5
#define CHOPPER_LAST_SLOT_OFF 0x1672

/* File offsets of slot n (n = 0..4). Slots 0-2: player files 1-3 (a000:02e6
 * loops 0..2 for the file screen). Slot 3: suspend (中断). Slot 4: automatic
 * checkpoint, never shown; the suspend command (a000:472f) loads slot 4 and
 * saves it as slot 3, so a suspend file holds the last checkpoint, not the
 * moment of suspending. Evidence: code + a real save (all four records
 * byte-identical; live HP was 30, saved HP 50). Confidence: confirmed. */
#define CHOPPER_MAIN(n)   (0x0010 + (n) * CHOPPER_REC_LEN)
#define CHOPPER_BACKUP(n) (0x0B41 + (n) * CHOPPER_REC_LEN)

typedef struct {
    uint8_t id;      /* item id, 0xFF = empty. confirmed (init a000:8ad0 sets 32 x FF,00) */
    uint8_t count;   /* how many held. confirmed */
    uint8_t unk;     /* never written by init; keeps a stale RAM value (0xAD here). guessed: unused */
} CHOPPER_PACKED chopper_item_t;    /* carried items: likely. 32 entries, all empty in the natural save */

typedef struct {
    uint8_t id;      /* stored item id, 0xFF = empty. confirmed (init f000:5db9) */
    uint8_t count;   /* how many stored. confirmed */
} CHOPPER_PACKED chopper_store_t;   /* 100 entries: guessed to be item storage; all empty in the natural save */

typedef struct {
    /* +0x00: validity mark, written LAST so a torn write stays invalid.
     * Compared against ROM text on load (a000:0244). confirmed */
    char magic[32];
    /* +0x20: 16-bit byte sum of +0x22..+0x23C (a000:0230). confirmed */
    uint16_t checksum;
    /* +0x22: play time in frames, 75/s, capped at 0x019BFCBF (~99:59:59).
     * Frame tick f000:8bfb; natural save: 14952 = 3 min 19 s. confirmed */
    uint32_t play_frames;
    /* +0x26: six file-screen marks, bit j set when chapter-table row byte j+1 < 7
     * (f000:6556; tables f000:65a3/65f0, 11 chapters). Bit patterns decoded;
     * exact pictures unknown. likely */
    uint8_t icons;
    /* +0x27..+0x2F: file-screen copies of level, HP, max HP, money
     * (a000:0138 from RAM 0x432/0x438/0x446/0x44E). confirmed */
    uint8_t level_copy;
    uint16_t hp_copy;
    uint16_t max_hp_copy;
    uint32_t money_copy;
    /* +0x30 (RAM 0x430): base max HP. Level-up (a000:92f7) adds a growth value
     * (cap 9999); stat recalc (a000:8f83) copies it to max HP. confirmed */
    uint16_t base_max_hp;
    /* +0x32 (RAM 0x432): Chopper level, max 99 (a000:92ae). confirmed */
    uint8_t level;
    /* +0x33..+0x35 (RAM 0x433-0x435): trained stamina, strength, speed
     * (体力, 筋力, 速さ). Raised by level-up with per-stat caps; menu shows 5/5/5.
     * likely (screen could show the effective values instead; both are 5 here) */
    uint8_t stat_stamina, stat_strength, stat_speed;
    /* +0x36 (RAM 0x436): status bits; one routine sets/clears bit 0. guessed */
    uint16_t status_flags;
    /* +0x38 (RAM 0x438): current HP. Battle damage (HP 30 live, 50 saved) plus
     * HP add/sub routines a000:91cf/91ec (clamped 0..max). confirmed */
    uint16_t hp;
    /* +0x3A (RAM 0x43A-0x445): battle/form counters, cleared at new game.
     * Byte 0x43C (form/mode index) with word 0x442 (enable) scales all stats by
     * a ROM multiplier in the recalc (a000:9075); rest unknown. likely/guessed */
    uint8_t cnt_43a, cnt_43b, form_mode, cnt_43d;
    uint16_t cnt_43e, cnt_440, form_enable, cnt_444;
    /* +0x46 (RAM 0x446): maximum HP (recomputed from base_max_hp). confirmed */
    uint16_t max_hp;
    /* +0x48..+0x4A (RAM 0x448-0x44A): EFFECTIVE stamina/strength/speed =
     * trained stats + equipment/food bonuses, recomputed by a000:8f83. likely */
    uint8_t eff_stamina, eff_strength, eff_speed;
    /* +0x4B (RAM 0x44B): RP gauge 0-100 (add/sub a000:9203/921b clamp; HUD bar). confirmed */
    uint8_t rp;
    /* +0x4C (RAM 0x44C): experience. Next level at level*20+100 (a000:92ae),
     * then reset + level-up (a000:92c2/92f7); menu shows EXP bar. confirmed */
    uint16_t exp;
    /* +0x4E (RAM 0x44E): money (berries); menu shows 100. confirmed */
    uint32_t money;
    /* +0x52 (RAM 0x452/0x454): cleared at new game. unknown */
    uint16_t unk_452, unk_454;
    /* +0x56 (RAM 0x456): 32 carried-item entries. likely */
    chopper_item_t items[32];
    /* +0xB6 (RAM 0x4B6): cleared at new game; probably item count. guessed */
    uint16_t item_count;
    /* +0xB8 (RAM 0x4B8-0x4C3): 12 bytes set to 0xFF (empty); probably equipped
     * items, in groups of 4. guessed */
    uint8_t equipment[12];
    /* +0xC4 (RAM 0x4C4-0x4EC): equipment/food effect block. Subfields below are
     * read by the stat recalc (a000:8f83-0x9075) and the floor-descend code
     * (f000:5020); untouched words are unknown. likely/unknown */
    uint16_t pad_4c4;             /* +0xC4: no code reference found. unknown */
    uint8_t bonus_sta_val;        /* +0xC6: stamina bonus value. likely */
    uint8_t unk_4c7;              /* +0xC7. unknown */
    uint16_t bonus_sta_flag;      /* +0xC8: nonzero = apply stamina bonus. likely */
    uint8_t bonus_str_val;        /* +0xCA. likely */
    uint8_t unk_4cb;              /* +0xCB. unknown */
    uint16_t bonus_str_flag;      /* +0xCC. likely */
    uint8_t bonus_spd_val;        /* +0xCE. likely */
    uint8_t unk_4cf;              /* +0xCF. unknown */
    uint16_t bonus_spd_flag;      /* +0xD0. likely */
    uint16_t bonus_3_flags;       /* +0xD2: bits 0/1/2 add +3 to each stat. likely */
    uint16_t unk_4d4, unk_4d6;    /* +0xD4/D6. unknown */
    uint16_t bonus_idx_flag;      /* +0xD8: nonzero = +1 to indexed stat. likely */
    uint16_t unk_4da, unk_4dc;    /* +0xDA/DC. unknown */
    uint16_t bonus5_sta_flag;     /* +0xDE: nonzero = +5 stamina. likely */
    uint16_t bonus5_str_flag;     /* +0xE0. likely */
    uint16_t bonus5_spd_flag;     /* +0xE2. likely */
    uint16_t unk_4e4, unk_4e6;    /* +0xE4/E6. unknown */
    uint16_t scale34_flag;        /* +0xE8: nonzero = all stats x3/4. likely */
    uint8_t bonus_idx_target;     /* +0xEA: which stat the +1 hits (0-2). likely */
    uint16_t descend_flags;       /* +0xEB: bit 1 blocks auto-descend; high nibble
                                   * picks entry direction in area 0x0C (f000:5020). likely */
    /* +0xED (RAM 0x4ED): resume marker, 0xFF. On loading a suspend file it is
     * copied (FF->0) to work RAM 0x420 (f000:6a8a). likely */
    uint8_t resume_marker;
    /* +0xEE (RAM 0x4EE): never written (stale 0xAD). guessed: padding */
    uint8_t pad_4ee;
    /* +0xEF (RAM 0x4EF): area number, 0 = サンジュ草原 (map-loader arg). likely */
    uint16_t area;
    /* +0xF1 (RAM 0x4F1): floor number, 2 = 2階 (loader arg; HUD shows F 2). likely */
    uint16_t floor;
    /* +0xF3 (RAM 0x4F3): entry direction 0-3 (set on floor descend). likely */
    uint8_t entry_dir;
    /* +0xF4 (RAM 0x4F4-0x4F6): 3 bytes set to 0xFF at new game. guessed */
    uint8_t unk_4f4[3];
    /* +0xF7 (RAM 0x4F7/0x4F9): cleared at new game. unknown */
    uint16_t unk_4f7, unk_4f9;
    /* +0xFB (RAM 0x4FB-0x526): 44 bytes, cleared at new game. unknown */
    uint8_t unk_4fb[44];
    /* +0x127 (RAM 0x527): play time in frames, same value as header. confirmed */
    uint32_t play_frames2;
    /* +0x12B (RAM 0x52B-0x5F2): 100 storage entries. guessed */
    chopper_store_t storage[100];
    /* +0x1F3 (RAM 0x5F3/0x5F5): cleared at new game. unknown */
    uint16_t unk_5f3, unk_5f5;
    /* +0x1F7 (RAM 0x5F7-0x5FA): never written (stale 0xAD). guessed: padding */
    uint8_t pad_5f7[4];
    /* +0x1FB (RAM 0x3E0-0x3FF): 256 story event flags, one bit each
     * (set during story scenes, e.g. flag 104 at the checkpoint; tested by
     * f000:3a26). likely */
    uint8_t event_flags[32];
    /* +0x21B (RAM 0x400): story progress word, 1 here. guessed */
    uint16_t story_word;
    /* +0x21D (RAM 0x402): story chapter 0-10, indexes the icon tables. likely */
    uint16_t chapter;
    /* +0x21F (RAM 0x404-0x41F): story variables (0x40E = 1 after the story
     * scene at the checkpoint). guessed */
    uint8_t story_vars[28];
    /* +0x23B (RAM 0x3DC): message speed 0 slow / 1 normal / 2 fast
     * (settings menu a000:4707 stores choice-0x14; screen shows ふつう). confirmed */
    uint16_t text_speed;
} CHOPPER_PACKED chopper_record_t;

typedef struct {
    uint8_t unused_head[0x10];       /* 0x0000: always zero. confirmed */
    chopper_record_t main[5];        /* 0x0010 + n*0x23D. confirmed */
    chopper_record_t backup[5];      /* 0x0B41 + n*0x23D; used if main fails. confirmed */
    /* 0x1672: slot number written most recently (0-4); title preloads it when
     * files 1-3 exist (seen holding 3 or 4 in real saves). confirmed */
    uint16_t last_slot;
    uint8_t unused_tail[0x698C];     /* 0x1674: always zero. confirmed */
} CHOPPER_PACKED chopper_save_t;

#if defined(_MSC_VER)
#pragma pack(pop)
#endif
