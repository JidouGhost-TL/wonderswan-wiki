/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Metakomi Therapy - Nee Kiite! (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Metakomi Therapy - Nee Kiite! (WonderSwan, Japan) cartridge SRAM layout.
 * 32 KiB raw image. The game maps SRAM at segment 0x1000 and reads/writes
 * every field in place (no RAM shadow copy). All multi-byte numbers are
 * little-endian. Validity = signature only; there is no checksum.
 * Confidence per field: confirmed / likely / guessed (see evidence).
 */
#ifndef METAKOMI_SAVE_H
#define METAKOMI_SAVE_H

#include <stdint.h>

#pragma pack(push, 1) /* the save image has no padding */

#define METAKOMI_NUM_PEOPLE   40
#define METAKOMI_NUM_COUNTERS 32
#define METAKOMI_NUM_TEXTSLOTS 8
#define METAKOMI_NUM_RELS     24
#define METAKOMI_NUM_PROFILE  24
#define METAKOMI_RECORD_SIZE  0x2B4

/* 1-byte text codes: index into the ROM font table e800:5ae0 (256 words).
 * Each word is a 2-byte code (bytes stored big-endian: page, index).
 * 2-byte code C maps to JIS X 0208: C < 0xF200 -> offset C-0xF000
 * (rows 1-5: symbols, digits, letters, hiragana, katakana); C >= 0xF200 ->
 * offset C-0xF200+1410 (kanji rows 16+). 0xFF ends a 1-byte string;
 * F0 00 ends/pads a 2-byte string. (confirmed: table dump + full decode) */

/* One relationship link: person A's record holds one entry per other person
 * it is linked to (byte 0 = other person number, 0xFF = slot empty).
 * (confirmed: find-or-add e000:4411/43ee scan 24 x 19 bytes at record+0x24) */
typedef struct {
    uint8_t other;      /* other person number 0-39, 0xFF = empty slot.
                         * confirmed: byte diff between two real saves (0385 FF->01, 0639 FF->00) */
    uint8_t type;       /* relationship type. Low 6 bits index the 16-byte
                         * names at ROM e800:426b (0-24: best friend..stranger
                         * 0x18 = default); high 2 bits ignored by readers
                         * (e000:45a6 masks 0x3F). confirmed: table decode;
                         * high-bits meaning unknown. A byte diff between two
                         * real saves showed 0x18->9 (stranger -> inseparable-bond). */
    uint8_t feeling;    /* feeling toward them. Low 6 bits index ROM e800:41cb
                         * (0-7: love..don't-know); high 2 bits ignored
                         * (e000:45f1 masks 0x3F). confirmed: table decode. */
    uint8_t code3;      /* 0xFF = no "what happened" text (getter e000:463c
                         * returns empty + status 1); any other value enables
                         * the 12-char text (value itself unused by getter).
                         * confirmed: code; value semantics guessed. Seen: 1. */
    uint8_t text[12];   /* "what happened" text, 1-byte codes, 0xFF = end.
                         * confirmed: setter e000:483c (field 10) from input
                         * slot 0; decoded text from real saves reads
                         * ("bought it for me", "cold"). Bytes after the first 0xFF may hold stale
                         * input-buffer echoes (setter has no end check). */
    uint8_t recent[3];  /* last three event codes, newest first (0xFF = none).
                         * Low 6 bits index ROM e800:440b (shared happenings;
                         * 60-63 = told real-name/sex/blood-type/birthday).
                         * Setter e000:4861 (field 11) shifts older values
                         * down. confirmed: code; never non-FF in saves. */
} metakomi_rel_t; /* 19 bytes */

/* One person record, 692 (0x2B4) bytes at 0x0361 + n*0x2B4. (confirmed) */
typedef struct {
    uint8_t family[8];  /* real-name part 1, 1-byte codes, 0xFF = end.
                         * confirmed: setter e000:473f (field 0); byte diffs
                         * between real saves show (you: 7x hiragana-A), (2nd person katakana).
                         * Setter writes all 8 bytes with no end check, so
                         * bytes after the end may echo stale input. */
    uint8_t given[8];   /* real-name part 2. confirmed: setter e000:4761
                         * (field 1); duplicate check e000:40a2 compares both
                         * parts; same stale-echo quirk as family. */
    uint8_t called[8];  /* display name, same text as the people-list entry.
                         * confirmed: setter e000:4783 (field 2) writes this
                         * and the 0069 people list; confirmed by byte diffs between real saves. */
    uint8_t sex_blood;  /* high nibble: sex (0 = boy, 1 = girl; 0xF = not told)
                         * confirmed: intro question screenshot + byte diff
                         * between real saves (0xFF->0x0F); setter e000:47c6 (field 3).
                         * low nibble: blood type (0=A, 1=B, 2=O, 3=AB,
                         * 0xF = not told) confirmed: blood menu order
                         * screenshot + byte diff in a real save (0x0F->0x02, told O);
                         * setter e000:47d6 (field 4). */
    uint16_t birthday;  /* bits 0-4 day, 5-8 month, 9-15 year-1900;
                         * 0xFFFF = not told. confirmed: setter e000:47e3
                         * (field 5); byte diff in a real save (told 1985-07-23 -> 0xAAF7). */
    uint8_t phone[7];   /* phone number, two digits per byte (high first), up
                         * to 14 digits, nibble 0xF = end. Stored nibble n
                         * displays as digit (n+1)%10 (setter e000:47e8
                         * subtracts 0xDC from the 1-byte code; getter e000:455a
                         * adds 0xDC back; digit codes sit at 1-byte 0xDC-0xE5
                         * in "1".."9","0" order). confirmed: code round-trip;
                         * never filled in any save. */
    uint16_t field7;    /* u16 read by the field-7 getter (e000:45a1) into DX;
                         * no setter writes it (setter table entry 7 is NULL)
                         * and it is 0xFFFF in every save. likely: reserved /
                         * link-receive scratch. Readers beyond the getter:
                         * unknown. */
    metakomi_rel_t rels[METAKOMI_NUM_RELS]; /* 24 x 19 bytes. confirmed. */
    uint8_t profile[METAKOMI_NUM_PROFILE][8]; /* 24 profile answers (hobby,
                         * address, special skill...), 8 chars each, first byte
                         * 0xFF = not told. confirmed: setter e000:4877
                         * (field 14, +0x1EC + 8*question); byte diff between
                         * real saves (answers 10/12/13/18 decode to title/words). Same
                         * stale-echo quirk as names. Question->index map:
                         * unknown (script data). */
    uint8_t trailer[8]; /* zeroed at format (e000:3b77) and on add/remove
                         * (e000:4210); zero in all 224 valid saves; never read
                         * at boot. Not a checksum. confirmed: code + survey. */
} metakomi_record_t; /* 0x2B4 bytes */

typedef struct {
    uint8_t signature[8];   /* "YOUYOU00". confirmed: checked at boot by
                             * e000:3b14 (1 = valid, 2 = other-version pattern,
                             * 0 = invalid -> reformat via e000:3b77);
                             * written only by the formatter; confirmed by a byte diff between real saves. */
    uint8_t person_count;   /* people known (you + others told), 0-40.
                             * confirmed: e000:4133 (+1, cap 40) / e000:4210
                             * (-1) / e000:3cb0 (read); confirmed by byte diffs between real saves. */
    uint8_t flags[32];      /* story flags. Intended bit n at byte 9+(n/8), but
                             * the game computes byte = 9 + 8*n (SHL 3 instead
                             * of SHR 3, ROM bytes C1 E0 03 at e000:3c04), so
                             * flag n lives at byte 9+8*n, bit n%8. Only flags
                             * 0-3 land in this block (0009 bit0, 0011 bit1,
                             * 0019 bit2, 0021 bit3); higher flags would hit
                             * later fields. confirmed: set/clear/test
                             * e000:3c04/3c2d/3c58 + script ops. All zero in
                             * saves except 0021 bit 3. */
    /* 0x0021 bit 3: opening introduction finished; picks the returning-visitor
     * greeting at boot. confirmed: byte diff between real saves; boot read at e000:3c6d. */
    uint16_t counters[METAKOMI_NUM_COUNTERS]; /* story counters (counter n at
                             * 0x0029+2n). Set/read by script assignment and
                             * operand fetch (e000:3bd2/3bee via script engine
                             * e000:19xx/210d: scripts address counter n as
                             * 0x80(0x45+n)). Counter 4: 50 at game start, then
                             * 19/20/21 as conversations finish (likely: story/
                             * conversation selector; read at boot frame 1082).
                             * Counter 5: 50, never changes (unknown). Rest:
                             * always 0. confirmed: code + byte diffs across real saves. */
    uint8_t people[METAKOMI_NUM_PEOPLE][16]; /* display names: 8 x 2-byte font
                             * codes each, F0 00 padded. Entry n = person n;
                             * the entry after the last person holds "others"
                             * (new-person choice). Entries 0-1 copied to RAM
                             * 0x1ccd at boot (e000:3c7b). confirmed: add/
                             * rename/remove e000:4133/4783/4210, boot reads,
                             * menu screenshot. */
    struct { uint8_t text[15]; } text_slots[METAKOMI_NUM_TEXTSLOTS];
                            /* 8 x 15-byte free-text slots, first byte 0xFF =
                             * empty. likely: scratch the story keeps typed
                             * phrases in (write/read/clear/list e000:4f00/
                             * 4f2a/4f6d/4f80); all 0xFF in every save. */
    metakomi_record_t records[METAKOMI_NUM_PEOPLE]; /* at 0x0361. confirmed. */
    union {                 /* link-transfer area 0x6F81-0x7FFF. Received cable
                             * packets land here before merging (e000:518a:
                             * packet type 2 = 240 bytes at 0x6F81+n*0xF0,
                             * type 4 = 173 bytes at 0x6F81+n*0xAD, i.e. one
                             * person record in 4 packets; type 3 = 40-byte
                             * person roster to RAM 0x1d42). e000:5a39/5a5e
                             * treat 0x779D as a 32 x 17-byte roster table.
                             * All 0xFF in every save (link play never
                             * recorded). likely; exact merge map guessed. */
        uint8_t raw[0x107F];
        struct {
            uint8_t packets[3][METAKOMI_RECORD_SIZE]; /* 3 record slots:
                             0x6F81, 0x7235, 0x74E9. */
            uint8_t roster[32][17];                   /* at 0x779D. */
            uint8_t tail[0x643];                        /* 0x79BD-0x7FFF. */
        } link;
    } link_area;
} metakomi_save_t; /* 0x8000 bytes. Internal EEPROM (128 bytes console owner
                    * data) is never touched: identical in all saves. */

#pragma pack(pop)

#endif
