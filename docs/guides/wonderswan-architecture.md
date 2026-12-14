---
id: wonderswan-architecture
title: "WonderSwan architecture for modders"
sidebar_label: "WonderSwan architecture"
slug: /guides/wonderswan-architecture
---

# WonderSwan architecture for modders

## Overview

Modding a WonderSwan or WonderSwan Color cartridge means working across two views of the same bytes: the flat `.ws` or `.wsc` file on disk, and the segmented 20-bit address space the hardware exposes at runtime. Six architectural rules govern almost every reverse-engineering and patching decision—from translating a Ghidra pointer to a file offset, to editing tiles, saves, and code without breaking boot checks.

This page explains those six mental models so you know why WonderSwan ROMs, graphics, saves, and Swankit asset maps behave the way they do.

---

## NEC V30MZ CPU and segmented addressing

The WonderSwan runs a **NEC V30MZ**, a 16-bit real-mode processor compatible with the Intel 8086 and 80186 instruction sets. It has no protected mode, no 32-bit registers, and no `FS` or `GS` segments.

Every memory reference combines a 16-bit **segment** and a 16-bit **offset** into a 20-bit linear address (a 1 MiB address space):

```text
linear_address = ((segment × 16) + offset) mod 0x100000
```

Because segments step in 16-byte paragraphs rather than 64 KiB pages, many different `seg:off` pairs name the same physical byte. For example, `4400:0123` and `4000:4123` both resolve to linear address `0x44123`.

Two details matter constantly when reading disassembly or writing hooks:

- **Offsets wrap inside 64 KiB, and linear addresses wrap at 1 MiB.** Adding to an offset wraps modulo `0x10000` before segment addition; the final linear address wraps modulo `0x100000`.
- **Non-aligned code segments are common.** Games frequently run code with segments such as `4400` rather than `4000`, which affects near jumps, near calls, and `CS:`-relative reads. That is why the Ghidra V30MZ language tracks the real code segment in its `csval` context register.
- **I/O ports live in a separate 256-byte `io` space.** Instructions like `IN` and `OUT` talk to hardware registers (display, sound, keypad, DMA, and bank mappers) at ports `0x00`–`0xFF`, completely separate from RAM and ROM memory.

---

## Top-aligned 64 KiB ROM banking

The V30MZ can see only 1 MiB of address space at once, and the bottom 256 KiB is reserved for internal Work RAM (`00000`–`0FFFF`, 16 KiB on Mono or 64 KiB on Color), cartridge SRAM (`10000`–`1FFFF`), and two switchable 64 KiB ROM windows (`20000`–`2FFFF` and `30000`–`3FFFF`). The remaining 768 KiB (`40000`–`FFFFF`) forms a linear ROM window.

Cartridges are **top-aligned** in 64 KiB banks so the hardware reset vector at `F000:FFF0` always lands at the very end of the ROM:

```text
CPU linear space (1 MiB)                 Cartridge ROM (top-aligned)
┌──────────────────────┐ 0x00000         ┌────────────────────────┐
│ Internal Work RAM    │                 │ Lower banks (first_bank│
├──────────────────────┤ 0x10000         │ ... 0xF3)              │
│ Cartridge SRAM (C1)  │                 ├────────────────────────┤
├──────────────────────┤ 0x20000  ◄─ C2 ─┤ Any 64 KiB bank        │
│ Switchable ROM0      │                 ├────────────────────────┤
├──────────────────────┤ 0x30000  ◄─ C3 ─┤ Any 64 KiB bank        │
│ Switchable ROM1      │                 ├────────────────────────┤
├──────────────────────┤ 0x40000         │ Top 12 banks           │
│ Linear ROM window    │ ◄── C0 ────────►│ (0xF4 .. 0xFF at reset)│
│ (4000:0000–F000:FFFF)│ 0xFFFFF         │ Footer at F000:FFF0    │
└──────────────────────┘                 └────────────────────────┘
```

Three bank ports control what the CPU sees:

- **Port `0xC0`** selects the high address bits for the 768 KiB linear region `40000`–`FFFFF` (at reset, `0xFF` maps the top of the cartridge there).
- **Ports `0xC2` and `0xC3`** independently map any 64 KiB ROM bank into `20000`–`2FFFF` (`ROM0`) and `30000`–`3FFFF` (`ROM1`). The Bandai 2001 mapper uses 8-bit bank selectors; the Bandai 2003 mapper adds extended high-byte registers (`0xD3`/`0xD5`) for larger ROMs.

Because bank `0xFF` is always the **final** 64 KiB of the ROM, converting a bank number to a file offset depends on the ROM's total size. A 512 KiB ROM spans banks `0xF8`–`0xFF`, whereas a 4 MiB ROM spans `0xC0`–`0xFF`. If a ROM file is not a power of two in size, hardware pads it at the **start** (not the end) so the footer remains pinned to the top of the address space. Small ROMs mirror across unused upper bank numbers.

---

## PPU and display pipeline

The WonderSwan LCD is **224 × 144 pixels** and can be played either horizontally or rotated 90 degrees into vertical (**tate**) orientation—declared in the cartridge footer.

The Picture Processing Unit (PPU) composites three layers back-to-front over a background color: **Screen 1 (`BG1`)**, **Screen 2 (`BG2`)**, and **Sprites (`OAM`)**. Sprites have a priority bit that places them either behind or in front of `BG2`, and the hardware selects at most 32 sprites intersecting any single scanline before priority or window clipping.

Graphics data separates **tile geometry**, **tilemaps**, and **palettes**:

- **Tiles** are always 8 × 8 pixels. Monochrome hardware supports **2bpp** planar tiles (16 bytes per tile, 4 shades). Color hardware adds **4bpp planar** and **4bpp packed** tiles (32 bytes per tile, 16 colors; packed bytes hold two pixels with the left pixel in the high nibble).
- **Tilemaps** (`BG1` and `BG2`) are 32 × 32 grids of little-endian 16-bit words packing a 9-bit tile index, 4-bit palette number, color tile-bank bit, and horizontal/vertical flip bits.
- **Palettes** work differently by model. Color mode uses 16 palettes of 16 **RGB444** words (`0x0RGB`, 32 bytes per palette) stored in Color RAM (CRAM). Monochrome mode maps 4-entry palettes through hardware shade lookup tables (LUTs). Color index 0 is always transparent in 4bpp, and transparent for palettes 4–7 and 12–15 in 2bpp.

Because vertical games store tiles and maps in hardware scanline order (rotated sideways relative to how the player holds the console), editors rotate extracted PNGs 90 degrees counter-clockwise for editing (`--upright` in Swankit) and rotate them back clockwise on replacement.

---

## Save media and mirrored records

WonderSwan games store persistent data on one of three distinct media, and a file's byte size alone does not identify which one it is:

- **Cartridge SRAM (`.sram`):** Battery-backed RAM on the cartridge, mapped into CPU segment `1000:0000` (banked via port `0xC1`). Common dumps range from 8 KiB to 256 KiB. Keep in mind that footer save code `0x01` nominally declares 64 Kbit even though observed cartridges using it carry 256 Kbit chips, so never infer physical dump size solely from the footer declaration.
- **Cartridge EEPROM (`.eeprom`):** Serial nonvolatile memory on the cartridge (128, 1,024, or 2,048 bytes), accessed through I/O ports in 16-bit words.
- **Console internal EEPROM (`.ieep`):** Built-in memory inside the WonderSwan itself (128 bytes on Mono, 2,048 bytes on Color) holding owner profile data (name, birthday, counters) alongside a small program-data area that some games use instead of—or alongside—cartridge saves.

To survive power loss mid-write, many WonderSwan games store **two or three mirrored copies** of a save slot plus a **per-record checksum** (typically a 16-bit word sum or byte sum). Editing one copy without updating its mirrors and checksums causes the game to reject the edited slot or silently overwrite it from a backup copy on boot.

---

## The 16-byte cartridge footer

Every WonderSwan ROM ends with a **16-byte hardware footer** at `ROM_SIZE - 0x10` through `ROM_SIZE - 1` (CPU `F000:FFF0`–`F000:FFFF`):

- **Reset vector (bytes `0x00`–`0x04`):** Always begins with `0xEA` (far jump `JMPF`) followed by the little-endian 16-bit offset and 16-bit segment where execution starts at power-on.
- **Cartridge metadata (bytes `0x05`–`0x0D`):** Maintenance byte, publisher ID, color flag, game ID, revision, declared ROM size code, save declaration code, flags (orientation, 8/16-bit ROM bus width, wait-state speed), and mapper family (`0x00` = Bandai 2001, `0x01` = Bandai 2003).
- **Cartridge checksum (bytes `0x0E`–`0x0F`):** Little-endian 16-bit sum of every byte in the ROM *except* these final two bytes, modulo 65,536.

Never place patched code, relocated assets, or declared free space inside these final 16 bytes, and always recompute the 2-byte checksum after any ROM modification.

---

## How Swankit asset maps fit this hardware

Because WonderSwan ROMs have no filesystem or standard asset headers, a raw byte offset is only half the story: the same bytes can be 2bpp tiles, 4-bit sound waveforms, or compressed data depending on the routine that reads them.

A Swankit **asset map** (`formatkit.asset-map.v1`) bridges the flat ROM file and the hardware model:

- **Physical identity and bounds:** Each map pins the ROM's SHA-256 and total byte size, and records each asset's exact file offset, stored length, and optional `reserved_capacity` (the full slot owned by the asset when a compressed stream shrinks).
- **Explicit hardware decoding:** Format IDs and relations bind tiles to their pixel layout (`2bpp`, `4bpp-planar`, `4bpp-packed`), palettes (`rgb444` or `mono-lut`), codecs, and character maps without guessing from filenames or extensions.
- **Safe relocation:** When an edited asset grows past its original slot, Swankit only relocates it into declared `free_space` if `references_complete` is `true` and every recorded pointer reference can encode the new address under the game's bank and alignment rules—never crossing a 64 KiB bank boundary or touching the 16-byte footer.
- **Automatic footer repair:** Every replacement updates the final two checksum bytes once all asset and code writes succeed, keeping the output ROM bootable on real hardware and strict emulators.

---

## Further reading

- [Processor: the V30MZ language](/guides/processor) — Instruction-set details, `csval`, and calling conventions in Ghidra
- [Common data formats and how to identify them](/indexes/common-data-formats) — Hardware layouts, compression families, and pointer directories
- [How to mod V30MZ code with NASM and Swankit](/guides/how-to-mod-code) — Bank-to-file-offset tables and `CALLF`/`RETF` hooking
- [How to mod saves with Swankit](/guides/how-to-mod-saves) — Editing `.sram`, `.eeprom`, and `.ieep` files with `--all-copies`
- [How to map an unmapped ROM from scratch](/guides/how-to-map-a-rom) — Building a `formatkit.asset-map.v1` map end-to-end
- [Glossary](/indexes/glossary) — Quick definitions of WonderSwan hardware and modding terms
