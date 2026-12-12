---
name: swankit-translate
description: End-to-end WonderSwan / WonderSwan Color fan translation and graphics/palette modding workflow using swankit, Python Pillow indexed PNG editing, replace-batch specs, and verified IPS patch export.
---

# WonderSwan Fan Translation & Graphic/Palette Modding (`swankit`)

Use this skill to translate text, edit indexed tile graphics or RGB444 palettes, rebuild a patched WonderSwan (`.ws`) or WonderSwan Color (`.wsc`) ROM, and export a verified distributable `.ips` patch on a standard laptop.

## Prerequisites

- `swankit` CLI (`v0.2.7+`)
- Python 3 + Pillow (`pip install pillow`)
- User's own legally dumped `.ws` / `.wsc` ROM (never distribute ROMs; distribute only `.ips` patches)

---

## Step 1 — Identify ROM & Extract Assets

> **CLI Fact:** Always use `swankit info game.wsc` (NOT `swankit rom info`).

```bash
swankit info game.wsc --json
SHA=$(sha256sum game.wsc | awk '{print $1}')

# Look up slug from public WonderSwan Wiki index
curl -fsSL https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-index.json -o rom-index.json
SLUG=$(python3 -c 'import json,sys; print(json.load(open("rom-index.json"))[sys.argv[1]]["slug"])' "$SHA")

curl -fsSL "https://jidoughost-tl.github.io/wonderswan-wiki/data/asset-maps/$SLUG.json" -o asset-map.json
swankit map verify game.wsc asset-map.json --json

# Extract all mapped assets (add --upright for vertical/tate ROMs)
swankit assets extract game.wsc asset-map.json extracted/ --force --json
```

### Important Schema & Extraction Rules

- `swankit assets extract` does **NOT** create `extracted/manifest.json` — read `asset-map.json` directly.
- Public wiki `asset-maps/<slug>.json` uses `formatkit.asset-map.v1` (top-level key **`"entries"`**), whereas `swankit assets replace --map-out patched-map.json` writes `swankit-asset-map/1` (top-level key **`"assets"`**). Always parse with:
  ```python
  items = doc.get("entries") or doc.get("assets") or []
  ```

---

## Step 2 — Text Editing & Font / Charmap Safety

1. Decoded text assets extract as UTF-8 `.txt` files under `extracted/`.
2. **Respect byte budgets:** Keep each translated string at or below the original encoded byte length (unless relocating pointers via code mods).
3. **Font / Custom Charmap Safety:** If a `ws.text.*` entry extracts as `.bin` or shows repeating 2-color hex patterns (`0x77`, `0x79`, `0x97`, `0x99`), inspect it as tiles before editing:
   ```bash
   swankit tiles game.wsc --format 4bpp-packed --offset 0x... --length 0x... --output check.png
   ```
   It may be a bitmap font, with the real text stored in an adjacent custom-charmap table.

---

## Step 3 — Pure-Python Pillow Indexed-PNG Editing (Zero Approximated Pixels)

You do **not** need Photoshop, Aseprite, or an external image suite to edit WonderSwan tiles or palettes. Preserve the exact dimensions, indexed `"P"` mode, palette table, and index `0` (hardware transparency) so `swankit assets replace` reports `0` approximated pixels:

```python
from PIL import Image

im = Image.open("extracted/title.tiles.png")
assert im.mode == "P", f"Expected indexed PNG, got {im.mode}"
w, h = im.size
pal = im.getpalette()  # flat [R0, G0, B0, R1, G1, B1, ...]
px = im.load()

# Example 1: Recolor an in-palette pixel index (NEVER overwrite index 0 = transparency)
for y in range(h):
    for x in range(w):
        if px[x, y] == 2:
            px[x, y] = 3

# Example 2: Tweak palette entry 1 (indices 3..5 in flat list; keep index 0 untouched)
pal[3:6] = [240, 200, 48]  # RGB444-friendly multiples of 16/17
im.putpalette(pal)

assert im.size == (w, h) and im.mode == "P"
im.save("edited/title.tiles.png", format="PNG")
```

> **Tip:** WonderSwan Color uses 12-bit RGB444 (`0..15` per channel). Using RGB values that are multiples of `17` (`0x00, 0x11, 0x22, ..., 0xFF`) ensures exact round-trip color fidelity with zero quantization drift.

---

## Step 4 — Rebuild with `swankit assets replace-batch`

For single-asset quick tests, use `swankit assets replace`:

```bash
swankit assets replace game.wsc asset-map.json \
  --id title.palettes.11-13 \
  --from edited/title.palettes.11-13.png \
  -o patched.wsc \
  --map-out patched-map.json \
  --json
```

For multi-asset translations (text + graphics + optional code mods), use **`swankit assets replace-batch --spec spec.json`**:

```json
{
  "code_mods": [
    {"label": "nop_check", "offset": "0x1234", "bytes": "90 90", "expected": "74 05"},
    {"label": "hook", "patch": "patches/hook.bps"}
  ],
  "replacements": [
    {"id": "title.tiles", "input": "edited/title.tiles.png"},
    {"id": "script.intro", "input": "edited/script.intro.txt"}
  ],
  "order": "code-mods-first",
  "allow_overlap": false
}
```

> **Schema Notes:**
> - `"from"` is accepted as an alias for `"input"`.
> - `"patches"` is accepted as an alias for `"code_mods"`.
> - Raw byte hunks **reject the build** if `"expected"` does not match the source ROM bytes — always include `"expected"`!

Run the batch build:

```bash
swankit assets replace-batch game.wsc asset-map.json \
  --spec spec.json \
  --output patched.wsc \
  --map-out patched-map.json \
  --json
```

Verify `"approximated_pixels": 0` and `"warnings": []` in the JSON output.

---

## Step 5 — Checksum & Verified IPS Patch Export

1. **Footer Checksum:** `swankit assets replace` and `swankit assets replace-batch` **already recompute the final 2 cartridge checksum bytes automatically**. If you ever modify ROM bytes manually outside `assets replace`, fix the checksum with (positional `ROM` first!):
   ```bash
   swankit checksum patched.wsc --fix --output patched.wsc --force
   ```
2. **Create IPS Patch:** `swankit patch create` natively outputs **IPS** (`.ips`), **NOT** `.bps`:
   ```bash
   swankit patch create game.wsc patched.wsc --output translation.ips
   ```
3. **Round-Trip Verification:** Apply the IPS patch back onto the clean original ROM and confirm the SHA-256 matches `patched.wsc` byte-for-byte:
   ```bash
   swankit patch apply game.wsc translation.ips --output check.wsc
   sha256sum patched.wsc check.wsc
   ```

Both hashes **must** be identical before sharing `translation.ips`.
