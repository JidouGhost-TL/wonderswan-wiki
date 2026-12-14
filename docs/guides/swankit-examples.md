---
id: swankit-examples
title: "Real-game Swankit CLI examples"
sidebar_label: "Real-game examples"
slug: /guides/swankit-examples
---

# Real-game Swankit CLI examples

These walkthroughs show real [Swankit](/guides/swankit) commands run against unmodified WonderSwan and WonderSwan Color cartridge images and natural save backups. Keep copies of your original files and write all outputs to new paths.

- [1. Inspect a cartridge (`swankit info`)](#1-inspect-a-cartridge-swankit-info)
- [2. Decode and edit a save (`swankit save decode` / `set`)](#2-decode-and-edit-a-save-swankit-save-decode--set)
- [3. Apply a debug IPS patch (`swankit patch apply`)](#3-apply-a-debug-ips-patch-swankit-patch-apply)
- [4. Verify and extract mapped assets (`swankit assets verify` / `extract`)](#4-verify-and-extract-mapped-assets-swankit-assets-verify--extract)
- [5. Discover and render sound (`swankit sound`)](#5-discover-and-render-sound-swankit-sound)

---

## 1. Inspect a cartridge (`swankit info`)

`swankit info` parses the cartridge header, checks the footer checksum, and reports the mapper, orientation, ROM size, and declared save memory. Running it on [Gunpey](/titles/gunpey):

```sh
swankit info "<rom>" --json
```

Partial JSON excerpt:

```json
{
  "format": "ws-rom",
  "publisher": "Bandai",
  "mapper": "Bandai2001",
  "color": false,
  "orientation": "vertical",
  "size_bytes": 1048576,
  "declared_size_matches": true,
  "save": "Eeprom { kbit: 16 }",
  "save_bytes": 2048,
  "checksum_footer": 39370,
  "checksum_computed": 39370,
  "checksum_ok": true
}
```

---

## 2. Decode and edit a save (`swankit save decode` / `set`)

Every bundled Swankit save definition can decode and verify saves; only the fields listed under [tested edits](/guides/swankit-saves#tested-edits) have been verified for editing in-game.

For [SD Gundam G Generation: Gather Beat](/titles/sd-gundam-g-generation-gather-beat#save-data), field `5` is slot 1 supply points (`supply_points`, documented maximum `999999`). Using a copy of a natural cartridge SRAM save:

```sh
swankit save decode "SD_Gundam_G_Generation_-_Gather_Beat_Japan" "save.sram" --json
swankit save set "SD_Gundam_G_Generation_-_Gather_Beat_Japan" "save.sram" --field 5 --value 34567 --output "edited.sram" --json
swankit save decode "SD_Gundam_G_Generation_-_Gather_Beat_Japan" "edited.sram" --json
```

Partial JSON excerpt before editing (`save.sram`, slot 1):

```json
{
  "checksum_ok": true,
  "valid": true,
  "slots": [
    {
      "checksum_ok": true,
      "valid": true,
      "checksum_stored": "0x6DDC",
      "checksum_computed": "0x6DDC",
      "stage": 1,
      "turn": 2,
      "supply_points": 0
    }
  ]
}
```

Partial JSON excerpt after `swankit save set` (`edited.sram`, slot 1 — supply points updated and slot checksum recomputed automatically):

```json
{
  "checksum_ok": true,
  "valid": true,
  "slots": [
    {
      "checksum_ok": true,
      "valid": true,
      "checksum_stored": "0xF760",
      "checksum_computed": "0xF760",
      "stage": 1,
      "turn": 2,
      "supply_points": 34567
    }
  ]
}
```

<a href="/images/sd-gundam-g-generation-gather-beat/title-menus/f000464.png"><img src="/images/sd-gundam-g-generation-gather-beat/title-menus/f000464.png" width="224" alt="SD Gundam G Generation: Gather Beat title screen" /></a>

See the [Gather Beat save notes](/titles/sd-gundam-g-generation-gather-beat#save-data) and [worked example in the save guide](/guides/swankit-saves#worked-example-with-gather-beat) for the in-game reload and restore steps.

---

## 3. Apply a debug IPS patch (`swankit patch apply`)

Every debug-menu patch on this wiki is a small IPS file that can be applied directly with Swankit. For example, [Gunpey](/titles/gunpey#sound-test) has a 14-byte sound-test patch (`scene0-sound.ips`):

```sh
swankit patch apply "scene0-sound.ips" "<rom>" --output "<patched>" --json
```

Example JSON summary:

```json
{
  "bytes": 1048576,
  "details": null,
  "output": "<patched>"
}
```

Booting the patched cartridge opens the hidden sound test directly (captured in Mesen 2):

<a href="/images/gunpey/debug/screen-1260a297fb.png"><img src="/images/gunpey/debug/screen-1260a297fb.png" width="224" alt="Gunpey debug sound test screen" /></a>

Check the base ROM's CRC32 and SHA-256 on the game's page before applying any patch; see [How to apply a patch](/guides/how-to-apply-a-patch).

---

## 4. Verify and extract mapped assets (`swankit assets verify` / `extract`)

An [asset map](/indexes/asset-maps) lists verified ROM offsets and formats for one exact cartridge image. Download `asset-map.json` from the game's page — or fetch it programmatically via the wiki's public JSON API by looking up your ROM's SHA-256 in `/data/rom-index.json` and downloading `/data/asset-maps/<slug>.json` (see [Public JSON API](/guides/swankit#public-json-api-asset-maps--save-ids)). Verify it against your ROM, and extract into a new directory.

### SD Gundam Eiyuuden: Kishi Densetsu

On [SD Gundam Eiyuuden: Kishi Densetsu](/titles/sd-gundam-eiyuuden-kishi-densetsu#graphics-and-text):

```sh
swankit assets verify "<rom>" "asset-map.json" --json
swankit assets extract "<rom>" "asset-map.json" "out-dir" --json
```

Partial `verify` JSON output:

```json
{
  "assets": 143,
  "by_kind": { "tiles": [4576, 143] },
  "errors": [],
  "mapped_bytes": 4576,
  "rom_bytes": 4194304
}
```

Small 16×4 sample tile strip (64 of the 143 extracted 8×8 grayscale tiles, 2× scale):

![Sample extracted 8x8 grayscale tiles from SD Gundam Eiyuuden: Kishi Densetsu](/images/swankit-examples/kishi-tiles-preview.png)

### Cardcaptor Sakura: Sakura to Fushigi na Clow Card

On [Cardcaptor Sakura: Sakura to Fushigi na Clow Card](/titles/cardcaptor-sakura-sakura-to-fushigi-na-clow-card#graphics-and-text):

```sh
swankit assets verify "<rom>" "asset-map.json" --json
swankit assets extract "<rom>" "asset-map.json" "out-dir" --json
```

Partial `verify` JSON output:

```json
{
  "assets": 11183,
  "by_kind": {
    "font": [24176, 5],
    "palette": [488, 244],
    "text": [149726, 9876],
    "tilemap": [210188, 814],
    "tiles": [675856, 244]
  },
  "errors": [],
  "free_bytes": 168656,
  "mapped_bytes": 1060420,
  "references": 11192,
  "rom_bytes": 2097152
}
```

Small cropped strip from the extracted title tileset (`b13r00.tiles`, 2× scale):

![Cropped strip of extracted title tiles from Cardcaptor Sakura](/images/swankit-examples/ccs-title-strip-preview.png)

See [working with assets in Swankit](/guides/swankit-assets) for replacing mapped items and exporting edits as IPS patches.

---

## 5. Discover and render sound (`swankit sound`)

Current [Swankit releases](https://github.com/JidouGhost-TL/swankit/releases) support discovering and rendering BGM and SFX across WonderSwan sound drivers. For titles with a supported driver, you can list available tracks and render one or all tracks to WAV:

```sh
swankit sound list --rom "<rom>" --json
swankit sound render --rom "<rom>" --track 0 --out-wav "track00.wav"
swankit sound render-all --rom "<rom>" --out-dir "ost-wav/"
```

You can also drive the low-level SDK and four-byte-cell sound models directly for cycle-accurate register logs (`events.tsv`) and WAV output:

### SDK two-byte-cell driver: Gunpey

For titles using a supported WonderSwan SDK sound driver (such as [Gunpey](/titles/gunpey#sampled-sound) or [Digital Partner](/titles/digital-partner#sampled-sound)), `sdk-discover` locates the driver tables automatically and `sdk-render --auto-link` simulates the driver tick-for-tick, exporting a 24 kHz stereo WAV and per-write register events:

```sh
swankit sound sdk-discover --rom "<rom>" --out-json "link.json" --json
swankit sound sdk-render --rom "<rom>" --auto-link --song 1 --ticks 2400 \
  --out-json "meta.json" --out-wav "song.wav" --out-events "events.tsv"
```

Partial `link.json` excerpt (discovered automatically on Gunpey):

```json
{
  "data_segment": 61440,
  "fetch_variant": "jump_table",
  "headphones": true,
  "link": {
    "envelope_group_table": 4964,
    "envelope_groups": 4966,
    "extended_opcodes": true,
    "mute_tail": "LivePointer",
    "slot_stride": 44,
    "wave_ram": 192
  }
}
```

Partial `meta.json` excerpt:

```json
{
  "schema": "swankit-sdk-sound/1",
  "song": 1,
  "ticks": 2400,
  "completed_ticks": 2400,
  "cycles_per_tick": 40704,
  "port_writes": 14814,
  "total_writes": 14846,
  "reload_mode": "next-period"
}
```

First 10 tick-1 register events from `events.tsv` (`tick`, `cycle`, `kind`, `target`, `value` in hex):

| Tick | Cycle | Kind | Port | Value |
|---:|---:|---|---|---|
| 1 | 40704 | `port` | `91` | `8e` |
| 1 | 40704 | `port` | `88` | `00` |
| 1 | 40704 | `port` | `89` | `dd` |
| 1 | 40704 | `port` | `8a` | `00` |
| 1 | 40704 | `port` | `84` | `00` |
| 1 | 40704 | `port` | `85` | `00` |
| 1 | 40704 | `port` | `8b` | `00` |
| 1 | 40704 | `port` | `90` | `42` |
| 2 | 81408 | `port` | `88` | `00` |
| 2 | 81408 | `port` | `89` | `dd` |

### Four-byte-cell ADSR driver: Cardcaptor Sakura

For [Cardcaptor Sakura: Sakura to Fushigi na Clow Card](/titles/cardcaptor-sakura-sakura-to-fushigi-na-clow-card#sampled-sound), `cell-render` drives the four-byte-cell ADSR sound model from a caller-supplied `cell-link.json`:

```sh
swankit sound cell-render --rom "<rom>" --link "cell-link.json" --song 6 --ticks 2400 \
  --out-json "meta.json" --out-wav "song.wav" --out-events "events.tsv"
```

Partial `meta.json` excerpt:

```json
{
  "schema": "swankit-cell-sound/1",
  "song": 6,
  "ticks": 2400,
  "completed_ticks": 2400,
  "cycles_per_tick": 40704,
  "port_writes": 2292,
  "total_writes": 2356,
  "wav": { "channels": 2, "frames": 763200, "bytes": 3052844 }
}
```

First 8 port-write events from `events.tsv` (sound base, stereo output, channel volumes, and control):

| Tick | Cycle | Kind | Port | Value |
|---:|---:|---|---|---|
| 0 | 0 | `port` | `8f` | `10` |
| 0 | 0 | `port` | `91` | `0f` |
| 0 | 0 | `port` | `88` | `00` |
| 0 | 0 | `port` | `89` | `00` |
| 0 | 0 | `port` | `8a` | `00` |
| 0 | 0 | `port` | `8b` | `00` |
| 0 | 0 | `port` | `90` | `0f` |
| 0 | 0 | `port` | `94` | `00` |

---

[Swankit overview](/guides/swankit) · [Getting started](/guides/swankit-getting-started) · [Save guide](/guides/swankit-saves) · [Asset guide](/guides/swankit-assets)
