---
id: swankit-getting-started
title: "Getting started with Swankit"
sidebar_label: "Getting started"
slug: /guides/swankit-getting-started
---

# Getting started with Swankit

## Get the version you need

Download the command-line archive for your operating system and architecture from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases). [Version 0.1.1](https://github.com/JidouGhost-TL/swankit/releases/tag/v0.1.1) includes Linux x86-64, Windows x86-64, macOS Apple Silicon and macOS Intel builds.

Download `SHA256SUMS` from the same release. Before using an archive or wheel, run the command for your system with `DOWNLOAD` replaced by the downloaded file's path. Compare the computed hash with the entry for that exact filename in `SHA256SUMS`.

- On Linux, run `sha256sum "DOWNLOAD"`
- On macOS, run `shasum -a 256 "DOWNLOAD"`
- In Windows PowerShell, run `Get-FileHash -Algorithm SHA256 -LiteralPath "DOWNLOAD"`

Extract the CLI archive, then open a terminal in the folder that contains the extracted executable.

- On Linux or macOS, run `./swankit --version` and `./swankit --help`.
- On Windows, run `.\swankit.exe --version` and `.\swankit.exe --help` in PowerShell.

The v0.1.1 Python wheel is tagged `cp311-abi3-manylinux_2_34_x86_64`. It targets standard CPython 3.11 or newer on x86-64 Linux with glibc 2.34 or newer.

The Rust library on crates.io has its own version. The published crate is `swankit` 0.1.0 and requires Rust 1.94.1. Run `cargo add swankit@0.1.0` to add the library with its default save support. This adds a library dependency to your project. Install the CLI separately from GitHub Releases. [Rust API reference](https://docs.rs/swankit)

To use the Python wheel, install the wheel file into your chosen Python environment with `python -m pip install --no-index WHEEL`. Replace `WHEEL` with the downloaded file. Python exposes a selection of the library's operations.

### Building from source (`v0.1.2+ / source build`)

Commands marked **`Swankit v0.1.2+ / source build`** (such as `swankit map verify`, `swankit assets export`, `swankit sound`, and newer save edits) require a build from the [Swankit repository](https://github.com/JidouGhost-TL/swankit) until `v0.1.2` is released. With Rust 1.94.1 or newer installed:

```sh
git clone https://github.com/JidouGhost-TL/swankit.git
cd swankit
cargo build --release -p swankit-cli
```

The built executable is `target/release/swankit` (or `target\release\swankit.exe` on Windows).

## Inspect a cartridge

From the same folder, replace `ROM` with your cartridge file's path. Keep the quotes so paths containing spaces work.

**Linux and macOS**

```sh
./swankit info "ROM" --json
./swankit detect "ROM" --json
```

**Windows PowerShell**

```powershell
.\swankit.exe info "ROM" --json
.\swankit.exe detect "ROM" --json
```

`info` reports cartridge metadata, including the checksum result. `detect` looks for recognizable formats in the bytes. Some formats need a map or explicitly chosen decoder.

## Apply an IPS patch

Check the source revision and checksum shown on the game's page before applying a patch. Write the result to a separate file.

Replace `PATCH`, `ORIGINAL` and `PATCHED` with your file paths, keeping the quotes.

**Linux and macOS**

```sh
./swankit patch apply "PATCH" "ORIGINAL" --output "PATCHED"
```

**Windows PowerShell**

```powershell
.\swankit.exe patch apply "PATCH" "ORIGINAL" --output "PATCHED"
```

Other Swankit guides use `swankit` as shorthand. Use that bare command when the executable is on your `PATH`. From the extracted folder, use `./swankit` on Linux or macOS and `.\swankit.exe` in Windows PowerShell.

See [How to apply a patch](/guides/how-to-apply-a-patch) for the checksum checks, [real-game CLI examples](/guides/swankit-examples) for complete command walkthroughs, and [the Swankit overview](/guides/swankit) for the save and asset guides.
