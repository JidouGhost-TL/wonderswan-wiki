---
id: dicing-knight-save-map
title: "Dicing Knight. — Save map"
sidebar_label: "Save map"
slug: /titles/dicing-knight-save-map
---

# Dicing Knight.: save map

Part of [Dicing Knight.](/titles/dicing-knight#save-data); all games: [Home](/), [Save data](/guides/save-data).


**Cartridge SRAM file directory:** In the checked 256 KiB cartridge SRAM images, the `ram0` file directory is in bank 3 and the file contents are in bank 0. The directory uses 64-byte entries and allocates space in 128-byte blocks. Each entry records the file's actual length separately from its allocated space.
The 112-byte `dicedata.dat` file was all zero in all four checked original-game captures. Other named files occupied separate directory entries. The meanings of the gameplay fields remain open.

**Startup writes:** Earlier startup captures recorded working RAM at `0x2182`–`0x2310` and writes to cartridge SRAM at `0xE082` and `0xE083`.
These are initialization observations. They do not identify a gameplay field in the named file.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.
