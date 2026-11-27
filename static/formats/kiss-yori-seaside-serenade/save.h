/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kiss yori...: Seaside Serenade, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save layout: Kiss yori ... Seaside Serenade (WonderSwan, cart SRAM).
 *
 * Medium: 64 Kbit battery-backed cartridge SRAM. Bytes 0x0000-0x0FFF are
 * work memory (screen/text buffers), not save data. The save area is
 * 0x1000-0x1F63: signature, header, four 0x300-byte files, one 0x300-byte
 * AUTO file, a 32-byte player profile and a 36-byte shared-settings block.
 * All multi-byte integers are little-endian. Confidence per field:
 * confirmed / likely / guessed (see the save map page on the wiki for evidence).
 */
#ifndef KSS_SAVE_H
#define KSS_SAVE_H

#include <stdint.h>

#define KSS_SIG "Kiss yori WS EDT" /* 0x1000, 16 bytes */
#define KSS_FILE_SIZE 0x300        /* one file / AUTO block */
#define KSS_WORDS_PER_FILE 384

/* Kana-name bytes: index into the hiragana table (ROM f000:4177 via
 * f000:4164). 0xFF = empty slot. Holes (unused indices) read back blank. */
#define KSS_NAME_EMPTY 0xFF

/* Slot-used bits at header 0x1010 (confirmed). */
#define KSS_USED_FILE1   0x01
#define KSS_USED_FILE2   0x02
#define KSS_USED_FILE3   0x04
#define KSS_USED_FILE4   0x08
#define KSS_USED_AUTO    0x10
#define KSS_USED_PROFILE 0x20

/* File header at SRAM 0x1000. */
typedef struct {
    char sig[16];        /* 0x1000 signature, checked at boot (confirmed) */
    uint16_t used_bits;  /* 0x1010 slot-used bits (confirmed) */
    uint16_t sum_file1;  /* 0x1012 u16 word sum of file 1 (confirmed) */
    uint16_t sum_file2;  /* 0x1014 u16 word sum of file 2 (confirmed) */
    uint16_t sum_file3;  /* 0x1016 u16 word sum of file 3 (confirmed) */
    uint16_t sum_file4;  /* 0x1018 u16 word sum of file 4 (confirmed) */
    uint16_t sum_auto;   /* 0x101A u16 word sum of AUTO (confirmed) */
    uint8_t sum_profile; /* 0x101C byte sum of 0x1F20-0x1F3F (confirmed) */
    uint8_t sum_shared;  /* 0x101D byte sum of 0x1F40-0x1F63 (confirmed) */
    uint16_t last_file;  /* 0x101E last hand-saved file number 1-4 (confirmed) */
} kss_header_t;

/* One save file (files 1-4 at 0x1020/0x1320/0x1620/0x1920, AUTO at 0x1C20).
 * Offsets below are relative to the block start. Each field is copied from
 * the RAM source noted; the loader (f000:06F7) copies them back. */
typedef struct {
    /* +0x000, 17 bytes from RAM 041F-042F. All zero except +0x010 (=4,
     * also in shared settings). Meaning unknown (guessed: game state). */
    uint8_t block_a[17];
    /* +0x011, 16 bytes from RAM 049A-04A9. Mostly 0/5; +0x01A rose 0->5
     * overnight (guessed: per-character values). */
    uint8_t block_b[16];
    uint8_t unk_021;     /* +0x021 from RAM 04AA (guessed) */
    uint8_t unk_022;     /* +0x022 from RAM 052D (guessed) */
    /* +0x023, 12 bytes: start of the 424-byte script-variable area
     * (RAM 052E-06D5). Bytes +0x02A/+0x02B advanced during a park event
     * (guessed: event progress / flags). */
    uint8_t story_vars_1[12];
    /* +0x02F: copy of the profile bytes at 0x1F20-0x1F25 (confirmed:
     * same RAM source 053A-053F, equal in every save). */
    uint8_t birth_month; /* +0x02F (likely) */
    uint8_t birth_day;   /* +0x030 (likely) */
    uint8_t blood_type;  /* +0x031: 1=A,2=B,3=O,4=AB (likely) */
    uint8_t hobby;       /* +0x032: 0x0A=reading (likely) */
    uint8_t profile_unk[2]; /* +0x033 (guessed) */
    /* +0x035 time of day: 0=morning (confirmed on screen), 1 after moving
     * to another place (likely: next part of day; glyph not observed). */
    uint8_t time_of_day;
    /* +0x036 day of summer, 1 = 7/22; date = July (21+day), rolling into
     * August/September (confirmed: code f000:59C9 + overnight diff). */
    uint8_t day;
    /* +0x037 place: 0 = own room, 1 = beach park (confirmed: both seen
     * on screen with matching values; picks picture in f000:57B8). */
    uint8_t place;
    /* +0x038, 404 bytes: rest of the script-variable area (RAM 0541-06D6).
     * Includes a ~160-byte run of 0xFF at +0x054 (unset flags), event
     * flags at +0x04C/+0x04D/+0x056 (changed on visiting the park).
     * Mostly unknown (guessed). */
    uint8_t story_vars_2[404];
    uint8_t name_family[5]; /* +0x1CC kana indices (confirmed) */
    uint8_t name_given[5];  /* +0x1D1 kana indices (confirmed) */
    /* +0x1D6, nine u16 from RAM 08EA-08FB. Words 0-3 are compared against
     * 150 by the name-display code (f000:3BA8/3C46/3C64/3C83): at/above 150
     * a heroine addresses the player by given name, else family name
     * (likely: per-heroine familiarity meters). Words 6-7 jump
     * unpredictably between saves (guessed: volatile script snapshot, not
     * familiarity); words 4-5 and 8 are zero everywhere (guessed). */
    uint16_t affinity[9];
    uint16_t unk_1e8[3]; /* +0x1E8 from RAM 0419-041E, zero (guessed) */
    uint8_t unused_1ee[18]; /* +0x1EE never written, zero (confirmed) */
    uint8_t block_e1[7]; /* +0x200 from RAM 0134-013A (guessed) */
    uint8_t block_e2[10]; /* +0x207 from RAM 014A-0153 (guessed) */
    uint8_t unk_211;     /* +0x211 from RAM 0155 (guessed) */
    /* +0x212 from RAM 0157-015D. Bit 0 of the last byte decides where the
     * screen position is restored from when the AUTO file loads
     * (f000:07C5) (guessed). */
    uint8_t block_e3[7];
    /* +0x219, 48 bytes from RAM 0300-032F: script-thread 0 state
     * (byte0=0x40 flag, +2=handler f000:46C2, +4/+6=position words).
     * The loader skips +0x219,+0x21B..+0x220 (confirmed addresses and
     * handler; position semantics likely). */
    uint8_t thread_state[48];
    uint8_t unused_249[183]; /* +0x249 never written, zero (confirmed) */
} kss_file_t;

/* Player profile at SRAM 0x1F20 (32 bytes, byte sum at 0x101C). */
typedef struct {
    uint8_t birth_month; /* month (likely: entered on profile screen) */
    uint8_t birth_day;   /* day (likely) */
    uint8_t blood_type;  /* 1=A,2=B,3=O,4=AB (likely) */
    uint8_t hobby;       /* 0x0A = reading (likely) */
    uint8_t unk[2];      /* set when the profile is confirmed (guessed) */
    uint8_t name_family[5]; /* kana indices (confirmed) */
    uint8_t name_given[5];  /* kana indices (confirmed) */
    uint8_t unused[16];  /* zero, still checksummed (confirmed) */
} kss_profile_t;

/* Shared settings at SRAM 0x1F40 (36 bytes, byte sum at 0x101D).
 * Rewritten on every file and profile save; checked on every load. */
typedef struct {
    /* 0x1F40 from RAM 042F-0435 (guessed). On load, bit 0 of the first
     * byte and the top 2 bits of the last byte are kept from RAM. */
    uint8_t block_a[7];
    /* 0x1F47 from RAM 06D7,06D8-06D9,06DA,06E6,0156,0154; defaults
     * 0,1,2,3,0,1,1 (guessed: configuration-menu options). */
    uint8_t options[7];
    uint8_t unused[22]; /* zero, still checksummed (confirmed) */
} kss_shared_t;

#endif
