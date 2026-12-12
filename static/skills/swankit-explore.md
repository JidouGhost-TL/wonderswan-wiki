---
name: swankit-explore
description: Identify any WonderSwan or WonderSwan Color ROM by SHA-256, fetch its public cartography and asset map from WonderSwan Wiki, extract mapped graphics/text/palettes, inspect unknown tile regions, and capture hardware PPU layer X-rays with swankit.
---

# WonderSwan ROM Exploration, Cartography & PPU X-Ray (`swankit`)

Use this skill when inspecting a user-supplied WonderSwan (`.ws`) or WonderSwan Color (`.wsc`) ROM on a local machine using only `swankit`, Python 3, and the public WonderSwan Wiki JSON API.

## Prerequisites

- `swankit` CLI (`v0.2.7+` recommended; [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases))
- `curl` + `python3` (or `jq`)
- User's own legally dumped `.ws` / `.wsc` ROM (never redistribute ROMs)

## Public WonderSwan Wiki JSON API

Base URL: `https://jidoughost-tl.github.io/wonderswan-wiki`

| Endpoint | Purpose |
| --- | --- |
| `/data/rom-index.json` | Maps lowercase ROM SHA-256 -> `slug`, `title`, `publisher`, `color`, `mapper`, `save_def_id`, `asset_count`, `accounted_pct` |
| `/data/asset-maps/<slug>.json` | Full `formatkit.asset-map.v1` asset map (tiles, palettes, tilemaps, fonts, text, audio) |
| `/data/rom-maps/<slug>.json` | Full `wonderswan.rom-cartography.v1` ROM bank map, code/data breakdown, and free-space caves |

---

## Step 1 — Inspect the ROM & Look Up Its Wiki Slug

> **CLI Fact:** The command is `swankit info <rom>` — **NOT** `swankit rom info`.

```bash
# 1. Inspect header, mapper, color flag, and footer checksum
swankit info game.wsc --json

# 2. Compute SHA-256 (Linux: sha256sum, macOS: shasum -a 256)
SHA=$(sha256sum game.wsc | awk '{print $1}')
echo "ROM SHA-256: $SHA"

# 3. Look up title metadata in the public Wiki index
curl -fsSL https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-index.json -o rom-index.json
python3 -c '
import json, sys
idx = json.load(open("rom-index.json"))
entry = idx.get(sys.argv[1])
if not entry:
    sys.exit("ROM SHA-256 not found in rom-index.json (check revision/header)")
print(json.dumps(entry, indent=2))
' "$SHA"
```

Note the `slug` field (for example, `hunter-x-hunter-sorezore-no-ketsui`).

---

## Step 2 — Fetch Cartography & Asset Map, Then Verify

```bash
SLUG="<slug-from-step-1>"
BASE="https://jidoughost-tl.github.io/wonderswan-wiki/data"

curl -fsSL "$BASE/asset-maps/$SLUG.json" -o asset-map.json
curl -fsSL "$BASE/rom-maps/$SLUG.json" -o rom-map.json

# Verify every mapped offset and length against your ROM
swankit map verify game.wsc asset-map.json --json
```

Confirm `"errors": []` before proceeding.

---

## Step 3 — Extract All Mapped Assets

```bash
swankit assets extract game.wsc asset-map.json extracted/ --force --json
```

### Critical Extraction Facts

1. **Vertical (Tate) ROMs:** If `swankit info` reports vertical orientation (or tiles look rotated 90°), add `--upright`:
   ```bash
   swankit assets extract game.wsc asset-map.json extracted/ --upright --force --json
   ```
2. **No `extracted/manifest.json`:** `swankit assets extract` does **NOT** create `extracted/manifest.json`. Always read `asset-map.json` directly to map asset IDs, kinds, offsets, and filenames.
3. **Two Asset-Map Schemas:**
   - Public wiki `asset-maps/<slug>.json` uses schema `formatkit.asset-map.v1` with top-level key **`"entries"`**.
   - Maps written by `swankit assets replace --map-out patched-map.json` use schema `swankit-asset-map/1` with top-level key **`"assets"`**.
   - Always write scripts defensively:
     ```python
     import json
     doc = json.load(open("asset-map.json"))
     items = doc.get("entries") or doc.get("assets") or []
     ```

---

## Step 4 — Inspect Unknown Tile Regions & Catch Misclassified Fonts

If a `ws.text.*` entry extracts as a raw `.bin` file, or its hex bytes look like repeating 2-color nibbles (`0x77`, `0x79`, `0x97`, `0x99`, etc.), **do not assume it is compressed text** — it may actually be a 4bpp bitmap font, with the real dialogue text stored in an adjacent custom-charmap table!

Render any raw ROM slice directly as tiles to check visually:

```bash
swankit tiles game.wsc \
  --format 4bpp-packed \
  --offset 0x1A000 \
  --length 0x2000 \
  --output check.png
```

Common WonderSwan tile formats to try:
- `4bpp-packed` (WonderSwan Color packed mode)
- `4bpp-planar` (WonderSwan Color planar mode)
- `2bpp-planar` (Mono WonderSwan / 2bpp Color)

---

## Step 5 — Hardware PPU X-Ray (`swankit ppu split`)

When you need to know whether a menu, HUD, or dialogue box lives on `BG1`, `BG2`, or `OAM` sprites:

1. Capture internal RAM (`64 KiB` / `0x10000` bytes) and I/O ports (`256 B` / `0x100` bytes) on the target frame from your emulator (e.g., Mesen2 Lua script dumping `wsWorkRam` to `ram.bin` and `wsPort` to `ports.bin`).
2. Split all hardware layers into transparent RGBA PNGs:

```bash
swankit ppu split --ram ram.bin --ports ports.bin -o layers/ --json
```

Outputs in `layers/`:
- `composite.png` — full PPU-composited frame
- `bg1.png` — `BG1` scrolling tilemap with true hardware alpha
- `bg2.png` — `BG2` tilemap + clip window with true hardware alpha
- `oam.png` — `OAM` sprites with flip flags, priority, and sprite window

---

## Quick Verification Checklist

- [ ] `swankit info game.wsc --json` succeeded and ROM SHA-256 matched `rom-index.json`
- [ ] `swankit map verify game.wsc asset-map.json --json` reported `"errors": []`
- [ ] Scripts read `asset-map.json` directly using `doc.get("entries") or doc.get("assets")`
- [ ] Vertical ROMs extracted with `--upright`
- [ ] Suspicious `.bin` text entries visually checked with `swankit tiles`
