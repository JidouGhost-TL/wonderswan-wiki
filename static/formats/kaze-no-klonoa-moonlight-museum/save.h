/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Kaze no Klonoa - Moonlight Museum, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Kaze no Klonoa - Moonlight Museum.
 *
 * Cartridge SRAM (8 KB used; emulator images are often 32 KB, rest zero):
 *   0000-0007  signature "KLONOA  "
 *   0008-003F  unused (wiped with the rest on signature mismatch)
 *   0040-0061  mid-vision record (32 bytes RAM 13E0-13FF + FEFE marker)
 *   0080-00BF  file slot 1 (60-byte progress record + FEFE marker)
 *   00C0-00FF  file slot 2 (same layout)
 *   0100-013F  file slot 3 (same layout)
 *   0140-017D  current-game record (same 60-byte layout, RAM 1480-14BB)
 *   017E-1FFF  unused
 * One routine saves/loads every block (4000:F332 / 4000:F302, AX = block 0-4
 * at 0040+AX*40h). No checksum: only the signature and the FEFE markers are
 * checked. Vision numbers are two hex digits: high = world 1-6, low = vision
 * 1-6; 61/62 are special time-attack visions; progress FF = all cleared.
 *
 * Console internal EEPROM (128 bytes, shared 7-entry table, this game = slot 1):
 *   0000-0006  per-slot LRU ages (byte N = age of slot N+1; 0 = just used)
 *   0007       header padding (high byte of word 3, always 0)
 *   0008-000B  reserved words 4-5 (never touched)
 *   000C-0017  this game's entry: key 0001 + 10 data bytes (from ROM 4000:ACA8)
 *   0018-005F  slots 2-7 (other games; zero here)
 *   0060-007F  outside the table; not written by this game (pre-existing data)
 */
#ifndef KLONOA_MUSEUM_SAVE_H
#define KLONOA_MUSEUM_SAVE_H

#include <stdint.h>

#define KLONOA_SIG "KLONOA  "
#define KLONOA_MARKER 0xFEFEu /* u16 little-endian on cart */
#define KLONOA_FRAMES_PER_SEC 75u
#define KLONOA_DEFAULT_BEST_TIME 270000u /* 60:00.00 at 75 fps */

/* 60-byte progress record (file slots 1-3 and current game).
 * RAM mirror: 01480-014BB. On cart at block+2. */
typedef struct {
    uint8_t stones_w1[6];   /* +00 best dream stones per vision 1-1..1-6 (0-30). Code 4000:ADC0-; diff: 0 (no clear observed). likely */
    uint8_t stones_w1_total;/* +06 best world-1 total (180 = all). Code 4000:ADE7-; likely */
    uint8_t file_number;    /* +07 slot index 0-2, stamped at save/load/erase (4000:F949/F75F/F75F), read back as cursor (4000:F434/F437). confirmed */
    uint8_t stones_w2[6];   /* +08 world 2 best per vision. Code 4000:ADC0 ((world-1)*8). likely */
    uint8_t stones_w2_total;/* +0E world 2 best total. likely */
    uint8_t progress;       /* +0F furthest vision unlocked (0x11 new game, FF all). Code 4000:AD56/AD8E-; diff: 0x11; shown on file screen (4000:F386). confirmed */
    uint8_t stones_w3[6];   /* +10 world 3 best. likely */
    uint8_t stones_w3_total;/* +16 world 3 best total. likely */
    uint8_t completion;     /* +17 bit n: world n+1 has all 180 stones (n=0..4); bit 5: all extras cleared. Code 4000:AE0F-; likely */
    uint8_t stones_w4[6];   /* +18 world 4 best. likely */
    uint8_t stones_w4_total;/* +1E world 4 best total. likely */
    uint8_t lives_carried;  /* +1F lives between visions (3 new game; from lives at clear). Code 4000:AD51/ADBD/AFDD/F3A6; diff: 0x03. confirmed */
    uint8_t stones_w5[6];   /* +20 world 5 best. likely */
    uint8_t stones_w5_total;/* +26 world 5 best total. likely */
    uint8_t extra_cleared;  /* +27 bit n: extra vision 6-(n+1) cleared. Code 4000:AD71-87 (set), 4000:F3B3 (count); all-clear needs exactly 0x1F (five visions). likely */
    uint8_t stones_x[6];    /* +28 extra-vision best per vision. Code 4000:ADC0 world 6. likely */
    uint8_t stones_x_total; /* +2E extra-vision best total. likely */
    uint8_t last_vision;    /* +2F last vision played. Code 4000:AED6-; likely */
    uint16_t best61_hi;     /* +30 best time vision 61 HIGH word (store order: hi first). Code 4000:AD39/AD3F/AE82-; diff: 0400 B01E. likely */
    uint16_t best61_lo;     /* +32 best time vision 61 LOW word; frames @75fps. likely */
    uint16_t best62_hi;     /* +34 best time vision 62 HIGH word. Code 4000:AD45/AD4B/AEA5-. likely */
    uint16_t best62_lo;     /* +36 best time vision 62 LOW word. likely */
    uint8_t settings;       /* +38 bits 0-2 from live settings RAM 1398 (4000:AEC8-); bits 1-2 copied to vision flags (4000:AFF7-). Bit meanings guessed. likely */
    uint8_t pad_3b;         /* +39 zeroed at new game (4000:AD25 loop tail); never used. likely */
    uint8_t uninit[2];      /* +3A NOT zeroed by new-game init (loop ends at +39); stale RAM copied verbatim; 0 after boot (reset clears RAM). likely */
} klonoa_progress_t; /* 60 bytes; _Static_assert below */

/* 32-byte mid-vision record. RAM mirror: 013E0-013FF. On cart at 0042-0061. */
typedef struct {
    uint8_t hearts;         /* +00 health (3 = full; reset to 3 at start/each death). Code 4000:AFD3/2767/A9C1-; diff: always 3. likely */
    int8_t lives;           /* +01 lives left, signed; below 0 = game over (marker cleared, no re-save). Code 4000:2763/278B; diff 3,2,1,0 then marker 0000. confirmed */
    uint8_t pad_02;         /* +02 stale RAM byte (RAM 13E2): no instruction in the ROM references it; 0 in all 192 saves. likely */
    uint8_t vision_flags;   /* +03 bit 0/7 from per-vision ROM tables (4000:23FB/2402), bits 1-2 from settings (4000:B005), checkpoint OR from live flags (4000:B114). Diff: 0. likely */
    uint16_t restart_x;     /* +04 checkpoint X (map tile << 4). Code 4000:B01A-; diff 0x03B0. likely */
    uint16_t restart_y;     /* +06 checkpoint Y. Code 4000:B022-; diff 0x0E40. likely */
    uint8_t taken[2];       /* +08 bit flags: pickups already consumed this vision ([0] heart-type 4000:A9BD, [1] bonus-type 4000:A949; bit# from object data). Zeroed at start (4000:AFA1-). Diff 0. likely */
    uint8_t scroll[10];     /* +0A checkpoint copy of scroll/camera vars RAM 13D0-13D9 (4000:B0BB), restored at resume (4000:B11A); defaults 0,0,0,0,0002,FFFF. likely */
    uint8_t taken_ckpt[2];  /* +14/15 taken[] snapshot at last checkpoint (4000:B0E0/B0E6); [1] refreshed at death (4000:276C). Diff 0. likely */
    uint8_t hearts_ckpt;    /* +16 hearts snapshot at checkpoint/death (4000:B0FE/AFD8/2767; always 3). likely */
    int8_t lives_ckpt;      /* +17 lives snapshot at checkpoint/death (4000:B104/AFE3/277B); tracks lives in diffs. confirmed */
    uint16_t stones_bits_lo;/* +18 collected-stone bitfield (stones 0-15) at checkpoint (from RAM 13DA, set 4000:A8B9). Bit order inferred; always 0. likely */
    uint16_t stones_bits_hi;/* +1A collected-stone bitfield (stones 16-31) at checkpoint (from RAM 13DC, set 4000:A8C5). likely */
    uint8_t stones_ckpt;    /* +1C stone count at checkpoint (from RAM 13DE, counted 4000:A8D9). Diff 0. likely */
    uint8_t flag_1d;        /* +1D in-vision flag, zeroed at start (4000:AF9E) and cleared (4000:1372), tested nonzero (4000:1058/11B7-); never observed nonzero. guessed */
    uint8_t entry_point;    /* +1E which vision entry to start from (1 = start; set 4000:F795/21F3/220C). Diff 1. likely */
    uint8_t vision;         /* +1F vision in progress (0x11 = 1-1; 61/62 never save). A save with this value resumes 1-1 with 0x11. confirmed */
} klonoa_midvision_t; /* 32 bytes */

/* One 64-byte SRAM block: marker + payload. */
typedef struct {
    uint16_t marker;        /* FEFE = valid, else empty. */
    union {
        uint8_t raw[62];
        klonoa_midvision_t mid;   /* block 0 only (bytes 0-31 used, 32-61 zero) */
        klonoa_progress_t prog;   /* blocks 1-4 (bytes 0-59 used, 60-61 zero) */
    } u;
} klonoa_block_t;

/* Whole SRAM save image (first 8 KB used). */
typedef struct {
    char sig[8];            /* 0000 "KLONOA  ". confirmed */
    uint8_t gap_0008[0x38]; /* 0008 unused. confirmed */
    klonoa_block_t mid;     /* 0040 block 0: mid-vision (bytes 34-61 = 0062-007F gap). confirmed */
    klonoa_block_t slot1;   /* 0080 block 1: file 1. confirmed (layout; empty in observed play) */
    klonoa_block_t slot2;   /* 00C0 block 2: file 2. confirmed */
    klonoa_block_t slot3;   /* 0100 block 3: file 3. confirmed */
    klonoa_block_t cur;     /* 0140 block 4: current game. confirmed */
    uint8_t gap_0180[0x80]; /* 0180 unused. confirmed */
    uint8_t rest[0x1E00];   /* 0200-1FFF unused (no code access; 0 in all saves). confirmed */
} klonoa_sram_t;

/* Console internal EEPROM: this game's region of the shared table. */
typedef struct {
    uint8_t ages[7];        /* 0000 LRU age per slot (byte N = slot N+1; 0 = just used, cap 6). Code 4000:EA31-; diff boot->after one use: 00 06*6. confirmed */
    uint8_t hdr_pad;        /* 0007 header padding (word 3 high). Always 0. likely */
    uint8_t reserved[4];    /* 0008 words 4-5, never touched. likely */
    uint16_t key;           /* 000C entry key, always 0001 (code 4000:AC65). confirmed */
    uint8_t data[10];       /* 000E entry data; byte 0 must be 03 (version check 4000:AC73); defaults from ROM 4000:ACA8. Purpose unknown. likely */
} klonoa_ieep_t;

typedef struct {
    klonoa_ieep_t game;     /* 0000-0017 */
    uint8_t other_slots[0x48]; /* 0018-005F slots 2-7 (zero here). likely */
    uint8_t foreign[0x20];  /* 0060-007F outside the table; pre-existing console data, identical before first boot. confirmed (not this game's) */
} klonoa_ieep_full_t;

_Static_assert(sizeof(klonoa_progress_t) == 60, "progress record");
_Static_assert(sizeof(klonoa_midvision_t) == 32, "mid-vision record");
_Static_assert(sizeof(klonoa_block_t) == 64, "save block");
_Static_assert(sizeof(klonoa_sram_t) == 8192, "SRAM image");
_Static_assert(sizeof(klonoa_ieep_t) == 24, "ieep game region");
_Static_assert(sizeof(klonoa_ieep_full_t) == 128, "ieep image");

#endif
