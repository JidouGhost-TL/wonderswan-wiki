---
name: swankit-explore
description: Tool reference for identifying WonderSwan ROMs via the public WonderSwan Wiki JSON index, verifying and extracting asset maps, rendering raw tile slices, and splitting hardware PPU layers with swankit.
---

# swankit-explore

## Public WonderSwan Wiki JSON Endpoints

Base URL: `https://jidoughost-tl.github.io/wonderswan-wiki`

| Endpoint | Contents |
| --- | --- |
| `/data/rom-index.json` | Maps lowercase ROM SHA-256 to `slug`, `title`, `publisher`, `color`, `mapper`, `save_def_id`, `asset_count`, `accounted_pct` |
| `/data/asset-maps/<slug>.json` | `formatkit.asset-map.v1` asset map (top-level key: `"entries"`) |
| `/data/rom-maps/<slug>.json` | `wonderswan.rom-cartography.v1` bank map (`summary`, `asset_kinds`, `banks`) |

## 1. Identify ROM & Fetch Maps

```bash
swankit info game.wsc --json
SHA=$(sha256sum game.wsc | awk '{print $1}')

curl -fsSL https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-index.json -o rom-index.json
SLUG=$(python3 -c 'import json,sys; print(json.load(open("rom-index.json"))[sys.argv[1]]["slug"])' "$SHA")

curl -fsSL "https://jidoughost-tl.github.io/wonderswan-wiki/data/asset-maps/$SLUG.json" -o asset-map.json
curl -fsSL "https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-maps/$SLUG.json" -o rom-map.json
```

## 2. Verify & Extract Assets

```bash
swankit map verify game.wsc asset-map.json --json
swankit assets extract game.wsc asset-map.json extracted/ --force --json
```

- Pass `--upright` to `assets extract` on vertical-orientation ROMs to rotate rendered PNGs 90° CCW.
- `assets extract` writes `extracted/index.json` (top-level key `"assets"`, mapping each `id` to extracted `files`, `kind`, `offset`, `codec`, `stored_length`, and `decoded_length`).
- Public wiki maps use top-level key `"entries"` (`formatkit.asset-map.v1`); maps written by `--map-out` use top-level key `"assets"` (`swankit-asset-map/1`). Read either with:

```python
items = doc.get("entries") or doc.get("assets") or []
```

## 3. Render Raw Tile Slices

```bash
swankit tiles game.wsc --format 4bpp-packed --offset 0x1A000 --length 0x2000 --output tiles.png
```

Supported `--format` values: `2bpp`, `4bpp-planar`, `4bpp-packed`.

## 4. Split Hardware PPU Layers

```bash
swankit ppu split --ram ram.bin --ports ports.bin -o layers/ --force --json
```

- `--ram`: WonderSwan Work RAM dump (`>= 16 KiB` Mono or `64 KiB` Color).
- `--ports`: `256`-byte I/O port dump.
- Writes `composite.png`, `bg1.png`, `bg2.png`, and `oam.png` (`224x144` RGBA PNGs with hardware transparency).
