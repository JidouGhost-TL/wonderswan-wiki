/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digimon Ver. WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image layout: Digimon Ver. WonderSwan.
 * Medium: cartridge SRAM, 32 KiB. Live game state also lives in SRAM
 * (segment 0x1000); only the two framed copies below are checksummed and
 * loaded at boot. All multi-byte integers are little-endian unless noted.
 * Confidence per field: confirmed / likely / guessed (see evidence notes).
 */
#ifndef DIGIMON_VWS_HK_SAVE_H
#define DIGIMON_VWS_HK_SAVE_H

#include <stdint.h>

/* Packed: the structs map the save bytes exactly (no padding). */
#if defined(_MSC_VER)
#define DGHK_PACKED
#pragma pack(push, 1)
#else
#define DGHK_PACKED __attribute__((packed))
#endif

#define DGHK_SRAM_SIZE   0x8000
#define DGHK_COPY_A_OFF  0x7000  /* main copy: save menu + periodic autosave */
#define DGHK_COPY_B_OFF  0x7365  /* backup copy: rewritten once per game hour */
#define DGHK_COPY_LEN    0x361   /* framed bytes per copy (865) */
#define DGHK_DATA_LEN    0x35b   /* game-data bytes per copy (859) */
#define DGHK_GLOBALS_LEN 0x143   /* clock + global state (live 0x0ec8-0x100a) */
#define DGHK_PETS_LEN    0x218   /* 8 Digimon slots (live 0x0934-0x0b4b) */
#define DGHK_PET_STRIDE  0x43    /* bytes per Digimon slot (67) */
#define DGHK_PET_COUNT   8

/* Game text charset for pet names (see dg_pet.name): uppercase A-Z = 0x0c-0x25,
 * lowercase a-z = 0x26-0x3f. Confirmed: slot bytes 0d 34 39 26 32 34 33 read
 * "Botamon" (code d000:490c copies the name from the species table). */
#define DGHK_CHAR_A_UPPER 0x0c
#define DGHK_CHAR_A_LOWER 0x26

/* One Digimon slot (67 bytes). Live: 0x0934 + n*0x43; image: 0x0c95 + n*0x43;
 * save data: +0x143 + n*0x43. Stride confirmed by d000:490c (MUL 0x43). */
typedef struct {
    uint16_t status;          /* +0x00: 0 = empty slot; 8 or 0x6c when occupied
                                 (d000:490c). Bits tested by f000:1d07: 0x01
                                 paused/skip, 0x04 injured, 0x10 sick,
                                 0x80 asleep, 0x100/0x200 sleep/death paths,
                                 0x400 paused. likely (code only; all saves
                                 hold 0). */
    uint16_t counters[4];     /* +0x02: four counters, 0 at creation; read by
                                 battle-result code d000:b2d4/f000:7d18
                                 (divisions: win rate?). guessed. */
    uint16_t level;           /* +0x0a: set to 1 at creation (d000:4994).
                                 confirmed (code + dump shows 1). */
    uint8_t  unk_0c;          /* +0x0c: zero at creation (d000:49a9). guessed. */
    uint8_t  species;         /* +0x0d: species number, index into the 35-byte
                                 species table (d000:490c, f000:1d07); 0 =
                                 Botamon. confirmed (code + dump). */
    uint8_t  name[8];         /* +0x0e: name in game charset, zero-padded,
                                 copied from species table (d000:490c name
                                 loop). confirmed (dump reads "Botamon"). */
    uint8_t  name_end;        /* +0x16: 0xff marker after name (d000:490c).
                                 confirmed (code + dump). */
    uint8_t  age_days;        /* +0x17: +1 each time the clock reaches birth
                                 time, wraps after 99 (f000:1d07). likely. */
    uint8_t  species_val_02;  /* +0x18: copied from species table byte 2
                                 (d000:490c); 5 for Botamon. confirmed copy,
                                 meaning guessed. */
    uint8_t  hunger;          /* +0x19: hunger meter, drops on hunger timer;
                                 0 raises a call (f000:1d07). likely. */
    uint8_t  strength;        /* +0x1a: strength meter, drops on strength
                                 timer; 0 raises a call (f000:1d07). likely. */
    uint8_t  weight;          /* +0x1b: species base weight (table byte 0x17),
                                 never drops below it while asleep
                                 (d000:490c, f000:1d07); 5 for Botamon. likely. */
    uint8_t  birth_hour;      /* +0x1c: clock hour at creation (d000:490c
                                 reads 0x0ecb). confirmed (dump shows 12). */
    uint8_t  birth_min;       /* +0x1d: clock minute at creation (d000:490c
                                 reads 0x0eca). confirmed (dump shows 0). */
    uint8_t  unk_1e[3];       /* +0x1e: zero at creation, touched by status
                                 routines (f000:26a8). guessed. */
    uint8_t  species_val_18;  /* +0x21: copied from species table byte 0x18
                                 (d000:490c); 1 for Botamon. confirmed copy,
                                 meaning guessed. */
    uint8_t  meter_interval;  /* +0x22: random minutes between meter drops
                                 (d000:490c RNG, f000:1d07 reload). confirmed
                                 (differs per slot: 0x19 vs 0x27 + code). */
    uint8_t  hunger_countdown;/* +0x23: minutes until hunger drops (f000:1d07).
                                 likely (mirrors interval at creation). */
    uint8_t  strength_countdown; /* +0x24: minutes until strength drops. likely. */
    uint8_t  droppings;       /* +0x25: grows when droppings timer expires,
                                 capped at 10 (f000:1d07). likely. */
    uint8_t  droppings_timer; /* +0x26: minutes until next dropping: 25, or
                                 180 in one mode (d000:490c, f000:1d07).
                                 confirmed (dump shows 25 = 0x19). */
    uint8_t  unk_27;          /* +0x27: zero at creation. guessed. */
    uint8_t  quarter_counter; /* +0x28: decremented every 15 game minutes
                                 (f000:1d07 minute%15==0 path). likely. */
    uint8_t  care_mistakes;   /* +0x29: +1 when a call timer expires
                                 unanswered (f000:1d07). likely. */
    uint8_t  unk_2a[2];       /* +0x2a: zero at creation. guessed. */
    uint8_t  evo_min;         /* +0x2c: minutes left until evolution check;
                                 59 at creation (d000:490c, f000:1d07).
                                 confirmed (dump shows 0x3b). */
    uint16_t evo_hours;       /* +0x2d: hours left until evolution check,
                                 random at creation (d000:490c, f000:1d07,
                                 f000:34ae). likely. */
    uint8_t  call_timer1;     /* +0x2f: minutes to answer call 1 before a care
                                 mistake (f000:1d07). likely. */
    uint8_t  call_timer2;     /* +0x30: second call timer, same. likely. */
    uint8_t  unk_31;          /* +0x31: zero at creation. guessed. */
    uint16_t sick_time;       /* +0x32: minutes sick; over 360 is fatal
                                 (f000:1d07: 0x167). likely. */
    uint16_t sleep_time;      /* +0x34: minutes counted while asleep
                                 (f000:1d07 asleep branch). likely. */
    uint16_t injury_time;     /* +0x36: minutes injured; over 720 is fatal
                                 (f000:1d07: 0x2d0). likely. */
    uint8_t  species_val_1e;  /* +0x38: copied from species table byte 0x1e
                                 (d000:490c); 0x14 for Botamon. confirmed
                                 copy, meaning guessed. */
    uint8_t  evo_history[6];  /* +0x39: past species, [0] = starting species,
                                 0xff = none (d000:490c). likely (dump: 0
                                 then 0xff fill). */
    uint8_t  stage;           /* +0x3f: growth stage = species/14 for species
                                 < 56, else 4/5 (d000:490c). likely. */
    uint16_t unk_40;          /* +0x40: zero at creation. guessed. */
    uint8_t  unk_42;          /* +0x42: zero at creation. guessed. */
} DGHK_PACKED dg_pet;

/* Global state (0x143 = 323 bytes). Live: 0x0ec8-0x100a; image/save data +0. */
typedef struct {
    uint8_t  clock_subsec;    /* +0x00 (live 0x0ec8): sub-second 0-74; second
                                 passes past 74 (f000:1b4a). confirmed (varies
                                 across saves + code). */
    uint8_t  clock_sec;       /* +0x01 (0x0ec9): seconds 0-59. confirmed. */
    uint8_t  clock_min;       /* +0x02 (0x0eca): minutes; verified save shows
                                 12:02 on screen = bytes 02/0c. confirmed. */
    uint8_t  clock_hour;      /* +0x03 (0x0ecb): hours 0-23; new game 12
                                 (d000:5039). confirmed (12->13 diff + code). */
    uint8_t  clock_speed;     /* +0x04 (0x0ecc): added to subsec each tick
                                 (f000:1b43); 30 at new game. likely (code +
                                 constant 0x1e in all dumps). */
    uint16_t link_counters[4];/* +0x05 (0x0ecd): four counters, 0 at new game,
                                 read/written by link-cable code (e000:ba30,
                                 f000:5d87). guessed (always 0). */
    uint32_t hours_played;    /* +0x0d (0x0ed5): in-game hours since start
                                 (f000:1b94). confirmed (0->1 diff + code). */
    uint8_t  unk_11;          /* +0x11 (0x0ed9): zeroed at new game
                                 (d000:5039); no reader found. guessed. */
    uint8_t  progress_flags;  /* +0x12 (0x0eda): bit flags (bits 0x08/0x10
                                 seen), set by link code (e000:c9ab), tested
                                 by d000:c0e8 + others. guessed (always 0). */
    uint8_t  list_a[5];       /* +0x13 (0x0edb): 5 one-byte entries, 0xff =
                                 empty (d000:5039, e000:02a1, e000:119d).
                                 guessed (always 0xff). */
    uint8_t  list_b[5];       /* +0x18 (0x0ee0): 5 one-byte entries, 0 at new
                                 game (d000:5039, e000:c9ab). guessed. */
    uint16_t money;           /* +0x1d (0x0ee5): money; += gains capped at
                                 60000 (e000:c947 cap 0xea60), shop buy
                                 subtracts price (f000:8480); starts 0.
                                 likely (code; always 0 in saves). */
    uint8_t  items[30];       /* +0x1f (0x0ee7): 30 item entries, 0xff = empty
                                 (d000:5039 fill; shop f000:7848/83d5/841c).
                                 likely (code; always 0xff). */
    uint8_t  unk_3d;          /* +0x3d (live 0x0f05): zero; untouched by new-
                                 game setup. guessed. */
    uint8_t  table_c[10][25]; /* +0x3e (live 0x0f06): ten 25-byte entries; new
                                 game sets bytes 0-9 and 19-24 to 0xff
                                 (d000:5039). guessed. */
    uint8_t  table_d[11];     /* +0x137 (live 0x1000): eleven bytes, 0 at new
                                 game except last = 0xfc (d000:5039,
                                 f000:43ca/57ae/5b53/5d87). guessed. */
} DGHK_PACKED dg_globals;

/* Framed save copy (0x361 = 865 bytes) at 0x7000 (A) or 0x7365 (B).
 * Written by d000:6b61 (AX:BX = src, CX = len, DL = 0 A / 1 B);
 * checked by d000:6cb4 (0 ok, 1 bad start, 2 bad end, 3 bad CRC).
 * CRC = table CRC over length+data+end (copy+1 .. copy+0x35e, 0x35e bytes),
 * init 0, equals CRC-16/KERMIT byte-swapped, stored high byte first. */
typedef struct {
    uint8_t  start;           /* +0x00: always 0x02 (d000:6b99, 6cd2). conf. */
    uint16_t len;             /* +0x01: always 0x035b (d000:6ba4, 6ce2). conf. */
    dg_globals globals;       /* +0x03: 0x143 bytes (snapshot d000:5167). */
    dg_pet   pets[8];         /* +0x146: 8 x 0x43 bytes. */
    uint8_t  end;             /* +0x35e: always 0x03 (d000:6bd9, 6cf0). conf. */
    uint8_t  crc_hi;          /* +0x35f/+0x360: check value, hi first
                                 (d000:6bf0-6c0f). Recomputed OK on every
                                 framed copy observed. confirmed. */
    uint8_t  crc_lo;
} DGHK_PACKED dg_copy;

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

/* Compile-time layout checks (C11). */
#if __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(dg_pet) == 0x43, "dg_pet size");
_Static_assert(sizeof(dg_globals) == 0x143, "dg_globals size");
_Static_assert(sizeof(dg_copy) == 0x361, "dg_copy size");
#endif

#endif
