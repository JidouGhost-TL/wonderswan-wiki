---
id: emulator
title: "Ghidra Diagnostic Emulator"
sidebar_label: "Ghidra Diagnostic Emulator"
slug: /guides/emulator
---

# Ghidra Diagnostic Emulator

:::info Looking for an emulator to play games?
**This page documents Ghidra's reverse-engineering p-code emulator (no audio, no real-time play). To play WonderSwan games, use Mesen 2, Ares, or RetroArch.**
:::

The WonderSwan extension contains a WonderSwan emulator built on Ghidra's own p-code
emulator (the engine that executes Ghidra's description of the CPU). It runs a cartridge you have
imported into Ghidra, so it uses exactly the same decoding as the listing and decompiler.

It is a diagnostic emulator for showing what code runs, with which segment
registers, what is copied where by DMA, and who writes video memory. It has no sound output and no
real-time display; it renders screenshots on request.

You can use it in five ways:

| Where | How |
|---|---|
| During auto-analysis | The [execution-evidence analyzer](/guides/analyzers) runs it automatically. |
| Headless, from the command line | The [`WSEmulate`](/guides/scripts#wsemulate) script. |
| In Ghidra's Debugger | Breakpoints, stepping, a live screen and controller input. See below. |
| In the asset viewer | Run a few hundred frames and view VRAM, palettes and sprites. See below. |
| Linked over a serial cable | Two consoles in one run, or one console whose serial port talks to another program. See [Linking consoles](#linking-consoles-the-serial-port). |

## What is emulated

- **CPU**: the full V30MZ instruction set, including the hardware-faithful undefined opcodes,
  interrupts with the correct one-instruction delays after `STI`, `POPF`, `IRET` and `MOV SS`/`POP SS`,
  `HLT` waiting for an interrupt, single-step trap, divide-error trap.
- **Start-up state**: the console's boot ROM is skipped; the CPU starts at `FFFF:0000` (the footer's
  jump) with registers and ports as the boot ROM leaves them.
- **Memory and banking**: internal RAM (64 KiB colour, 16 KiB mono), the linear ROM area and both
  ROM bank windows, bank ports `C0`-`C3` and the 2003 mapper's extended bank ports.
- **Interrupt controller, line counter, line-match and VBlank interrupts, HBlank and VBlank timers.**
- **DMA**: general-purpose DMA, and the sound DMA registers (transfers run in cycle-timed mode).
- **Keypad**: the buttons are scripted (see *Input* below) or pressed live in the Debugger.
- **Serial port (UART)**: in a linked run (see [Linking consoles](#linking-consoles-the-serial-port)) the
  port is a timed UART: data port `B1` and control/status port `B3`, 9600 or 38400 baud, one-byte
  send and receive buffers, overrun, and the send-ready and receive interrupts. A single console with
  no link has no cable partner: bytes it sends are collected instantly and nothing is ever received.
- **Save hardware**: the internal EEPROM, the cartridge EEPROM (the full serial command protocol),
  cartridge SRAM, the 2003 mapper's real-time clock (with a fixed, reproducible clock by default),
  WonderWitch-style flash, and the Pocket Challenge V2 ADPCM chip and timer.
- **Prefetch queue**: code that switches the bank it is running from keeps executing the bytes
  already fetched, as on hardware.
- **Screen**: a renderer draws the current frame (background, both screen layers, sprites, windows,
  mono shades and colour palettes), using each line's register state for raster effects.

## Timing: instruction-count or cycle-timed

By default a frame is a fixed number of **instructions** (the *slice*), spread over 159 display
lines, of which 144 are visible. That is fast and good enough for finding code, but frames drift
against real hardware in scenes with many slow or many fast instructions.

**Cycle-timed mode** (`cyc=1`, see below) models V30MZ instruction cycle costs,
including the prefetch queue and bus accesses, and runs lines (256 cycles each), timers, interrupts,
sound DMA and the sound sweep and noise units by cycles. The slice setting is ignored in this mode.
Use it when the exact moment something happens matters, for example raster effects or code that
polls a timer.

The analyzers and the Debugger use instruction-count timing. Linked runs are always cycle-timed.

## Console model: mono or colour

The loader decides whether a cartridge runs on a **mono** WonderSwan or a **WonderSwan Color**
(the `Color` program option; see [Getting started](/guides/getting-started#cartridge-facts)). This sets the
amount of RAM (16 KiB or 64 KiB), the internal EEPROM size, the CPU's `MUL` flag behaviour and the
display modes.

With `WSEmulate` you can override it with `model=mono` or `model=color`, for example to run a
mono cartridge on a colour console the way a player would.

## Running it headless: `WSEmulate`

```sh
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" <project-dir> <project-name> \
    -process "$PROGRAM_NAME" -noanalysis -readOnly \
    -postScript WSEmulate.java <outdir> [frames] [insns/frame] [stopAt] [shotEvery] \
                               [saves-dir] [input-script] [environment]
```

All arguments after `<outdir>` are optional and positional; use `-` to skip one. Full details and the
list of output files are on the [Scripts page](/guides/scripts#wsemulate). The most useful ones:

| Argument | Default | Meaning |
|---|---|---|
| frames | 1500 | Frames to run. |
| insns/frame | 40000 | Instructions per frame (ignored with `cyc=1`). To compare with a reference emulator, use its instruction count divided by its frame count. |
| stopAt | `-` | Stop when execution reaches this linear address (hex). |
| shotEvery | 100 | Save a screenshot (plus port and RAM dumps) every N frames; 0 = never. |
| saves-dir | `-` | Load save files from this folder before starting (see *Saves* below). |
| input-script | `-` | Replace the default button script (see *Input*). |
| environment | `-` | Comma-separated settings (see below). |

### Environment options

| Setting | Default | Meaning |
|---|---|---|
| `model=mono` / `model=color` | from the cartridge | Which console to emulate. |
| `cyc=0` / `cyc=1` | 0 | Cycle-timed mode. |
| `hp=0` / `hp=1` | 1 | Whether a headphone adapter is connected. Some games check this during sound set-up, so match it when comparing with another emulator. |
| `eep=XX` | `FF` | Fill byte for a blank cartridge EEPROM (hex). Real cartridges ship erased (`FF`); some emulators start at `00`. |
| `owner=NAME[:volume]` | blank | Console owner data in the internal EEPROM (what the console's settings screen stores). |
| `trace=FROM[:LIMIT]` | `1:20000` | Record the per-instruction trace starting at step FROM, for LIMIT steps. |
| `sig=1` | 0 | Also write `framesig.tsv`: per frame the step count, cycle count and a checksum of executed addresses, to compare runs frame by frame. |

Example: run 600 frames cycle-timed as a colour console, screenshots every 60 frames:

```sh
-postScript WSEmulate.java out 600 - - 60 - - cyc=1,model=color
```

### Input

By default the emulator presses **Start** for 3 frames out of every 40 and **A** for 3 frames
mid-way through each 40, from frame 100 on. That gets past most title screens and "press start"
prompts. The analyzer uses the same script.

To use your own, write a text file with one line per span:

```
# from  to   buttons (hex)
100    102  2      # Start
130    140  4      # A
200    260  20     # X2
```

Frames are inclusive. Lines starting with `#` (and anything after `#`) are comments. The buttons
value is a bit mask:

| Bit | Value | Button |
|---|---|---|
| 1 | `0x002` | Start |
| 2 | `0x004` | A |
| 3 | `0x008` | B |
| 4-7 | `0x010`, `0x020`, `0x040`, `0x080` | X1, X2, X3, X4 |
| 8-11 | `0x100`, `0x200`, `0x400`, `0x800` | Y1, Y2, Y3, Y4 |

Combine buttons by adding the values (Start + A = `6`).

### Saves

After every run `WSEmulate` writes the save hardware's contents to `<outdir>/saves/`:
`internal.eeprom` always, and `cart.eeprom`, `cart.sram`, `cart.flash`, `cart.rtc` when the cartridge
has them. Pass such a folder as *saves-dir* to start a later run from those saves, for example to
continue from a saved game. Sizes are checked; a file for hardware the cartridge does not have is an
error. Every EEPROM operation, including refused ones, is listed in `eeprom.log`.

## Linking consoles: the serial port

The WonderSwan's EXT connector carries a serial port (a UART). Games use it for two-player play over
a link cable, and some programs use it to transfer saves or talk to a computer. The emulator can
connect that port in two ways. Both are headless scripts; see [Scripts](/guides/scripts#link-and-serial)
for every argument and output file.

| Script | What is on the other end of the cable |
|---|---|
| [`WSLinkEmulate`](/guides/scripts#wslinkemulate) | A second emulated console in the same run. The two cartridges can differ, and each console has its own RAM, save memory, internal EEPROM, buttons and console model. |
| [`WSSerialEndpointRun`](/guides/scripts#wsserialendpointrun) | Anything reachable over a network connection (TCP) that speaks raw serial bytes: another emulated console in a separate process or on another computer, a relay, or a bridge to a serial device or another program. |

How the cable behaves:

- Both kinds of run are **cycle-timed**: CPU instructions are charged in cycles on the console's
  3.072 MHz clock, and the serial line advances with that clock, including while the CPU is stalled
  by DMA.
- A byte is sent as 8 data bits with a start and a stop bit, so it takes 3,200 clocks at 9600 baud or
  800 clocks at 38400 baud, and arrives at the other end when its last bit has been sent.
- Each side has a one-byte receive buffer. A byte that arrives while the previous one is still unread
  is lost and sets the overrun flag. Bytes that arrive while the port is disabled are dropped. Between
  two emulated consoles, a byte sent at a different speed than the receiver has selected is not
  received either.
- The send-ready and receive-ready interrupts follow the hardware: they stay requested as long as
  their condition holds.
- Every byte is logged in `serial.tsv` with its direction, frame, clock, value, speed and what
  happened to it.

**Two consoles in one run** (`WSLinkEmulate`) are fully deterministic: the same cartridges, inputs and
saves give the same result every time. The two consoles share one clock and are interleaved
instruction by instruction; a frame is 159 × 256 clocks for both, while each console keeps its own
display timing.

**A console on a network connection** (`WSSerialEndpointRun`) is not deterministic: when bytes arrive
depends on the partner. The connection carries only the data bytes, not the speed, so both ends must
select the same speed. Bytes leave at the end of their byte time, and received bytes are handed to
the console no faster than one byte time apart. By default (*pull* pacing) a received byte also waits
until the previous one has been read, so bursts on the network cause no overrun; *wire* pacing
delivers at line speed, as a real cable would. Frames can be paced to real time (about 75.5 per
second) for partners that run in real time.

Save states cannot be taken of linked consoles; the final save memory of each console is written.

## Running in Ghidra's Debugger

You can run a cartridge inside Ghidra's **Debugger** tool with breakpoints, instruction and frame
stepping, memory and register views, and a live screen. It uses the same emulator, so
I/O, interrupts, timers, DMA, banking and EEPROMs all behave as in the headless runs.

1. Open the program in the **Debugger** tool.
2. If needed, enable the **WonderSwan Debugger** plugin (**File → Configure**).
3. Under **Debugger → Configure Emulator**, select **WonderSwan Concrete P-code Emulator**.
4. Use **Emulate Program**, then step or run from the control panel.
5. Open **Window → WonderSwan Screen** and **Window → WonderSwan Input**.

What the plugin adds:

- **WonderSwan Screen**: the current frame, refreshed whenever emulation stops (with a Refresh
  button).
- **WonderSwan Input**: press-and-hold buttons for the X and Y pads, Start, A and B, fed to the
  emulated keypad live.
- **Debugger → Step Frame (VBlank)**: runs to the start of the next VBlank (the moment the VBlank
  interrupt is raised). Breakpoints still stop it first.
- **Debugger → Run N Frames...**: runs several frames in one cancellable task.

Things to know:

- Emulation always starts from the cartridge's power-on state, wherever your cursor is. The first
  step moves the position to the entry (`CS` = `FFFF`).
- Only one CPU thread is supported.
- Stepping backwards shows recorded history. Stepping forward again after stepping back re-runs
  from a snapshot in which timers, pending interrupts, EEPROM command state and the halted state are
  reset, so that re-run can drift from the original. This snapshot limitation does not apply to uninterrupted runs; the timing and hardware limits below still do.
- Stepping at the p-code level does not advance the hardware; it catches up on the next full
  instruction step.

## The asset viewer

In the CodeBrowser, enable **WSAssetPlugin** under **File → Configure → Configure All Plugins** if the menu is absent. Then **Window → WonderSwan Asset Viewer** opens the **WS Asset Viewer**, with three
tabs:

- **Tiles**: shows bytes as 8x8 tiles. *Source* is the listing selection or cursor, a **ROM offset**
  (any position in the stored ROM image, including banks that are not mapped, with step and page
  buttons and *View cursor in ROM mode*), or the last *Decompress here* output. *Format* is 2bpp,
  4bpp planar or 4bpp packed; tiles can be grouped as 8x8, 8x16, 16x16 (row- or column-major) or a
  custom width x height. *Export PNG...* saves the view.
- **Tilemap**: renders a screen map from VRAM, the listing, a ROM offset or decoded data, with a
  chosen tile format and tile base.
- **Emulator**: *Run emulator* runs the cartridge for a set number of frames (default 300 frames at
  15000 instructions per frame) and shows the screen, palettes, VRAM tiles and the sprite table;
  *Load ram/ports...* loads a RAM and port dump instead (for example the `ram_N.bin` /
  `ports_N.bin` files `WSEmulate` writes). Export the screen or layers as PNG.

**WonderSwan → Decompress Here** in the listing's right-click menu runs a registered decompressor on
the bytes at the cursor and shows the result in the Tiles tab. The extension ships the plug-in
interface only, no game-specific decompressors; you can add your own (see
[Contributing](/guides/contributing#adding-a-decompressor)).

The headless equivalents are [`WSAssetExport`](/guides/scripts#wsassetexport) and
[`WSRomTiles`](/guides/scripts#wsromtiles).

## Limits

- **No sound output.** Sound registers are stored and the sound DMA runs, but no audio is produced.
- **Timing** is instruction-count based unless you use cycle-timed mode.
- **Serial port**: a single console (in the analyzers, `WSEmulate`, the Debugger or the asset viewer)
  has no cable partner, so nothing is ever received there; use a [linked run](#linking-consoles-the-serial-port)
  for serial traffic. A linked run models complete bytes, not the individual bits on the wire.
- The real-time clock's alarm output is not modelled.
- **Screen renderer**: changes in the middle of a line, the 32-sprites-per-line limit, the
  one-frame delay of the sprite table copy, the LCD status icons and LCD colour response are not
  modelled. Treat screenshots as a diagnostic view, not a pixel-exact capture.
- **Scripted input only covers the first moments of play.** Code reached only later in a game is
  not executed unless you write a longer input script or import a reference trace
  ([Traces and coverage](/guides/traces-and-coverage)).
- **Code that runs from RAM** is executed but cannot be disassembled at import time (RAM is empty
  then); the analyzer bookmarks where it happened.
- Unmodelled ports simply store what is written and read it back.
