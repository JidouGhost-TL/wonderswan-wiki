/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Tenori-on, from the
 * JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Tenori-on cartridge SRAM save format.
 *
 * The game stores up to 50 named patterns ("FILE NO. 01".."50") as one file
 * ("tenoridata") in the cartridge's built-in SRAM file system. The file data
 * lives at the start of SRAM; the file-system directory entry for it lives at
 * 0x306F2. There is no checksum, magic, or version field anywhere: the loader
 * copies bytes blindly and the directory entry's presence decides whether the
 * file exists (missing -> the game creates a fresh 50-slot empty file).
 *
 * Evidence: code 8000:4139 (create/load), 8000:4697 (save one slot),
 * 8000:4820 (load one slot), 8000:4773 (preview); diffs between save files
 * made by playing; a boot-time read trace; screenshots of saved patterns.
 */
#ifndef TENORI_SAVE_H
#define TENORI_SAVE_H

#include <stdint.h>

#define TENORI_SLOT_COUNT   50      /* FILE NO. 01..50 */
#define TENORI_SLOT_SIZE    0x110   /* 272 bytes per slot */
#define TENORI_GRID_COLS    16      /* time steps, left to right */
#define TENORI_GRID_ROWS    16      /* pitches, top (high) to bottom (low) */
#define TENORI_FILE_SIZE    0x3520  /* 50 * 0x110 */
#define TENORI_DIR_OFFSET   0x306F2 /* directory entry of "tenoridata" */

/* Cell values in the note grid. */
#define TENORI_CELL_OFF 0x01 /* no note (confirmed: diff between save files, code 8000:62a4 writes 1/2) */
#define TENORI_CELL_ON  0x02 /* note on (confirmed: same) */

/* One saved pattern: FILE NO. n+1 lives at file offset n*0x110. */
typedef struct {
    /* The 16x16 note grid. Byte index = column*16 + row: column is the time
     * step (0-15, left to right), row is the pitch (0-15, top to bottom, top
     * is the highest note). Each byte is 01 (no note) or 02 (note on); at
     * most 3 notes per column are ever stored.
     * Evidence: code 8000:62a4 (A toggles cell column*16+row, cap 3),
     * 8000:6a55 (playback walks one column, pitch index 15-row);
     * diff between save files (7 cells match the 7 notes in a screenshot).
     * Confidence: confirmed. */
    uint8_t grid[TENORI_GRID_COLS * TENORI_GRID_ROWS];

    /* Octave shift of the pattern, stored biased by +2: 00 = -2 octaves,
     * 01 = -1, 02 = normal, 03 = +1, 04 = +2.
     * Evidence: code 8000:4697/8000:4612 store octave+2, 8000:4820 loads
     * byte-2, 8000:6120 clamps the live value to -2..+2;
     * diff between save files (octave +1 -> byte 03, then 03 again).
     * Confidence: confirmed. */
    uint8_t octave_plus2;

    /* Unused tail of the slot; always zero. Never written with meaningful
     * data: the create path (8000:4139) zeroes it and the save path
     * (8000:4697) only rewrites grid+octave.
     * Evidence: code 8000:4139; all 137 save images: only 00 seen.
     * Confidence: confirmed. */
    uint8_t reserved[15];
} tenori_slot_t;

/* Whole save file: 50 slots back to back at SRAM 0x0000-0x351F. */
typedef struct {
    tenori_slot_t slots[TENORI_SLOT_COUNT];
} tenori_save_file_t;

/* File-system directory entry of the save file at SRAM 0x306F2 (0x40 bytes).
 * Written once by the cartridge system when the file is created; the game
 * itself never modifies it (same bytes in every save image). */
typedef struct {
    /* File name, ASCII, zero padded: "tenoridata".
     * Evidence: byte dump of every save image; read at boot by 8000:0f9d.
     * Confidence: confirmed. */
    char name[16];

    /* File description, Shift-JIS, zero padded: "テノリオンデータ".
     * Evidence: byte dump of every save image.
     * Confidence: confirmed. */
    char description[24];

    /* Byte offset where the file data starts (0 = start of SRAM), u32LE.
     * Evidence: dump is 0 and the data is at SRAM 0x0000.
     * Confidence: likely. */
    uint32_t data_offset;

    /* File length in bytes (0x3520 = 50 slots x 0x110), u32LE.
     * Evidence: dump equals the 13600-byte boot read of 0x0000-0x351F.
     * Confidence: confirmed. */
    uint32_t data_length;

    /* File size in 128-byte blocks (0x6B = 107 = ceil(0x3520/128)), u16LE.
     * Evidence: dump; arithmetic matches.
     * Confidence: likely. */
    uint16_t block_count;

    /* Access mode 0x0006, u16LE bitflags (read + write), guessed from value.
     * Confidence: guessed. */
    uint16_t mode;

    /* File time stamp, u32LE packed date/time, set when the file is first
     * created and untouched by later saves (same value across every save checked).
     * Bit layout not decoded.
     * Confidence: likely. */
    uint32_t timestamp;

    /* Always 0x00000000. Purpose unknown. Confidence: guessed. */
    uint32_t unknown0;

    /* Always 0xFFFFFFFF. Purpose unknown. Confidence: guessed. */
    uint32_t unknown1;
} tenori_dir_entry_t;

#endif /* TENORI_SAVE_H */
