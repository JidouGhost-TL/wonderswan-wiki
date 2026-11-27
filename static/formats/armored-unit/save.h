/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Armored Unit, from the JidouGhost-TL
 * ghidra-wonderswan research wiki.
 */
/* Armored Unit cartridge-SRAM save image.
 *
 * One save block lives at SRAM 0x1e00-0x1f5d (0x15e bytes) inside the 8 KiB
 * SRAM (seen by the CPU at segment 1000h). The game edits it in place; there
 * is no separate save routine. Everything below 0x1e00 is work memory rebuilt
 * at boot (proven: boot reads-before-write cover only 0x1e00-0x1f40).
 * The console internal EEPROM is unused (all zero, identical in every save
 * examined).
 * Protection: NO checksum. Only a 4-byte signature "MS" 01 03 at 0x1e00,
 * checked by 9000:17b6 against the ROM template at e42f:0000; on mismatch
 * 9000:1783 copies the 0x15e-byte template over the block and shows a
 * "save data initialized" message.
 */
#ifndef ARMORED_UNIT_SAVE_H
#define ARMORED_UNIT_SAVE_H

#include <stdint.h>

#define AU_SRAM_SIZE   0x2000u  /* 8 KiB cartridge SRAM (64 Kbit) */
#define AU_BLOCK_OFF   0x1e00u  /* save block offset in SRAM */
#define AU_BLOCK_LEN   0x015eu  /* save block length */
#define AU_REC_LEN     0x1du    /* one unit record */
#define AU_NTYPES      42       /* unit types 0x00-0x29 */
#define AU_NFILES      8        /* SAVE FILE1-8 */
#define AU_NSTAGES     16

/* One unit record (29 bytes). Record 0 at 0x1e3c = current opponent (rebuilt
 * at stage start by 8000:d82a; TP and marks forced to 0xff). Records 1-8 =
 * SAVE FILE1-8 (made on the unit screen by 8000:c874; cleared by writing
 * type = 0xff). Record 9 at 0x1f41 = duel guest (8000:c874 via 8000:b6d1=9). */
typedef struct {
    uint8_t type;        /* unit type 0-41; 0xff = empty slot.
                          * Picks class name (ROM unit table byte 0 ->
                          * KNIGHT/INSECT/ROOK/SEEKER/RANGER/PROTO) and pilot
                          * name (ROM 0xa779a + type*8, e.g. 0 = SHUNER).
                          * Evidence: 8000:ca3e write; 8000:b67e/b6ab scan;
                          * a real save's file1 = 00 shown as KNIGHT/SHUNER.
                          * Confirmed */
    uint8_t second_round;/* 0 = first 16 stages, 1 = second round (harder
                          * opponent table +16). Flipped by 8000:b5ec when the
                          * stage-16 mark is set (marks then reset). The
                          * opponent record keeps the template 00. Confirmed */
    uint8_t hp;          /* hit points. From ROM unit table +2. Confirmed */
    uint8_t eng;         /* energy. From ROM unit table +3. Confirmed */
    uint8_t tp;          /* upgrade points; stage mark earned is added on
                          * clear (8000:51d8/5207), capped at 99. Opponent
                          * records store 0xff. Confirmed */
    uint8_t equip[8];    /* equipment ids, 0xff = empty slot. Ids 0x00-0x18
                          * named in ROM at 0xa73e8 + id*8 (00 MOVE, 01 SONOR,
                          * 04 VULCAN, 0a STUN-G, ...). From ROM unit table
                          * +5..+12 at creation; no other writer. Confirmed */
    uint8_t marks[16];   /* best mark per stage 0-4 (0 = not cleared).
                          * Rank from battle outcome (+0x39: 0 = clean win ->
                          * 4/3, 1 = costly win -> 2/1) and a battle counter
                          * (+0x47 < 0x40 = fast). Kept only if better; 8000:
                          * b5ec clamps to 4. Opponent record = 0xff. The
                          * stage list shows the furthest non-zero mark
                          * (9000:1735). Confirmed */
} au_record;

/* Whole save block. */
typedef struct {
    uint8_t  sig[2];       /* 0x1e00 "MS". Confirmed */
    uint8_t  sig_ver[2];   /* 0x1e02 bytes 01 03. Any mismatch in the 4 bytes
                            * reformats the block. Confirmed */
    uint8_t  bgm_on;       /* 0x1e04 BGM switch (1 = on). Gated by 8000:008f;
                            * row 0 ("bgm") of option mode (8000:a696).
                            * Proven by play: toggling bgm off flips only this
                            * byte. Confirmed */
    uint8_t  se_on;        /* 0x1e05 sound-effect switch. Gated by 8000:009f;
                            * row 1 ("se"). Proven by play like bgm. Confirmed */
    uint8_t  ending_seen;  /* 0x1e06 set to 1 after the story ending
                            * (9000:1657); lets the mode cursor reach extra
                            * entries (8000:a5cc). Likely (never observed set;
                            * no natural save reached the ending) */
    uint8_t  mode;         /* 0x1e07 last mode chosen: 0 story, 1 trial,
                            * 2 duel, 3 options, 4 post-ending extra entry.
                            * From mode-menu cursor (8000:a101); 3 observed by
                            * entering option mode. 0-3 confirmed, 4 likely */
    uint8_t  last_won;     /* 0x1e08 1 after a stage is cleared (8000:5223),
                            * 0 when a stage starts (8000:d846), is lost
                            * (8000:500b/5010), or a mode is picked
                            * (8000:a104). Confirmed */
    uint8_t  stage;        /* 0x1e09 stage being played 0-15 (chosen unit's
                            * next stage; 8000:d843), 0x10 = all 16 cleared
                            * (9000:1631 or 9000:01b8), 0x13 = game over
                            * (8000:500b). 0x11/0x12 are handled by the boot
                            * dispatch (9000:00ee) but never written.
                            * Proven by play: GAME OVER flips 00 -> 13.
                            * Confirmed */
    uint8_t  active_file;  /* 0x1e0a file in use 1-8 (9 while duelling with
                            * the guest record); 0 before any file exists.
                            * 8000:ca2d/ca04; diff on file creation. Confirmed */
    uint8_t  unlock[42];   /* 0x1e0b-0x1e34 one byte per unit type: bit 7 =
                            * type can be picked (else X on the unit screen,
                            * 8000:bed3). Template opens 0-7, 13, 14; stage
                            * clear sets bit 7 for the stage's unit
                            * (8000:518c, table ROM 0xa79fa: stage 4->8,
                            * 8->9, 12->10, 16->11; ending->12 at 9000:162c).
                            * Types 15-41 are enemies, never unlocked.
                            * Confirmed */
    uint8_t  reserved[7];  /* 0x1e35-0x1e3b zero in the template and in every
                            * save examined; no code reference found.
                            * Unknown */
    au_record rec[10];     /* 0x1e3c + n*0x1d: 0 opponent, 1-8 files,
                            * 9 duel guest. Confirmed */
} au_save_block;

#endif /* ARMORED_UNIT_SAVE_H */
