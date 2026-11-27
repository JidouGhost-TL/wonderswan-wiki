/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kyousouba Ikusei Simulation - Keiba, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Kyousouba Ikusei Simulation - Keiba (WonderSwan, Japan Rev 1).
 * Cartridge SRAM image, 32 KiB. The console EEPROM (.ieep) is unused.
 *
 * Layout:
 *   0x0000-0x02BD  header: unprotected roster/scratch (magic 0xACE6 at 0x0000)
 *   0x02BE-0x1EAB  save block, primary copy (7150 bytes, checksummed)
 *   0x1EAC-0x3FFF  work RAM (not part of the save; not read by the loader)
 *   0x4000-0x5BED  save block, backup copy (7150 bytes, checksummed)
 *   0x5BEE-0x7FFF  unused (zero)
 *
 * Checksum: sum (mod 0x10000) of 3574 little-endian u16 words starting at
 * block+2, stored at block+0. Magic u16 0xB2E6 at primary+2.
 * Loader (CS:IP 4000:9BD6): 0 = no save, 1 = primary ok, 2 = backup ok.
 * The game works directly on SRAM; the primary copy doubles as live state,
 * so mid-menu images often fail the primary checksum while the backup holds
 * the last real save. Save (4000:9BA7) recomputes both checksums and copies
 * primary -> backup.
 *
 * Text: JIS X 0201 katakana bytes 0xA1-0xDF, NUL-terminated, 0x20 = space.
 * Confidence per field: confirmed / likely / guessed (see the save map page on the wiki).
 */
#ifndef KEIBA_SAVE_H
#define KEIBA_SAVE_H
#include <stdint.h>
#include <stddef.h>

/* One 35-byte horse slot in the unprotected header (snapshots @0x008E,
 * race roster @0x01A6). Name + pad, then 17 data bytes. */
typedef struct {
  uint8_t  name[9];    /* katakana, NUL-terminated; 0xFF first byte = empty. confirmed */
  uint8_t  nul;        /* 0x00 terminator (when used). confirmed */
  uint8_t  pad20[8];   /* 0x20 fill. confirmed */
  uint8_t  data[17];   /* role per table (see the save map page on the wiki). guessed */
} __attribute__((packed)) keiba_hslot35;       /* 35 bytes */

/* One 49-byte rival record in the save block @0x0575 + 49*i (6 rivals). */
typedef struct {
  uint8_t  name[10];   /* katakana + 0x20 pad (no NUL). confirmed */
  uint8_t  pad20[8];   /* 0x20 fill. confirmed */
  uint8_t  zero;       /* 0x00. confirmed */
  uint8_t  stats[30];  /* rival ability/form bytes. unknown */
} __attribute__((packed)) keiba_rival49;       /* 49 bytes */

/* The checksummed save block (7150 bytes). Lives at 0x02BE and at 0x4000. */
typedef struct {
  uint16_t cksum;          /* +0x000 (0x02BE): sum of the 3574 words below. confirmed */
  uint16_t magic;          /* +0x002 (0x02C0): 0xB2E6. confirmed */
  uint8_t  bloodline[28];  /* +0x004 (0x02C2): flag table; 0x80-pattern gen1, 0x90 gen2. unknown */
  uint8_t  funds_hi;       /* +0x020 (0x02DE): funds = hi*10000 + funds_lo. confirmed */
  uint16_t funds_lo;       /* +0x021 (0x02DF): stable funds in ten-thousands of yen. confirmed */
  uint8_t  unk_02e1;       /* +0x023 (0x02E1): always 0x00. unknown */
  uint16_t gen_funds;      /* +0x024 (0x02E2): funds carried into this generation. likely */
  uint8_t  prize_tot_hi;   /* +0x026 (0x02E4): total prize high byte (x65536). likely */
  uint16_t prize_tot_lo;   /* +0x027 (0x02E5): lifetime prize money (ten-thousands). confirmed */
  uint8_t  prize_yr_hi;    /* +0x029 (0x02E7): this-year prize high byte. likely */
  uint16_t prize_yr_lo;    /* +0x02A (0x02E8): this-year prize money. likely */
  uint8_t  unk_02ea;       /* +0x02C (0x02EA): always 0x03. unknown */
  uint8_t  unk_02eb;       /* +0x02D (0x02EB): always 0x01. unknown */
  uint16_t week;           /* +0x02E (0x02EC): week counter; month=(w>>2)%12+1, wom=(w&3)+1. confirmed */
  uint8_t  race_class;     /* +0x030 (0x02EE): 0 debut .. 5 (from weeks+prize). confirmed */
  uint8_t  wflags[21];     /* +0x031 (0x02EF): weekly flags, copied to mflags monthly. unknown */
  uint8_t  zero0[0x6B];    /* +0x046 (0x0304): zero padding. confirmed(zero) */
  uint8_t  mflags[21];     /* +0x0B1 (0x036F): monthly flags. unknown */
  uint8_t  gap_0384[2];    /* +0x0C6 (0x0384): zeros. confirmed(zero) */
  uint16_t entered_race;   /* +0x0C8 (0x0386): pending race index, 0xFFFF = none. likely */
  uint8_t  raced;          /* +0x0CA (0x0388): 0xFF = never raced, 0x00 = raced. likely */
  uint8_t  calendar[32];   /* +0x0CB (0x0389): season race calendar (from first race). likely */
  uint16_t last_race;      /* +0x0EB (0x03A9): last-race info (0x1976 seen once). unknown */
  uint8_t  zero1[0xC4];    /* +0x0ED (0x03AB): zeros (1 byte race scratch at +0x1B1). unknown */
  uint8_t  race_b1;        /* +0x1B1 (0x046F): 0x03 after a race. likely */
  uint8_t  zero2[0x62];    /* +0x1B2 (0x0470): zeros. confirmed(zero) */
  uint8_t  race_b2;        /* +0x214 (0x04D2): 0x01 after a race. likely */
  uint8_t  wins;           /* +0x215 (0x04D3): always 0x00 in saves seen (win flags?). unknown */
  uint8_t  race_flag;      /* +0x216 (0x04D4): 0 idle / 1 entered / 2 ran. likely */
  uint8_t  zero3[4];       /* +0x217 (0x04D5): zeros. confirmed(zero) */
  uint8_t  weekly_sel;     /* +0x21B (0x04D9): weekly training/menu pick (bit values). guessed */
  uint8_t  save_trigger;   /* +0x21C (0x04DA): id of the event that last saved (1 = stable). likely */
  uint8_t  zero4[9];       /* +0x21D (0x04DB): zeros. confirmed(zero) */
  uint8_t  race_b3;        /* +0x226 (0x04E4): 0x91 after a race. unknown */
  uint8_t  zero5;          /* +0x227 (0x04E5): zero. confirmed(zero) */
  uint8_t  ped[5];         /* +0x228 (0x04E6): pedigree header bytes. unknown */
  uint16_t registry[32];   /* +0x22D (0x04EB): horse registry (~370s, 0x2000s, FFFF empty). likely */
  uint8_t  zero6[2];       /* +0x26D (0x052B): zeros. confirmed(zero) */
  uint8_t  ui[2];          /* +0x26F (0x052D): volatile UI scratch (0x3020 on stable screen). likely */
  uint8_t  postrace;       /* +0x271 (0x052F): 0x77 after a race, else 0. unknown */
  uint8_t  rest;           /* +0x272 (0x0530): rest weeks left (decrements monthly). likely */
  uint8_t  name[10];       /* +0x273 (0x0531): horse name, katakana NUL-terminated. confirmed */
  uint8_t  npad[8];        /* +0x27D (0x053B): 0x20 fill. confirmed */
  uint8_t  unk_0543;       /* +0x285 (0x0543): 0x00. unknown */
  uint16_t sire;           /* +0x286 (0x0544): sire id. likely */
  uint16_t dam;            /* +0x288 (0x0546): dam id. likely */
  uint8_t  age;            /* +0x28A (0x0548): horse age in years. confirmed */
  uint8_t  unk_0549;       /* +0x28B (0x0549): 0x01 gen1 / 0x00 gen2. unknown */
  uint8_t  weight;         /* +0x28C (0x054A): body weight = value + 400 kg. confirmed */
  uint8_t  coat;           /* +0x28D (0x054B): coat colour (05 bay, 0C black bay). likely */
  uint8_t  apt1;           /* +0x28E (0x054C): aptitude byte (per-horse constant). unknown */
  uint8_t  apt2;           /* +0x28F (0x054D): aptitude byte (per-horse constant). unknown */
  uint8_t  trait[2];       /* +0x290 (0x054E): trait seed (per-horse constant). unknown */
  uint8_t  unk_0550;       /* +0x292 (0x0550): 0x02. unknown */
  uint8_t  ability[31];    /* +0x293 (0x0551): ability/training stat bytes. unknown */
  uint8_t  fitness;        /* +0x2B2 (0x0570): condition/fitness (decays). likely */
  uint16_t career;         /* +0x2B3 (0x0571): weeks since generation start (= week-12). confirmed */
  uint8_t  zero7[2];       /* +0x2B5 (0x0573): zeros. confirmed(zero) */
  keiba_rival49 rivals[6]; /* +0x2B7 (0x0575): career rival horses. likely */
  uint8_t  retired[35];    /* +0x3DD (0x069B): retired-horse pedigree snapshot. likely */
  uint8_t  fill40[0x3F];   /* +0x400 (0x06BE): 0x40/0x00 fill up to the big table. confirmed */
  uint8_t  bigtab[260][23];/* +0x43F (0x06FD): 260 x 23-byte static table (FF + 0x0040s). unknown */
  uint8_t  meet[77];       /* +0x1B9B (0x1E59): race-meet/odds data (from first race). likely */
  uint8_t  tail[6];        /* +0x1BE8 (0x1EA6): tail bytes (part of checksum). unknown */
} __attribute__((packed)) keiba_block;             /* 7150 bytes */

/* Whole 32 KiB SRAM image. */
typedef struct {
  uint16_t hdr_magic;      /* 0x0000: 0xACE6 (boot check). confirmed */
  uint8_t  slots4[4][35];  /* 0x0002: four 35-byte slots, empty (FF) in saves seen. unknown */
  keiba_hslot35 stable[8]; /* 0x008E: training/retired horse snapshots. likely */
  keiba_hslot35 roster[8]; /* 0x01A6: race-day horse roster. likely */
  keiba_block low;         /* 0x02BE: primary save. */
  uint8_t  work[0x2154];   /* 0x1EAC: unprotected work RAM. unknown */
  keiba_block high;        /* 0x4000: backup save. */
  uint8_t  unused[0x2412]; /* 0x5BEE: zero. confirmed(zero) */
} __attribute__((packed)) keiba_sram;              /* 32768 bytes */

_Static_assert(sizeof(keiba_hslot35) == 35, "hslot");
_Static_assert(sizeof(keiba_rival49) == 49, "rival");
_Static_assert(sizeof(keiba_block) == 7150, "block size");
_Static_assert(sizeof(keiba_sram) == 32768, "sram size");
_Static_assert(offsetof(keiba_block, magic) == 0x002, "magic");
_Static_assert(offsetof(keiba_block, funds_hi) == 0x020, "funds_hi");
_Static_assert(offsetof(keiba_block, funds_lo) == 0x021, "funds_lo");
_Static_assert(offsetof(keiba_block, gen_funds) == 0x024, "gen_funds");
_Static_assert(offsetof(keiba_block, week) == 0x02E, "week");
_Static_assert(offsetof(keiba_block, race_class) == 0x030, "class");
_Static_assert(offsetof(keiba_block, entered_race) == 0x0C8, "entered");
_Static_assert(offsetof(keiba_block, race_flag) == 0x216, "race_flag");
_Static_assert(offsetof(keiba_block, registry) == 0x22D, "registry");
_Static_assert(offsetof(keiba_block, ui) == 0x26F, "ui");
_Static_assert(offsetof(keiba_block, name) == 0x273, "name");
_Static_assert(offsetof(keiba_block, sire) == 0x286, "sire");
_Static_assert(offsetof(keiba_block, age) == 0x28A, "age");
_Static_assert(offsetof(keiba_block, weight) == 0x28C, "weight");
_Static_assert(offsetof(keiba_block, career) == 0x2B3, "career");
_Static_assert(offsetof(keiba_block, rivals) == 0x2B7, "rivals");
_Static_assert(offsetof(keiba_block, retired) == 0x3DD, "retired");
_Static_assert(offsetof(keiba_block, bigtab) == 0x43F, "bigtab");
_Static_assert(offsetof(keiba_block, meet) == 0x1B9B, "meet");
_Static_assert(offsetof(keiba_block, tail) == 0x1BE8, "tail");
_Static_assert(offsetof(keiba_sram, stable) == 0x008E, "stable");
_Static_assert(offsetof(keiba_sram, roster) == 0x01A6, "roster");
_Static_assert(offsetof(keiba_sram, low) == 0x02BE, "low");
_Static_assert(offsetof(keiba_sram, work) == 0x1EAC, "work");
_Static_assert(offsetof(keiba_sram, high) == 0x4000, "high");
_Static_assert(offsetof(keiba_sram, unused) == 0x5BEE, "unused");

#endif
