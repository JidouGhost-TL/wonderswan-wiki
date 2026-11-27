/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digimon Adventure - Cathode Tamer (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image layout: Digimon Adventure - Cathode Tamer (WonderSwan, Japan).
 * Medium: 32 KiB cartridge SRAM. The game executes from this chip, so the
 * lower 0x6000 bytes are live work RAM and only 0x6000-0x7651 + 0x7800 are
 * the save proper. No use of the console's internal EEPROM.
 * All multi-byte integers are little-endian.
 * Confidence scale: confirmed (2+ evidence kinds) / likely (code or diff) /
 * guessed (shape/value only).
 */
#ifndef CATHODE_TAMER_SAVE_H
#define CATHODE_TAMER_SAVE_H

#include <stdint.h>

/* All structs below are byte-packed (fields are unaligned by design). */
#if defined(__GNUC__) || defined(__clang__)
#define CT_PACKED __attribute__((packed))
#else
#define CT_PACKED
#pragma pack(push, 1)
#endif

#define CT_SAVE_COPY0   0x6000u   /* first framed copy */
#define CT_SAVE_COPY1   0x6B29u   /* backup framed copy (stride 0xB29) */
#define CT_SAVE_DATA_LEN 0x0B1Fu  /* data bytes per copy (2847) */
#define CT_SAVE_GIFT    0x7800u   /* gift mailbox */
#define CT_DIGIMON_MAX  30        /* records in the list */
#define CT_DIGIMON_REC  0x48      /* bytes per record (72) */
#define CT_SPECIES      113       /* species ids 0..112 (0x71) */
#define CT_TRIGGERS     18        /* event trigger slots (0x12) */
#define CT_EVENTS_DONE  12        /* done flags (0x0C) */
#define CT_IDLIST       32        /* sorted id-list slots (0x20) */

/* One Digimon record (72 bytes). Only count records are used.
 * Record offsets below are HEX (e.g. +0x24 = byte 36). */
typedef struct {
    uint8_t in_use;      /* +0x00: 1 = holds a Digimon, 0 = empty. confirmed:
                            save pack copies list at RAM 0aca (d000:5513);
                            species refresh tests ==1 (d000:f30f);
                            natural save: record 0 = 1, rest 0. */
    uint8_t species;     /* +0x01: species id (2 in the natural save). confirmed:
                            refresh writes species_table[species]=2 (d000:f30f);
                            first Digimon created as species 2 (d000:ea25). */
    uint8_t rom_data[16];/* +0x02..0x11: fixed 16-byte creation block copied
                            from ROM (cacf:0000 via pointer table
                            cad2:0002/0004) when a Digimon is created
                            (d000:ea2e). Byte-match proven against the ROM.
                            Role guessed (base stats/default moves?).
                            confirmed origin, guessed role. */
    uint8_t unk_12_23[18];/* +0x12..0x23: unknown instance data (18 bytes).
                            Species-specific creation data is written by
                            f000:ccdd (offsets not mapped). guessed. */
    uint8_t steps_a;     /* +0x24: step counter A. confirmed: the only bytes
                            that differ between two natural saves of the same
                            game (1 -> 5) besides the CRC; rises while
                            walking (live RAM 0aee). */
    uint8_t steps_b;     /* +0x25: step counter B, always equal to A across all
                            191 saves checked. confirmed (diff). */
    uint8_t unk_26_47[34];/* +0x26..0x47: unknown instance data (34 bytes).
                            guessed. */
} CT_PACKED ct_digimon_t;

/* The 2847-byte saved data block (copy payload at 6003 / 6B2C).
 * Data offsets below are HEX bytes from the payload start. */
typedef struct {
    uint8_t  tag[16];            /* +000: game tag "ﾓﾝﾓﾝﾃﾞｼﾞﾓﾝ V002"
                                    (JIS X 0201 katakana + ASCII) from ROM
                                    c250:0004; load rejects a copy whose tag
                                    mismatches (d000:5741). confirmed. */
    uint8_t  resume_mode;        /* +010: how Continue resumes: 0 = normal
                                    terminal save (d000:7bc3), 1 = resume_setup
                                    path (f000:e749), 2 = special save
                                    (d000:a3e5). Tested by title (d000:5e3c)
                                    and battle code. confirmed. */
    uint32_t money;              /* +011: money, 0..99999999. likely: 32-bit
                                    add/subtract in f000:afdf and d000:c526
                                    with clamp to 99999999 (0x5F5E0FF);
                                    read by number-display code
                                    (f000:a4a0/b2db/b3ca). Always 0 in saves. */
    uint32_t battle_points;      /* +015: battle score, capped at 10000
                                    (0x2710). confirmed: +1 per scoring hit,
                                    +3 per KO in e000:c3d9; reset by story
                                    (d000:8d6c) and battle setup (e000:1d9a).
                                    Value 11 in the natural save. */
    ct_digimon_t digimon[30];    /* +019: 30 x 72-byte records (0x870).
                                    confirmed (d000:5513 copies from 0aca). */
    uint8_t  id_list[32];        /* +889: sorted id list, 0xFF past count.
                                    likely: append via d000:ecc4, bubble-sort
                                    + truncate via d000:ebc2; count in
                                    id_count; menu source (f000:a998).
                                    Seeded {2} at new game; story appends
                                    0/1 (d000:8d62/8df3). Entry meaning open. */
    uint8_t  id_count;           /* +8A9: entries used in id_list (max 32).
                                    confirmed as the count (INC/DEC/cap in
                                    d000:ecc4/ec58/ecc4, menu bound). */
    uint8_t  digimon_count;      /* +8AA: used records in digimon[] (max 30;
                                    f000:3f28 refuses at 30). confirmed:
                                    ++ on join (story/gift/join paths),
                                    -- on release (d000:ef9c), 0 at new game. */
    uint8_t  party_pick[3];      /* +8AB: current battle-party picks (slot =
                                    Digimon index, 0xFF = empty). likely:
                                    "pick 3" logic in f000:4db1 compares with
                                    party_lock and counts picks in picks_made;
                                    locked copy made by f000:4fd2. */
    uint8_t  picks_made;         /* +8AE: picks made so far, 0..3. likely
                                    (f000:4db1: ==3 advances, else reset). */
    uint8_t  unk_0a2e;           /* +8AF: unknown (RAM 0a2e). Set 0 at new
                                    game; no other code refs. unknown. */
    uint8_t  triggers[18];       /* +8B0: event triggers; 1 = run the matching
                                    story event. confirmed: tested ==1 across
                                    story/field code (d000:8d27/8a54/705c);
                                    new game sets slot 0. */
    uint8_t  capacity;           /* +8C2: max Digimon held (8 at new game;
                                    story/shop add 2/3/5). confirmed. */
    uint8_t  species_seen[113];  /* +8C3: per-species: 2 = owned (written by
                                    refresh d000:f30f), 1 = seen (likely;
                                    writer not found), 0 = unknown. confirmed
                                    for 2/0, likely for 1. */
    uint8_t  unk_13b2[73];       /* +934: unknown 73 bytes (RAM 13b2), all
                                    zero; no direct code refs. unknown. */
    uint8_t  species_x[113];     /* +97D: unknown 113 bytes (RAM 0a56), one per
                                    species like species_seen, all zero; no
                                    direct refs. guessed companion table. */
    uint8_t  battle_slots[216];  /* +9EE: 3 x 72-byte battle-party slots
                                    (RAM 0950/0998/09e0). likely: flag byte of
                                    each slot cleared at new game (f000:d5f5)
                                    and battle end (d000:62f6), OR-tested on
                                    the join path (f000:3f3b); all zero
                                    outside battle in all 191 states. */
    uint8_t  unk_0a36[11];       /* +AC6: unknown 11 bytes (RAM 0a36), all
                                    zero; no direct refs. unknown. */
    uint8_t  map;                /* +AD1: current map id (4 = terminal platform
                                    area; 0 at new game; field code tests
                                    0..10+). confirmed: transitions + story
                                    sets + live map 4->1 walked in play. */
    uint8_t  x;                  /* +AD2: X pixel position on the map (0x58 at
                                    the terminal). confirmed: INC/DEC on
                                    left/right (d000:82d2), 8 px per step
                                    (0x58->0x38 on 4 lefts), grid snap on
                                    resume (d000:6cfe). */
    uint8_t  y;                  /* +AD3: Y pixel position (0x48 at terminal).
                                    confirmed: DEC/INC on up/down, 8 px/step,
                                    snap on resume. */
    uint8_t  event_ids[18];      /* +AD4: per-trigger-slot event table.
                                    likely: identity 0..17 at new game;
                                    story setup (d000:8a54) overwrites 12
                                    slots with ids 0x10..0x1c when the
                                    matching trigger is set. */
    uint8_t  flag_2858;          /* +AE6: story flag (RAM 2858): 0 at new
                                    game, set 1 by story (d000:93fe/942f).
                                    likely. */
    uint8_t  events_done[12];    /* +AE7: 1 = story event played. confirmed:
                                    story (d000:8d27) tests ==0 then sets 1
                                    for all 12. */
    uint8_t  flag_2958;          /* +AF3: event flag (RAM 2958): 0/1, set by
                                    d000:aee4, tested by d000:8a54/8aea.
                                    likely. */
    uint8_t  unk_437c[20];       /* +AF4: unknown 20 bytes (RAM 437c):
                                    5F E3 3A then FF/00 fill; written during
                                    the intro; no direct refs. unknown
                                    (name-entry timing; see REPORT). */
    uint8_t  shop_level;         /* +B08: shop upgrade count 0..3 (RAM 2a10).
                                    likely: capped at 3, ++ on purchase in
                                    d000:c526 which also charges money and
                                    +5 capacity (d000:ca9a/caa2/caa6). */
    uint8_t  story_id;           /* +B09: story progress id: 0x1E new game,
                                    0x1F/0x20 set by story (d000:8d67/8df8);
                                    read by shop (d000:c6eb) and resume
                                    (f000:e8d7). likely. */
    uint8_t  stage_cursor;       /* +B0A: stage cursor 0..17 (RAM 0a2c).
                                    likely: wraps 0..17 on pad input
                                    (e000:a665), set 1..17 in field
                                    (d000:705c), indexes triggers on resume
                                    (f000:e729). */
    uint8_t  sub_cursor;         /* +B0B: sub cursor 0..N-1 (RAM 0a2a).
                                    likely: wraps on pad input (e000:a665),
                                    bumped around the f000:f620 save,
                                    branches resume (d000:5e3c/f000:e729). */
    uint16_t unk_0946[3];        /* +B0C: unknown 3 words (RAM 0946), always
                                    0; only the pack/unpack touch them.
                                    unknown. */
    uint16_t unk_133a[3];        /* +B12: unknown 3 words (RAM 133a), always
                                    0; only the pack/unpack touch them.
                                    unknown. */
    uint8_t  party_lock[3];      /* +B18: locked battle-party picks (mirror of
                                    party_pick). likely: f000:4fd2 copies
                                    party_pick -> party_lock on confirm;
                                    f000:4db1 requires lock == picks. */
    uint32_t play_counter;       /* +B1B: 32-bit counter (RAM 287e).
                                    likely: ++ in d000:9964 (while below
                                    70010) once trigger 13 is set; live flag
                                    2850 set past 70000. Always 0 in saves. */
} CT_PACKED ct_data_t;            /* sizeof = 0xB1F (2847). */

/* One framed copy on the cartridge (0xB25 used bytes + 4 pad = 0xB29). */
typedef struct {
    uint8_t  start;      /* 0x02. Copy without it is treated as empty. */
    uint16_t len;        /* always 0x0B1F. */
    ct_data_t data;      /* payload. */
    uint8_t  end;        /* 0x03. */
    uint16_t crc;        /* CRC-16/KERMIT (init 0) over len+data+end, low
                            byte first. Computed by d000:0580. */
} CT_PACKED ct_copy_t;    /* sizeof = 0xB25; next copy 0xB29 later. */

#if !defined(__GNUC__) && !defined(__clang__)
#pragma pack(pop)
#endif

#endif
