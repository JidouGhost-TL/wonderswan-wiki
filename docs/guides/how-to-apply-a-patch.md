---
id: how-to-apply-a-patch
title: "How to apply a patch"
sidebar_label: "How to apply a patch"
slug: /guides/how-to-apply-a-patch
---

# How to apply a patch

The debug patches on this wiki are IPS files: short lists of bytes to change in the game ROM. They contain no game data, so you need your own copy of the game.

*Tested in Mesen 2* on a game's page names the emulator used for the patch check.

1. **Make a copy of your ROM** and keep the original as a backup.
2. **Check the ROM.** Compute its CRC32 and SHA-256 (most patchers, 7-Zip, or `sha256sum` show them) and compare them with the ones on the game's page. If they differ, you have another revision or a modified file and the patch may not work.
3. **Apply the patch** with any IPS patcher, for example Flips (Windows, Linux) or an online IPS patcher: choose the patch, choose your copy of the ROM, save the result. Some emulators can also load an IPS file that has the same name as the ROM, next to it.
4. **Run the patched ROM** in an emulator or on a flash cartridge and follow the steps on the game's page.

A patch changes only the bytes it lists; everything else stays as it was. Most of these patches change a few bytes to switch a menu back on. Saves made with a patched ROM are normal saves, but keep a backup anyway: debug menus can change your save data (money, flags, items).

Patches marked *Tested in Mesen 2* were applied to the ROM with the listed checksums and the steps were followed in Mesen 2.
