---
id: processor
title: "Processor: the V30MZ language"
sidebar_label: "Processor (V30MZ)"
slug: /guides/processor
---

# Processor: the V30MZ language

The WonderSwan's CPU is the **NEC V30MZ**, a fast core that runs the Intel 8086 instruction set
plus the 80186 additions, in real mode only (16-bit registers, segmented addresses, a 20-bit /
1 MiB address bus). The **V30MZ** extension provides it to Ghidra as the language
**`V30MZ:LE:16:default`**.

It is a compact port of the 16-bit real-mode part of Ghidra's own x86 description, trimmed to what
the V30MZ executes and corrected where the chip behaves differently. Disassembly text matches
Ghidra's `x86:LE:16:Real Mode` closely, so listings can be compared line by line. The language knows
nothing about the WonderSwan itself; the memory map and ports come from the
[loader](/guides/getting-started#what-the-loader-sets-up).

## How it differs from Ghidra's x86 real mode

**Removed** (these bytes decode as no instruction): everything in the `0F` two-byte opcode map,
`ARPL` (`63`), the `FS`/`GS` prefixes (`64`/`65`), the operand- and address-size prefixes
(`66`/`67`), `INT1` (`F1`), x87 floating-point (`D8`-`DF`), and the newer VEX/EVEX/TSX encodings.
There is no `FS` or `GS` register. `F3 90` is just `NOP` (not `PAUSE`).

**Added or kept**: the full 80186 set (`PUSHA`/`POPA`, `BOUND`, `PUSH imm`, `IMUL imm`,
`INS`/`OUTS`, shifts by an immediate, `ENTER`/`LEAVE`) and the undocumented `SALC` (`D6`).

### Prefixes

Only these bytes are prefixes: the segment overrides `26` (ES), `2E` (CS), `36` (SS), `3E` (DS),
`LOCK` (`F0`) and the repeat prefixes `REPNE` (`F2`) and `REP`/`REPE` (`F3`).

- `LOCK` is accepted in front of any instruction and never faults. As in Ghidra's x86, `.LOCK` is
  only displayed on read-modify-write memory forms.
- Any number of prefixes is decoded.
- `F2`/`F3` are only repeat prefixes; there are no other meanings for them.
- When an interrupt arrives in the middle of a repeated string instruction, the CPU resumes at its
  first prefix. That is emulator behaviour; the decompiler does not need to know.

### Behaviour that follows the real chip

These follow hardware test results, which win where documents disagree:

- `PUSH SP` pushes the already-decremented `SP`; `POP SP` does not add 2 afterwards.
- Segment arithmetic wraps at 20 bits (1 MiB); offsets wrap inside their 64 KiB segment.
- `CALLF` through memory pushes the return address *before* reading the pointer.
- **Flags**: the V30MZ always writes the flags that the manuals call "undefined", and the
  language models the actual values (for example AF on additions and subtractions, OF on rotates
  by any count, the BCD instructions' full flag results).
- **`MUL` and the zero flag** differ between the mono chip and the colour chip; see `colorsoc` below.
- **Divide error**: `DIV`/`IDIV` by zero or with an out-of-range result, and `AAM 0`, raise
  interrupt 0 and leave `AX`/`DX` unchanged. In the decompiler this reads as a `divtrap()` call on
  the error path, not as a mess of clobbered registers. Two `IDIV` edge cases that trap on Intel
  parts do **not** trap on the V30MZ.
- `HLT` is shown as a `halt()` call that falls through: after an interrupt, execution continues
  at the next instruction.
- `BOUND` raises interrupt 5 on a signed range failure. `MOV CS, ...` does nothing.
- `PUSHF` stores bits 15-12 and bit 1 as 1 (the flags image is `F002h` with all flags clear).

One display difference from Ghidra's x86 is deliberate: for `8E` with a register operand, Ghidra x86
prints the operands the wrong way round (`MOV AX,ES` for `8E C0`); this language prints
`MOV ES,AX`, which is what the instruction does.

## The code segment: `csval`

Ghidra's x86 real-mode support works out `CS` from the address of the instruction, assuming code
segments start on 64 KiB boundaries (`F000`, `E000`, ...). WonderSwan games often run code with
other segment values, such as the illustrative segment `4400:xxxx`. Near jumps, near calls, `CS:` operands and `PUSH CS`
would then all be wrong.

The V30MZ language therefore tracks the real code segment in a **context register called
`csval`**:

- The loader sets `csval` at the reset vector. The execution-evidence analyzer sets it at every
  address it saw executing, with the `CS` value observed there.
- Ghidra carries `csval` along through fall-through, near jumps and near calls.
- A direct far jump or call (`JMPF`/`CALLF` with an immediate `segment:offset`) sets `csval` at
  the target.
- For targets of `RETF`, `IRET`, `INT` and indirect far transfers the segment cannot be known from
  the code alone, so the target keeps whatever `csval` was already set there.
- **An unset `csval` is 0.** If you disassemble code by hand somewhere new and the branches look
  wrong, set it: select the range, **right-click → Set Register Values...**, choose `csval` and
  enter the segment (for example `4400`).

**Illustrative address example (not taken from a game):** Ghidra always prints an address with a 64 KiB-aligned segment. A target at
`4400:0123` is therefore shown as `4000:4123`. Both mean the same linear address (`44123`); the
value is correct, only the way it is written differs.

## I/O ports: the `io` space

`IN`, `OUT`, `INS` and `OUTS` read and write a separate address space called **`io`** (256 bytes on
the WonderSwan). Because the ports are memory in Ghidra's eyes:

- `IN AL,0xa0` shows the port as an `io` address, so labels and references work. The loader labels
  every port, so the listing and decompiler show names like `KEYPAD` or `INT_STATUS`.
- The whole `io` space is volatile, so the decompiler keeps every port access.
- A word access to port `p` touches `p` and `p+1`. Labels are on individual ports, so a word
  access sometimes shows a generated name like `Io00c6` instead of a label.

## Context registers you can set

| Register | Default | Meaning |
|---|---|---|
| `csval` | 0 (set by the loader and analyzers) | The code segment assumed at an address. See above. |
| `colorsoc` | 0 | 1 = colour CPU behaviour. On the colour chip `MUL` sets the zero flag; on the mono chip it clears it. Nothing else differs. The evidence analyzer sets it on executed code of colour cartridges; you can set it per range with **Set Register Values**. For static analysis it only changes the zero flag after a `MUL`. |
| `hwundef` | 0 | 0 = strict: undefined opcodes decode as nothing, so disassembling data fails fast. 1 = hardware-faithful: undefined opcodes decode with the length and effect the real chip gives them (used by the emulator). |

Leave `hwundef` at 0 for normal analysis: real game code does not use the undefined forms, and
strict mode stops disassembly quickly when it wanders into data.

## Calling conventions

The compiler specification offers several conventions. The two you will meet most:

| Name | Use |
|---|---|
| `__wsasm` | The default. A register convention for hand-written assembly: arguments can be in any of `AX`, `BX`, `CX`, `DX`, `SI`, `DI`, `ES`, `BP`; result in `AX`. |
| `__lsic86` | Code from the LSI C-86 compiler: arguments in `AX`, `BX`, `CX`, `DX` then the stack; result in `AL`/`AX` (or `BX:AX` for 32-bit values); caller removes stack arguments. |

The [repair analyzer](/guides/analyzers#wonderswan-execution-evidence-repair) chooses between them
automatically (rules K1 and C1). The x86-style `__cdecl16near`, `__stdcall16near`,
`__cdecl16far`, `__stdcall16far` and `__regcall` are also available.

## Further reading

The repository has the [processor overview](https://github.com/JidouGhost-TL/ghidra-wonderswan/blob/main/v30mz/README.md),
[instruction-set notes](https://github.com/JidouGhost-TL/ghidra-wonderswan/blob/main/docs/V30MZ-SPEC-NOTES.md),
[undefined-encoding analysis](https://github.com/JidouGhost-TL/ghidra-wonderswan/blob/main/docs/V30MZ-UNDEFINED-ENCODINGS.md),
and [source list with licences](https://github.com/JidouGhost-TL/ghidra-wonderswan/blob/main/docs/SOURCES.md).
