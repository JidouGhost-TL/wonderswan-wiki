/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of With You - Mitsumete Itai, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout for With You - Mitsumete Itai (WonderSwan Color).
 *
 * Medium: cart EEPROM, 16 Kbit = 2048 bytes, accessed as 16-bit words
 * (byte offset = word * 2). Ports: C4 = data, C6 = address, C8 = command;
 * 0x14xx = write word, 0x18xx = read word, 0x13xx = write-enable.
 * The internal EEPROM is untouched by saving (verified identical bytes).
 *
 * There is NO checksum: the writer copies raw words and the only validity
 * checks are the "WY" magic and a non-zero first byte per file.
 *
 * Confidence legend: confirmed = code + diff/screenshot agree;
 * likely = strong single-kind evidence or code with indexed addressing;
 * guessed = role inferred from readers; unknown = no evidence of meaning.
 */
#ifndef WITHYOU_SAVE_H
#define WITHYOU_SAVE_H

#include <stdint.h>

#pragma pack(push, 1)

#define WITHYOU_EEPROM_SIZE 2048
#define WITHYOU_FILE_COUNT  11
#define WITHYOU_FILE_PITCH  0xA0   /* file n starts at n * 0xA0 */
#define WITHYOU_FILE_LEN    0x8C   /* bytes actually stored per file */
#define WITHYOU_MAGIC0 'W'
#define WITHYOU_MAGIC1 'Y'

/* One save file (0x8C bytes). In RAM this is the block 0x0C41-0x0CCC,
 * written by f000:1cf4 and read back by f000:1cba (0x46 words). */
typedef struct {
    /* +0x00: chapter number + 1; 0 = empty file (NO DATA). 1 = prologue.
     * Set from RAM 0x0CC0 + 1 by f000:1d78. [confirmed] */
    uint8_t chapter_plus1;
    /* +0x01: low byte of story variable 24 (RAM 0x0C8B), copied by f000:1d78
     * next to the date for the file list; meaning of var 24 unknown,
     * 0 in all saves. [guessed] */
    uint8_t var24_lo;
    /* +0x02: in-story calendar month shown in the file list.
     * month = story_date / 100 (f000:1d78). [confirmed] */
    uint8_t month;
    /* +0x03: in-story calendar day shown in the file list.
     * day = story_date % 100 (f000:1d78). [confirmed] */
    uint8_t day;
    /* +0x04: player's first name: 4 Shift-JIS characters, each stored as a
     * little-endian 16-bit word (byte-swapped vs Shift-JIS order).
     * Written at name entry by f000:2e26 into RAM 0x0C45. [confirmed] */
    uint16_t first_name_le[4];
    /* +0x0C: padding between the two name buffers (RAM 0x0C4D-0x0C4F):
     * zero in all saves, no code references. [likely] */
    uint8_t pad_after_first[3];
    /* +0x0F: player's last name, same encoding as first name
     * (RAM 0x0C50, f000:2e26). [confirmed] */
    uint16_t last_name_le[4];
    /* +0x17: padding before the story variables (RAM 0x0C58-0x0C5A):
     * zero in all saves, no code references. [likely] */
    uint8_t pad_before_vars[3];
    /* +0x1A: 28 scenario word variables (RAM 0x0C5B + 2n), used by the
     * script interpreter f000:6ea0 through indexed addressing.
     * var 1 = script return position [confirmed]; var 2/3 = two-sided
     * feeling gauge starting at 1100/1101 [likely]; var 19 = 1 in all
     * saves [unknown]; var 21 = last choice picked + 1 [likely];
     * var 22 = in-story date month*100+day [confirmed]; the rest 0 in
     * all saves [unknown]. */
    uint16_t story_var[28];
    /* +0x52: current scenario script number; selects the script through a
     * table (f000:6ea0 op 0x66/0xf0). [confirmed] */
    uint16_t scene;
    /* +0x54: cartridge bank of the current script. [confirmed] */
    uint8_t script_bank;
    /* +0x55: address of the current script inside its bank. [confirmed] */
    uint16_t script_start;
    /* +0x57: block (label) inside the script where play resumes; the
     * loader searches the script for it (f000:20fe). [likely] */
    uint16_t script_block;
    /* +0x59: steps into the current block; resume skips to this point.
     * Only byte that changes when only more text is read. [confirmed] */
    uint16_t message_counter;
    /* +0x5B: script state cleared to 0 when a script starts (f000:20b0);
     * 0 in all saves. [unknown] */
    uint16_t script_state_0c9c;
    /* +0x5D: text speed option, 0 (slow) - 5 (fast), default 2
     * (options screen f000:a061). [confirmed] */
    uint8_t opt_msg_speed;
    /* +0x5E: page-wait option: 0 = wait for a button each page,
     * 1 = do not wait (f000:a061). [confirmed] */
    uint8_t opt_page_wait_off;
    /* +0x5F: auto-advance time option, 0 (short) - 5 (long), default 2
     * (f000:a061). [confirmed] */
    uint8_t opt_auto_advance;
    /* +0x60: set to 1 at new game (f000:0060); no reader found in the
     * decompiled code; 1 in all saves. [unknown] */
    uint8_t disp_0ca1;
    /* +0x61: text window / speaker state (RAM 0x0CA2-0x0CA6); the first two
     * bytes are read by the message drawing code; new game sets ff ff.
     * [guessed] */
    uint8_t text_state[5];
    /* +0x66: on-screen character picture ids, ff = none
     * (f000:5c10/82c0, reset to ff at new game). [likely] */
    uint8_t char_pics[5];
    /* +0x6B: second picture set, written by script command (slot n =
     * command argument), ff = none (f000:6ea0 op 0x69). [likely] */
    uint8_t pic_set2[5];
    /* +0x70: another shown picture number, ff = none. [likely] */
    uint8_t pic_a;
    /* +0x71: background/event picture number selecting graphics from the
     * picture table (f000:582e/5b88), ff = none. [likely] */
    uint8_t bg_pic;
    /* +0x72: previous character pictures: copy of char_pics made when the
     * picture changes (f000:82c0). [confirmed] */
    uint8_t prev_char_pics[5];
    /* +0x77: previous pic_a / bg_pic copies (f000:82c0). [confirmed] */
    uint8_t prev_pic_a;
    uint8_t prev_bg_pic;
    /* +0x79: background music number to play, 100 = none
     * (set by scripts, f000:1b33). [likely] */
    uint8_t music_req;
    /* +0x7A: music number currently playing (f000:1b33/5301). [likely] */
    uint8_t music_now;
    /* +0x7B: saved screen fade/brightness value, restored on load
     * (saved f000:20fe, restored f000:a292/d004). [likely] */
    uint16_t fade1;
    /* +0x7D: saved fade level. [likely] */
    uint8_t fade2;
    /* +0x7E: saved fade mode. [likely] */
    uint8_t fade3;
    /* +0x7F: chapter number, 0 = prologue (RAM 0x0CC0, from script value
     * 0x0684 - 1 in f000:9a41; header byte +0x00 is this + 1).
     * [confirmed] */
    uint8_t chapter;
    /* +0x80: padding after the chapter byte (RAM 0x0CC1): zero in all
     * saves, no code references. [likely] */
    uint8_t pad_after_chapter;
    /* +0x81: per-file scenario flags 0-87, bit n/8 byte, bit n%8
     * (tested/set/cleared by script flag ops on RAM 0x0CC2+). [confirmed] */
    uint8_t flags[11];
} withyou_file_t;

/* Whole 2048-byte cart EEPROM image. */
typedef struct {
    /* 0x000: never written; file-list slot 0 is the Exit entry, so no
     * file lives here (f000:a95c). [likely] */
    uint8_t slot0_unused[0x20];
    /* 0x020: "WY" magic, written by f000:1d78, checked by f000:1e18:
     * without it the game clears the header and marks all files empty.
     * [confirmed] */
    uint8_t magic[2];
    /* 0x022: number (1-11) of the most recently saved file; the file list
     * opens with the cursor on it (from RAM 0x0066 via f000:1d78, read
     * back into 0x0C34 by f000:1e18). [confirmed] */
    uint16_t last_file;
    /* 0x024: story flags 104-199 shared by all files: every save adds
     * (bitwise OR) the flags reached in the current game
     * (f000:1d78/1def merge RAM 0x0CCF-0x0CDA into 0x0C35-0x0C40, stored
     * by f000:1d53, read by f000:1d2c and the extras screen f000:4920).
     * Flag n = byte (n-104)/8, bit (n-104)%8. What each flag marks is
     * [guessed]; the mechanism is [confirmed]. */
    uint8_t shared_flags[12];
    /* 0x030: cleared by f000:1c70 (words 0x10-0x4F), never otherwise
     * written. [confirmed] */
    uint8_t header_unused[0x70];
    /* Files 1-11: file n at offset n * 0xA0, each followed by a 0x14-byte
     * gap that is never written (writer stores 0x8C bytes at 0xA0 pitch).
     * [confirmed] */
    struct {
        withyou_file_t file;
        uint8_t gap[0x14];
    } slots[WITHYOU_FILE_COUNT];
    /* 0x780: never written (highest written byte is 0x76B). [confirmed] */
    uint8_t tail_unused[0x80];
} withyou_save_t;

#pragma pack(pop)

#endif
