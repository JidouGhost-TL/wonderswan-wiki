/* SPDX-License-Identifier: MIT OR Apache-2.0
 * Save format of Shougi Touryuumon, from the JidouGhost-TL ghidra-wonderswan research wiki.
 */
/* Shougi Touryuumon (WonderSwan) save image layout.
 *
 * Medium: 32 KiB cartridge SRAM, bank 0 (linear 0x10000-0x17FFF, DS=0x1000
 * during play). The game runs its stack and work variables out of the same
 * SRAM, so only 0x7E00-0x7FD5 is save data; 0x0000-0x7DFF is battery-backed
 * work RAM that is never read before being rewritten at power-on.
 * Offsets below are raw file offsets into the 32768-byte .sram image.
 *
 * Protection: NO checksum. Integrity = 4-byte magic + per-slot valid flags
 * + 0x9D tombstone in the first board cell. See the save map page on the wiki.
 */

#ifndef SHougi_TOURYUUMON_SAVE_H
#define SHougi_TOURYUUMON_SAVE_H

#include <stdint.h>

/* Packed: every multi-byte field sits at the exact file offset. */
#if defined(_MSC_VER)
#define SHOGI_PACKED
#pragma pack(push, 1)
#else
#define SHOGI_PACKED __attribute__((packed))
#endif

#define SHOGI_SRAM_SIZE   32768u
#define SHOGI_MAGIC0      0x4Du   /* 'M' */
#define SHOGI_MAGIC1      0x53u   /* 'S' */
#define SHOGI_MAGIC2      0x01u
#define SHOGI_MAGIC3      0x03u
#define SHOGI_BOARD_EMPTY 0x00u
#define SHOGI_BOARD_TOMBSTONE 0x9Du /* in board[0]: no board to resume */
#define SHOGI_FLAG_SET    0x01u

/* Piece codes (absolute value; sign selects the side). Positive codes belong
 * to the side that starts at the bottom of the screen, negative codes
 * (two's complement, e.g. 0xF8 = -8) to the side at the top.
 * Codes 1-8 confirmed on saved boards; 9-14 from the capture table at
 * ROM 0xAE472, never observed on a saved board (likely). */
enum shogi_piece {
    SHOGI_EMPTY = 0,
    SHOGI_KING = 1,            /* confirmed */
    SHOGI_ROOK = 2,            /* confirmed: bottom row col 7 */
    SHOGI_BISHOP = 3,          /* confirmed: bottom row col 1 */
    SHOGI_GOLD = 4,            /* confirmed */
    SHOGI_SILVER = 5,          /* confirmed */
    SHOGI_KNIGHT = 6,          /* confirmed */
    SHOGI_LANCE = 7,           /* confirmed */
    SHOGI_PAWN = 8,            /* confirmed */
    SHOGI_PROM_ROOK = 9,       /* likely, from ROM table only */
    SHOGI_PROM_BISHOP = 10,    /* likely, from ROM table only */
    SHOGI_PROM_SILVER = 11,    /* likely, from ROM table only */
    SHOGI_PROM_KNIGHT = 12,    /* likely, from ROM table only */
    SHOGI_PROM_LANCE = 13,     /* likely, from ROM table only */
    SHOGI_PROM_PAWN = 14       /* likely, from ROM table only */
};

/* One 115-byte (0x73) game record. Written by 8000:362e, read by 8000:375a.
 * Same layout at all four slot bases. */
typedef struct {
    /* +0x00: computer strength (思考レベル); 0 = beginner (初級).
     * Encoding: u16le. Evidence: settings row copied at 8000:5395-5398 to
     * game object +0x24, saved by 8000:369F, restored by 8000:37D4; natural
     * save holds 0 with 初級 on screen. Confidence: confirmed. */
    uint16_t level;
    /* +0x02: 0 = the player moves first (先手), 1 = the player moves
     * second (後手). Evidence: settings row -> game object +0x26 at
     * 8000:5392; side controllers derived at 8000:5323-533D; natural save
     * holds 0 with 先手 on screen. Only 0 ever saved. Conf: confirmed. */
    uint8_t sente;
    /* +0x03: time limit (制限時間): 0/1 = per-move clock (reset after each
     * move), 2/3 = total clock (2 = half the time of 3), 4 = no limit
     * (無制限). Clock start ticks: 0->1110, 1->2220, 2->66600, 3->133200
     * (8000:45A7-45F8; per-move reset at 8000:46BA). Wall-clock rate never
     * measured; only 4 ever saved. Confidence: likely. */
    uint8_t time_limit;
    /* +0x04: handicap (ハンデ): 0 = even (平手), 1 = lance removed,
     * 2 = bishop, 3 = rook, 4 = rook+lance, 5 = rook+bishop,
     * 6 = rook+bishop+lances (from the bottom side). Evidence: setup code
     * 8000:6226-6270 clears the squares; natural save holds 0 with 平手 on
     * screen. Only 0 ever saved. Confidence: likely. */
    uint8_t handicap;
    /* +0x05: 9x9 board, row-major from the top of the screen
     * (index = row*9+col, col 0 = left screen edge). Encoding: s8 per cell,
     * piece codes above; sign = side. Evidence: save loop 8000:36A5-36E1
     * from work board RAM 0x1DE4 (10-wide with 0x9D border), load loop
     * 8000:37E9-3823, tombstone check 8000:37BB; diffs of game start, two
     * moves and two take-backs match the screen move by move.
     * Confidence: confirmed (codes 1-8; 9-14 likely). */
    int8_t board[81];
    /* +0x56: pieces in hand, bottom side: one count per piece code
     * (index 2 = rooks .. 8 = pawns; indexes 0-1 unused). Encoding: u8 x9.
     * Evidence: save 8000:36E3-3722 from count words at RAM 0x1E54+2*code,
     * load 8000:3825-3865, capture +1 at 8000:DE3B, drop -1 at 8000:DDF5.
     * Always 0 in play (no capture ever saved). Confidence: likely. */
    uint8_t hand_bottom[9];
    /* +0x5F: pieces in hand, top side; as hand_bottom. RAM 0x1E66, capture
     * 8000:DE98, drop 8000:DE4F. Always 0 in play. Conf: likely. */
    uint8_t hand_top[9];
    /* +0x68: side to move: 0 = bottom, 1 = top. Saved from RAM 0x0912
     * (8000:3730), toggled after every move (8000:DE9C). Saves happen only
     * on the human turn; always 0 in saves. Confidence: likely. */
    uint8_t side_to_move;
    /* +0x69: bottom side controller: 0 = player, 1 = computer, 2 = link
     * opponent (link games are never saved). Evidence: 8000:5329-533D,
     * saved 8000:3724, restored 8000:3869; writer skipped when either side
     * is 2 (8000:3636-3645). Confidence: confirmed. */
    uint8_t ctrl_bottom;
    /* +0x6A: top side controller, as +0x69 (RAM 0x091A). Natural save = 1
     * (computer at the top). Confidence: confirmed. */
    uint8_t ctrl_top;
    /* +0x6B: board turned: 1 = shown turned round (player moves second),
     * 0 = normal. Evidence: RAM 0x091C toggled by 8000:39B8, called when
     * the top side is the player (8000:621C); saved 8000:373C. Always 0 in
     * saves (先手 only). Confidence: likely. */
    uint8_t board_turned;
    /* +0x6C: reserved, always 0. Low byte of game-heap-object word +0x35;
     * referenced ONLY by the save writer (8000:374F) and loader (8000:38AA)
     * in either code segment: a 2-byte never-otherwise-touched hole in the
     * 0x41-byte heap object (heap arena zeroed by 8000:17B9). Zero in all
     * 130 observed saves at every slot's +0x6C. Confidence: likely. */
    uint8_t reserved_obj35;
    /* +0x6D: moves played so far, shown as 'NNN手' under the board.
     * Encoding: u16le. Evidence: RAM 0x0910 saved 8000:3736, restored
     * 8000:3884, +1 per move 8000:5EE9, -1 per take-back 8000:5D05; diffs
     * 0/2/4 across game states; natural save shows 004手 and resumes at
     * 004手. Confidence: confirmed. */
    uint16_t move_count;
    /* +0x6F/+0x71: remaining clock time in game ticks as one u32le
     * (lo then hi); 0xFFFFFFFF = no time limit. Evidence: RAM 0x091E/0x0920
     * start values 8000:45A7-45F8, countdown 8000:4785, saved
     * 8000:3742-374C. Always FFFFFFFF in saves. Conf: likely. */
    uint16_t clock_lo;
    uint16_t clock_hi;
} SHOGI_PACKED shogi_record_t; /* sizeof = 115 */

/* Whole 32 KiB SRAM image. */
typedef struct {
    /* 0x0000: work RAM: stack (top 0x7DE0), variables, live board. Constantly
     * rewritten; nothing here is read before written at power-on (boot
     * zeroes 0x14CE-0x6504 words region and up to 0x16504). Raw bytes, not
     * save data. Evidence: reset 8000:0000-0031; boot-read trace. Conf: confirmed. */
    uint8_t work_ram[0x7E00];
    /* 0x7E00: save signature 'MS' 0x01 0x03: checked at power-on against the
     * ROM copy at file offset 0xA0000 (boot check 8000:0EDF); a mismatch
     * rewrites it (format 8000:0E44), clears the flags and shows a 'save
     * data initialised' message. Written once on first boot. Conf: confirmed. */
    uint8_t signature[4];
    /* 0x7E04: reserved byte: cleared with the flags at format (8000:0E76);
     * no reader or other writer anywhere in the decompiled code; always 0.
     * Confidence: likely. */
    uint8_t reserved_7e04;
    /* 0x7E05: slot 0 flag: 1 = an unfinished standard-shogi game vs the
     * computer is stored (menu offers 'continue'). Set 8000:365F, tested
     * 8000:3780/0E90, cleared at game end 8000:510C or new game 8000:C2CC.
     * Confidence: confirmed. */
    uint8_t slot0_flag;
    /* 0x7E06: slot 0 record: standard shogi (本将棋) vs computer.
     * Confidence: confirmed. */
    shogi_record_t slot0;
    /* 0x7E79: slot 1 flag: 1 = an unfinished second-mode game (most likely
     * はさみ将棋, from the mode-menu row order) is stored. Set 8000:366A,
     * tested 8000:378D/0EA4. Never set in play. Confidence: likely. */
    uint8_t slot1_flag;
    /* 0x7E7A: slot 1 record, same layout as slot 0. Never written in play.
     * Confidence: likely. */
    shogi_record_t slot1;
    /* 0x7EED: slot 2 flag: 1 after a winning-streak (勝ち抜き戦) position is
     * stored, 2 set on the round result screen (8000:BD0C). Tested
     * 8000:379A/0EBD. Never set in play. Confidence: likely. */
    uint8_t slot2_flag;
    /* 0x7EEE: GLOBAL winning-streak stage counter, wedged between the slot-2
     * flag and record: bit7 = flag, low bits = 0-9 stage/rank value.
     * Evidence: INC at 8000:5155 and 6E11:729E, INC/DEC with wrap in menu
     * 8000:BB58, display via 8000:3C97/BA03, consumed by 8000:8D09, cleared
     * by 8000:0EB2. Always 0 in saves; mode-numbering at 50F2:5155 (mode==3
     * test) vs slot-2 naming is an unresolved conflict. Conf: likely. */
    uint8_t streak_stage;
    /* 0x7EEF: slot 2 record, same layout; board[0] = 0x9D between rounds
     * (written at game end 8000:511A and round screens 8000:BDDE/BE33/BE6F/
     * BEAB). Never written in play. Confidence: likely. */
    shogi_record_t slot2;
    /* 0x7F62: slot 3 flag: 1 = an unfinished fourth-mode game (most likely
     * 戦法の研究, from the mode-menu row order) is stored. Set 8000:3680,
     * tested 8000:37A7/0ED1. Never set in play. Confidence: likely. */
    uint8_t slot3_flag;
    /* 0x7F63: slot 3 record, same layout. Never written in play.
     * Confidence: likely. */
    shogi_record_t slot3;
    /* 0x7FD6: unused tail: never referenced by the game; zero in all 130
     * observed saves. Confidence: likely. */
    uint8_t unused[0x2A];
} SHOGI_PACKED shogi_sram_t; /* sizeof = 32768 */

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

_Static_assert(sizeof(shogi_record_t) == 115, "record must be 115 bytes");
_Static_assert(sizeof(shogi_sram_t) == 32768, "image must be 32768 bytes");

#endif
