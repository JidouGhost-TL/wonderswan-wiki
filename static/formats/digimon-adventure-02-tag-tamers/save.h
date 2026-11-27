/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digimon Adventure 02 - Tag Tamers, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image: Digimon Adventure 02 - Tag Tamers, cart SRAM 32KB.
 * The game runs from SRAM; only 0x6000-0x7FFF is the save (two framed copies).
 * Copy stride 0xFE7; each copy: 02 | len u16le (=0x0FA7) | data[len] | 03 | crc_hi crc_lo | zero pad.
 * Data was packed from live vars by d000:7F65 into staging 1000:28BE (see decomp/save_game_d000_7f65.c).
 * CRC: CRC-16/KERMIT over (len bytes + data + 03), stored high result byte first (=KERMIT low byte first);
 *   code d000:04D8/0504, tables d000:0518/0618. Proven on every marked save x both copies.
 * Text: game charset 0x5A-0x87 katakana ア-ン, 0x88-0xA0 voiced ガ-ポ, 0xA1-0xA9 small ァ-ッ,
 *   0xAB ー, 0xFF terminator (verified against ROM strings, e.g. file 0x161272 ブイモン シンカ).
 *   The 16-byte tag is JIS X 0201 half-width katakana + ASCII, NUL-padded, from ROM file 0x1C55BA.
 */
#ifndef TAGTAMERS_SAVE_H
#define TAGTAMERS_SAVE_H
#include <stdint.h>

#if defined(__GNUC__)
#define TT_PACKED __attribute__((packed))
#else
#define TT_PACKED
#endif

#define TT_SAVE_LEN   0x0FA7  /* data bytes per copy (confirmed: CX=0xFA7 in d000:7F65/80B2) */
#define TT_STRIDE     0xFE7   /* copy 1 base 0x6FE7 - copy 0 base 0x6000 (confirmed: writer loop) */
#define TT_COPY0      0x6000  /* cart SRAM offsets */
#define TT_COPY1      0x6FE7

/* One 105-byte Digimon record (party, exchange, storage share the layout).
 * Live stride 0x69 everywhere (confirmed: packer lens, e000:74E3/7B98 loops, d000:DFB0 compaction). */
typedef struct {
    uint8_t  in_use;        /* +0x00: 1 = slot holds a Digimon, 0 = empty (confirmed: DFB0 compaction test, dump) */
    uint8_t  species;       /* +0x01: species number, BE=Veemon C5=Wormmon (confirmed: 7B98 init, dump) */
    uint8_t  unk02;         /* +0x02: unknown, 0 in saves (unknown: no code refs found) */
    uint8_t  name[6];       /* +0x03: name in game charset, FF-terminated (confirmed: 7B98 copies 6B from ROM; decodes) */
    uint16_t stat_cur0;     /* +0x09: current value A, 0x0120 (likely: HP-like; cur/max pair, same both partners) */
    uint16_t stat_max0;     /* +0x0B: maximum value A, 0x0120 (likely: see above) */
    uint16_t stat_cur1;     /* +0x0D: current value B, 0x0020 (likely: second points pair) */
    uint16_t stat_max1;     /* +0x0F: maximum value B, 0x0020 (likely: see above) */
    uint16_t stat2a_cur;    /* +0x11: 0x000E pair (likely: level-ish stat; guessed exact meaning) */
    uint16_t stat2a_max;    /* +0x13: 0x000E (likely) */
    uint8_t  stat2b_cur;    /* +0x15: 0x14 pair (likely) */
    uint8_t  stat2b_max;    /* +0x16: 0x14 (likely) */
    uint8_t  stat2c_cur;    /* +0x17: 0x32 Veemon / 0x2D Wormmon (likely: species-base stat pair; differs by species) */
    uint8_t  stat2c_max;    /* +0x18: same (likely) */
    uint16_t stat2d_cur;    /* +0x19: 0x0058 pair (likely) */
    uint16_t stat2d_max;    /* +0x1B: 0x0058 (likely) */
    uint8_t  fill_ff;       /* +0x1D: always FF, set for every slot at new game (confirmed: e000:74E3 writes 0xA13+s*69) */
    uint16_t flags;         /* +0x1E: bit 0x2000 set for starting partners (confirmed: d000:7B98 ORs 0x2000) */
    uint8_t  unk20;         /* +0x20: 2 for starting partners (confirmed written by 7B98; meaning guessed) */
    uint16_t species_prev;  /* +0x21: 00BD Veemon / 0000 Wormmon (confirmed written by 7B98; likely previous species) */
    uint16_t species_dup;   /* +0x23: mirrors +0x01 (confirmed: 7B98 sets BE/C5; dump) */
    uint8_t  growth[0x42];  /* +0x25-0x66: small values then FF fill (likely: learned moves/growth flags; 6 bytes differ by species) */
    uint16_t steps;         /* +0x67: step counter, +1 per field step while in party, cap 0x2D0 (confirmed: d000:F254 inc [bx+67h]; diffs) */
} TT_PACKED tt_mon; /* 0x69 bytes */

/* One 139-byte tamer record (Ryo at 4368, Ken at 43F3 live). */
typedef struct {
    uint16_t word0;         /* +0x00: cleared at new game, 0 in saves (guessed: money/points; no readers identified) */
    uint16_t word2;         /* +0x02: cleared at new game, 0 in saves (guessed: see above) */
    uint8_t  unk04[4];      /* +0x04-0x07: unknown, 0 (unknown) */
    struct TT_PACKED { uint16_t item; uint8_t count; } bag[33]; /* +0x08: item id (FFFF=empty) + count (confirmed: 74E3 init; Ryo 1,2 / Ken 4,0D) */
    struct TT_PACKED { uint8_t filler; uint8_t slot; } order[3]; /* +0x6B: party order pairs (0,slot) (confirmed: 74E3 sets; DFB0 swaps) */
    uint8_t  unk71[2];      /* +0x71-0x72: unknown, 0 (unknown) */
    uint8_t  area;          /* +0x73: area id (confirmed: 74E3 init 02/05; 9E08 warps rewrite it; diffs) */
    uint8_t  map;           /* +0x74: map id (confirmed: init 0E/0F; changes on room change 0E->04) */
    uint8_t  submap;        /* +0x75: sub-map (confirmed: init 02/01; 02->03 entering hub; diffs) */
    uint8_t  unk76;         /* +0x76: 03/02 (confirmed saved+walked; exact role guessed: zone/layer) */
    uint8_t  x;             /* +0x77: tile X (confirmed: 972E/9E08 inc/dec writers; diffs with walking) */
    uint8_t  y;             /* +0x78: tile Y (confirmed: same writers; diffs) */
    uint8_t  unk79;         /* +0x79: 0 (unknown; cleared at new game) */
    uint8_t  facing;        /* +0x7A: facing 0=N 1=E 2=S 3=W (confirmed: 972E switch; diffs; trace writers 88C3/8BD4) */
    uint8_t  moving;        /* +0x7B: 1 while stepping, 0 at rest/saved (confirmed: 972E sets 1, 9E08 sets 0; 0 in all saves) */
    uint8_t  unk7c[9];      /* +0x7C-0x84: unknown, 0 (unknown; 0x82 read by field code) */
    uint8_t  name[6];       /* +0x85: tamer name in game charset, FF-term (confirmed: 7B98 copies; リョウ/ケン) */
} TT_PACKED tt_tamer; /* 0x8B bytes */

/* Exchange/server-room area, live 4486[207] (confirmed bounds: 74E3 clear len, packer len). */
typedef struct {
    uint8_t  count;         /* +0x00: entry count, 0 (likely: count of pending exchange entries) */
    uint8_t  unk01[9];      /* +0x01-0x09: unknown, 0 (unknown) */
    struct TT_PACKED { uint16_t id; uint8_t unk; } slot[3]; /* +0x0A: 3-byte entries, FFFF+00 = empty (confirmed: 74E3 sets FFFF) */
    uint8_t  unk13[3];      /* +0x13-0x15: unknown, 0 (unknown: between entries 4499 and records 449C) */
    tt_mon   mon[3];        /* +0x16: three 0x69 records, empty (likely: Digimon being received/returned) */
    uint8_t  tail[0xB6];    /* +0x151-0x206: unknown, 0 except flags below (unknown) */
    /* tail byte +0x1F1 (live 0x4677): bit 0x20 set at new game (confirmed: 74E3 ORs 0x20; meaning likely: unlock flags) */
} TT_PACKED tt_exchange; /* 0x207 bytes */

/* Save data block (TT_SAVE_LEN bytes), packed by d000:7F65. Staging offsets = data offsets. */
typedef struct {
    char     tag[16];       /* +0x000: "ﾃﾞｼﾞｱﾄﾞ02_V0001" JIS X 0201+NUL (confirmed: ROM 1C55BA; loader compares) */
    uint8_t  active_tamer;  /* +0x010: active tamer 0=Ryo 1=Ken (confirmed: index in F254/972E/9E08; 0 in saves) */
    tt_mon   party0[3];     /* +0x011: Ryo party, slot0 = Veemon (confirmed) */
    tt_mon   party1[3];     /* +0x14C: Ken party, slot0 = Wormmon (confirmed) */
    uint8_t  party0_count;  /* +0x287: Ryo party count (confirmed: F254 loop bound; DFB0 return; 1) */
    uint8_t  party1_count;  /* +0x288: Ken party count (confirmed: same; 1) */
    uint8_t  species0[0xE5];/* +0x289: per-species bytes, 0 (likely: seen/owned flags; 7B98 clears; debug fills 1) */
    uint8_t  species1[0xE5];/* +0x36E: same for Ken (likely) */
    uint8_t  unk09ba;       /* +0x453: unknown, 0 (unknown: only packer/unpacker reference it; never game logic) */
    uint8_t  unk09bb;       /* +0x454: unknown, 0 (unknown: same) */
    uint8_t  started;       /* +0x455: 1 once a game begun (confirmed: 7B88 sets 1; copied by menu code 6000:97E2/A95B) */
    tt_exchange exch;       /* +0x456: exchange area (likely role; structure confirmed by 74E3 init) */
    tt_tamer tamer0;        /* +0x65D: Ryo record (confirmed) */
    tt_tamer tamer1;        /* +0x6E8: Ken record (confirmed) */
    tt_mon   storage0[9];   /* +0x773: Ryo storage, 9 records empty (likely: box storage; stride confirmed) */
    uint8_t  gap[0x69];     /* +0xB24: NEVER FILLED by packer (confirmed: staging 33E2..344B skipped; stale/zero) */
    tt_mon   storage1[9];   /* +0xB8D: Ken storage, 9 records empty (likely) */
    uint8_t  tail[0x69];    /* +0xF3E-0xFA6: NEVER FILLED (confirmed: packer ends at staging 38FC; zero) */
} TT_PACKED tt_data; /* 0xFA7 bytes */

/* One framed copy on cart SRAM. */
typedef struct {
    uint8_t  start;         /* 0x02 (confirmed: writer/checker; missing = empty copy) */
    uint16_t len;           /* 0x0FA7 u16le (confirmed) */
    tt_data  data;          /* (confirmed layout above) */
    uint8_t  end;           /* 0x03 (confirmed) */
    uint8_t  crc_hi;        /* CRC high result byte first (confirmed: writer stores hi then lo) */
    uint8_t  crc_lo;        /* CRC low result byte (confirmed) */
} TT_PACKED tt_copy; /* 0xFAD bytes; followed by zero padding to next copy (0x3A after copy0, 0x6C after copy1) */

#endif
