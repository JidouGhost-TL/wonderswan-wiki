/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digimon Adventure 02 - D1 Tamers, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image layout: Digimon Adventure 02 - D1 Tamers.
 *
 * Medium: cartridge SRAM, 32 KiB. The working variables live in SRAM
 * 0x0000-0x5FFF (CPU segment 0x1000); the save itself is two identical
 * copies at 0x6000 and 0x6943 (stride 0x943 = 2371 bytes).
 *
 * Each copy: u8 start marker (02) | u16le body length (0x0903) |
 * 0x903-byte body | u8 end marker (03) | u16le CRC-16/KERMIT over
 * bytes copy+0x001..copy+0x906.
 *
 * Offsets below are relative to the start of one copy. The matching
 * working-RAM address (segment 0x1000) is noted per block; the save
 * writer (a000:adc1) gathers the body there from those addresses into
 * the buffer at 0x12670, and the loader (a000:aeca) copies it back.
 *
 * Confidence per field: confirmed / likely / guessed (see evidence).
 */
#ifndef D1TAMERS_SAVE_H
#define D1TAMERS_SAVE_H

#include <stdint.h>

#pragma pack(push, 1)  /* on-disk layout: no padding */

#define D1T_SAVE_COPY_A   0x6000u  /* first copy in cart SRAM */
#define D1T_SAVE_COPY_B   0x6943u  /* second copy in cart SRAM */
#define D1T_SAVE_STRIDE   0x0943u  /* copy size: 2371 bytes */
#define D1T_SAVE_BODY_LEN 0x0903u  /* body length: 2307 bytes */
#define D1T_PARTY_MAX     3        /* party slots */
#define D1T_STORED_MAX    9        /* stored records saved (a 10th exists in RAM, never copied) */
#define D1T_SPECIES_MAX   238      /* 0xEE species */
#define D1T_ITEMS_MAX     33       /* item list slots */
#define D1T_NAME_LEN      6        /* name bytes, game text code, 0xFF-padded */

/* One Digimon record (104 bytes, 0x68). Party records come from working
 * RAM 0x10978; stored records from 0x13AA6. The party is packed: empty
 * slots (in_use == 0) are compacted to the end by b000:3f09. */
typedef struct {
    uint8_t  in_use;        /* +0x00: slot used flag (1 = filled). confirmed: b000:3f09 tests +0 and compacts. */
    uint16_t species;       /* +0x01: species number (0xBE V-mon, 0xC5 Wormmon, 2 Agumon). confirmed: set by b000:3d29, status screens, seen-bit code c000:137b. */
    uint8_t  name[6];       /* +0x03: Digimon name in game text code, 0xFF-padded. confirmed: e000:9bb3 copies 6 bytes; status screens. */
    uint16_t h_cur;         /* +0x09: H (hit points) current. confirmed: status screens all 3 partners; species base set by b000:3b37; refilled by b000:4050. */
    uint16_t h_max;         /* +0x0B: H maximum. confirmed: same. */
    uint16_t a_cur;         /* +0x0D: A stat current. confirmed: 3 detail screens (38/32/18); b000:3b37/4050. */
    uint16_t a_max;         /* +0x0F: A stat maximum. confirmed: same. */
    uint16_t p_cur;         /* +0x11: P stat current. confirmed: 3 detail screens (14 each); b000:3b37/4050. */
    uint16_t p_max;         /* +0x13: P stat maximum. confirmed: same. */
    uint8_t  s_cur;         /* +0x15: S stat current. confirmed: 3 detail screens (20/20/10); b000:3b37/4050. */
    uint8_t  s_max;         /* +0x16: S stat maximum. confirmed: same. */
    uint8_t  x_cur;         /* +0x17: unknown byte stat current (50/45/40). encoding confirmed (current/max pair from species table b000:3b37, refilled b000:4050); meaning guessed (not shown on status screens). */
    uint8_t  x_max;         /* +0x18: unknown byte stat maximum. confirmed-encoding/guessed-meaning: same. */
    uint16_t d_cur;         /* +0x19: D (digi-points) current. confirmed: status screens (88/88/72); b000:50b5 derives, b000:4050 refills. */
    uint16_t d_max;         /* +0x1B: D maximum. confirmed: same. */
    uint8_t  unk_1d;        /* +0x1D: always 0xFF (set by b000:3a7c). confirmed-encoding/guessed-meaning. */
    uint8_t  status_flags;  /* +0x1E: status flag bits; masked at creation (b000:3b37), bit 0 cleared when stats refilled (b000:4050). likely. */
    uint8_t  unk_1f;        /* +0x1F: flag bits (masked with +0x1E at creation). guessed. */
    uint8_t  slot_state;    /* +0x20: 1 when created (b000:3d29), 2 once it joins at new game (e000:9bb3). likely record-state. */
    uint16_t prev_species;  /* +0x21: second species number (0xBD for V-mon, else 0); b000:3d29 first writes species-table value minus 1, new game overwrites. guessed (form it came from?). */
    uint16_t base_species;  /* +0x23: third species number, equals starting species. guessed (base/partner form?). */
    uint8_t  list_a[8];     /* +0x25: 8 bytes, all 0xFF (empty list; b000:3d29 fills 0xFFFF). guessed (move/technique list?). */
    uint8_t  growth_param;  /* +0x2D: species table byte 0x18 (4/14/8), set by b000:3b37. confirmed species-derived; meaning guessed. */
    uint8_t  unk_2e;        /* +0x2E: zero (b000:3d29). guessed. */
    uint8_t  unk_2f;        /* +0x2F: zero (b000:3d29). guessed. */
    uint8_t  unk_30;        /* +0x30: zero (b000:3d29). guessed. */
    uint16_t unk_31;        /* +0x31: 1 (b000:3d29 word). guessed. */
    uint16_t unk_33;        /* +0x33: zero (b000:3d29 word). guessed. */
    uint8_t  growth_stage;  /* +0x35: species table byte 0x19 minus 1 (0/1/7); used as growth-stage lookup key (b000:5045 via b000:50b5). likely growth/evolution stage. */
    uint8_t  evo_param;     /* +0x36: species-table-derived (2 for all starters, b000:3d29). likely evolution parameter. */
    uint8_t  unk_37;        /* +0x37: zero. guessed. */
    uint8_t  unk_38;        /* +0x38: zero. guessed. */
    uint8_t  evo_route;     /* +0x39: evolution-route match flag 0/1/2, computed by b000:523c at creation (1 for all starters). likely. */
    uint8_t  unk_3a[3];     /* +0x3A: zero. guessed. */
    uint8_t  list_b[16];    /* +0x3D: 16 bytes, all 0xFF (empty list; b000:3a7c). guessed (move/technique list?). */
    uint8_t  unk_4d;        /* +0x4D: zero (b000:3d29). guessed. */
    uint8_t  list_c[20];    /* +0x4E: 20 bytes, all 0xFF (empty list; b000:3d29). guessed (move/technique list?). */
    uint8_t  unk_62[4];     /* +0x62: zero in all saves. guessed. */
    uint8_t  steps;         /* +0x66: per-record walked-tiles counter; grows in lockstep in all records as the party walks (+3 for a 3-tile walk), still in menus. confirmed (diff across many saves plus a natural re-save). */
    uint8_t  unk_67;        /* +0x67: zero in all saves. guessed. */
} d1t_record; /* 104 bytes */

/* One full save copy (2371 bytes). */
typedef struct {
    uint8_t  start_marker;  /* +0x000: always 2; loader rejects the copy otherwise (a000:ad22). confirmed. */
    uint16_t body_length;   /* +0x001: always 0x0903. confirmed: a000:adc1/abd5/ad22. */
    uint8_t  magic[16];     /* +0x003: game ID "デジアド02_V0001": half-width katakana with separate voiced-mark bytes (0xDE) + ASCII + NUL, i.e. JIS X 0201 / Shift_JIS single-byte text, copied from ROM (857E:000E); the loader compares all 16 bytes but never displays them. confirmed. */
    d1t_record party[3];    /* +0x013: partner Digimon records, party slot order. confirmed. */
    uint8_t  party_count;   /* +0x14B: Digimon in party (3); inbox merge only while < 3 (a000:aeca). confirmed. */
    uint8_t  species_byte[D1T_SPECIES_MAX]; /* +0x14C: one byte per species; new game clears; a test path sets all to 1. guessed (per-species unlock state?). */
    uint8_t  gap_23a;       /* +0x23A: never written by the save routine (stale buffer byte, covered by checksum). confirmed: a000:adc1 copy map. */
    uint8_t  started;       /* +0x23B: set to 1 when a new game starts (e000:9ba3). likely "game started" flag. */
    uint8_t  unk_3868[14];  /* +0x23C: zero in all saves (first byte cleared at new game, c000:1263). guessed. */
    uint8_t  seen[60];      /* +0x24A: seen/registered marks, 2 bits per species (bit 1 of each pair = registered); new game registers species 2/0xBE/0xC5, map entry marks party (c000:137b), list built by d000:90a4. confirmed. */
    uint8_t  unk_38b2[9];   /* +0x286: zero in all saves. guessed. */
    uint16_t unk_377c;      /* +0x28F: zero in all saves; cleared at new game. guessed (BIT money candidate, unproven: no readers found, item screen shows 0). */
    uint16_t unk_377e;      /* +0x291: zero in all saves; cleared at new game. guessed. */
    uint8_t  unk_3780[4];   /* +0x293: zero in all saves. guessed. */
    struct { uint8_t cell; uint8_t slot; } formation[3]; /* +0x297: battle formation (cell number, party slot) x3; defaults (0,0),(0,1),(0,2); swapped with records by b000:3f09. confirmed: natural re-save diff + code. */
    uint8_t  unk_378a[2];   /* +0x29D: zero in all saves. guessed. */
    uint16_t items[D1T_ITEMS_MAX]; /* +0x29F: item list, 0 = empty; new game gives items 1 (D-3) and 2 (D-terminal). likely (code init + item screen; no variance in history). */
    uint8_t  item_count;    /* +0x2E1: items in the list (2). likely: same. */
    uint16_t list_37cf[51];                  /* +0x2E2: Second list of 51 words cleared at new game, zero in every natural save. guessed. */
    uint8_t  unknown_3835;                   /* +0x348: Unknown, zero in every natural save. guessed. */
    uint8_t  area_select;                    /* +0x349: Area/chapter selector; the map number is chosen from it (and from story progress). likely. */
    uint8_t  map_id;                         /* +0x34A: Current map number (0x0E at new game, 4 in the saved plaza). confirmed. */
    uint8_t  room_x;                         /* +0x34B: Room column on the current map (map table: map*35 + 8 + row*5 + column). confirmed. */
    uint8_t  room_y;                         /* +0x34C: Room row on the current map. likely. */
    uint8_t  player_x;                       /* +0x34D: Player position X inside the room (16-wide grid). confirmed. */
    uint8_t  player_y;                       /* +0x34E: Player position Y inside the room. confirmed. */
    uint8_t  unknown_383c;                   /* +0x34F: Unknown, zero in every natural save. guessed. */
    uint8_t  facing;                         /* +0x350: Player facing direction: 0 = up, 1 = right, 2 = down, 3 = left. confirmed. */
    uint8_t  flags_383e_3846[9];             /* +0x351: Unknown bytes, zero in every natural save. guessed. */
    uint8_t  unknown_3847;                   /* +0x35A: Set to 1 at new game. guessed. */
    uint8_t  unknown_3848;                   /* +0x35B: Unknown, zero in every natural save. guessed. */
    uint8_t  unknown_3849;                   /* +0x35C: Unknown, zero in every natural save. guessed. */
    uint8_t  unknown_384a;                   /* +0x35D: Unknown, zero in every natural save. guessed. */
    uint8_t  unknown_384b;                   /* +0x35E: Unknown, zero in every natural save. guessed. */
    uint8_t  unknown_384c;                   /* +0x35F: Set to 1 at new game. guessed. */
    uint8_t  story_progress;                 /* +0x360: Story progress counter; map choice compares it with 7, 0x16, 0x1A, 0x1F. likely. */
    uint8_t  flags_384e_3854[7];             /* +0x361: Unknown bytes, zero in every natural save (three cleared at new game). guessed. */
    uint8_t  event_flag_a;                   /* +0x368: Event flag set during a story dialog scene. likely. */
    uint8_t  event_flag_b;                   /* +0x369: Event flag set during an earlier story dialog scene. likely. */
    uint8_t  unknown_3857[2];                /* +0x36A: Unknown, zero in every natural save. guessed. */
    uint8_t  player_name[6];                 /* +0x36C: Player (tamer) name in the game's own text code, padded with 0xFF; holds the 3-byte default name in every natural save (partial code table: only 9 byt. likely. */
    d1t_record stored_records[D1T_STORED_MAX]; /* +0x372: Nine more 104-byte Digimon records (same size as the party records); new game clears the first byte of each (likely Digimon kept outside the party). guessed. */
    uint8_t  buffer_gap_2[104];              /* +0x71A: Not filled by the save routine: room for a tenth 104-byte record that is never copied (only nine of the ten records cleared at new game are saved); co. confirmed. */
    uint8_t  block_4894_head[16];            /* +0x782: 16 bytes set from the cartridge at new game (23 23 then zeros). guessed. */
    uint8_t  block_4894_mode;                /* +0x792: Cleared at new game. guessed. */
    uint8_t  block_4894_slots[9];            /* +0x793: Nine slots, 0xFF = empty. likely. */
    uint8_t  block_4894_mid[218];            /* +0x79C: Unknown, zero in every natural save. guessed. */
    uint8_t  default_text_4988[13];          /* +0x876: Text in the game's own code (12 characters + 0xFF) copied from the cartridge at new game. guessed. */
    uint8_t  block_4894_tail[115];           /* +0x883: Unknown, zero in every natural save. guessed. */
    uint8_t  block_390e_head[7];             /* +0x8F6: Unknown bytes cleared at new game. guessed. */
    uint8_t  dialog_subst;                   /* +0x8FD: Dialog text substitution index: picks the ROM string spliced into dialog at marker bytes. likely. */
    uint8_t  block_390e_rest[8];             /* +0x8FE: Unknown bytes cleared at new game. guessed. */
    uint8_t  end_marker;                     /* +0x906: Copy A end marker, always 3. confirmed. */
    uint16_t checksum;                       /* +0x907: CRC-16/KERMIT (reflected 0x1021, start 0, no final XOR) over bytes copy+0x001..copy+0x906 (length, body and end marker), stored low byte first. confirmed. */
    uint8_t  gap_a[58];                      /* +0x909: Not written by the save. confirmed. */
} d1t_save_copy; /* 2371 bytes */

#pragma pack(pop)

#if !defined(__cplusplus) && (__STDC_VERSION__ >= 201112L)
_Static_assert(sizeof(d1t_record) == 104, "record");
_Static_assert(sizeof(d1t_save_copy) == D1T_SAVE_STRIDE, "save copy");
#endif

#endif /* D1TAMERS_SAVE_H */
