---
id: installation
title: "Installation"
sidebar_label: "Installation"
slug: /guides/installation
---

# Installation

## Requirements

| What | Version |
|---|---|
| Ghidra | **12.1.3** exactly |
| Java | JDK 21 (what Ghidra 12.1 needs) |

The provided build targets Ghidra 12.1.3. Use that version for the documented setup.
To try another version, build from source against that installation; compatibility is untested.

You need **both** extensions:

1. **V30MZ**: the processor module (CPU language).
2. **WonderSwan**: the loader, analyzers, emulator and scripts. It needs V30MZ.

## macOS: build Ghidra’s native components

The [Ghidra 12.1.3 archive](https://github.com/NationalSecurityAgency/ghidra/releases/tag/Ghidra_12.1.3_build) has no native decompiler binary for Apple Silicon or Intel Macs. Build Ghidra’s native components locally before using the decompiler.

Install a 64-bit JDK 21 for your Mac and select it in Terminal through `JAVA_HOME` or `PATH`. Install either Xcode or the Command Line Tools for Xcode. If you need only the Command Line Tools, run `xcode-select --install` and complete the installation prompt.

Open Terminal in the extracted Ghidra folder that contains `ghidraRun`. Run the bundled Gradle wrapper with Internet access so it can download Gradle.

```sh
cd support/gradle
./gradlew buildNatives
```

This builds components for the Mac you are using. Return to the extracted Ghidra folder before launching it. The steps below install V30MZ and WonderSwan separately. For details, see **Building Native Components** in the Getting Started guide in Ghidra’s `docs` folder.

## Installing the extension zips

Download both extension ZIPs for Ghidra 12.1.3 from the [v0.1.0 release](https://github.com/JidouGhost-TL/ghidra-wonderswan/releases/tag/v0.1.0). Use the release’s SHA256SUMS file to check the downloads. You can also [build the ZIPs from source](#building-from-source).

For v0.1.0 the release assets are `ghidra-wonderswan-v0.1.0-v30mz-ghidra_12.1.3.zip` and
`ghidra-wonderswan-v0.1.0-wonderswan-ghidra_12.1.3.zip`.

1. Start Ghidra.
2. In the project window choose **File → Install Extensions**.
3. Click the **+** (Add extension) button and select the **v30mz** zip.
4. Do the same for the **wonderswan** zip.
5. Make sure both are ticked, click **OK**, and **restart Ghidra**.

To uninstall, untick them in **File → Install Extensions** (or delete their folders from the
`Extensions` folder in your Ghidra user settings directory) and restart.

## Building from source

You need Ghidra 12.1.3 and JDK 21. The build uses the Gradle that ships inside Ghidra, so no
separate Gradle install is needed.

```bash
git clone https://github.com/JidouGhost-TL/ghidra-wonderswan.git
cd ghidra-wonderswan
read -r -p "Ghidra installation directory: " GHIDRA_INSTALL_DIR
export GHIDRA_INSTALL_DIR
./build.sh
```

`./build.sh` with no arguments runs the `buildExtension` task for both modules and writes:

- `v30mz/dist/ghidra_12.1.3_PUBLIC_<date>_v30mz.zip`
- `wonderswan/dist/ghidra_12.1.3_PUBLIC_<date>_wonderswan.zip`

The V30MZ build compiles the SLEIGH processor description into a ready `.sla` file and packs it
into the zip, so Ghidra does not have to compile anything when it loads the language.
Set `GHIDRA_INSTALL_DIR` to the Ghidra installation you want to build against.

Install the two zips as described above, V30MZ first.

### One-step build and install (Linux)

```sh
tools/install.sh               # both extensions
tools/install.sh wonderswan    # only one of them
```

The helper assumes the Linux settings-directory layout. This builds the extensions, unpacks them into your per-user Ghidra `Extensions` folder, and clears Ghidra's
compiled-script cache. It does not modify the Ghidra installation itself. Restart Ghidra
afterwards.

Find your user settings directory through Ghidra's **Help → Runtime Information → Application Layout**. The directory labelled **Settings Directory** contains the `Extensions` and `osgi` folders.

## After upgrading: clear the script cache

The extension zips carry a fixed file timestamp (from 1980), so after you install a newer version,
Ghidra can keep running an **old compiled copy** of a bundled script. `tools/install.sh` clears the
cache for you. If you install by hand, close Ghidra and delete the contents of
`osgi/compiled-bundles` in your Ghidra user settings directory.

Also note that an installed copy of a script takes precedence over a copy you pass with
`-scriptPath`.

## Checking that it worked

- **File → Import File** on a WonderSwan cartridge should offer the **WonderSwan Cartridge** format
  and the language **V30MZ:LE:16:default**.
- In a CodeBrowser, **Analysis → Auto Analyze** should list *WonderSwan Execution Evidence* and
  *WonderSwan Execution Evidence (repair)*.
- **Window → WonderSwan Asset Viewer** should appear in the CodeBrowser after enabling **WSAssetPlugin** in **File → Configure → Configure All Plugins** (see [Emulator](/guides/emulator#the-asset-viewer)).

If the format is missing, see [FAQ](/guides/faq). For a first import with cartridges you generate locally, try the [banked-call exercise](/guides/getting-started#try-a-banked-call).
