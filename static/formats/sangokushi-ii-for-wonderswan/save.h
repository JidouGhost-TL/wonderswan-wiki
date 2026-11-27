/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Sangokushi II for WonderSwan, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Sangokushi II for WonderSwan — cartridge SRAM save image (32 KiB).
 *
 * The game keeps its whole live state in SRAM 0x0478..0x2041 (0x1BCA bytes).
 * Saving copies those bytes into one of 3 slots of 0x1BD2 bytes at
 * 0x2710 / 0x42E2 / 0x5EB4 (8-byte header + data copy); loading copies back.
 * Each field comment: meaning, encoding, evidence, confidence
 * (confirmed / likely / guessed).
 */
#ifndef SANGOKUSHI_II_WS_SAVE_H
#define SANGOKUSHI_II_WS_SAVE_H

typedef unsigned char u8;
typedef unsigned short u16;

/* On-disk layout: no padding between fields. */
#if defined(_MSC_VER)
#define PACKED
#pragma pack(push, 1)
#else
#define PACKED __attribute__((packed))
#endif

/* 16-bit far pointer stored as (offset u16, segment u16). SRAM file offset
 * = (seg << 4) + off - 0x10000. */
typedef struct { u16 off, seg; } PACKED farptr;

#define SRAM_SIZE   0x8000
#define LIVE_BASE   0x0478
#define LIVE_LEN    0x1BCA
#define SLOT_LEN    0x1BD2
#define SLOT0_BASE  0x2710
#define SLOT1_BASE  0x42E2
#define SLOT2_BASE  0x5EB4
#define N_OFFICERS  215
#define N_RULERS    16
#define N_PROVINCES 41

/* ---- slot header (8 bytes) ---- */
typedef struct {
    u16 year;      /* Year shown in the slot list (copy of game year). u16le.
                      Evidence: code a9e1:02e2 copies SRAM 0x047C; shown by
                      a9e1:0174. confirmed */
    u8 month;      /* Month 0-11, shown +1. Evidence: code a9e1:02e2 from
                      SRAM 0x047E; a9e1:017f. confirmed */
    u8 players;    /* Human-controlled ruler count; list adds "and N others"
                      past 1. Evidence: code a9e1:02e2 counts SRAM 0x0496[16];
                      a9e1:01b6. confirmed */
    u16 ruler_person; /* Person number of the current ruler (name lookup).
                      Evidence: code a9e1:0346 via ruler->officer+0x15;
                      a9e1:018b. confirmed */
    u16 checksum;  /* sum16 of the 0x1BCA data bytes, mod 0x10000. u16le.
                      Evidence: code a9e1:02a5/a9e1:0346/bbfd:00c0; recomputed
                      over real saves. confirmed */
} PACKED slot_header;

/* ---- officer record (23 = 0x17 bytes), 215 entries ---- */
typedef struct {
    farptr next;   /* Next officer in the same province list, 0 = end. E.g.
                      province 19: 85->86->...->92. Evidence: values chain
                      officers of one province; second list holds force-FF
                      officers. likely */
    u16 flag_04;   /* 0 or 1; 1 for 19 officers of forces {1,5,9,10,11,12,13,
                      14}, the same forces whose home province has flag_18 =
                      0x80. Meaning unknown. Evidence: data correlation
                      across all 215 records. guessed */
    u8 int_;       /* Intelligence. Evidence: code a000:75f3-ish status
                      screen block. confirmed */
    u8 war;        /* War ability. Evidence: code a000:75fa. confirmed */
    u8 charm;      /* Charm. Evidence: code a000:75ed. confirmed */
    u8 force;      /* Ruler served (0-15), FF = none. Evidence: matches owner
                      of the province the officer is listed in. likely */
    u8 loyalty;    /* Loyalty; FF for rulers/unattached, shown as ---.
                      Evidence: code a000:7640. confirmed */
    u8 service;    /* Years in service (1 or FF in the natural save).
                      Evidence: code a000:75bf. confirmed */
    u16 unk_0c;    /* Always FFFF here; probably battle-only data.
                      Evidence: uniform across 215 records. guessed */
    u16 soldiers;  /* Troops. Evidence: code a000:7691; province total 170 =
                      sum over the list. confirmed */
    u16 weapons;   /* Independent stock, usually = soldiers * 10 (209/215;
                      6 officers of force 10 differ). Probably weapons/arms.
                      Evidence: data correlation. likely */
    u8 training;   /* Training. Evidence: code a000:7687. confirmed */
    u16 unk_13;    /* Always 0 here. Evidence: uniform. guessed */
    u16 person;    /* Person number: name/face/birth year from ROM tables.
                      Evidence: code a9e1:0346 + a9e1:018b. confirmed */
} PACKED officer;

/* ---- ruler record (40 = 0x28 bytes), 16 entries (15 used, #15 empty) ---- */
typedef struct {
    farptr officer;  /* The ruler's officer record. Evidence: code a9e1:0346
                        (header name). confirmed */
    farptr province; /* First province of this ruler. Evidence: values point
                        at provinces owned by that ruler. likely */
    farptr officer2; /* Second officer (next record after the ruler officer
                        for rulers 0,1,2,3,7,8; null otherwise). Possibly a
                        deputy; meaning unknown. Evidence: data pattern.
                        guessed */
    u8 trust;      /* Trust. Evidence: code a000:a309 shows current ruler
                      +0x0C. confirmed */
    u8 unk_0d[7];  /* Unknown per-ruler bytes (00 xx xx 00 00 lo hi).
                      Evidence: none yet. guessed */
    u8 relations[16]; /* Per-ruler relation values, start at 50 (a few 53/55
                      set by the scenario). Evidence: data pattern. likely */
    u8 unk_24[4];  /* Always FF. Evidence: uniform. guessed */
} PACKED ruler;

/* ---- province record (33 = 0x21 bytes), 41 entries (1-based) ---- */
typedef struct {
    farptr next;     /* Next province of the same ruler. Evidence: values
                        chain same-owner provinces. likely */
    farptr officers; /* Head of the serving-officer list. Evidence: points at
                        officers whose force byte matches the owner. likely */
    farptr ptr_08;   /* Rarely-used pointer, null in the natural save;
                        null-checked by the province screen (a000:61ad) to
                        pick one of two strings. Meaning unknown. guessed */
    farptr officers_free; /* Head of the unaligned-officer list (force FF).
                        Evidence: province 19 -> officer 93 (force FF).
                        likely */
    u16 gold;      /* Gold. Evidence: code a000:5fd1; 1000 on screen.
                      confirmed */
    u16 food;      /* Food. Evidence: code a000:6000; 400 on screen.
                      confirmed */
    u16 population;/* Population; shown for provinces you do not own
                      (a000:6033). For your own the screen shows the summed
                      soldiers instead (a000:605e). Evidence: code. confirmed */
    u8 owner;      /* Owning ruler (FF = nobody). Evidence: matches officer
                      force bytes and ruler province lists. likely */
    u8 unk_17;     /* Always FF. Evidence: uniform over 41. guessed */
    u8 flag_18;    /* 0x80 in 8 owned provinces (forces {1,5,9,10,11,12,13,
                      14}), else 0; correlates with officer flag_04. Meaning
                      unknown. Evidence: data correlation. guessed */
    u8 unk_19;     /* 0x30-0x33 (once 0x72). Evidence: none yet. guessed */
    u8 unk_1a[2];  /* Always FF FF. Evidence: uniform. guessed */
    u8 land;       /* Land value. Evidence: code a000:5f7f; 50 on screen.
                      confirmed */
    u8 people_loyalty; /* Loyalty of the people. Evidence: code a000:5f97;
                      50 on screen. confirmed */
    u8 flood;      /* Flood control. Evidence: code a000:5f8b; 40 on screen.
                      confirmed */
    u8 horses;     /* Horses. Evidence: code a000:5fa3; 20 on screen.
                      confirmed */
    u8 rice_rate;  /* Rice market rate. Evidence: code a000:5faf; 54 on
                      screen. confirmed */
} PACKED province;

/* ---- live-state globals (SRAM 0x0478..0x0521) ---- */
typedef struct {
    u8 unk_0478[4];  /* Unknown; new game zeroes bytes 0 and 2 (8000:80b1).
                        Evidence: init code. guessed */
    u16 year;      /* Game year (188 at new game). Evidence: code 8000:80cc,
                      b000:0e0e, a000:76ad. confirmed */
    u8 month;      /* Month 0-11. Evidence: code 8000:80d8, b000:0dfc.
                      confirmed */
    u8 unk_047f;   /* Unknown, never initialised (00). guessed */
    u8 ruler_count;/* 15: matches the 15 non-empty ruler records (ruler 15
                      empty); new game writes 15 (8000:80e3). likely */
    u8 unk_0481;   /* Unknown, never initialised (00). guessed */
    u8 ruler_param[16]; /* Per-ruler bytes from a ROM table (file 0xdfa58,
                      via c0a2:0000) at new game (8000:80ed). Meaning unknown. */
    farptr officer_ptr_0492; /* Officer pointer (-> officer 150, an
                      unattached officer, here); cleared at new game
                      (8000:813c). Meaning unknown. guessed */
    u8 human_flags[16]; /* Nonzero = ruler played by a human. Evidence: code
                      a9e1:0320 counts into header players; cleared at new
                      game (8000:814a). likely */
    farptr ruler_order[17]; /* 17 ruler pointers, probably turn order; cleared
                      at new game (8000:815a). Evidence: values point into
                      the ruler table. guessed */
    u8 turn_index; /* Probably position in the turn order (0 at new game,
                      8 here). Evidence: init code 8000:816f. guessed */
    u8 unk_04eb;   /* Unknown, never initialised (00). guessed */
    farptr current_ruler; /* Ruler whose turn it is (-> ruler 4). Evidence:
                      code a9e1:0346, a000:a309. confirmed */
    farptr officer_focus; /* Officer in focus (-> officer 85, the ruler
                      officer, here); cleared at new game (8000:818d).
                      Meaning unknown. guessed */
    u8 province_cursor; /* Low 6 bits used as a province number by the
                      province screen (a000:5f61); FF at new game
                      (8000:81a0), 0x90 here (= 16, stale: the focused
                      province is 19). Likely a screen cursor + flags.
                      Evidence: code + diff. likely */
    u8 unk_04f5;   /* Unknown, never initialised (00). guessed */
    farptr province_focus; /* Focused province (-> province 19). Evidence:
                      displayed number derived from it (a000:9ea9); Record
                      command redraws from it (a000:82f1). confirmed */
    u8 unk_04fa;   /* Unknown; 0 at new game (8000:81be). guessed */
    u8 unk_04fb;   /* Unknown, never initialised (00). guessed */
    u8 unk_04fc[9];/* Unknown; FF at new game (8000:81c4), first byte 0x1E
                      here. guessed */
    u8 unk_0505;   /* Unknown, never initialised (00). guessed */
    u8 unk_0506[9];/* Unknown; FF at new game (8000:81d4), still FF. guessed */
    u8 unk_050f;   /* Unknown, never initialised (00). guessed */
    u8 option_0510;/* Option byte, 1 at new game (8000:81e9). Meaning unknown. */
    u8 unk_0511;   /* Unknown, never initialised (00). guessed */
    u8 menu_flags; /* Flags, 0x5F at new game (8000:81f4), 0x27 here; bit
                      0x20 is set while the save menu is open. Evidence:
                      code a000:82f1; diff leaving the menu (0x27->0x07).
                      Bit 0x20 confirmed, rest guessed. likely */
    u8 unk_0513;   /* Unknown, never initialised (00). guessed */
    u8 speed;      /* Message speed, 5 at new game (8000:81ff); screen shows
                      speed 5. likely */
    u8 unk_0515;   /* Unknown, never initialised (00). guessed */
    u8 unk_0516[7];/* Unknown; cleared at new game (8000:8205), set by later
                      setup (BE FF 14 CE 00 B9 00 here). guessed */
    u8 unk_051d;   /* Unknown, never initialised (00). guessed */
    u16 unk_051e;  /* Unknown; FFFF at new game (8000:821a). guessed */
    u8 unk_0520;   /* Unknown; 0 at new game (8000:8226). guessed */
    u8 unk_0521;   /* Unknown, never initialised (00). guessed */
} PACKED globals;

/* ---- one live-state image (0x1BCA bytes): header data + records ---- */
typedef struct {
    globals g;                          /* +0x0000 (live 0x0478) */
    officer officers[N_OFFICERS];        /* +0x00AA (live 0x0522) */
    u8 pad_1873;                        /* +0x13FB (live 0x1873): padding, always
                      00 in all saves; falls between the officer clear (ends
                      0x1872) and the ruler clear (starts 0x1874), so no init
                      code writes it. Evidence: uniform 00 over 222 images.
                      guessed */
    ruler rulers[N_RULERS];              /* +0x13FC (live 0x1874) */
    province provinces[N_PROVINCES];     /* +0x167C (live 0x1AF4) */
    u8 unk_203d;                        /* +0x1BC5 (live 0x203D). guessed */
    u8 signature[4];                    /* +0x1BC6 (live 0x203E): "KOEI" when
                      the slot is used. Evidence: code a9e1:0346/a9e1:0130/
                      bbfd:0078. confirmed */
} PACKED game_state;

/* ---- one save slot (0x1BD2 bytes) ---- */
typedef struct {
    slot_header hdr;   /* +0x00 */
    game_state data;   /* +0x08 */
} PACKED save_slot;

/* ---- whole SRAM image ---- */
typedef struct {
    u8 work_scratch[0x478];             /* 0x0000: run-time buffers. Not
                      saved; changes every step. confirmed */
    game_state live;                    /* 0x0478: current game state; save
                      copies it into a slot (a9e1:0346), load copies back
                      (bbfd:011a). confirmed */
    u8 work_scratch_2[0x6CE];           /* 0x2042: name buffers, rebuilt
                      pointer tables. Not saved. confirmed */
    save_slot slots[3];                 /* 0x2710: slot bases from
                      a9e1:00bc/bbfd:0000. confirmed */
    u8 work_scratch_3[0x57A];           /* 0x7A86: counters etc. Not saved.
                      confirmed */
} PACKED sram_image;

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

/* Compile-time layout self-check (C11). */
#if !defined(__cplusplus) && (__STDC_VERSION__ >= 201112L)
_Static_assert(sizeof(slot_header) == 8, "slot_header");
_Static_assert(sizeof(officer) == 0x17, "officer");
_Static_assert(sizeof(ruler) == 0x28, "ruler");
_Static_assert(sizeof(province) == 0x21, "province");
_Static_assert(sizeof(globals) == 0xAA, "globals");
_Static_assert(sizeof(game_state) == 0x1BCA, "game_state");
_Static_assert(sizeof(save_slot) == 0x1BD2, "save_slot");
_Static_assert(sizeof(sram_image) == 0x8000, "sram_image");
#endif

#endif
