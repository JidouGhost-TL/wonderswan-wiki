/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digital Monster D-Project, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Digital Monster D-Project, WonderSwan.
 *
 * One 1116-byte (0x45c) record, a byte copy of work RAM 0000:1fa4-23ff,
 * stored twice in cartridge SRAM (main at 0x3b20, backup at 0x7000), each
 * followed by a 32-bit byte sum. Three signature strings guard the image.
 * Everything else on the chip is scratch space, not save data.
 * Internal EEPROM is not used by this game.
 *
 * Evidence codes: code seg:off are verified disassembly addresses unless
 * noted; diffs between real saves made by plain play confirm the rest.
 */
#ifndef DPROJECT_SAVE_H
#define DPROJECT_SAVE_H

#include <stdint.h>

#define SRAM_SIZE        32768u
#define SAVE_REC_LEN     0x45cu
#define SAVE_MAIN_OFF    0x3b20u
#define SAVE_MAIN_SUM    0x3f7cu
#define SAVE_BACKUP_OFF  0x7000u
#define SAVE_BACKUP_SUM  0x745cu
#define SAVE_SIG1_OFF    0x3b10u   /* "DEGITAL MONSTER " (sic) */
#define SAVE_SIG2_OFF    0x3f80u   /* "SRAM 0628\0" */
#define SAVE_SIG3_OFF    0x7ff0u   /* "2002BANDAI/STING" */

/* Facing codes (confirmed: inputs mapped to values in diffs, sprites match):
 * 0 = up, 2 = right, 4 = down, 6 = left. */
#define FACING_UP     0u
#define FACING_RIGHT  2u
#define FACING_DOWN   4u
#define FACING_LEFT   6u

/* Time-of-day phase from the clock hour (confirmed, 7000:0309-0336):
 * hour 05-10 -> 0, 11-15 -> 1, 16-18 -> 2, otherwise -> 3. */
#define PHASE_MORNING  0u
#define PHASE_MIDDAY   1u
#define PHASE_EVENING  2u
#define PHASE_NIGHT    3u

#pragma pack(push, 1)

/* One Digimon: 92 bytes (0x5c). kind 0xff = empty slot. */
typedef struct {
    uint8_t  kind;          /* species id; 0xff empty. 0x15 seen (Botamon).
                               evidence: 2000:0b14 writes ff x8 on wipe;
                               9000:08f6/0911/0929 empty tests. confirmed */
    uint8_t  name[16];      /* nickname, 8 Shift-JIS chars (2 bytes each); seen as
                               "ボタモンあああ２" in a real save. used as dialogue text from
                               work 1fcd (9000:08fd). confirmed */
    uint8_t  name_end;      /* 00 after the name (seen in a real save). likely */
    uint8_t  stats[0x29];   /* +0x12..+0x3a: levels/health/attack/defense/speed
                               and similar (stat screen shows HP/POW/DEF/SPD).
                               seen in a real save: 00 00 02 00 00 a0 00 a0 00 0b 08 0a 00 00
                               01 08 16 16 0b 08 0a ... (+0x1b-1d and +0x24-26
                               hold the same triple 0b 08 0a; +0x22/23 = 16 16
                               may be current/max HP). no differential change
                               observed in play. guessed */
    uint8_t  growing_value; /* +0x3b: raised by growth_step (cap 99) when a
                               timer entry for this Digimon expires
                               (2000:0353). likely */
    uint8_t  growth_step;   /* +0x3c: amount added to growing_value (2000:0356).
                               likely */
    uint8_t  more[0x12];    /* +0x3d..+0x4e: unmapped. seen in a real save: 09 00 14 07 07 07
                               07 2f 04 04 00 00 00 00 00 02 00 00. guessed */
    uint16_t object_link;   /* +0x4f: work-RAM address of the on-screen object
                               for this Digimon (used as pointer at 2000:0323,
                               4000:15a5; seen as 0x104e in a real save). Saved as-is; only
                               meaningful while running. likely */
    uint8_t  tail[0x0b];    /* +0x51..+0x5b: unmapped, all 00 in saves seen;
                               +0x55 is cleared on removal (8000:058a). guessed */
} DigimonSlot;              /* sizeof = 0x5c */

/* Digimon timer: 7 bytes x 24. */
typedef struct {
    uint8_t  unk0[2];       /* +0..+1: never referenced by the timer tick or
                               the pointer fixup; 00 in saves seen. guessed */
    uint8_t  countdown;     /* +2: decremented each tick while state == 0
                               (2000:0334). likely */
    uint16_t state;         /* +3: must be 0 to tick; set to 0xff00 on expiry
                               (2000:0334). likely */
    uint16_t record_ptr;    /* +5: work-RAM address of the Digimon record
                               (0 = unused); shifted by -0x5c when an earlier
                               slot is removed (9000:7e06). likely */
} DigimonTimer;             /* sizeof = 7 */

/* Item entry: 2 bytes x 36. */
typedef struct {
    uint8_t  id;            /* item number (9000:7efb reads it). likely */
    uint8_t  count;         /* how many held; area entry grants count 1 each
                               (2000:3a79). likely */
} ItemEntry;

/* The 1116-byte save record. Work-RAM mirrors in parentheses. */
typedef struct {
    uint8_t  clock_hour;    /* +0x000 (1fa4): 0-23, new game 9 (2000:02e5,
                               2000:9b5f, 6000:5a8e). confirmed */
    uint8_t  clock_minute;  /* +0x001 (1fa5): 0-59 (2000:02d5). confirmed */
    uint8_t  clock_ticks;   /* +0x002 (1fa6): sub-minute counter; a minute passes
                               at 50/25/5 ticks per speed (2000:02bb, table
                               2000:03d5 = 32 19 05). confirmed */
    uint8_t  day_phase;     /* +0x003 (1fa7): phase from hour, see PHASE_*;
                               recomputed when 0 < area < 5 (7000:02e7), a
                               change triggers a scene update (2000:0368).
                               confirmed */
    uint8_t  clock_speed;   /* +0x004 (1fa8): 0-2, cycled by an option
                               (4000:0ea4), indexes the tick table. confirmed */
    uint16_t area;          /* +0x005 (1fa9): area number at save; 5 = bedroom.
                               Copied from live area 0c7a on save (9000:7b3d),
                               restored on load (2000:0a6b, 2000:92a6).
                               confirmed */
    uint16_t return_x;      /* +0x007 (1fab): player x remembered while area < 5
                               (7000:0059). likely */
    uint16_t return_y;      /* +0x009 (1fad): player y for the return point
                               (7000:005f). likely */
    uint8_t  return_facing; /* +0x00b (1faf): facing for the return point
                               (7000:0065). likely */
    uint8_t  player_name[17]; /* +0x00c (1fb0): Shift-JIS, 00-terminated; new
                               game fills full-width "PLAYER" (13 bytes from
                               ROM 2000:9b9f). seen as "あ" in a real save. Room for 8 chars +
                               NUL. likely */
    uint16_t player_x;      /* +0x01d (1fc1): pixels; new game 120 (2000:9b70);
                               diff between real saves: 200->168 walking left.
                               confirmed */
    uint16_t player_y;      /* +0x01f (1fc3): pixels; new game 224 (2000:9b76).
                               confirmed */
    uint8_t  player_facing; /* +0x021 (1fc5): see FACING_*. diffs across real saves: 2 at first,
                               6 after walking left, 0 after pressing up
                               (sprite faces away). confirmed */
    uint16_t partners[3];   /* +0x022 (1fc6): work-RAM address of each partner's
                               record (0x1fcc = slot 1), 0 = none. Shifted up
                               on removal (4000:1598, 8000:05b9), fixed by
                               -0x5c for later slots. seen as {1fcc,0,0} in a real save.
                               confirmed */
    DigimonSlot slots[8];   /* +0x028 (1fcc): 8 x 0x5c. Empty in saves seen
                               except slot 1. confirmed (slot layout; interior
                               confidences above) */
    DigimonTimer timers[24];/* +0x308 (22ac): all zero in saves seen. likely */
    ItemEntry  items[36];   /* +0x3b0 (2354): empty in saves seen. likely */
    uint8_t  streak;        /* +0x3f8 (239c): raised by 1 (cap 99) when flag
                               word 0706 bit 2 is set, else cleared to 0, then
                               the game saves (c000:3428; no save when already
                               99). Likely a win/result streak. likely */
    uint16_t grid;          /* +0x3f9 (239d): task progress, starts at 450
                               (2000:9b64), counted down one per step
                               (7000:143b), drawn as filled cells of a 28-wide
                               grid (7000:13bb). seen as 450 in a real save. likely */
    uint8_t  event_flags[0x58]; /* +0x3fb (239f): 704 story/event bits, flag n =
                               bit n%8 of byte n/8 (set: 5000:1231, clear-all:
                               5000:1220). Partner tutorial set flag 0x130
                               (diff between real saves). confirmed */
    uint8_t  tail[9];       /* +0x453: 00 in all saves seen. guessed */
} SaveRecord;               /* sizeof = 0x45c */

#pragma pack(pop)

#endif /* DPROJECT_SAVE_H */
