---
id: getting-started
title: "Getting started"
sidebar_label: "Getting started with Ghidra"
slug: /guides/getting-started
---

# Getting started

This page walks through importing a cartridge, what the loader sets up for you, and what to expect
from the first analysis run.

## Some terms first

- **Cartridge image / ROM**: the dumped contents of a game cartridge, usually a `.ws` (mono) or
  `.wsc` (colour) file.
- **Footer**: the last 16 bytes of every WonderSwan ROM. They hold a far jump to the start of the
  program (the *reset vector*), the publisher, colour flag, ROM and save sizes, mapper and a checksum.
- **Segment:offset**: the V30MZ, like the 8086, forms a 20-bit address from a 16-bit *segment* and a
  16-bit *offset*: `linear = segment × 16 + offset`. Ghidra shows addresses as `F000:FFF0`.
- **Bank / mapper**: the CPU can only see 1 MiB at once, but cartridges can be larger. The cartridge
  *mapper* chip lets the program choose which 64 KiB *bank* of the ROM appears in a window of the
  address space by writing to bank ports.
- **Overlay**: a Ghidra memory block that sits "on top of" an address range, so the same addresses
  can hold different bytes in different blocks. The extension uses overlays for ROM banks.

## Importing a cartridge

### In the Ghidra GUI

1. **File → Import File** and pick the cartridge image.
2. Ghidra selects the **WonderSwan Cartridge** format and the language **V30MZ:LE:16:default**.
3. Optional: under **Options...** you can turn off *Map all ROM banks as data overlays* (see below).
4. Click **OK**, open the program, and say **Yes** to show the auto-analysis options.
5. Before starting analysis, expand **WonderSwan Execution Evidence** and set
   **Evidence report file (JSON lines; empty = none)** to a report-file path, such as
   `evidence.jsonl` in a directory you can write to. Keep that path for the later clean-up steps.
6. Start analysis. The first analyzer writes the report and the repair analyzer appends to it.

The loader recognises a cartridge by its footer (it must start with the far-jump byte `EA` and the
file must be at least 64 KiB). The V30MZ language is the preferred choice when the footer checksum
is correct; a homebrew image with a wrong checksum still loads, you just pick the language yourself.

The loader also offers `x86:LE:16:Real Mode`. That exists only for comparison: it gets no
WonderSwan-specific set-up and the analyzers do not run on it. Use V30MZ.

### Headless

Choose a cartridge image and an existing project directory. Replace angle-bracket placeholders before running the command. In this example, `GHIDRA_INSTALL_DIR` is the Ghidra installation selected during [Installation](/guides/installation).

First save the following pre-script as `SetReport.java` in the folder you pass with `-scriptPath`.
It sets the report option **before analysis**, so the post-analysis scripts have the evidence they need.

```java
import ghidra.app.script.GhidraScript;
public class SetReport extends GhidraScript {
  @Override public void run() throws Exception {
    setAnalysisOption(currentProgram,
      "WonderSwan Execution Evidence.Evidence report file (JSON lines; empty = none)",
      getScriptArgs()[0]);
  }
}
```

```bash
read -r -p "Cartridge image to import: " ROM_IMAGE
REPORT_FILE="$PWD/evidence.jsonl"
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" <project-dir> <project-name> \
    -import "$ROM_IMAGE" -scriptPath <scripts-dir> \
    -preScript SetReport.java "$REPORT_FILE"
```

The loader and language are picked automatically. To be explicit, add
`-loader WonderSwanLoader -processor "V30MZ:LE:16:default"`.

## What the loader sets up

### Memory map

| Address | Block | What it is |
|---|---|---|
| `0000:0000` | `RAM` | Internal RAM: 64 KiB on a colour console, 16 KiB on a mono one. Zero-filled, labelled `IVT` (interrupt vector table), `TILES_2BPP`, `TILES_4BPP`, `PALETTES`. |
| `1000:0000` | `SRAM` | The cartridge save-RAM window (which part is visible depends on bank port `C1`). No bytes at import time. |
| `2000:0000` | `ROM0_WINDOW` | A switchable ROM bank window (port `C2`). No bytes at import time; see below. |
| `3000:0000` | `ROM1_WINDOW` | A second switchable ROM bank window (port `C3`). |
| `4000:0000` to `F000:FFFF` | `LIN_4000` ... `LIN_F000` | Twelve 64 KiB blocks: the top of the ROM, as the console maps it at power-on. Small ROMs repeat (mirror) here, as on hardware. |
| `io:0000` to `io:00FF` | `IO` | The I/O ports, each labelled (`KEYPAD`, `BANK_ROM0`, `INT_STATUS`, ...) and typed as a byte or word. |

The SRAM, ROM window and IO blocks are marked *volatile*, so the decompiler never assumes a value
read from them stays the same.

Images whose size is not a power of two are treated like the hardware does: padded at the start,
so the footer stays at the very top of the address space.

### ROM banks and overlays

With *Map all ROM banks as data overlays* on (the default), every 64 KiB ROM block that is not
already visible in the `LIN_` blocks gets its own read-only overlay block named `ROM_xx`, where
`xx` is the 0-based physical 64 KiB block index from the start of the effective ROM image in hex
(for example, physical block `0x3A` at effective offset `0x3A0000` becomes `ROM_3A`). You can
**Go To** any ROM offset, add labels there and create references to it.

These `ROM_xx` blocks are **data views**: they are not executable, so Ghidra's code-finding
analyzers leave them alone and do not invent code in graphics or text.

Independently of that loader option, the **loader** also creates a dormant view of every ROM bank at
import time as it appears in each switchable window: `ROM0_BANK_xxxx` at `2000:0000` (port `0xC2`)
and `ROM1_BANK_xxxx` at `3000:0000` (port `0xC3`), where `xxxx` is the top-aligned hardware bank
selector written to port `0xC2`/`0xC3` rather than the 0-based physical `ROM_xx` block index. These
start out as non-executable data views too. During analysis, the
[execution-evidence analyzer](/guides/analyzers#rom-bank-views) (rules B2/B2R) makes a view
**executable** and disassembles it when the game is seen running code in that bank through that
window, or when code selects the bank with a constant just before calling or jumping into the
window. The `ROM0_WINDOW` and `ROM1_WINDOW` blocks themselves stay empty.

Turn the option off for a smaller import without the `ROM_xx` blocks.

#### Converting bank addresses to `.ws`/`.wsc` file offsets

Under standard 8-bit banking (power-of-two ROMs up to 16 MiB / 256 banks), WonderSwan switchable-window
selectors (`0xC2`/`0xC3`) and the fixed linear window are top-aligned ending at bank `0xFF` (`LIN_F000`),
so a selector's physical file offset depends on `ROM_SIZE`:

```text
first_bank  = 0x100 - (ROM_SIZE / 0x10000)
file_offset = ((bank - first_bank) * 0x10000) + offset_in_bank
```

For `LIN_F000` (bank `0xFF`), this simplifies to `ROM_SIZE - 0x10000 + offset_in_bank`. By contrast,
`ROM_xx` data-overlay names already use the 0-based physical block index (`block * 0x10000` in the
effective image). Larger cartridges using extended 2003-family banking top-align against `0x400`
(ending at bank `0x3FF`), and non-power-of-two images are start-padded to the next power of two. See
[How to mod V30MZ code](/guides/how-to-mod-code#1-convert-bank-addresses-to-physical-rom-file-offsets)
for a full conversion table across 512 KiB–4 MiB ROMs.

### Entry point and registers

- The reset vector from the footer becomes an **entry point** with a one-instruction function named
  `reset`, so Ghidra's analysis disassembles from there.
- The footer itself is typed as a `WSCartridgeFooter` structure at `F000:FFF0`, labelled
  `cartridge_footer`.
- The **`csval`** context register (the code segment the disassembler assumes; see
  [Processor](/guides/processor#the-code-segment-csval)) is set to the reset vector's segment.
- `DS` and `SS` are assumed to be `0` over the ROM blocks, which is what most games use. The
  analyzers replace this default where execution shows something else.

### Cartridge facts

The loader records what it found under **Edit → Program Options → WonderSwan**: `Color`, `Color
source`, `Footer color flag`, `Publisher`, `Game ID`, `Version`, `ROM size code`, `Save code`,
`Flags`, `Mapper code`, `Mapper` (2001 or 2003 family), `RTC`, `Flash`, `Checksum OK`, `Reset` and
`Map data overlays`. Anything unknown or contradictory (an unknown mapper, an odd size code, a bad
checksum) is reported in the import log rather than silently replaced by a default.

**Color** decides which console the emulator and analyzers model. It is on when the footer's colour
flag is set **or** the file name ends in `.wsc` (some colour games leave the footer flag at 0).

Special cartridges:

- **2003-family mapper** cartridges get the real-time clock and extended bank ports.
- **WonderWitch** images (2003 family with the WonderWitch markers) load as flash cartridges.
- A file ending in **`.pc2`** is treated as a Pocket Challenge V2 image.

### An analysis default the loader changes

The loader turns off Ghidra's **Non-Returning Functions - Discovered** analyzer for WonderSwan
programs. On this code it tends to mark routines as "never returns" even though execution shows
them returning, and then removes the real code that follows the call. You can turn it back on in
Analysis Options if you want it.

## Try a banked call

The exercise generates three original WonderSwan cartridges. Each makes the same far call from
`F000:010D` to `2000:0069`. A different bank selector can make that CPU address refer to a
different offset in the cartridge file. The headless walkthrough checks the saved project's
cartridge hash, call references, cartridge bytes and decompiled marker store. [Generate the cartridges and follow the exercise](https://github.com/JidouGhost-TL/ghidra-wonderswan/tree/main/examples/banked-call)

The two constant selector values, `0xFE` and `0xFF`, lead to file offsets `0x69` and `0x10069`
with execution evidence enabled. The third cartridge selects a bank at runtime. The default
analysis observes one selector value for that run. In a separate import with
execution evidence disabled, the project retains the raw reference to the bank window and has
no physical call override for any of the three examples.

## The first analysis run

With default settings, auto-analysis does the following on top of Ghidra's normal analyzers:

1. **WonderSwan Execution Evidence** runs the cartridge in the built-in emulator for **1500
   frames** with a scripted input (Start and A pressed periodically from frame 100, enough to get
   past most title screens). It records every instruction that ran, the segment registers it ran
   with, indirect jump and call targets, and interrupt entries. It then starts disassembly at all
   of those addresses.
2. Ghidra's own analyzers run as usual.
3. **WonderSwan Execution Evidence (repair)** checks Ghidra's results against the same evidence,
   recovers jump tables and code-pointer targets, and sets calling conventions.

See [Analyzers](/guides/analyzers) for the details and the options.

### What to expect

- **Time**: analysis time depends on the cartridge, the frame count and your computer. The bar at the
  bottom right of the CodeBrowser shows `WonderSwan: emulating 1500 frames` while it runs.
- **Coverage**: code the game runs in its boot, title and first menus is found reliably. Code that
  runs later in the game (a specific level, a menu you never opened) is found only where
  static analysis can reach it. You can add more evidence with a longer run or a reference trace;
  see [Traces and coverage](/guides/traces-and-coverage).
- **Bookmarks**: the analyzers leave bookmarks in the **WSEvidence** category for things worth
  knowing: code that ran in RAM (which cannot be disassembled at import time), cleared bad decodes,
  phantom functions removed, and any rule that failed. Other categories mark RAM code kept as an
  unresolved hypothesis (`ram-code`), runs of fill bytes turned into data (`WSFillRun`), guesses
  cleared in favour of executed instructions (`WSExecutedAlignment`), function bodies cut at bad
  instructions (`WSFunctionBoundary`, `WSDecompilerBoundary`) and bank placement decisions
  (`WSBankEvidence`). See [Analyzers](/guides/analyzers#banks-fill-and-function-boundaries).
- **Decompiler output**: port accesses appear by name (for example `KEYPAD`), and functions get the
  `__wsasm` register convention (or `__lsic86` for code from the LSI C-86 compiler), so arguments
  and return values in registers are shown as such.

If the emulator stops with an error part-way, the evidence collected before the error is still used
and an error bookmark at the program's first address explains what happened.

### Record an observed indirect branch

If Ghidra leaves an indirect branch unresolved, you can record a destination you have confirmed.
Work in a copy of the project.

1. In the Listing, check the ROM banks at the branch and destination. Confirm that the destination
   is an instruction start.
2. At the branch, right-click and choose **Bookmark**. Record the bank, destination address,
   selector or inputs, and how you verified the jump. Label any prepared save or state.
3. Open **Window → Bookmarks** and click the bookmark’s row to return to the branch.

The note describes one observed destination. A complete switch needs evidence for every possible
selector and destination.

### Recommended follow-up (headless)

Run the two clean-up steps in a **separate** headless process after the analysis has been saved,
because changes they make inside the analysis process are not kept. See
[Scripts](/guides/scripts#post-analysis-scripts):

```sh
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" <project-dir> <project-name> \
    -process "$PROGRAM_NAME" -noanalysis \
    -postScript WSMergeRoutines.java "$REPORT_FILE" \
    -postScript WSJumpTableFinish.java "$REPORT_FILE"
```

Set `PROGRAM_NAME` to the name shown in your Ghidra project. Keep `REPORT_FILE` set to the same report
path used during import (set it again if you opened a new shell). For a GUI import, set it to the
path you chose in the analysis dialog. The switch-finishing script needs this report; without it,
the merge script lacks the interrupt-handler safeguard and the switch-finishing script has no evidence to use.

## Next steps

- Learn the analyzer options: [Analyzers](/guides/analyzers)
- Run the emulator yourself, or step through code in the Debugger: [Emulator](/guides/emulator)
- View graphics: [Emulator → The asset viewer](/guides/emulator#the-asset-viewer)
