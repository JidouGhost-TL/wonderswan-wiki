/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digimon Adventure - Anode Tamer, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image layout: Digimon Adventure - Anode Tamer.
 *
 * Medium: 32 KB cartridge SRAM. The game also runs its live variables out of
 * the same chip (segment 0x1000); live addresses below equal SRAM offsets.
 * Internal EEPROM holds no save data (byte-identical before/after saving).
 *
 * Two identical framed copies ("slots"): slot 0 at 0x6000, slot 1 at 0x6B29
 * (stride 0xB29). Every save rewrites both; loading tries slot 0 first and
 * falls back to slot 1. Each field comment gives: meaning, encoding,
 * evidence (code address and/or observed diff), confidence.
 */

#ifndef ANODE_TAMER_SAVE_H
#define ANODE_TAMER_SAVE_H

#include <stdint.h>

#if defined(__GNUC__) || defined(__clang__)
#define SAVE_PACKED __attribute__((packed))
#else
#define SAVE_PACKED
#endif

#define SAVE_SLOT0_OFF   0x6000u
#define SAVE_SLOT1_OFF   0x6B29u
#define SAVE_SLOT_STRIDE 0x0B29u
#define SAVE_DATA_LEN    0x0B1Fu   /* always this length (2847) */
#define SAVE_GIFT_OFF    0x7800u

/* One Digimon record: 30 per save. Only records below digimon_count are used.
 * New records are built by record_init (f000:c4e9) + a 16-byte ROM copy. */
typedef struct {
    uint8_t in_use;      /* +0x00: 1 = holds a Digimon, 0 = empty slot.
                            Evidence: tested ==1 in mark_owned_species (f000:0ca9);
                            set to 1 by record_init. Dump: record 0 = 1, rest 0. Confirmed. */
    uint8_t species;     /* +0x01: species number (2 = Agumon, shown on status screen).
                            Evidence: indexes species_table in f000:0ca9; status
                            screen shows Agumon for this record. Confirmed. */
    uint8_t rom_block[16]; /* +0x02..+0x11: 16 bytes copied from a ROM table
                            (f000:f216 len 0x10 from pointers at c000:bfxx in
                            story_event_handler d000:8df4). Repeating
                            xx-yy-zz-ff pattern; probably technique/move list. Guessed. */
    uint8_t stat_b0;     /* +0x12: stat byte from species table entry +6 (value 3).
                            Possibly level or MP-related; status screen shows MP 3. Guessed. */
    uint8_t stat_b1;     /* +0x13: stat byte (0). Guessed. */
    uint8_t stat_b2;     /* +0x14: stat byte (0). Guessed. */
    uint16_t dp;         /* +0x15: DP (health), u16le. Evidence: c4e9 copies from
                            species table; 150 matches status screen "DP 150/150". Confirmed. */
    uint16_t ap;         /* +0x17: AP, u16le. 32 matches "AP 32/32". Confirmed. */
    uint16_t pp_or_sp;   /* +0x19: u16le, value 7. One of PP/SP (screen: PP 7, SP 10);
                            order vs +0x1b unresolved. Likely. */
    uint16_t sp_or_pp;   /* +0x1b: u16le, value 10. The other of SP/PP. Likely. */
    uint16_t vp;         /* +0x1d: VP, u16le. 24 matches "VP 24/24". Confirmed. */
    uint8_t stat_b3;     /* +0x1f: stat byte from species table entry +0x13 (value 3).
                            Possibly MP current (screen MP 3). Guessed. */
    uint8_t stat_b4;     /* +0x20: stat byte from species table entry +0x14 (value 8). Guessed. */
    uint8_t unk21[3];    /* +0x21..+0x23: zeroed by record_init, all zero in saves. Guessed. */
    uint8_t walk_lo;     /* +0x24: step counter A. Evidence: 1->7->9 across three
                            saves with walking between; live value rises while
                            walking (1,4,6,7). Start 0 at creation. Likely. */
    uint8_t walk_hi;     /* +0x25: step counter B, always equals walk_lo so far. Likely. */
    uint8_t unk26[9];    /* +0x26..+0x2e: zeroed by record_init, all zero. Guessed. */
    uint8_t rare;        /* +0x2f: rare flag: record_init sets 1 when its random
                            roll (d000:0413) returns 0, else 0. 0 in saves. Likely. */
    uint8_t unk30[4];    /* +0x30..+0x33: event/state bytes, zero as created by record_init
                            (afa/afb/afd); field code writes +0x30=2/+0x31..32=0x708
                            on one path (f000:3d8a). 0 in saves. Guessed. */
    uint8_t slots[20];   /* +0x34..+0x47: ten FF/00 pairs as created by record_init;
                            untouched in saves. Probably 10 empty sub-slots. Guessed. */
} SAVE_PACKED digimon_record_t; /* 0x48 bytes */

/* The 2847-byte saved data block (staging buffer at live 0x1938). */
typedef struct {
    uint8_t tag[16];     /* +0x00: ROM tag "ﾓﾝﾓﾝﾃﾞｼﾞﾓﾝ V002" (half-width katakana
                            + ASCII, NUL-padded) copied from c250:0004; load
                            rejects a copy whose tag differs (d000:5805). Confirmed. */
    uint8_t resume_mode; /* +0x10 (live 0a54): where Continue resumes: 0 = field map
                            (menu save), 1 = battle/arena path, 2 = special path.
                            Evidence: writers d000:7129 (=0), f000:df35 (=1),
                            d000:a465 (=2); dispatcher d000:5f00 branches 0/1/other.
                            Natural save = 0. Confirmed. */
    uint32_t money;      /* +0x11 (live 0a4c): u32le funds. Evidence: 32-bit add/sub
                            across shop/battle code (d000:c5ed, f000:a7eb),
                            clamped to 0x05F5E0FF = 99,999,999; zeroed at new game.
                            0 in saves. Likely. */
    uint32_t battle_pts; /* +0x15 (live 094c): u32le battle points. Evidence: +1/+3 in
                            battle_score (e000:c3d9), capped at 10000, reset to 0
                            by events/consumers (d000:8df4, e000:0e22). 13 in save. Likely. */
    digimon_record_t digimon[30]; /* +0x19 (live 0aca): party/box records. Confirmed. */
    uint8_t list_4082[32]; /* +0x889 (live 4082): 32-byte indexed table, 0xFF-cleared.
                            Read by battle code (e000:0e22), managed with val_40aa
                            (f000:055c/05f2/065e). 02 then FF fill in save. Guessed. */
    uint8_t val_40aa;    /* +0x8a9 (live 40aa): count/index for list_4082 (INC/DEC,
                            compared against 0x20/7). 1 in save. Likely. */
    uint8_t digimon_count; /* +0x8aa (live 40ac): used records in digimon[].
                            Evidence: loop bound in f000:0ca9, ++ on story/gift
                            gain (d000:8df4, d000:5805). 1 in save. Confirmed. */
    uint8_t unk_0a30[3]; /* +0x8ab (live 0a30): read by d000:ad37. FF FF FF. Guessed. */
    uint8_t val_0a34;    /* +0x8ae (live 0a34): battle/state byte, read by e000:b25b,
                            cleared by f000:5283. 0 in save. Guessed. */
    uint8_t val_0a2e;    /* +0x8af (live 0a2e): only saved/loaded and zeroed at new
                            game; no other code touches it. 0. Unknown. */
    uint8_t trigger[18]; /* +0x8b0 (live 0934): event triggers; N=1 starts story event
                            N once (d000:8df4 tests trigger+done pairs). New game
                            sets all 0 then [0]=1 (f000:ce01); save has [0]=1. Confirmed. */
    uint8_t capacity;    /* +0x8c2 (live 0a4a): max Digimon held. Evidence: init 8 at
                            new game, +2/+3/+5 in story code (d000:8df4, d000:c5ed),
                            gift path checks count < capacity. 8 in save. Confirmed. */
    uint8_t species[113]; /* +0x8c3 (live 1340): per species: 2 = owned (set from the
                            Digimon list by f000:0ca9 and d000:63e3), 1 = seen (set
                            by e000:e760), 0 = unknown. Save: [2]=2, [3]=1, [50]=1.
                            Confirmed. */
    uint8_t unk_13b2[73]; /* +0x934 (live 13b2): parallel species-ish table (set to 2
                            next to species[]=2 in d000:63e3; tested in f000:8ded).
                            All zero. Guessed. */
    uint8_t species_cnt[113]; /* +0x97d (live 0a56): per-species counter, INC with cap
                            100 (d000:966b, chapter-driven), set 1 on first gain
                            (d000:63e3). All zero. Likely. */
    uint8_t stale_0950[216]; /* +0x9ee (live 0950): 216 bytes copied into the save but
                            NEVER copied back on load (no 0x950 restore in d000:5805;
                            only field code f000:3d8a uses it live). All zero. Confirmed. */
    uint8_t unk_0a36[11]; /* +0xac6 (live 0a36): only saved/loaded and zeroed at new
                            game. All zero. Unknown. */
    uint8_t map;         /* +0xad1 (live 2838): current map id. Evidence: story/field
                            code assigns map ids (d000:8df4: 2,4,0xd,0xf,0x11;
                            d000:6dc6 compares ==4); 4 = desk island in save. Confirmed. */
    uint8_t px;          /* +0xad2 (live 2848): player X on the map. Evidence: live
                            0x58->0x28 walking left; event/field code moves it;
                            0x58 at the desk. Confirmed. */
    uint8_t py;          /* +0xad3 (live 284a): player Y on the map (0x48 at desk).
                            Same evidence family as px. Confirmed. */
    uint8_t order[18];   /* +0xad4 (live 2864): order table, identity 00..11 at new
                            game (f000:ce01), indexed lookups in field code
                            (d000:6dc6/7129). Unchanged in saves. Likely. */
    uint8_t flag_2858;   /* +0xae6 (live 2858): 0/1 event flag (set 1 in d000:8df4).
                            0 in save. Likely. */
    uint8_t done[12];    /* +0xae7 (live 282c): event done flags, set 1 after each
                            story event (d000:8df4), all 0 at new game. Save: none
                            done yet. Confirmed. */
    uint8_t flag_2958;   /* +0xaf3 (live 2958): 0/1 flag (set 1 in d000:afab, tested
                            in d000:8b21/afab). 0 in save. Likely. */
    uint8_t unk_4388[20]; /* +0xaf4 (live 4388): compared against 0xFF (d000:9585,
                            f000:d754). 5F E3 3A then FF/00 mix. Guessed. */
    uint8_t val_2a10;    /* +0xb08 (live 2a10): small counter (compared with 3, INC in
                            d000:c5ed). 0 in save. Guessed. */
    uint8_t story_id;    /* +0xb09 (live 29f4): story progress id: 0x1e at new game,
                            events advance to 0x1f/0x20 (d000:8df4). 0x1e in save. Likely. */
    uint8_t chapter;     /* +0xb0a (live 0a2c): chapter/area id: field menu sets 1..7
                            (d000:7129), battle resume compares 4/6/9/12/13 with
                            stage (d000:5f00). 0 in save. Likely. */
    uint8_t stage;       /* +0xb0b (live 0a2a): stage/round id paired with chapter
                            (d000:5f00 pairs, e000 battle code reads it). 0. Likely. */
    uint16_t tbl_0946[3]; /* +0xb0c (live 0946): three u16, indexed reads (e000:b25b)
                            and writes (f000:e6c9). All zero. Guessed. */
    uint16_t tbl_133a[3]; /* +0xb12 (live 133a): three u16, same accessor pair as
                            tbl_0946. All zero. Guessed. */
    uint8_t cnt_4302[3]; /* +0xb18 (live 4302): three counters, 0xFF at new game,
                            DEC in f000:8401. FF FF FF. Guessed. */
    uint16_t cnt_287e[2]; /* +0xb1b (live 287e): two u16 counters (INC, thresholds
                            0x1170/0x117a in d000:9a2b). All zero. Guessed. */
} SAVE_PACKED save_data_t; /* 0xB1F bytes */

/* One framed slot (0xB29 bytes on the chip). */
typedef struct {
    uint8_t  start;      /* 0x02. Missing marker = empty slot (d000:5538). Confirmed. */
    uint16_t len;        /* u16le, always SAVE_DATA_LEN. Confirmed. */
    save_data_t data;    /* Framed payload. */
    uint8_t  end;        /* 0x03. Confirmed. */
    uint8_t  crc_hi;     /* CRC-16/KERMIT residue over len+data+end, byte-swapped,
                            stored high byte first (crc_hi, crc_lo). d000:0580. Confirmed. */
    uint8_t  crc_lo;
    uint8_t  pad[4];     /* Unused zeros between copies. Confirmed. */
} SAVE_PACKED save_slot_t; /* 0xB29 bytes */

#endif
