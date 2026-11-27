/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Mobile Suit Gundam MSVS, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Mobile Suit Gundam MSVS - cartridge SRAM save format.
 *
 * The save lives in cartridge SRAM (256 Kbit = 32768 bytes). The game keeps
 * two identical copies (slots): copy A at 0x7000, copy B at 0x7800, each
 * 0x2FA bytes: 0x02 | u16 length (0x02F4) | 756-byte image | 0x03 | CRC-16.
 * The loader tries A first, then B. The internal EEPROM carries no save data
 * (identical across every observed save).
 * Every field comment gives: meaning, encoding, evidence, confidence.
 */
#ifndef MSVS_SAVE_H
#define MSVS_SAVE_H

#include <stdint.h>

#define MSVS_SRAM_SIZE   32768u
#define MSVS_SLOT_A      0x7000u
#define MSVS_SLOT_B      0x7800u
#define MSVS_SLOT_LEN    0x02FAu
#define MSVS_IMAGE_LEN   0x02F4u
#define MSVS_DECK_SLOTS  5u
#define MSVS_CATALOGUE   76u
#define MSVS_PILOTS      3u

/* One mobile-suit deck record (47 bytes). Built by deck_init_record
 * (d000:d075) from the cartridge catalogue (81 bytes per entry). */
typedef struct {
    /* Catalogue index of the suit in this deck slot (0 in slots past the
     * deck count). u8. Code: stored by d000:d075; diffs show 29/2/36.
     * Confirmed. */
    uint8_t type;
    /* Fixed spec bytes copied from catalogue entry bytes +0x2A..+0x31.
     * Raw bytes, meaning of individual bytes not decoded. Code d000:d075
     * plus byte-exact match against the cartridge for all observed suits.
     * Confirmed (copy source); individual bytes guessed. */
    uint8_t specs_a[8];
    /* Fixed spec bytes copied from catalogue entry bytes +0x34..+0x48
     * (the two bytes +0x32..+0x33 are skipped by the copy). Same evidence
     * as specs_a. Confirmed (copy source); individual bytes guessed. */
    uint8_t specs_b[21];
    /* Number of compatible-part entries listed below (0-6). u8.
     * Code d000:d075; observed 5/1/0 for the three suits. Confirmed. */
    uint8_t part_count;
    /* Catalogue indexes whose +0x49 key equals type+1 (unused tail is 0).
     * u8[6]. Code d000:d075; predicted lists match stored bytes exactly.
     * Confirmed. */
    uint8_t parts[6];
    /* Battle state, cleared to zero when the record is built; zero in every
     * observed save, no writer found yet. u8[10]. Guessed. */
    uint8_t runtime[10];
} msvs_deck_record; /* 0x2F bytes */

/* One pilot record (114 bytes). Written by pilot_register_and_save
 * (e000:cbce); slot index kept at 0x2028, record = 0x0E32 + idx * 0x72. */
typedef struct {
    /* 1 = pilot registered, 0 = empty slot. u8. Diffs (slot flips 0->1 at
     * registration) plus on-screen roster. Confirmed. */
    uint8_t registered;
    /* Pilot name, up to 43 bytes. Each hiragana character is stored as 0x26
     * followed by the half-width katakana code of the same sound
     * (JIS X 0201), with a separate 0xDE voiced mark where needed
     * ("a" = 26 B1, "azo" = 26 B1 26 BF DE); rest filled with 0xFF,
     * empty slots all 0x00. Diffs of two registered names. Confirmed. */
    uint8_t name[43];
    /* Portrait chosen at registration, 0-based in reading order. u8.
     * Diffs (0 and 3) against the select screen. Confirmed. */
    uint8_t portrait;
    /* Age. u8; also split by dice rolls over the four attack stats. Diffs
     * (15 and 18) plus code e000:cbce. Confirmed. */
    uint8_t age;
    /* Career 0-5 (civilian, MS cadet, MS soldier, space airman, ground
     * armour, navy sailor); picks rank and stat bases. u8. Code switch
     * plus diffs (0 and 1). Confirmed. */
    uint8_t career;
    /* Rank: 0 private 2nd class, 1 private 1st class (code allows up to 3
     * for career 2, unobserved). u8. Diffs plus status screens. Confirmed
     * for 0/1; higher values likely. */
    uint8_t rank;
    /* Mission ability, always set to 50 at registration. u8. Code plus
     * status screens (both pilots 50). Confirmed. */
    uint8_t mission;
    /* Personality: 1 normal, 2 aggressive (rolled). u8. Diffs plus status
     * screens. Confirmed. */
    uint8_t personality;
    /* Intuition: dice roll plus a career base (60/30/40). u8. Code plus
     * status screens (61 and 39). Confirmed. */
    uint8_t intuition;
    /* Piloting attack: career base plus an age share. u8. Code plus
     * status screens (5 and 11). Confirmed. */
    uint8_t piloting;
    /* Short-range attack: career base plus an age share. u8. Same
     * evidence (3 and 10). Confirmed. */
    uint8_t attack_short;
    /* Mid-range attack: career base plus an age share. u8. Same
     * evidence (3 and 9). Confirmed. */
    uint8_t attack_mid;
    /* Long-range attack: career base plus an age share. u8. Same
     * evidence (4 and 8). Confirmed. */
    uint8_t attack_long;
    /* Aptitude for space/ground/air/water, one byte each; starts at 2 in
     * all four (shown as C), careers 2-5 improve one to 1. u8[4]. Code
     * plus status screens. Confirmed for value 2; other letters likely. */
    uint8_t aptitude[4];
    /* Potential per suit family, 16 bytes, all 0 at registration except a
     * possible 0x14 bonus for career 2. u8[16]. Code plus status page 2
     * (all zero). Confirmed. */
    uint8_t potential[16];
    /* Unknown, zero at registration. Bit 7 of the first byte gates special
     * catalogue entries (read by d000:cefb). Bytes. Partly likely (bit 7
     * use), rest guessed. */
    uint8_t unknown_4b[21];
    /* Battle-result counters, cleared at registration (one word, four
     * words, three words, two bytes); writers not traced. Zero in every
     * observed save. Bytes. Guessed. */
    uint8_t battle_counters[18];
} msvs_pilot; /* 0x72 bytes */

/* The packed 756-byte save image (copy A at SRAM 0x7003, copy B at 0x7803,
 * live copy at 0x0B2E). Field order is the pack order of save_pack_unpack
 * (d000:4467, AL=0). */
typedef struct {
    /* Deck records; only the first deck_count are in use. Code d000:4467
     * block copy from 0x1BBA. Confirmed. */
    msvs_deck_record deck[MSVS_DECK_SLOTS]; /* +0x00, 0xEB bytes */
    /* Number of suits in the deck (3 in the observed saves). u8. Code plus
     * diffs. Confirmed. */
    uint8_t deck_count; /* +0xEB */
    /* Money, kept between 0 and 9999999; prices are refused above it,
     * purchases subtract, rewards add. u32le. Purchase/reward code plus
     * diffs (2600). Confirmed. */
    uint32_t money; /* +0xEC */
    /* Unknown byte from 0x0B1E; 0 in every observed save. u8. Guessed. */
    uint8_t unknown_b1e; /* +0xF0 */
    /* Progress level: the shop only offers suits whose required level
     * (catalogue +0x4F) is at or below it. u8. Filter code plus diffs (0).
     * Likely (only level 0 observed). */
    uint8_t progress; /* +0xF1 */
    /* Unlock bits for special catalogue entries (bit 0 -> entry 0x47,
     * bit 1 -> entry 0x46). u8 bitflags. Filter code; 0 observed. Likely. */
    uint8_t unlock; /* +0xF2 */
    /* Availability flags, one byte per catalogue entry: entries whose
     * part-key (+0x49) is 0 are flagged here (1, or 2 once progress is
     * nonzero). u8[76]. Filter code predicts the observed set exactly;
     * single sample. Likely. */
    uint8_t flags_a[MSVS_CATALOGUE]; /* +0xF3 */
    /* Availability flags for part-type catalogue entries (part-key +0x49
     * nonzero). u8[76]. Same evidence as flags A. Likely. */
    uint8_t flags_b[MSVS_CATALOGUE]; /* +0x13F */
    /* Pilot slots; only registered ones are used. Code plus diffs of two
     * registrations (third slot never observed filled; layout shared).
     * Confirmed. */
    msvs_pilot pilots[MSVS_PILOTS]; /* +0x18B, 0x156 bytes */
    /* Boot counter: raised by one at every power-on (d000:d3b7). u16le.
     * Code plus diffs (1). Confirmed. */
    uint16_t boot_counter; /* +0x2E1 */
    /* Unknown byte from 0x0A4C; 0 in every observed save. u8. Guessed. */
    uint8_t unknown_a4c; /* +0x2E3 */
    /* Signature "GUNDAM MSVS V12" plus zero byte, copied from the
     * cartridge; a mismatch after loading starts a fresh game. ASCII[16].
     * Code plus diffs. Confirmed. */
    char signature[16]; /* +0x2E4 */
} msvs_save_image; /* 0x2F4 bytes */

/* One full save slot (copy A at 0x7000, copy B at 0x7800). */
typedef struct {
    /* Start marker, always 0x02; the checker rejects anything else. u8.
     * Write/check code. Confirmed. */
    uint8_t start; /* +0x00 */
    /* Image length, always 0x02F4. u16le. Write/check code. Confirmed. */
    uint16_t length; /* +0x01 */
    /* Packed image (see above). Confirmed. */
    msvs_save_image image; /* +0x03 */
    /* End marker, always 0x03. u8. Write/check code. Confirmed. */
    uint8_t end; /* +0x2F7 */
    /* CRC-16/KERMIT (reflected 0x8408, init 0) over length+image+end
     * (slot+1, 0x2F7 bytes), low byte first. u16le. Recomputed over every
     * observed save; routine d000:0543. Confirmed. */
    uint16_t crc; /* +0x2F8 */
} msvs_save_slot; /* 0x2FA bytes */

#endif
