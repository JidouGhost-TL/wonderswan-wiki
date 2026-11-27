/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Last Stand, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save format: Last Stand.
 * Cartridge SRAM 32 KiB (segment 0x1000). Four save files ("slots") of
 * 0x1000 bytes at SRAM 0x2000 + n*0x1000 (n = 0..3). Bytes 0x0000-0x1fff
 * are the live work area (game state lives in battery RAM while playing);
 * 0x6000-0x7fff is unused. The console internal EEPROM is unused.
 *
 * A slot whose year word is 0 is empty (shown as full-width "Ｅｍｐｔｙ．").
 * Each slot carries a salt word at +0xffc and a checksum word at +0xffe:
 *   checksum = (sum of the 2047 LE words at slot+0x000..0xffd) + 0x579d
 *   (mod 0x10000). Proven by recomputing it over every real save checked.
 *
 * Confidence key: CONFIRMED = code + diff/screenshot evidence;
 * LIKELY = strong single-kind evidence; GUESSED = weak inference.
 * Code addresses are ROM bank 0x12 at segment 0x2000 (file 0x120000+off).
 */
#ifndef LAST_STAND_JAPAN_SAVE_H
#define LAST_STAND_JAPAN_SAVE_H

#include <stdint.h>

#define LSJ_SRAM_SIZE   0x8000u
#define LSJ_SLOT_BASE   0x2000u
#define LSJ_SLOT_SIZE   0x1000u
#define LSJ_SLOT_COUNT  4
#define LSJ_CHECK_ADD   0x579du
#define LSJ_MAX_NAME    7   /* SJIS codes per ruler name (0xffff = end/pad) */

/* One character or monster record (64 bytes). Allies: records 0..29 at
 * work 0x0980; monsters: records 0..19 at work 0x1100. An all-zero record
 * is an unused place (month loop 2000:05bd skips word+0x00 == 0). */
typedef struct {
    uint16_t cur_sp;      /* +0x00 current skill/energy points. CONFIRMED pairing:
                             init = class-table max (init 2000:0209); drops in
                             battle, restored at rest (diff across playthrough:
                             ally 22->15->22, monster 31->0); max is max_sp.
                             LIKELY "skill points" (MP-like); GUESSED label. */
    uint8_t  class_id;    /* +0x02 character class 0..5 (index*16 into ROM class
                             table d000:2bde = file 0x1d2bde). CONFIRMED:
                             init 2000:01f4 from ROM char byte+0x12; ally
                             values 2/3 match class rows (22,21,14,21,14,160)
                             and (27,26,18,26,18,240) exactly. */
    uint8_t  variant;     /* +0x03 class variant byte from ROM char byte+0x11
                             (init 2000:01b4). LIKELY (0/11/17/19 in saves). */
    uint16_t name[7];     /* +0x04 name, 7 Shift-JIS codes (big-endian byte
                             order as stored, read as LE words). CONFIRMED:
                             init copies 7 words (2000:0192), leaving +0x12 0.
                             Ally names are NUL-padded (last word 0x0000);
                             monster names are space-padded (0x8140 full-width
                             space) via the 8-word copy at 2000:f9a7. */
    uint16_t name_term;   /* +0x12 name terminator: 0x0000 for allies,
                             0x8140 (space) for monsters. CONFIRMED (see above). */
    uint16_t age;         /* +0x14 age: high 12 bits = years, low nibble =
                             months 0..11. CONFIRMED: init years<<4 from ROM
                             (2000:01a6); month loop 2000:05c5 +1/month with
                             carry at 12; July->August save diff 4->5 for all
                             four allies; game start March (2) to August (7)
                             = +5 months in low nibble. */
    uint8_t  unk_16[2];   /* +0x16 two bytes, 0 for monsters, 27/28/50 for
                             allies. GUESSED (untouched by init/month code
                             seen; maybe battle bonus). Stored raw. */
    uint16_t max_sp;      /* +0x18 max skill/energy points = class-table
                             word 0 (init 2000:0211). CONFIRMED (27/22/31/16,
                             never changes in any save). */
    uint16_t lifespan;    /* +0x1a old-age limit in month units: random
                             0x280..0x2ff at creation (init 2000:025c:
                             (rng&0x7f)+0x280). CONFIRMED. When age passes it
                             the month loop sets warn_old_age = 5 (2000:05e0). */
    uint8_t  stat_a;      /* +0x1c small stat byte: random 0x0e..0x15 at
                             creation (init 2000:0243), first ally forced to
                             0x1a (2000:029c). CONFIRMED source; GUESSED
                             meaning (never changes afterwards). */
    uint8_t  stat_b;      /* +0x1d small stat byte: random 0x14..0x1b at
                             creation (init 2000:0251). CONFIRMED source;
                             GUESSED meaning. */
    uint8_t  stat_c;      /* +0x1e class byte from ROM char byte+0x13
                             (init 2000:0274). LIKELY (80/40/30/20 allies,
                             80 monsters). */
    uint8_t  stat_d;      /* +0x1f random byte 0x14..0x53 (init 2000:027d,
                             recruit 2000:f9e6: (rng&0x3f)+0x14). CONFIRMED
                             source; GUESSED meaning. */
    uint16_t hp;          /* +0x20 hit points. LIKELY: class-table word 5
                             (40..400 by class: 240/160/98/86 observed; init
                             2000:023a); the only large stat (~10x the rest,
                             classic HP scale); never drops in observed saves
                             (party undamaged / full HP every save). */
    uint16_t atk;         /* +0x22 attack-like stat, class-table word 1
                             (init 2000:021a; recruit scales by growth table
                             2000:f8e8: base*(100+g)/75). LIKELY. */
    uint16_t def_;        /* +0x24 defense-like stat, class-table word 2
                             (init 2000:0223; scaled /100 at 2000:f931).
                             LIKELY. */
    uint16_t mag;         /* +0x26 magic-like stat, class-table word 3
                             (init 2000:022c; scaled /75 at 2000:f956).
                             LIKELY. */
    uint16_t spd;         /* +0x28 speed-like stat, class-table word 4
                             (init 2000:0235; scaled /50 at 2000:f97b).
                             LIKELY. */
    uint16_t unk_2a;      /* +0x2a word: 0x1f/0 allies, 1/0 monsters.
                             GUESSED (level? always small). */
    uint16_t founding;    /* +0x2c word: 1 for the four starting allies
                             (init 2000:032c..0350 writes 1 to records 0..3),
                             0 for later recruits. LIKELY "founding party"
                             flag. */
    uint8_t  unk_2e;      /* +0x2e byte, always 0. Stored raw. */
    uint8_t  countdown;   /* +0x2f countdown decremented each month while
                             nonzero (month loop 2000:0623). CONFIRMED
                             (0 in all saves; LIKELY illness/training timer). */
    uint8_t  flag_30;     /* +0x30 byte, always 0. Stored raw. */
    uint8_t  flag_31;     /* +0x31 byte, always 0. Stored raw. */
    uint8_t  unk_32[2];   /* +0x32 two bytes, always 0. Stored raw. */
    uint8_t  active;      /* +0x34 = 1 for used records (init 2000:01d3).
                             LIKELY active-member flag. */
    uint8_t  sprite;      /* +0x35 sprite/graphic variant from ROM table
                             6000:00b1[class] (init 2000:01c9). LIKELY. */
    uint8_t  unk_36;      /* +0x36 byte (0/2/4 allies, 0 monsters). GUESSED. */
    uint8_t  unk_37[3];   /* +0x37..0x39 zero (init 2000:01d9..01e5). Raw. */
    uint8_t  warn_old_age;/* +0x3a old-age warning: 5 = past lifespan, 3 =
                             within ~16 month-units, 1 = within ~48, set by
                             the month loop (2000:05e0..061d). CONFIRMED
                             (0 in all saves: party far from lifespan). */
    uint8_t  flag_3b;     /* +0x3b = 1 for allies (init 2000:01f4), 0 for
                             monsters. LIKELY ally-side flag. */
    uint8_t  unk_3c[4];   /* +0x3c..0x3f always 0. Stored raw. */
} lsj_record_t;           /* 64 bytes */

/* One country record (48 bytes). 12 entries at work 0x1680 (slot+0xcc0).
 * Only entry 0 (the player's country) is used in observed saves. */
typedef struct {
    uint16_t funds;       /* +0x00 treasury word; low byte doubles as the
                             "country active" flag in the month loop
                             (2000:0642 skips entry if 0). LIKELY funds:
                             initial 5210 from ROM default record
                             (file 0x1600a0, init 2000:02c2); unchanged in
                             this playthrough (nothing bought/sold). */
    uint16_t ruler[6];    /* +0x02 ruler name, 6 Shift-JIS codes, no
                             terminator (ROM default 6 spaces; naming screen
                             writes 6 words at 2000:6081). CONFIRMED. */
    uint16_t unk_0e;      /* +0x0e word, always 0 (init skips it). Raw. */
    uint16_t age;         /* +0x10 country age, same years<<4|months packing
                             as characters (init ROMbyte<<4 at 2000:030a;
                             month loop 2000:064f +1/month, player entry
                             skipped). CONFIRMED (=160, static: player). */
    uint16_t unk_12;      /* +0x12 word mirrored into army slot word 1
                             (both track 53425->51624->49838 across battles).
                             LIKELY army strength / war footing. */
    uint16_t unk_14;      /* +0x14 word, always 0. Stored raw. */
    uint16_t unk_16;      /* +0x16 word, always 1 (init 2000:0326). Raw. */
    uint16_t unk_18;      /* +0x18 word, always 65 (init 2000:0332 = 0x41).
                             GUESSED (soldiers? food?). */
    uint16_t unk_1a;      /* +0x1a word, always 129 (init = 0x81). GUESSED. */
    uint16_t unk_1c;      /* +0x1c word, always 193 (init = 0xc1). GUESSED. */
    uint16_t unk_1e;      /* +0x1e word, always 0. Stored raw. */
    uint16_t unk_20;      /* +0x20 word: 0 until first victory, then
                             86->93->92 across battles. LIKELY battle-linked
                             counter. */
    uint16_t unk_22;      /* +0x22 word, always 0. Stored raw. */
    uint16_t unk_24;      /* +0x24 word: 0, then 4 during/after battles
                             (260 transient once). LIKELY battle state. */
    uint16_t unk_26;      /* +0x26 word, always 0. Stored raw. */
    uint8_t  unk_27;      /* +0x27 gate byte: the month loop only decrements
                             unk_29 when this is nonzero (2000:06ad).
                             CONFIRMED role; always 0 here. */
    uint8_t  unk_28;      /* +0x28 byte, always 0. Stored raw. */
    uint8_t  countdown;   /* +0x29 countdown (month loop 2000:06bd).
                             CONFIRMED role; always 0 here. */
    uint8_t  unk_2a;      /* +0x2a byte: 0, then 13 after victories.
                             LIKELY battle-linked counter. */
    uint8_t  warn_old_age;/* +0x2b old-age warning, same 5/3/1 levels as
                             characters (month loop 2000:066a). CONFIRMED
                             role; always 0 here. */
    uint16_t lifespan;    /* +0x2c age limit = age + 0xa0 at init
                             (2000:0311; 320 here). CONFIRMED. */
    uint16_t unk_2e;      /* +0x2e word, always 0. Stored raw. */
} lsj_country_t;          /* 48 bytes */

/* One army/battle record (32 bytes). 4 entries at work 0x18c0 (slot+0xf00).
 * Allocated by the recruit routine (2000:f4f3 scans 4 slots of 0x20 for a
 * free one). Slots 0..1 used in observed saves; 2..3 all zero. */
typedef struct {
    uint16_t transient0;  /* +0x00 transient word (0 in settled saves; holds
                             recruit scratch mid-battle). LIKELY. */
    uint16_t unk_02;      /* +0x02 mirrors country +0x12 exactly (53425/
                             51624/49838). LIKELY copied strength value. */
    uint16_t unk_04;      /* +0x04 word: 4/0. GUESSED. */
    uint16_t unk_06;      /* +0x06 word: 1921/0. GUESSED. */
    uint16_t unk_08[4];   /* +0x08..0x0e transient battle words. GUESSED. */
    uint16_t unk_10;      /* +0x10 word: 64 (slot 0) / 128 (slot 1).
                             LIKELY slot-kind tag. */
    uint16_t unk_12;      /* +0x12 word: 1/0. GUESSED. */
    uint16_t unk_14;      /* +0x14 word: 0/512. GUESSED. */
    uint16_t pos_0;       /* +0x16 word: 512, battle-transient. GUESSED
                             (unit positions/HP pairs with pos_1?). */
    uint16_t pos_1;       /* +0x18 word, battle-transient. GUESSED. */
    uint16_t pos_2;       /* +0x1a word, battle-transient. GUESSED. */
    uint16_t unk_1c;      /* +0x1c word: 256/0. GUESSED. */
    uint16_t unk_1e;      /* +0x1e word, always 0 here. Stored raw. */
} lsj_army_t;             /* 32 bytes; slot1 +0x02..0x0a hold formation
                             constants (4, 2049, 2113, 2177, 2241 = +0x40
                             steps, LIKELY unit slots). */

/* One save file (slot), 0x1000 bytes. */
typedef struct {
    uint16_t year;        /* +0x000 calendar year (1200 here); 0 = empty.
                             CONFIRMED: list panel prints it (2000:5c0d),
                             0 shows Empty (2000:5c02), month advance bumps
                             it capped at 9999 (2000:05a0). */
    uint8_t  month;       /* +0x002 month minus 1 (0..11). CONFIRMED: panel
                             shows +1 (2000:5c32); advance 2000:0593. */
    uint8_t  flag_003;    /* +0x003 high byte of the month word: bit 0 is a
                             one-time scene-branch flag, set from game start
                             (init 2000:00fa writes month word 0x0102) and
                             tested/set by scene code (2000:9825). LIKELY. */
    uint16_t player[7];   /* +0x004 ruler name, 7 SJIS codes, 0xffff end/pad.
                             CONFIRMED: list prints 6 with FFFF->space
                             (2000:fa72); naming writes work 0x0090->0x00d2
                             (2000:6099). Default アレク. */
    uint16_t second[7];   /* +0x012 second name, same encoding (default
                             レイリー). LIKELY: ROM defaults adjacent
                             (file 0x160040); no on-screen use found. */
    uint8_t  kingdom;     /* +0x020 home kingdom number, 1-based (1 =
                             キャスルロワ). CONFIRMED: panel indexes name
                             table d000:0a20+(n-1)*16 (2000:5c5b); stored
                             from kingdom select via work 0x1602
                             (2000:5100). */
    uint8_t  sel_index;   /* +0x021 selection-index byte. GUESSED: copied to
                             work 0x1600 by script handlers (2000:3f5e and
                             others), indexes ROM table 6000:0000
                             (2000:34a3), value 4 picks an alternate table
                             (2000:8d86); 0 in all observed saves. */
    uint16_t victories;   /* +0x022 battles won. CONFIRMED: battle-result
                             handler increments it (2000:23b1); 0->1->2->3
                             exactly at the three victory screens; =3 in
                             the verified save. (Also scratched mid-battle
                             at 2000:a880; settled value is the count.) */
    uint16_t story_step;  /* +0x024 main-story step index. CONFIRMED:
                             dispatcher calls table[step] at 2000:e45d
                             (jump table 2000:e471); 0->1 after reclaiming
                             the home kingdom (handler 2000:e49b also fires
                             event 0x10). */
    uint16_t evflags_a;   /* +0x026 event flags A (bits OR-accumulated by
                             event code 2000:e1d9..e2fc, tested 2000:00b7).
                             LIKELY; 0 in all observed saves. */
    uint16_t evflags_b;   /* +0x028 event flags B (bits OR-accumulated at
                             2000:e328..e451). LIKELY; 0 here. */
    uint16_t event_id;    /* +0x02a pending monthly event id. CONFIRMED: set
                             by story/event code (many `mov ...7987` stores
                             at 2000:e1de..e500, e.g. 0x10 after the
                             reclaim), executed at month start via table
                             8000:0870 then cleared (2000:d148..d154). */
    uint16_t unk_02c;     /* +0x02c word, always 0 (only init/save/load
                             touch work 0x00b4). Stored raw. */
    uint16_t story_flags; /* +0x02e story-event bits (OR-accumulated at
                             2000:9807, bit-scanned at 2000:402e).
                             CONFIRMED: bit 0 = home kingdom reclaimed
                             (0->1 exactly at the reclaim scene). */
    uint16_t evflags_c[8];/* +0x030..0x03f eight event-flag words, heavily
                             bit-tested by event code (2000:e1d1..e59d).
                             CONFIRMED role; [0] bit 0 = kingdom reclaimed
                             (0->1 at the scene); [4] = 1 from init,
                             3 after the reclaim (counter or bits, LIKELY);
                             rest 0 here. */
    lsj_record_t allies[30];  /* +0x040 30 ally records (4 used here). */
    lsj_record_t monsters[20];/* +0x7c0 20 monster records (8 used here). */
    lsj_country_t countries[12]; /* +0xcc0 12 country records (entry 0 =
                             player's; rest zero here). */
    lsj_army_t armies[4];     /* +0xf00 4 army/battle records (slots 0..1
                                 used; 2..3 zero). */
    uint16_t hours;       /* +0xf80 play-time hours, cap 999. CONFIRMED:
                             vblank timer 2000:0b58, panel 2000:5cc8. */
    uint16_t minutes;     /* +0xf82 play-time minutes. CONFIRMED (timer
                             2000:0b4b, panel 2000:5ca0; =12 in save). */
    uint16_t frames;      /* +0xf84 vblank ticks in this minute, 0..4499
                             (75/second; wraps at 0x1194=4500, 2000:0b3e).
                             CONFIRMED. */
    uint16_t save_count;  /* +0xf86 times saved, cap 999. CONFIRMED:
                             +1 per save at 2000:fd8d, panel 2000:5d09;
                             1,2,3 across the three observed saves. */
    uint8_t  unused[0x74];/* +0xf88..0xffb never written (writer skips).
                             CONFIRMED zero. */
    uint16_t salt;        /* +0xffc random salt from the RNG at work 0x003a
                             (x = byteswap(x*0x15)+1, 2000:0a2d), drawn per
                             save (2000:fe36). CONFIRMED. */
    uint16_t checksum;    /* +0xffe checksum (see header comment). CONFIRMED:
                             writer 2000:fe3f, boot check 2000:fe77. */
} lsj_slot_t;             /* 0x1000 bytes */

#endif
