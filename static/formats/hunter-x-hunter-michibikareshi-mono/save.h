/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Hunter x Hunter: Michibikareshi Mono, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* save.h — Hunter x Hunter: Michibikareshi Mono (WonderSwan) save format.
 *
 * Medium: 2048-byte cart EEPROM (16 Kbit, word-addressed). Four slots of
 * 0x13E bytes (0x9F words); each slot is a verbatim copy of RAM 0x0512-0x064F
 * written by 4000:8c39. Slot EEPROM word addresses come from the table at
 * 4300:5D3D (ROM file 0x348D3D): 0000 009F 013E 01DD.
 * Validity (4000:8bde): byte[0]-1 == slot AND word[+0x13C] == 0x55AA.
 * There is NO checksum. Bytes 0x4F8-0x7FF are never touched.
 * Internal (system) EEPROM is read (owner area, link registry) but never
 * written: identical at boot and across real saves made by playing.
 *
 * Confidence per field: confirmed = diff/display/code-proof; likely = code
 * use + plausible data; guessed = weak code hint only; unknown = nothing.
 */
#ifndef HXH_MICHIBIKARE_SAVE_H
#define HXH_MICHIBIKARE_SAVE_H

#include <stdint.h>

/* Packed: the EEPROM image has no alignment padding. */
#if defined(__GNUC__) || defined(__clang__)
#define HXH_PACKED __attribute__((packed))
#else
#define HXH_PACKED
#pragma pack(push, 1)
#endif

#define HXH_SLOT_LEN   0x13E  /* bytes per slot (0x9F words) */
#define HXH_SLOT_COUNT 4
#define HXH_EEPROM_LEN 2048
#define HXH_MAGIC      0x55AA

/* EEPROM word addresses of the slots (4300:5D3D). Byte offset = word * 2. */
static const uint16_t HXH_SLOT_WORDS[HXH_SLOT_COUNT] = {0x0000, 0x009F, 0x013E, 0x01DD};
/* Byte offsets: 0x000 AUTO SAVE, 0x13E FILE I, 0x27C FILE II, 0x3BA FILE III. */

typedef struct {
    uint8_t  marker;          /* +0x00 slot number + 1 (1..4); 0 = erased. [confirmed]
                                 8c39 writes [0821]+1; 8bde requires marker-1 == slot.
                                 Diff: 01/02/03/04 in written slots. */
    uint8_t  game_state;      /* +0x01 running state at save time (3 = map, 0x0A = save
                                 menu). [confirmed] Diff: 03 in AUTO, 0A in FILE I/II/III
                                 with otherwise identical data. */
    uint8_t  resume_state;    /* +0x02 state the game continues in after load (3 = map /
                                 story loop). [likely] Code: load path derives the running
                                 state from it; diff: 03 in every written slot. */
    uint8_t  month;           /* +0x03 in-game month, 8 or 9. [confirmed] Code: 7a71 rolls
                                 day 32 -> month 9 day 1. Display: load list shows 8月. */
    uint8_t  day;             /* +0x04 in-game day (31, then 1-4). [confirmed] Display:
                                 31日; code: 7a71 increments, a6e4 day table. */
    uint8_t  hour;            /* +0x05 current in-game hour. [confirmed] Display: map clock
                                 and load list (7 across real saves made by playing). */
    uint8_t  event_start_hour;/* +0x06 hour at the start of the last event; the clock is
                                 never set earlier than this. [likely] Code: story loop
                                 copies hour here after events and clamps to it. */
    uint8_t  minute;          /* +0x07 current in-game minute. [confirmed] Display: 00 in
                                 an early save, 13 in a later one; load list 8772 draws [08D7]. */
    uint8_t  event_start_min; /* +0x08 minute at the start of the last event. [likely]
                                 Code: story loop, pairs with +0x06. */
    uint8_t  time_points;     /* +0x09 points left today (start 100, day ends at 0).
                                 [confirmed] Diff: 100->37 across real saves made by playing; code: story
                                 loop subtracts [0523], COND 8 reads it. */
    uint8_t  hunter_points;   /* +0x0A Hunter route points 0-100. [likely] Code: COND 5
                                 (5000:0683), script writes; diff: 0->2->4 during play. */
    uint8_t  spider_points;   /* +0x0B Spider (Genei Ryodan) route points. [likely] Code:
                                 COND 6, COND 11 route compare; diff: 0 in all saves. */
    uint8_t  jenny_points;    /* +0x0C Jenny route points (never shown). [likely] Code:
                                 COND 7; diff: 0 in all saves. */
    uint8_t  location;        /* +0x0D map location id 0-11 (8 = 郊外 outskirts,
                                 9 = 下町 downtown). [confirmed] Diff: 8 in FILE I, 9 in
                                 FILE II/III; load list 8772 switch draws the name. */
    uint8_t  menu_index;      /* +0x0E location/event menu selection index. [likely] Code:
                                 4000:659c indexes tables 0651/065D/0661 with it to set
                                 character/event/time cost. */
    uint8_t  character;       /* +0x0F current character index. [likely] Code: 659c sets
                                 from [0651+n]; COND 2/3/4 index level/HP/money with it. */
    uint8_t  story_event;     /* +0x10 current story event index. [likely] Code: 659c sets
                                 from [065D+n], indexes the 6000:00D4 event table. */
    uint8_t  event_time_cost; /* +0x11 time points the current event costs. [likely] Code:
                                 659c sets from [0661+n]; story loop subtracts from +0x09. */
    uint8_t  levels[18];      /* +0x12 level of each of 18 characters. [likely] Code:
                                 battle store 5000:1fec writes, COND 2 reads; data 10-20. */
    uint16_t hp[18];          /* +0x24 HP of each of 18 characters, u16le. [likely] Code:
                                 1fec writes, COND 3 reads; data 200-400. */
    uint32_t money[18];       /* +0x48 money of each of 18 characters, u32le. [likely]
                                 Code: auction 7000:39a7 + slot 7000:6c96 u32 pattern,
                                 COND 4/12/13; data 30-2770000. */
    uint8_t  items[100];      /* +0x90 item / auction catalogue table. [likely] Code:
                                 new-game reset fills 0xFF entries from a ROM table
                                 (8211 via 4000:0594); auction reads it. */
    uint8_t  flags_b[13];     /* +0x0F4 event flag bank B (104 bits). [likely] Code:
                                 COND 1 bit test, base 0606. */
    uint8_t  flags_a[32];     /* +0x101 event flag bank A (256 bits). [likely] Code:
                                 COND 0 bit test, base 0613; diff: byte 1 goes 0->4->12
                                 as events set flags during play. */
    uint8_t  unknown_0x121;   /* +0x121 no reader/writer except the block copy; 0 in every
                                 save. [unknown] */
    uint16_t event_seg;       /* +0x122 script bank of the running event, FFFF = none.
                                 [confirmed] Diff: 0x6000 in an event auto save,
                                 FFFF on the map; code: event engine 5000:01f2. */
    uint16_t event_pos;       /* +0x124 position in the running event; FFFF on the map.
                                 [confirmed] Code: 5381 resumes the event when marker is
                                 1 and this is not FFFF; diff as event_seg. */
    uint16_t event_arg;       /* +0x126 event engine argument word. [likely] Code:
                                 5000:01f2 reads/writes it. */
    uint16_t text_record;     /* +0x128 current text record. [likely] Code: 5000:01f2
                                 writes, 5000:0523/0539 read. */
    uint8_t  cond_result;     /* +0x12A last story condition / choice result. [likely]
                                 Code: 5000:0683 writes COND results here; diff: 0/5. */
    uint8_t  cond_value;      /* +0x12B value used by the last condition. [likely] Code:
                                 5000:0683 loads the compare value here; diff: 10/11. */
    uint16_t unknown_0x12c;   /* +0x12C only block copies; 0 in every save. [unknown] */
    uint16_t scene_layers[5]; /* +0x12E background picture layers of the scene (5 words).
                                 [likely] Code: event engine commits work vars 0665-066B
                                 + music regs here before auto save (5000:0280); redraw
                                 5000:90f6 reads them. */
    uint8_t  state_064a;      /* +0x138 0 or 0x0F, set at new game. [guessed] Code:
                                 4000:a621/a651 write it; 0 in every save. */
    uint8_t  option_setting;  /* +0x139 value set in the options menu. [likely] Code:
                                 options menu 4000:8fd7 writes, 4000:9a33 reads. */
    uint8_t  link_bits;       /* +0x13A cleared-route bits from Hunter x Hunter: Sorezore
                                 no Ketsui. [likely] Code: 4000:a738 copies the console
                                 registry record (only if type 0x0F); COND 10 tests bits. */
    uint8_t  status_flags;    /* +0x13B bit 0 = day-4 route check done; bit 7 = reset the
                                 catalogue on load (new game). [likely] Code: story loop
                                 and 8211 catalogue reset. */
    uint16_t magic;           /* +0x13C 0x55AA (bytes AA 55) = file valid; 0 = erased.
                                 [confirmed] Code: 8c39 writes, 8bde requires; every
                                 written slot in 321 images. No checksum. */
} HXH_PACKED hxh_save_slot;  /* sizeof = 0x13E; RAM mirror is 0x0512-0x064F */

typedef struct {
    hxh_save_slot slots[HXH_SLOT_COUNT]; /* 0x000 AUTO, 0x13E I, 0x27C II, 0x3BA III */
    uint8_t unused[0x308];               /* 0x4F8-0x7FF: never addressed, zero */
} HXH_PACKED hxh_eeprom;                /* sizeof = 2048 */

#endif
