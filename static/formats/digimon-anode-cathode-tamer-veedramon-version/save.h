/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Digimon - Anode Tamer & Cathode Tamer, Veedramon Version (HK English), from the JidouGhost-TL ghidra-wonderswan research wiki.
 */

/* Save image layout: Digimon - Anode Tamer & Cathode Tamer, Veedramon Version (HK English).
 *
 * Medium: 32 KB cartridge SRAM. The game also runs its live variables out of
 * the same chip (segment 0x1000), so live addresses below equal SRAM offsets.
 * The console internal EEPROM (2 KB) is byte-identical before/after saving and
 * holds no save data.
 *
 * Two identical framed copies: copy 0 at 0x6000, copy 1 (backup) at 0x6B29
 * (stride 0xB29). Every save rewrites both from a staging buffer; loading
 * tries copy 0 first and falls back to copy 1. Each field comment gives:
 * meaning, encoding, evidence (code address and/or observed diff), confidence
 * (confirmed / likely / guessed / unknown).
 *
 * Text encoding ("game letter codes"): 0x21-0x3A = A-Z, 0x3E-0x57 = a-z,
 * 0x00 = space, 0xFF = end/pad. Verified against the ROM species name list
 * (file 0x370040) and dialogue text.
 */

#ifndef VEEDRAMON_SAVE_H
#define VEEDRAMON_SAVE_H

#include <stdint.h>

#define SAVE_COPY0_OFF   0x6000u
#define SAVE_COPY1_OFF   0x6B29u
#define SAVE_COPY_STRIDE 0x0B29u
#define SAVE_DATA_LEN    0x0B1Fu   /* always 2847 data bytes */
#define SAVE_GIFT_OFF    0x7800u

/* One Digimon record: 30 per save. Only records below digimon_count are used.
 * New records are built by record_setup (f000:02da for the starter, story
 * events, gift path): ee4d:074d fills stats from the ROM species table
 * (file 0x3C0260 + species*23, bytes 2..16 -> record +0x12..+0x20) and a
 * 16-byte name pair is copied from the ROM name pool (pointers at C8B1:0008).
 */
typedef struct {
    uint8_t in_use;      /* +0x00: 1 = holds a Digimon, 0 = empty slot.
                            Evidence: tested ==1 in mark_owned_species
                            (f000:0ce3) and the step handler (e000:b6ed);
                            dump: record 0 = 1, rest 0. Confirmed. */
    uint8_t species;     /* +0x01: species number (2 = Agumon; full list in
                            parse_save.py, from ROM file 0x370040).
                            Evidence: indexes species_table in f000:0ce3;
                            status screen shows Agumon for species 2.
                            Confirmed. */
    uint8_t name[8];     /* +0x02: nickname, game letter codes, FF end/pad
                            ("Agumon"). Evidence: gift path fills +0x02..+0x09
                            from the ROM species name list (d000:5e28-5e6e);
                            Unit list/status screens show it. Confirmed. */
    uint8_t name2[8];    /* +0x0A: second 8-byte name in the same codes
                            ("Biyomon" for the starter). Format confirmed;
                            purpose unknown: not shown on the Unit list or
                            status screens; starter copy pulls the 8 bytes
                            following the species name in the ROM name pool
                            (f000:02da, C8B1:0008 -> file 0x3C8AD6); story
                            recruits get their table neighbours the same way
                            (d000:9552 etc.); the gift path stores an empty
                            name here (d000:5e6e writes FF). Unknown. */
    uint8_t mp_max;      /* +0x12: value 3; status screen shows MP 3/3.
                            Likely one half of an MP max/current pair with
                            +0x1F (order unproven). Alternative: level. The
                            byte comes from the ROM species table. Likely. */
    uint8_t unk13[2];    /* +0x13: zero. Unknown. */
    uint16_t dp;         /* +0x15: DP (health), u16le. 150 matches the status
                            screen "DP 150/150". Confirmed. */
    uint16_t ap;         /* +0x17: AP, u16le. 32 matches "AP 32/32".
                            Confirmed. */
    uint16_t pp;         /* +0x19: PP, u16le. 7 matches "PP 7/7". Note the
                            record stores PP before SP while the status screen
                            lists SP first. Confirmed. */
    uint16_t sp;         /* +0x1B: SP, u16le. 10 matches "SP 10/10".
                            Confirmed. */
    uint16_t vp;         /* +0x1D: VP, u16le. 24 matches "VP 24/24".
                            Confirmed. */
    uint8_t mp_cur;      /* +0x1F: value 3; likely MP current (pair with
                            +0x12; order unproven). From the ROM species
                            table. Likely. */
    uint8_t cycle_down;  /* +0x20: starts 8 (species table). Every 161-step
                            cycle (species threshold 160 for Agumon, from ROM
                            tables C026/C872) decrements it unless 0
                            (e000:b7f9-b834). Mechanics confirmed; purpose
                            (what runs out) unknown. Guessed. */
    uint8_t up_cur;      /* +0x21: starts 0; +1 per 150 steps (when +0x25 wraps
                            at 150), capped at 8 (e000:b72a-b779). Likely UP
                            current: status screen shows UP 0/6. Likely. */
    uint8_t unk22[2];    /* +0x22: zero. Unknown. */
    uint8_t steps_cycle; /* +0x24: steps within the current ~161-step cycle;
                            ++ per step event, reset to 0 when the species
                            threshold is reached (e000:b718, b834). Observed
                            0x00->0x2C rising with walking across saves.
                            Confirmed. */
    uint8_t steps150;    /* +0x25: steps mod 150; ++ per step event, reset to 0
                            at 150 while +0x21 increments (e000:b706, b779).
                            Always equals +0x24 in our saves (both < 150).
                            Confirmed. */
    uint8_t unk26[14];   /* +0x26..+0x33: zero. New-game init touches +0x26,
                            +0x2F, +0x30 individually (f000:c007-c029) and
                            record_setup writes +0x2F = 0 (f000:0305), so
                            these hold separate subfields; all zero here.
                            Unknown. */
    uint8_t tech[10][2]; /* +0x34..+0x47: ten (id, ?) pairs, all (FF,00) here:
                            likely ten per-Digimon technique slots, empty.
                            Subformat guessed. */
} digimon_record_t; /* 0x48 bytes */

/* The 2847-byte saved data block (staging buffer at live 0x27CC). Offsets are
 * data-relative; add 0x6003 (copy 0) or 0x6B2C (copy 1) for file offsets. */
typedef struct {
    uint8_t tag[16];     /* +0x00 (ROM by side flag): "Anode" or "Cathode"
                            game tag, 15 half-width katakana/ASCII chars + 00:
                            file 0x3C2DAA or 0x3C2DBA, picked by game_side
                            (live 0x133E, d000:59a4). Continue tries the copy
                            as Anode then Cathode (d000:2ec1); a copy matching
                            neither tag is rejected (d000:5b5b). Natural saves
                            are Anode. Confirmed. */
    uint8_t resume_mode; /* +0x10 (live 0x0A58): where Continue resumes: 0 =
                            field map (field-menu save, d000:8467); 1 = set
                            after battle/event code (f000:cfca); 2 = second
                            saving routine (d000:aa10). Natural saves = 0.
                            Likely (dispatcher not traced). */
    uint32_t money;      /* +0x11 (live 0x0A4E): u32le funds. Evidence: 32-bit
                            add (f000:aff6/d296) / sub (f000:afc4, d000:d06d,
                            cd47/cee7 spend checks), zeroed at new game
                            (f000:bf9d), clamped to 0x05F5E0FF = 99,999,999
                            (f000:b00e/b014, d281). Always 0 in our saves.
                            Likely. */
    uint32_t battle_pts; /* +0x15 (live 0x094E): u32le battle points. +1 per
                            matching fighter (e000:a0ef/a13c), +3 per finished
                            opponent (e000:a173/a1aa), capped at 10000
                            (e000:a1b4), reset by events (d000:94b3). Rises
                            0->1->2->...->13 across early battle states; 13 in
                            the natural save. Likely. */
    digimon_record_t digimon[30]; /* +0x19 (live 0x0ACE): party records.
                            Confirmed. */
    uint8_t items[32];   /* +0x889 (live 0x4FC8): 32 item-id slots, FF =
                            empty; first is 02 here. Managed with item_count
                            (append f000:05a0, consume f000:0563, shop add
                            f000:0579 from ROM table C8AB:0008); battle code
                            reads entries and their 17-byte ROM params at
                            C876:0006 (e000:179e: param+7 == 4 branch).
                            Starter + story events grant entries. Likely. */
    uint8_t item_count;  /* +0x8A9 (live 0x4FF0): entries used in items[].
                            1 here. New game appends id 2 (-> 1, f000:c04e).
                            Compared against 0x20/7. Likely. */
    uint8_t digimon_count; /* +0x8AA (live 0x4FF2): used records in digimon[].
                            1 here. Loop bound in f000:0ce3; ++ on story/gift
                            gains (d000:958f, d000:5e97); gift path checks
                            count < capacity. Confirmed. */
    uint8_t timers_a[3]; /* +0x8AB (live 0x0A32): 3 countdown bytes, FF =
                            inactive. Ticked down alongside timers_b while
                            below a threshold (f000:8b61-8b81, bound
                            timer_count); compared equal against timers_b
                            (f000:5582). Mechanics likely; purpose (status
                            effects? minigame?) unknown. Guessed. */
    uint8_t timer_count; /* +0x8AE (live 0x0A36): active entries in the timer
                            arrays (0..3). 0 here. Loop bound (f000:8b52);
                            ==3 branch (f000:5568). Likely. */
    uint8_t unk_0a30;    /* +0x8AF (live 0x0A30): only saved/loaded and zeroed
                            at new game (f000:c071); no other code touches it.
                            0. Unknown. */
    uint8_t trigger[18]; /* +0x8B0 (live 0x0936): story-event triggers; 1 =
                            event requested. New game clears all then sets
                            [0]=1 (f000:c07a/c085); tested (indexed) by field/
                            battle/event code (d000:88c0/b981/c43e,
                            d000:9483/94ce.., f000:cfdc); [0]=1 still pending
                            in our saves. Confirmed. */
    uint8_t capacity;    /* +0x8C2 (live 0x0A4C): max Digimon held. 8 at new
                            game (f000:c08a); +2/+3 by story events
                            (d000:95e2/96bb/97e3), +5 elsewhere (d000:cb02);
                            gift path checks count < capacity (d000:5dd5). 8
                            here. Confirmed. */
    uint8_t species[113]; /* +0x8C3 (live 0x1346): per species: 2 = owned (set
                            from the Digimon list by f000:0ce3 at every save),
                            1 = seen, 0 = unknown. Save: [2]=2 (Agumon),
                            [3]=1 (Betamon) and [50]=1 (Kuwagamon), both
                            flipped 0->1 after the first battle.
                            Confirmed. */
    uint8_t parallel_13b8[73]; /* +0x934 (live 0x13B8): 73-byte table filled
                            with 2 by the same completion routine that fills
                            species[]=2 (d000:69e2-69ef); tested/written
                            indexed (e000:c491/c49d, f000:96ea). All zero.
                            Likely a parallel species-completion table (first
                            73 species); exact role unknown. Guessed. */
    uint8_t species_cnt[113]; /* +0x97D (live 0x0A5A): per-species counter,
                            ++ with cap 100 from chapter tables
                            (d000:9cd4-9f0d, e000:1d31; -- at e000:eaf1),
                            zeroed at new game (f000:c0b1), read at f000:6f7e.
                            All zero here (chapter 0 never runs it). Likely a
                            per-species battle/rank counter. Likely. */
    uint8_t stale_0952[216]; /* +0x9EE (live 0x0952): 216 bytes copied into
                            the save by d000:58ef but NEVER copied back on
                            load (d000:5b3d restores 0x0A5A then 0x0A38,
                            skipping 0x0952): the saved bytes are dead.
                            Live use is 3 x 72-byte records, byte 0 cleared
                            per record at new game (f000:c0c0), indexed use in
                            field code (f000:44xx/46xx/8a2e). All zero.
                            Confirmed (dead-on-load by code). */
    uint8_t unk_0a38[11]; /* +0xAC6 (live 0x0A38): only saved/loaded and zeroed
                            at new game (f000:c0d8). All zero. Unknown. */
    uint8_t map;         /* +0xAD1 (live 0x367E): current map id. 4 = lake
                            house area, 1 = facility hub, 3 =
                            west map. Set by field/events (d000:78f9,
                            d000:946e). Confirmed (diff + code). */
    uint8_t px;          /* +0xAD2 (live 0x368E): player X on the map.
                            0x48/0x18/0xC8 across the three saves; ++/-- per
                            step (d000:8f0c/8f18). Confirmed. */
    uint8_t py;          /* +0xAD3 (live 0x3690): player Y on the map.
                            0x58/0x48/0x48; ++/-- per step (d000:8f06/8f12).
                            Confirmed. */
    uint8_t map_asset[18]; /* +0xAD4 (live 0x36AA): per-map asset index table,
                            identity 00..11 (f000:c110-c165). map id indexes
                            it, then ROM tables (d000:7717/8bfc: C2E9/C2EB/
                            C339/C43E tile/data pointers). Likely. */
    uint8_t flag_369e;   /* +0xAE6 (live 0x369E): 0/1 event flag, set 1 in
                            mode-1 event processing (d000:9b45/9b76), tested
                            (d000:981b), cleared at new game (f000:c106). 0
                            here. Likely. */
    uint8_t done[12];    /* +0xAE7 (live 0x3672): event done flags, set 1
                            after each story event (d000:949b/94ed/9521...),
                            all 0 at new game (f000:c0e3). Our saves: none
                            done yet. Confirmed. */
    uint8_t flag_3796;   /* +0xAF3 (live 0x3796): one-time flag, 0->1 once
                            (d000:b526), tested (d000:929b/b515), cleared at
                            new game (f000:c16a). 0 here. Likely. */
    uint8_t tamer_name[11]; /* +0xAF4 (live 0x52C6): tamer name from the
                            name-entry screen (default "RYO"), game letter
                            codes, FF end/pad. Evidence: a name-entry screenshot; passed to dialogue rendering
                            (d000:9c28) - "I saved the game for you, RYO.";
                            FF-terminator scan (f000:ce8f). Confirmed. */
    uint8_t unk_52d1[9]; /* +0xAFF: zero gap after the name within the copied
                            20-byte block. Unknown. */
    uint8_t counter_384c; /* +0xB08 (live 0x384C): small counter, compared
                            with 3 (d000:ce85), incremented (d000:d075),
                            added into sums (d000:cf72/cf87), cleared at new
                            game (f000:c10b). 0 here. Unknown. */
    uint8_t story_id;    /* +0xB09 (live 0x3830): story progress id: 0x1E at
                            new game (f000:c053), advanced to 0x1F/0x20 by
                            story events (d000:94ae/953f), compared (d000:ccc5).
                            0x1E here. Likely. */
    uint8_t chapter;     /* +0xB0A (live 0x0A2E): chapter/event id 0..0x11:
                            set 1..0x11 by an event jump table (d000:7ecf-
                            7fa...), inc/dec with wrap (e000:816e/818a),
                            indexes triggers/ROM tables (f000:cfdc), compared
                            against 4/6/9/12/13 stage gates. 0 here. Likely. */
    uint8_t stage;       /* +0xB0B (live 0x0A2C): stage/round id paired with
                            chapter (0..0xB): compared 2/3/4/5/6/11
                            (d000:65ec.., f000:dd94..), inc/dec (e000:8280/
                            82a3), +1 only around one save call (f000:e03f/
                            e048). 0 here. Likely. */
    uint16_t tbl_0948[3]; /* +0xB0C (live 0x0948): three u16, indexed reads
                            (e000:8e26, pointer-chase) and writes (f000:d847).
                            All zero. Guessed. */
    uint16_t tbl_1340[3]; /* +0xB12 (live 0x1340): three u16, same accessor
                            pair as tbl_0948 (e000:8e42, f000:d86b). All zero.
                            Guessed. */
    uint8_t timers_b[3]; /* +0xB18 (live 0x5238): 3 countdown bytes, FF =
                            inactive; decremented alongside timers_a
                            (f000:8b77), compared equal against timers_a
                            (f000:557a), FF at new game (f000:c061). Mechanics
                            likely; purpose unknown. Guessed. */
    uint32_t gate_counter; /* +0xB1B (live 0x36C4): u32le gated counter, +1
                            when a system call returns 0 (d000:a086), capped
                            at 0x1117A (d000:a07e); sets flag 0x3696 once past
                            0x11170 (d000:a097); zeroed at new game
                            (f000:bfb5). Always 0 in our playthrough (gate
                            never opens). Mechanics confirmed; purpose
                            unknown. Guessed. */
} save_data_t; /* 0xB1F bytes */

/* One framed copy on the chip. */
typedef struct {
    uint8_t start;       /* 0x02. Copies without it count as empty
                            (d000:586e). Confirmed. */
    uint16_t len;        /* u16le, always 0x0B1F. Confirmed. */
    save_data_t data;    /* The staging buffer. */
    uint8_t end;         /* 0x03 (d000:5784/588c). Confirmed. */
    uint16_t crc;        /* CRC-16/KERMIT over len+data+end (copy bytes
                            1..0xB22), stored low byte first (d000:05f7,
                            writer d000:5799-57ba). Confirmed, recomputed. */
} save_copy_t; /* 0xB25 bytes; copies are 0xB29 apart (4 pad bytes follow) */

#endif /* VEEDRAMON_SAVE_H */
