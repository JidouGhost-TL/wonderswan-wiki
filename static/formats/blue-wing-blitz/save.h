/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Blue Wing Blitz, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Blue Wing Blitz - cartridge SRAM save image layout (32 KiB).
 *
 * The game keeps its LIVE work data in battery SRAM too; the save itself is a
 * set of block copies made by script_op_save_game (f000:7df2) plus marker,
 * checksum and kind cells. Offsets below are SRAM offsets (= ES:offset with
 * ES = SRAM segment; linear address = 0x10000 + offset).
 * Evidence codes: CODE f000:xxxx = instruction address, DIFF = save diffs
 * across saves examined, SHOT = on-screen value, ROM = ROM table.
 */
#ifndef BLUE_WING_BLITZ_SAVE_H
#define BLUE_WING_BLITZ_SAVE_H

#include <stdint.h>

/* ---- one 16-byte unit/object record (64 in the table) ---- */
typedef struct {
  uint8_t flags;      /* +0x0: status/phase flags. 0x20 player-side bit; enemy rec 8 is
                         0x20 on even turns, 0x11 on odd (all 68 saves) -> carries the
                         side-to-move/phase state. 0x04/0x22 also seen. DIFF likely */
  uint8_t side;       /* +0x1: owner: 0x02 player aircraft, 0x01 enemy aircraft,
                         0xFF neutral/reserve slots. Unit 9 (building): 0x8A->0x0A
                         when destroyed, so bit 7 = intact. DIFF likely */
  uint8_t unk02[2];   /* +0x2: 0xFF 0xFF on aircraft, else varies. DIFF unknown */
  uint8_t unk04[2];   /* +0x4: 0 for unit 0; =index,index for units 1-8; 0x54,0x1B
                         for unit 9. Static during the stage. DIFF unknown */
  uint8_t unk06;      /* +0x6: 0x00 aircraft, 0x80 enemy, 0x50/0xC0 others. DIFF unknown */
  uint8_t fuel;       /* +0x7: per-turn countdown (48 at mission start, falls ~2/turn;
                         22 in verified save). Decremented by script_op_sub_var
                         (f000:544b). CODE+DIFF likely (countdown confirmed; "fuel" guessed) */
  uint8_t parts[4];   /* +0x8: four per-part condition values, 100 undamaged, fall after
                         battle (verified save: 75,68,90,50). Written by
                         script_op_copy_block (f000:824a). CODE+DIFF likely */
  uint8_t hp;         /* +0xC: overall condition/ammo pool: 200 start, 149 in verified
                         save; combat screen shows matching 200 for the 8mm gun.
                         CODE+DIFF+SHOT likely */
  uint8_t max_a;      /* +0xD: constant per unit (60 unit 0, 255 enemy). DIFF guessed */
  uint8_t max_b;      /* +0xE: constant per unit (20 unit 0, 6 enemy). DIFF guessed */
  uint8_t index;      /* +0xF: own record index n (record = 0x6000+16n). Unused records
                         are 0xFF-filled except this byte. CODE(f000:44a9)+DIFF confirmed */
} bwb_unit_t; /* 16 bytes */

/* ---- one 32-byte aircraft roster record (8 in the roster) ---- */
typedef struct {
  uint8_t index;      /* +0x00: own record index n. DIFF confirmed */
  uint8_t unk01;      /* +0x01: 0/1/2. DIFF unknown */
  uint8_t unk02[2];   /* +0x02: model-ish bytes (09 14, FF 15, ...). DIFF unknown */
  uint8_t reserved[12];/* +0x04: always 0xFF. DIFF confirmed */
  uint32_t index32;   /* +0x10: record index again as u32. DIFF confirmed */
  uint16_t stat_a;    /* +0x14: 300/1300/1000/1100/1500/2200/3600/0. DIFF guessed (price/stat) */
  uint16_t stat_b;    /* +0x16: 2000/1300/1650/2000/2200/3300/2000/0. DIFF guessed (price/stat) */
  uint8_t unk18[8];   /* +0x18: small per-record values. DIFF unknown */
} bwb_roster_t; /* 32 bytes */

/* ---- names: 16-byte slots, codes + 0x01 terminator, 0x00 padding ----
 * Single-byte codes pre-entry (ROM defaults); confirming a name prefixes each
 * byte with 0x20 (flag, renders the same glyph). Parser strips 0x20, stops at
 * 0x01. Partial kana map (screenshot reads, likely): 97=ki 77=i d6=a b7=ra
 * b1=mu a5=na bb=ro 9d=su dc=a(hiragana); 0x40 = space/padding (likely).
 * Full code->glyph table unknown. DIFF+SHOT+ROM. */
typedef uint8_t bwb_name_t[16];

/* ---- whole 32 KiB SRAM image ---- */
typedef struct {
  uint8_t  work[0x5FF0];   /* 0x0000: live work RAM (NOT save data, but the save's
                              source blocks 0x0200/0x0800/0x0F00 sit here).
                              CODE+DIFF confirmed */
  uint16_t save_kind;      /* 0x5FF0: last save kind: 0 none, 1 short, 2 full.
                              Written f000:7e6b/7f6f/a94c, read f000:a93b/boot.
                              CODE+DIFF confirmed */
  uint8_t  unused_5ff2[0x0E]; /* 0x5FF2: never touched, always 0. CODE+DIFF confirmed */
  bwb_unit_t units[64];    /* 0x6000: unit table, copy of work 0x0200-0x07FF top.
                              CODE(f000:7e87..7ebe)+DIFF confirmed */
  uint8_t  terrain[0x40];  /* 0x6400: static per-stage table (F0-F5/08-19 rows).
                              DIFF guessed */
  uint8_t  mission_a[0x42];/* 0x6440: mission script vars (mostly 0). CODE+DIFF
                              confirmed-copied, meaning unknown */
  uint8_t  counter_6482;   /* 0x6482: battle temp counter (0,2,4,7), cleared later.
                              CODE(f000:44a9/5414)+DIFF guessed */
  uint8_t  mission_b[0x31];/* 0x6483: more mission vars. unknown */
  uint8_t  progress8;      /* 0x64B4: +8 per battle (0,8,16,24). Written by
                              script_op_add_var (f000:5414). CODE+DIFF guessed */
  uint8_t  mission_c[0x7D];/* 0x64B5: more mission vars. unknown */
  uint8_t  ev_count;       /* 0x6532: 0->1->2 across stage events. DIFF guessed */
  uint8_t  ev_flag1;       /* 0x6533: 0->1 at first battle/event. DIFF guessed */
  uint8_t  ev_flag2;       /* 0x6534: 0->1 with the building event. DIFF guessed */
  uint8_t  mission_d[0xC1];/* 0x6535: more mission vars. unknown */
  uint8_t  turn;           /* 0x65F6: turn number (TURN nn/99 banner; 8 in verified
                              save). Incremented by script_op_add_var.
                              CODE+DIFF+SHOT confirmed */
  uint8_t  mission_e[9];   /* 0x65F7: mission vars. unknown */
  uint8_t  camp_vars[0x70];/* 0x6600: campaign vars, copy of work 0x0800-0x086F.
                              CODE confirmed-copied, meaning unknown */
  uint8_t  battle_vals[8]; /* 0x6670: per-unit battle values (FF pre-battle, then
                              4,4,2,4,2,3,4,4). CODE(f000:824a/8297)+DIFF guessed */
  uint8_t  camp_vars2[0x88];/* 0x6678: more campaign vars. unknown */
  bwb_roster_t roster[8];  /* 0x6700: aircraft roster, static during stage.
                              DIFF confirmed-layout, meanings guessed */
  uint8_t  roster_pad[0x100]; /* 0x6800: 32 zero bytes + 224 0xFF bytes once the
                              mission has started (all zero before); inside the
                              copied campaign block. DIFF guessed (empty
                              extension slots or padding) */
  bwb_name_t pilot_first;  /* 0x6900: pilot first name (here: 3 codes). DIFF+SHOT
                              confirmed (slot + terminator); glyph map partial */
  bwb_name_t pilot_last;   /* 0x6910: pilot last name (3 codes + 0x40 pads after
                              single-A confirm). Displayed with pilot_first.
                              DIFF+SHOT likely (NOT an aircraft name: a save
                              shows the pilot portrait while it is entered) */
  bwb_name_t pilot_presets[6]; /* 0x6920: unused default pilot names from ROM
                              table 0x1a2b24. ROM+DIFF confirmed-source, guessed use */
  bwb_name_t plane1_name;  /* 0x6980: aircraft 1 name (confirmed by comparing
                              saves). DIFF+SHOT likely */
  bwb_name_t plane2_name;  /* 0x6990: aircraft 2 name (confirmed by comparing
                              saves). DIFF+SHOT likely */
  bwb_name_t plane_presets[6]; /* 0x69A0: unused default aircraft names from ROM
                              table 0x1a2b5a. ROM+DIFF confirmed-source, guessed use */
  uint8_t  event_flags[0x100]; /* 0x6A00: event flags, copy of work 0x0F00-0x0FFF;
                              [4] 0->1 with the building event. CODE+DIFF
                              confirmed-copied, meanings guessed */
  uint8_t  bit_masks[0x100];   /* 0x6B00: bit-mask block, copy of 0x1000-0x10FF,
                              static during stage (map visibility?). Written via
                              bit-mode stores (f000:4452/4307). CODE+DIFF guessed */
  uint8_t  marker;         /* 0x6C00: 0x49 when the full save is valid, 0 while
                              being written. CODE+DIFF confirmed */
  uint8_t  checksum;       /* 0x6C01: sum8 of 0x6000-0x6C00 (0xC01 bytes, marker
                              included). CODE (f000:7f56..7f6b write,
                              f000:802a..803f / 818b..81a0 check) + recomputed
                              68/68. confirmed */
  uint8_t  unused_6c02[0x9FE]; /* 0x6C02: never touched, always 0. confirmed */
  uint8_t  short_data[0x400];  /* 0x7600: short save: copy of work 0x0800-0x0BFF.
                              CODE confirmed; never filled in play (all zero) */
  uint8_t  short_marker;   /* 0x7A00: 0x49 when short save valid. CODE confirmed */
  uint8_t  short_sum;      /* 0x7A01: sum8 of 0x7600-0x7A00. CODE confirmed */
  uint8_t  tail[0x5FE];    /* 0x7A02: unused. DIFF confirmed */
} bwb_sram_t; /* 0x8000 bytes */
#endif
