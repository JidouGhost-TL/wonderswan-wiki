/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Shaman King: Asu e no Ishi, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Shaman King - Asu e no Ishi — cartridge SRAM layout (32 KiB).
 * Two save slots of 0x99C bytes at 0x0020 and 0x09BC; each is 0x998 bytes of
 * RAM snapshot + 2 pad bytes (FF) + u16 check word. Check algorithm: for the
 * N little-endian words w[i] of a range, sum of (w[i] + i) mod 0x10000
 * (4000:01a2; slot: 0x4cd words, total: 0x99c words over 0x20-0x1357).
 * Confidence: confirmed = code + second evidence; likely = strong but partial;
 * guessed = weak/single evidence. Evidence cites code addrs (CS:IP) / diffs. */
#ifndef SHAMANKING_SAVE_H
#define SHAMANKING_SAVE_H
#include <stdint.h>

/* One character record (0x5C bytes). Party positions are copies of these. */
typedef struct {
    uint8_t  number;      /* 1-7 (record index+1). diff against a real save; ROM b000:6dde. confirmed */
    uint8_t  id;          /* portrait/party id (1,3,5,7,9,0B,0C; FF = empty pos).
                             Stored into member list by 4000:7856; read by
                             4000:04c6/0512 (FF = empty). confirmed */
    uint8_t  flags;       /* bit 0x80 = in active party (4000:ca9a rebuilds
                             party from records with it); other bits unknown.
                             diff: Yoh 0x80, rest 0. confirmed (bit 7) */
    uint8_t  element;     /* main element 0-4 = wood/fire/earth/metal/water.
                             Yoh 0 shown as wood on status screen. likely */
    uint16_t smp;         /* SMP points (Yoh 270 on screen). confirmed */
    uint16_t unk_06;      /* 0 for all; read paired with SMP at 4000:4985
                             (map tile-event code). guessed */
    uint16_t waza;        /* technique stat (Yoh 70 on screen). confirmed */
    uint16_t tai;         /* body stat (Yoh 60). confirmed */
    uint16_t kokoro;      /* mind stat (Yoh 85). confirmed */
    uint16_t gp;          /* guardian-spirit GP (Yoh 410). confirmed */
    uint16_t klass;       /* shaman class (Yoh 9 shown as rank 8; exact
                             value-to-rank map unknown). likely */
    int16_t  elvl[5];     /* element levels wood..water, signed
                             (Yoh 1,-3,0,-3,-3 on screen). confirmed */
    /* Base (unequipped?) copy of smp..elvl, 24 bytes; identical in all saves. */
    uint16_t b_smp, b_unk_06, b_waza, b_tai, b_kokoro, b_gp, b_klass;
    int16_t  b_elvl[5];   /* likely */
    uint8_t  collect_id;  /* +0x34: collection id linked to the 22-entry list
                             (FF = none): 4000:7c60 finds a record by it,
                             4000:d180 looks it up in list22. FF in saves. likely */
    uint8_t  skill_count; /* +0x35: number of special-move ids below (5/6).
                             Matches non-FFFF ids in every record; skipped by
                             carry-over load 4000:0306. likely */
    uint16_t skills[16];  /* +0x36: special-move ids, FFFF = empty; dropped by
                             carry-over load (message text at 4000:be7e). likely */
    uint8_t  unk_56;      /* +0x56: 5 for every character; kept on carry-over.
                             guessed */
    uint8_t  unk_57[3];   /* +0x57..0x59: 0. guessed */
    uint8_t  coord_x;     /* +0x5A: 0; read as a coordinate by map-object setup
                             4000:4685 (-> 0xdf0). guessed */
    uint8_t  coord_y;     /* +0x5B: 0; read with +0x5A by 4000:468e (-> 0xdf1).
                             guessed */
} sk_record_t; /* sizeof = 0x5C */

/* One save slot (0x99C bytes at 0x0020 / 0x09BC). */
typedef struct {
    uint8_t  save_no;     /* +0x00: save number (from counter 0x1422 low byte
                             at save time; 4000:01d1/01da); shown in slot list
                             (4000:04c6). diff 1/2/3/4. confirmed */
    uint8_t  scene;       /* +0x01: story scene 1-44, selects the slot-list
                             title from the ROM table at A000:D03A (file
                             0x3ad03a; entry 1 = 第1廻 初めてのバトル,
                             verified on screen). Set by script 4000:838e.
                             Only 1 seen in saves. likely */
    uint16_t hdr_02;      /* +0x02: OR-accumulated flags (4000:8734 ORs AX in;
                             read at 4000:860e/86b8/c593, 5000:b0b7); 0. guessed */
    uint16_t hdr_04;      /* +0x04: script-set word (4000:83b4: AH = DL);
                             tested == 0 by menu/display code (4000:90fc et
                             al.) to pick alternate graphics; 0. guessed */
    uint16_t carryover;   /* +0x06: 0xFFFF after game clear (5000:a90b for the
                             current slot), else 0; enables New Game+. likely */
    uint8_t  members[6];  /* +0x08: joined char ids, sorted, FF = free
                             (4000:7856 add, 7dc0 sort). diff: 01 FF... likely */
    uint8_t  members_pad[4]; /* +0x0E: FF filler from new game. confirmed */
    uint8_t  unk_12[4];   /* +0x12: zero; no readers found. guessed */
    uint16_t ev_count;    /* +0x16: event counter: ++ by map tile-event 0x30,
                             clamped at 999 (4000:4a39-4a45); 0. likely */
    uint16_t collect[22]; /* +0x18: 22-entry id collection, 0x00FF = empty;
                             low byte = id|0x80 (compared &0x7f), high byte
                             TBD. Ops: find 7ca6, remove+compact 7b04, count
                             cc6c, sort 7db1; linked from record+0x34. The
                             collected KIND (all empty so far) needs a later
                             save. likely (structure), guessed (kind) */
    sk_record_t party[4]; /* +0x44: party snapshot (rebuilt by 8b76+ca9a before
                             each save from records flagged 0x80). Slot used
                             iff a party id byte is outside {0,FF} (0512).
                             confirmed */
    sk_record_t roster[7];/* +0x1B4: all characters; at scene 1 == ROM table
                             b000:6dde (file 0x3b6dde) byte for byte. confirmed */
    uint8_t  world[0x70]; /* +0x438: RAM 0x0e80 block (script/global vars).
                             Known cells: +0x08 (0xe88: script counter, inc/dec
                             at 5000:95b4/9606), +0x19 (0xe99: script value),
                             +0x5A (0xeda: cleared-game place flags, stamped
                             by carry-over 4000:046a, tested 5040/47d4).
                             Rest TBD; needs later saves. guessed */
    uint8_t  hdr_copy[0x18]; /* +0x4A8: 2nd copy of slot bytes +0x00..+0x17
                             (save block 0x0e80+0x88 overlaps RAM 0x0ef0).
                             Always equal (diff save# changes both). confirmed */
    uint16_t map_no;      /* +0x4C0: current map/area (script 5000:9923, start
                             1); indexes the map table at 4000:443e. Only 1
                             seen. confirmed (role), one value seen */
    uint8_t  leader_id;   /* +0x4C2: map leader char id (map sprite selector:
                             4000:4284 scans roster for id match, 42eb/43d8
                             pass to 30ce); 1 = Yoh. likely */
    uint8_t  leader_hi;   /* +0x4C3: high byte (never written; 0). confirmed */
    uint16_t pos_x;       /* +0x4C4: map x (0x18-0xE8; d-pad 4000:436c-4391,
                             warp 5000:9943). diff moves. confirmed */
    uint16_t pos_y;       /* +0x4C6: map y (0x18-0x5C; 4000:43a7-43cb,
                             5000:9946). confirmed */
    uint8_t  unk_4c8[2];  /* +0x4C8: zeroed at new game (3fda/3fdf); no other
                             writers found. guessed */
    uint8_t  obj_id;      /* +0x4CA (RAM 0x544): current object/leader id,
                             stamped from record byte 1 at map setup (4682);
                             read at 49b5/49c9/49dd. 0 in saves. likely */
    uint8_t  obj_slot;    /* +0x4CB (RAM 0x545): map object-table slot index
                             (0xe10 + n*8 at 466d/48a9/4f29). 0. likely */
    uint16_t place_flags; /* +0x4CC: place/event bit flags (OR-set by script
                             4000:50ac, tested/set 5040 with map-marker
                             updates). 0 in saves. likely */
    uint16_t map_evflags; /* +0x4CE: map event flags: bit 7 = fresh-map marker
                             (set 0x80 at new game 3fea, tested 4621/478f,
                             cleared 4797); bits 0-4 OR-set by map events
                             (4b07), all-set tested (4b1d). likely */
    uint8_t  flags_area[0x4c8]; /* +0x4D0: RAM 0x054a-0x0a11 (story/event
                             flags?); all zero at scene 1. guessed */
    uint8_t  pad[2];      /* +0x998: never written (writer copies 0x998 only);
                             stays FF. confirmed */
    uint16_t check;       /* +0x99A: sum(word[i]+i) over the 0x4cd slot words.
                             Bad slot erased at power-on. confirmed */
} sk_slot_t; /* sizeof = 0x99C */

/* Whole cartridge SRAM image (32 KiB). */
typedef struct {
    uint8_t  head_zero[0x10];  /* 0x00: always 0 (format starts at 0x10).
                                  confirmed */
    char     sig[0x10];        /* 0x10: "- Shaman King !-" from ROM 4000:0000;
                                  mismatch at power-on (4000:0010) reformats
                                  everything. confirmed */
    sk_slot_t slot[2];         /* 0x0020 (記録1), 0x09BC (記録2). confirmed */
    /* NOTE: slot[1].check sits at 0x1356; struct layout matches the image. */
    uint16_t total_check;      /* 0x1358: same algorithm over 0x20-0x1357
                                  (0x99c words). Mismatch detected at power-on
                                  (5000:0c2c). confirmed */
    uint8_t  counters[200];    /* 0x135A: 200 script-event counters (RAM 0x0a20):
                                  ++ by script (4000:8396, saved at once),
                                  branched on (5000:bc04); unchecked, shared by
                                  both slots. All 0 so far; per-counter meaning
                                  needs later saves. likely */
    uint16_t save_counter;     /* 0x1422: saves ever made on this cartridge;
                                  ++ each save (4000:01d1). diff 1/2/3/4.
                                  confirmed */
    uint8_t  unused_ff[0x8d0]; /* 0x1424-0x1CF3: FF from format. likely */
    uint8_t  unused_zero[0x630c]; /* 0x1CF4-0x7FFF: always 0. confirmed */
} sk_sram_t; /* sizeof = 0x8000 */

#endif
