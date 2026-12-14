---
id: how-to-apply-a-patch
title: "How to apply a patch"
sidebar_label: "How to apply a patch"
slug: /guides/how-to-apply-a-patch
---

# How to apply a patch

Apply a `.bps` or `.ips` patch to a WonderSwan (`.ws`) or WonderSwan Color (`.wsc`) ROM to install a translation starter patch, debug menu unlock, or gameplay mod.

Patches on this wiki contain only byte differences—no copyrighted game data—so you must supply your own unmodified copy of the ROM.

## Prerequisites

- An **unzipped** `.ws` or `.wsc` ROM matching the revision listed on the game's page.
- A `.bps` or `.ips` patch file (for example, a debug unlock patch or one of the `.bps` patches shipped with the wiki's 18 translation starter guides).
- One of the following patchers:
  - **[Browser Workbench](/workbench)** (no install; runs 100% locally via WebAssembly).
  - **Flips (Floating IPS)** for Windows or Linux.
  - **`swankit` CLI** from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases) (see [Getting started with Swankit](/guides/swankit-getting-started)).

## Understand `.bps` vs. `.ips` patches

| Format | Checksum validation | Where it is used on this wiki |
|---|---|---|
| **`.bps` (Beat Patch System)** | **Automatic.** Stores source and target CRC32 checksums and refuses to patch the wrong ROM revision. | All 18 translation starter guides and combined mod builds from the Browser Workbench. |
| **`.ips` (International Patching System)** | **None.** Applies byte offsets blindly—if your ROM revision differs, the output may be corrupted. | Legacy debug-menu patches and small single-hunk mods (ROMs up to 16 MiB). |

## Step 1: Unzip and back up your ROM

1. If your ROM is inside a `.zip` or `.7z` archive, extract the raw `.ws` or `.wsc` file first. Patchers cannot patch compressed archives.
2. Keep the original `.ws` or `.wsc` file in a separate backup folder and work on a copy.

## Step 2: Verify the ROM hashes

Compare your ROM's **CRC32** and **SHA-256** against the checksums listed on the game's wiki page (especially important for `.ips` patches, which do not verify the source ROM automatically):

- **Browser Workbench:** Drop your ROM onto `/workbench` to view its SHA-256, header checksum, and matched title in **1. ROM Overview & Map**.
- **Linux:** `sha256sum "game.wsc"`
- **macOS:** `shasum -a 256 "game.wsc"`
- **Windows PowerShell:** `Get-FileHash -Algorithm SHA256 -LiteralPath "game.wsc"`

If the hashes differ, you have a different revision or an already modified ROM, and the patch will fail (`.bps`) or produce a broken ROM (`.ips`).

## Step 3: Apply the patch

Choose any of the following methods. All three support both `.bps` and `.ips` patches.

### Option A: Browser Workbench (recommended)

1. Open the [Browser Workbench](/workbench).
2. Drop your `.ws` or `.wsc` ROM into the top dropzone (or click **Load ROM**).
3. Switch to **5. Patcher & Mod Studio** and scroll to **IPS / BPS Patcher (Curated Wiki & Custom .ips / .bps)**.
4. Click **Apply & Download Patched ROM** next to a curated wiki patch, or drop your custom `.bps` / `.ips` file onto the lower dropzone.

The Workbench auto-detects IPS and BPS1 (verifying source and target CRC32 for `.bps`) locally in your browser and immediately downloads the patched ROM.

### Option B: Flips (desktop)

1. Launch **Flips** (Floating IPS) and click **Apply Patch**.
2. Select your `.bps` or `.ips` patch file.
3. Select your copy of the `.ws` or `.wsc` ROM.
4. Save the patched ROM under a new filename (for example, `game-patched.wsc`).

### Option C: Swankit CLI

Run `swankit patch apply` and write the output to a new file. Replace the placeholder paths and keep the quotes so paths with spaces work:

```sh
# Works for both .bps and .ips patches
swankit patch apply "patch.bps" "original.wsc" --output "patched.wsc"
```

On Windows PowerShell:

```powershell
.\swankit.exe patch apply "patch.bps" "original.wsc" --output "patched.wsc"
```

### Option D: Emulator soft-patching (emulators only)

Emulators such as **Mesen 2** and **RetroArch** can soft-patch on the fly without creating a new ROM file: place the `.bps` or `.ips` file in the same folder as the ROM with the exact same base filename (for example, `game.wsc` and `game.bps`), then launch the ROM normally.

:::note Flash cartridges (FlashMasta)
Real-hardware flash cartridges such as **FlashMasta** do not support emulator soft-patching. Always create a **permanently patched `.ws` / `.wsc` ROM** (using the Browser Workbench, Flips, or `swankit patch apply`) before flashing it to the cartridge.
:::

## Step 4: Test the patched ROM

Launch the patched `.ws` or `.wsc` file in **Mesen 2**, **Ares**, **RetroArch (Beetle Cygne)**, or on real hardware and follow any activation steps on the game's page.

- Patches marked *Tested in Mesen 2* were applied to the ROM with the listed checksums and verified in Mesen 2.
- Saves created with a patched ROM are standard WonderSwan saves, but back up your existing save file first—debug menus can modify money, flags, and inventory.

## Troubleshooting

| Problem | Cause | Fix |
|---|---|---|
| `.bps` patch fails with a CRC32 / source checksum mismatch | Your ROM is a different revision, headered/modified, or still zipped | Unzip the ROM and verify its SHA-256 / CRC32 against the game's wiki page. |
| `.ips` patch succeeds, but the game crashes or shows garbled graphics | `.ips` does not validate the source ROM, and the patch was applied to the wrong revision | Check your ROM's SHA-256 against the game's page and re-apply to the exact matching revision. |
| Patcher rejects the ROM file | The ROM is still inside a `.zip` or `.7z` archive | Extract the raw `.ws` or `.wsc` file and try again. |
| Soft-patch does not activate in an emulator or on FlashMasta | Filename mismatch, or soft-patching attempted on real hardware | Match the exact base filename for emulator soft-patching, or hard-patch the ROM for FlashMasta. |

## Related

- [Using the browser workbench](/guides/workbench-guide) — full walkthrough of the client-side WASM Workbench.
- [Playing WonderSwan games and managing saves](/guides/playing-and-dumping-saves) — emulator setup, vertical/tate controls, save backups, and FlashMasta tips.
- [Getting started with Swankit](/guides/swankit-getting-started) — install and run the Swankit CLI.
