---
id: how-to-map-a-rom
title: "How to map an unmapped ROM from scratch"
sidebar_label: "Map an unmapped ROM"
slug: /guides/how-to-map-a-rom
---

# How to map an unmapped ROM from scratch

Locate graphics, palettes, codecs, and text in a WonderSwan or WonderSwan Color ROM that has no published `asset-map.json`, write a minimal `formatkit.asset-map.v1` map, and export a verified patch.

By the end of this guide, you will be able to scan an unmapped ROM for format leads, confirm tile and codec boundaries against game code, author a valid `formatkit.asset-map.v1` document with a custom character map, and round-trip an edited asset into an IPS or BPS patch.

## Prerequisites

- **Swankit CLI** from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases) on your `PATH`.
- **Ghidra** with the [WonderSwan extension](https://github.com/JidouGhost-TL/ghidra-wonderswan/releases) (see [Getting started](/guides/getting-started)) to confirm loader routines, bank arithmetic, and pointer tables.
- A **clean backup** of your `.ws` or `.wsc` ROM. Always write patched outputs to new paths.
- A **text editor** and **pixel-art editor** that preserve exact PNG dimensions and palette colors.

---

## 1. Inspect the ROM and scan for leads

Read the cartridge footer and record the ROM's exact byte size and SHA-256 hash. Every `formatkit.asset-map.v1` map binds to these two values.

```sh
swankit info "<rom>" --json
sha256sum "<rom>"
```

Look for `"size_bytes"`, `"color"`, `"orientation"`, and `"checksum_ok"` in the `swankit info` output.

Next, generate candidate locations using either a static scan or a trace-driven draft:

- **Static heuristic scan:** Run `swankit assets search` to collect ranked tile, palette, text, and codec leads across the ROM.

```sh
swankit assets search "<rom>" --output leads.json --json
```

- **Trace-driven draft:** If you already captured execution evidence from Ghidra (snapshots, runtime source groups, and decompile references normalized as `swankit-discovery-evidence/1`), generate a draft map and a sidecar report with `swankit assets discover`.

```sh
swankit assets discover "<rom>" evidence.json \
  -o draft-map.json --report draft-report.json --json
```

Both commands produce **leads**, not proof. They do not establish exhaustive pointer references or safe free space.

---

## 2. Confirm raw tiles, palettes, and codecs

Before adding an entry to your map, verify its start offset, byte length, and format against the game's loading code in Ghidra (see [Getting started](/guides/getting-started) and [Common data formats](/indexes/common-data-formats)).

### Preview raw tile candidates

Render any candidate tile range as a grayscale diagnostic atlas using `swankit tiles`. Set `--format` to `2bpp`, `4bpp-planar`, or `4bpp-packed` to match the hardware mode active when the game uploads the tiles.

```sh
swankit tiles "<rom>" --offset 0x10000 --length 0x400 \
  --format 4bpp-packed --columns 16 --scale 2 --output preview-tiles.png
```

Try different `--columns` widths and `--format` values until 8 × 8 glyphs or sprites align cleanly. Confirm the upload routine in Ghidra to pin the exact start offset, tile count, and palette consumer.

### Test compressed blocks

If the loader decompresses a block before writing to VRAM or Work RAM, write a small `swankit-codec-def/1` file (`codec.json`) naming the matching codec selector and bounds:

```json
{
  "schema": "swankit-codec-def/1",
  "codec": "lzss-12-ext",
  "offset": 65536,
  "length": 512,
  "max_output": 4096,
  "decoded_size": 1024
}
```

Run `swankit extract codec` and compare the entire decoded output against the bytes the game writes to RAM:

```sh
swankit extract codec "<rom>" --def codec.json --output decoded.bin --json
```

Check `"details": { "consumed": ... }` in the JSON output. Use that exact consumed byte count—not the upper bound `length`—as the entry's `size` in your asset map.

---

## 3. Write a minimal asset map

Create a custom character map if your text is not plain Shift-JIS or ASCII. For simple byte-to-character tables, write a tab-separated file (`dialogue.tsv`) with actual tab characters between columns:

```text
bytes	text
01	"A"
02	"B"
03	"C"
20	" "
```

> **Tip:** TSV maps cannot declare control codes or string terminators. If your script uses control opcodes or explicit end markers (such as `0x00`), define a `swankit-charmap/1` JSON file with a `"controls"` array instead and reference it with the same `"file"` field.

Now create `asset-map.json` using the `formatkit.asset-map.v1` schema. The example below maps three assets in a 512 KiB ROM—a 16-color RGB444 palette, a 4bpp packed tile block paired with that palette, and a custom-encoded text block—plus optional `free_space` and pointer `references` for safe relocation:

```json
{
  "schema": "formatkit.asset-map.v1",
  "schema_version": 1,
  "kit": "swankit",
  "media": {
    "kind": "flat-rom",
    "fingerprint": {
      "rom_sha256": "REPLACE_WITH_64_HEX_SHA256_OF_YOUR_ROM"
    },
    "total_bytes": 524288
  },
  "free_space": [
    {
      "offset": 192512,
      "size": 4096,
      "note": "0xFF padding inside bank 2 (same 64 KiB bank as intro_message for 16-bit pointer relocation)"
    }
  ],
  "shared": {
    "charmaps": {
      "dialogue_tbl": {
        "file": "dialogue.tsv"
      }
    }
  },
  "entries": [
    {
      "id": "title_palette",
      "offset": 4096,
      "size": 32,
      "status": "mapped",
      "format_id": "ws.palette.rgb444",
      "mapping": {
        "kind": "raw-image",
        "inner_format": "palette"
      }
    },
    {
      "id": "title_tiles",
      "offset": 65536,
      "size": 1024,
      "status": "mapped",
      "format_id": "ws.tiles.4bpp-packed",
      "mapping": {
        "kind": "raw-image",
        "inner_format": "tiles",
        "relations": {
          "palette": "title_palette"
        },
        "params": {
          "format": {
            "width": 16
          }
        }
      }
    },
    {
      "id": "intro_message",
      "offset": 131072,
      "size": 32,
      "status": "mapped",
      "format_id": "ws.text.custom",
      "references": [
        {
          "at": 131040,
          "width": 2,
          "endian": "le",
          "form": "linear",
          "note": "16-bit pointer inside bank"
        }
      ],
      "mapping": {
        "kind": "opaque",
        "inner_format": "text",
        "opaque_class": "script",
        "relations": {
          "charmap": "dialogue_tbl"
        },
        "params": {
          "references_complete": true
        }
      }
    }
  ]
}
```

Key schema rules to keep in mind:

- **Decimal JSON numbers:** All offsets and sizes in `formatkit.asset-map.v1` JSON are decimal integers (for example, `65536` for `0x10000`).
- **Strict fields:** Unknown fields on the root object, `media`, `free_space[]`, `entries[]`, and `references[]` are rejected.
- **Relocation guardrails:** Omit `"references_complete": true` until you have proven in Ghidra that every pointer to the asset is listed in `references`. Without it, `swankit` refuses to relocate an oversized replacement and only writes in place.
- **Footer safety:** Never include the final 16 bytes of the ROM (`total_bytes - 16` through `total_bytes - 1`) in any entry or `free_space` range.

---

## 4. Validate, extract, replace, and export a patch

### Validate the map against the ROM

Run `swankit map verify` (or `swankit assets verify` for full range, free-space, and pointer-reference checks):

```sh
swankit map verify "<rom>" asset-map.json --json
swankit assets verify "<rom>" asset-map.json --json
```

Expected output:

```json
{
  "assets": 3,
  "errors": [],
  "mapped_bytes": 1088,
  "rom_bytes": 524288
}
```

Confirm `"errors": []` before extracting or editing.

### Extract assets

Export all mapped entries to a new directory. Add `--upright` if `swankit info` reports a vertical-orientation ROM so tile PNGs are rotated upright for editing.

```sh
swankit assets extract "<rom>" asset-map.json extracted --json
```

Swankit writes `extracted/title_palette.png`, `extracted/title_tiles.png`, `extracted/intro_message.txt`, `extracted/intro_message.codes.tsv`, and `extracted/index.json`.

### Edit and replace an asset

Edit `extracted/intro_message.txt` (or `extracted/title_tiles.png`), then write the updated ROM, paired map, and IPS patch in one command (repeat `--upright` when replacing vertical-orientation tile PNGs extracted with `--upright`):

```sh
swankit assets replace "<rom>" asset-map.json \
  --id intro_message \
  --from extracted/intro_message.txt \
  --text-framing lf \
  -o patched.wsc \
  --map-out patched-map.json \
  --ips my-mod.ips \
  --json
```

Always keep `patched.wsc` paired with `patched-map.json` if you plan to run additional replacements. Swankit automatically recomputes the 16-bit cartridge footer checksum.

To generate a standalone IPS or BPS (`BPS1`) patch between any clean ROM and patched ROM later, run `swankit patch create`:

```sh
swankit patch create "<rom>" patched.wsc --format bps --output my-mod.bps
```

Passing a `.bps` output path (or `--format bps`) emits a `BPS1` patch with built-in CRC-32 validation; omit `--format` with a `.ips` path for IPS. Both `swankit patch apply` and `swankit assets replace-batch` accept `.ips` and `.bps` inputs.

---

## Verify it worked

Replay your patch onto a clean copy of the original ROM, confirm the output matches `patched.wsc` byte-for-byte, and verify the patched ROM against its updated map:

```sh
swankit patch apply my-mod.ips "<rom>" --output replayed.wsc
sha256sum patched.wsc replayed.wsc
swankit assets verify patched.wsc patched-map.json --json
swankit info patched.wsc --json
```

Expected results:

- `sha256sum` prints identical hashes for `patched.wsc` and `replayed.wsc`.
- `swankit assets verify` returns `"errors": []`.
- `swankit info` reports `"checksum_ok": true`.

Boot `patched.wsc` in Mesen 2 or Ares to confirm the edited graphics or text render cleanly in-game.

---

## Troubleshooting

| Problem | Cause | Fix |
|---|---|---|
| `map verify` fails with a ROM SHA-256 or size mismatch | `media.fingerprint.rom_sha256` or `media.total_bytes` does not match the input ROM | Re-run `sha256sum "<rom>"` and `swankit info "<rom>" --json` and update `media`. |
| `assets verify` reports a reference mismatch | The bytes at `references[].at` do not encode the entry's `offset` under `width`/`endian`/`form` | Check the pointer encoding in Ghidra and add `shift` or `add` if the game stores a shifted or header-relative value. |
| `assets replace` refuses an oversized edit | The new payload exceeds the entry's `size` (or `reserved_capacity`), and relocation is not enabled | Shorten the edit to fit, or prove all pointers in Ghidra, add `references` + `"references_complete": true`, and declare verified `free_space`. |
| Tile PNG looks garbled or striped | Wrong pixel depth or layout (`2bpp` vs `4bpp-planar` vs `4bpp-packed`) | Check the PPU display mode in Ghidra and re-test with `swankit tiles --format`. |
| Trailing carriage return disappears after `.txt` replacement | Default `.txt` import strips trailing CRLF | Pass `--text-framing lf` to strip only the single framing LF added on extract. |

---

## Related

- [Common data formats and how to identify them](/indexes/common-data-formats)
- [WonderSwan architecture for modders](/guides/wonderswan-architecture)
- [Getting started with Ghidra](/guides/getting-started)
- [How to mod graphics and text with Swankit](/guides/how-to-mod-graphics-and-text)
- [Asset maps index](/indexes/asset-maps)
