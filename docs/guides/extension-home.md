---
id: extension-home
title: "ghidra-wonderswan: the Ghidra extension"
sidebar_label: "Overview"
slug: /guides/extension-home
---

# ghidra-wonderswan: the Ghidra extension

**ghidra-wonderswan** adds support for the Bandai **WonderSwan** and **WonderSwan Color** handhelds
(and the SwanCrystal, which runs colour cartridges) to [Ghidra](https://ghidra-sre.org/), the
open-source reverse-engineering suite. Open a cartridge dump in Ghidra and you get a correct
memory map, the console's I/O ports by name, a disassembler and decompiler for its CPU, and
analyzers that use a built-in emulator to find code that ordinary static analysis misses.

It is written in Java and SLEIGH (Ghidra's processor description language). No ROMs are
included: use cartridge dumps you are entitled to use.

## Who it is for

- **ROM hackers studying code** who can use disassembly and the graphics viewer as a starting
  point. The Ghidra extension itself focuses on disassembly, decompilation, and emulation rather than
  automated asset extraction; for published per-game asset locations, decompression, and graphics/text
  replacement workflows, see [Swankit](/guides/swankit) and the [204 published asset maps](/indexes/asset-maps).
- **Reverse engineers and preservationists** who want readable decompiler output for V30MZ code.
- **Homebrew developers** who want to inspect their own binaries, or study how the hardware is driven.

You should be comfortable with Ghidra basics (importing a file, the listing, the decompiler window).
Everything WonderSwan-specific is explained on these pages.

## What is in it

The extension is two Ghidra extensions that you install together:

| Extension | What it is |
|---|---|
| **V30MZ** | The processor module: the NEC V30MZ CPU (an 8086/80186-compatible chip) as the Ghidra language `V30MZ:LE:16:default`. It knows nothing about the WonderSwan itself. |
| **WonderSwan** | The platform module: the cartridge loader, the analyzers, the emulator, the Debugger integration, the asset viewer and the scripts. It needs the V30MZ extension. |

## Features

- **Cartridge loader**: recognises WonderSwan cartridge images (`.ws`, `.wsc`, Pocket Challenge V2 `.pc2`) by their footer, picks the right mapper and save hardware, and lays out the full memory map. See [Getting started](/guides/getting-started).
- **ROM banks as overlays**: every 64 KiB ROM bank is reachable in the listing, even banks the game only maps in at run time. See [Getting started](/guides/getting-started#rom-banks-and-overlays).
- **Named I/O ports**: the 256 hardware ports are labelled (`KEYPAD`, `BANK_ROM0`, ...) and show up by name in the decompiler.
- **V30MZ processor module**: decoding checked against Ghidra's own x86 module and the hardware test ROMs, with the real code segment tracked through code. See [Processor](/guides/processor).
- **Execution-evidence analyzer**: runs the cartridge in the built-in emulator during auto-analysis and uses what actually ran to start disassembly in the right places. See [Analyzers](/guides/analyzers).
- **Repair analyzer**: re-checks Ghidra's results against that evidence, recovers jump tables and code-pointer targets, and sets sensible calling conventions. See [Analyzers](/guides/analyzers#wonderswan-execution-evidence-repair).
- **Headless emulator (`WSEmulate`)**: runs a cartridge for N frames and writes coverage, traces, RAM dumps, save files and screenshots. See [Emulator](/guides/emulator).
- **Link cable**: run two consoles connected by an emulated serial cable, or connect one console's serial port to another program over the network. See [Emulator](/guides/emulator#linking-consoles-the-serial-port).
- **Cycle-timed mode and console model choice**: optional cycle-based timing, and running a cartridge as a mono or colour console. See [Emulator](/guides/emulator#environment-options).
- **Debugger integration**: run a cartridge inside Ghidra's Debugger with a live screen, controller input and frame stepping. See [Emulator](/guides/emulator#running-in-ghidras-debugger).
- **Asset viewer**: view ROM or RAM bytes as tiles and tilemaps, and the emulator's VRAM, palettes and sprites; export PNG. See [Emulator](/guides/emulator#the-asset-viewer).
- **Reference-trace import**: merge a trace or code/data log recorded in the Mesen 2 emulator into the same analysis. See [Traces and coverage](/guides/traces-and-coverage).
- **Scripts**: headless emulation, trace import, asset export, post-analysis clean-up and more. See [Scripts](/guides/scripts).

## Emulator checks

The recorded WSCpuTest run checked the six menus separately and passed **48/48 individual tests**,
including flags and many exhaustive CPU checks. A separate **Test All** regression reported
**42 test groups, 0 failures**. These counts come from different procedures; 48 is the number of
individual tests in the six-menu record, while 42 is the group count reported by Test All.
The **ws-test-suite CPU tests** cover 80186 quirks, prefixes and interrupt timing; its
EEPROM tests pass all rows for internal EEPROM (10/10), cartridge 1 Kbit (9/9) and cartridge
16 Kbit (9/9). These are emulator test results, not a test of every game.
The [Emulation](/indexes/emulation) page gives the method and limits of the short game-code comparisons.

## Pages

- [Installation](/guides/installation): Ghidra version, installing, building from source
- [Getting started](/guides/getting-started): importing a cartridge and the first analysis
- [Analyzers](/guides/analyzers): what each analyzer does and its options
- [Processor](/guides/processor): notes on the V30MZ language
- [Emulator](/guides/emulator): the built-in emulator, the Debugger and the asset viewer
- [Traces and coverage](/guides/traces-and-coverage): importing evidence from a reference emulator
- [Scripts](/guides/scripts): every bundled script and how to run it
- [FAQ](/guides/faq): common questions and troubleshooting
- [Contributing](/guides/contributing): building, tests, licence and the clean-room policy

## Licence

MIT OR Apache-2.0, at your option. Three language files are derived from Ghidra's x86
specification and keep their Apache-2.0 terms for those portions. See [Contributing](/guides/contributing#licence).
