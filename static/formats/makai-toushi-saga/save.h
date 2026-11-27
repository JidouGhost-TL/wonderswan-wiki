/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Makai Toushi Sa-Ga (WonderSwan, Japan), from the
 * JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Makai Toushi Sa-Ga (WonderSwan, Japan).
 *
 * Storage: cartridge SRAM, 32 KiB. Only bytes 0x3300-0x4C62 hold save data;
 * bytes 0x0000-0x30FF are scratch map/screen work space rewritten during play
 * (never read before written; no boot reads below 0x3300), 0x3100-0x32FF and
 * 0x4C63-0x7FFF stay zero. The console's internal EEPROM is unused by saves.
 *
 * Layout: one last-file byte at 0x3300, then 3 save files of 0x43B bytes at
 * 0x3301 + n*0x43B (n = 0..2). Each file is a raw copy of RAM 0xD000-0xD438
 * (0x439 bytes) plus a 16-bit byte-sum checksum. A second (backup) copy of
 * each file lives 0xCB1 bytes later (0x3FB2, 0x43ED, 0x4828); the loader uses
 * the backup only when the primary fails checksum or marker. All multi-byte
 * numbers are little-endian.
 *
 * Evidence key: code addresses are CS:IP in the ROM program
 * the cartridge image; "diff" = observed save-memory differences
 * between natural saves; "screen" = values shown on screenshots.
 */
#ifndef MAKAI_TOUSHI_SA_GA_SAVE_H
#define MAKAI_TOUSHI_SA_GA_SAVE_H

#include <stdint.h>

/* On-disk layout is byte-packed (no alignment padding). */
#if defined(_MSC_VER)
#define MTSG_PACKED
#pragma pack(push, 1)
#else
#define MTSG_PACKED __attribute__((packed))
#endif

#define MTSG_SRAM_SIZE   0x8000u
#define MTSG_LAST_FILE   0x3300u
#define MTSG_FILES_BASE  0x3301u
#define MTSG_FILE_STRIDE 0x43Bu
#define MTSG_FILE_BODY   0x439u
#define MTSG_BACKUP_OFF  0xCB1u
#define MTSG_NFILES      3u
#define MTSG_SAVE_MAGIC0 0x1Bu
#define MTSG_SAVE_MAGIC1 0xE4u

/* One item place: an item id plus remaining uses. (id,uses) = (0xFF,0xFF)
 * means empty. Meaning: id picks the item table entry (uses default = table
 * byte 3 at 9000:(id*8+0x43E3)); 0xFE uses = no use count. Encoding: 2 x u8.
 * Evidence: writer 4000:11F8 (fill ff, then id + table uses), giver
 * 5000:8092, finder 5000:7D76 (8/8/9 counts), menus 4000:2BFC/2C8A.
 * Confidence: confirmed. */
typedef struct MTSG_PACKED {
    uint8_t id;    /* item number */
    uint8_t uses;  /* uses left (0xFE = unlimited) */
} mtsg_item_t;

/* One party member: 0x1F bytes at RAM 0xD000 + slot*0x1F. Confidence of the
 * layout: confirmed (member_join 4000:11F8, member_create 4000:B21A, status
 * screen 4000:14C1, file list 4000:66C6, portraits 4000:6913/1793). */
typedef struct MTSG_PACKED {
    /* 0x00 status: 0xFF = empty place; else bitflags. bit0 = fallen
     * (revivable at 4000:9690 for 100 money + 1 heart if hearts remain);
     * bit1 = second inactive state (own icon, also blocks swap/action);
     * bits 2-3 = alternate portrait variant (ailment). 0 = normal.
     * Evidence: 4000:9690 (tests/clears bit0), 4000:4CB1/3B60/3B91 (test
     * bits 0-1), 4000:6913/1793 (portrait variants), 4000:7854 (0xFF in
     * member 1 = start over). Confidence: likely (exact ailments open). */
    uint8_t status;
    /* 0x01 name: 4 game text codes, shown on file list and status screen.
     * Verified codes: 0x00 = U+3042 HIRAGANA A, 0xD9 = blank; other codes
     * unresolved (shown as hex escapes by the parser). Fresh members hold
     * 0xFF bytes (4000:B21A). Evidence: natural save holds 00 00 D9 D9 and
     * screens show the name "aa" (hiragana); drawn by 4000:66C6/14C1.
     * Confidence: confirmed (layout + 2 codes). */
    uint8_t name[4];
    /* 0x05 race/monster type number (0xB1 = starting human male). Picks the
     * stats row (via pointer table 6000:D1FB), the type name
     * (9000:type*9+0x6FE0) and the portrait (tables 9000:3F70/40B0).
     * Evidence: 4000:11F8/B21A/12F6/6913; story scripts overwrite it
     * (C000:3E6E/3F63/418F/4279). Confidence: likely. */
    uint8_t type;
    /* 0x06 current HP. Evidence: save value 3 = "HP 3" on file list and
     * status screens; set to max on joining (4000:11F8), set to 1 on revive
     * (4000:9690). Confidence: confirmed. */
    uint16_t hp;
    /* 0x08 maximum HP. Evidence: save value 60 = "3/60" on status screen.
     * Confidence: confirmed. */
    uint16_t max_hp;
    /* 0x0A hearts + race flags: low nibble = remaining hearts (lives),
     * high nibble = race-kind flags copied from the type table at creation:
     * 0x80 default, 0x40 if table byte0 & 0x80, 0x20 if table byte0 & 0x40
     * (revive preserves the high nibble and decrements the count).
     * Evidence: 4000:B21A (init 3 | flag), 4000:9690 (& 0xF display/count),
     * 4000:14C1/66C6 (display value & 0xF), 4000:417B/83CA/5000:BE38 (test
     * 0x80/0x40/0x20). Natural save: 0x83 = human + 3 hearts. Confidence:
     * confirmed (mechanics); likely (race meaning). */
    uint8_t hearts;
    /* 0x0B four ability values from type-table bytes 5-8 (displayed in this
     * order on the status screen; commonly strength/defence/agility/magic
     * but the order is unverified). Evidence: 4000:11F8/B21A copy,
     * 4000:14C1 display. Natural save: 8,1,4,0. Confidence: likely. */
    uint8_t ability[4];
    /* 0x0F eight personal item places. Evidence: same as mtsg_item_t; empty
     * members hold zeros here (not 0xFF). Confidence: confirmed. */
    mtsg_item_t items[8];
} mtsg_member_t;

/* One member's type-change history: 0xCC bytes. Records live at RAM
 * 0xD105 + slot*0xCC (pointers from table 4000:B92D); they move with the
 * member on reorder (4000:5F89). Confidence: confirmed (mechanics). */
typedef struct MTSG_PACKED {
    /* 0x00 entries recorded, saturates at 999. Evidence: 4000:5EB7.
     * Confidence: confirmed. */
    uint16_t count;
    /* 0x02 ring position of the NEXT entry: counts 99..0 then wraps to 99.
     * Evidence: 4000:5EB7/5E8D (init 99). Natural save: place 1 = 98 (one
     * entry at index 99). Confidence: confirmed. */
    uint16_t next;
    /* 0x04 100 recorded type numbers (0xFF = no entry). Evidence: 4000:5EB7
     * stores AL; natural save index 99 = 0xB1. Confidence: confirmed. */
    uint8_t types[100];
    /* 0x68 100 second bytes stored with the entries (AH at record time;
     * 0xFF in the only entry seen; possibly the previous type).
     * Evidence: 4000:5EB7 stores AH; callers 4000:AD05 (AH=0xFF),
     * 6000:4610 (AH from RAM 0xD719). Confidence: guessed. */
    uint8_t extra[100];
} mtsg_history_t;

/* One save file body: the RAM 0xD000 image (0x439 bytes). File n (0-based)
 * primary copy at 0x3301 + n*0x43B, backup at +0xCB1. */
typedef struct MTSG_PACKED {
    /* 0x000 four party members. See mtsg_member_t. */
    mtsg_member_t members[4];           /* 0x00-0x7B */
    /* 0x07C shared bag: 8 item places. Evidence: new game fills 0xFF
     * (4000:106D), item screen lists 8 pairs (4000:2BFC), swap code
     * 4000:40C4. Natural save: all empty. Confidence: likely. */
    mtsg_item_t bag[8];                 /* 0x7C-0x8B */
    /* 0x08C key ("important things") items: 9 pairs, second byte 0xFF =
     * empty. Evidence: menu lists 9 pairs (4000:2C8A), giver/search loops
     * bounded to 9 (5000:8092/7D76). Natural save: all empty.
     * Confidence: likely. */
    mtsg_item_t key_items[9];           /* 0x8C-0x9D */
    /* 0x09E unknown: 4 zero bytes with no code references (never read or
     * written outside the bulk save copy; zeroed at new game). Most likely
     * unused padding. Confidence: guessed. */
    uint8_t unknown_9e[4];              /* 0x9E-0xA1 */
    /* 0x0A2 money, capped at 999999 (0x0F423F). Evidence: add+cap
     * 6000:38F5, revive cost 100 (4000:9690), set-to-max 4000:9C62,
     * digit display 4000:8083. Natural save: 0. Confidence: confirmed. */
    uint32_t money;                     /* 0xA2-0xA5 */
    /* 0x0A6 sixteen 4-bit progress counters, index i in byte i/2 (even i =
     * high half, odd i = low half). Evidence: readers 4000:84FD/5000:7E03,
     * writers 5000:4971/7E1E, event use 5000:B900. Natural save: all 0.
     * Confidence: likely. */
    uint8_t progress[8];                /* 0xA6-0xAD */
    /* 0x0AE one-time event bits: high 4 bits set one by one (0x10<<n) by
     * 5000:B900, any bit settable by script op C000:3A90; tested before
     * running the event again. Natural save: 0x01 (first event done).
     * Confidence: confirmed. */
    uint8_t event_bits;                 /* 0xAE */
    /* 0x0AF three parked-transport records (map, x, y, reserved=0).
     * Dismounting stores the current position into record (riding-1)
     * (5000:84E2/848A); mounting clears the record; warp 5000:BB52 resets
     * record 0 to the ROM start values (4000:10F0 =
     * 66 20 1F 00 83 16 3A 00 8C 17 11 00). Natural save: start values.
     * Confidence: confirmed (mechanics); likely (vehicles). */
    struct { uint8_t map, x, y, reserved; } spots[3]; /* 0xAF-0xBA */
    /* 0x0BB story event flags, one bit each: flag k = byte k/8, bit k%8
     * (216 flags). Evidence: test 5000:7DD1, set 5000:7DEA. Natural save:
     * all 0. Confidence: likely. */
    uint8_t event_flags[0x1B];          /* 0xBB-0xD5 */
    /* 0x0D6 which parked record is ridden: 0 = on foot, 1-3. Evidence:
     * mount sets c827>>6, dismount clears (5000:84E2/848A). Natural save: 0.
     * Confidence: likely. */
    uint8_t riding;                     /* 0xD6 */
    /* 0x0D7 pre-warp position (map, x, y): warp handlers save the current
     * position here before jumping (5000:82FF/8391); exit warps (index
     * 0x1FF) restore it. New game: 1,0x11,0x22. Natural save: 01 12 26.
     * Confidence: confirmed (mechanics); likely (return-to meaning). */
    uint8_t ret_map, ret_x, ret_y;      /* 0xD7-0xD9 */
    /* 0x0DA highest tower floor reached ("N floor reached" line).
     * Evidence: file list 4000:66C6, update max(map) in 5000:1334, init 1.
     * Natural save: 1. Confidence: confirmed. */
    uint8_t max_floor;                  /* 0xDA */
    /* 0x0DB current tower floor ("now on floor N" line); set to the map
     * number on tower maps (< 0x18) by 5000:1334. Evidence: file list
     * 4000:66C6, init 1. Natural save: 1. Confidence: confirmed. */
    uint8_t cur_floor;                  /* 0xDB */
    /* 0x0DC current position (map, x, y). Evidence: init 1,0x11,0x22
     * (4000:106D), warp tables set it (5000:82FF/8391/BB52, tables at
     * 5000:8945/910D), dismount copies it (5000:84E2). Natural save:
     * 58 0B 0D. Confidence: likely (map numbering partly open). */
    uint8_t map, x, y;                  /* 0xDC-0xDE */
    /* 0x0DF play time in screen frames (75 per second; +1 per frame
     * interrupt at 4000:114E). Displayed as hours:minutes = total_minutes
     * (frames/4500), clamped to 99:59 (4000:80FC). Natural saves: 22296 =
     * 0:04, 22756 = 0:05, 23216. Confidence: confirmed. */
    uint32_t play_frames;               /* 0xDF-0xE2 */
    /* 0x0E3 leader: party member (0-3) shown on the file list (portrait,
     * name, HP, hearts). Evidence: file list 4000:66C6/6913, kept in step
     * on reorder (4000:4CB1). Natural save: 0. Confidence: confirmed. */
    uint8_t leader;                     /* 0xE3 */
    /* 0x0E4 carry-over flag: the save menu stores 0xFF here when RAM 0xD700
     * is set (4000:6102; 0xD700 set by start dispatcher 4000:133A).
     * Loading such a file starts a new game that keeps the clear mark,
     * settings, monster book and unknown_ff (4000:7854/7B09, "book carried
     * over" message). Natural save: 0. Confidence: likely. */
    uint8_t carry_over;                 /* 0xE4 */
    /* 0x0E5 clear mark: nonzero draws an extra mark by the file on the file
     * list (4000:66C6) and is kept across carry-over load (4000:7854).
     * Natural save: 0. Confidence: likely. */
    uint8_t clear_mark;                 /* 0xE5 */
    /* 0x0E6 message speed: per-character delay = value+1 ticks (text
     * printer 4000:0956/09CE); settings screen shows value+1. Default 4.
     * Evidence: 4000:7722/106D default, 4000:737C display, 4000:0956 use.
     * Confidence: confirmed. */
    uint8_t msg_speed;                  /* 0xE6 */
    /* 0x0E7 on/off settings bitflags. Bits 0-3 shown on the settings screen
     * (bit0 gates row 1 with bit2 as its value, bits 1,3 = rows 2,3;
     * 4000:737C); bit 4 (+others) used by field/battle code
     * (5000:0863, 6000:0B2E/419F). Default 0x1F. Natural save: 0x1F.
     * Individual option meanings unresolved. Confidence: likely. */
    uint8_t options;                    /* 0xE7 */
    /* 0x0E8 Y-button assignments Y1-Y4 (defaults 3,1,8,2). Evidence:
     * defaults 4000:7722, settings list 4000:75ED, use 4000:1310/133A.
     * Confidence: likely. */
    uint8_t y_buttons[4];               /* 0xE8-0xEB */
    /* 0x0EC monster book: one bit per type 0-149 (types above 0x95 ignored),
     * set when a member becomes that type. Evidence: set 4000:5EF9 via
     * 4000:5EB7, test 4000:5F29 (book screen 4000:5DB0), clear 4000:5E5A.
     * Natural save: all 0 (start type 0xB1 is outside the book).
     * Confidence: likely. */
    uint8_t monster_book[0x13];         /* 0xEC-0xFE */
    /* 0x0FF unknown: 6 zero bytes with no code references, but kept with
     * the settings/book across carry-over load (part of the 0x1F bytes at
     * 4000:7854). Confidence: guessed. */
    uint8_t unknown_ff[6];              /* 0xFF-0x104 */
    /* 0x105 type-change histories of the 4 party places. */
    mtsg_history_t history[4];          /* 0x105-0x434 */
    /* 0x435 marker 0x1B 0xE4, written into RAM just before saving
     * (4000:6A0C) and required by the loader (4000:69E1). A file without it
     * counts as empty/broken. Confidence: confirmed. */
    uint8_t magic[2];                   /* 0x435-0x436 */
    /* 0x437 first byte: zeroed at new game (last byte of the 0x438 bulk
     * zero in 4000:106D), never used: padding. Second byte (0x438): never
     * zeroed or written anywhere: uninitialized RAM saved as-is (0 in every
     * save seen). Confidence: likely/guessed. */
    uint8_t pad_437[2];                 /* 0x437-0x438 */
} mtsg_file_body_t;

/* One stored file: body + checksum. */
typedef struct MTSG_PACKED {
    mtsg_file_body_t body;  /* 0x439 bytes */
    /* Byte sum of the 0x439 body bytes, mod 0x10000. Written by 4000:6A48,
     * checked by 4000:69E1. Erasing writes zeros + sum+1 so the check fails
     * (4000:6A62/6A96). Natural saves: file1 0x5841, file2 0x590E,
     * file3 0x58DC. Confidence: confirmed. */
    uint16_t checksum;
} mtsg_file_t;

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif /* MAKAI_TOUSHI_SA_GA_SAVE_H */
