/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kosodate Quiz: Dokodemo My Angel, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Kosodate Quiz: Dokodemo My Angel (WonderSwan) -- cartridge SRAM layout.
 *
 * 32 KiB SRAM. Slots 1-3 (home game) at n*0x12C; slots 4-6 (link play)
 * at 0x384+n*0x12C, used when mode_flags bit 0 is set. Each slot is a
 * byte copy of RAM 0x200-0x31B plus a 14-byte magic and a u16 checksum.
 * Writer f000:c756, checksum f000:c704, verify f000:c812, loader f000:c8b6.
 * Confidence: confirmed = code + diff/screen proof; likely = strong code
 * or diff evidence with a gap; guessed = weak evidence. All multi-byte
 * integers are little-endian.
 */
#ifndef MYANGEL_SAVE_H
#define MYANGEL_SAVE_H

#include <stdint.h>

#define MYANGEL_SLOT_SIZE   0x12C
#define MYANGEL_NSLOTS_HOME 3
#define MYANGEL_NSLOTS_LINK 3
#define MYANGEL_MAGIC       "namco myangel "   /* 14 bytes, trailing space */

/* One album record: 31 per slot, 0xFFFFFFFF = empty. confirmed layout. */
typedef struct {
    uint8_t type_flags;  /* personality type (low 4 bits; 16 writer sites
                            e000:0f74-10a6) OR scene flag bits (0xF0 seen
                            after the picture-book scene). likely */
    uint8_t event_byte;  /* low byte of last_event at recording time
                            (f000:7b47). likely */
    uint8_t age;         /* daughter's age when recorded. confirmed */
    uint8_t pad;         /* always 0 in saves. likely (padding) */
} myangel_album_entry;   /* 4 bytes */

/* One save slot: 300 bytes. */
typedef struct {
    /* +0x00: in-use marker. Deleting a slot zeroes only the first word
       (f000:c670); boot check f000:c6b4 compares all 7 words. confirmed */
    char     magic[14];
    /* +0x0E: sum16 of the 142 u16 words at +0x10..+0x12B (link mode adds
       the 26 words of that slot's extra block). confirmed */
    uint16_t checksum;
    /* +0x10: two RNG draws at family creation (c000:1d8a/1d92 via LCG
       6000:0538); never changes. confirmed */
    uint16_t file_id[2];
    /* +0x14: daughter's age in years, shown as N才. +1 per year-end once
       progress bit 0 is set (f000:8108). confirmed */
    uint8_t  age;
    /* +0x15: bit 0 = link-play slot group (code-proven); bit 1 = link
       companion flag, set together with bit 0 (c000:2b9c, likely);
       bit 2 = character-creation variant (6000:7e02: start age 3 with
       bit set; selects portrait bank in 6000:0228, likely). 0 in saves. */
    uint8_t  mode_flags;             /* likely */
    /* +0x16/+0x20: family + daughter names, 5 game-text codes each
       (0 = あ, 0xFFFC = blank; slot list reads them at f000:c05f/c07f).
       confirmed */
    uint16_t family_name[5];
    uint16_t daughter_name[5];
    /* +0x2A/+0x34: papa + mama names, same coding. Order from the clear
       routine (c000:1916) and entry screens. likely */
    uint16_t papa_name[5];
    uint16_t mama_name[5];
    /* +0x3E: birthday day (cursor+1, c000:10d9). confirmed */
    uint8_t  birth_day;
    /* +0x3F: low nibble = birth month 1-12 (cursor+1, c000:10bf;
       validated against a days-per-month table); high nibble = blood
       type (cursor value, c000:1194; 0 = A seen). confirmed */
    uint8_t  birth_month_blood;
    /* +0x40: hearts left this round, -1 per wrong answer (e000:0035).
       +0x41: hearts at round start (6). confirmed */
    uint8_t  hearts;
    uint8_t  hearts_max;
    /* +0x42: personality type 0-15, picked at year end from stat ratios
       (e000:0f22; 16 outcome sites). Seen: 0 newborn, 1 セクシーな
       まじめ, 15 ねっからわんぱく. confirmed */
    uint16_t personality_type;
    /* +0x44: active special-event number minus 0x18 (f000:a2da);
       selects the event portrait (6000:0228) and is copied into album
       records. 0xFFFF = none (all saves). likely */
    uint16_t last_event;
    /* +0x46: +1 at every round start (f000:7f66); equals `stage` in all
       saves (mid-round it leads by one). likely */
    uint16_t stage_count_b;
    /* +0x48: event flags (f000:a2e8-a303): bit 0 event>=0x10, bit 1
       event>=0x14, bit 2 first visit, bit 3 repeat visit. 0 in saves. */
    uint16_t event_flags;            /* likely */
    /* +0x4A: 7 personality/knowledge scores in screen order: まじめ,
       いろけ, おたく, わんぱく, 人文かがく, 社会かがく, しぜんかがく.
       Season tallies added at round end (e000:10da). Two indices pinned
       by UP-message diffs (おたく, わんぱく), rest by screen/code order. */
    uint16_t stats[7];               /* likely */
    /* +0x58: only the new-game routine writes it (0); no readers found. */
    uint16_t unused_58;              /* guessed */
    /* +0x5A/+0x5C: 判断力/知力 points from season gains (high/low byte
       of RAM 0x420, e000:110b); shown as stars. likely */
    uint16_t judgment;
    uint16_t intelligence;
    /* +0x5E: child-rearing money in yen, cap 999999 (d000:08eb).
       Quiz reward: winnings/10 added (d000:08c7); shop subtracts
       (f000:b768). Screen-matched (11875/15311/13311/4060). confirmed */
    uint32_t money;
    /* +0x62: cleared at every power-on (f000:56d4); bits 0-1 tested by
       quiz/shop code (d000:ea92-eabe). Exact meaning unknown. */
    uint16_t power_on_flags;         /* guessed */
    /* +0x64: round counter, +1 at round end (e000:0d86); 0x1B = final
       stage. 0/2/3 across the saves. likely */
    uint16_t stage;
    /* +0x66: entries used in missed_questions (max 35, e000:0061). */
    uint16_t missed_count;           /* confirmed */
    /* +0x68: question numbers answered wrongly (from 0x328, e000:0072);
       first missed_count valid. Numbering scheme unknown. */
    uint16_t missed_questions[35];   /* likely */
    /* +0xAE: bit 0 set at the first year end, gates yearly aging
       (f000:8108). Other bits unseen. likely */
    uint16_t progress_flags;
    /* +0xB0: 31 album records (f000:7b34). likely */
    myangel_album_entry album[31];
} myangel_slot;                      /* 0x12C bytes total */

/* Whole 32 KiB SRAM image. */
typedef struct {
    myangel_slot home[3];      /* 0x0000: slots 1-3 */
    myangel_slot link[3];      /* 0x0384: slots 4-6 (link mode) */
    uint8_t  link_extra[3][0x34];  /* 0x0708: per-link-slot block,
         copied from 0x07A4 on save (f000:c756), checksummed. likely */
    uint8_t  link_work[0x34];  /* 0x07A4: live link block (per-age data,
         e.g. read at e000:1142); zeroed at new game. likely */
    uint8_t  unused[0x7828];   /* 0x07D8+: never touched. confirmed */
} myangel_sram;

#endif
