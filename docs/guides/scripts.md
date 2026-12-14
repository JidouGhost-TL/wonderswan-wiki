---
id: scripts
title: "Scripts"
sidebar_label: "Scripts"
slug: /guides/scripts
---

# Scripts

The extensions ship Ghidra scripts in the **WonderSwan** and **V30MZ** categories of the Script
Manager (**Window → Script Manager**). Most are designed for headless use with Ghidra's
`analyzeHeadless`, and take their settings as script arguments.

## Running a script headless

```sh
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" <project-dir> <project-name> \
    -process "$PROGRAM_NAME" -noanalysis [-readOnly] \
    -postScript <Script>.java <arg1> <arg2> ...
```

- `-process "$PROGRAM_NAME"` opens a program you already imported into the project (use `-import` to
  import and analyse in the same run).
- `-noanalysis` skips auto-analysis, which you usually do not want to repeat.
- `-readOnly` discards changes to the program; use it for scripts that only write files.
- You can chain several `-postScript` options; they run in order.

Use the headless commands for scripts that require arguments. The examples below use `ROM_IMAGE` for the cartridge you select and `PROGRAM_NAME` for the imported program's name in the project. Replace angle-bracket placeholders with your own values; bracketed arguments are optional. Set `GHIDRA_INSTALL_DIR` as described in [Installation](/guides/installation).

## Overview

| Script | Category | Changes the program? | Purpose |
|---|---|---|---|
| [`WSEmulate`](#wsemulate) | WonderSwan | no | Run the emulator and write evidence, traces, RAM dumps, saves and screenshots. |
| [`WSLinkEmulate`](#wslinkemulate) | WonderSwan | no | Run two consoles linked by an emulated serial cable. |
| [`WSSerialEndpointRun`](#wsserialendpointrun) | WonderSwan | no | Run one console whose serial port is a raw byte stream over TCP. |
| [`WSImportTrace`](#wsimporttrace) | WonderSwan | yes | Import Mesen 2 evidence into an analysed program. |
| [`WSMergeRoutines`](#wsmergeroutines) | WonderSwan | yes | Post-analysis: merge routines that analysis split in two. |
| [`WSJumpTableFinish`](#wsjumptablefinish) | WonderSwan | yes | Post-analysis: lock switch statements to their proven targets. |
| [`WSSeedStatic`](#wsseedstatic) | WonderSwan | yes | Post-analysis: find routines that are called directly but were never disassembled. |
| [`WSAssetExport`](#wsassetexport) | WonderSwan | no | Run the emulator and export the screen, tiles, layers, palettes and sprites. |
| [`WSRomTiles`](#wsromtiles) | WonderSwan | no | Render tiles from any ROM offset to a PNG. |
| [`WSViewerSmoke`](#test-scripts) | WonderSwan | no | Self-test of the asset viewer. |
| [`WSTableFixtures`, `WSDirectFixtures`, `WSBankFixtures`, `WSFillFixtures`](#test-scripts) | (none) | no | Self-tests of the static code, bank, fill and function-boundary rules on synthetic code. |
| [`WSLinkTest`](#test-scripts) | WonderSwan | no | Self-test of the serial cable on a synthetic two-console program. |
| [`V30MZDecodeDiff`](#v30mzdecodediff) | V30MZ | no | Compare the V30MZ decoder with another language. |
| [`V30MZDecompileDemo`](#v30mzdecompiledemo) | V30MZ | no | Decompile selected functions of a memory image, with port labels. |

## Emulation

### WSEmulate

Runs the current program in the built-in emulator and writes evidence files. See
[Emulator](/guides/emulator#running-it-headless-wsemulate) for background.

```
WSEmulate.java <outdir> [frames=1500] [insns/frame=40000] [stopAt|-] [shotEvery=100]
               [saves-dir|-] [input-script|-] [environment|-]
```

| Argument | Meaning |
|---|---|
| `outdir` | Output folder (created if missing). |
| `frames` | Frames to run. |
| `insns/frame` | Instructions per frame in instruction-count mode. |
| `stopAt` | Linear address (hex) at which to stop; `-` = never. |
| `shotEvery` | Screenshot, port dump and RAM dump every N frames; `0` = none. |
| `saves-dir` | Folder with save files to load first (`internal.eeprom`, `cart.eeprom`, `cart.sram`, `cart.flash`, `cart.rtc`). |
| `input-script` | Button script replacing the default Start/A input ([format](/guides/emulator#input)). |
| `environment` | Comma-separated `key=value` settings: `model=mono` or `model=color`, `cyc=0` or `1`, `hp=0` or `1`, `eep=XX`, `owner=NAME[:volume]`, `trace=FROM[:LIMIT]`, `sig=0` or `1` ([details](/guides/emulator#environment-options)). An unknown key is an error. |

`WSEmulate` defaults to 40,000 instructions per frame; the [analyzer](/guides/analyzers#options) defaults
to 15,000. Set a matching budget explicitly when comparing recordings. With `cyc=1`, cycles
determine frames and this budget is ignored.

Output files:

| File | Contents |
|---|---|
| `coverage.json` | Every executed instruction address: linear address, ROM offset, `CS`, and the `DS`, `ES` and `SS` values seen; plus the banks for code in the bank windows. |
| `edges.tsv` | Observed computed (indirect) calls and jumps, software interrupts and hardware interrupt entries: from, to, target `CS`, kind and count. Direct branches are not listed; static analysis follows those itself. |
| `trace.tsv` | Per-instruction register trace (by default the first 20000 steps; with `cyc=1` also cycle, line and cycle-in-line columns). |
| `banks.json` | Bank register writes, the DMA log, the instruction count, run time and the error, if the run stopped on one. |
| `irqlog.tsv` | Interrupt requests inside the trace window: step, level, line, cycle within the line, and whether the request was latched. |
| `ram.bin` | 64 KiB RAM image at the end. |
| `shot_NNNNN.png`, `ports_NNNNN.bin`, `ram_NNNNN.bin` | Screenshot, I/O ports and RAM every `shotEvery` frames. |
| `saves/` | Save hardware contents after the run. |
| `eeprom.log` | Every EEPROM operation and refused request. |
| `framesig.tsv` | Only with `sig=1`: per-frame step count, cycle count and executed-address checksum. |

`coverage.json` and `edges.tsv` together are what the analyzer's *Evidence directory* option reads.

Example:

```sh
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" proj myproject -process "$PROGRAM_NAME" -noanalysis -readOnly \
  -postScript WSEmulate.java out/emulation 3000 - - 300 - my-input.txt cyc=1
```

If the emulator stops with an error, the script prints the last 64 instructions and still writes
all files, with the error recorded in `banks.json`.

## Link and serial

Both scripts run cycle-timed and connect the console's serial port to a partner. Background on how
the cable behaves is on the [Emulator page](/guides/emulator#linking-consoles-the-serial-port). Neither
changes the program, so use `-noanalysis -readOnly`.

Input files for both use the same `from to buttons` lines as `WSEmulate`
([format](/guides/emulator#input)), with frame numbers counted from the start of the linked run. Unlike
`WSEmulate`, there is **no default input**: without an input file no buttons are pressed. Save
folders use the file names `cart.sram`, `cart.eeprom` and `internal.eeprom` as applicable, and are
only read, never changed.

### WSLinkEmulate

Boots the current program as console **A** and a second cartridge file as console **B** in one
process, connected by a serial cable. Each console has its own RAM, save memory, internal EEPROM,
buttons and console model. The run is deterministic.

```
WSLinkEmulate.java <ROM-B> <outdir> [frames=1500] [shotEvery=100]
                   [input-A|-] [input-B|-] [saves-A|-] [saves-B|-]
                   [model-A=auto|mono|color] [model-B=auto|mono|color]
```

| Argument | Meaning |
|---|---|
| `ROM-B` | Cartridge file for console B. It is loaded with the WonderSwan Cartridge loader for this run; it does not need to be in the project. It can be the same cartridge as A. |
| `outdir` | Output folder (created if missing). |
| `frames` | Frames to run. A frame is 159 × 256 clocks on the shared clock. |
| `shotEvery` | Screenshot of both consoles every N frames; `0` = none. |
| `input-A`, `input-B` | Button script for each console; `-` = no buttons. |
| `saves-A`, `saves-B` | Folder with save files to load into each console first; `-` = none. |
| `model-A`, `model-B` | Console to emulate: `auto` (the cartridge's own setting), `mono` or `color`. |

Output files:

| File | Contents |
|---|---|
| `A/`, `B/` | Per console: `shot_NNNNN.png` every `shotEvery` frames, `final.png`, `ram.bin` (RAM at the end), `ports.bin` (I/O ports at the end), `saves/` (save memory after the run) and `coverage.tsv` (see below). |
| `serial.tsv` | One line per byte: direction (`A>B` or `B>A`), frame, clock, value (hex), speed (baud) and result: `RECEIVED`, `OVERRUN` (the receiver had not read the previous byte), `DISABLED` (the receiver's port was off), `SPEED_MISMATCH`, or `CANCELLED` (the sender turned its port off while the byte was on the wire). |
| `summary.txt` | Frames completed, clocks and instructions per console, bytes each way, bytes not received, run time and the error, if the run stopped on one. |

Each console's `coverage.tsv` lists the ROM bytes that console executed, as ranges of ROM file
offsets: `rom_start` (hex, inclusive), `rom_end` (hex, exclusive) and `first_frame` (the frame in
which those bytes first ran). Operand bytes of executed instructions are included; RAM and padding
are not.

Example: two copies of the same cartridge, each with its own saves, for 3000 frames:

```sh
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" proj myproject -process "$PROGRAM_NAME" -noanalysis -readOnly \
  -postScript WSLinkEmulate.java "$ROM_IMAGE" out/link 3000 300 input-a.txt input-b.txt saves-a saves-b
```

Even when the run stops with an error, the output folders, `serial.tsv` and `summary.txt` are
written.

#### Play a scripted Puyo Puyo Tsuu round

Use Ghidra 12.1.3 with both extension ZIPs (`v30mz` and `wonderswan`) from [GitHub Releases](https://github.com/JidouGhost-TL/ghidra-wonderswan/releases). Follow the [extension download, checksum and installation steps](/guides/installation#installing-the-extension-zips).

Use your own copy of the [Japanese cartridge](/titles/puyo-puyo-tsuu) with SHA-1
`d72c1221c2ce3e281a0ee288a3d079aa8e1b714b`. Start with a new project, empty output and no loaded saves.

Make these two plain-text input files. Each line gives the first and last frame, inclusive, and a hexadecimal button mask. The inputs start the game, choose the second icon for two-player play and advance both menus. After the match starts, the first player holds down.

`input-a.txt`

```text
100 102 002
200 202 020
240 242 004
500 502 004
750 752 004
1000 1002 004
1100 1599 040
1600 2799 040
```

`input-b.txt`

```text
110 112 002
210 212 020
250 252 004
510 512 004
760 762 004
1010 1012 004
1200 1599 040
1250 1252 020
```

Set `ROM_IMAGE` to the full path of your cartridge file. Set `SCRIPT_DIR` to the `ghidra_scripts` folder installed from the WonderSwan ZIP.

```sh
mkdir -p project
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" project PuyoLink \
  -import "$ROM_IMAGE" -noanalysis -loader WonderSwanLoader \
  -processor V30MZ:LE:16:default -cspec default -scriptPath "$SCRIPT_DIR" \
  -postScript WSLinkEmulate.java "$ROM_IMAGE" round 2800 100 input-a.txt input-b.txt - - auto auto
```

Open `round/A/shot_01700.png` and `round/B/shot_01700.png`. On each console, the left playfield is its own. The first loses and the second wins. The next round's level selection is visible in `round/A/shot_02000.png` and `round/B/shot_02000.png`. In `round/serial.tsv`, look for `RECEIVED` rows in both directions during the round. The consoles play from the scripts supplied above.

For a control, run only console A's input schedule in a new project and output folder. Keep both simulated consoles connected.

```sh
mkdir -p project-no-peer
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" project-no-peer PuyoLinkControl \
  -import "$ROM_IMAGE" -noanalysis -loader WonderSwanLoader \
  -processor V30MZ:LE:16:default -cspec default -scriptPath "$SCRIPT_DIR" \
  -postScript WSLinkEmulate.java "$ROM_IMAGE" no-peer 1600 100 input-a.txt - - - auto auto
```

Open `no-peer/A/shot_01500.png` and `no-peer/B/shot_01500.png`. A is still at mode selection and B is still at the title screen. In the control, `no-peer/serial.tsv` contained one received byte in each direction and no match started.

### WSSerialEndpointRun

Runs the current program as one console whose serial port is a raw byte stream over a TCP network
connection. Anything that speaks raw serial bytes can be the cable partner. The run is **not**
deterministic: when bytes arrive depends on the partner.

```
WSSerialEndpointRun.java <endpoint> <outdir> [frames=1500] [shotEvery=100] [input|-] [saves|-]
                         [model=auto|mono|color] [pacing=pull|wire] [timing=realtime|fast]
```

| Argument | Meaning |
|---|---|
| `endpoint` | `tcp:<host>:<port>` connects to a partner that is listening (retried for 60 seconds). `listen:[<host>:]<port>` waits up to 60 seconds for one partner to connect. Frames start once connected. |
| `outdir` | Output folder (created if missing). |
| `frames` | Frames to run. |
| `shotEvery` | Screenshot every N frames; `0` = none. |
| `input` | Button script; `-` = no buttons. |
| `saves` | Folder with save files to load first; `-` = none. |
| `model` | Console to emulate: `auto`, `mono` or `color`. |
| `pacing` | How received bytes are handed to the console. `pull` (default): no faster than one byte time apart, and a byte waits while the previous one is unread, so bursts on the network cause no overrun. `wire`: at line speed, so an unread byte causes an overrun as on a real cable. |
| `timing` | `realtime` (default) paces frames to wall-clock time, about 75.5 frames per second, for partners that run in real time. `fast` runs as fast as possible. |

The connection carries the raw data bytes (8 data bits, no parity, 1 stop bit on the real wire) and
no speed setting, so both ends must select the same speed. A byte is sent when its last bit would
have left the console. Bytes that arrive while the console's port is disabled are dropped.

Output files: `shot_NNNNN.png`, `final.png`, `ram.bin`, `saves/`, `summary.txt` (as for
`WSLinkEmulate`, plus the endpoint, pacing and timing) and `serial.tsv` with `TX` lines (result
`SENT`, or `CANCELLED` if the port was turned off while the byte was on the wire) and `RX` lines
(`RECEIVED`, `OVERRUN` or `DISABLED`).

For an unattended run, check `summary.txt`. Both frame counts must match the requested
count (for example, `frames=2800/2800`), and the summary must show `error=null`.
A script error can leave no summary while `analyzeHeadless` still exits with code zero.
Treat a missing summary or a `SCRIPT ERROR` in the log as a failed run.

Examples:

- **Two consoles in separate processes** (or on two computers): run one with `listen:4300` and the
  other with `tcp:<host>:4300`, where `<host>` is the first one's address.

  ```sh
  # first console
  "$GHIDRA_INSTALL_DIR/support/analyzeHeadless" proj myproject -process "$PROGRAM_NAME" -noanalysis -readOnly \
    -postScript WSSerialEndpointRun.java listen:4300 out/console-a 3000
  # second console, in another terminal
  "$GHIDRA_INSTALL_DIR/support/analyzeHeadless" proj2 myproject2 -process "$PROGRAM_NAME" -noanalysis -readOnly \
    -postScript WSSerialEndpointRun.java tcp:127.0.0.1:4300 out/console-b 3000
  ```

  Ghidra locks a project while a process has it open, so give each process its own project with
  the cartridge imported into it.
- **A real console**: with a USB serial adapter connected to the console's EXT port, a generic
  bridge such as `socat` can join the adapter and the network, for example
  `socat TCP-LISTEN:4300,reuseaddr /dev/ttyACM0,raw,echo=0,b9600`, with `tcp:127.0.0.1:4300` as the
  endpoint here. This has not yet been tested on hardware.
- **A program that reads and writes serial bytes on its standard input and output**:
  `socat TCP-LISTEN:4300,reuseaddr EXEC:<program>`, with `tcp:127.0.0.1:4300` as the endpoint.


#### Check Gunpey EX rankings with an offline server

Use Ghidra 12.1.3 with both [extension ZIPs](/guides/installation#installing-the-extension-zips) and the latest Swankit CLI archive from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases). Follow the [Swankit download and checksum steps](/guides/swankit-getting-started#get-the-version-you-need) before extracting it.

Use your own copy of the [Japanese cartridge](/titles/gunpey-ex) with SHA-1
`1eb729aa9ab0a7df6f8a3470a6fede59d7622d4a`. Use a new project and empty output and data directories. This example uses no save file. Run all three processes in the same isolated environment with loopback networking only.

Save this as `adapter.ini`. The account values belong to the local test. Both mappings point back to the same environment.

```ini
[pdc]
reception = 15
[ppp]
user = username
pass = password
[bpl_proxy]
enabled = 0
[socket_hack]
127.0.0.1:80 = 127.0.0.1:8080
127.0.0.1:5555 = 127.0.0.1:5556
[swankit]
profile = revival
probe = ignore
header = zero-then-len8
resolve_all = 127.0.0.1
```

Save this as `gunpey.keys`. Each line gives the first and last frame, inclusive, and a hexadecimal button mask.

```text
479 484 800
532 537 800
585 590 800
639 644 800
692 697 40
768 773 40
844 849 2
```

Start the server in one terminal. Let it print its two loopback addresses. Then start the relay in a separate terminal.

```sh
swankit wg-server --bind 127.0.0.1 --http-port 8080 --bpl-port 5556 --data ranking-data --wire ranking-wire
```

```sh
swankit link listen:127.0.0.1:4300 wondergate:adapter.ini --log ranking-relay.log
```

Set `ROM_IMAGE` to your cartridge path. Set `SCRIPT_DIR` to the installed WonderSwan extension's `ghidra_scripts` folder. Run the cartridge in a third terminal.

```sh
mkdir -p project
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" project GunpeyRanking \
  -import "$ROM_IMAGE" -noanalysis -loader WonderSwanLoader \
  -processor V30MZ:LE:16:default -cspec default -scriptPath "$SCRIPT_DIR" \
  -postScript WSSerialEndpointRun.java tcp:127.0.0.1:4300 ranking 1700 100 gunpey.keys - color pull realtime
```

The rotated portrait image at `ranking/final.png` should show **0001 out of 0001**. The ranking is for the local service. Count the records with `wc -l ranking-wire/wire.jsonl ranking-data/journal.jsonl`. A fresh run records one completed HTTP exchange and five course submissions.

To check persistence, restart the server with the same `--data ranking-data` and a new `--wire lookup-wire` directory. Run the lookup below with just the restarted server. It fetches the existing ranks without submitting another score. It connects to loopback. The Host header selects the game's bundled rules.

```sh
curl --noproxy '*' --http1.1 --fail \
  -H 'Host: gunpeyex.wgg.channel.or.jp' \
  --data-raw '*=000000&owner=++++++++++++++++&list=RANK|1|3' \
  http://127.0.0.1:8080/swan-ranking
```

The reply contains `course=1|3|01|0|0|01` and the course-3 score `00010060`. The journal still contains five entries. If the same lookup uses a server with an empty data directory, the course-3 position and entry count are both zero.

## Trace import

### WSImportTrace

Imports Mesen 2 execution evidence into the current program and applies the same rules the
analyzer uses (executed code, call entries, computed-jump targets, bank overlays), lets Ghidra
analyse the new code, and then runs the repair steps that depend on execution evidence: executed
code is restored, jumps into the bank windows are resolved, jump tables are re-checked, executed
code outside every function gets a function, and unexecuted fill is fenced off as data (see
[Analyzers](/guides/analyzers#banks-fill-and-function-boundaries)). See
[Traces and coverage](/guides/traces-and-coverage).

```
WSImportTrace.java <mesen-evidence-path> [<WSEmulate-dir> | -] [<report-file>]
```

| Argument | Meaning |
|---|---|
| `mesen-evidence-path` | A trace folder (`trace.tsv` + `coverage.tsv`), a lone `.tsv`'s folder, or a `.cdl` file. |
| `WSEmulate-dir` | Optional `WSEmulate` output folder; its `CS` values place code the trace did not cover. |
| `report-file` | Optional JSON-lines report of every decision. **Overwritten**, not appended. |

Use it without `-readOnly` so the result is saved, and with `-noanalysis`.

## Post-analysis scripts

These finish the work of the [repair analyzer](/guides/analyzers#wonderswan-execution-evidence-repair).
`WSMergeRoutines` and `WSJumpTableFinish` must run in **their own headless process after the
analysis process has finished and saved**: changes to function structure made inside the analysis
process are rolled back before the program is saved. Both are idempotent (running them twice is
harmless).

```sh
mkdir -p proj
# 1. import and analyse, writing a report (SetReport.java is a small pre-script of your own, below)
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" proj myproject -import "$ROM_IMAGE" -scriptPath <scripts-dir> -preScript SetReport.java evidence.jsonl

# 2. separate process: merges, then switch locking
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" proj myproject -process "$PROGRAM_NAME" -noanalysis \
  -postScript WSMergeRoutines.java evidence.jsonl \
  -postScript WSJumpTableFinish.java evidence.jsonl
```

A pre-script that sets the report file for a headless analysis can be as small as this:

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

Put it in a folder passed with `-scriptPath`. In the GUI, set the same option under
**Analysis → Auto Analyze... → WonderSwan Execution Evidence**.

### WSMergeRoutines

```
WSMergeRoutines.java [evidence.jsonl | -]
```

Merges routines that analysis split into pieces:

- **M1**: a function reached only by plain jumps from inside one other function, with every exit
  landing back in the two, is merged into it.
- **T1**: a function that ends in a call and whose next byte is another function's entry is merged
  with it (one routine split in two).

Real calls, computed branches, recursion and interrupt handlers prevent a merge. The evidence report
supplies the interrupt handlers; with `-` the script runs without that safeguard and prints a
warning. After merging, function bodies are trimmed again where they run into missing or invalid
instructions. Its decisions are appended to the report.

### WSJumpTableFinish

```
WSJumpTableFinish.java [evidence.jsonl | -]
```

Run after `WSMergeRoutines`. At switch statements the repair analyzer could not prove, it removes
guessed references that later analysis re-created and locks the switch to the targets execution
actually took (or leaves it as an opaque indirect jump if none were seen). It also re-locks
recovered switches, and splits functions that analysis glued together out of separate switch cases.

It then prepares function boundaries for the decompiler: unexecuted fill runs are fenced off as
data again, function bodies are trimmed where they run into missing or invalid instructions, an
executed entry that another function jumps into is split into its own function, a direct jump to a
separate executed function is shown as a tail call, and switch statements that were left unproven
are locked to the targets execution took. Switch settings that a split left pointing outside their
function are removed, because they can make the decompiler fail. Bytes, user-defined functions and
signatures are not changed. See [Analyzers](/guides/analyzers#banks-fill-and-function-boundaries).

It needs the evidence report for the switch locking; with `-` it skips that part and says so.

### WSSeedStatic

```
WSSeedStatic.java [evidence-output-file]
```

Looks in still-undefined ROM bytes for routines that are called directly from known code but were
never disassembled, and adds them when a strict trial decode proves them: every path must end in a
return or join existing code, nothing may jump into the middle of an instruction, and defined data
always wins. It also reserves bounded jump and call tables it can prove. It invents no execution
evidence. Code it adds is marked with the program property `WS_STATIC_UNEXECUTED`. The optional
argument writes its decisions to a **separate file and overwrites it**; do not use the analysis report as this output. Run it after analysis has saved. Its order relative to the merge and switch scripts has not been verified; it is an optional follow-up rather than part of the two-script sequence above.

## Graphics

### WSAssetExport

Runs the program in the emulator, then exports what is on screen.

```
WSAssetExport.java <outdir> [frames=300] [insns/frame=15000]
```

Writes `screen.png`, `tiles_2bpp.png`, `tiles_4bpp.png`, `layer_scr1.png`, `layer_scr2.png`,
`palettes.png`, `sprites.tsv` (index, position, tile, palette, flips, priority, window) and
`summary.txt`. The screen is rendered twice by independent paths and the two must match
(`screen_diff=0` in the summary).

### WSRomTiles

Renders tiles straight from the stored ROM image at a file offset; the bank does not need to be
mapped.

```
WSRomTiles.java <outdir> <offset-hex> [format=2bpp] [arrangement=plain] [bytes=4096] [cols=16] [scale=2]
```

| Argument | Values |
|---|---|
| `offset-hex` | ROM file offset in hex, with or without `0x`. |
| `format` | `2bpp`, `4bpp-planar`, `4bpp-packed` |
| `arrangement` | `plain` (8x8), `8x16`, `16x16row`, `16x16col`, or `WxH:row` / `WxH:col` with W and H counted in 8x8 tiles (for example `2x3:col`) |
| `bytes` | How many bytes to render. |
| `cols` | Cells per row in the output image. |
| `scale` | Pixel zoom. |

Writes `tiles.png` and `info.txt`.

## Test scripts

These are for checking an installation or for development; they do not change your program.

- **WSViewerSmoke**: checks that the asset viewer plugin loads, the decompressor registry works and
  ROM tiles render. Headless it stops at the point where a window would be needed and reports that
  as expected, then prints `PASS`.
- **WSTableFixtures** and **WSDirectFixtures**: build small synthetic programs in memory with the
  current program's language and check the static table and direct-call rules on them. Run them on
  any V30MZ program; they print `PASS checks=N` or stop with the failed check.
- **WSBankFixtures** and **WSFillFixtures**: the same kind of self-test for bank window placement,
  executed instruction boundaries, function boundaries and fill runs.
- **WSBankFixtures** prints `PASS checks=N`, **WSFillFixtures** `N checks PASS`; both stop with the
  failed check otherwise.
- **WSLinkTest**: checks the emulated serial cable on two consoles running small built-in test
  programs, not the cartridge's code: byte timing at both speeds, status and interrupt flags,
  full-duplex transfer, a receive interrupt waking a halted CPU, the line clock during DMA stalls,
  and that a single console still never receives. Run it on an imported WonderSwan program with an output file as its argument; it
  writes one `PASS` line per check group to that file and prints them.

## V30MZ scripts

### V30MZDecodeDiff

A differential test of the decoder: decodes the same bytes with two languages (normally
`x86:LE:16:Real Mode` and `V30MZ:LE:16:default`) and classifies every difference.

```
V30MZDecodeDiff.java <langA> <langB> <test-input> <out.jsonl> [hwundef] [all]
```

The `<test-input>` argument is `sweep` (every opcode and ModRM byte, behind every prefix), a file of hex instruction
lines, `dump:<dir>[,<dir>...]` (folders holding a `linear.bin` memory image and a `coverage.json`
block list), `csflow` (a self-test of `csval` handling) or `lengths` (the undefined-encoding length
test). A summary is printed and written to `<out>.summary.json`; the number of `UNEXPLAINED`
differences must be 0.

### V30MZDecompileDemo

```
V30MZDecompileDemo.java <dump-dir> <out.txt> <cs:ip>[,<cs:ip>...]
```

Loads `linear.bin` (the CPU's view of `4000:0000`-`F000:FFFF`) from `dump-dir` into a scratch
program, labels the I/O ports the given functions touch, decompiles those functions and writes the
listing and C output to `out.txt`. Useful to see the port model end to end without a full import.
