---
id: faq
title: "Ghidra Extension FAQ"
sidebar_label: "Ghidra Extension FAQ"
slug: /guides/faq
---

# Ghidra Extension FAQ

:::info Not using Ghidra?
This FAQ covers the **Ghidra WonderSwan reverse-engineering extension**. If you want to apply a patch or mod a ROM/save without Ghidra, see [How to apply a patch](/guides/how-to-apply-a-patch), [Getting started with Swankit](/guides/swankit-getting-started), or the [Browser Workbench](/workbench).
:::

## Installing

**Ghidra says the extension is for a different version.**
The documented build targets Ghidra **12.1.3**. Either use that version, or [build from source](/guides/installation#building-from-source)
against your Ghidra (other versions are untested).

**The WonderSwan Cartridge format does not appear in the import dialog.**
- Check that **both** extensions are installed and ticked in **File → Install Extensions**, and
  that you restarted Ghidra afterwards.
- The file must be at least 64 KiB and its last 16 bytes must start with the byte `EA` (the
  footer's far jump). Headerless fragments, save files and compressed archives are not cartridge
  images. Unzip `.zip` files first.

**I installed a newer version but a script still behaves like the old one.**
Ghidra keeps compiled copies of scripts and the extension zips carry an old timestamp, so it may not
notice the change. Close Ghidra and empty `osgi/compiled-bundles` in your Ghidra user settings
directory (`tools/install.sh` does this for you). See [Installation](/guides/installation#after-upgrading-clear-the-script-cache).

**The V30MZ language fails to load or Ghidra tries to recompile it.**
Rebuild and reinstall the V30MZ zip for your Ghidra version. The build compiles the processor description and includes a ready `.sla`. Ghidra 12.1.3 can recompile a missing, incompatible or stale `.sla` when its language files are writable; a source file or included file newer than the compiled file makes it stale. Reinstalling a matching zip avoids relying on that recovery path.

## Importing and analysis

**Analysis takes longer than expected.**
That is the emulator run (1500 frames by default). Turn off *Run WSMachine* or lower *Frames* under
**Analysis → Auto Analyze... → WonderSwan Execution Evidence** for a faster, purely static import.
You can also run [`WSEmulate`](/guides/scripts#wsemulate) once and point *Evidence directory* at its output
to reuse the run.

**The analyzers did not run.**
They only run on programs imported with the **WonderSwan Cartridge** loader and the
**V30MZ:LE:16:default** language. If you imported with `x86:LE:16:Real Mode` or as a raw binary,
re-import.

**I see an error bookmark at the very first address of the program.**
That is where the analyzers report problems that are not tied to one address: the emulator stopping
with an error (the evidence before the error is still used), no evidence at all, or a repair rule
failing. Open **Window → Bookmarks** and look at the **WSEvidence** category for the message. The
analysis log (and the evidence report, if enabled) has the details.

**Branch targets look wrong, or code decodes as nonsense in one area.**
The code segment assumed there is probably wrong. Check the `csval` register value at the start of
the code (**right-click → Set Register Values...**; see [Processor](/guides/processor#the-code-segment-csval)).
An unset `csval` is 0. Clear the bad code, set `csval` to the right segment, and disassemble again.

**Addresses in the listing look shifted: the call says `4000:4123` but my code uses `4400:0123`.**
Both are the same memory location. Ghidra always prints addresses with a 64 KiB-aligned segment;
the instructions use the real segment internally. See [Processor](/guides/processor#the-code-segment-csval).

**Why is there no code in `ROM_xx` blocks, or in most `ROM0_BANK_xxxx` / `ROM1_BANK_xxxx` blocks?**
Those blocks are read-only *data views* of ROM banks, deliberately not executable so analysis does
not turn graphics or text into code. A `ROM0_BANK_xxxx` / `ROM1_BANK_xxxx` view becomes executable,
and gets code, only when the game is seen running that bank through that window, or when code
selects the bank with a constant just before jumping into the window. See
[Getting started](/guides/getting-started#rom-banks-and-overlays) and
[Analyzers](/guides/analyzers#rom-bank-views).

**A long run of `00` or `FF` bytes shows up as a data array, and a function ends just before it.**
That is intended. Long runs of one repeated byte that never executed are treated as fill, so
nonsense instructions decoded from padding do not glue routines together. The bookmark (category
`WSFillRun`) gives the byte and the run length. If the bytes really are code, more execution
evidence (a longer run or an imported trace) turns them back into code. See
[Analyzers](/guides/analyzers#fill-runs).

**A routine I know exists was not found.**
The emulator only plays the beginning of the game. Options, in rising order of effort:
1. Raise *Frames*, or run `WSEmulate` with your own [input script](/guides/emulator#input) and load it with
   *Evidence directory*.
2. Record a longer session in Mesen 2 and import it. See [Traces and coverage](/guides/traces-and-coverage).
3. Disassemble it by hand (press **D**), after checking `csval` there.

**Code that the game copies to RAM is missing.**
RAM is empty when the cartridge is imported, so there is nothing to disassemble there. The analyzer
bookmarks each place where code ran in RAM (*RAM code, no image yet*). Code that analysis decoded
in RAM or SRAM anyway is kept but marked `ram-code: unknown, no evidence`, because nothing shows
which bytes really ran there. To study such code, take a
RAM dump from the emulator (`ram.bin` or `ram_N.bin` from `WSEmulate`) and load it as a separate
program or memory block.

**A function is marked "does not return" but it clearly returns.**
The loader turns off Ghidra's *Non-Returning Functions - Discovered* analyzer for this reason, and
the repair analyzer clears the mark wherever execution saw a call return. If you turned the
analyzer back on, turn it off again. You can also clear the flag by hand in the function's
signature editor.

**The decompiler shows many `unaff_` registers or stack parameters.**
Check the function's calling convention. The repair analyzer sets `__wsasm` or `__lsic86`
automatically unless *Apply default calling convention (rule C1)* was turned off. See
[Processor](/guides/processor#calling-conventions).

**A merge or switch fix from `WSMergeRoutines` / `WSJumpTableFinish` was not kept.**
Run those scripts in a separate headless process, after the analysis process has saved the
program. Changes made inside the analysis process are rolled back. See
[Scripts](/guides/scripts#post-analysis-scripts).

## Emulator

**My colour game behaves strangely in the emulator.**
Check **Edit → Program Options → WonderSwan → Color**. A colour game whose footer flag is 0 is only
recognised as colour when the file name ends in `.wsc`. Rename the file and re-import, or run
`WSEmulate` with `model=color`.

**The emulator and Mesen 2 diverge after a while.**
By default the emulator counts instructions, not cycles, so its frames drift against real timing.
Try cycle-timed mode (`cyc=1`), match the headphone setting (`hp=`) and the blank cartridge EEPROM
fill (`eep=`) to what the other emulator uses, and use the same input script. See
[Emulator](/guides/emulator#environment-options).

**There is no sound.**
Sound output is not emulated. See [Emulator](/guides/emulator#limits).

**The game waits for a link cable partner, or nothing arrives on the serial port.**
A single console has no cable partner, so nothing is received. Run two consoles linked with
[`WSLinkEmulate`](/guides/scripts#wslinkemulate), or connect one console to another process or program with
[`WSSerialEndpointRun`](/guides/scripts#wsserialendpointrun). See
[Emulator](/guides/emulator#linking-consoles-the-serial-port).

**In the Debugger, the WonderSwan screen stays empty.**
Make sure **WonderSwan Concrete P-code Emulator** is selected under **Debugger → Configure
Emulator** before you choose *Emulate Program*. The screen refreshes whenever emulation stops; use
**Step Frame (VBlank)** to run a whole frame.

**Stepping back and forward in the Debugger gives different results.**
Re-running from a snapshot resets timers, pending interrupts and the EEPROM command state, so the
re-run can drift. This limitation concerns restoring an earlier Debugger position; timing and hardware limits still apply to uninterrupted runs. See
[Emulator](/guides/emulator#running-in-ghidras-debugger).

## Other

**Does the extension include any ROMs or game data?**
No. You need your own cartridge dumps. The tests use synthetic data generated in memory.

**Where do I report a bug?**
On the [repository's issue tracker](https://github.com/JidouGhost-TL/ghidra-wonderswan/issues). Include the Ghidra version, the extension version, the import
log, and the relevant lines of the evidence report if the problem is about an analysis decision.
Do not attach ROMs.
