/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Macross - True Love Song, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Macross - True Love Song: cartridge SRAM (32 KB) save layout.
 * No checksum: the only protection is the 8-byte signature at 0x1400.
 * All multi-byte numbers are little-endian. Slot bytes +0x000-0x1FF are a
 * plain copy of RAM 0200-03FF (the 256 16-bit story-script variables);
 * RAM address of a slot field = slot offset + 0x200.
 */
#ifndef MACROSS_TLS_SAVE_H
#define MACROSS_TLS_SAVE_H

#include <stdint.h>

#define MACROSS_SRAM_SIZE   0x8000
#define MACROSS_SLOT_COUNT  5
#define MACROSS_SLOT_STRIDE 0x400
#define MACROSS_HEADER_EMPTY 0x63
/* Signature bytes at 0x1400, must equal ROM 4000:1364. */
#define MACROSS_SIGNATURE_LEN 8

/* One save slot: first 0x200 bytes used, second 0x200 never written. */
typedef struct {
    /* +0x000 (RAM 0200): story vars 0-3, zero in every save. Diff only.
     * Confidence: guessed. */
    uint16_t unk_0200[4];
    /* +0x008 (RAM 0208): Fighter skill 0-99, shown on schedule screen.
     * Writer: story script; clamped at 4000:16BC, drawn at 4000:3A3E.
     * Diff: 5,17,25,34,44,54,65,69 over the 8 weekly saves. Confirmed. */
    uint16_t fighter;
    /* +0x00A (RAM 020A): Gerwalk skill 0-99 (2 in every save).
     * Clamped 4000:16DB, drawn 4000:3A4D, screen shows 02. Confirmed. */
    uint16_t gerwalk;
    /* +0x00C (RAM 020C): Battroid skill 0-99 (1 in every save).
     * Clamped 4000:16FA, drawn 4000:3A5C, screen shows 01. Confirmed. */
    uint16_t battroid;
    /* +0x00E (RAM 020E): story var 7, zero in every save. Diff only.
     * Confidence: guessed. */
    uint16_t unk_020e;
    /* +0x010 (RAM 0210): week schedule, 7 days Sun..Sat. 1 = F1 training,
     * 7 = patrol, 0x0E = rest (0x06 seen once). HP 0 forces next day to
     * rest (4000:21BB/3C94). Drawn at 4000:3CA3, matches screen. Confirmed. */
    uint16_t schedule[7];
    /* +0x01E (RAM 021E): day of month counted from 0 (screen shows +1).
     * Writer: next-day opcode 4000:2186, wraps by ROM A000:0070 month
     * lengths. Diff steps +7 each week. Confirmed. */
    uint16_t day;
    /* +0x020 (RAM 0220): month counted from 0 (6 = July, 7 = August).
     * Writers: 4000:219c (wrap), 4000:23AC (calendar table). Confirmed. */
    uint16_t month;
    /* +0x022 (RAM 0222): 3 copies of 3 x mission level (4000:27F2).
     * Zero in every save (level is 0). Confidence: likely. */
    uint16_t mission_rank_x3[3];
    /* +0x028 (RAM 0228): mission list A, 4 entries, 0xFF = none.
     * Writer: mission setup 4000:2208 (ROM D000:0740 + random 4000:03C0).
     * Confidence: likely. */
    uint16_t mission_list_a[4];
    /* +0x030 (RAM 0230): story vars 24-26, always 4,1,2. Meaning unknown.
     * Diff only. Confidence: guessed. */
    uint16_t unk_0230[3];
    /* +0x036 (RAM 0236): mission list B, second half of table record.
     * Writer: 4000:2227. Confidence: likely. */
    uint16_t mission_list_b[4];
    /* +0x03E (RAM 023E): story vars 31-39, zero in every save. Diff only.
     * Confidence: guessed. */
    uint16_t unk_023e[9];
    /* +0x050 (RAM 0250): flag set/cleared by running script (4000:1A85,
     * 1B6F, 1C51), zero in saves. Confidence: guessed. */
    uint16_t script_flag;
    /* +0x052 (RAM 0252): popularity 0-9999, shown on schedule screen.
     * Clamped 4000:169D, drawn 4000:3A2F. Diff 0 -> 1977. Confirmed. */
    uint16_t popularity;
    /* +0x054 (RAM 0254): frames spent waiting for a button in story text
     * (rough play-time). Inc at 4000:1A7C/1B0F/1C00/1D50/2409, always
     * rising over saves. Confidence: likely. */
    uint16_t wait_counter;
    /* +0x056 (RAM 0256): story vars 43-55, zero in every save. Diff only.
     * Confidence: guessed. */
    uint16_t unk_0256[13];
    /* +0x070 (RAM 0270): mission-flow state: 1 = no mission offered,
     * 0 = continue, 3 = missions still left. Writer: mission resolve
     * 4000:2E3C (@2E50 = 1, @2E6C = 0, @2E88 = 3); reader 4000:24DA
     * skips battle setup when > 2. Saves: 1 then 0. Likely. */
    uint16_t mission_flow_state;
    /* +0x072 (RAM 0272): story var 57, zero in every save. Diff only.
     * Confidence: guessed. */
    uint16_t unk_0272;
    /* +0x074 (RAM 0274): week number inside the month (0-4).
     * Writers: 4000:1464 (= 1 at new game), 4000:23A0 (calendar table
     * byte 0). Matches table over saves. Confidence: likely. */
    uint16_t week_of_month;
    /* +0x076 (RAM 0276): last menu choice + 1 (4000:41D1/41EE), zero in
     * every save. Confidence: guessed. */
    uint16_t last_choice;
    /* +0x078 (RAM 0278): copy of the day field, set by the script.
     * Equals +0x01E in all 8 saves; writer not traced. Likely. */
    uint8_t day_copy;
    /* +0x079 (RAM 0279): copy of the month field. Equals +0x020 in all
     * 8 saves; writer not traced. Confidence: likely. */
    uint8_t month_copy;
    /* +0x07A (RAM 027A): story var 61, zero in every save. Diff only.
     * Confidence: guessed. */
    uint16_t unk_027a;
    /* +0x07C (RAM 027C): 1-4 value from a four-way story choice
     * (4000:25E0-2604), 3 in every save. Confidence: guessed. */
    uint16_t choice_1to4;
    /* +0x07E (RAM 027E): rising story value 20 -> 66, meaning unknown.
     * Diff only, writer untraced. Confidence: guessed. */
    uint16_t unk_027e;
    /* +0x080 (RAM 0280): story var 64, always 20. Diff only, writer
     * untraced. Confidence: guessed. */
    uint16_t unk_0280;
    /* +0x082 (RAM 0282): story var 65, always 15. Diff only, writer
     * untraced. Confidence: guessed. */
    uint16_t unk_0282;
    /* +0x084 (RAM 0284): story var 66, 1 in weeks 0-3 then 2.
     * Diff only, writer untraced. Confidence: guessed. */
    uint16_t unk_0284;
    /* +0x086 (RAM 0286): story var 67, always 1. Diff only.
     * Confidence: guessed. */
    uint16_t unk_0286;
    /* +0x088 (RAM 0288): story var 68, always 1. Diff only.
     * Confidence: guessed. */
    uint16_t unk_0288;
    /* +0x08A (RAM 028A): story var 69, varies 1-4. Diff only, writer
     * untraced. Confidence: guessed. */
    uint16_t unk_028a;
    /* +0x08C (RAM 028C): story vars 70-71, zero in every save. Diff only.
     * Confidence: guessed. */
    uint16_t unk_028c[2];
    /* +0x090 (RAM 0290): maximum HP (limit 990). Clamped 4000:166B,
     * drawn 4000:3A20, screen shows 100. Confirmed. */
    uint16_t hp_max;
    /* +0x092 (RAM 0292): current HP. Clamped 4000:165A, drawn 4000:3A11;
     * 0 forces rest (4000:21A8). Diff 50..0 then 50. Confirmed. */
    uint16_t hp;
    /* +0x094 (RAM 0294): story vars 74-75, zero in every save (0x096
     * cleared at new game, 4000:13F2). Confidence: guessed. */
    uint16_t unk_0294[2];
    /* +0x098 (RAM 0298): holds an activity code (1 or 0x0E), equals
     * Saturday's schedule entry in every save. Role unknown. Guessed. */
    uint16_t unk_0298;
    /* +0x09A (RAM 029A): weekday 0 = Sunday .. 7 = week finished.
     * Schedule index 4000:21A0, reset 4000:23B8. Saves hold 7 (a save
     * is only offered after Saturday). Confidence: likely. */
    uint16_t weekday;
    /* +0x09C (RAM 029C): week counter from the start. Inc 4000:2387;
     * low byte copied to the slot header (4000:8A25). Diff 0-7,
     * header matches in all 8 saves. Confirmed. */
    uint16_t week;
    /* +0x09E (RAM 029E): mission-table index (0 in every save).
     * Selects tables at 4000:21F2/27EA/4DA3. Confidence: likely. */
    uint16_t mission_level;
    /* +0x0A0 (RAM 02A0): story var 80, zero in every save (cleared by
     * the engine at 4000:230D). Confidence: guessed. */
    uint16_t unk_02a0;
    /* +0x0A2 (RAM 02A2): mission score accumulator: cleared when no
     * mission is offered (4000:2E56), += RAM 056A per mission
     * (4000:2E72-2E79). Zero in every save. Code only. Likely. */
    uint16_t mission_score;
    /* +0x0A4 (RAM 02A4): missions offered (non-empty entries of list A
     * at setup, 4000:2238). One save holds 3 with 2 non-empty entries,
     * so later code can change it; exact rule unconfirmed. Likely. */
    uint16_t mission_count;
    /* +0x0A6 (RAM 02A6): 25 x mission count (4000:2240-2248). Diff: 75
     * with count 3, 50 with count 2. Confirmed. */
    uint16_t mission_count_x25;
    /* +0x0A8 (RAM 02A8): missions still left: set to the count at setup
     * (4000:223C), decremented per mission (4000:2E7C), also written at
     * 4000:27BD. Confidence: likely. */
    uint16_t mission_left;
    /* +0x0AA (RAM 02AA): story var 85, zero in every save. Diff only.
     * Confidence: guessed. */
    uint16_t unk_02aa;
    /* +0x0AC (RAM 02AC): story var 86, varies 19-61. Diff only, writer
     * untraced. Confidence: guessed. */
    uint16_t unk_02ac;
    /* +0x0AE (RAM 02AE): 1 once a new week has started (set at
     * 4000:2371). Diff: 0 in the first save, 1 after. Likely. */
    uint16_t new_week_flag;
    /* +0x0B0 (RAM 02B0): first day of the current week, from 0 (screen
     * shows +1 .. +7). Writer 4000:237B (+7, wraps), drawn 4000:3A72.
     * Diff 27,4,11,18,25,1,8,15. Confirmed. */
    uint16_t week_start_day;
    /* +0x0B2 (RAM 02B2): month of the first day of the week, from 0.
     * Writer 4000:23A9 (calendar table byte 1), drawn 4000:3A6C.
     * Confirmed. */
    uint16_t week_start_month;
    /* +0x0B4 (RAM 02B4): story var 90, always 12. Diff only, writer
     * untraced. Confidence: guessed. */
    uint16_t unk_02b4;
    /* +0x0B6 (RAM 02B6): story vars 91-251, zero in every save.
     * Diff only. Confidence: guessed. */
    uint16_t unk_02b6[161];
    /* +0x1F8 (RAM 03F8): story var 252: 0 in weeks 0-3, 0x9100
     * (bytes 00 91) after. Diff only, writer untraced. Guessed. */
    uint16_t unk_03f8;
    /* +0x1FA (RAM 03FA): story var 253: 0x7A once, 0x7E in five
     * weeks, 0x9100 once (same week 03F8 flips), 0x62 once; meaning
     * unknown. Diff only. Confidence: guessed. */
    uint16_t unk_03fa;
    /* +0x1FC (RAM 03FC): story var 254: 0x5209 (once 0x5202). Diff only.
     * Confidence: guessed. */
    uint16_t unk_03fc;
    /* +0x1FE (RAM 03FE): story var 255, always 0x015E. Diff only.
     * Confidence: guessed. */
    uint16_t unk_03fe;
    /* +0x200-0x3FF: never written (writer copies 0x100 words only).
     * Zero in all saves. Confirmed. */
    uint8_t unused_half[0x200];
} macross_slot_t;

/* Whole 32 KB cartridge SRAM image. */
typedef struct {
    macross_slot_t slots[MACROSS_SLOT_COUNT]; /* 0x0000-0x13FF */
    /* 0x1400: format mark 17 0B 0D 1D 19 1D 03 01. Compared with ROM
     * 4000:1364 at power-on (4000:1337, first reads at frame 0); any
     * mismatch clears 0x0000-0x17FF and marks all slots empty (4000:1370).
     * Confirmed. */
    uint8_t signature[MACROSS_SIGNATURE_LEN];
    /* 0x1408: never written, zero. Confirmed. */
    uint8_t unk_1408[8];
    /* 0x1410 + slot*0x10: per-slot header rows; byte 0 is the in-use
     * byte (0x63 = empty, else week number of the save, written at
     * 4000:8A25), bytes 1-15 never written. Slot list text comes from
     * ROM E000:EE38 + week*8 (4000:8D1F). Confirmed (slot 1) / likely
     * (slots 2-5, never played). */
    struct {
        uint8_t in_use;
        uint8_t pad[15];
    } headers[MACROSS_SLOT_COUNT];
    /* 0x1460-0x17FF: cleared by the format routine, zero. Likely. */
    uint8_t unk_1460[0x3A0];
    /* 0x1800-0x7FFF: battle/image scratch, not part of the save (filled
     * from ROM at 4000:2F04 and decode buffers, never read at boot).
     * Confidence: likely. */
    uint8_t battle_work[0x6800];
} macross_sram_t;

#endif
