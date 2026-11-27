---
id: swankit
title: "Swankit"
sidebar_label: "Overview"
slug: /guides/swankit
---

# Swankit

Swankit reads WonderSwan and WonderSwan Color cartridge data and helps you work with saves and mapped graphics, text and sound. Its command-line tool can check a cartridge, apply an IPS patch, decode a save using a definition, or extract the items listed in an asset map.

- [Install Swankit and try the CLI](/guides/swankit-getting-started)
- [Real-game CLI examples](/guides/swankit-examples)
- [Read and check a save; tested edits](/guides/swankit-saves)
- [Find, extract and replace assets](/guides/swankit-assets)
- [How to mod graphics and text](/guides/how-to-mod-graphics-and-text)
- [How to mod saves](/guides/how-to-mod-saves)
- [How to unlock debug menus](/guides/how-to-unlock-debug-menus)

The [Rust library on crates.io](https://crates.io/crates/swankit) includes APIs for cartridge data, graphics, compression, text, sound, patches and saves. Its [API reference](https://docs.rs/swankit) documents the library types. [Download the command-line tool or Linux Python wheel from GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases).

Start with a copy of your own cartridge or save. Use a new output path and retain the original. A [save definition](/guides/save-data) describes how a particular save is laid out. An [asset map](/indexes/asset-maps) describes where specific pieces of data are stored in one cartridge image. Both depend on the game format and version.
