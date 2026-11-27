/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Meitantei Conan - Nishi no Meitantei Saidai no Kiki,
 * from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image: Meitantei Conan - Nishi no Meitantei Saidai no Kiki, WonderSwan.
 * Medium: cartridge SRAM, 32 KiB battery-backed. Internal EEPROM (128 B) unused.
 * Validity: magic "WONDERSWANCONAN2" at 0x63e0 AND profile header at 0x2af0 != 0xFFFF
 * (boot check 2000:032a). No checksum anywhere.
 */
#ifndef CONAN_SAVE_H
#define CONAN_SAVE_H

#include <stdint.h>

#define CONAN_SRAM_SIZE   0x8000
#define CONAN_RECORD_SIZE 0x8c        /* 140 bytes: one person record */
#define CONAN_MAGIC       "WONDERSWANCONAN2"
#define CONAN_MAGIC_OFF   0x63e0

/* One person record: 70 x u16le char codes (0xFFFF = blank). Same layout for the
 * receive buffer, all 32 cast entries, all 20 friend slots, and the player profile.
 * Writer 2000:98ec / loader 2000:9816. */
typedef struct {
    uint16_t header;        /* +0x00: cast=case no / friend=FFFF empty,FFFE uncast,else role+case / profile=FFFE registered,FFFF none. confirmed */
    uint16_t family_name[5];/* +0x02: first name part, char codes. confirmed (diff:あいううう) */
    uint16_t given_name[5]; /* +0x0c: second name part. confirmed (diff) */
    uint16_t birth_day[2];  /* +0x16: day tens,ones (1-digit: digit,FFFF). confirmed (diff 31) */
    uint16_t birth_month[2];/* +0x1a: month tens,ones. confirmed (diff 12) */
    uint16_t blood_type;    /* +0x1e: 00AD=A,00AE=B,00BB=O,00E0=AB. O confirmed (screen O型); A/B letter-glyph order via rank display 2000:7a31, AB likely */
    uint16_t gender;        /* +0x20: low 00DD=male,00DE=female; bit15 set on own+exchanged records. female confirmed (screen おんな); male/flag likely */
    uint16_t phone[13];     /* +0x22: phone chars. confirmed (diff "4") */
    uint16_t memo[5][8];    /* +0x3c: 5 free-text lines x 8 chars; line 5 compared at boot (2000:03fa). likely (empty in saves) */
} conan_record_t;           /* sizeof = 0x8c */

typedef struct {
    conan_record_t recv;    /* 0x0000: link-receive buffer (2000:6c90 -> 2000:6b14). likely (zero in saves) */
    uint8_t  unused_0[0x0e00 - 0x008c];      /* zero. confirmed */
    conan_record_t cast[32];/* 0x0e00: notebook cast, from ROM 0x1e7dc (2000:57ab). confirmed (byte-equal ROM) */
    uint8_t  unused_1[0x80];                 /* 0x1f80: zero. confirmed */
    conan_record_t friends[20]; /* 0x2000: exchanged friends, FF = empty. likely (all empty in saves) */
    conan_record_t profile;     /* 0x2af0: player profile (slot 20). confirmed */
    uint8_t  unused_2[0x6000 - 0x2b7c];      /* zero. confirmed */
    uint8_t  suspend_ram[0x300];/* 0x6000: copy of RAM 0x0100-0x03ff (2000:6726/2000:c615). likely (zero in saves) */
    uint8_t  unused_3[0x89];                 /* 0x6300: zero. confirmed */
    uint8_t  chapter_rank[5];   /* 0x6389: best rank/chapter 4=A..0=E, FF=none (2000:01f0). likely */
    uint16_t progress;          /* 0x638e: story progress / chapter level (2000:05d2 tail, 2000:01f0). likely */
    uint8_t  case_rank[29];     /* 0x6390: rank/case 0-4 E..A (2000:022b). likely (all 0 in saves) */
    uint8_t  unused_4[3];                    /* 0x63ad: zero. confirmed */
    uint8_t  picture[37];       /* 0x63b0: picture flags 1=seen (2000:33c8/349f). likely (flag 0 confirmed by diff) */
    uint8_t  unused_5[0x0b];                 /* 0x63d5: zero. confirmed */
    char     magic[16];         /* 0x63e0: "WONDERSWANCONAN2". confirmed */
    char     suspend_marker[16];/* 0x63f0: same text while suspended (2000:6710 checks). likely (zero in saves) */
    uint8_t  board[42];         /* 0x6400: extra-mode 7x6 board, item no., FF=empty (2000:e5b4). likely */
    uint8_t  unused_6[0x8000 - 0x642a];      /* 0xFF fill. confirmed */
} conan_save_t;

#endif
