---
id: glossary
title: "Glossary"
sidebar_label: "Glossary"
slug: /indexes/glossary
---

# Glossary

Terms used on the game pages.

## Buttons (X1-X4, Y1-Y4, A, B, START)

The WonderSwan has two four-way button groups instead of a single d-pad. **X1-X4** is the left group: X1 up, X2 right, X3 down, X4 left. **Y1-Y4** is the second group: Y1 up, Y2 right, Y3 down, Y4 left. Games played with the console held upright use the Y group as the d-pad. **A**, **B** and **START** are the other buttons. "Hold Y2+Y4" means press both at once.

## IPS patch

A small file that lists bytes to change in a ROM. Apply it with any IPS patcher (for example Flips) to a copy of the ROM; see [How to apply a patch](/guides/how-to-apply-a-patch).

## BPS patch

A modern patch format that records byte changes between an original ROM and a modified ROM, along with CRC32 checksums for both files. Unlike IPS, BPS verifies you have the exact ROM revision before patching and supports ROMs larger than 16 MiB. Apply or create BPS patches in the [Browser Workbench](/workbench), Flips, or `swankit`.

## CRC32 and SHA-256

Checksums of a whole file. If your ROM's CRC32 and SHA-256 match the ones on the page, it is exactly the ROM the patch was made for. Most patchers and many file tools show them.

## Retail ROM

The game data as it is on the original cartridge, unmodified. Revisions (Rev 1, Rev 2 ...) are later production versions with small changes; a patch only fits the revision it was made for.

## ROM size (MiB and Mbit)

File sizes here use binary units: 1 KiB = 1,024 bytes, 1 MiB = 1,048,576 bytes and 1 Mbit = 1,048,576 bits. Mbit = bytes × 8 / 1,048,576, so 1 MiB is 8 Mbit. The cartridge footer has its own size declaration; if it differs from the measured file size, the page gives both. A footer mismatch alone does not establish whether a dump contains padding or a larger physical chip.

## SRAM

Battery-backed memory on the cartridge where many games keep their saves. Emulators store it as a separate save file.

## EEPROM

Memory that keeps its contents without a battery. Some cartridges have one for saves, and the console itself has a small built-in EEPROM (owner name, settings) that games can use too.

## Internal EEPROM (.ieep / .ieeprom)

The small memory chip built into the WonderSwan console itself (128 bytes on monochrome WonderSwan, 2 KiB on WonderSwan Color), separate from cartridge saves. It stores the owner profile (name, birthday, blood type, sound and contrast settings) as well as high scores or player profiles for select games. Emulators store it separately from cartridge saves as a `.ieep` or `.ieeprom` file.

## Addresses (c000:2837, 0x0500, 0x32078a)

Where something is. **segment:offset** (like `c000:2837`) is how the WonderSwan's CPU addresses memory: the linear address is segment x 16 + offset (c000:2837 = 0xC2837). Addresses from 0x20000 up show the cartridge ROM through the console's bank windows. A **RAM address** (like 0x0500) is a place in the console's internal RAM. A **ROM offset** (like 0x32078a) counts bytes from the start of the ROM file.

## Bank

The console sees only part of a large ROM at a time; the game switches which part (bank) is visible. Code in different banks can share the same CPU address.

## Checksum (in a save)

A number the game stores next to the save and recomputes when loading; if they differ, the save is treated as broken. The 16-bit word sums documented here add little-endian words (low byte first) and keep the low 16 bits. A byte sum adds bytes instead; each save page gives its method.

## Frame

One screen refresh. The WonderSwan draws about 75.5 frames per second, so 1,500 frames are about 20 seconds.

## Reference emulator, our emulator

Most screenshots and the reference timing come from Mesen 2, an accurate WonderSwan emulator, which we use as the reference. "Our emulator" is the one built into the ghidra-wonderswan extension for code analysis; the Emulation page compares the two. Link-play pictures come from the extension's two-console emulator, as stated on those pages.

## Library code (SDK)

Code that appears byte-for-byte in many games from different developers, such as a sound driver or save routines. It is believed to come from Bandai's development kit for licensed developers (no kit has been published, so this is inferred from the shared code).

## WonderGate

Bandai's mobile-phone adapter for the WonderSwan, released in Japan on 14 July 2000 (see [Mobile WonderGate](/titles/mobile-wondergate)). Games released earlier can contain support for the planned adapter; an Online label describes the code, not the date the service became available. Used for downloads, rankings and messages. The original game services have been shut down; this wiki provides no replacement server.

## Mapper (Bandai 2001 and 2003)

The cartridge chip that selects ROM banks and save memory. 2001 and 2003 are chip names, not release years. Both provide bank switching; the 2003 also supports a real-time clock, flash control and larger ROM addressing. A chip capability does not mean every cartridge uses it. [Hardware reference](https://ws.nesdev.org/wiki/Mapper).

## Tile and bpp

A tile is an 8 × 8 pixel graphics block. Bits per pixel (bpp) determines how many colour indices a pixel can hold: 2bpp has four, 4bpp has sixteen. Planar formats store the bits in separate planes; packed formats put adjacent pixels in one byte. The original WonderSwan uses 2bpp; colour models also support 4bpp.

## Little-endian

A multi-byte number stored with its least significant byte first. For example, bytes `34 12` represent hexadecimal `0x1234`. This specifies byte order, not the order of bits in a compression flag word.

## Big-endian

A multi-byte number stored with its most significant byte first. For example, bytes `12 34` represent hexadecimal `0x1234`. Byte order is separate from the order in which flag bits are checked.

## Segment paragraph

A 16-byte address unit. Multiply a segment value by 16, then add the offset to obtain the CPU address. Mapping that address to ROM bytes additionally requires the relevant bank selection and image geometry.

## Pointer alias

A second pointer entry that resolves to the same stored record as another entry. Several entries can describe one target; counting entries does not count distinct resources.

## Row permutation

A reordering of a table's rows. Two tables can contain exactly the same rows with the same repetition counts while their indices select different data. Preserve row order as well as byte equality.

## Search completeness

Whether a search performed all of its configured work. A work limit, skipped comparison or interrupted input can leave it incomplete. No match in that case is not proof that the sought object is absent.

## Flag bit order

The order in which a reader checks positions in a control byte or word. It may test `0x80` down to `0x01` (most-significant bit first) or `0x01` up to `0x80` (least-significant bit first). For a multi-byte flag word, the low or high byte may be checked first. This is separate from [little-endian](/indexes/glossary#little-endian) byte order.

## Glyph

The drawn form of a character. A game may store each glyph as one or more tiles, or as a smaller bitmap expanded when drawing. Character codes, glyph indices and variable-width spacing are separate parts of a text format.

## Records and pointers

A record is a group of related fields, such as an offset, size and destination. Its stride is the distance between consecutive records. A pointer identifies data using the reader's address rules; it may be a ROM offset, a segment and offset, a bank plus offset, or a relative value.

## Run-length encoding and backward-copy compression

Run-length encoding represents repeated values or patterns with a value and count. Backward-copy compression reuses bytes already decoded, using a distance and length. Literal commands store bytes directly. Flag order, count units, end conditions and required earlier output can differ between games.

## Carrier word

A 16-bit value in a resource header that tells the loader how to handle the following body, for example whether to copy it or call a decompressor. A compressed body may then begin with its own encoded-stream header, such as a decoded length. Locate that stream start from the reader rather than automatically passing the carrier word to the decoder. See [Common data formats](/indexes/common-data-formats#flagged-carriers-before-a-compressed-or-raw-body).

## Prefix counter

A counter used by some decompressors when a backward reference points before the start of newly decoded output. It may limit how many leading bytes, such as zeros, are emitted before ordinary copying resumes. Its bit width and stopping conditions belong to that reader's exact behavior; it is not the stream's declared decoded length and does not imply a universal initial-history rule.

## PCM, waveforms and music sequences

PCM stores sound as amplitude samples over time. Bit depth, signedness, packing and playback rate define how to interpret those samples. A short waveform can be repeated to make a tone. A music sequence instead contains commands for a sound driver, such as notes, timing and volume changes.

## PSG, DMA, and DPCM audio

The WonderSwan sound chip has four **PSG** (Programmable Sound Generator) channels that loop short 32-sample wavetables to produce chiptune tones, with Channel 4 also supporting noise for percussion. Channel 2 can switch from wavetables to **DMA** (Direct Memory Access) voice mode to stream digital audio samples directly from ROM. **DPCM** (Differential PCM) compresses digital audio by storing differences between consecutive samples instead of full amplitudes.

## Tilemap

A grid of tile references that builds a background screen. Each entry selects a tile, a palette and attributes such as horizontal or vertical flipping. It is separate from the tile pixels.

## Palette

The colours or shades assigned to a tile's pixel indices. The same tile can look different with another palette. Monochrome hardware uses shades; colour hardware supports RGB colours.

## VRAM

Video RAM: the live memory holding tiles, tilemaps, sprite records and colour palettes. On WonderSwan this uses internal work RAM rather than a separate video-memory chip. A VRAM picture is the current screen data, not necessarily an asset's location in the cartridge.

## Bank-qualified addresses

An address such as `2000:06ca` gives a CPU location (linear 0x206CA), but does not say which ROM bank is selected. Record the bank as well. In Ghidra, use [the bank view](/guides/getting-started#rom-banks-and-overlays) named `ROM0_BANK_xxxx`, replacing `xxxx` with the bank number in hexadecimal. Use the Memory Map to select that block, then navigate to linear address `0x206ca` in its address space: `0x06ca` bytes from the start of the block. `ROM1_BANK_xxxx` is the view at `3000:0000`. The bare CPU address can otherwise lead to an empty window or a different bank. If a page omits the bank, the ROM location is not fully identified.

## Asset map

A structured JSON file (`asset-map.json`) that catalogs a ROM's known graphics, tilemaps, palettes, text, audio, and data tables by offset and format. The [Browser Workbench](/workbench) and `swankit` read asset maps to preview, extract, and replace game resources without manual hex editing.

## Save definition

A structured schema that describes where a game stores fields such as stats, inventory, flags, and checksums inside its SRAM or EEPROM save file. The Browser Workbench's Save Editor and `swankit save` use save definitions to decode values, apply edits, and recalculate checksums so the console accepts the modified save.

