---
name: swankit-translate
description: Tool reference for extracting WonderSwan assets with swankit, translating baked-in graphic text with img-tl, applying atomic replace-batch specs, verifying checksums, and round-trip verifying IPS patches.
---

# swankit-translate

## Tools

- `swankit` (latest release from https://github.com/JidouGhost-TL/swankit/releases)
- `img-tl` (`pip install img-tl` for offline deterministic rendering, or `pip install "img-tl[gemini]"` for optional Gemini detection/redraw)

## 1. Identify ROM, Fetch Asset Map & Extract

```bash
swankit info game.wsc --json
SHA=$(sha256sum game.wsc | awk '{print $1}')

curl -fsSL https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-index.json -o rom-index.json
SLUG=$(python3 -c 'import json,sys; print(json.load(open("rom-index.json"))[sys.argv[1]]["slug"])' "$SHA")

curl -fsSL "https://jidoughost-tl.github.io/wonderswan-wiki/data/asset-maps/$SLUG.json" -o asset-map.json
swankit map verify game.wsc asset-map.json --json
swankit assets extract game.wsc asset-map.json extracted/ --force --json
```

- Add `--upright` on vertical-orientation ROMs (rotates PNGs 90° CCW on extract and 90° CW on replace).
- `assets extract` writes `extracted/index.json` with `"assets"` as a **JSON array** of objects (`[{"id", "kind", "files", "offset", "codec", ...}]`). Public wiki `asset-map.json` uses `"entries"` (array of objects with `"id"` and `"format_id"`); `--map-out` maps use `"assets"`.

## 2. Edit Text Assets

### Record-Level Multi-String Editing (`.strings.json`)

For delimited multi-string text banks, export structured records with exact byte budgets (defaults to `00` NUL terminator; pass `--terminator ff` or `--terminator ffff` for 1- or 2-byte custom terminators):

```bash
swankit assets strings game.wsc asset-map.json --id TEXT_ASSET_ID [--terminator HEX] --output edited/text.strings.json --force --json
```

Pass the edited `.strings.json` directly as `--from` / `"input"` in `assets replace` or `assets replace-batch`:
- Inspect decoded records before editing — skip magic headers, build dates, URLs, or already-English debug text. On Shift-JIS banks, check whether the font renders 1-byte ASCII or requires full-width Latin (`Ａ–Ｚ`).
- Partial `records` arrays (matched by `index`) leave all untouched records bit-for-bit identical.
- `mode: "in-place"` (default): rejects any record whose encoded length exceeds `max_bytes`, and auto-pads shorter strings (`"pad": "nul"` default or `"space"`, overrideable per record) so internal pointer offsets never shift.
- `mode: "sequential"`: packs variable-length records back-to-back; hands off to whole-asset relocation (`free_space` + `references_complete`) if the bank grows past `stored_length`.
- `mode: "repack"`: packs variable-length records, delegates placement/relocation, and rewrites optional `pointer_table: { offset, width, endian, base }`.

### Flat `.txt` Editing & `.bin` Inspection

- Default `.txt` import strips one optional trailing LF/CR; pass `--text-framing lf` to strip only one optional trailing LF.
- If a region extracts as `.bin`, inspect it as tiles with:
  ```bash
  swankit tiles game.wsc --format 2bpp|4bpp-planar|4bpp-packed --offset 0x... --length 0x... --output check.png
  ```

## 3. Translate Graphic Assets with `img-tl`

`swankit assets extract` writes **RGBA PNGs** (color-0 may be transparent `(0, 0, 0, 0)` or opaque depending on the asset; sample the actual pixel values from the extracted PNG). Use `img-tl` to erase and re-render baked-in text while preserving exact pixel dimensions and leaving all pixels outside declared regions bit-for-bit identical.

### Offline Deterministic Rendering (`pip install img-tl`)

Create a sibling `<stem>.tl.json` beside `<stem>.png` (the sidecar basename must match the PNG basename, and every region object requires `"jp"` even when providing `"en"` directly). Sample exact `#RRGGBB` colors from the extracted PNG, set `"crisp": true` for 1-bit pixel edges, and use `"erase_method": "clear"` + `"alpha_policy": "replace"` for transparent sprite/UI text:

```json
{
  "image": "menu.png",
  "regions": [
    {
      "id": "start",
      "box": [16, 12, 96, 20],
      "jp": "はじめから",
      "en": "NEW GAME",
      "method": "render",
      "erase_method": "solid",
      "erase_color": "#000000",
      "fill": "#FFFFFF",
      "align": "center",
      "fit": "shrink",
      "crisp": true
    }
  ]
}
```

Key sidecar fields:
- `box`: `[x, y, w, h]` (`w > 0`, `h > 0`).
- `erase_method`: `"solid"` (uses `erase_color` or perimeter median), `"edge-fill"`, `"clear"` (transparent plate), or `"nano"` (generative).
- `alpha_policy`: `"preserve"` (default) or `"replace"` (required for transparent text sprites).
- `fit`: `"clip"` or `"shrink"` (steps `font_px` down to 5px floor until text fits).
- `crisp`: `true` disables antialiasing for pixel-art output.
- `orientation`: `"horizontal"` or `"vertical"`; `rotate`: `0 | 90 | 180 | 270`.

Run `img-tl`:

```bash
# Single image (writes original filename into edited/, verifies 0 edits outside boxes, emits JSON summary)
img-tl run extracted/menu.tl.json -o edited/ --verify --json

# Optional offline style fitting before running
img-tl auto-style extracted/menu.tl.json --plate-erase solid

# Folder batch workflow
img-tl run-dir extracted/ -r -o edited/ --verify --json
img-tl status extracted/ -r --output-dir edited/ --json
img-tl review-sheet extracted/ -r --output-dir edited/ -o review.html
```

### Optional Generative Logos / Detection (`pip install "img-tl[gemini]"`, requires `GEMINI_API_KEY` or `--env PATH`)

```bash
img-tl detect extracted/title.png --write-sidecar --auto-style --env ~/.config/img-tl/.env
img-tl run extracted/title.tl.json --env ~/.config/img-tl/.env \
  --candidates --variations 2 -o edited/ --review takes.html --verify --json
```

- `method`: `"nano-oneshot"` (single-pass erase+redraw) or `"nano-twostep"` (separate erase + redraw; override models via `--model` / `--erase-model`).
- `notes`: art-direction prompt string for `nano-*` regions.
- `candidates`: list of methods (e.g. `["nano-oneshot", "nano-twostep"]`) compared when `--candidates` is passed.
- `variation`: 1-based take index pinned after comparing `--variations N` in `--review takes.html` (takes are embedded in `takes.html` and cached in `.imgtl-cache/`).
- Transparent logos: set `"alpha_policy": "replace"`, `"backdrop": "#FF00FF"` (or `"#00FF00"`), `"backdrop_despill": true`, `"upscale": 2` (or `4`), `"crisp": true`.
- Regions with `"en": ""` are skipped by default unless `--allow-empty` is passed. Pass `--json` to `run` / `run-dir` for a machine-readable `img-tl.run/1` summary (`regions_rendered`, `changed_inside`, `changed_outside`, `verified`).
- 24-bit generative redraws normally produce non-zero `approximated_pixels` during `swankit` palette quantization; re-extract from `patched.wsc` to inspect the final quantized PNG.

## 4. Replace Assets (`assets replace` / `assets replace-batch`)

### Composed Screen / Tilemap Edits

When editing a composed tilemap screen PNG directly (instead of a raw tileset), audit shared vs. unique tiles first with `assets tile-usage`, then pass `--allocate` when replacing the tilemap ID so edited cells on shared tiles receive fresh tile slots:

```bash
swankit assets tile-usage game.wsc asset-map.json --id TILEMAP_ID [--upright] --json
swankit assets replace game.wsc asset-map.json \
  --id TILEMAP_ID --from edited/screen.png \
  -o patched.wsc --map-out patched-map.json --allocate [--upright] --force --json
```

### Single Asset

```bash
swankit assets replace game.wsc asset-map.json \
  --id ASSET_ID --from edited/menu.png \
  -o patched.wsc --map-out patched-map.json [--upright] --force --json
```

### Batch Spec (`edits.json`)

```json
{
  "code_mods": [
    {"label": "nop_check", "offset": "0x1234", "bytes": "90 90", "expected": "74 05"},
    {"label": "hook", "patch": "patches/hook.bps"}
  ],
  "replacements": [
    {"id": "ASSET_ID_1", "input": "edited/menu.png", "upright": false},
    {"id": "ASSET_ID_2", "input": "edited/text.txt"}
  ],
  "order": "code-mods-first",
  "allow_overlap": false
}
```

- `"from"` is an alias for `"input"`; `"patches"` is an alias for `"code_mods"`.
- `"expected"` guards raw byte hunks and rejects the build if source ROM bytes do not match.
- On vertical-orientation ROMs extracted with `--upright`, pass `--upright` to `replace` / `replace-batch` (or set `"upright": true` per replacement entry) so PNGs rotate 90° CW back to native tile orientation automatically.

```bash
swankit assets replace-batch game.wsc asset-map.json \
  --spec edits.json -o patched.wsc --map-out patched-map.json [--upright] [--allocate] --force --json
```

Both `assets replace` and `assets replace-batch` automatically recompute the final 2 cartridge checksum bytes. Check `"approximated_pixels"` and `"warnings"` in the JSON output.

## 5. Verify & Export IPS Patch

```bash
swankit info patched.wsc --json
swankit assets verify patched.wsc patched-map.json --json

# Manual checksum fix if ROM bytes were edited outside assets replace:
swankit checksum patched.wsc --fix --output patched.wsc --force

# Export IPS patch and round-trip verify (patch apply takes PATCH BASE):
swankit patch create game.wsc patched.wsc --output patch.ips
swankit patch apply patch.ips game.wsc --output check.wsc
sha256sum patched.wsc check.wsc
```
