---
id: swankit-getting-started
title: "Getting started with Swankit"
sidebar_label: "Getting started"
slug: /guides/swankit-getting-started
---

# Getting started with Swankit

## Download Swankit {#get-the-version-you-need}

Download the latest command-line archive for your operating system and architecture from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases). Prebuilt archives are provided for Linux x86-64, Windows x86-64, macOS Apple Silicon, and macOS Intel.

Download `SHA256SUMS` from the same release. Before using an archive or wheel, run the command for your system with `DOWNLOAD` replaced by the downloaded file's path, and compare the computed hash with the entry for that exact filename in `SHA256SUMS`:

- On Linux, run `sha256sum "DOWNLOAD"`
- On macOS, run `shasum -a 256 "DOWNLOAD"`
- In Windows PowerShell, run `Get-FileHash -Algorithm SHA256 -LiteralPath "DOWNLOAD"`

Extract the CLI archive, then open a terminal in the folder that contains the extracted executable:

- On Linux or macOS, run `./swankit --version` and `./swankit --help`.
- On Windows, run `.\swankit.exe --version` and `.\swankit.exe --help` in PowerShell.

To use the Linux Python wheel from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases), install it into your Python 3.11+ environment with `python -m pip install --no-index WHEEL` (replacing `WHEEL` with the downloaded file).

The Rust library is also published on [crates.io](https://crates.io/crates/swankit) (`cargo add swankit`). See the [Rust API reference](https://docs.rs/swankit) for library documentation.

### Building from source (optional) {#building-from-source-v012--source-build}

Prebuilt binaries on [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases) include all current commands (`map verify`, `assets extract`/`replace`/`replace-batch`, `sound`, `ppu split`, and all bundled save definitions). If you prefer to install or build from source with Cargo (requires a current stable Rust toolchain):

```sh
# Install directly from the repository
cargo install --git https://github.com/JidouGhost-TL/swankit.git swankit-cli

# Or clone and build a local release binary
git clone https://github.com/JidouGhost-TL/swankit.git
cd swankit
cargo build --release -p swankit-cli
```

The local release executable is `target/release/swankit` (or `target\release\swankit.exe` on Windows).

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
