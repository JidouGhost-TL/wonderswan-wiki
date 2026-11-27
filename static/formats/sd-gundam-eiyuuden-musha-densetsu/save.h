/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of SD Gundam Eiyuu Den - Musha Densetsu, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* SD Gundam Eiyuu Den - Musha Densetsu save image layout.
 *
 * Medium: cartridge SRAM, 32 KiB (0x0000-0x7FFF). The game uses the whole
 * battery RAM as working memory; the save record is a snapshot of two work
 * areas plus markers and a checksum, stored TWICE (two identical copies).
 * Internal EEPROM is untouched by the game (confirmed: identical before and
 * after saving).
 *
 * Record (0xA81 bytes) at 0x0CF8 (copy 0) and 0x1779 (copy 1):
 *   'B' | world block (copy of work 0x3980-0x3DA3, 0x424 bytes) | 'E'
 *   | party block (copy of work 0x06A0-0x0CF7, 0x658 bytes) | 'C' | sum16 (u16le)
 * Checksum = sum of ALL bytes of both blocks (markers excluded) & 0xFFFF.
 *
 * Writer:  d000:905b (event command 0x2A), copies work->slot, top-up markers.
 * Loader:  d000:90f5 (event command 0x2B), copies slot->work.
 * Verifier:d000:9136 (event command 0x2C), sum16 + B/E/C check, branch on fail.
 * Copy number (0/1) x 0xA81 = record base. Save command operands: copy# byte
 * plus two ignored words (5 operand bytes total).
 *
 * Confidence per field: confirmed / likely / guessed / unknown (see comments).
 * SRAM CPU addresses: SRAM offset N <=> CPU 0x1000:N (DS=0x1000 in game code).
 */
#ifndef SDGUNDAM_MUSHA_SAVE_H
#define SDGUNDAM_MUSHA_SAVE_H

#include <stdint.h>

/* On-disk layout: no padding. */
#if defined(__GNUC__) || defined(__clang__)
#define MUSHA_PACKED __attribute__((packed))
#else
#define MUSHA_PACKED
#pragma pack(push, 1)
#endif

#define MUSHA_SRAM_SIZE   0x8000u
#define MUSHA_RECORD_LEN  0x0A81u
#define MUSHA_COPY0_OFF   0x0CF8u
#define MUSHA_COPY1_OFF   0x1779u
#define MUSHA_WORLD_LEN   0x0424u   /* work 0x3980-0x3DA3 */
#define MUSHA_PARTY_LEN   0x0658u   /* work 0x06A0-0x0CF7 */
#define MUSHA_NOBJ        16u       /* map characters (slot 0 = player) */
#define MUSHA_NUNITS      11u       /* unit records (1-11) */
#define MUSHA_EQUIP_SLOTS 4u
#define MUSHA_EQUIP_LEN   9u        /* bytes per equipment descriptor */

/* Map/event state block: record +0x001..+0x424 (work 0x3980-0x3DA3). */
typedef struct {
    /* Pixel X of each map character; [0] = player. u16le[16]. -- confirmed
     * diff across real saves made by playing: [0] 0x158->0x148 (moved left
     * one tile), then 0x148->0x118 (3 tiles left). X/16 == tile_x. */
    uint16_t obj_x[MUSHA_NOBJ];
    /* Pixel Y of each map character. u16le[16]. -- likely
     * Y/16 == tile_y for most entries (entry 2 matches obj_y2 instead). */
    uint16_t obj_y[MUSHA_NOBJ];
    /* Second X per character (movement target/shadow copy; entry 0 is what the
     * map-draw path reads together with the facing). u16le[16]. -- likely
     * code f000:8782 reads entry 0; diff: moves together with obj_x. Entry 15
     * differs (0xFC vs 0x70). */
    uint16_t obj_x2[MUSHA_NOBJ];
    /* Second Y per character. u16le[16]. -- likely
     * code f000:8786 reads entry 0; entries 1,2 differ from obj_y (mid-move
     * snapshots). */
    uint16_t obj_y2[MUSHA_NOBJ];
    /* Per-character flag word (values 2/3/7 seen). u16le[16] bitflags. -- likely
     * code f000:8b02 (clear all), f000:8b1e (set bit 1), f000:8b3a (clear
     * bit 1) via event commands. */
    uint16_t obj_flags[MUSHA_NOBJ];
    /* Per-character appearance/sprite id (0x3C player, 0x53, 0x4A, 0x86...;
     * 0 in unused slots 13/14). u16le[16]. -- guessed (no reader found in the
     * fixed code banks; shape matches a per-character id table). */
    uint16_t obj_sprite[MUSHA_NOBJ];
    /* Tile column of each character (== pixel X / 16). u16le[16]. -- confirmed
     * diff across the same real saves: [0] 0x15->0x14 with X 0x158->0x148,
     * then 0x14->0x11 with X 0x148->0x118. */
    uint16_t obj_tile_x[MUSHA_NOBJ];
    /* Tile row of each character (== pixel Y / 16, following obj_y2 for
     * entry 2). u16le[16]. -- likely */
    uint16_t obj_tile_y[MUSHA_NOBJ];
    /* Per-character table, 0xFF where unused, two 4-zero gaps. 64 bytes. --
     * unknown (value only). */
    uint8_t  obj_aux[0x40];
    /* Mixed table: pointers (0x3394 x2), small words (0x25/0x26 pattern).
     * 64 bytes. -- unknown (value only). Contains 0x3CD0 at +0x10? No:
     * 0x3CD0 lives in event_state below; this region has no fixed-bank refs. */
    uint8_t  unk_c[0x40];
    /* All zero in every save seen. 128 bytes. -- unknown */
    uint8_t  zero_pad[0x80];
    /* Facing of each character: 1=down?/0/2/3 (d-pad bit 1/2/4/8 maps to
     * facing 1/0/2/3); entry 0 = player. u16le[16]. -- confirmed
     * code f000:87e4 (player, from d-pad at ctx+0x356), f000:8a45 (any char);
     * diff 1->3->2 across real saves made by playing. Entry 15 = 6 (special
     * slot). */
    uint16_t obj_facing[MUSHA_NOBJ];
    /* Per-character attribute set by event commands. u16le[16]. -- guessed
     * (code f000:8a6c writes it; meaning not identified). */
    uint16_t obj_attr[MUSHA_NOBJ];
    /* 7 unknown bytes (0C 2E 00 00 00 04 00 in a real save). -- unknown */
    uint8_t  unk_d[7];
    /* Party leader unit number (1-11), index into unit records. u8. -- likely
     * code f000:874a indexes unit table (n-1)*0x42 from 0x6C8 by it; value 6
     * matches Musha Gundam (LV 8, HP 50, EX 64 = status screen in a real
     * save). */
    uint8_t  leader_unit;
    /* Event/script progress state, 0x140 bytes: u16le/u8 fields plus 4-byte
     * ROM script/data addresses (e.g. 0x13AFF1, 0x13B255, 0x235125...). --
     * guessed (addresses verified to point at ROM script/table data:
     * 0x0A1874 holds a table containing 0x13AFF1/0x13B255).
     * Notable bytes: +0x108 (work 0x3CD0) = event-command result byte
     * (code d000:9d99..9e0d writes 0/1/2; value 4 in a real save); +0x10E
     * (work 0x3CD6, record 0x104F) = last-move raw d-pad bit (1/8/4 across
     * real saves made by playing, matching the facing inputs) -- likely. */
    uint8_t  event_state[0x140];
    /* Battle/party bookkeeping, 0x91 bytes, almost all zero in saves. --
     * guessed: work 0x3D08 (word) incremented all over the battle code
     * (d000:c868/c8fc/caa2/cb06/cb6e, d000:d661) and preset to 0x4A/0x8F/
     * 0x99/0x9F; work 0x3D11[bx] = party-list copy (d000:d647 write 0xFF,
     * d000:d76a read); work 0x3D0C/0x3D0E read by battle code; work 0x3D22
     * (record 0x109B) = 0x0A in a real save. */
    uint8_t  battle_work[0x91];
    /* Last 11 bytes of the world block (00 7B 00 FF FF FF 00 00 00 7B 00).
     * No absolute refs in the fixed code banks. -- unknown. (First pass
     * attributed these to d000:9d85..9df6, but that code writes 0x3CD0,
     * which is event_state+0x108, not here: corrected.) */
    uint8_t  tail11[11];
} MUSHA_PACKED musha_world_t; /* 0x424 bytes */

/* One equipment descriptor: 9 bytes copied from the ROM item table at
 * f000:0x0B30 + item_id*9 (code f000:b9b1). Internal layout unknown. */
typedef struct {
    uint8_t raw[MUSHA_EQUIP_LEN];
} MUSHA_PACKED musha_equip_t;

/* One unit record (0x42 bytes), unit n (1-11) at index n-1. */
typedef struct {
    /* Unit type/picture number, from the join command operand. u16le. --
     * guessed (code d000:a1ea writes script byte; also used at d000:a2b0 to
     * call f000:bc6f/bcd6 - sprite/palette setup). */
    uint16_t type;
    /* Current HP. u16le. -- confirmed: heal handlers (d000:a2a0, d000:a3b0)
     * copy hp_max->hp; damage clamp at f000:5ffa writes 0x6CA; status screen
     * d000:b3d9 shows it; unit 6 = 50 in a real save. */
    uint16_t hp;
    /* Maximum HP. u16le. -- confirmed (same evidence; unit 6 = 50). */
    uint16_t hp_max;
    /* Current EN. u16le. -- confirmed (d000:a2a8 copies en_max->en;
     * unit 6 = 25 in a real save). */
    uint16_t en;
    /* Maximum EN. u16le. -- confirmed (unit 6 = 25). */
    uint16_t en_max;
    /* Level. u16le. -- confirmed (join d000:a1db sets it, status d000:b3e7
     * shows it; unit 6 = 8 = LV 8). */
    uint16_t level;
    /* Four battle stats (swapped with an equipment-adjusted copy by
     * d000:1793..17cf against table 0x2C22). u16le[4]. -- likely */
    uint16_t stats[4];
    /* Set to 0 on join (d000:a212). u16le. -- guessed */
    uint16_t zero_14;
    /* Experience (EX) = level*level on join (d000:a1df/a1e1 mul). u16le. --
     * confirmed (status d000:b3ee; unit 6 = 64, unit 11 LV50 = 2500). */
    uint16_t exp;
    /* Zero word at +0x18 (join d000:a273 writes 0). u16le. -- guessed */
    uint16_t zero_18;
    /* Four equipment descriptors (slots start +0x1A/+0x23/+0x2C/+0x35 =
     * work 0x6E2/0x6EB/0x6F4/0x6FD, each 9 bytes). -- likely
     * code: readers all over d000:db31..eb2c and d000:a2d8..a320 address
     * exactly these four starts; join tail (d000:a21f..a272) takes 4
     * optional item words (FFFF = none) and passes each to f000:b98c,
     * which copies 9 bytes from ROM table 0xB30+id*9. Values differ per
     * unit; first bytes look like item ids (0A/2D/5F/77...). */
    musha_equip_t equip[MUSHA_EQUIP_SLOTS];
    /* Zero word at +0x3E. u16le. -- unknown (always 0). */
    uint16_t zero_3e;
    /* Present/recruited flag, set to 1 on join (d000:a218). u16le. -- likely
     * (1 for all 11 records in every save seen). */
    uint16_t present;
} MUSHA_PACKED musha_unit_t; /* 0x42 bytes */

/* Party/unit data block: record +0x426..+0xA7D (work 0x06A0-0x0CF7). */
typedef struct {
    /* Party size (2 in a real save). u8. -- likely (2 followed by 2 unit
     * nos). */
    uint8_t  party_count;
    /* Unit numbers in party order, 0xFF = empty (6, 7 in a real save). u8[11]. --
     * confirmed (status screen d000:b3cd indexes by it; d000:d643 copies
     * all 11; d000:d76a reads the 0x3D11 copy). */
    uint8_t  party_members[MUSHA_NUNITS];
    /* 11 bytes padding/unknown (0x6AC-0x6B6, all zero). -- unknown */
    uint8_t  hdr_pad1[11];
    /* Script-set counter (event cmd at d000:a02f stores a word here; branch
     * logic at d000:a03a..a0c9 compares/adds). u16le. -- guessed (0 in all
     * saves; status screen copies it to display var 0x231F via f000:310b,
     * so it also feeds the status display, e.g. page/portrait set). */
    uint16_t counter_6b7;
    /* 7 bytes padding/unknown (0x6B9-0x6BF, all zero). -- unknown */
    uint8_t  hdr_pad2[7];
    /* Unknown word (d000:9e25 writes; read with val_6c2 at f000:3f53/55d3
     * and d000:d108). u16le, 0 in saves. -- unknown */
    uint16_t val_6c0;
    /* Unknown word (d000:9e1a writes; 1 in every save seen; code only ever
     * compares it against 0 at f000:5932/595b/5971). u16le. -- unknown */
    uint16_t val_6c2;
    /* Unknown words (d000:8fba/8fc2 write; f000:3e6e/3e79 copy to 0x2FB4/
     * 0x2F82). u16le, 0 in saves. -- unknown */
    uint16_t val_6c4;
    uint16_t val_6c6;
    /* 11 unit records at +0x28. -- confirmed (join (n-1)*0x42 from 0x6C8). */
    musha_unit_t units[MUSHA_NUNITS];
    /* 4 bytes after the last unit record (01 01 08 00 = work 0x99E-0x9A1).
     * 0x99E is compared against 0/0x27 all over the menu/battle code
     * (d000:9edf..c63e) and 0x99F[bx]/0x9A0[bx] are indexed reads: shape of
     * a count + small table (probably items/equipment list header). --
     * guessed. */
    uint8_t  inv_hdr[4];
    /* 752 zero bytes (work 0x9A2-0xC97). Probably empty item/inventory
     * storage or padding. -- unknown */
    uint8_t  gap_zero[0x2F6];
    /* Bitflag bank A: 48 bytes = 384 flags (work 0xC98-0xCC7). Bit (id-1)
     * tested/set by f000:bd45+ ((id-1)/8 = byte, 1<<((id-1)%8) = mask). --
     * guessed story/collection progress flags (album? bosses? shops?).
     * a real save's bits set (1-based ids): 12, 22, 131, 132, 145, 195, 219,
     * 230; identical content in bank B in every save seen. */
    uint8_t  flags_a[48];
    /* Bitflag bank B: 48 bytes = 384 flags (work 0xCC8-0xCF7), same access
     * code (f000:bd61), same content as bank A in every real save checked
     * (maybe a confirmed/seen pair or a backup copy). -- guessed */
    uint8_t  flags_b[48];
} MUSHA_PACKED musha_party_t; /* 0x658 bytes */

/* One full save slot (0xA81 bytes). */
typedef struct {
    /* Start marker 'B' (0x42). Cleared to 0 before writing, set LAST, so a
     * torn write fails verification. -- confirmed (d000:9089/90d7,
     * check d000:917f). */
    uint8_t       marker_b;
    musha_world_t world;
    /* Middle marker 'E' (0x45). -- confirmed (d000:908e/90d2, d000:9178). */
    uint8_t       marker_e;
    musha_party_t party;
    /* End marker 'C' (0x43). -- confirmed (d000:9093/90cd, d000:9171). */
    uint8_t       marker_c;
    /* 16-bit byte sum over world+party (markers excluded), u16le. --
     * confirmed (d000:90aa/90c0 accumulate, d000:90c9 store, d000:916b
     * compare; recomputed OK on 61 real saves made by playing, both
     * copies). */
    uint16_t      checksum;
} MUSHA_PACKED musha_slot_t; /* 0xA81 bytes */

/* Whole 32 KiB SRAM image. */
typedef struct {
    /* 0x0000-0x069F: game working memory, not part of the save. -- confirmed
     * (changes on almost every step; writer never copies from it). */
    uint8_t     work_lo[0x6A0];
    /* 0x06A0-0x0CF7: live party block (copied to/from slots). -- confirmed */
    musha_party_t live_party;
    /* 0x0CF8-0x1778: save copy 0. -- confirmed */
    musha_slot_t slot0;
    /* 0x1779-0x21F9: save copy 1 (identical backup, written together). --
     * confirmed (base = copy# * 0xA81 at d000:9082; byte-identical in all
     * post-save states). Note: the boot path only reads copy 0 when it is
     * valid (power-on trace shows only copy-0 reads). */
    musha_slot_t slot1;
    /* 0x21FA-0x7FFF: game working memory, incl. live world block at
     * 0x3980-0x3DA3. -- confirmed */
    uint8_t     work_hi[0x5E06];
} MUSHA_PACKED musha_sram_t;

#if !defined(__GNUC__) && !defined(__clang__)
#pragma pack(pop)
#endif

#endif /* SDGUNDAM_MUSHA_SAVE_H */
