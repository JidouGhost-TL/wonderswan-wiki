---
id: how-to-mod-graphics-and-text
title: "How to mod graphics and text with Swankit"
sidebar_label: "How to mod graphics and text"
slug: /guides/how-to-mod-graphics-and-text
---

# How to mod graphics and text with Swankit

This guide walks through two complete, reproducible ROM mods on [Hunter × Hunter: Sorezore no Ketsui](/titles/hunter-x-hunter-sorezore-no-ketsui#graphics-and-text) using [Swankit](/guides/swankit): recoloring the title logo palette and editing the opening dialogue box, then exporting each edit as a small distributable [IPS patch](/indexes/glossary#ips-patch) and verifying it on a clean copy of the ROM.

:::tip Before you start
Always keep an unmodified backup of your ROM and write all outputs to new paths. Install the latest Swankit CLI from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases) (see [Getting started with Swankit](/guides/swankit-getting-started)), or try the [Browser Workbench](/workbench) for quick visual inspection and patching.
:::

- [1. Verify your ROM and extract mapped assets](#1-verify-your-rom-and-extract-mapped-assets)
- [2. Mod a title graphic palette and export an IPS patch](#2-mod-a-title-graphic-palette-and-export-an-ips-patch)
- [3. Mod an opening dialogue string and export an IPS patch](#3-mod-an-opening-dialogue-string-and-export-an-ips-patch)
- [4. Share and replay your IPS patch](#4-share-and-replay-your-ips-patch)
- [5. Next steps: modern Swankit workflows](#5-next-steps-modern-swankit-workflows)

---

## 1. Verify your ROM and extract mapped assets

Download `asset-map.json` from the game's [Graphics and text](/titles/hunter-x-hunter-sorezore-no-ketsui#graphics-and-text) section (for the retail ROM with CRC32 `d0b20c5a`, SHA-256 `49fa53e71ce4c6c1904b0ec0053ce8c004b2683d65d81367ae9cb7d79ee8aaa4`).

Check the cartridge header and confirm that every entry in the asset map matches your ROM:

```sh
swankit info "<rom>" --json
swankit map verify "<rom>" "asset-map.json" --json
```

Partial `verify` JSON output:

```json
{
  "assets": 4259,
  "by_kind": {
    "font": [131072, 2],
    "palette": [11232, 78],
    "text": [1133748, 3972],
    "tilemap": [58088, 136],
    "tiles": [399884, 71]
  },
  "errors": [],
  "mapped_bytes": 1729072,
  "rom_bytes": 4194304
}
```

Extract all mapped assets into a new folder:

```sh
swankit assets extract "<rom>" "asset-map.json" "extracted" --json
```

Palettes and tile sheets are written as PNGs, and dialogue scripts are decoded to UTF-8 `.txt` files using the game's charmap (`word-dialog-1`).

---

## 2. Mod a title graphic palette and export an IPS patch

In `extracted/`, `title.palettes.11-13.png` (128×24, three 16-color WonderSwan Color RGB444 palette rows) controls the colors of the **HUNTER × HUNTER** title logo:

- **Row 0 (palette 11):** top `HUNTER` lettering (blue gradient)
- **Row 1 (palette 12):** inverted reflection beneath the logo (aqua gradient)
- **Row 2 (palette 13):** crimson `×` / `決` accents (indices 1–5) and white/grey subtitle shading

Edit a copy of `title.palettes.11-13.png` in any pixel-art editor — keeping the exact 128×24 dimensions and 8×8 swatch grid — and save it as `title.palettes.11-13.mod.png`. In the example below, rows 0 and 1 are shifted from blue/aqua to warm gold/crimson, and indices 1–5 of row 2 are shifted from crimson to turquoise while leaving the greyscale subtitle colors untouched.

Write the edited palette back into a new ROM, update the map, and emit an IPS patch in one step:

```sh
swankit assets replace "<rom>" "asset-map.json" \
  --id title.palettes.11-13 \
  --from "title.palettes.11-13.mod.png" \
  -o "<patched-gfx>" \
  --map-out "mod-gfx-map.json" \
  --ips "title-palette-mod.ips" \
  --json
```

Swankit encodes the RGB444 palette in place at ROM offset `0xBDA0`, reports zero approximated pixels, and recomputes the cartridge footer checksum automatically:

```json
{
  "actions": [
    "title.palettes.11-13: in place at 0xbda0, 96 of 96 stored bytes",
    "footer checksum 0x7277"
  ],
  "approximated_pixels": 0,
  "warnings": []
}
```

Verify the modified ROM against its updated map:

```sh
swankit assets verify "<patched-gfx>" "mod-gfx-map.json" --json
```

Booting the original ROM and the IPS-patched ROM in Mesen 2 (2× scale):

<table>
<tbody>
<tr>
  <td align="center"><b>Before (original ROM)</b><br /><a href="/images/modding-howtos/hxh-title-before.png"><img src="/images/modding-howtos/hxh-title-before.png" width="224" alt="Hunter x Hunter: Sorezore no Ketsui original title screen" /></a></td>
  <td align="center"><b>After (<code>title-palette-mod.ips</code>, 100 bytes)</b><br /><a href="/images/modding-howtos/hxh-title-after.png"><img src="/images/modding-howtos/hxh-title-after.png" width="224" alt="Hunter x Hunter: Sorezore no Ketsui modded title screen palette" /></a></td>
</tr>
</tbody>
</table>

---

## 3. Mod an opening dialogue string and export an IPS patch

In `extracted/`, `text.s370000.txt` (ROM offset `0x370000`, 440 stored bytes) is the first dialogue scene shown right after selecting **はじめから** (New Game) on the title menu. Its first page reads:

```text
{F9-1 0000}{F9-0 000c}ハンタ－しけんのけっか
ゴン、クラピカ、レオリオ
は、みごとごうかく。
```

Keep the leading control codes (`{F9-1 0000}{F9-0 000c}`) and the rest of the file intact. Because the game's built-in font and charmap include uppercase `A–Z`, `0–9`, and full-width space (`　`), you can replace the first three lines with English text of the same length (33 characters total, up to 12 characters per line) and save as `text.s370000.mod.txt`:

```text
{F9-1 0000}{F9-0 000c}HUNTER　EXAM
GON　KURAPIKA
ALL　PASSED
```

> **Size-safety guardrail:** Because this map does not declare free-space relocation references for `text.s370000`, Swankit refuses any edit that exceeds 440 stored bytes (for example, adding one extra character reports `needs 442 stored bytes but has 440`) rather than overwriting adjacent ROM data. Keep in-place text edits at or below the original byte length.

Re-encode the text into a new ROM and generate an IPS patch:

```sh
swankit assets replace "<rom>" "asset-map.json" \
  --id text.s370000 \
  --from "text.s370000.mod.txt" \
  -o "<patched-text>" \
  --map-out "mod-text-map.json" \
  --ips "opening-text-mod.ips" \
  --json
```

JSON output:

```json
{
  "actions": [
    "text.s370000: in place at 0x370000, 440 of 440 stored bytes",
    "footer checksum 0x698c"
  ],
  "approximated_pixels": 0,
  "warnings": []
}
```

Verify the modified ROM against `mod-text-map.json`:

```sh
swankit assets verify "<patched-text>" "mod-text-map.json" --json
```

Booting the original ROM and the IPS-patched ROM past **はじめから** in Mesen 2 (2× scale):

<table>
<tbody>
<tr>
  <td align="center"><b>Before (original ROM)</b><br /><a href="/images/modding-howtos/hxh-text-before.png"><img src="/images/modding-howtos/hxh-text-before.png" width="224" alt="Hunter x Hunter: Sorezore no Ketsui original opening dialogue" /></a></td>
  <td align="center"><b>After (<code>opening-text-mod.ips</code>, 201 bytes)</b><br /><a href="/images/modding-howtos/hxh-text-after.png"><img src="/images/modding-howtos/hxh-text-after.png" width="224" alt="Hunter x Hunter: Sorezore no Ketsui modded English opening dialogue" /></a></td>
</tr>
</tbody>
</table>

---

## 4. Share and replay your IPS patch

An IPS patch stores only the changed byte ranges (100 bytes for the title palette mod, 201 bytes for the opening text mod) and contains no copyrighted ROM data. If you chained several edits into a single modified ROM, you can also generate an IPS diff directly between the original and final ROMs:

```sh
swankit patch create "<rom>" "<patched>" --output "my-mod.ips" --json
```

Always test your distributable patch by replaying it onto a clean copy of the original ROM and confirming that the resulting SHA-256 matches `<patched>` byte-for-byte:

```sh
swankit patch apply "my-mod.ips" "<rom>" --output "<replayed>" --json
sha256sum "<patched>" "<replayed>"
```

To chain multiple asset edits in sequence, pass the previous step's `<patched>` ROM and `--map-out` JSON into the next `swankit assets replace` call, or apply all edits in one atomic pass with `swankit assets replace-batch`.

---

## 5. Next steps: modern Swankit workflows

Once you are comfortable with single-asset swaps, Swankit includes higher-level commands for full translation and modding projects:

- **Structured text banks (`assets strings`):** Export delimited multi-string text banks to JSON with exact per-record byte budgets, edit only the strings you want, and pass the `.strings.json` file back to `assets replace` or `assets replace-batch`:
  ```sh
  swankit assets strings "<rom>" "asset-map.json" --id "<text-id>" --output "edited/text.strings.json" --json
  ```
- **Vertical-orientation ROMs (`--upright`):** Pass `--upright` to `assets extract`, `assets replace`, and `assets replace-batch` so vertical WonderSwan screens are rotated 90° CCW for normal editing and rotated 90° CW automatically on re-import.
- **Shared-tile safety (`assets tile-usage` and `--allocate`):** Before editing a composed tilemap screen PNG, inspect which tiles are shared with other screens using `swankit assets tile-usage`, and pass `--allocate` to `assets replace` so new tiles are allocated into free tile slots instead of corrupting shared artwork.
- **Atomic batch builds (`assets replace-batch`):** Combine multiple graphic/text replacements and byte-guarded V30MZ `code_mods` in a single JSON spec so your entire mod builds deterministically in one command. See [How to mod V30MZ code](/guides/how-to-mod-code) and the [Translation & Graphics skill](/guides/agents/translate).
- **Automated graphic text translation (`img-tl`):** Use [`img-tl`](https://pypi.org/project/img-tl/) alongside extracted PNGs to erase Japanese menu/title text and render crisp pixel-aligned English labels (with box-boundary verification) before passing the edited PNGs back to Swankit.

---

[Swankit overview](/guides/swankit) · [Asset guide](/guides/swankit-assets) · [Translation Starter Guides](/guides/translation) · [How to mod V30MZ code](/guides/how-to-mod-code) · [How to apply a patch](/guides/how-to-apply-a-patch)
