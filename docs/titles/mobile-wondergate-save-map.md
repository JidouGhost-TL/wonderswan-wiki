---
id: mobile-wondergate-save-map
title: "Mobile WonderGate — Save map"
sidebar_label: "Save map"
slug: /titles/mobile-wondergate-save-map
---

# Mobile WonderGate: save map

Part of [Mobile WonderGate](/titles/mobile-wondergate#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Sample save file:** [cartridge SRAM (524,288 bytes)](/saves/mobile-wondergate/mobile-wondergate.sram). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: Text encoding (field 14), Automatic (2) to S-JIS (0), with Swankit v0.1.1 and `--no-repair`. Give it as `--value` `0`. With the default repair, the game resets the setting to Automatic. Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (42 fields, 23 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0x00000 | 0x10000 | live data bank | Bank 0 of the save memory is the program's own working data area (its data segment points here), kept alive by the battery. Settings, the start-up choice and other state are read and changed in place; there is no separate 'save' copy step for them | struct | confirmed |
| cartridge SRAM | 0x00000 | 0x20 | unused head | Not used; zero in every state | - | confirmed |
| cartridge SRAM | 0x00020 | 0x2d4 | memory tables | Tables written at the first start-up: repeating 4-byte entries (address word + 0x2c20/0x2e20/0x1220 tags); look like the program's memory-block tables | table | guessed |
| cartridge SRAM | 0x002f4 | 0x3c2c | unknown work 1 | Program working data; single bytes change with menu moves (0x02da follows the main-menu cursor: test saves, test saves) | unknown | guessed |
| cartridge SRAM | 0x03f20 | 0x18c0 | dialog image buffer | Picture buffer for the pop-up toolbar/dialog graphics (used part 0x3f20-0x4624, rest zero); filled when a dialog opens, cleared when it closes | bitmap | likely |
| cartridge SRAM | 0x057e0 | 0xfc0 | screen buffer | Screen picture, one bit per pixel, 28 bytes per row (224 dots wide); changes on every screen redraw | 1bpp bitmap | likely |
| cartridge SRAM | 0x067a0 | 0x72ce | unknown work 2 | Program working data (0x67c2-0x6b7d, 0x7ecd-0x7efa and 0x90a6-0x90e8 are written at first start-up and on menu changes) | unknown | guessed |
| cartridge SRAM | 0x0da6e | 0x30 | settings screen state | State of the Settings screen while it is open: cursor row (0xda71), number of rows (0xda73 = 7), screen to return to (0xda70, copied to 0xfb21 on confirm) | u8/u16le | likely |
| cartridge SRAM | 0x0da9e | 0x9c6 | unknown work 4 | Program working data; zero in observed states | unknown | guessed |
| cartridge SRAM | 0x0e464 | 0x54 | record pointer table | 21 far pointers (offset + segment 0x1000) to records of 0x42 bytes starting at 0xe4b8; written at first start-up; what the records hold was not identified | u16le far ptr[21] | guessed |
| cartridge SRAM | 0x0e4b8 | 0x9e0 | unknown records | Area the pointer table points into (0x42-byte records); all zero in observed states | unknown | guessed |
| cartridge SRAM | 0x0ee98 | 0x20 | version stamp | Text 'WonderGate 1.0.1_04302'. Checked at every power-on; if it does not match, all eight banks of the save memory are wiped and the factory settings are written | ascii | confirmed |
| cartridge SRAM | 0x0eeb8 | 0x1 | image display | Settings: イメージ表示 (show pictures on web pages). 1 = 表示 (show, factory value), 0 = 非表示 (hide). Copied to the console RAM at power-on | u8 | confirmed |
| cartridge SRAM | 0x0eeb9 | 0x1 | image display hi | High byte of the image setting (written as a 16-bit word); always 0 | u8 | confirmed |
| cartridge SRAM | 0x0eeba | 0x1 | text encoding | Settings: 優先文字コード (preferred text encoding of web pages). 0 = S-JIS, 1 = EUC, 2 = 自動 (automatic, factory value). Copied to the console RAM at power-on | u8 | confirmed |
| cartridge SRAM | 0x0eebb | 0x2 | landscape screen size | Settings: 横画面サイズ (screen size when the console is held sideways). 0 = 1画面 (factory value), 1 = 2画面 | u16le | confirmed |
| cartridge SRAM | 0x0eebd | 0x2 | image size | Settings: イメージサイズ (picture size). 0 = 50% (factory value), 1 = 100% | u16le | confirmed |
| cartridge SRAM | 0x0eebf | 0x101 | home page | Settings: ホームページ (home page address), zero-terminated text; factory value www.mopera.ne.jp/ | ascii | confirmed |
| cartridge SRAM | 0x0efc0 | 0x11 | dial number | Settings: 接続先電話番号 (access point phone number), zero-terminated text; factory value #9601 | ascii | confirmed |
| cartridge SRAM | 0x0efd1 | 0x21 | ppp user id | Settings > 接続先設定: PPPユーザID (dial-up user name), zero-terminated text; empty by default | ascii | likely |
| cartridge SRAM | 0x0eff2 | 0x21 | ppp password | Settings > 接続先設定: PPPパスワード (dial-up password), zero-terminated text; empty by default | ascii | likely |
| cartridge SRAM | 0x0f013 | 0x61 | server name 1 | Server host name, factory value bpl02.mopera.ne.jp; rewritten with the same text at every power-on, so a stored change would not last | ascii | confirmed |
| cartridge SRAM | 0x0f074 | 0x61 | server name 2 | Second server host name, factory value bpl01.mopera.ne.jp; also rewritten at every power-on | ascii | confirmed |
| cartridge SRAM | 0x0f0d5 | 0xf | connection numbers | Group of small numbers set together with the connection defaults (0xf0d9 = 8, 0xf0e3 = 12, rest 0); meaning not identified | u16le/u8 | guessed |
| cartridge SRAM | 0x0f0e4 | 0x22b | connection texts a | Six empty text fields (four of 0x21 bytes at 0xf0e4/0xf105/0xf126/0xf147, two of 0x61 at 0xf168/0xf1c9), then host names ns2.channel.or.jp (0xf22a) and ns1.channel.or.jp (0xf28b), a flag word 0xf2ec = 1 and an empty text at 0xf2ee; probably the mail account settings | ascii/u16le | guessed |
| cartridge SRAM | 0x0f30f | 0x1dd | connection texts b | Second group: zero block 0xf30f (0x11), empty texts 0xf320/0xf341, flag word 0xf428 = 1, empty texts 0xf42a/0xf48b (0x61 each) | ascii/u16le | guessed |
| cartridge SRAM | 0x0f4ec | 0x634 | settings undo copy | Copy of the whole settings record 0xeeb8-0xf4eb taken when the Settings screen opens; copied back if the player cancels | struct | confirmed |
| cartridge SRAM | 0x0fb20 | 0x1 | startup app | Which part starts after power-on (0 = main menu, 1 = BROWSER, 2 = MAILER, 3 = downloaded game); reset to 0 by the start-up code | u8 | likely |
| cartridge SRAM | 0x0fb21 | 0x1 | return screen | Screen to return to after the Settings screen is confirmed | u8 | likely |
| cartridge SRAM | 0x0fb22 | 0x50 | boot vars | Variables re-set at every power-on (0xfb2a = 1, 0xfb32 far pointer 20f7:1df0, 0xfb41 = 6, 0xfb49 far pointer 20f7:1fb0, others 0); no saved meaning | u8/u16le | confirmed |
| cartridge SRAM | 0x0fb72 | 0x220 | boot cleared | Cleared at every power-on; no saved meaning | - | confirmed |
| cartridge SRAM | 0x0fd92 | 0x25e | unknown work 3 | Program working data; zero in observed states (0xfd92 cleared at every power-on) | unknown | guessed |
| cartridge SRAM | 0x0fff0 | 0x2 | live checksum | Check word of bank 0, written only by the checksummed backup routine; zero in every observed state | u16le | confirmed |
| cartridge SRAM | 0x0fff2 | 0xe | unused tail | Not used; zero | - | confirmed |
| cartridge SRAM | 0x10000 | 0x30000 | banks 1 3 | Banks 1-3: wiped at factory reset, not written in observed play; bank 2 is where a downloaded game is copied to before it runs | - | confirmed |
| cartridge SRAM | 0x40000 | 0x10000 | bank 4 | Bank 4: two 8-byte block headers written at first start-up (0x40102, 0x48a02); probably storage for mail or downloaded pages | u16le | guessed |
| cartridge SRAM | 0x50000 | 0x10000 | bank 5 | Bank 5: wiped at factory reset, not written in observed play | - | confirmed |
| cartridge SRAM | 0x60000 | 0xfff0 | backup copy | Bank 6: backup copy of bank 0 (bytes 0x10-0xfff1 copied as they are). Refreshed when the Settings screen is confirmed and at every power-on; restored over bank 0 at power-on only if its check word matches | copy of bank 0 | confirmed |
| cartridge SRAM | 0x6fff0 | 0x2 | backup checksum | Check word of the backup: 16-bit sum of (word x its offset) for all words at offsets 0x10-0xffee. The usual refresh routine computes it and then overwrites it with bank 0's word at 0xfff0 (zero), so in finished saves it is 0 and fails the power-on check; the game then keeps bank 0 and refreshes the backup | u16le weighted sum | confirmed |
| cartridge SRAM | 0x6fff2 | 0xe | backup tail | Not used | - | confirmed |
| cartridge SRAM | 0x70000 | 0x10000 | bank 7 download | Bank 7: room for a downloaded game; one is run at start-up when the bank begins with the text SWAN. Empty in observed play | ascii magic + code | likely |
| built-in EEPROM | 0x0000 | 0x80 | console eeprom | Not used by this game: unchanged from the console's own data in all states | - | confirmed |

## Saved fields (22)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000 | 0x10000 | sram_bank0_live_ds | code fe01:0105 (DS=1000); diff test saves | (all program code) |
| SRAM window 0x1ee98 | 0x20 | sram_version_stamp | code fe01:01eb/fe01:030a; diff boot->a test save | fe01:030a |
| SRAM window 0x1eeb8 | 0x2 | cfg_image_display | diff test saves, a test save verified; code lin efe49, fe01:04be | lin efe49 (xor 1), fe01:04be (default), lin efe1a (cancel restore) |
| SRAM window 0x1eeba | 0x1 | cfg_text_encoding | diff test saves; code fe01:04c4 | lin efb59/efbf8/efc3f (settings screen), fe01:04c4 (default) |
| SRAM window 0x1eebb | 0x2 | cfg_landscape_size | diff test saves; code fe01:04cf | settings screen (indirect), fe01:04cf |
| SRAM window 0x1eebd | 0x2 | cfg_image_size | diff test saves; code fe01:04c9 | settings screen (indirect), fe01:04c9 |
| SRAM window 0x1eebf | 0x101 | cfg_home_page | code fe01:04d5; screen a test save | fe01:04d5 |
| SRAM window 0x1efc0 | 0x11 | cfg_dial_number | code fe01:04e5; screen a test save | fe01:04e5 |
| SRAM window 0x1efd1 | 0x21 | cfg_ppp_user | code fe01:04f5; sub-screen a test save | fe01:04f5 |
| SRAM window 0x1eff2 | 0x21 | cfg_ppp_password | code fe01:0505; sub-screen a test save | fe01:0505 |
| SRAM window 0x1f013 | 0x61 | cfg_server_1 | code fe01:0515, fe01:029f | fe01:0515, fe01:029f |
| SRAM window 0x1f074 | 0x61 | cfg_server_2 | code fe01:0525, fe01:02af | fe01:0525, fe01:02af |
| SRAM window 0x1f0d5 | 0xf | cfg_conn_numbers | code fe01:0550 | fe01:0550-0574 |
| SRAM window 0x1f0e4 | 0x22b | cfg_conn_group_a | code fe01:0582-0615 | fe01:0582-0615 |
| SRAM window 0x1f30f | 0x1dd | cfg_conn_group_b | code fe01:061e-0671 | fe01:061e-0671 |
| SRAM window 0x1f4ec | 0x634 | cfg_undo_copy | code lin efac1/efe1a | lin efac1 |
| SRAM window 0x1fb20 | 0x1 | startup_app | code fe01:00a0 | fe01:00cf, fe01:1e52, menu code |
| SRAM window 0x1fb21 | 0x1 | return_screen | code lin efd24 | lin efd24 |
| SRAM window 0x1fff0 | 0x2 | live_checksum | code fe01:1cbb | fe01:1cbb |
| 0x60010 | 0xffe2 | sram_bank6_backup | code fe01:1c40/1691/1d3c; diff test saves | fe01:1c40 (via fe01:1691), fe01:1cbb (via fe01:175c) |
| 0x6fff0 | 0x2 | backup_checksum | recomputed a test save; code fe01:1c40/1d3c | fe01:1c40, fe01:1cbb |
| 0x70000 | 0x10000 | sram_bank7_download | code fe01:1dd7 | (download code, not seen) |

## Game code that changes saved values (13)

| Address | Name | Updates |
|---|---|---|
| fe01:01b3 | boot_init | ram_image_display, ram_text_encoding, ram_cfg_pointers, boot_vars |
| fe01:030a | factory_reset | all banks 0-7,  sram_version_stamp |
| fe01:04a7 | set_default_settings | cfg_* (bit mask: 1 main settings,  4 numbers,  8 group a,  0x10 group b) |
| fe01:1d3c | backup_check_restore | sram_bank0_live_ds (restore) or sram_bank6_backup (refresh) |
| fe01:1c40 | backup_refresh | sram_bank6_backup,  backup_checksum (then overwritten) |
| fe01:1cbb | backup_with_checksum | live_checksum,  sram_bank6_backup |
| fe01:1691 | sram_bank_copy | (destination bank) |
| fe01:175c | sram_bank_copy_buf | (destination bank) |
| fe01:1dd7 | run_downloaded_game | bank 2 (also byte 2:ee98 = 0) |
| lin efac1 | settings_open | cfg_undo_copy,  settings_screen_state |
| lin efe1a | settings_cancel | cfg record 0xeeb8 |
| lin efe49 | settings_toggle_image | cfg_image_display |
| lin efd24 | settings_confirm | return_screen,  sram_bank6_backup |
