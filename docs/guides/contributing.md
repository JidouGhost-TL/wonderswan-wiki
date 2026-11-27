---
id: contributing
title: "Contributing"
sidebar_label: "Contributing"
slug: /guides/contributing
---

# Contributing

Contributions are welcome: bug reports, hardware findings, fixes and new features. This page covers
how to build and test, the licence, and the clean-room policy every contribution must follow.

## Repository layout

| Path | What |
|---|---|
| `v30mz/` | The V30MZ processor module: SLEIGH files in `data/languages/`, decode scripts in `ghidra_scripts/`. |
| `wonderswan/` | The platform module: Java sources in `src/main/java/jidoughost/wonderswan/`, unit tests in `src/test/`, scripts in `ghidra_scripts/`, trace-parser tests in `tests/`, the GUI test container in `gui-test/`. |
| `tools/` | `install.sh` (build and install) and `mesen2/` (trace recording for Mesen 2). |
| `docs/` | Instruction-set notes, the undefined-encoding analysis, and the list of sources with their licences. |

## Building

You need Ghidra 12.1.3 and JDK 21; see [Installation](/guides/installation#building-from-source).

```bash
read -r -p "Ghidra installation directory: " GHIDRA_INSTALL_DIR
export GHIDRA_INSTALL_DIR
./build.sh                 # both extension zips, into v30mz/dist and wonderswan/dist
./build.sh :v30mz:buildExtension     # one module
tools/install.sh           # Linux: build and install into your Ghidra user settings
```

`build.sh` passes its arguments to Ghidra's bundled Gradle as task names; with no arguments it runs
`buildExtension`.

## Tests

| Command | What it checks | Needs |
|---|---|---|
| `./build.sh check` | JUnit tests (asset decoding and viewer) and the cartridge peripheral tests (`mapperTest`: mapper and save detection, flash, RTC, the Pocket Challenge V2 chip, bank views, the noise generator, computed-edge tracking). | Ghidra |
| `wonderswan/tests/run.sh [sample-dir]` | The Mesen 2 trace, coverage and CDL parsers against synthetic fixtures (plus a real trace folder if given). Plain `javac`/`java`, no Ghidra. | JDK |
| `./build.sh :wonderswan:guiTest` | Headed GUI smoke test: creates a tool, imports a synthetic in-memory ROM, opens the asset viewer, WonderSwan Screen and WonderSwan Input, and checks every action and provider registers exactly once. | A display and the V30MZ extension installed |
| `WSTableFixtures`, `WSDirectFixtures`, `WSViewerSmoke` | Headless script self-tests (see [Scripts](/guides/scripts#test-scripts)). | An imported V30MZ program |

The GUI test is not part of `check`. The reproducible way to run it is the container in
`wonderswan/gui-test/` (JDK 21 and a virtual display; Ghidra is mounted read-only):

Follow the repository's [GUI test instructions](https://github.com/JidouGhost-TL/ghidra-wonderswan/tree/main/wonderswan/gui-test) for the container setup. Run the container as your own user so generated build files stay writable.

No test uses or needs a commercial ROM. Validation against real cartridges is done separately and
its inputs are not distributed.

## Adding a decompressor

The asset viewer's **Decompress Here** action runs codecs that implement the `WSCodec` interface
(an id, a description, and `decode(src, offset, available)` returning the decoded bytes and the
number of input bytes consumed). Register one at run time with `WSCodecRegistry.register(...)` or
ship it through Java's `ServiceLoader`. Only general, documented compression formats belong in this
repository; formats specific to one game belong in your own project.

## Guidelines

- **Evidence over guesses.** Analysis rules should act on proof (executed code, a complete decode,
  a bounded table) and report what they decline, rather than guess. New rules write their decisions
  to the evidence report.
- **No silent defaults.** Unknown or contradictory input is reported (import log, bookmark, report
  line), not replaced quietly.
- **Cite your sources.** Hardware behaviour in code comments should point to the document or test
  ROM it comes from; add new sources to `docs/SOURCES.md`.
- **No game data.** No ROMs, no extracted assets, no game-specific addresses or formats in the
  repository or its tests. Use synthetic test data.
- Every source file starts with an SPDX licence line.

## Licence

The project is licensed under either of

- the MIT License (`LICENSE-MIT`), or
- the Apache License, Version 2.0 (`LICENSE-APACHE`),

at your option.

Three V30MZ language files (`v30mz.slaspec`, `v30mz_insn.sinc` and `v30mz.cspec`) are derived from
Ghidra's x86 specification. The portions taken from Ghidra remain under the Apache License 2.0; see
`NOTICE`. Each file carries an SPDX identifier.

Unless you explicitly state otherwise, any contribution you intentionally submit for inclusion is
dual-licensed as above, without any additional terms or conditions.

## Clean-room policy

This extension is permissively licensed, so it must not contain code derived from GPL-licensed or
unlicensed emulators (such as Mesen 2) or other incompatible sources. Behaviour is implemented from
hardware documentation, datasheets, hardware test ROMs and measurements; GPL and unlicensed
emulators may be used only as behavioural references (running them and comparing results, for
example with the trace tools), never by copying or translating their code. When a document and an
emulator disagree, cite the hardware evidence that settles it. `docs/SOURCES.md` lists every source
with its licence and how it was used.
