---
id: swankit
title: "Swankit"
sidebar_label: "Overview"
slug: /guides/swankit
---

# Swankit

Swankit reads WonderSwan and WonderSwan Color cartridge data and helps you work with saves, mapped graphics, text, sound, PPU snapshots, and code mods. Its command-line tool can inspect cartridges, apply or create IPS/BPS patches, decode and edit saves, extract or batch-replace mapped assets (`replace-batch`), render BGM/SFX (`swankit sound`), and split hardware PPU layers (`swankit ppu split`).

:::tip Prefer a browser GUI?
Try the **[Browser Workbench](/workbench)** to inspect ROMs, browse/export mapped assets, play BGM/SFX, edit saves, and build IPS patches 100% locally in your browser via WebAssembly.
:::

## Guides and reference

- [Install Swankit and try the CLI](/guides/swankit-getting-started)
- [Real-game CLI examples](/guides/swankit-examples)
- [Read and check a save; tested edits](/guides/swankit-saves)
- [Find, extract and replace assets](/guides/swankit-assets)
- [How to mod graphics and text](/guides/how-to-mod-graphics-and-text)
- [How to mod V30MZ code](/guides/how-to-mod-code)
- [How to mod saves](/guides/how-to-mod-saves)
- [How to unlock debug menus](/guides/how-to-unlock-debug-menus)
- [Hardware PPU X-Ray (`swankit ppu split`)](/guides/ppu-xray)

## Public JSON API (Asset Maps & Save IDs)

Scripts, tooling, and AI agents can fetch cleanroom metadata directly from this site's static JSON endpoints (hosted under `https://jidoughost-tl.github.io/wonderswan-wiki`):

| Endpoint | Contents |
|---|---|
| [`/data/rom-index.json`](pathname:///data/rom-index.json) | Maps retail ROM **SHA-256** hashes to title slugs, save definition IDs, and available map URLs. |
| `/data/asset-maps/<slug>.json` | Verified `formatkit.asset-map.v1` offsets and codecs for graphics, palettes, fonts, tilemaps, and text. |
| `/data/rom-maps/<slug>.json` | Bank coverage, code/data regions, and `free_space` ranges for V30MZ code modding. |

Example lookup from a local ROM:

```sh
SHA=$(sha256sum game.wsc | awk '{print $1}')
curl -fsSL https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-index.json -o rom-index.json
SLUG=$(python3 -c 'import json,sys; print(json.load(open("rom-index.json"))[sys.argv[1]]["slug"])' "$SHA")
curl -fsSL "https://jidoughost-tl.github.io/wonderswan-wiki/data/asset-maps/$SLUG.json" -o asset-map.json
```

## Libraries and downloads

The [Rust library on crates.io](https://crates.io/crates/swankit) includes APIs for cartridge data, graphics, compression, text, sound, patches and saves. Its [API reference](https://docs.rs/swankit) documents the library types. [Download the command-line tool or Linux Python wheel from GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases).

Start with a copy of your own cartridge or save. Use a new output path and retain the original. A [save definition](/guides/save-data) describes how a particular save is laid out. An [asset map](/indexes/asset-maps) describes where specific pieces of data are stored in one cartridge image. Both depend on the game format and version.
