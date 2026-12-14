---
id: workbench-guide
title: "Using the browser workbench"
sidebar_label: "Browser workbench"
slug: /guides/workbench-guide
---

# Using the browser workbench

Inspect WonderSwan ROMs, browse mapped assets, synthesize BGM tracks, edit save files, and build `.bps` or `.ips` patches directly in your browser using the [WonderSwan ROM Workbench](/workbench).

## What you'll do

In this tutorial, you get a quick first win in the Browser Workbench: load a WonderSwan ROM, inspect its mapped assets, queue an edit, and export a playable patch file—without installing any command-line tools. You can also try the optional Sound Player and Save Editor tabs on the same loaded ROM.

**Time:** ~10 minutes  
**Difficulty:** Beginner

## Prerequisites

Before starting, make sure you have:

- A modern desktop browser with WebAssembly enabled (Chrome, Firefox, Edge, or Safari).
- An **unzipped** WonderSwan ROM (`.ws`, `.wsc`, or `.pc2`) that you legally own. Extract the file from any `.zip` or `.7z` archive first. (To queue asset replacements in Step 2, use a ROM revision matched in `rom-index.json` with an active [asset map](/indexes/glossary#asset-map).)
- *(Optional)* A cartridge or console save file (`.sram`, `.eeprom`, [`.ieeprom` / `.ieep`](/indexes/glossary#internal-eeprom-ieep--ieeprom), `.sav`, `.eep`, or `.ram`) if you want to test the Save Editor.

## How local execution works

The Workbench runs `swankit-wasm` via WebAssembly, running locally in your browser tab (**0 Bytes Uploaded · 100% Local WASM**):

- **Your ROMs and saves never leave your device.** All hashing, asset decoding, audio synthesis, save editing, and patching happen locally in memory.
- **Only static wiki manifests are fetched.** When you load a ROM, the Workbench matches its SHA-256 hash against the wiki's `rom-index.json` and fetches the matching `asset-map.json` and ROM map metadata.
- **Mod Projects stay in your browser.** Multi-asset Mod Projects are saved in your browser's local storage (IndexedDB, `wonderswan-workbench-mods`), with an automatic in-memory fallback if private browsing restricts storage.

## Step 1: Load a ROM and inspect the overview

1. Open the [WonderSwan ROM Workbench](/workbench).
2. Drag and drop your `.ws`, `.wsc`, or `.pc2` file onto the top dropzone, or click **Load ROM**.
   - You can also drop a save file (or click **Load Save**) in the same bar; one drop powers all five tabs.
3. Stay on **1. ROM Overview & Map** to review the **ROM Identification & Title Manifest** card.

You should see:

- The ROM's **SHA-256**, **ROM Size**, **Hardware** (`WonderSwan Mono` or `WonderSwan Color`), **Publisher / Game ID**, **Mapper / Save Type**, and **Header Checksum** (`VALID` or `MISMATCH`).
- A green **Matched** badge if your ROM's SHA-256 matches an entry in `rom-index.json`, along with mapped asset counts, percentage accounted, Save Editor availability, and local asset verification results (`Verified: X/Y`).
- An **Open Wiki Page** link to jump straight to that game's documentation.
- If your ROM is a homebrew or an undocumented revision, pick any documented title from the **-- Select a documented title --** dropdown to preview its manifest structure.

Below the manifest card, the **Interactive 64 KiB Bank Heatmap** visualizes how the ROM is laid out across 64 KiB banks. Click any bank to jump directly to its assets in Tab 2.

## Step 2: Browse, export, and queue edits in the live asset browser

1. Switch to **2. Live Asset Browser**.
2. Filter the left-hand **Mapped Assets** list using the search box (by asset ID, kind, or `0x` offset) or the category pills: **All**, **Images / Tiles**, **Tilemaps**, **Palettes**, **Audio / PCM**, **Text**, **Tables**, **Schema**, and **Other**.
   - To test your own local `formatkit.asset-map.v1` file against the loaded ROM, click **Load Custom asset-map.json**.
   - To bulk-export the current filtered view, click **Export Filtered ZIP** (exports up to the first 500 filtered entries).
3. Select an asset to inspect it in the right pane:
   - **Images / Tiles:** Adjust **Pixel Format** (`Auto`, `2bpp-planar`, `4bpp-planar`, `4bpp-packed`, `1bpp` — `bpp` sets [bits per pixel](/indexes/glossary#tile-and-bpp), which determines how many colors each tile can use), **Tile Order** (`linear`, `1x2`, `2x2`, `2x2-col`), **Transparent Index 0**, **Tiles/Row**, palette/sub-palette, and **Zoom**. Click **Download PNG** or **Download Raw**.
   - **Tilemaps:** Use the composite viewer to pair a tileset and palette, adjust width/height in tiles and **Tile Base**, and export the rendered composite.
   - **Text:** Read the decoded string or script and export via **Download TXT**.
   - **Schema:** Inspect structured tables or lookup tables (`ws.data.schema`), click **Edit JSON** to modify fields with bounds validation, and export via **Download JSON**.
   - **Tables / Pointers:** Inspect decoded pointer tables (with `Auto`, `Far seg:off`, `Linear u32`, and `Table-relative` modes for 32-bit pointers — `seg:off` is the WonderSwan CPU's [segment:offset address notation](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)) and click any resolved target offset to jump to that bank.
   - **Hex + ASCII Inspector:** Expand the collapsible panel at the bottom of the right pane to inspect raw ROM bytes (512 B, 1 KiB, or 2 KiB view).
4. Queue an edit for your Mod Project:
   - For a **text** asset, edit the text box in **Edit Text & Queue in Mod**. Watch the live Shift-JIS / UTF-8 byte counter to stay within the slot budget, then click **Test & Queue in Mod**.
   - For a **graphics** or **binary** asset, click **Choose Modified .png** (or **Choose Replacement .bin** / **Choose Decompressed .bin**), wait for validation to pass, then click **Queue in Mod**.

Queued entries display a **Queued in Mod** badge in the asset list and save automatically to your browser's local storage. For a quick first mod, jump straight to [Step 5](#step-5-build-a-combined-mod-or-apply-a-patch) now to build and export your patch (check that no **Partial Build Warning** appears before exporting), or continue through Steps 3 and 4 to try audio synthesis and save editing first.

## Step 3: Synthesize music and sound effects

1. Switch to **3. Sound Player**.
2. Wait for the scanner to detect the ROM's sound driver. The synthesizer recognizes 33 WonderSwan sound drivers—covering the console's four-channel PSG (wavetable chiptune synth and noise) plus DMA/DPCM voice streaming (see [PSG, DMA, and DPCM audio](/indexes/glossary#psg-dma-and-dpcm-audio))—and renders 16-bit stereo 24 kHz PCM WAV audio locally.
3. Use the **All**, **BGM**, and **SFX** pills or the search bar to locate a track, then click **Play**.
4. Adjust playback from the transport bar:
   - Use **Prev**, **Next**, **Stop**, and **Auto-next** to step through tracks.
   - Change **Render Length** (`Auto`, `15s`, `30s`, `60s`, `120s`) to control how long looping BGM tracks render.
   - Click **CH1**–**CH4** under **PSG Channels** to mute or unmute individual hardware channels, **Shift+Click** (or double-click) a channel to solo it, or click **Reset** to re-enable all four channels.
   - Click **Download WAV** to save the synthesized track.
5. If the game also has mapped PCM or DPCM sample assets, click **Mapped PCM / DPCM Assets** to jump straight to them in Tab 2.

## Step 4: Inspect and repair a save file

1. Switch to **4. Save Editor (193 Titles)**.
   - The Save Editor works standalone without a ROM loaded. If you already loaded a ROM, the matching game is pre-selected.
2. Click **Choose Save File** (or drop a `.sram`, `.eeprom`, `.ieep`, `.sav`, `.eep`, or `.ram` file in the top bar).
3. Confirm the **[Save Definition](/indexes/glossary#save-definition)** dropdown matches your game and check the status badge (for example, `Checksums & Mirrors Valid` or `Checksum / Mirror Mismatch`).
4. If the game supports multiple save slots, switch between them using the **Slot 1**, **Slot 2**, ... buttons.
5. Edit any decoded fields (numbers, dropdown enums, checkboxes, bitflags, text strings, or hex byte arrays).
6. Click **Download Repaired Save** (or **Download Edited Save** for formats without checksums). The Workbench writes your edits, recalculates checksums and copy-group mirrors, and downloads `<filename>.edited.<ext>`.

:::tip Keep a backup of your original save
Always keep an unmodified copy of your original save file before loading an edited save into an emulator or flash cartridge. See [Playing WonderSwan games and managing saves](/guides/playing-and-dumping-saves) for emulator save locations.
:::

## Step 5: Build a combined mod or apply a patch

Switch to **5. Patcher & Mod Studio**. This tab has two cards:

### Build a combined mod in Multi-Asset Mod Project Studio

Use this card to combine your queued asset edits and code mods into a single distributable patch:

1. Manage projects from the toolbar: switch between projects bound to the loaded ROM's SHA-256, click **New Project**, **Rename**, or **Delete**, or share work with **Export .swankit-mod.json**, **Import .swankit-mod.json**, and **Merge .swankit-mod.json**.
2. Review your queued edits from Tab 2 in the table. Uncheck **On** to skip an edit temporarily, click an entry ID to jump back to Tab 2, or click **Remove**.
3. *(Optional)* Add assembly or hex changes in the **Code / Hex Mods** panel:
   - Enter a label, ROM offset (`0x...`), optional **Expected hex** byte guard, and replacement hex bytes, then click **Add Hex Hunk**.
   - Or click **Import code_mod.json** to load a manifest of hex hunks.
   - Or click **Queue .bps / .ips Patch** to layer an existing `.bps` or `.ips` patch alongside your asset edits.
4. Keep **Fix WonderSwan ROM Checksum** checked so the 16-bit WonderSwan footer checksum is updated automatically.
5. Click **Build Mod**. The builder checks for byte-overlap conflicts between edits and code mods and reports the byte diff and updated checksum. Before exporting, verify that no **Partial Build Warning** appears—this warning means one or more queued edits or code mods failed to apply and were skipped, so fix or uncheck the failing entry and rebuild.
6. Export your result:
   - **Download Combined .bps** *(recommended)* — a [BPS patch](/indexes/glossary#bps-patch) that stores source and target CRC32 checksums so patchers verify the exact ROM revision before patching.
   - **Download Combined .ips** — legacy patch format (available for ROMs up to 16 MiB).
   - **Download Patched ROM** — ready to run directly in an emulator or flash onto a cartridge.

### Apply a curated or custom `.ips` / `.bps` patch

Use this card when you only want to apply an existing patch to your loaded ROM:

- If the matched title has curated wiki patches, click **Apply & Download Patched ROM** next to any listed patch.
- To apply your own patch file, drop any `.ips` or `.bps` file onto the lower dropzone (or click to browse). The Workbench auto-detects IPS and BPS1 (verifying CRC32 for `.bps`) and immediately downloads the patched ROM.

## When to graduate to the Swankit CLI

The Browser Workbench is designed for interactive exploration, quick edits, save repairs, and small-to-medium mod projects. Move to the [Swankit CLI](/guides/swankit-getting-started) when you need:

| Need | Browser Workbench | Swankit CLI |
|---|---|---|
| Zero-install ROM inspection and quick edits | Yes | Requires binary download |
| Interactive graphics, tilemap, and audio previews | Yes | Outputs files to disk |
| Automated builds, Git diffs, and CI pipelines | Manual export/import | Scriptable (`swankit assets replace-batch`, `swankit patch create`) |
| Large translation projects (hundreds of scripts/assets) | Manual per-entry or `.swankit-mod.json` | Batch extraction and rebuild from a folder |
| Custom `formatkit.asset-map.v1` authoring & verification | Test via **Load Custom asset-map.json** | `swankit map verify`, `swankit detect`, and Rust/Python bindings |

## What you learned

By completing this tutorial, you can now:

- Load and verify a WonderSwan ROM locally in your browser without uploading any files.
- Browse, preview, export, and queue replacements for mapped graphics, tilemaps, text, and schema assets.
- Synthesize BGM/SFX tracks with per-channel PSG mute/solo controls and export WAV files.
- Inspect, edit, and checksum-repair WonderSwan save files across 193 supported titles.
- Build combined `.bps` / `.ips` mods or apply existing patches to produce playable ROMs.

## Next steps

- [How to apply a patch](/guides/how-to-apply-a-patch) — apply `.bps` and `.ips` patches using the Workbench, Flips, or `swankit`.
- [Playing WonderSwan games and managing saves](/guides/playing-and-dumping-saves) — configure emulators, vertical/tate controls, save backups, and FlashMasta cartridges.
- [How to mod graphics and text](/guides/how-to-mod-graphics-and-text) — end-to-end CLI workflow for replacing sprites, fonts, and dialogue.
- [How to mod saves with Swankit](/guides/how-to-mod-saves) — scriptable save inspection and editing via CLI.
- [Getting started with Swankit](/guides/swankit-getting-started) — install the Swankit CLI from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases).
