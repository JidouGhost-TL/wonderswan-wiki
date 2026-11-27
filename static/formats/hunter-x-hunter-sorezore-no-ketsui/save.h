/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Hunter X Hunter: Sorezore no Ketsui, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Hunter X Hunter: Sorezore no Ketsui — save image layout.
 * Cart EEPROM 16 Kbit (2048 bytes): 4 slots x 202 bytes (0xCA) + unused.
 * Console internal EEPROM: registry record key 0x8001 (12 bytes at 0x0C).
 * No checksum anywhere: a cart slot is valid iff marker == slot+1 and
 * magic == AA55 (5000:70bc). Multi-byte integers are little-endian.
 * Confidence: confirmed = code + diff/screen proof; likely = code only
 * (constant across all saves); guessed = copy-only, meaning unknown. */
#ifndef SOREZORE_SAVE_H
#define SOREZORE_SAVE_H

#include <stdint.h>

#define SOREZORE_SLOT_LEN   202u   /* 0xCA bytes = 0x65 words */
#define SOREZORE_NSLOTS     4u
#define SOREZORE_MAGIC      0xAA55u
/* Slot byte offsets in the 2048-byte cart image (word addrs 0000/0065/00CA/012F x2): */
#define SOREZORE_SLOT_OFF(i) ((uint16_t)((i) == 0 ? 0x000 : (i) == 1 ? 0x0CA : (i) == 2 ? 0x194 : 0x25E))

typedef struct {
  uint8_t  marker;          /* +0x00 slot number + 1 (1 auto, 2-4 files); 0 = empty/deleted [confirmed: 5000:7117 writes [0704]+1, 5000:70bc checks marker-1==slot; diff] */
  uint8_t  state;           /* +0x01 game mode at save: 4 story scene, 5 area map, 0x0C save menu [confirmed: 5000:0000 switch; diff story/map/menu] */
  uint8_t  prev_state;      /* +0x02 previous game mode; story engine auto-saves only when 4/5 [confirmed: 4000:41ad/41b4; diff] */
  uint8_t  route;           /* +0x03 current pair 0-3 (0 = Gon & Killua) [confirmed: 5000:6d66 portrait/name; screen] */
  uint8_t  chapter[4];      /* +0x04 chapter per route, 0-based (0 = chapter 1) [confirmed: 5000:6d66 card; screen ch.1] */
  uint8_t  level[4];        /* +0x08 Nen level per route; new game 1,1,1,15 [confirmed: 5000:6d66 LV; 5000:8351; screen LV1] */
  uint16_t hp[4];           /* +0x0C HP per route; new game 20,20,20,300 [confirmed: 5000:6d66 HP; 5000:8351; screen HP20] */
  uint16_t stat_c[4];       /* +0x14 third per-route stat x100, max 9999; new game 0,0,0,10000 [likely: 5000:8351 values; COND kind 4 (4000:43df); constant] */
  uint8_t  scene_kind;      /* +0x1C scene kind 0-6 from chapter table [likely: 5000:24e5 sets, 5000:2c46 switches; constant 0] */
  uint8_t  area_index;      /* +0x1D area entry in chapter area table [likely: 5000:24e5/2da1; constant 0] */
  uint8_t  area_visited;    /* +0x1E one bit per area entry of current map [likely: 5000:2da1; constant 0] */
  uint8_t  unk_1f;          /* +0x1F unknown; only block copies touch it [guessed: zero in all saves] */
  uint16_t script_seg;      /* +0x20 story script segment; FFFF on area map [confirmed: 4000:414f; diff 6000/map] */
  uint16_t script_node;     /* +0x22 current script node; FFFF on map [confirmed: 4000:414b/41ca; diff every auto-save] */
  uint16_t node_arg;        /* +0x24 first word of node (FFFF/FFFE = end) [confirmed: 4000:4159; diff 0000/0001] */
  uint16_t text_rec;        /* +0x26 node text pointer for text printer [confirmed: 4000:4163; diff with node] */
  uint8_t  cond_result;     /* +0x28 last choice/condition result [likely: 4000:43df/42ca; diff 00/01] */
  uint8_t  cond_value;      /* +0x29 last condition compare value [likely: 4000:441c; diff 2A/2F/56] */
  uint16_t unk_2a;          /* +0x2A unknown; written with cond value, never read [guessed: zero in all saves] */
  uint16_t strip_pic;       /* +0x2C picture strip id, FFFF = none [likely: 4000:4176/b358; constant 0000] */
  uint16_t bg_pic;          /* +0x2E background picture id (000A town); FFFF = none [confirmed: 4000:417c/b4ee; diff+screens] */
  uint16_t portrait_l;      /* +0x30 left portrait id (0006 Gon); FFFF = none [confirmed: 4000:4182; diff shown/hidden] */
  uint16_t portrait_r;      /* +0x32 right portrait id; FFFF = none [confirmed: 4000:4188; diff 0000/0001/FFFF] */
  uint8_t  music;           /* +0x34 music id, replayed on load; FF = none [confirmed: 4000:418e/b226; diff 03/05/08] */
  uint8_t  sfx;             /* +0x35 last sound-effect id [likely: 4000:4194 from 043b; constant 1D] */
  uint8_t  flags_b[16];     /* +0x36 128 story flags (glossary etc.); COND kind 1 [confirmed: 4000:0636 base 0548; diff bits] */
  uint8_t  flags_a[128];    /* +0x46 1024 story flags, 256/route; COND kind 0 [confirmed: 4000:06b3 base 0558; diff bits] */
  uint8_t  cleared;         /* +0xC6 bit (1<<route) per finished route [likely: 5000:8623/26a1; zero] */
  uint8_t  option;          /* +0xC7 option menu toggle (XOR 1) [likely: 5000:7503; zero] */
  uint16_t magic;           /* +0xC8 AA55 when slot holds a save; 0 after delete [confirmed: 5000:7117 writes, 5000:70bc checks] */
} sorezore_slot_t;

typedef struct {
  sorezore_slot_t slot[SOREZORE_NSLOTS]; /* file offsets 0x000/0x0CA/0x194/0x25E (NOT contiguous) */
  /* NOTE: slots are not contiguous in the image (0xCA stride only for the
     first two gaps: 0x000,0x0CA,0x194,0x25E); use SOREZORE_SLOT_OFF(i).
     Bytes 0x328-0x7FF are unused, always zero [confirmed: all saves; no code path]. */
} sorezore_cart_t;          /* logical view only; parse via offsets, not this struct */

typedef struct {
  uint8_t  rank[7];         /* +0x00 recency rank per registry slot 1-7 (shared with other games) [likely: 4000:2611; diff] */
  uint8_t  unk_07[5];       /* +0x07 not written by this game [guessed: unchanged] */
  uint16_t key;             /* +0x0C record key 0x8001 = this game [confirmed: 5000:8592; diff] */
  uint8_t  game_id;         /* +0x0E 0x0F identifies this game [confirmed: 5000:8592; diff] */
  uint8_t  cleared;         /* +0x0F copy of cleared-routes bits [confirmed: 5000:8592/8623] */
  uint8_t  level[4];        /* +0x10 copy of the four route levels [confirmed: 5000:8592; diff] */
  uint8_t  spare[4];        /* +0x14 always zero [confirmed: 5000:8592 writes 0] */
} sorezore_ieep_record_t;   /* at ieep offset 0x00; game record body at 0x0C */
/* ieep 0x60-0x6F: console owner name (read via 4000:250a, never written) [confirmed: unchanged]. */

#endif
