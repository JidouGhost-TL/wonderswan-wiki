---
id: traces-and-coverage
title: "Traces and coverage"
sidebar_label: "Traces and coverage"
slug: /guides/traces-and-coverage
---

# Traces and coverage

The analyzers find code from what the built-in emulator executed (see [Analyzers](/guides/analyzers)). The
built-in emulator only plays the first moments of a game with a scripted input, and there is
hardware it does not model. To find more code, you can import **execution evidence recorded in
Mesen 2**, a multi-system emulator with WonderSwan support. The extension uses Mesen only
as an outside reference and as a source of recordings; no Mesen code is part of the extension.

## What a reference trace improves

Imported evidence feeds the same rules as the built-in emulator's evidence:

- **More code found**: every address Mesen executed becomes an instruction start, with the code
  segment observed there (rule E1).
- **More functions**: observed calls and interrupt entries become function entries (E2).
- **Better switch statements**: observed targets of indirect jumps are added (E3) and are used to
  check recovered jump tables (J1).
- **Bank-switched code**: code Mesen saw running in the ROM bank windows is disassembled in that
  bank's view (B2, B3).
- **Safer clean-up**: bytes Mesen executed are protected from the clean-up rules, such as treating
  long runs of one repeated byte as fill (see
  [Analyzers](/guides/analyzers#banks-fill-and-function-boundaries)). A run the analyzer had already
  classified as fill is turned back into code when imported evidence shows it executing.

A long play session recorded in Mesen can reach levels, menus and events the scripted 1500-frame
run never sees, which is where the gain is largest.

## Supported formats

The extension reads three kinds of file. The tested Mesen version is **Mesen 2 at commit
`b9fa69d`**.

| File | What it holds |
|---|---|
| `trace.tsv` | One line per executed instruction for the first N steps: step number, `CS`, `IP`, all registers, flags and (optionally) the bank registers `C0`-`C3`. Tab-separated. |
| `coverage.tsv` | One line per executed address over the whole run: linear address, visit count, the sets of `DS` and `ES` values seen, and (optionally) the bank register values. No header line. |
| `*.cdl` | Mesen's code/data log (`CDLv2`): one flag byte per ROM byte marking code, data, jump targets and subroutine entries, plus a CRC32 of the ROM. |

`trace.tsv` and `coverage.tsv` are written by the trace script shipped with the extension
(below). The `.cdl` comes either from that script or from Mesen's own debugger.

The parsers are lenient: malformed lines are skipped and counted, not fatal. Older logs without the
bank columns are accepted.

## Recording a trace

The repository's `tools/mesen2/` folder contains a Lua script for Mesen 2 (`trace.lua`) and a Docker
recipe that builds the supported Mesen revision.

### Headless, with Docker

```sh
tools/mesen2/run-trace.sh "$ROM_IMAGE" out/game-trace [frames=1500] [trace_n=20000] [shot_every=100]
```

The Docker image is built the first time. The script plays the same scripted Start/A input as the
built-in emulator, so the two runs are comparable, and writes `trace.tsv`, `coverage.tsv`,
`trace.cdl`, a RAM dump, screenshots and `summary.txt` into the output folder.

### Long exploratory runs

To explore more code, `trace.lua` can play a long, reproducible, pseudo-random input:

```sh
MESEN_INPUT_MODE=long MESEN_SEED=12345 \
  tools/mesen2/run-trace.sh "$ROM_IMAGE" out/game-long 20000 20000 1000
```

It presses Start, A, B and the pads in short random segments, plus a regular Start/A pulse to get
through menus. The same seed reproduces the same run byte for byte; the seed is recorded in
`summary.txt`.

### In the Mesen window

1. Set `MESEN_OUT` (and optionally `MESEN_FRAMES`, `MESEN_TRACE_N`, `MESEN_SHOT_EVERY`,
   `MESEN_INPUT_MODE`, `MESEN_SEED`) in the environment Mesen starts in.
2. Load the cartridge, reset the console, open **Debug → Script Window**, allow file access in its
   options, open `trace.lua` and run it.

To record a **code/data log of your own play**, simply play with Mesen's debugger open
(**Debug → Debugger**). Mesen saves a `.cdl` file next to its debugger files when you exit. Such a
log imports the same way.

## Importing

### During analysis

Set **Analysis Options → WonderSwan Execution Evidence → Mesen trace directory or CDL file** to one
of:

- a trace folder (with `trace.tsv` and `coverage.tsv`; a `.cdl` in the folder is also used when
  there is exactly one),
- the folder of a lone `.tsv` file, or
- a `.cdl` file.

The Mesen evidence is **merged** with the built-in emulator's evidence when *Run WSMachine* is also
on (where they disagree on `CS`, Mesen wins), or used **on its own** when *Run WSMachine* is off.
If the path is wrong, a warning is logged and the built-in evidence is used alone.

### Into an already analysed program (headless)

```sh
"$GHIDRA_INSTALL_DIR/support/analyzeHeadless" <project-dir> <project-name> \
    -process "$PROGRAM_NAME" -noanalysis \
    -postScript WSImportTrace.java <mesen-evidence-path> [<WSEmulate-dir> | -] [<report-file>]
```

See [`WSImportTrace`](/guides/scripts#wsimporttrace). The optional `WSEmulate` folder supplies code-segment
values for addresses the trace's per-instruction part did not cover. After Ghidra has analysed the
new code, the script also runs the repair steps that depend on execution evidence (restoring
executed code, resolving jumps into the bank windows, jump tables, functions for executed code and
fill runs), so you do not need to re-run the repair analyzer. The report file is
**overwritten**, so do not point it at your analysis report.

## How addresses are mapped

A coverage or CDL file records *where* code ran, but not always *with which code segment*. The
extension works it out in this order:

1. the `CS` recorded in `trace.tsv`,
2. the `CS` recorded by the built-in emulator (live run, `WSEmulate` folder, or the script's
   fallback argument),
3. otherwise a guess from the 64 KiB bank the address is in.

Safety rules, so imported evidence never invents code:

- Code in the fixed ROM area is used only when it ran with the power-on bank setting; code in
  the bank windows only with the banks actually observed.
- Code in cartridge SRAM is reported but not imported (Ghidra has no bytes for it).
- From a `.cdl`, only **jump targets** and **subroutine entries** are used as starting points. Plain
  "code" bytes include instruction operands and would start disassembly in the middle of an
  instruction; they only count as proof that those bytes executed. When a trace or coverage file is
  present too, a CDL entry in the fixed ROM area must also have been executed under the power-on
  mapping.
- A `.cdl` records ROM bytes, not which bank window they ran through. Jump targets and subroutine
  entries in a bank are used in that bank's window view once other evidence has made the view
  executable. A bank the log shows executing that nothing else places gets a view in the first
  window, bookmarked (category `WSBankEvidence`) as an analysis placement, not an observed one.
- If the CDL's ROM checksum does not match the imported ROM, a warning says so (check that you
  recorded the same ROM revision).

Lines in the evidence report from imported data carry `"src":"mesen"` (or `"mixed"`), and lines with
rule `mesen` summarise what the import contributed and what was skipped and why.

## Checking coverage yourself

`WSEmulate` writes `coverage.json` (every executed address, its ROM offset, `CS` and the `DS`/`ES`/`SS`
values seen) and the trace script writes `coverage.tsv`. Comparing the two shows where the built-in
emulator and Mesen diverge for a given cartridge. Use the same input script and an *insns/frame*
of (Mesen instruction count ÷ frames) for a fair comparison.

A linked run with [`WSLinkEmulate`](/guides/scripts#wslinkemulate) writes a `coverage.tsv` per console in a
different format: ranges of ROM file offsets that console executed, each with the frame in which it
first ran. Despite the shared name it is not the Mesen format above, so do not import it as a
trace; it is a record for your own comparison.
