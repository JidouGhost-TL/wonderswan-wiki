---
id: common-data-formats
title: "Common data formats and how to identify them"
sidebar_label: "Common data formats and identification"
slug: /indexes/common-data-formats
---

# Common data formats and how to identify them

WonderSwan games often store pictures, text and sound as resource blocks inside the ROM, without filenames or a standard file header. A useful identification describes **where a block starts and ends, how it is decoded, and which game code uses it**. A recognisable picture alone does not establish those boundaries.

This guide covers recurring layouts and recognition methods. Hardware display layouts are shared across games; compression, resource directories, text commands and music sequences can be game-specific. See [Asset maps](/indexes/asset-maps) for describing located resources and [Getting started](/guides/getting-started) for inspecting a ROM in Ghidra.

## Quick recognition table

Use these signs to choose what to inspect next. None is a unique byte signature.

| Candidate | Signs worth investigating | What confirms it | Common false lead |
| --- | --- | --- | --- |
| Tile graphics | Repeated 16-byte or 32-byte blocks; coherent 8 × 8 shapes under a suitable pixel layout | Source reads, tile-copy or expansion code, destination placement and matching decoded bytes | Blank data, code or the wrong bit-plane order can still make patterns |
| Tilemap | Little-endian words with small tile indices and repeated attribute bits; a grid becomes coherent with known tiles | The map reader, row stride, tile base and palette selection | Attribute bits mistaken for extra tile-number bits |
| Colour palette | Groups of 16 little-endian colour words, often with the upper four bits clear | Palette-copy code or the exact conversion used before display | Small integers and lookup tables also resemble colours |
| Font | Repeated glyph-sized records, consistent strokes and spacing across many adjacent records | Character lookup, glyph addressing, expansion and drawing code | A picture containing lettering is not necessarily a reusable alphabet |
| Text or script | Repeated terminators, recurring short tokens, pointer tables and control-like bytes | Character mapping plus the reader's command and end rules | Plausible Shift-JIS or isolated readable words in unrelated data |
| Compressed block | A reader alternates literal copies with repeated-byte or backward-copy commands | Command grammar, stop condition, exact input consumption and full output comparison | High apparent randomness, one successful decode or one matching prefix |
| Pointer directory | Regular record stride; fields resolve to plausible resource starts under the reader's arithmetic | Count or sentinel, field widths, selected ROM banks and consumers | Treating every pair of bytes as an absolute ROM offset |
| Sampled sound or waveforms | Sample-copy code, sound-register writes, repeated short wave records or longer amplitude-like data | Driver interpretation, signedness, packing, playback rate and complete source span | Smooth-looking bytes can be graphics or numeric tables |
| Save data | Repeated blocks, changing counters, flags and checksum-like fields | Save/load routines and controlled changes followed through RAM | Assuming repeated blocks are interchangeable backups |

## Tiles: separate pixel depth from byte layout

A hardware [tile](/indexes/glossary#tile-and-bpp) is 8 × 8 pixels. Its decoded size is 16 bytes at 2 bits per pixel, or 32 bytes at 4 bits per pixel. A one-bit glyph mask can occupy only 8 bytes and be expanded by software before display. These sizes are clues to **decoded** storage, not necessarily to compressed ROM lengths.

For the usual planar layout, each row stores one byte for each bit plane: two bytes per row at 2bpp, four at 4bpp. Bits from corresponding positions in those bytes combine into a pixel's colour index; the most significant bit describes the leftmost pixel. For colour 4bpp packed tiles, each byte contains two adjacent pixels, with the left pixel in the high nibble. Selecting the wrong layout can turn valid graphics into stripes or noise. [Tile layout reference](https://ws.nesdev.org/wiki/Display/Tile_Data).

Try several sheet widths while inspecting adjacent tiles, then check the loading code and display mode. A viewer's sheet width is a preview choice; it does not prove how a character or picture is assembled. Keep palette selection separate: correct tile indices can look wrong with the wrong colours.

### `SGD1` tile-grid records

In [Sotsugyou for WonderSwan](/titles/sotsugyou-for-wonderswan), selected records begin with the ASCII tag `SGD1` and a 16-byte header. Positive values at bytes 4 and 5 fit a tentative 14-column by 18-row tile grid; bytes 6–13 are unknown. The little-endian 16-bit value at byte 14 matches a total length of `16 + w × h × 16` bytes, assuming 16 bytes per 2bpp tile. For the selected 14 × 18 record, that is 4,048 bytes including the header and 4,032 bytes of tile data. The width and height interpretation remains provisional.

To test a candidate, check for the exact tag, positive values at bytes 4 and 5, a matching total length, and a complete span within the available data. A following `SGD1` tag can corroborate the boundary but is not required. Under this layout, the selected 14 × 18 tile body gives a 112 × 144 raw 2bpp view. The original palette and the game's reader are still unknown, so this candidate should not be assumed for other titles.

## Tilemaps: indices and attributes share a word

The hardware screen-map entry is one [little-endian](/indexes/glossary#little-endian) 16-bit word. The full hardware screen grid is 32 × 32 entries, but a game may store a small rectangle, a compact byte-index map or a compressed map and expand it later.

| Bits | Mask | Meaning in a hardware screen-map entry |
| --- | --- | --- |
| 0–8 | `0x01FF` | Tile index |
| 9–12 | `0x1E00` | Palette number |
| 13 | `0x2000` | Tile bank on colour models |
| 14 | `0x4000` | Horizontal flip |
| 15 | `0x8000` | Vertical flip |

For an invented example, bytes `34 52` form word `0x5234`: tile 52, palette 9, horizontal flip, no vertical flip and bank bit clear. A tile-index mask of `0x03FF` would wrongly include a palette bit. [Screen-map reference](https://ws.nesdev.org/wiki/Display/Screen).

Follow the tile upload as well as the map copy. Tile numbers refer to where tiles are loaded in video memory, not directly to their order in a ROM file. Check destination row stride: a narrow rectangle can be copied into a wider screen grid. Do not infer bytes in unwritten destination gaps from the packed source rectangle. Sprite records have a different attribute layout; do not parse every display-related word as a background-map entry.

Compare map words and their decoded attributes as well as rendered pixels. Adding a bias to the whole map word can change its palette selection while leaving its tile index unchanged. If all palettes in a control render contain identical colours, the wrong selection can produce the same pixels. Check the attributes directly, or use distinct control palettes to expose that difference; those control colours do not establish the original palette.

To qualify a particular stored tile block, pin its source interval, compare the complete decoded output with its destination range, and confirm the graphics mode active during the read. A screen map that refers to tile numbers in that range supports its use in that captured scene. If a captured tile bank matches decoded bytes but no original reader call is traced, describe it as a capture match; byte equality alone does not identify the game's loader, selector, palette source or replacement safety.

## Rectangular word grids: check the header and row stride

Some routines copy a rectangular grid without a standard tag. In [Kidou Senshi Gundam Vol. 1: Side 7](/titles/kidou-senshi-gundam-vol-1-side-7), one observed four-byte header is read as x origin, y origin, width and height, followed by contiguous little-endian 16-bit words. For dimensions `w` by `h`, this layout occupies `4 + 2 × w × h` bytes. The example at ROM offset `0x284450` begins `00 00 12 0b`: origin `(0,0)`, width 18 and height 11. Its 198 words occupy 396 bytes; including the header, the full span is 400 bytes.

The unmodified-game capture paired all 198 source reads with 198 destination writes of the same word values; destination rows start 64 bytes apart. For example, the source word at ROM offset `0x284456` matched the write to VRAM address `0x3802`. Check the reader's entry count, complete body length and destination row stride before interpreting similar bytes. This is one observed layout, not a format signature or cross-game rule; individual word meanings, palette and the rest of the screen remain unknown.

A modified-copy test can check each field against the reader. In this game, changing width 18 to 17 produced 187 word reads; changing height 11 to 10 produced 180. Changing x origin from 0 to 1 kept 198 reads and moved each destination by two bytes. The captured portrait layout changed in all three cases; the x-origin test shifted it 8 screen pixels to the right. These tests demonstrate the fields’ effects on this reader; they do not establish a normal-play route, palette or display mode.

The same four-byte header grammar has separately checked readers in [Kidou Senshi Gundam Vol. 2: Jaburo](/titles/kidou-senshi-gundam-vol-2-jaburo) and [Kidou Senshi Gundam Vol. 3: A Baoa Qu](/titles/kidou-senshi-gundam-vol-3-a-baoa-qu). Their identical 100-byte routines obtain a far pointer using a packed ROM-bank/table-index selection, read x, y, width and height, and copy width words per row with a 64-byte destination row stride. Side 7 masks each destination coordinate to five bits; the two newer readers do not apply that per-cell masking. Matching a header shape therefore does not establish identical wrapping behavior.

Four additional bodies match captured memory in full: Side 7 at body offset `0x2815F4` (28 × 12, 672 bytes), Jaburo at `0x7227A4` (32 × 32, 2,048 bytes), and A Baoa Qu at `0x0805B4` and `0x712114` (each 28 × 12, 672 bytes). Each body follows its four-byte header. A Baoa Qu has checked source-code selection paths for both records, while the specific selection paths for the additional Side 7 and Jaburo records remain unresolved. These matches do not establish the palette, tile source, individual word meanings or a complete family of records.

[Makaimura for WonderSwan](/titles/makaimura-for-wonderswan) and [Macross: True Love Song](/titles/macross-true-love-song) use the same tilemap reader with a five-byte header. The first three bytes give the storage mode, width and height. The next word contributes to a base value that the caller can adjust. The reader adds that value to each cell and advances 64 bytes between destination rows. One mode stores little-endian words, and another stores bytes that the reader expands to words. Both modes have full cell matches in captured video memory from both games. A third mode obtains an additional bit for each cell from a separate bit stream. Its output remains unverified. The same header shape occurs in unrelated data, so check the reader and compare complete cells before accepting a match.

Keep source selection, body length and allocation separate. A following table target can bound a record, but a gap before that target does not prove that the record owns the padding. Extract only the established body until the header, reference and allocation rules are known. Source-code calls and bytes present in a captured scene are also separate evidence: neither alone proves that a particular call produced that scene.

## Palettes: plausible colours need a consumer

Colour-mode palettes use 16 entries of two bytes each: 32 bytes per palette. The meaningful colour is RGB444, with four bits each for red, green and blue. Read a little-endian word as `0x0RGB`; the upper nibble is unused for colour. For an invented example, `23 01` represents `0x0123`, with red 1, green 2 and blue 3. A simple preview expands each component by multiplying it by 17. [Palette reference](https://ws.nesdev.org/wiki/Display/Palette).

Many words below `0x1000` suggest a palette, but can equally be coordinates or lookup values. Find code that copies them to palette memory, or establishes how they are transformed first. Monochrome palettes select shades through registers rather than using the same RGB layout.

Record which palette belongs to each picture and under what conditions. Two selectors can share tile and map bytes while choosing different or dynamically generated colours. A matching picture with a guessed palette is weaker evidence than a complete source-and-display match.

A complete stored layer needs separate source bindings for its map, tiles and palette. In [Kidou Senshi Gundam Vol. 3: A Baoa Qu](/titles/kidou-senshi-gundam-vol-3-a-baoa-qu), one 28 × 12 map body at `0x712114` uses 263 planar 4bpp tiles at `0x710024` and one RGB444 palette at `0x7123C4`. The three distinct ranges total 9,120 bytes and compose an opaque 224 × 96 layer. All 21,504 pixels agree with an independent original-ROM calculation. This settles the bounded software composition; a separate full-screen RGB comparison still differs from the native screenshot, and display timing, transparency and palette-transfer timing remain open. Another map in the same game still has cells without a proven tile source. A working recipe for one layer must not fill those gaps by assuming that all nearby resources share its ownership or palette.

Cross-game byte equality becomes more useful when each game's own selectors and wrappers are checked. In [Kidou Senshi Gundam Vol. 2: Jaburo](/titles/kidou-senshi-gundam-vol-2-jaburo), selectors `0xF111`/`0xF112`/`0xF113` resolve tile, map and palette bodies at `0x719454`, `0x71B544` and `0x71B7F4`, with lengths 8,416, 672 and 32 bytes. Independent decoding reproduces the same 224 × 96 stored layer as A Baoa Qu, with all three complete payloads byte-identical. Jaburo nevertheless uses its own palette-staging bias `0x0EE5`, rather than A Baoa Qu's `0x1F01`, and its caller's flag 0 skips immediate palette transfer. The stored encoding can be shared while the runtime route, display mode and palette timing still need separate evidence for each game.

## Fonts and text: find the relationship

A [glyph](/indexes/glossary#glyph) may be one tile, several tiles, or a one-bit mask expanded by the renderer. Look for fixed record spacing and consistent strokes across a substantial adjacent range. Recover the glyph index calculation, record size, tile arrangement and any width table from the reader. A 16 × 16 image does not by itself tell you whether its four tiles are arranged by row or column.

Text need not be ASCII or Shift-JIS. Games can use custom byte or word codes, bank-selecting prefixes and embedded drawing commands. Locate the routine that reads codes and selects glyphs. Determine its terminator, control parameters, pointer encoding and maximum span before declaring a string decoded. Preserve unknown codes rather than silently dropping them.

A font table can contain blank slots, control entries or unused glyphs. Likewise, a pointer list can share string suffixes. Counting glyph-shaped records does not establish an alphabet, and a few readable strings do not establish the complete script format.

## Compression: identify the reader, not just a header

[Run-length encoding](/indexes/glossary#run-length-encoding-and-backward-copy-compression) repeats a value or short pattern. Backward-copy compression reuses bytes already produced. Games can combine these operations with literals and choose different flags, counts and end markers. A compressed picture can therefore have the same command grammar as a compressed map or another resource type.

Recurring reader structures include:

| Reader structure | Signs in the code | Detail that must be established |
| --- | --- | --- |
| Byte commands | Branches on command-byte ranges, literal-copy loops and repeat/copy loops | Range boundaries, count biases and termination |
| Flag groups | A control byte or word is shifted while the reader chooses literal versus match | 8 or 16 flags; low-bit or high-bit first; when the next flag group is fetched |
| Fill-and-mask groups | A group combines one fill byte with a 16-bit mask | Whether the count is groups, mask byte order, flag bit order, set/clear meaning and exact input extent |
| Length-prefixed stream | An initial count controls output or a literal section | Whether the count measures bytes, words, commands or something else |
| Counted word commands with a separate literal area | An initial count bounds a word table; another source pointer supplies literals after it | Table size, word-scaled lengths/distances, literal-area consumption and source-bank limits |
| Command-counted stream with interleaved flags | A two-byte command count and low-bit-first decisions mixed with command data | Count byte order, both decision bits, prior history and exact consumed length |
| Output-sized stream with high-bit-first flags | A flag byte selects a literal or a two-byte backward copy | Count source, flag order, token fields, last-match clipping and exact consumed length |
| External-length stream | A caller supplies size or stopping state outside the payload | The caller's descriptor, source mapping, destination and any prior history |

These are descriptive families, not universal WonderSwan file standards. A leading zero, a short length or an all-zero word cannot identify one by itself. Similar-looking readers can differ in bit order, distance arithmetic or initial history.

In one fill-and-mask reader, a nonzero one-byte group count is followed by groups that each produce 16 bytes. Each group has a fill byte and a little-endian 16-bit mask. The reader checks the low mask byte first, then the high byte, testing `0x80` down to `0x01` in each byte. A set bit emits the fill byte; a clear bit consumes and emits the next source byte. No output is copied from earlier decoded bytes. For example, the synthetic four-byte stream `01 A5 FF FF` selects one group, consumes all four bytes and produces sixteen `A5` bytes. [Flag bit order](/indexes/glossary#flag-bit-order) is separate from the mask word's little-endian byte order. These clues do not uniquely identify a format; confirm the caller, stream start and consumed extent. For this reader, a zero count makes the original loop run 65,536 groups; the bounded decoder refuses zero before reading group data or creating output, so zero does not mean an empty stream here.

Confirm a decoder against the **entire output**, with the exact source start, consumed length and required entry state. A reader that needs earlier destination bytes may fail on an isolated block without the stream being corrupt. Keep a surrounding resource header separate from the compressed payload unless the decoder actually reads it. Successful extraction also does not guarantee that a replacement can fit back into the original allocation.

### Command counts and interleaved flags

One reader family starts with a two-byte, high-byte-first (big-endian) **command count**. A command is one unpacking action; its output can be one byte or many. The count therefore does not give the decoded byte length.

Flag bits are read [least-significant bit first](/indexes/glossary#flag-bit-order). Flag bytes and command data share one source cursor. A new flag byte is fetched only when the next decision needs a bit and none remain; the two decisions for one command can straddle flag bytes.

| Flag decisions, in reading order | Action |
| --- | --- |
| `0` | Copy the next literal byte directly to the output. |
| `1`, then `0` | Read one unsigned byte `n`, then copy the next `n + 11` literal bytes: 11–266 bytes. |
| `1`, then `1` | Read a little-endian 16-bit backward-copy token, with the fields below. |

For a backward copy, the token's low 12 bits give the distance minus one: distances are 1–4,096 bytes. Its high four bits give the length: values 1–15 mean 3–17 bytes; zero consumes another unsigned byte `e` and gives `e + 18`, or 18–273 bytes. Copies proceed forward and can overlap, reusing bytes just produced. A reference before the new output requires known preceding bytes. Record that history explicitly; unknown history remains unknown.

An invented example, `00 02 06 41 00 10`, counts two commands and produces `AAAA`: one literal `A`, followed by a three-byte copy at distance one. For this grammar, a zero command count stops after the two count bytes and produces nothing; no flag byte is fetched. Stopping follows the command count, rather than a fixed output length or end marker.

There is no fixed magic value or unique header signature. Confirm the caller and the original reader, then compare the whole decoded output and exact consumed input under the established bank and history conditions. Some original routines restore their source cursor before returning, so measure consumption from the reads made during decoding. RAM and screen captures are comparison evidence; label them as captures, with ROM-derived asset dumps kept separate.

### High-bit-first flags with an external output size

This reader gets the decoded byte count from outside the stream. The stream starts at its first flag byte. Read each byte's [flag bits](/indexes/glossary#flag-bit-order) from high to low. A zero bit copies the next byte as a literal. A one bit reads a two-byte token, low byte first.

The token's high twelve bits store the backward distance minus one, giving distances from 1 to 4,096 bytes. Its low four bits store the copy length minus three, giving lengths from 3 to 18 bytes. Copy forward so a match can reuse bytes it has just produced. A reference before the start of the output requires known preceding bytes.

Stop at the declared output count. If the last match would run past it, read both token bytes and copy only the remaining output bytes. A zero output count consumes no stream bytes. For an invented example, `40 41 03 00` with an output count of five produces `AAAAA`. The literal supplies the first `A`, and the six-byte match supplies the four bytes still needed. All four input bytes are consumed.

Check where the caller obtains the output count and where the reader fetches its first flag byte. A nearby length word or similar-looking token fields alone cannot establish the grammar. Compare the full decoded result and the consumed source range before identifying the resource format.

### LZS2 framing around high-bit-first tokens

An LZS2 block has a 16-byte header. The current reader uses these fields, with byte positions counted from the start of the block.

| Bytes | Meaning |
| --- | --- |
| 0–3 | The four ASCII bytes `LZS2` |
| 4–5 | Little-endian 16-bit decoded byte count |
| 6–7 | Skipped by the reader |
| 8–9 | Little-endian 16-bit stored token-body byte count |
| 10–15 | Skipped by the reader |

The token body starts after the header and uses the [high-bit-first grammar above](#high-bit-first-flags-with-an-external-output-size). A zero flag bit reads a literal. A one flag bit reads a two-byte little-endian match, with distance equal to the high twelve bits plus one and length equal to the low four bits plus three. The copy may overlap. This block decoder starts without previous output history. It stops at the decoded byte count, clipping the final match's output if necessary while still consuming both token bytes.

The exact stored span is 16 bytes plus the stored body count. To accept that span, the reader must find every declared body byte and consume the entire body while producing the declared output. Bytes after the span belong to the surrounding data. Extra bytes *inside* the declared body fail the check, as do missing bytes or a token cut by the body boundary.

Here is an invented example. The last byte is outside the block.

```text
4C 5A 53 32 05 00 00 00 05 00 00 00 00 00 00 00
20 41 42 10 00 A5
```

The body contains two literals (`A`, `B`) and a match at distance two and length three. It produces `ABABA` and consumes 21 bytes including the header, leaving `A5` outside. Setting the stored count to six includes that extra byte and fails because only five body bytes are consumed. Setting it to four cuts the match. Removing the final match byte also fails with the original five-byte count.

A signature scan yields candidates. Find the original caller that selects the block and establish its source mapping. Confirm the ordered input reads and compare the entire decoded output with the bytes the original routine writes. A matching decoded block can still contain unidentified data. For visible graphics, follow those bytes into the tile or image layout and verify where the result is displayed.

The published Swankit 0.1.1 CLI does not support LZS2 extraction.

### Low-bit-first flags with a unit-count header

Another reader family starts with a two-byte [big-endian](/indexes/glossary#big-endian) count of decoded units. The selected routine determines whether a unit is 16 or 32 bytes: a count of 3 therefore requests 48 or 96 decoded bytes. The count is not the compressed length and does not select the unit size by itself.

After the header, each flag byte is checked from bit `0x01` through `0x80`. A set bit consumes one literal byte. A clear bit consumes two match bytes, `a` followed by `b`, giving backward distance `(a << 4) | (b >> 4)` and length `(b & 15) + 3`. This is a **direct** distance, with nonzero values 1–4,095; the length is 3–18 bytes. Copy forward so a match can reuse bytes it has just produced.

The invented stream `00 01 01 41 00 1C`, with 16-byte units, produces sixteen `41` bytes. The header requests 16 bytes. Flag bit 0 is set, so `41` is a literal; bit 1 is clear, so `00 1C` supplies distance 1 and length 15. The remaining six flag bits are unused. The stream consumes six bytes including its header; a following byte is not consumed merely because the input buffer contains it.

Token encodings with the same distance and length are not interchangeable. For a representation storing distance minus one in the low twelve bits and length minus three in the high four, this match becomes word `0xC000`, stored little-endian as `00 C0`. Such a conversion must also preserve flag decisions, strip only the actual header and count original and converted consumption separately. The [high-bit-first external-size grammar](#high-bit-first-flags-with-an-external-output-size) checks flags in the opposite direction, uses the opposite literal decision and has different token fields; the [command-counted grammar](#command-counts-and-interleaved-flags) has another stopping rule.

These examples use a positive, nonwrapping decoded size, no earlier output history and an exact final token. A bounded decoder can refuse zero distance, missing earlier bytes or a match that would pass the requested end. Original routines can instead wrap a 16-bit count, use existing memory, clip a copy or advance a mapped pointer differently. Confirm the selected routine's count width, helpers and stopping behavior before claiming equivalence. A successful parameterized decode identifies bytes under those conditions; it does not locate the original resource or establish whether it is graphics, text or sound.

### Flagged carriers before a compressed or raw body

A directory record can start with a [carrier word](/indexes/glossary#carrier-word) that selects a reader, rather than with the compressed stream itself. In one source-checked layout, the high two bits are flags and the low 14 bits are a count of 16-byte units. The raw-copy arm is selected by high bits `0x8000`. In [Moero!! Pro Yakyuu Rookies](/titles/moero-pro-yakyuu-rookies), the word `0x8200` at ROM offset `0xD000C` therefore declares 512 units: the 8,192-byte body starts at `0xD000E` and ends exactly at the next record, `0xD200E`. Treating the full word as an ordinary unit count gives the wrong extent. These units do not establish tiles, samples or visible meaning by themselves.

In separately checked readers, high bits `0xC000` with a zero low-14-bit count dispatch a compressed arm. Its body begins after that two-byte carrier, with a little-endian 16-bit decoded-byte length, followed by groups of eight least-significant-bit-first flags. A flag bit of 1 selects a literal; a match token is little-endian, with distance in its high 12 bits and length `(low four bits) + 3`. Apply this description only when the original dispatch and token reader agree. The carrier, decoded length and consumed encoded length are three separate boundaries; neither the carrier value nor a plausible length identifies the grammar alone.

Matching token fields does not settle the behavior before the destination start. A reader can combine a five-bit [prefix counter](/indexes/glossary#prefix-counter) with a stop at that start, while a decoder with the same counter but no such stop disagrees on a boundary case. Check the original destination, required prior bytes and both stopping rules. Also test a zero-distance token and a token that would pass the declared output end: an original routine can read unknown existing RAM or finish a whole token where a bounded standalone decoder refuses. Agreement on ordinary streams does not make those histories or refusal rules interchangeable. Preserve unknown initial RAM instead of inventing bytes to make a candidate decode.

## Directories, pointers and family boundaries

A [record](/indexes/glossary#records-and-pointers) can combine a resource selector, ROM bank, offset, size and destination. Find the loop that walks it. Establish the stride, fields and termination rule: a fixed count, a sentinel or a caller-selected sublist. A maximum accepted input value is not necessarily the number of meaningful resources.

CPU addresses and ROM file offsets are different. A segment:offset pointer needs CPU address arithmetic, and the selected ROM bank determines which file bytes are visible. Some tables store a separate bank byte, a relative offset or an index into another table. Verify that arithmetic before following pointers. See [bank-qualified addresses](/indexes/glossary#bank-qualified-addresses) and the [memory map](https://ws.nesdev.org/wiki/Memory_map).

Related routines across games are useful leads. Identical loader code does not prove identical directories, counts, wrappers or asset meanings. Verify the fields and resource bytes separately in each game. One complete selected list establishes that list; other lists may remain unknown.

### Shared byte blocks need independent readers

A complete identical block in two games is a stronger lead than a matching short signature. Record each block’s own offset and full length, then compare every byte. A shared prefix, repeated fill value or similar-looking decoded preview is not the same evidence. Look for the reader in each game separately: where does its source pointer come from, how is its count measured, and what stops the copy or decode?

Counts need units. In an invented example, a repeat count of 32 with a two-byte word copy means 64 source bytes. A byte copy with the same count means 32. Confirm the direction flag and all relevant segment registers. Then map the CPU source to cartridge bytes using that game’s ROM geometry and the selected bank registers; keep separately selected source and code regions separate. A correct source range under one mapping does not prove that mapping was active on a particular route.

An exact common block does not transfer the surrounding claims from one game to the other. Prove each consumer, destination and record boundary independently. Identify a font through character-to-glyph use, graphics through tile/map/palette relationships, and a waveform through its sound-memory consumer. Matching stored bytes alone does not establish a shared library, developer, displayed scene or safe editing space. Keep the block as a bounded, unnamed source record while those relationships remain unknown.

### Segment paragraphs and ROM bank context

A segment is measured in 16-byte [paragraphs](/indexes/glossary#segment-paragraph), not 64 KiB banks. For invented pointer `9123:0040`, calculate `0x9123 × 16 + 0x0040 = 0x91270`. Keeping only the offset `0x0040` loses the segment contribution; replacing the segment with `9000` also gives the wrong address. The CPU has a 20-bit address space, and offset arithmetic can wrap at 16 bits before address mapping, so preserve both widths.

That CPU address still is not a ROM file offset. Register `C0` selects the large ROM region visible at CPU addresses `0x40000` and above; registers `C2` and `C3` independently select the windows at `0x20000` and `0x30000`. Record the relevant register values, image geometry and the code's source segment. A source-to-file relation derived from the executing code's bank also assumes that code is really mapped there and that the relevant selection remains unchanged. Do not extend that relation across independently selected windows. [Memory map reference](https://ws.nesdev.org/wiki/Memory_map).

### Indexed sixteen-byte records

An eight-word copy reads sixteen bytes. One recurring pattern first selects a source offset with an 8-bit value, then copies eight consecutive little-endian words. On a path that shifts a descriptor byte left four places **in an 8-bit register**, only the low eight result bits survive. For example, `0x12 << 4` becomes `0x20`, not `0x120`. This gives sixteen possible aligned starts, `0x00, 0x10, …, 0xF0`, relative to the source base.

For an invented base offset `0x1200`, those aligned copies cover `0x1200–0x12FF`: sixteen rows of sixteen bytes, or 256 bytes. An alternative entry that supplies any 8-bit value can start at every offset through `0x12FF`; its last sixteen-byte read ends at `0x130E`. The union is then 271 bytes, with overlapping reads, not a table of 256 distinct sixteen-byte records. These contiguous ranges assume no 16-bit offset wrap or mapping-window crossing. Map each fragment separately if either occurs.

Check which entry path reaches the copy. Another branch can bypass it entirely. Source and destination offsets can use different 8-bit arithmetic, and a segment override can change where words are read or written. The copy's shape alone does not make the data waveforms, graphics or a named resource.

Repeated rows and [row permutations](/indexes/glossary#row-permutation) need separate comparisons. Invented row lists `[A, B, A, C]` and `[C, A, B, A]` contain the same rows with the same repetition counts, but index 0 selects different data. Keep the original order and each index-to-row relationship. Equality of rows or a complete shared record is a useful lead; its consumer determines the meaning and does not follow from byte equality alone.

### Aliases and incomplete searches

Two pointer entries can resolve to the same stored record: a [pointer alias](/indexes/glossary#pointer-alias). Count the entries and the distinct targets separately. Reordered entries may still point to valid records, so a directory need not be sorted by source address. Conversely, repeated values or an exact record shared by several games do not establish a common loader or a resource's purpose.

A search that stops at its work limit is [incomplete](/indexes/glossary#search-completeness). Its retained matches can still be useful, but an empty result does not establish absence. Separate limits can let one kind of search finish while another remains incomplete. The same caution applies when a tool finds a compressed candidate but skips searching for references to its decoded output: no recorded reference can mean that the search was not performed. Check the completion information before treating either list as a negative result.

### Two-level bank and offset directories

One recurring constructor uses the selector's high byte to choose a four-byte group: a little-endian table-offset word followed by a bank word. It selects that ROM bank, then uses the selector's low byte to index a table of little-endian 16-bit source offsets. Look for the two distinct index multipliers, four and two, together with the bank-register write. Keep literal segment overrides in the proof: an `ES`-qualified group lookup may read ROM, even when an incomplete view makes the bare offset look like RAM. The source segment, bank arithmetic and caller arguments must be established before following the resulting pointer. This structure does not supply the number of valid groups or entries by itself.

When converting CPU addresses to ROM file offsets, distinguish the standard mapper's linear CPU window `0x40000–0xFFFFF` from the separately banked `0x20000` and `0x30000` windows. With a power-of-two ROM image at most 1 MiB, no leading padding or boot overlay, masking a linear-window address to the image size removes the bits contributed by register `C0`. That narrow image model can therefore make a selected file offset independent of `C0`; it does not remove the bank requirements of the separate windows, larger images or other geometries. Record actual file length and header-declared size separately. The checked [Hanafuda Shiyouyo](/titles/hanafuda-shiyouyo) image is 1 MiB while its header declares 512 KiB, and its two halves differ. Offsets derived using the actual image size do not establish physical cartridge capacity.

### Counted-unit records in an offset table

An offset table can point to records whose leading little-endian word counts fixed-size units rather than bytes. Check the address arithmetic and the reader's count multiplier, then test whether each record stays within its containing region and agrees with adjacent boundaries. A unit size that resembles a tile or sample is only a clue; it does not identify the contents.

In [Langrisser Millennium WS: The Last Century](/titles/langrisser-millennium-ws-the-last-century), the group-0C pointer at ROM offset `0x50030` resolves to `0x80000`. Seven 16-bit offsets point to counted records that fill the region from `0x8000E` to just before `0x873EC`. The first record starts at `0x83476` with the little-endian count `0x0164` (356); the reader copies 356 16-byte units, or 5,696 bytes, from `0x83478`. One captured copy confirms that the source and RAM destination bytes match. A captured screen also shows 77 distinct 8 × 8 pixel patterns from this record at 77 separate background positions. The other six records were checked against ROM boundaries, not observed in use.

This table is specific to this title, not a shared WonderSwan format. ROM boundaries support entries 0–6. The lookup reads an 8-bit index without checking that range, so higher values overlap record data and are not confirmed entries. The screen matches do not establish the original palette, display settings, or the full record's meaning.

## Sound: distinguish samples, waveforms and sequences

The sound generator uses short 32-sample, 4-bit waveforms: 16 bytes of packed sample values per waveform. That byte size also equals a 2bpp tile, so destination and consumer matter. A driver can also play longer [PCM](/indexes/glossary#pcm-waveforms-and-music-sequences) material or interpret music commands that change notes, volume, timing and waveform selection. [Sound reference](https://ws.nesdev.org/wiki/Sound).

For a longer sample, establish signedness, bit depth, packing and rate from the driver. An eight-bit software sample buffer is not proof that the native waveform format is eight-bit. WAV is a useful export container; its header need not exist anywhere in the ROM.

Raw unsigned 8-bit PCM has no self-describing header. Each byte is a value from 0 to 255, centered at 128.
For conversion to signed 16-bit PCM, map a value `u` to `(u - 128) × 256`; this describes the export,
not necessarily the game's stored format. Establish the sample's meaning by following the loader, sound channel,
enable controls and timer or update cadence. Compare the complete source span with the bytes delivered to that
channel. A byte match and a proven input rate establish that one channel path; they do not identify a menu selector,
explain other streams, or prove the final mixed output.

A sequence is a program for the sound driver, not necessarily MIDI or any other standard music file. Pointer tables, repeated channel records and sound-register activity help locate it; command meanings, loops and timing still need separate checking. Decoding some reachable samples does not establish a complete soundtrack or sequence parser.

Check transformations and cursor order before identifying markers or record boundaries. For example, if a reader decrements a 16-bit word and compares only its low byte, stored `0xFF` is tested as `0xFE`, while `0xFE` is tested as `0xFD`. Comparing the raw byte instead gives the wrong result. Also check whether the cursor advances before fetching: advancing four bytes from the start of a four-byte header makes the first fetch begin after it. Confirm the arithmetic, comparison width and first fetch in the particular reader.

### Two-byte event records and numeric lookups

Some sound readers keep a 16-bit record number, a 16-bit source base and an 8-bit ROM bank selector in their channel state. Record-number and source-address arithmetic wraps at 16 bits. A useful recognition clue is code that doubles the record number, adds the source base and reads a command or value byte there. The following byte can carry an argument. This suggests [two-byte slots](/indexes/glossary#records-and-pointers), rather than a stream that advances one byte after every read. Confirm the selected bank and the code that updates the record number.

Two-byte spacing does not mean every command reads two bytes or always visits the next slot:

| Reader action | What to check |
| --- | --- |
| Ordinary value or parameter command | Which bytes are read, how they change channel state, and whether the record number advances by one |
| Repeat command with an extra target word | A conditional four-byte form: the extra little-endian 16-bit word gives a byte offset relative to the source base. Shifting it right by one gives the record number, discarding an odd low bit; the final repeat can instead skip that word without reading it |
| Saved marker or loop | The saved record number and repeat counter; their existing values affect the next record |
| End command | It may read only the command byte and mark the channel finished; a nearby end byte alone does not establish a whole sequence's length |

As a synthetic address example, base `0x1000` and record number 2 select byte offset `0x1004`. Advancing one slot selects `0x1006`; advancing past an extra word selects `0x1008`. A branch can select somewhere else. Keep the **bytes actually read**, the **space occupied by a command**, and the **path followed through the sequence** separate. Unknown loop state is not a zero counter.

Similar command readers can use different calculations for ordinary numeric tokens. The following calculations apply to the path with a token below `0xA0` and a low nibble below 12; other token cases need their own handlers. Lookup words and results are 16-bit values; the result keeps the low 16 bits.

| Lookup style | Distinguishing calculation |
| --- | --- |
| Nibble and octave | The low nibble chooses one of 12 entries; a channel flag selects the other half of a table of 24 16-bit words. The high nibble supplies a right shift, followed by subtraction from `0x800`. |
| Full token | The complete token is doubled using eight-bit arithmetic to form a table byte offset. One flagged path adds a second entry before doubling the result. This is not the same calculation applied to a larger table. |

Check those operations in the value consumer, including flags, overflow and exceptional token values. For example, doubling the synthetic byte `0x81` in an eight-bit register gives `0x02`, not `0x102`. Do not assume every word between the lowest and highest reachable offsets is read, or treat that interval as the table's allocated size.

A matching command prefix or jump table is a starting clue. Confirm each command target and numeric calculation separately: a missing handler cannot be supplied from a similar game. To decode a complete sequence, also establish its actual start, bank settings, initial channel and loop state, and every reachable command path. These recognition clues alone do not identify a standard music format, a shared development kit, or a complete playback decoder.

## Saves: separate storage from logical format

[SRAM](/indexes/glossary#sram) and [EEPROM](/indexes/glossary#eeprom) describe storage. The game's field layout, repeated copies, counters and [checksum](/indexes/glossary#checksum-in-a-save) are a separate format. A declared save capacity or a plausible checksum field is a starting clue, not a complete parser.

Follow loading and saving code, compare controlled changes, and connect stored bytes to the RAM values and routines that update them. Establish which copy is selected and what the checksum covers. A prepared save must be labelled as such; a successful edit does not prove that every value in the field's numerical range is valid. See [Save data](/guides/save-data) for per-game findings.

## A practical identification checklist

1. **Identify the exact ROM version.** Record its hash and distinguish file offsets from CPU addresses.
2. **Find the consumer.** Follow code that copies, decodes, draws, plays or loads the candidate data. Record bank settings and any required RAM state.
3. **Recover boundaries.** Establish start, length, count, stride, terminator and exceptions from the reader and caller.
4. **Separate the layers.** Identify the directory or header, compression, decoded resource layout, and display or playback settings independently.
5. **Compare complete results.** Match decoded bytes to a complete observed output. Use a screenshot to check composition and colours, not to substitute for ROM-source identification.
6. **Check more than one distinct entry.** Include nonblank data and differing lengths or attributes where available. Preserve failures and exceptional paths.
7. **State the scope.** Distinguish a candidate, a source-described layout and a fully compared output. Say whether you identified one record, a selected list or a whole bounded family.

A strong result lets another reader find and decode the same bounded resource from the same ROM version. Coverage of one picture, font or list does not establish every asset in the game. [Asset maps](/indexes/asset-maps) provide a way to record the location, format and relationships without distributing the resource bytes.
