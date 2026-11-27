---
id: analyzers
title: "Analyzers"
sidebar_label: "Analyzers"
slug: /guides/analyzers
---

# Analyzers

The extension adds four analyzers to Ghidra's auto-analysis (`WSSwitchOrderAnalyzer` and `WSDecompilerSwitchAnalyzer` landed after v0.1.0 on `main`). All are **on by default** and can
also be run on demand with **Analysis → One Shot**. You find their options under
**Analysis → Auto Analyze...** (or **Edit → Program Options → Analyzers**).

| Analyzer | Runs | In one sentence |
|---|---|---|
| **WonderSwan Execution Evidence** | early, before Ghidra's block analysis | Runs the cartridge in the emulator and starts disassembly wherever code actually ran. |
| **WonderSwan Switch Order** (`WSSwitchOrderAnalyzer`, post-v0.1.0 `main`) | just before switch analysis | Applies rule `J1u` to proven unguarded byte-index or masked jump tables before decompiler switch analysis can over-read handler bytes. |
| **WonderSwan Decompiler Switch Analysis** (`WSDecompilerSwitchAnalyzer`, post-v0.1.0 `main`) | switch analysis | Replaces stock **Decompiler Switch Analysis** on V30MZ programs (rule `SW1`) so switch recovery runs in deterministic entry-point order, independent of hash order and thread timing. |
| **WonderSwan Execution Evidence (repair)** | late, after Ghidra's own analyzers | Checks the results against the same evidence and fixes or extends them. |

## Why "execution evidence"?

Static analysis follows calls and jumps from the entry point. WonderSwan games defeat it in several
ways: code is reached through jump tables and function pointers, code runs from switchable ROM bank
windows, and the code segment often is not aligned the way Ghidra's x86 support assumes. Running
the game and recording what executed gives *proof* that an address is the start of an instruction,
which segment registers it ran with, and where each indirect jump went. The analyzers treat that
proof as more reliable than guesses, and every decision they make can be written to a report file.

Each decision is tagged with a short **rule code** (for example `E1`, `J1`). You will see these in
option names, bookmarks and the report; the tables below explain what each one means.

## WonderSwan Execution Evidence

Applies to programs imported with the WonderSwan Cartridge loader using the V30MZ language.

### Options

| Option | Default | What it does |
|---|---|---|
| **Run WSMachine** | on | Run the built-in emulator during analysis to collect evidence. |
| **Frames** | 1500 | How many video frames to emulate (roughly 20 seconds at the usual display rate; instruction-count timing may drift). The input is scripted: Start and A pressed briefly at regular intervals from frame 100. |
| **Instructions per frame** | 15000 | How many CPU instructions make up one frame. This is an instruction budget, not a hardware clock rate. |
| **Evidence directory (WSEmulate output; overrides running)** | empty | Instead of running the emulator, load `coverage.json` and `edges.tsv` from a folder written by the [`WSEmulate`](/guides/scripts#wsemulate) script. Use this to reuse a long or customised run. |
| **Evidence report file (JSON lines; empty = none)** | empty | Write one JSON line per decision to this file. The first analyzer overwrites it; the repair analyzer and the merge/switch scripts append to it. |
| **Classify decode artefacts (rule A1)** | on | Clear disassembly that was never executed and runs into an invalid instruction (bytes are kept, a bookmark explains why). |
| **Code seed file (TSV, rule S1; empty = none)** | empty | Extra starting points from a tab-separated file you provide (see below). |
| **Mesen trace directory or CDL file (empty = none)** | empty | Merge a trace or code/data log recorded in the Mesen 2 emulator. See [Traces and coverage](/guides/traces-and-coverage). |

The analyzer defaults to **15,000 instructions per frame**; the standalone `WSEmulate` script
defaults to **40,000**. They are separate instruction-budget settings, not two estimates of a
hardware frame. A run reused through *Evidence directory* keeps the timing and input it was
recorded with. For a comparison, set the same budget explicitly, usually from the reference
instruction count divided by its frame count. In `WSEmulate`'s optional `cyc=1` mode, hardware
cycles determine frames and this instruction budget is ignored.

### What it finds

| Rule | What it does |
|---|---|
| C0 | Before any disassembly, ROM bytes that are not yet code get a default code segment: the 64 KiB-aligned segment of their block (for example `5000` for bytes in `5000:0000`-`5000:FFFF`). Code found later then resolves near jumps and calls in a plausible segment instead of segment 0. It is only a default: existing instructions and segment values observed in execution win. The loader applies it at import and both analyzers apply it again at their start. RAM and the `ROM_xx` data views get none. |
| E0b | When an interrupt occurs just after a computed jump or call, its target is recorded after the matching interrupt return, in the original context. The interrupt handler is not mistaken for that target. |
| E1 | Every executed address is an instruction start; it is disassembled with the code segment (`CS`) observed there. |
| E1A | Executed instruction alignment takes precedence over a speculative overlapping decode. Conflicting executed alignments or user-protected code are reported and kept. |
| E2 | Every call and interrupt target that was observed becomes a function entry. |
| E3 | Every target an indirect (computed) jump was seen to take gets a reference, and the jump gets a jump-table override listing them. |
| D1 | A function entry where only one non-zero `DS` (data segment) or `SS` value was seen gets that value as its assumed register value. |
| B2 | Code that ran in the ROM bank windows (`2000:0000`, `3000:0000`) is disassembled in that bank's view (`ROM0_BANK_xxxx`, `ROM1_BANK_xxxx`), which is made executable. |
| B2R | The evidence analyzer creates data views of every bank in both windows. A constant bank write can prove placement in a view. A function whose bank remains unknown is kept as an unresolved placeholder, with navigation candidates. |
| B3 | A direct call or jump into a bank window is resolved to one bank's view when its target only ever ran under that bank, or when the code just before it selects the bank with a constant (writes a fixed value to the bank port with no other path joining in between). An automatic function that analysis had created at the empty window address instead is removed and bookmarked (category `WSBankEvidence`) with the resolved target. |
| H1 | Code that ran in work RAM is **not** disassembled (at import time RAM is empty; the game copies code there at run time). Each such run is bookmarked *RAM code, no image yet*. |
| S1 | Entries from the code seed file: rows of class `function` (or `code-strong` with start kind `prologue` / `after-terminator`) become functions; `code-strong`, `executed*` and `code` rows become instruction starts. Other classes, and rows that would conflict with existing code, are reported but not applied. |
| A1 | See the *Classify decode artefacts* option above. |

Executed instruction starts also outrank guesses: when a guessed decode overlaps an instruction
that actually ran, the guess is cleared (bookmark *Speculative decode cleared; executed instruction
begins at ...*) and the executed instruction is disassembled. Guessed indirect-jump targets that point
into the middle of an executed instruction are removed.

If the emulator stops with an error part-way through, the evidence gathered before the error is
kept, the last few instructions that led into the error are dropped, and an error bookmark records
what happened. If there is no evidence at all (for example the evidence directory cannot be read),
no instructions are added from execution evidence and an error bookmark says so.

The code seed file is tab-separated, one seed per line, with the columns
`address class method start start_kind ...` (blank lines and lines starting with `#` are skipped).
`address` and `start` are Ghidra addresses in segment:offset form such as `4000:1234`; a function
seed is placed at `start` (or at `address` when `start` is `-`). The `method` column is free text
for your own notes. Each seed's outcome is written to the report.

### When to turn it off or change it

- **Turn off *Run WSMachine*** for a fast, purely static import, or if the emulator cannot run the
  cartridge. The repair analyzer then only sets calling conventions.
- **Raise *Frames*** to reach code that runs later; analysis takes correspondingly longer.
- **Use *Evidence directory*** when you have already run `WSEmulate` with a custom input script,
  saves or environment, or want to re-analyse without paying for the emulator run again.
- **Leave *Instructions per frame* alone** unless you are matching a reference run; it changes how
  much code runs per frame, not the accuracy of the CPU.

## WonderSwan Execution Evidence (repair)

Runs after Ghidra's own analyzers and reuses the evidence from the first analyzer (it does not
run the emulator again).

### Options

| Option | Default | What it does |
|---|---|---|
| **Recover jump tables (rule J1)** | on | Find tables of jump/call targets indexed by a register (switch statements), work out their size, and check them against the observed targets. |
| **Follow code-pointer variables (rules F1-F4)** | on | Find code reached through function-pointer variables, setter functions, the interrupt vector table and pushed return addresses. |
| **Classify unreferenced code after terminators (rules G1/U1)** | on | Disassemble provably valid code that nothing references: dead branches inside a function, and whole unreferenced functions. |
| **Apply default calling convention (rule C1)** | on | Give functions without a user-set signature a register-based calling convention suitable for this code. |

### What it does

**Repairs**

| Rule | What it does |
|---|---|
| N1 | Clears a "does not return" mark on a function when execution shows a call to it returning, and restores the code after the call. |
| E1R | Re-disassembles executed code that later analysis removed. |
| H2 | Code that analysis decoded in RAM or cartridge SRAM (below `2000:0000`) has no captured image of what ran there, so it is an unresolved hypothesis, not a mistake: it is kept, bookmarked `ram-code: unknown, no evidence` (category `ram-code`), its functions get the same tag, and the clean-up rules leave it alone instead of clearing or removing it. |
| P1 | Removes "phantom" functions whose entry point has no bytes (for example in an empty bank window), and bookmarks the references that created them. |
| E5 | Executed code that ended up outside any function is grouped and given functions. |
| D2 | A near branch that appears to land in another segment is always a mis-decode (a near branch cannot change `CS`); unexecuted ones are re-disassembled with the right segment. |
| A1 | Clears unexecuted runs that end in an invalid instruction (bytes are kept). |
| Z1 | Long runs of one repeated byte that were never executed are turned into data. Execution can reopen them as code; user-defined code is protected. See [Banks, fill and function boundaries](#banks-fill-and-function-boundaries). |
| A2 | Function bodies stop at missing or invalid instructions; independently executed pieces beyond a gap become separate functions. User-defined bodies are kept. |
| B3t | During the final clean-up, a far jump with a proven bank becomes a tail transfer to a decoded function in that bank's view. |
| J1v | During the final clean-up, stale switch overrides whose site or function no longer matches the listing are removed before switches are locked again. |

**Recovering more code**

| Rule | What it does |
|---|---|
| J1 (and J1f to J1t) | Jump and call tables addressed through `CS`: finds the table base and index bound, stops at code, other tables, defined data or the end of the ROM, and checks that every observed target is included. Sites it cannot prove are quarantined: guessed references are removed rather than left wrong. Code that was decoded only from such guesses is cleared (never executed code, code still referenced and RAM code are kept), and an automatic function whose whole body was in that code is removed with it; functions you defined or imported stay. |
| J1u *(post-v0.1.0 `main`)* | Run by `WSSwitchOrderAnalyzer` just before switch analysis: applies `J1` to an unguarded byte-index or `AND`-masked `JMP` table as soon as it is decoded, preventing stock switch recovery from reading past the table into handler bytes. |
| SW1 *(post-v0.1.0 `main`)* | Run by `WSDecompilerSwitchAnalyzer`: replaces stock **Decompiler Switch Analysis** on V30MZ programs by collecting functions in entry-point order (`TreeMap`), decompiling read-only in fixed chunks (`CHUNK=32`), and applying results in entry-point order so switch recovery is deterministic across runs. |
| J1y, J1z, J1w *(post-v0.1.0 `main`)* | `J1y` resolves table slots and observed targets in the site's own address space (e.g. a bank overlay, never the empty window); `J1z` lets a `CALL` table publish its proven non-conflicting slots while leaving a conflicted slot unresolved and bookmarked; `J1w` turns proven `CS`-relative table slots into word data (vetoed by executed bytes, explicit functions, exterior flows, or a straddling instruction). |
| CT1a–g *(post-v0.1.0 `main`)* | Extended `CS`-relative call/jump table recovery: `CT1a` far call tables (`CALLF CS:[...]`); `CT1b` two-register `CS` operands `[BX\|BP + SI\|DI (+d)]` with one proven constant register; `CT1c` observed-span recovery up to the farthest observed target; `CT1d` skips up to 3 consecutive `0xFFFF`/`FFFF:FFFF` slots (4+ consecutive `0xFFFF` slots stop as erased fill); `CT1e` placeholder slots aiming at the table's own target end; `CT1f` unbounded tables with 64 plausible slots scan up to 256 if they hit a strong stop; `CT1g` strided far-pointer records (index scale > 4 bytes). |
| IT1a–c *(post-v0.1.0 `main`)* | General interrupt inline-table dispatch (`WSInlineTables`, generalizing `J3`): `IT1a` handles any immediate `INT nn` with a uniquely bound inline-table handler; `IT1b` supersedes unplayed speculative fall-through instructions straddling proven inline words; `IT1c` iterates up to 8 passes for nested inline dispatch sites. |
| F1–F4 | Code-pointer variables: a pair of words holding a far pointer (or a single word for a near pointer) that the code jumps or calls through; constants stored into them become code; "setter" functions whose arguments are stored into such variables have their call-site constants followed; segment:offset values pushed before a far return become code. |
| F2v, F6, F3s, CT3 *(post-v0.1.0 `main`)* | Extended code-pointer recovery: `F2v` proves interrupt-vector stores (`0000:0000–03FF`) only when `DS` is proven `0000` and the vector is hardware- or `INT`-used; `F6` recovers register-relative far code-pointer fields (non-`BP`, non-`CS`) dispatched via `PUSH`/`RETF` or `CALLF`/`JMPF [field]`; `F3s` generalizes setter functions to stack-spilled `[BP-n]` array setters writing into `F6` fields; `CT3` recovers strided RAM-pointed far-pointer record tables dispatched via `ES:[DI+off]` or `DS:[SI+off]`. |
| G1 | Dead code: bytes after an unconditional jump inside a function that decode cleanly and rejoin that function. Disassembled, no new function. |
| U1 (incl. U1a, U1c *(post-v0.1.0 `main`)*) | Unreferenced functions: bytes after a return, jump or a run of fill bytes that decode into a complete, well-formed routine with enough supporting evidence. Tagged `WS_UNREFERENCED`; weaker candidates are only reported. `U1a` allows calls to targets kept code already calls; `U1c` skips bytes that existing code reads as data so data tables after terminators are not mis-decoded as functions. |

J1 and F1-F4 repeat until neither finds anything new; G1/U1 run once those are stable; the whole
cycle repeats until nothing changes.

**Making the decompiler output better**

| Rule | What it does |
|---|---|
| D0 | If one `DS` (or `SS`) value dominates the executed code, it replaces the loader's default of 0 across the ROM. |
| D3 | Sets the `CS` register value over every block so `MOV reg,CS` and `PUSH CS` decompile as constants. |
| K1 | Detects code compiled with the LSI C-86 compiler from its function prologues. |
| C1 | Sets the calling convention: `__lsic86` if K1 found LSI C-86 code, otherwise `__wsasm` (a register convention for hand-written assembly). Functions with a signature you or an importer set are left alone. |
| R1b | Infers register and flag return values only when callers consume them and all returning callee paths supply them. Saved/restored or unproved values veto a result; user signatures are kept. |
| V1 | RAM flags written by an interrupt handler and polled in a waiting loop are moved into a tiny volatile block, so the loop decompiles as a loop instead of being optimised away. |

### Failures are reported, not hidden

Each rule runs on its own. If one fails, the error goes to the analysis log, an error bookmark is
placed at the program's first address, an `ERROR` line is written to the report, and the remaining
rules still run. The final summary line ends with `RULES FAILED: [...]`.

If the first analyzer produced no evidence (it was turned off, or failed), this analyzer only runs
rules K1/C1 (the calling convention).

### When to turn options off

- **Jump tables / code pointers / unreferenced code**: turn off if you want to see only what
  execution and Ghidra's own analysis found, for example to compare results or to investigate a
  wrong decision.
- **Calling convention**: turn off if you are applying your own conventions in bulk.

## Banks, fill and function boundaries

These rules keep the listing and the decompiler from following code that is not really there.

### ROM bank views

[Try a banked call](/guides/getting-started#try-a-banked-call) to compare a saved bank-qualified call
with the raw window reference. The synthetic exercise also gives you the file offsets and
expected decompiler output to check.

The CPU sees two switchable 64 KiB windows at `2000:0000` and `3000:0000`; which ROM bank appears in
them depends on bank ports the game writes at run time. The execution-evidence analyzer (B2/B2R), after import, adds a **view of every
ROM bank in both windows** (`ROM0_BANK_xxxx` at `2000:0000`, `ROM1_BANK_xxxx` at `3000:0000`, where
`xxxx` is the bank number). The views start out as data: they are not executable, so Ghidra's own
analyzers do not decode graphics or text in them. A view becomes executable only when

- execution shows code running in that bank through that window (rule B2), or
- a direct call or jump into the window is preceded by a proven constant bank selection (rules B2R/B3).

The window blocks themselves (`ROM0_WINDOW`, `ROM1_WINDOW`) stay empty, because their contents depend
on run time. A code/data log from Mesen marks ROM bytes, not which window they ran through; executed
banks that no other evidence places get a view in the first window, bookmarked (category
`WSBankEvidence`) as an analysis placement rather than an observed one.

### Fill runs

ROMs contain long runs of one repeated byte: padding between routines and at the end of banks.
Decoded as code they produce long chains of nonsense instructions that pull functions together. A run
of at least 64 identical `00` or `FF` bytes, or at least 256 of any other identical byte, in an
executable block is treated as **data** when analysis reached it but no byte of it was executed and
no function you defined or imported covers it:

- its instructions are cleared and it becomes a byte array, bookmarked *Unexecuted fill byte xx, N
  bytes; speculative flow stopped* (category `WSFillRun`);
- an instruction that would fall through into it, or a direct jump into it, is marked so flow stops
  there; guessed indirect-jump targets into it are removed;
- a function that starts in it is removed, and a function that runs into it ends before it.

An instruction that ends inside the run is kept whole. If later evidence (a longer run or an imported
trace) shows the bytes executing, the classification is undone and the code is disassembled again.

### Function boundaries

For automatic functions that contain executed code, the body is cut where it runs into missing or
invalid instructions; analysis never joins two pieces of code across undecodable bytes (bookmark
category `WSFunctionBoundary`). In very large functions, growth also stops after 256 bytes in a row
without execution evidence. Executed code left on the far side of such a cut gets its own function.
This runs in the repair analyzer and again after [`WSMergeRoutines`](/guides/scripts#wsmergeroutines).

[`WSJumpTableFinish`](/guides/scripts#wsjumptablefinish) then prepares the functions for the decompiler
(bookmark category `WSDecompilerBoundary`): an executed address that another function jumps into is
split into its own function, a direct jump to a separate executed function is shown as a tail call,
and a switch statement that remained unproven is locked to the targets execution took, or treated as
an opaque jump when none were seen. Functions and signatures you defined are not changed.

## If switch analysis stalls

If auto-analysis stalls at **Decompiler Switch Analysis**, retry on a scratch copy of the program with your existing evidence. In **Analysis → Auto Analyze...**, clear **Decompiler Switch Analysis**. Keep **Recover jump tables (rule J1)** enabled under **WonderSwan Execution Evidence (repair)**.

The saved switch can still list only some destinations. Compare the copy’s listing and references with the original evidence, and leave selector values without matching evidence unresolved. [Record observed destinations with bookmarks](/guides/getting-started#record-an-observed-indirect-branch).

Clearing **Recover jump tables (rule J1)** as well can remove previously listed switch targets or leave extra references to other ROM banks at the same CPU address. Check which bank was active before relying on a destination reference.

## The evidence report

Set *Evidence report file* to a path, for example `evidence.jsonl`. Each line is one JSON object
with a `rule` field and details of the decision (address, outcome, reason). The first analyzer
overwrites the file, the repair analyzer appends to it and closes with a `phase2` summary line, and the
post-analysis scripts [`WSMergeRoutines`](/guides/scripts#wsmergeroutines) and
[`WSJumpTableFinish`](/guides/scripts#wsjumptablefinish) read it and append their own lines.
[`WSImportTrace`](/guides/scripts#wsimporttrace) overwrites its report file and
[`WSSeedStatic`](/guides/scripts#wsseedstatic) writes its own file, so copy a report before rerunning a step
that overwrites it if a later script still needs it. Lines from an imported Mesen trace carry
`"src":"mesen"`.

It is the best place to look when you want to know *why* the extension created (or refused to
create) something at an address.
