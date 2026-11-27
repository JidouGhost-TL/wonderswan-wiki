/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of Robot Works, from the JidouGhost-TL ghidra-wonderswan research wiki. */
/* Robot Works - cartridge SRAM save image layout (32 KiB, CPU segment 0x1000).
 * No checksum: integrity is the 16-byte signature at 0x7fe0 plus one 8-byte
 * "SAVE2YOU" marker per used file / course slot. Confidence per field:
 * confirmed = code + save diffs agree; likely = code only or diffs only;
 * guessed = inferred, may be wrong. See the save map page on the wiki for the public table. */
#ifndef ROBOT_WORKS_JAPAN_SAVE_H
#define ROBOT_WORKS_JAPAN_SAVE_H

#include <stdint.h>

/* Game character codes (name entry). confirmed: ROM grids f000:770a/780a/790a
 * + name-screen screenshots; diffs: 50, 6e, 55 seen across several save files. */
#define RW_NAME_BLANK   0x00  /* blank; also grid gap cells */
#define RW_NAME_QMARK   0x01  /* ? (likely: grid pos + screenshot glyph) */
#define RW_NAME_BANG    0x02  /* ! (likely) */
#define RW_NAME_DQUOTE_L 0x03 /* opening double quote (likely) */
#define RW_NAME_DQUOTE_R 0x04 /* closing double quote (likely) */
#define RW_NAME_COLON   0x05  /* : (likely) */
#define RW_NAME_SEMI    0x06  /* ; (likely) */
#define RW_NAME_LPAREN  0x07  /* ( (likely) */
#define RW_NAME_RPAREN  0x08  /* ) (likely) */
#define RW_NAME_KAKKO_L 0x09  /* opening corner bracket (likely) */
#define RW_NAME_KAKKO_R 0x0a  /* closing corner bracket (likely) */
#define RW_NAME_BRACK_L 0x0b  /* [ (likely) */
#define RW_NAME_BRACK_R 0x0c  /* ] (likely) */
#define RW_NAME_CHOON   0x0d  /* katakana-hiragana long mark (confirmed: grid pos) */
#define RW_NAME_TILDE   0x0e  /* ~ (likely) */
/* 0x10-0x19: digits 0-9 (confirmed: grid pos + screenshot) */
/* 0x1a-0x33: A-Z, 0x34-0x4d: a-z (likely: grid3 counts/order, never on screen) */
/* 0x50-0x7d: hiragana, 0x7e-0x96: voiced, 0x97-0x9f: small kana (confirmed) */
/* 0xa0-0xef: katakana mirror of 0x50-0x9f (likely: table mirror, not on screen) */
#define RW_NAME_TOUTEN  0xf0  /* 、 (likely) */
#define RW_NAME_KUTEN   0xf1  /* 。 (likely) */
#define RW_NAME_PERIOD  0xf2  /* . (likely) */
#define RW_NAME_SQUOTE  0xf3  /* ' (likely) */
#define RW_NAME_NAKAGURO 0xf4 /* ・ (guessed: tiny glyph) */
#define RW_NAME_COMMA   0xf5  /* , (likely) */

/* One directory entry: 8-byte name + 8-byte marker. confirmed. */
typedef struct {
    uint8_t name[8];    /* game character codes, 0x00 = blank */
    uint8_t marker[8];  /* "SAVE2YOU" when the file holds a program */
} rw_file_entry_t;

/* One robot program: 8 pages x 128 bytes. confirmed size/count (page tabs on
 * screen, 0x80 stride in e000:4c24/4bc7); cell order inside a page guessed. */
typedef struct {
    uint8_t page[8][128];  /* non-zero = placed block(s); 01 seen in diffs */
} rw_program_t;

/* One time-trial course record: 8 bytes. offsets confirmed by code. */
typedef struct {
    uint8_t cleared;     /* +0: 1 once the course was cleared (f000:9b69) */
    uint8_t minutes;     /* +1: best minutes 0-99 (likely: display/compare order) */
    uint8_t seconds;     /* +2: best seconds 0-59 (likely) */
    uint8_t hundredths;  /* +3: best hundredths 0-99 (likely) */
    uint8_t attempted;   /* +4: 1 once the course was started (likely: f000:d0dd<-a79e) */
    uint8_t unk5;        /* +5: never written (guessed unused) */
    uint8_t unk6;        /* +6: never written (guessed unused) */
    uint8_t unk7;        /* +7: never written (guessed unused) */
} rw_course_record_t;

typedef struct {
    /* 0x0000: never written, zero (likely: no code ref, zero in all saves). */
    uint8_t unused_0000[16];

    /* 0x0010: work area, NOT part of the save (cleared/overwritten freely). */
    uint8_t cur_program_name[8]; /* 0x0010: name of program in editor (confirmed:
                                  * cleared at boot f000:0140, written by load
                                  * f000:681e; never read back for save data) */
    uint8_t name_entry[8];       /* 0x0018: letters being typed (confirmed:
                                  * written by f000:7636/7658/6856/6079, copied
                                  * to the file entry by save f000:67d2) */

    /* 0x0020: FILE 01-15 directory, 16 bytes each (confirmed for 01-02 by
     * natural saves; 03-15 likely by entry table f000:692e). */
    rw_file_entry_t files[15];

    /* 0x0110: program being edited, 8 pages x 128 B. Work area: cleared at
     * boot (f000:00b4) and on empty-file load (f000:6118); the save SOURCE,
     * copied out by f000:67d2 / f000:3298 (confirmed). */
    rw_program_t editor;

    /* 0x0510: FILE 01-15 programs, 1024 B each at 0x0110+0x400*file
     * (confirmed for 01-02: exact copy of editor at save time; 03-15 likely
     * by block table f000:694e). */
    rw_program_t file_programs[15];

    /* 0x4110: course-record programs, 1024 B each at 0x4110+0x400*course
     * (likely: block table e000:3d03 rows 16-30 + f000:3298; empty in every
     * save seen, never exercised by play). */
    rw_program_t course_programs[15];

    /* 0x7d10: never written, zero (guessed: no code ref). */
    uint8_t unused_7d10[16];

    /* 0x7d20: 15 course records, 8 B each (likely: code stride 8, never
     * exercised by play; cleared flag/time/attempted per-field above). */
    rw_course_record_t courses[15];

    /* 0x7d98: NOT cleared by clear_course_records (only 0x7d20..0x7d97 +
     * 0x7d9f); zeroed only by whole-range boot erase (confirmed by code). */
    uint8_t gap_7d98[7];         /* 0x7d98: never referenced (guessed unused) */
    uint8_t course_counter;      /* 0x7d9f: course-mode entry count; low bit ->
                                  * RAM 0xbd1 (likely: f000:aaeb) */

    uint8_t gap_7da0[8];         /* 0x7da0: never referenced (guessed unused) */

    /* 0x7da8: "SAVE2YOU" per stored course program, 8 B each at
     * 0x7da8+8*course (likely: table f000:34f5 + f000:3319/34c8; empty in
     * every save seen). NOTE: no 16th slot - the word after the 15 table
     * entries is 0x5390, overrun into the marker string. */
    uint8_t course_markers[15][8];

    uint8_t unused_7e20[432];    /* 0x7e20..0x7fcf: never written (likely:
                                  * no code ref; zero in all saves) */

    /* 0x7fd0: title-screen option word, only bit 0 used (likely: stored by
     * f000:04fb, read at boot f000:0189; 0 in all saves seen). */
    uint16_t title_option;

    uint8_t unused_7fd2[14];     /* 0x7fd2..0x7fdf: never written (guessed) */

    /* 0x7fe0: "ROBOTWORKS_R01.1" (confirmed: diff between boot and a saved file, f000:0150/0184). */
    uint8_t signature[16];

    uint8_t unused_7ff0[16];     /* 0x7ff0..0x7fff: outside erase range, never
                                  * written (likely: erase ends at 0x7ff0). */
} rw_save_image_t;

_Static_assert(__builtin_offsetof(rw_save_image_t, files) == 0x0020, "files");
_Static_assert(__builtin_offsetof(rw_save_image_t, editor) == 0x0110, "editor");
_Static_assert(__builtin_offsetof(rw_save_image_t, file_programs) == 0x0510, "file_programs");
_Static_assert(__builtin_offsetof(rw_save_image_t, course_programs) == 0x4110, "course_programs");
_Static_assert(__builtin_offsetof(rw_save_image_t, courses) == 0x7d20, "courses");
_Static_assert(__builtin_offsetof(rw_save_image_t, course_counter) == 0x7d9f, "counter");
_Static_assert(__builtin_offsetof(rw_save_image_t, course_markers) == 0x7da8, "markers");
_Static_assert(__builtin_offsetof(rw_save_image_t, title_option) == 0x7fd0, "title");
_Static_assert(__builtin_offsetof(rw_save_image_t, signature) == 0x7fe0, "sig");
_Static_assert(sizeof(rw_save_image_t) == 0x8000, "size");

#endif /* ROBOT_WORKS_JAPAN_SAVE_H */
