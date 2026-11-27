/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Umizuri ni Ikou!, from the JidouGhost-TL ghidra-wonderswan research wiki. */

/* Umizuri ni Ikou! save format.
 *
 * Medium: console internal EEPROM, 128-byte raw image (64 words).
 * The game owns ONE 12-byte entry (key 0x000A) in a 7-entry table shared
 * with other games. The entry holds a 7-byte packed progress record (the
 * continue password) plus a 0xAA validity marker.
 *
 * Evidence/addresses: decompiled save-code routines (segment f000).
 * Confidence per field: confirmed / likely / guessed (see comments).
 */
#ifndef UMIZURI_SAVE_H
#define UMIZURI_SAVE_H

#include <stdint.h>

/* ---- whole 128-byte internal-EEPROM image ---- */
typedef struct {
    /* 0x00-0x06: age of each shared-table entry, entry 1 first.
     * 0 = most recently used, max 6; all-zero is first reset to all-6.
     * Updated on every save/load of THIS game too. -- confirmed
     * (code f000:3ef1 age update, f000:3f88 oldest pick; diff blank->save:
     * 00 00.. -> 00 06 06 06 06 06 06, reproduced from the code) */
    uint8_t ages[7];
    /* 0x07: spare header byte, read and written back unchanged, never set
     * by this game. -- confirmed (code f000:3ef1/3f6d 4-word round-trip;
     * always 0 in every image) */
    uint8_t header_spare;
    /* 0x08-0x0B: padding up to the first entry (words 4-5, never touched by
     * the table library). Always 0. -- confirmed (diff: always 0) */
    uint8_t pad08[4];
    /* 0x0C-0x5F: the 7 shared-table entries, 12 bytes each (key word + 10
     * data bytes = 6 words). This game uses the entry whose key is 0x000A
     * (here entry 1); the rest belong to other games. -- confirmed
     * (code f000:3ec6 entry scan, f000:4014/3ff1 write/read) */
    struct {
        /* key word, little-endian; 0x000A = this game. The loader scans
         * entries 1-7 for it; the saver reuses it or takes the oldest
         * entry. -- confirmed (code f000:7e25 key setup, f000:3ec6) */
        uint16_t key;
        /* the 7-byte packed progress record, see umizuri_record below.
         * Stored plain (unscrambled); bytes are big-endian, most
         * significant first. -- confirmed (recomputed screen passwords
         * match screenshots on 3 natural saves) */
        uint8_t record[7];
        /* 2 unused bytes: copied from save-buffer bytes 0xEA5-0xEA6 that no
         * code ever fills; always 0. -- likely (code f000:7e22 10-byte
         * buffer, only 7+1 bytes set; diff: always 0) */
        uint8_t unused[2];
        /* validity marker: 0xAA when the entry holds a saved password. The
         * loader shows the stored password only if this is 0xAA.
         * -- confirmed (code f000:7e1d sets it, f000:9f58 checks it) */
        uint8_t marker;
    } entries[7];
    /* 0x60-0x7F: console owner data (name etc. from the console setup
     * menu). Never read or written by this game. -- likely (the owner
     * library calls f000:3dea-3e8f are never made by the game, only table
     * calls 0x0A/0x0B; diff: never changed) */
    uint8_t owner[32];
} umizuri_ieep;

/* ---- the 7-byte packed progress record (56 bits, big-endian) ----
 * bytes[0] is most significant, bytes[6] least. Bit 0 = LSB of bytes[6].
 * Pack order in code f000:a65f, unpack f000:a917. The 10-character screen
 * password is derived from these bytes, see below.
 *
 *  bits 0-4:   password key, random 8-31 drawn at each fresh pack; it
 *              scrambles the shown password so identical progress yields
 *              different passwords. Passwords decoding to a key below 8
 *              are rejected. -- confirmed (code f000:a672 random+retry,
 *              f000:a8cb reject; diff: the ONLY byte that changed between
 *              saves of equal progress, 0x0F/0x0A/0x0E over 3 saves)
 *  bits 5-7:   stage 0-3 = stages 1-4, 4 = special stage. -- confirmed
 *              (code f000:2dde-2e1f set, f000:e4c7 +1 on clear, f000:a921
 *              unpack; public passwords decode to 0,1,2,3,4 per stage)
 *  bits 8-31:  twelve 2-bit catch grades for the CURRENT stage's fish
 *              list (ROM f000:2512), low bits first: 0 = never caught,
 *              1-3 = best grade so far. Other stages' records are not
 *              kept. -- confirmed (code f000:555c read, f000:5579
 *              write-back, f000:5454 keep-better; public 'all fish'
 *              passwords show 10/10/12/12/8 non-zero grades, exactly the
 *              five stage-list lengths)
 *  bits 32-37: six item-ownership flags (0x3F = all six). Stage clear
 *              awards one random unowned item; using an item clears its
 *              flag. -- confirmed (code f000:e4cb-e506 award, f000:520e
 *              set, f000:5834/6542/f382 clear; public 'all items' = 0x3F)
 *  bits 38-45: unknown 8-bit value. Cleared on new game; no other
 *              in-game writer exists anywhere in the ROM (whole-ROM sweep
 *              + execution logs); zero in all saves and public passwords.
 *              -- guessed (packed f000:a70f, unpacked f000:a9a9, cleared
 *              f000:7b34)
 *  bits 46-53: special-stage counter, shown as 2 digits. Stage clear
 *              adds a bonus from catch grades (grade3=1, grade2=1/2,
 *              grade1=1/3); set to 10 when the special stage is picked
 *              directly; counts down in the special stage, which ends
 *              at 0. -- likely (code f000:f46d bonus, f000:2e1a =10,
 *              f000:8ee6 countdown, f000:906c ends at 0, f000:8836/8ab6
 *              2-digit display)
 *  bits 54-55: two zero padding bits at the top. -- confirmed
 *              (code f000:a71f packs 0, f000:a8ba; always 0)
 */
typedef struct {
    uint8_t bytes[7];
} umizuri_record;
#define UMIZURI_REC_KEY(r)   ((r).bytes[6] & 0x1F)
#define UMIZURI_REC_STAGE(r) (((r).bytes[6] >> 5) & 0x07)

/* ---- derived screen password (NOT stored; computed for display) ----
 * f000:a5c1: add key, 2*key, ... 32*key (mod 256) to record bytes 0-5,
 * shift out nine 6-bit digits from the bottom (first out = 9th char),
 * 10th char = sum of the 9 digits mod 64. Digit->glyph via ROM table
 * f000:a7c3: 0-45 = kana あ..ん, 46-71 = A-Z. The loader (f000:a80e)
 * rejects passwords with 4 equal chars in a row, a wrong sum digit, or
 * key < 8. -- confirmed (recomputed passwords match screenshots exactly
 * on 3 natural saves; 7 public passwords round-trip byte-identical) */
#define UMIZURI_PASSWORD_LEN 10

/* ---- RAM layout behind the save (provenance layer 1-2) ---- */
typedef struct {
    uint8_t save_buf[10]; /* 0x0E9E: record copy + 2 unset bytes + 0xAA */
    uint8_t backup[7];    /* 0x0F07: second record copy (f000:a72b/a74f) */
} umizuri_ram_save;
#define UMIZURI_RAM_SAVE_BUF 0x0E9E
#define UMIZURI_RAM_BACKUP 0x0F07
#define UMIZURI_RAM_BITS 0x08A2 /* 7-byte shift register (f000:a76d etc.) */
#define UMIZURI_RAM_STAGE 0x0E80
#define UMIZURI_RAM_ITEMS 0x0E24
#define UMIZURI_RAM_UNK 0x0E28
#define UMIZURI_RAM_CATCH 0x0E2D /* 9 bytes, 2 bits x 33 species */
#define UMIZURI_RAM_SPECIAL 0x0E2B

#endif
