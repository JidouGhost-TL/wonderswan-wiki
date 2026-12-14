---
id: how-to-unlock-debug-menus
title: "How to unlock debug menus with Swankit"
sidebar_label: "How to unlock debug menus"
slug: /guides/how-to-unlock-debug-menus
---

# How to unlock debug menus with Swankit

Many WonderSwan and WonderSwan Color cartridges still contain hidden developer menus, sound tests, and tile/sprite viewers that were bypassed in the retail build. Every debug menu documented in the [Debug menus index](/guides/debug-menus) can be unlocked in seconds by applying a small IPS patch—either with a GUI patcher (recommended for most players) or with the [Swankit CLI](/guides/swankit).

- [1. Find the game and verify your unmodified ROM](#1-find-the-game-and-verify-your-unmodified-rom)
- [2. Download the IPS patch](#2-download-the-ips-patch)
- [3. Apply the patch to a copy](#3-apply-the-patch-to-a-copy)
- [4. Boot the patched ROM](#4-boot-the-patched-rom)
- [5. Examples: Before and After](#5-examples-before-and-after)

---

## 1. Find the game and verify your unmodified ROM

Open the [Debug menus index](/guides/debug-menus) and follow the link to your game's **Hidden features and debug menus** section. Note the expected retail **CRC32** and **SHA-256** listed there.

Before patching, verify your unmodified `.ws`/`.wsc` file's **SHA-256** (or CRC32) against the game's page:

```sh
sha256sum "<rom>"
# Optional: inspect cartridge header metadata
swankit info "<rom>" --json
```

:::warning `checksum_ok: true` is NOT a file hash check
`swankit info`'s `"checksum_ok": true` only verifies the cartridge's internal 16-bit footer checksum. Two different revisions—or an already-patched ROM—can both report `"checksum_ok": true`. Always compare the file's **SHA-256** (with `sha256sum`, `shasum -a 256`, `Get-FileHash`, or 7-Zip) or **CRC32** against the exact hashes on the game's page.
:::

Partial `swankit info` JSON excerpt for [Wasabi Produce: Street Dancer](/titles/wasabi-produce-street-dancer#developer-debug-menu):

```json
{
  "format": "ws-rom",
  "publisher": "Bandai",
  "mapper": "Bandai2001",
  "color": false,
  "orientation": "horizontal",
  "size_bytes": 4194304,
  "declared_size_matches": true,
  "save": "Sram { kbit: 256 }",
  "checksum_ok": true
}
```

If your ROM's CRC32 or SHA-256 differs from the game's page, you have a different revision or a previously modified file and the patch may not target the right addresses.

---

## 2. Download the IPS patch

Download the `.ips` file linked under the debug menu entry on the game's page.

An [IPS patch](/indexes/glossary#ips-patch) is a tiny binary diff listing only the exact ROM offsets and replacement bytes (often 14 to ~120 bytes) needed to re-enable the menu's entry point. It contains **zero copyrighted ROM data**, so you always apply it to your own retail cartridge image.

---

## 3. Apply the patch to a copy

Never overwrite your original ROM. Write the patched output to a new filename.

### Option A: GUI / Browser patching (recommended)

- **[Browser Workbench](/workbench):** Drop your `.ws`/`.wsc` ROM and the `.ips` patch directly in your browser (runs 100% locally via WebAssembly) and download the patched ROM.
- **Desktop IPS patcher:** Use **Flips** (Windows/Linux) or follow [How to apply a patch](/guides/how-to-apply-a-patch) for emulator soft-patching and FlashMasta notes.

### Option B: Swankit CLI

Apply the patch from the terminal with `swankit patch apply`:

```sh
swankit patch apply "<patch.ips>" "<rom>" --output "<patched>" --json
```

Example JSON summary (applying Gunpey's 14-byte `scene0-sound.ips`):

```json
{
  "bytes": 1048576,
  "details": null,
  "output": "<patched>"
}
```

---

## 4. Boot the patched ROM

Load `<patched>` in an emulator (such as Mesen 2) or on a flash cartridge, then follow the **How to get there** and button instructions on the game's page.

> **Save-data caution:** Saves made with a patched ROM are normal saves, but keep a backup before exploring debug menus — some debug screens can alter money, story flags, or unlocked items.

---

## 5. Examples: Before and After

### Wasabi Produce: Street Dancer (`debug-menu.ips`, 111 bytes)

On [Wasabi Produce: Street Dancer](/titles/wasabi-produce-street-dancer#developer-debug-menu) (CRC32 `1860b655`, SHA-256 `479013cfc1a6fb31f693a772edbf8b24cddd8442f6cef0225caab34f110127f7`), applying `debug-menu.ips` restores the bypassed boot entry to the four-item developer `MAIN MENU` (`BG TEST`, `SPRITE TEST`, `SOUND TEST`, `TITLE TEST`):

```sh
swankit patch apply "debug-menu.ips" "<rom>" --output "<patched>" --json
```

<table>
<tbody>
<tr>
  <td align="center"><b>Before (retail title screen)</b><br /><a href="/images/wasabi-produce-street-dancer/title-menus/f000770.png"><img src="/images/wasabi-produce-street-dancer/title-menus/f000770.png" width="224" alt="Wasabi Produce: Street Dancer retail title screen" /></a></td>
  <td align="center"><b>After (<code>debug-menu.ips</code>, 111 B)</b><br /><a href="/images/wasabi-produce-street-dancer/debug/screen-8dace8c9ac.png"><img src="/images/wasabi-produce-street-dancer/debug/screen-8dace8c9ac.png" width="224" alt="Wasabi Produce: Street Dancer unlocked developer debug menu" /></a></td>
</tr>
</tbody>
</table>

### Gunpey (`scene0-sound.ips`, 14 bytes)

On [Gunpey](/titles/gunpey#sound-test) (CRC32 `a1656bbb`, SHA-256 `98d4c8b823c797117f8132eef713ad1d249aba0394f899e7664c5b0d076227a7`), applying the 14-byte `scene0-sound.ips` boots directly into the hidden two-counter sound test instead of the normal title and mode select flow:

```sh
swankit patch apply "scene0-sound.ips" "<rom>" --output "<patched>" --json
```

<table>
<tbody>
<tr>
  <td align="center"><b>Before (retail mode select)</b><br /><a href="/images/gunpey/title-menus/f000558.png"><img src="/images/gunpey/title-menus/f000558.png" width="224" alt="Gunpey retail mode select screen" /></a></td>
  <td align="center"><b>After (<code>scene0-sound.ips</code>, 14 B)</b><br /><a href="/images/gunpey/debug/screen-1260a297fb.png"><img src="/images/gunpey/debug/screen-1260a297fb.png" width="224" alt="Gunpey unlocked debug sound test screen" /></a></td>
</tr>
</tbody>
</table>

---

[Debug menus index](/guides/debug-menus) · [How to apply a patch](/guides/how-to-apply-a-patch) · [Swankit overview](/guides/swankit) · [Real-game CLI examples](/guides/swankit-examples)
