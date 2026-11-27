/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Super Robot Taisen Compact 2 Dai-3-bu: Ginga Kessen Hen, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save format: Super Robot Taisen Compact 2 Dai-3-bu, WonderSwan.
 * Medium: cartridge SRAM, 32 KiB (bank 0). The game's own code segment is d000.
 * Save area 0x33E7-0x7427; bytes 0x0000-0x33E6 are live game state (work tables
 * the writer copies from); 0x7428-0x7FFF unused (zero).
 * All multi-byte integers are little-endian. Marker value 0x007B = valid.
 */
#ifndef SRT_COMPACT2_PART3_SAVE_H
#define SRT_COMPACT2_PART3_SAVE_H

#include <stdint.h>

#pragma pack(push, 1) /* on-disk layout: no padding anywhere below */

#define SRT_SAVE_SRAM_SIZE   0x8000
#define SRT_SAVE_SIG         0x007B   /* save-area signature */
#define SRT_SAVE_SIG_OFF     0x33E7   /* signature (copy at 0x7424) */
#define SRT_SAVE_AREASUM_OFF 0x33E9   /* area checksum (copy at 0x7426) */
#define SRT_SAVE_SLOTS       3        /* 0 = battle suspend, 1 = Data 1, 2 = Data 2 */
#define SRT_SAVE_NUNITS      123      /* unit (robot) records per campaign slot */
#define SRT_SAVE_NPILOTS     95       /* pilot records per campaign slot */
#define SRT_SAVE_NWORDS      448      /* growth-table words per campaign slot */
#define SRT_SAVE_NSTOCK      20       /* item-stock counters per campaign slot */
#define SRT_SAVE_NTEXT       136      /* text bytes per campaign slot */
#define SRT_SAVE_NEXTRA      4        /* clear-record blocks */

/* One unit (robot) record, 17 bytes. Work table at SRAM 0x24D1,
 * accessor f000:526a (index*0x11+0x24D1). */
typedef struct {
    uint8_t flags;      /* +0x00: bit0 in your army, bit7 usable now (set by the
                           availability refresh at d000:4212 when bit0 is set and
                           group_mask matches RAM 0960); other bits unknown.
                           evidence: d000:4212 loop; observed values 0/1/0x69.
                           confidence: likely */
    uint8_t index;      /* +0x01: own index (0-122). evidence: d000:9458 writes
                           the loop counter here; observed values match position.
                           confidence: confirmed */
    uint8_t type;       /* +0x02: unit type id (default from ROM table d000:937C).
                           evidence: d000:9458 init. confidence: confirmed */
    uint8_t upgrade[3]; /* +0x03: six 4-bit upgrade levels, low nibble first.
                           evidence: d000:9458 clears; 16 units nonzero in the observed save.
                           confidence: likely */
    uint8_t reserved[4];/* +0x06: always zero in every observed save.
                           confidence: likely (unused) */
    uint8_t pilot;      /* +0x0A: assigned pilot index, 0xFF = none.
                           evidence: d000:9458 presets (0x90-0x93) for 6 units;
                           the observed save has 45 assigned. confidence: likely */
    uint8_t parts[5];   /* +0x0B: equipped strengthening parts, 0xFF = none.
                           evidence: d000:9458 fills 0xFF. confidence: guessed */
    uint8_t group_mask; /* +0x10: story-group mask; unit becomes usable when
                           (mask & RAM 0960) != 0 (d000:4221, c000:84B8).
                           evidence: code; observed values 0/1/0x80.
                           confidence: likely */
} srt_unit_t; /* sizeof = 17 */

/* One pilot record, 9 bytes. Work table at SRAM 0x2CFC, accessor f000:52CA. */
typedef struct {
    uint8_t flags;      /* +0x00: bit0 in army, bit7 usable now (d000:423C, same
                           rule as units with avail_mask); bit3 copied from a ROM
                           pilot-table flag at new game (d000:9458, meaning
                           unknown). observed values 0/1/9. confidence: likely */
    uint16_t unit;      /* +0x01: unit ridden, 0xFFFF = none. evidence: d000:429A
                           compares it with the battle unit; d000:9458 fills
                           0xFFFF. confidence: likely */
    uint8_t pilot_id;   /* +0x03: pilot id (default from ROM table d000:93F7).
                           evidence: d000:9458 init. confidence: confirmed */
    uint16_t points_lo; /* +0x04: experience/kill points, low 16 bits. evidence:
                           d000:c8F3 adds carry-over bonus here; c000:84C0 reads
                           +0x04/+0x06 as one 24-bit value. confidence: likely */
    uint8_t points_hi;  /* +0x06: points bits 16-23 (c000:84C0 via f000:8B3E).
                           confidence: likely */
    uint8_t unknown07;  /* +0x07: zero everywhere observed. confidence: guessed */
    uint8_t avail_mask; /* +0x08: story-group mask (same role as unit +0x10;
                           tested at d000:4251). d000:9458 sets 1.
                           confidence: likely */
} srt_pilot_t; /* sizeof = 9 */

/* Campaign part shared by all 3 slots (suspend slot holds it at 0x342B). */
typedef struct {
    uint32_t money;         /* +0x00: money (RAM 0244). New game: 1000000
                               (d000:CA15) or carried-over value (d000:C940).
                               Shown on the save list (d000:B1D4). observed as 1000000.
                               confidence: confirmed */
    uint32_t counter;       /* +0x04: second 32-bit counter (RAM 096B), cleared at
                               new game; 0 in every observed save. Feeds the
                               record-score computation (c000:8445: value minus
                               2000000 scaled into a 0-999 score). Exact meaning
                               unknown. confidence: guessed */
    uint16_t total_turns;   /* +0x08: total turns (RAM 0240); list shows value+1
                               (d000:B0EE). observed as 0, shown as 1.
                               confidence: confirmed */
    uint8_t  scene;         /* +0x0A: scene index, 0 = scene 1. Base stage count
                               from ROM table d000:A37C: {0,4,9,15,20,26,30,31}.
                               evidence: d000:B046; observed as 0 shown as scene 1.
                               confidence: likely */
    uint8_t  unknown0b;     /* +0x0B: unknown (0 in the observed save). confidence: guessed */
    uint16_t maps_cleared;  /* +0x0C: one bit per cleared map in this scene; list
                               shows popcount + scene base (d000:B046).
                               confidence: likely */
    uint8_t  event_flags[28]; /* +0x0E: rest of the 32-byte progress block
                               (RAM 08FC-091B); zero in the observed save.
                               confidence: guessed */
    uint8_t  owner_name[16];  /* +0x2A: owner name, console character codes
                               (A-Z = 0x0B-0x24, i.e. ASCII minus 0x36; 0x00 pad),
                               copied from internal-EEPROM words 0x30-0x37 by
                               d000:9D1E/9F44. observed as "WONDERSWAN" (10 codes).
                               confidence: confirmed (field), likely (decoding) */
    uint16_t birth_year;    /* +0x3A: birth year from console word 0x38, BCD
                               decoded (d000:9D1E). observed as 0 (blank profile).
                               confidence: confirmed */
    uint8_t  birth_month;   /* +0x3C: birth month from console word 0x39 low BCD
                               byte. confidence: confirmed */
    uint8_t  birth_day;     /* +0x3D: birth day from console word 0x39 high BCD
                               byte. confidence: confirmed */
    uint8_t  sex;           /* +0x3E: owner sex from console word 0x3A low byte
                               (0-2, d000:9F68). confidence: confirmed */
    uint8_t  blood_type;    /* +0x3F: owner blood type from console word 0x3A high
                               byte (0-4, d000:9F72). With the birthday feeds the
                               per-pilot 0-5 value at d000:9CB8. confidence:
                               confirmed */
    srt_unit_t  units[SRT_SAVE_NUNITS];   /* +0x40, 2091 bytes */
    srt_pilot_t pilots[SRT_SAVE_NPILOTS]; /* +0x86B, 855 bytes */
    uint16_t growth[SRT_SAVE_NWORDS];     /* +0xBC2, 896 bytes: per-id growth
                               levels; high byte = base (init from a ROM table
                               byte via f000:9E20, masked 0xFF00), low byte =
                               accumulated level capped at 10 (d000:9B04).
                               Exact subject (weapons/skills) unknown.
                               confidence: likely (structure), guessed (subject) */
    uint8_t  stock[SRT_SAVE_NSTOCK];      /* +0xF42: strengthening-part stock,
                               0-7 each. Fresh defaults from ROM table d000:C736
                               (19 bytes into stock[1..19], stock[0] stays 0);
                               carry-over fills 5 indexed entries with 3-bit
                               values (d000:C9BF); packing code clamps to 7
                               (c000:8524). confidence: likely */
    uint8_t  text[SRT_SAVE_NTEXT];        /* +0xF56: strings in game character
                               codes, 0xFF-terminated (names?). Copied from SRAM
                               work area 0x0EC9 (d000:A608/A376 table).
                               Encoding unknown. confidence: guessed */
    uint8_t  group_flags;   /* +0xFDE: story-route/party-group flags (RAM 0960).
                               Set by event-script op e000:7DA4 (clear-bits /
                               set-bits / assign); d000:9458 inits 1. observed as 0x80.
                               NOTE: not covered by the slot checksum (last 15
                               data bytes are outside the summed range).
                               confidence: likely */
} srt_campaign_t; /* sizeof = 0xFDF */

/* Data slot 1/2: campaign + marker + checksum. */
typedef struct {
    srt_campaign_t data; /* Data 1 at 0x53C2, Data 2 at 0x63A5 */
    uint16_t marker;     /* 0x007B = saved, 0xFFFF = empty. confidence: confirmed */
    uint16_t checksum;   /* 16-bit word sum over the first 0xFD0 bytes of data
                            (d000:AF88, slot path). confidence: confirmed */
} srt_dataslot_t; /* sizeof = 0xFE3 */

/* Suspend (Continue) slot battle part, 0x33F3-0x342A. Written by d000:A38E,
 * restored by d000:A8EA. Only the campaign part is checksummed with the slot;
 * layout below is from code only (no suspend save observed: marker 0xFFFF
 * in all 109 saves). Confidence: likely. */
typedef struct {
    uint16_t unk_096f;      /* 0x33F3 <- RAM 096F */
    uint16_t unk_0971;      /* 0x33F5 <- RAM 0971 */
    uint16_t battle_var48;  /* 0x33F7 <- RAM 0248 */
    uint16_t battle_var4a;  /* 0x33F9 <- RAM 024A (restored with bit 0x400 set) */
    uint16_t battle_var42;  /* 0x33FB <- RAM 0242 */
    uint16_t unk_08dc[16];  /* 0x33FD <- RAM 08DC, 32 bytes */
    uint8_t  unk_02fc;      /* 0x341D <- RAM 02FC */
    uint8_t  unk_02fb;      /* 0x341E <- RAM 02FB */
    uint16_t unk_0179;      /* 0x341F <- RAM 0179 */
    uint16_t unk_017b;      /* 0x3421 <- RAM 017B */
    uint16_t unk_017d;      /* 0x3423 <- RAM 017D */
    uint16_t unk_017f;      /* 0x3425 <- RAM 017F */
    uint16_t unk_0181;      /* 0x3427 <- RAM 0181 */
    uint16_t unk_0183;      /* 0x3429 <- RAM 0183 */
} srt_suspend_battle_t; /* sizeof = 0x38 */

/* Whole SRAM image. */
typedef struct {
    uint8_t  work[0x33E7];  /* live game state, incl. work tables at 0x0EC9
                               (text), 0x24D1 (units), 0x2CFC (pilots), 0x3053
                               (growth), 0x33D3 (stock). confidence: confirmed */
    uint16_t signature;     /* 0x33E7: 0x007B. confidence: confirmed */
    uint16_t area_sum;      /* 0x33E9: 16-bit word sum over 0x33EB-0x741A
                               (d000:AF88 area path). confidence: confirmed */
    uint32_t susp_money;    /* 0x33EB: suspend money. confidence: likely */
    uint32_t susp_counter;  /* 0x33EF: suspend counter. confidence: guessed */
    srt_suspend_battle_t susp_battle; /* 0x33F3. confidence: likely */
    /* 0x342B: suspend campaign header (turns/progress/owner) */
    uint16_t susp_turns;    /* confidence: likely */
    uint8_t  susp_progress[32]; /* confidence: likely/guessed */
    uint8_t  susp_name[16]; /* confidence: confirmed (field) */
    uint16_t susp_year;     /* confidence: confirmed */
    uint8_t  susp_mon, susp_day, susp_sex, susp_blood; /* confirmed */
    uint8_t  susp_battle_units[54][58]; /* 0x3463: on-map unit records
                               (d000:A38E/A8EA loops 0x36 x 0x3A via f000:5224).
                               confidence: likely */
    uint8_t  susp_battle_objs[64][14];  /* 0x409F: battle map objects
                               (loops 0x40 x 0x0E via f000:529E).
                               confidence: likely */
    srt_unit_t  susp_units[SRT_SAVE_NUNITS];   /* 0x441F. likely */
    srt_pilot_t susp_pilots[SRT_SAVE_NPILOTS]; /* 0x4C4A. likely */
    uint16_t susp_growth[SRT_SAVE_NWORDS];     /* 0x4FA1. likely/guessed */
    uint8_t  susp_stock[SRT_SAVE_NSTOCK];      /* 0x5321. likely */
    uint8_t  susp_text[SRT_SAVE_NTEXT];        /* 0x5335. guessed */
    uint8_t  susp_group_flags; /* 0x53BD <- RAM 0960. likely */
    uint16_t susp_marker;   /* 0x53BE: 0x007B = suspend present. confirmed */
    uint16_t susp_checksum; /* 0x53C0: word sum over 0x33EB-0x53BA. confirmed
                               (algorithm), likely (never valid in saves) */
    srt_dataslot_t slot1;   /* 0x53C2: Data 1 */
    srt_dataslot_t slot2;   /* 0x63A5: Data 2 */
    struct {                /* 4 clear-record blocks at 0x7388/0x73AF/0x73D6/0x73FD,
                               35 bytes data + marker + check. Written by c000:8676
                               from a gameplay menu (c000:8A6C) and at boot rebuild
                               (d000:AE6A); always empty (0xFFFF) in all saves. */
        uint8_t  data_a[26];/* <- SRAM work 0x0EFF (inside the text work area) */
        uint8_t  data_b[9]; /* <- RAM 0926: record values assembled by c000:8416
                               (turns clamped to 999, score from the 096B
                               counter, packed stock bits, pilot level average).
                               confidence: likely */
        uint16_t marker;    /* 0x007B = recorded. confidence: likely */
        uint16_t check;     /* plain word sum over data_a+data_b except the last
                               byte (c000:85EE block path). Unproven: no valid
                               instance exists. confidence: likely */
    } records[SRT_SAVE_NEXTRA];
    uint16_t signature_copy;/* 0x7424: second 0x007B. confirmed */
    uint16_t area_sum_copy; /* 0x7426: second area sum. confirmed */
    uint8_t  unused[0x8000 - 0x7428]; /* zero. likely */
} srt_save_t;

#pragma pack(pop)

#endif
