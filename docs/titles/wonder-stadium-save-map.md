---
id: wonder-stadium-save-map
title: "Wonder Stadium — Save map"
sidebar_label: "Save map"
slug: /titles/wonder-stadium-save-map
---

# Wonder Stadium: save map

Part of [Wonder Stadium](/titles/wonder-stadium#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Saved fields (87)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| 0x0415 | 1 | sram_12c8 | - | 8 |
| 0x0416 | 1 | sram_12c9 | - | 8 |
| 0x0417-0418 | 2 | sram_12ca | - | 8 |
| 0x0419-041a | 2 | sram_12cc | - | 8 |
| 0x041b | 1 | sram_12ce | - | 10 |
| 0x041c | 1 | sram_12cf | - | 11 |
| 0x041d | 1 | sram_12d0 | - | 12 |
| 0x041e | 1 | sram_12d1 | - | 1 |
| 0x041f | 1 | sram_12d2 | - | 1 |
| 0x0420 | 1 | sram_12d3 | - | 10 |
| 0x0421 | 1 | sram_12d4 | - | 7 |
| 0x0422-0423 | 2 | sram_12d5 | - | 7 |
| 0x0424-0425 | 2 | sram_12d7 | - | 7 |
| 0x0426 | 1 | sram_12d9 | - | 9 |
| 0x0427 | 1 | sram_12da | - | 8 |
| 0x0428 | 1 | sram_12db | - | 11 |
| 0x0429 | 1 | sram_12dc | - | 0 |
| 0x042a | 1 | sram_12dd | - | 2 |
| 0x0457 | 1 | sram_12de | - | 4 |
| 0x0458 | 1 | sram_12df | - | 4 |
| 0x0459-045a | 2 | sram_12e0 | - | 5 |
| 0x045b-045c | 2 | sram_12e2 | - | 5 |
| 0x045d | 1 | sram_12e4 | - | 5 |
| 0x045e | 1 | sram_12e5 | - | 7 |
| 0x045f | 1 | sram_12e6 | - | 8 |
| 0x0460 | 1 | sram_12e7 | - | 1 |
| 0x0461 | 1 | sram_12e8 | - | 1 |
| 0x0462 | 1 | sram_12ec | - | 5 |
| 0x0463 | 1 | sram_12ed | - | 2 |
| 0x0464-0465 | 2 | sram_12ee | - | 3 |
| 0x0466-0467 | 2 | sram_12f0 | - | 3 |
| 0x0468 | 1 | sram_12f2 | - | 3 |
| 0x0469 | 1 | sram_12f3 | - | 3 |
| 0x046a | 1 | sram_12f4 | - | 5 |
| 0x046b | 1 | sram_12f5 | - | 0 |
| 0x046c | 1 | sram_12f6 | - | 2 |
| 0x046d | 1 | sram_12f7 | - | 18 |
| 0x046e | 1 | sram_12f8 | - | 9 |
| 0x046f-0470 | 2 | sram_12f9 | - | 21 |
| 0x0471-0472 | 2 | sram_12fb | - | 21 |
| 0x0473 | 1 | sram_12fd | - | 30 |
| 0x0474 | 1 | sram_12ff | - | 34 |
| 0x0475 | 1 | sram_1300 | - | 34 |
| 0x0476 | 1 | sram_1301 | - | 46 |
| 0x0477 | 1 | sram_1302 | - | 1 |
| 0x0478 | 1 | sram_1303 | - | 17 |
| 0x0479 | 1 | sram_1304 | - | 8 |
| 0x047a-047b | 2 | sram_1305 | - | 15 |
| 0x047c-047d | 2 | sram_1307 | - | 17 |
| 0x047e | 1 | sram_1309 | - | 27 |
| SRAM window 0x10000-10011 | 18 | sram_0000 | - | 1 |
| SRAM window 0x10012-10013 | 2 | sram_0012 | - | 1 |
| SRAM window 0x10014-10015 | 2 | sram_0014 | - | 1 |
| SRAM window 0x10016-10017 | 2 | sram_0016 | - | 1 |
| SRAM window 0x10018-10165 | 334 | sram_0018 | - | 1 |
| SRAM window 0x10166 | 1 | sram_0166 | - | 1 |
| SRAM window 0x10167-10169 | 3 | sram_0167 | - | 1 |
| SRAM window 0x1016a | 1 | sram_016a | - | 1 |
| SRAM window 0x1016b | 1 | sram_016b | - | 0 |
| SRAM window 0x1016c-1016d | 2 | sram_016c | - | 1 |
| SRAM window 0x1016e | 1 | sram_016e | - | 1 |
| SRAM window 0x1016f-101a8 | 58 | sram_016f | - | 2 |
| SRAM window 0x10515 | 1 | sram_0515 | - | 1 |
| SRAM window 0x10882 | 1 | sram_0882 | - | 1 |
| SRAM window 0x10bef | 1 | sram_0bef | - | 1 |
| SRAM window 0x10f5a-10f5c | 3 | sram_0f5a | - | 0 |
| SRAM window 0x10f5d | 1 | sram_0f5d | - | 0 |
| SRAM window 0x112c8-11309 | 66 | sram_12c8 | - | 6 |
| SRAM window 0x1132f-11330 | 2 | sram_132f | - | 1 |
| SRAM window 0x11331-11484 | 340 | sram_1331 | - | 1 |
| SRAM window 0x11485 | 1 | sram_1485 | - | 1 |
| SRAM window 0x11486-11488 | 3 | sram_1486 | - | 1 |
| SRAM window 0x11489 | 1 | sram_1489 | - | 1 |
| SRAM window 0x1148a | 1 | sram_148a | - | 0 |
| SRAM window 0x1148b-1148c | 2 | sram_148b | - | 2 |
| SRAM window 0x1148d-1148e | 2 | sram_148d | - | 2 |
| SRAM window 0x1148f-114e4 | 86 | sram_148f | - | 1 |
| SRAM window 0x114e5-114e6 | 2 | sram_14e5 | - | 2 |
| SRAM window 0x114e7-114e8 | 2 | sram_14e7 | - | 2 |
| SRAM window 0x114e9-11519 | 49 | sram_14e9 | - | 1 |
| SRAM window 0x1151a-1151b | 2 | sram_151a | - | 1 |
| SRAM window 0x1151c-1159f | 132 | sram_151c | - | 1 |
| SRAM window 0x115ce | 1 | sram_15ce | - | 1 |
| SRAM window 0x115cf | 1 | sram_15cf | - | 1 |
| SRAM window 0x115d0 | 1 | sram_15d0 | - | 1 |
| 0x50000-50006 | 7 | sram_40000 | - | 1 |
| 0x5000c-50016 | 11 | sram_4000c | - | 1 |

## Game code that changes saved values (57)

| Address | Name | Updates |
|---|---|---|
| - | writes_22_vars_sram_12c8_etc *(guessed)* | -, sram_12c8, sram_12ca, sram_12cc, sram_12ce, sram_12cf, sram_12d0, sram_12de, sram_12df, sram_12e0, sram_12e2, sram_12e4, sram_12e5, sram_12e6, sram_12f7, sram_12f8, sram_12f9, sram_12fb, sram_12fd, sram_12ff, sram_130 |
| d000:50e0 | writes_6_vars_sram_132f_etc *(guessed)* | -, sram_132f, sram_1331, sram_1485, sram_1486, sram_1489 |
| d000:5a66 | add_to_sram_148b *(guessed)* | sram_148b |
| d000:5ae8 | add_to_sram_148d *(guessed)* | sram_148d |
| d000:5bb0 | add_to_sram_14e5 *(guessed)* | sram_14e5 |
| d000:5c32 | add_to_sram_14e7 *(guessed)* | sram_14e7 |
| d000:8960 | writes_14_vars_sram_12c8_etc *(guessed)* | sram_12c8, sram_12c9, sram_12ca, sram_12cc, sram_12ce, sram_12cf, sram_12d0, sram_12d3, sram_12d4, sram_12d5, sram_12d7, sram_12d9, sram_12da, sram_12db |
| d000:9190 | writes_6_vars_sram_1303_etc *(guessed)* | -, sram_1303, sram_1304, sram_1305, sram_1307, sram_1309 |
| d000:9309 | add_sub_sram_1305_etc *(guessed)* | -, sram_1305, sram_1307, sram_1309 |
| d000:9880 | writes_7_vars_sram_12f7_etc *(guessed)* | sram_12f7, sram_12f8, sram_12ff, sram_1300, sram_1301_work, sram_1303, sram_1304 |
| d000:9af9 | add_sub_sram_1301_work *(guessed)* | sram_1301_work |
| d000:9b75 | copy_into_sram_12c8 *(guessed)* | sram_12c8 |
| d000:9c00 | writes_14_vars_sram_12f7_etc *(guessed)* | -, sram_12f7, sram_12f8, sram_12f9, sram_12fb, sram_12fd, sram_12ff, sram_1300, sram_1301, sram_1303, sram_1304, sram_1305, sram_1307, sram_1309 |
| d000:9dcc | writes_14_vars_sram_12d0_etc *(guessed)* | -, sram_12d0, sram_12db, sram_12e6, sram_12f4, sram_12f9, sram_12fd, sram_12ff, sram_1300, sram_1301, sram_1303, sram_1305, sram_1307, sram_1309 |
| d000:9fd0 | add_sub_sram_12fb_etc *(guessed)* | sram_12fb, sram_12fd, sram_12ff, sram_1300, sram_1301 |
| d000:a0ba | add_sub_sram_1307_etc *(guessed)* | -, sram_1307, sram_1309 |
| d000:a640 | writes_15_vars_sram_12f7_etc *(guessed)* | -, sram_12f7, sram_12f8, sram_12f9, sram_12fb, sram_12fd, sram_12ff, sram_1300, sram_1301, sram_1301_work, sram_1303, sram_1304, sram_1305, sram_1307, sram_1309 |
| d000:ac17 | writes_6_vars_sram_12fb_etc *(guessed)* | sram_12fb, sram_12fd, sram_12ff, sram_1300, sram_1301, sram_1301_work |
| d000:ae2d | update_sram_1307_etc *(guessed)* | -, sram_1307, sram_1309 |
| d000:b390 | writes_6_vars_sram_12f9_etc *(guessed)* | sram_12f9, sram_12fb, sram_12fd, sram_12ff, sram_1300, sram_1301 |
| d000:ba00 | add_sub_sram_12fb_etc *(guessed)* | sram_12fb, sram_12fd, sram_12ff, sram_1300, sram_1301 |
| d000:bbed | set_sram_12f7_etc_const *(guessed)* | sram_12f7, sram_1300 |
| d000:d160 | set_sram_151a_etc_const *(guessed)* | sram_151a, sram_151c |
| e000:0000 | writes_42_vars_sram_12c8_etc *(guessed)* | -, sram_12c8, sram_12c9, sram_12ca, sram_12cc, sram_12ce, sram_12cf, sram_12d0, sram_12d3, sram_12d4, sram_12d5, sram_12d7, sram_12d9, sram_12da, sram_12db, sram_12de, sram_12df, sram_12e0, sram_12e2, sram_12e4, sram_12e |
| e000:03cb | writes_8_vars_sram_12f9_etc *(guessed)* | sram_12f9, sram_12fb, sram_12fd, sram_12ff, sram_1300, sram_1305, sram_1307, sram_1309 |
| e000:0537 | writes_14_vars_sram_12d3_etc *(guessed)* | -, sram_12d3, sram_12ec, sram_12f7, sram_12f9, sram_12fb, sram_12fd, sram_12ff, sram_1300, sram_1301, sram_1303, sram_1305, sram_1307, sram_1309 |
| e000:0aab | writes_10_vars_sram_12ce_etc *(guessed)* | -, sram_12ce, sram_12cf, sram_12d0, sram_12d9, sram_12da, sram_12db, sram_12f7, sram_1301, sram_1303 |
| e000:0f6b | copy_into_v0658 *(guessed)* | - |
| e000:1152 | write_sram_12e5_etc *(guessed)* | sram_12e5, sram_12e6, sram_12f3, sram_12f4 |
| e000:2284 | writes_14_vars_sram_12c8_etc *(guessed)* | sram_12c8, sram_12c9, sram_12ca, sram_12cc, sram_12ce, sram_12cf, sram_12d0, sram_12d3, sram_12d4, sram_12d5, sram_12d7, sram_12d9, sram_12da, sram_12db |
| e000:24ef | writes_14_vars_sram_12c8_etc *(guessed)* | sram_12c8, sram_12c9, sram_12ca, sram_12cc, sram_12ce, sram_12cf, sram_12d0, sram_12d3, sram_12d4, sram_12d5, sram_12d7, sram_12d9, sram_12da, sram_12db |
| e000:2e27 | copy_into_v0658 *(guessed)* | - |
| e000:31b1 | write_sram_016c_etc *(guessed)* | sram_016c, sram_016e, sram_016f |
| e000:8f60 | add_sub_v0341 *(guessed)* | - |
| e000:98b8 | write_v0303 *(guessed)* | - |
| e000:9e50 | copy_into_v0800 *(guessed)* | - |
| e000:9f30 | add_sub_sram_15ce_etc *(guessed)* | -, sram_15ce, sram_15cf, sram_15d0 |
| e000:a5a0 | add_to_v0341 *(guessed)* | - |
| e000:a94c | set_v0341_const *(guessed)* | - |
| e000:cb59 | set_v0350_const *(guessed)* | - |
| e000:ce58 | add_sub_v02ed *(guessed)* | - |
| e000:d12a | add_sub_v0225 *(guessed)* | - |
| e000:d612 | add_sub_v0303 *(guessed)* | - |
| f000:0000 | writes_48_vars_sram_12c9_etc *(guessed)* | -, sram_0000, sram_0012, sram_0014, sram_0016, sram_0018, sram_0166, sram_0167, sram_016a, sram_016f, sram_0515, sram_0882, sram_0bef, sram_12c9, sram_12ca, sram_12cc, sram_12cf, sram_12d1, sram_12d2, sram_12d3, sram_12d |
| f000:07b7 | write_sram_40000_etc *(guessed)* | sram_40000, sram_4000c |
| f000:09da | copy_into_v0f5e *(guessed)* | - |
| f000:0c3c | copy_into_v0158 *(guessed)* | - |
| f000:2ee0 | write_v0158 *(guessed)* | - |
| f000:2ff4 | add_sub_v0158 *(guessed)* | - |
| f000:326b | set_v0168_const *(guessed)* | - |
| f000:342e | writes_9_vars_sram_12e4_etc *(guessed)* | sram_12e4, sram_12e5, sram_12e6, sram_12f7, sram_12fd, sram_12ff, sram_1300, sram_1303, sram_1309 |
| f000:348c | writes_10_vars_sram_12c8_etc *(guessed)* | sram_12c8, sram_12c9, sram_12ce, sram_12cf, sram_12d0, sram_12d3, sram_12d4, sram_12d9, sram_12da, sram_12db |
| f000:39a0 | write_v0225 *(guessed)* | - |
| f000:3fe0 | write_v02ed *(guessed)* | - |
| f000:4850 | writes_35_vars_sram_12c8_etc *(guessed)* | -, sram_12c8, sram_12c9, sram_12ca, sram_12cc, sram_12ce, sram_12cf, sram_12d0, sram_12d3, sram_12d4, sram_12d5, sram_12d7, sram_12d9, sram_12da, sram_12db, sram_12f7, sram_12f8, sram_12f9, sram_12fb, sram_12fd, sram_12f |
| f000:4fa0 | writes_13_vars_sram_12f7_etc *(guessed)* | sram_12f7, sram_12f8, sram_12f9, sram_12fb, sram_12fd, sram_12ff, sram_1300, sram_1301, sram_1303, sram_1304, sram_1305, sram_1307, sram_1309 |
| f000:7c60 | set_sram_12f9_etc_const *(guessed)* | sram_12f9, sram_12fb, sram_1301 |
