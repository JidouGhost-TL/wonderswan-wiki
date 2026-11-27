/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Save format of SD Gundam Eiyuu Den: Kishi Densetsu (WonderSwan, Japan), from the JidouGhost-TL ghidra-wonderswan research wiki. */
/* save.h - SD Gundam Eiyuu Den: Kishi Densetsu (WonderSwan, Japan) save image.
 *
 * Medium: cartridge SRAM, 32 KiB (256 Kbit), raw byte image. The console's
 * internal EEPROM is never written by gameplay (identical in every observed
 * state) and the rest of SRAM outside the two record slots is live,
 * battery-backed work memory, not save data.
 *
 * Two identical save copies, each 0xA81 (2689) bytes:
 *   copy 0 at file offset 0x0CF8, copy 1 at 0x1779 (base = 0x0CF8 + slot*0xA81).
 * Each save event runs two script commands (opcode 0x2A, slot 0 then slot 1;
 * in ROM at 0x237FC6: 2A 00 <addr> 2A 01 <addr>), so both copies always match.
 * At boot the game checks copy 0 (opcode 0x2C); copy 1 is a spare the loader
 * (opcode 0x2B) can also address by slot number.
 *
 * Per copy: 0x42 'B' | 0x424 bytes of field/script state (RAM 0x3980-0x3DA3)
 *           0x45 'E' | 0x658 bytes of party/inventory   (RAM 0x06A0-0x0CF7)
 *           0x43 'C' | u16le checksum (16-bit sum of the 0xA7C data bytes).
 * NOTE: "RAM" here is the same SRAM chip: the live copies at 0x06A0/0x3980 are
 * battery-backed work memory, and the writer copies them into the slots.
 *
 * Evidence tags: code d000:xxxx/f000:xxxx = verified in disassembly/decompile;
 * diff = seen across natural saves; trace = seen in a save-moment write trace
 * between two saves; screen = visible in a screenshot.
 */
#ifndef SD_KISHI_SAVE_H
#define SD_KISHI_SAVE_H

#include <stdint.h>

/* Packed: this header maps a hardware byte image, so no padding is allowed. */
#if defined(__GNUC__) || defined(__clang__)
#define SDK_PACKED __attribute__((packed))
#else
#define SDK_PACKED
_Static_assert(sizeof(sdk_part_t) == 9, "sdk_part_t");
_Static_assert(sizeof(sdk_char_t) == 0x42, "sdk_char_t");
_Static_assert(sizeof(sdk_block1_t) == 0x424, "sdk_block1_t");
_Static_assert(sizeof(sdk_block2_t) == 0x658, "sdk_block2_t");
_Static_assert(sizeof(sdk_copy_t) == 0xA81, "sdk_copy_t");
_Static_assert(sizeof(sdk_sram_t) == 0x8000, "sdk_sram_t");

#endif

#define SDK_SRAM_SIZE   0x8000u
#define SDQ_COPY0_OFF   0x0CF8u
#define SDQ_COPY_SIZE   0x0A81u   /* 2689 */
#define SDK_COPY1_OFF   (SDQ_COPY0_OFF + SDQ_COPY_SIZE)  /* 0x1779 */
#define SDK_BLOCK1_LEN  0x0424u   /* field/script state, from RAM 0x3980 */
#define SDK_BLOCK2_LEN  0x0658u   /* party/inventory, from RAM 0x06A0 */
#define SDQ_MARK_B      0x42u
#define SDQ_MARK_E      0x45u
#define SDQ_MARK_C      0x43u

/* 9-byte equipment/part entry (parts list and the 4 equip slots of each
 * character record share this layout). Built by f000:b19d. */
typedef struct {
    uint8_t number;     /* part number (0 = empty slot). confirmed: catalogue
                           (f000:bc6f kind=1) and stat-table (f000:b11f) index
                           by this byte; shop/give ids land here. */
    uint8_t kind;       /* part kind (1 for ordinary parts). likely: always 1
                           in saves; f000:b88a looks up the value word by it. */
    uint8_t tab[3];     /* per-part table bytes from ROM (via f000:b776 tables,
                           scratch 0x67FD). confirmed deterministic, NOT random:
                           identical parts share them; first-pass "rolled"
                           claim disproved by code. */
    uint16_t kind_val;  /* kind table value (4 for kind 1). likely. */
    uint16_t kind_par;  /* kind table parameter (0). likely. */
} SDK_PACKED sdk_part_t;           /* sizeof = 9 */

/* One character record: 11 records of 66 (0x42) bytes. Written by the join
 * script command (d000:a1c5: level, exp=level*level, form, HP/EN from script
 * operands), form change (d000:a287), equip (f000:b99d) and stat recalc
 * (f000:bba6: stat[i] = growth_pct(form,i) * level / 50 + bonus). */
typedef struct {
    uint16_t form;      /* unit form / suit number. likely: set by join
                           (d000:a1ea) and form-change (d000:a29c) commands. */
    uint16_t hp;        /* current HP. likely: refilled from max_hp by form
                           change (d000:a2a4); equals max in all saves (full
                           health); item 1 heals 20 HP (screen). */
    uint16_t max_hp;    /* maximum HP. likely: join operand (d000:a1fc). */
    uint16_t en;        /* current 2nd points (EN). likely: refilled from
                           max_en (d000:a2ac); "EN" is a genre-label guess. */
    uint16_t max_en;    /* maximum 2nd points. likely: join operand. */
    uint16_t level;     /* level. confirmed: join operand (d000:a1db); stat
                           recalc multiplies by it (f000:ba60/bba6). */
    uint16_t stats[4];  /* four battle stats. confirmed: recomputed from level,
                           form growth table (ROM f000:BE6B) and equip percent
                           modifiers (f000:bba6/b144/b11f) plus bonus. */
    uint16_t unk14;     /* unknown, cleared on join. guessed: written
                           (d000:a212), read (f000:3ab9); 0 in all saves. */
    uint16_t exp;       /* experience, level squared at join. confirmed:
                           d000:a1df multiplies level*level; 6/30/50 ->
                           36/900/2500 in saves. */
    uint16_t bonus;     /* stat bonus added to all four stats. likely: added by
                           f000:bba6 (rec+0x18), cleared by join (d000:a273). */
    sdk_part_t equip[4];/* four equipped 9-byte parts. confirmed layout:
                           f000:b99d swaps with parts list; d000:a2c7 reads
                           byte 0 of each for the catalogue. */
    uint16_t unk3e;     /* unknown. guessed: no code refs found; 0 in saves. */
    uint16_t joined;    /* 1 once the character joined. likely: set by join
                           (d000:a218); 1 for all 11 records in saves. */
} SDK_PACKED sdk_char_t;           /* sizeof = 0x42 */

/* Field/script state block (0x424 bytes, RAM 0x3980; record +0x001). Offsets
 * below are RAM addresses. The script interpreter (d000:8940) keeps its state
 * struct here (far pointer at d000:7e90/b112 = 1000:3980). */
typedef struct {
    uint16_t obj_x_px[16];  /* 0x3980 per-object X in pixels (obj 0 = party);
                               = tile*16+8. likely: diff tracks tile X. */
    uint16_t obj_y_px[16];  /* 0x39A0 per-object Y in pixels. likely. */
    uint16_t obj_x_px2[16]; /* 0x39C0 2nd X per object (camera follows it,
                               d000:a82b reads state+0x40). likely. */
    uint16_t obj_y_px2[16]; /* 0x39E0 2nd Y per object. likely. */
    uint8_t  unk_a[64];     /* 0x3A00 unknown per-object data. unknown. */
    uint16_t obj_tile_x[16];/* 0x3A40 per-object tile X. likely: obj0 = 1/6/5/2
                               across saves, tracks walking. */
    uint16_t obj_tile_y[16];/* 0x3A60 per-object tile Y. likely. */
    uint8_t  unk_b[256];    /* 0x3A80 unknown per-object data (0xFFFF entries
                               present). unknown. */
    uint16_t obj_facing[16];/* 0x3B80 facing number per object (0-3). likely:
                               obj0 = 1/0/2/2, matches facing_mask. */
    uint8_t  unk_c[32];     /* 0x3BA0 unknown. unknown. */
    uint8_t  map_request;   /* 0x3BC0 map the script asks for; loads it when it
                               differs from current_map (d000:a016). likely. */
    uint8_t  _pad_bbc1;
    uint8_t  unk_c2[16];    /* 0x3BC2 unknown. unknown. */
    uint16_t shake[3];      /* 0x3BD2 screen-shake counters/step. likely:
                               d000:a82b uses state+0x252/+0x256. */
    uint8_t  unk_d8[8];     /* 0x3BD8 unknown. unknown. */
    uint8_t  camera_mode;   /* 0x3BE0 0 = follow object, 1 = fixed. likely:
                               d000:a82b state+0x260. */
    uint8_t  unk_e1[28];    /* 0x3BE1 unknown. unknown. */
    uint8_t  camera_moved;  /* 0x3BFD camera-moved result flag. likely: written
                               by d000:a82b (state+0x27D). */
    uint8_t  unk_fe;        /* 0x3BFE unknown. unknown. */
    uint16_t camera_follow; /* 0x3BFF followed object (0xFF none). likely. */
    uint16_t camera_y;      /* 0x3C01 camera Y. likely. */
    uint16_t camera_x;      /* 0x3C03 camera X. likely. */
    uint8_t  unk_105[203];  /* 0x3C05 unknown. unknown. */
    uint8_t  script_result; /* 0x3CD0 last script-command result (menu choice,
                               yes/no, check outcome). confirmed: interpreter
                               writes state+0x350 (d000:8940 and opcodes). */
    uint8_t  unk_351[5];    /* 0x3CD1 unknown script words (refs to +0x352/
                               +0x354, e.g. d000:9708). unknown (byte 0x3CD2
                               = 3 in first save, 0 later). */
    uint16_t facing_mask;   /* 0x3CD6 player facing as a bit (1/2/4/8).
                               likely: 1/2/4/2 across saves. */
    uint32_t script_pc;     /* 0x3CD8 script position (linear ROM address).
                               confirmed: interpreter pc (d000:8940+0x358);
                               the save command stores its resume operand here
                               (d000:9076; 0x237FE4 in all saves = the ROM
                               address right after the save-event script's
                               message commands). */
    uint32_t script_stash;  /* 0x3CDC stashed script position for event return.
                               likely: written only by d000:9734/973e (current
                               pc saved when an event/encounter script takes
                               over), restored by 9777/9781/97a7/97b1; equals
                               the live call-stack top in all saves. */
    uint32_t script_stack[8];/* 0x3CE0 script call stack (return addresses).
                               confirmed: pushed by d000:7e94. */
    uint16_t stack_index;   /* 0x3D00 live top index (push: (i-1)&7, pop:
                               pc=stack[i], i=(i+1)&7). confirmed: d000:7e94/
                               d000:7ede; 7 in all saves = one live call. */
    uint16_t unk_382;       /* 0x3D02 unknown script word. guessed: writers
                               d000:8de0/9f96, readers d000:a925/a999. */
    uint16_t encounter_fl;  /* 0x3D04 encounter gating flags. likely: written
                               by d000:96cb, tested by the encounter opcode
                               (d000:971e/9769) before stashing pc. */
    uint8_t  current_map;   /* 0x3D06 current map; loader rebuilds it via
                               d000:839e (d000:9129). likely: 0x0B (same town)
                               in all saves. */
    uint8_t  _pad_3d07;
    uint16_t battle_cnt[2]; /* 0x3D08 counters advanced by battle code.
                               guessed: INC [0x3d08] at d000:c868 etc. */
    uint16_t battle_index;  /* 0x3D0C index used by battle code. guessed:
                               d000:d766; 0 in early saves, 0xE6 later. */
    uint8_t  unk_38e[131];  /* 0x3D0E unknown. unknown. */
    uint8_t  menu_sel;      /* 0x3D91 menu selection byte. guessed: used by
                               script/menu code (d000:9d88, d000:b654). */
    uint16_t shop_id;       /* 0x3D92 shop good id (state+0x412). likely:
                               menu writes (d000:c13a), buy/sell read
                               (d000:a044/a0cc). */
    uint16_t shop_index;    /* 0x3D94 list index for part sales (+0x414).
                               likely: menu writes (d000:c669), sell reads
                               (d000:a0e9) into parts_remove. */
    uint16_t shop_flag_a;   /* 0x3D96 menu flag 0/1 (+0x416). guessed: written
                               by menu code (d000:c13e...). */
    uint16_t shop_flag_b;   /* 0x3D98 menu flag 0/1 (+0x418). guessed. */
    uint16_t shop_price;    /* 0x3D9A price of the current good (+0x41A).
                               likely: menu writes (d000:c157), buy compares/
                               subtracts, sell adds half (d000:a03d/a0b6). */
    uint8_t  unk_41c[8];    /* 0x3D9C unknown. unknown. */
} SDK_PACKED sdk_block1_t;             /* sizeof = 0x424 */

/* Party/inventory block (0x658 bytes, RAM 0x06A0; record +0x426). */
typedef struct {
    uint8_t  team_count;    /* 0x06A0 team size. confirmed: cleared (d000:a172),
                               incremented (d000:a1b4); 0 in saves. */
    uint8_t  team_list[11]; /* 0x06A1 team character numbers, 0xFF empty.
                               likely: d000:a17d/a1a6; all empty, matches the
                               "own no units" screen. */
    uint8_t  unk_6ac[11];   /* 0x06AC unknown, zero. unknown. */
    uint16_t money;         /* 0x06B7 money, cap 9999. confirmed: set
                               (d000:a034), buy subtracts (d000:a066/a09a),
                               sell adds half with cap (d000:a0c9); screen
                               shows 00G. */
    uint8_t  unk_6b9[7];    /* 0x06B9 unknown, zero. unknown. */
    int16_t  enemy_a;       /* 0x06C0 story value A. likely: set by story
                               events (d000:9e25); enemy power =
                               (A+B)*2 + 1d6 (f000:3f53). */
    int16_t  enemy_b;       /* 0x06C2 story value B (d000:9e1a). likely. */
    uint8_t  unk_6c4[4];    /* 0x06C4 unknown. unknown. */
    sdk_char_t chars[11];   /* 0x06C8 11 character records (see above). */
    uint8_t  item_count;    /* 0x099E consumable entries used. confirmed:
                               buy refuses at 39 (d000:a079); add/remove keep
                               the list dense (f000:b234/b2af). */
    struct { uint8_t id, qty; } items[200]; /* 0x099F [id, qty] pairs.
                               confirmed: find/add/remove (f000:b030/b234/
                               b2af), qty cap 99; id 1 = Repair Device x8
                               (screen shows 8, heals 20 HP). */
    uint8_t  parts_count;   /* 0x0B2F parts entries used. confirmed: INC/DEC
                               (f000:b654/b6b8); 0 in all saves. */
    sdk_part_t parts[40];   /* 0x0B30 40 nine-byte parts (see sdk_part_t).
                               likely: same builder (f000:b19d) as equip;
                               empty in all saves so subfields are confirmed
                               from code + equip bytes, not live parts. */
    uint8_t  cata_owned[48];/* 0x0C98 catalogue: currently owned (384 bits).
                               likely: bit (mapped-1) set on obtain
                               (f000:bcd6); mapped number via ROM tables
                               (f000:bc6f @ f000:BECF/BED5); clear path
                               (DX=2) exists but no caller decoded. */
    uint8_t  cata_ever[48]; /* 0x0CC8 catalogue: ever obtained, set-only.
                               likely: set with owned when DX=0 (f000:bcd6). */
} SDK_PACKED sdk_block2_t;             /* sizeof = 0x658 */

/* One full save copy (0xA81 bytes) at 0x0CF8 + slot*0xA81. */
typedef struct {
    uint8_t      mark_b;     /* 0x42 'B'. confirmed: written last as the commit
                               flag (d000:90d7), checked (d000:917f). */
    sdk_block1_t st;         /* field/script state. */
    uint8_t      mark_e;     /* 0x45 'E'. confirmed: d000:90d2/9178. */
    sdk_block2_t party;      /* party/inventory. */
    uint8_t      mark_c;     /* 0x43 'C'. confirmed: d000:90cd/9171. */
    uint16_t     checksum;   /* 16-bit sum of the 0xA7C data bytes (markers
                               excluded). confirmed: written d000:90c9,
                               checked d000:916b; recomputed over every valid
                               save image; trace shows CX accumulation. */
} SDK_PACKED sdk_copy_t;               /* sizeof = 0xA81 */

/* Whole 32 KiB SRAM image. */
typedef struct {
    uint8_t  work_low[SDQ_COPY0_OFF]; /* 0x0000-0x0CF7 live work memory,
                               incl. the live party block at 0x06A0. */
    sdk_copy_t copy[2];     /* the two save copies. */
    uint8_t  work_high[SDK_SRAM_SIZE - (SDK_COPY1_OFF + SDQ_COPY_SIZE)];
                            /* 0x21FA-0x7FFF live work memory, incl. the live
                               script state at 0x3980. */
} SDK_PACKED sdk_sram_t;

_Static_assert(sizeof(sdk_part_t) == 9, "sdk_part_t");
_Static_assert(sizeof(sdk_char_t) == 0x42, "sdk_char_t");
_Static_assert(sizeof(sdk_block1_t) == 0x424, "sdk_block1_t");
_Static_assert(sizeof(sdk_block2_t) == 0x658, "sdk_block2_t");
_Static_assert(sizeof(sdk_copy_t) == 0xA81, "sdk_copy_t");
_Static_assert(sizeof(sdk_sram_t) == 0x8000, "sdk_sram_t");

#endif
