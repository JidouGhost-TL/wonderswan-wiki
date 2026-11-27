/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Hataraku Chocobo, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Hataraku Chocobo (WonderSwan, Japan) save format.
 *
 * Medium: cartridge SRAM (32 KiB). The save is two redundant 1 KiB slots:
 *   slot 0 at SRAM 0x7700-0x7AFF, slot 1 at SRAM 0x7B00-0x7EFF.
 * Both slots always hold identical bytes (the writer stores both, the
 * loader prefers slot 0 and falls back to slot 1).
 * The console internal EEPROM (ieep) is unused by this game.
 *
 * Each slot is a snapshot of the script-VM variable window SRAM 0x0210-0x060F
 * (script addresses 0x200-0x5FF plus the VM base 0x10). The live window keeps
 * running state; a save event copies it to both slots and fixes checksums.
 *
 * Protection: slot[0x3FE] must be 0x4B ('K', magic); slot[0x3FF] is the
 * checksum: sum of bytes 0x000-0x3FE modulo 256.
 *
 * Field values: erased/unprogrammed bytes read 0xFF. Progress programs bytes
 * to 0x00, small counters, or ID bytes. Three content generations observed:
 *   erased  = freshly initialized save (valid, starts newcomer flow),
 *   early   = campaign started (world map reached),
 *   ranch   = ranch menu exited at least once (farm + world progress).
 *
 * Confidence tags: [confirmed] code+diffs, [likely] diffs+trace pattern,
 * [guessed] single-event correlation or pure structure.
 */
#ifndef HATARAKU_CHOCOBO_SAVE_H
#define HATARAKU_CHOCOBO_SAVE_H

#include <stdint.h>

#define HATARAKU_SLOT_LEN   1024u
#define HATARAKU_SLOT0_OFF  0x7700u
#define HATARAKU_SLOT1_OFF  0x7B00u
#define HATARAKU_LIVE_OFF   0x0210u
#define HATARAKU_MAGIC      0x4Bu
#define HATARAKU_FORMAT_MARK 0x0Cu

/* One 8-byte progress record. [likely] Inactive records are 8x 0xFF;
 * active records keep 0xFF payload but program bytes 3-4 to 0x00. */
typedef struct {
    uint8_t payload_0_2[3]; /* +0: payload, 0xFF in all observed saves */
    uint8_t active[2];      /* +3: 0x00,0x00 when active, 0xFF,0xFF when empty */
    uint8_t payload_5_7[3]; /* +5: payload, 0xFF in all observed saves */
} hataraku_record_t; /* 8 bytes */

/* One 2-byte ID list entry. [likely] High byte always 0x80, low byte is the
 * ID (observed: 0x0E, 0x48, 0xAD, 0xBD, 0xBF, 0xC6 across live/saved data). */
typedef struct {
    uint8_t hi; /* 0x80 when programmed, 0xFF when empty */
    uint8_t id; /* ID byte, 0xFF when empty */
} hataraku_ident_t; /* 2 bytes */

typedef struct {
    /* +0x000 [confirmed] format mark, always 0x0C (writer copies it from the
     * live window; boot code initializes it; loader does not check it). */
    uint8_t format_mark;
    /* +0x001 [confirmed] reserved, always 0xFF. */
    uint8_t reserved_001[3];
    /* +0x004 [likely] progress flags, 56 bytes. All 0xFF in erased/early
     * saves; the ranch-exit save programs them to 0x00 with counter_a=0x06
     * and flag_b=0x01. Written as live bytes by gameplay before the save. */
    uint8_t progress_zero_0[4]; /* +0x004: 0x00 in ranch saves, else 0xFF */
    uint8_t counter_a;          /* +0x008: 0x06 in ranch saves, else 0xFF */
    uint8_t progress_zero_1[7]; /* +0x009: 0x00 in ranch saves, else 0xFF */
    uint8_t flag_b;             /* +0x010: 0x01 in ranch saves, else 0xFF */
    uint8_t progress_zero_2[39];/* +0x011: 0x00 in ranch saves, else 0xFF */
    /* +0x038 [confirmed] reserved, 0xFF in every saved slot. Live bytes show
     * transient values while traveling (overwritten, never saved). */
    uint8_t reserved_038[36];
    /* +0x05C [guessed] ranch-exit flag: 0x00 in ranch saves, 0xFF before.
     * Written to the live window by op_arrayset (trace PC 2000:22F1). */
    uint8_t flag_ranch;
    /* +0x05D [confirmed] reserved 0xFF. */
    uint8_t reserved_05d[5];
    /* +0x062 [guessed] ranch-exit counter: 0x01 in ranch saves, else 0xFF
     * (trace PC 2000:22F1). */
    uint8_t counter_ranch_1;
    /* +0x063 [confirmed] reserved 0xFF. */
    uint8_t reserved_063[5];
    /* +0x068 [guessed] ranch-exit counter: 0x02 in ranch saves, else 0xFF
     * (trace PC 2000:22F1). */
    uint8_t counter_ranch_2;
    /* +0x069 [confirmed] reserved, 0xFF in every saved slot. Live bytes show
     * transient travel state at +0xA4 (4x 0x03, never saved). */
    uint8_t reserved_069[63];
    /* +0x0A8 [guessed] triple 0x14,0x03,0x03 in ranch saves, 0xFF before.
     * Mirrors the triple at +0x344. Written by op_memcopy (trace 2000:2227). */
    uint8_t triple_a[3];
    /* +0x0AB [likely] zero pad, 0x00 in ranch saves, 0xFF before. */
    uint8_t zero_0ab[5];
    /* +0x0B0 [guessed] record header: 0x10 followed by 7x 0x00 in ranch
     * saves, 8x 0xFF before. */
    uint8_t header_b0[8];
    /* +0x0B8 [guessed] record header: 0x10 followed by 7x 0x00 in ranch
     * saves, 8x 0xFF before. */
    uint8_t header_b8[8];
    /* +0x0C0 [likely] progress table 1: 9 records of 8 bytes. All active in
     * ranch saves, all empty (0xFF) in erased/early saves. Refreshed (filled
     * 0xFF then programmed) by op_memfill/op_memcopy at the ranch exit. */
    hataraku_record_t table1[9];
    /* +0x108 [confirmed] unused, 0xFF in every saved slot (512 bytes). */
    uint8_t unused_108[0x200];
    /* +0x308 [likely] flag block, 28 bytes. Erased saves: all 0xFF. Early
     * saves program 7A09-7A0C and 7A15 to 0x00; ranch saves additionally
     * program 7A13-7A14, 7A16-7A18, 7A1C-7A23 to 0x00. 7A08, 7A0D-7A12,
     * 7A19-7A1B stay 0xFF (reserved). */
    uint8_t flag_block[28];
    /* +0x324 [confirmed] zero pad, 0x00 in all generations (19 bytes). */
    uint8_t zero_324[19];
    /* +0x337 [confirmed] constant 0x07,0x07 in all generations. */
    uint8_t const_07[2];
    /* +0x339 [likely] campaign flag: 0x01 once story progress was saved
     * (early/ranch), 0x00 in erased saves. */
    uint8_t campaign_started;
    /* +0x33A [confirmed] zero pad, 0x00 in all generations (10 bytes). */
    uint8_t zero_33a[10];
    /* +0x344 [guessed] triple 0x14,0x03,0x03 in early/ranch saves, 0xFF in
     * erased saves. Mirrors the triple at +0x0A8. */
    uint8_t triple_b[3];
    /* +0x347 [likely] zero pad, 0x00 in early/ranch saves, 0xFF erased. */
    uint8_t zero_347[5];
    /* +0x34C [guessed] record header: 0x10 + 7x 0x00 in early/ranch saves,
     * 8x 0xFF erased. */
    uint8_t header_4c[8];
    /* +0x354 [guessed] record header: 0x10 + 7x 0x00 in early/ranch saves,
     * 8x 0xFF erased. */
    uint8_t header_54[8];
    /* +0x35C [likely] progress table 2: 9 records of 8 bytes. All active in
     * early/ranch saves, all empty (0xFF) in erased saves. */
    hataraku_record_t table2[9];
    /* +0x3A4 [likely] ID list, 6 entries of 2 bytes. 0x80BD,0x80AD,0x8048 x4
     * in early/ranch saves, 0xFF x12 erased. Live low bytes vary with
     * progress (also seen: 0x0E, 0xBF, 0xC6). */
    hataraku_ident_t id_list[6];
    /* +0x3B0 [guessed] list trailer 0x08,0x01 in early/ranch saves, 0xFF
     * erased. */
    uint8_t list_trailer[2];
    /* +0x3B2 [likely] reserved zero, 0x00 in early/ranch saves (76 bytes),
     * 0xFF erased. */
    uint8_t zero_3b2[76];
    /* +0x3FE [confirmed] magic 0x4B ('K'). Checked by the loader
     * (ROM0:223EA slot 0, ROM0:2245A slot 1); mismatch = slot skipped. */
    uint8_t magic;
    /* +0x3FF [confirmed] checksum: (sum of bytes +0x000..+0x3FE) & 0xFF.
     * Computed by the writer (ROM0:22369/223C6 loops), verified by the
     * loader (ROM0:22403/22472 loops). */
    uint8_t checksum;
} hataraku_slot_t; /* 1024 bytes total */

typedef struct {
    hataraku_slot_t slot0; /* SRAM 0x7700, tried first */
    hataraku_slot_t slot1; /* SRAM 0x7B00, fallback; always identical */
} hataraku_save_t;

#endif
