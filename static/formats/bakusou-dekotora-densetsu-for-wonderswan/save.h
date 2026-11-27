/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Bakusou Dekotora Densetsu for WonderSwan, from the
 * JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Save image layout: Bakusou Dekotora Densetsu for WonderSwan.
 *
 * Medium: cartridge SRAM bank 0, bytes 0x0000-0x00a9 (170 bytes used of 32 KiB).
 * Single slot: 8-byte signature + verbatim copy of RAM 0x03e0-0x047f (0xa0 bytes)
 * + 16-bit checksum. The console's internal EEPROM is not used.
 * Writer: 2000:06ca (ROM bank E0), via thunk f000:c6cc, DX=0x03e0 BX=0 CX=0xa0.
 * Loader: 2000:0735, via f000:c6db <- f000:d0ff <- title Continue f000:e442.
 * Checksum: sum of the 80 little-endian u16 words at 0x0008-0x00a7, mod 0x10000,
 * stored LE at 0x00a8. Loader compares signature then sum; on any mismatch it
 * copies nothing and Continue shows the no-save-data message (f000:e44a).
 */
#ifndef DEKOTORA_SAVE_H
#define DEKOTORA_SAVE_H

#include <stdint.h>

#define DEKOTORA_SAVE_SIZE 0x00aa
#define DEKOTORA_SIG "DECOTORA"

typedef struct {
    /* 0x0000: signature "DECOTORA". Loader rejects the save if any byte
     * differs (2000:0745-0783). Evidence: code + boot reads. confirmed */
    char signature[8];
    /* 0x0008: per-cargo race parameter. At race setup 2000:886d stores the
     * high byte of the first word of the cargo's 8-byte ROM table row
     * (bank E0:0x6cb4 + loaded_cargo*8, via f000:fb65 -> 2400:0b43).
     * 5 for the empty load (cargo 8), 10 for shellfish (cargo 0x0e).
     * Exact gameplay effect unknown (consumed by driving code). likely */
    uint8_t cargo_param;
    /* 0x0009: cargo condition, 5 (pristine) down to 0. Set to 5 at race start
     * (2000:8a2c), randomly decremented while driving (2000:a1d8-1e1, floor
     * 0). 5 in saves whose run had no cargo damage. likely */
    uint8_t cargo_condition;
    /* 0x000a: current town index (0 = Tokyo, 1 = Shizuoka). Printed in the
     * hub greeting (text control f000:c96d); destination copied here on
     * arrival (2000:1e23). Evidence: code + diff + screens. confirmed */
    uint8_t current_town;
    /* 0x000b: destination town index of the current delivery; printed as the
     * heading (text control f000:c978); written from the route table at job
     * start (2400:06b4). 0 = Tokyo, 1 = Shizuoka. confirmed */
    uint8_t destination_town;
    /* 0x000c: route length (leg count) of the current delivery, from the
     * route table (2400:06a5); used as loop count (2000:1c08). 2 in every
     * job save so far. likely */
    uint8_t route_length;
    /* 0x000d: origin town index, copied from current town when a job is taken
     * (2400:0693). 1 (Shizuoka) in the second-job save taken there. confirmed */
    uint8_t origin_town;
    /* 0x000e: cargo kind of the current job, copied from the picked cargo
     * (2400:0699 <- RAM 0x045a). 0 (empty) then 0x0e (shellfish). confirmed */
    uint8_t job_cargo_kind;
    /* 0x000f: route leg index being driven; cleared on a new job (2400:06b9),
     * advanced per leg (2000:1c12), used to find the next town (2400:06ea).
     * 1 after the first arrival, 0 in fresh job saves. confirmed */
    uint8_t route_leg;
    /* 0x0010: 21 bytes, zero in every save. guessed */
    uint8_t reserved_10[21];
    /* 0x0025: rival index (probable). Used as an index into a per-rival ROM
     * table for the driving stage (2000:884d <- table 2400:056b; also read
     * 2400:0ac5, f000:d434), cleared after a run (f000:e66a). 0 in all
     * saves. guessed */
    uint8_t rival_index;
    /* 0x0026: item/part flags, 34 bytes = 272 bits, bit n = item n (LSB
     * first). New game sets 14 starter bits (2400:09b1 list at E0:0x4bb3:
     * 0,26,47,73,89,105,121,132,143,154,165,201,242,250) plus bits 243-249
     * during the intro; shop purchases set bits (2400:0bad); bit 0 cleared
     * after the first run. Bit helpers 2400:07b4/07c6/07da. Individual bit
     * meanings unknown. likely */
    uint8_t item_flags[34];
    /* 0x0048: money (BP), 4-byte packed BCD little-endian, 8 digits.
     * Added with decimal adjust, saturating at 99999999 (2000:1fe9);
     * subtracted with floor at 0 (2000:1fb0). 0x96 = 96 BP on screen.
     * confirmed */
    uint8_t money_bcd[4];
    /* 0x004c: 2 bytes, zero in every save. guessed */
    uint8_t reserved_4c[2];
    /* 0x004e: u16 written at route setup (2400:0ad4/0ad9, value in BX).
     * Zero in every save; purpose unknown. guessed */
    uint16_t route_value;
    /* 0x0050: player name, 4 chars in the game's own 8-bit charset
     * (0x42 = hiragana A, 0xa2 = katakana A; full table unknown, text in
     * ROM is compressed). Entered at f000:d6c5. confirmed */
    uint8_t player_name[4];
    /* 0x0054: truck name, 8 chars, same charset. Entered at f000:d6e7.
     * confirmed */
    uint8_t truck_name[8];
    /* 0x005c: race-result value stored by the end-of-race code (f000:e672
     * stores its AL parameter to RAM 0x0434). 0x18 after the observed
     * (lost) race. Readers (f000:ea83/eae8) use it as an index into the
     * bank E0 table at 0x25a6 for result text (via 2400:072d/0744);
     * ==1 takes a special branch. likely */
    uint8_t race_result;
    /* 0x005d: auto-save switch from the daily report menu: 0 = ON, 1 = OFF
     * (bit 0). Stored from the menu (f000:ddfe <- RAM 0x0682); checked at
     * f000:d70d. Only byte differing between the ON/OFF save pair. confirmed */
    uint8_t autosave_off;
    /* 0x005e: 16 bytes, zero in every save; cleared per job (f000:d3fe writes
     * zeros). Job scratch. guessed */
    uint8_t job_scratch[16];
    /* 0x006e: cargo loaded on the truck (0 = none). Set when cargo is picked
     * (2000:1e4c), cleared on delivery (2000:1e1d). 8 (empty load) then
     * 0x0e (shellfish) in job saves. confirmed */
    uint8_t loaded_cargo;
    /* 0x006f: zero in every save. guessed */
    uint8_t reserved_6f;
    /* 0x0070: 1 since a new game; no writer found in ROM banks E0/F
     * (likely set from the driving bank or via an indexed store). guessed */
    uint8_t unknown_70;
    /* 0x0071: 9 bytes, zero in every save. guessed */
    uint8_t reserved_71[9];
    /* 0x007a: 5 since a new game; writer not found (same note as 0x0070).
     * guessed */
    uint8_t unknown_7a;
    /* 0x007b: 5 bytes, zero in every save. guessed */
    uint8_t reserved_7b[5];
    /* 0x0080: cargo list slot picked (0 = first). Written 2000:1e44, read
     * 2000:1e4f. 0 in all saves. likely */
    uint8_t cargo_choice;
    /* 0x0081: zero in every save. guessed */
    uint8_t reserved_81;
    /* 0x0082: kind of the picked cargo, from the cargo table
     * (2000:1e5d: table 0x0290[cargo_choice]); copied to 0x000e at job
     * start (2400:0696). 0x0e (shellfish) in the second-job save. confirmed */
    uint8_t cargo_kind;
    /* 0x0083: 5 bytes, zero in every save. guessed */
    uint8_t reserved_83[5];
    /* 0x0088: progress/event flags, 32 bytes = 256 bits, bit n = flag n
     * (LSB first). Many set at new game; observed deltas: bit 203 set when
     * a job is taken, bit 1 after the first run, bit 202 after visiting
     * the garage. Helpers 2400:07af/07c1/07d5. Most bits unknown. likely */
    uint8_t progress_flags[32];
    /* 0x00a8: checksum = sum of the 80 LE u16 words at 0x0008-0x00a7 mod
     * 0x10000. Verified on 106 saves. Mismatch => no-save-data. confirmed */
    uint16_t checksum;
} dekotora_save;

#endif
