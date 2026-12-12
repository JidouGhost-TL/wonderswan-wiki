---
name: swankit-translate
description: Tool reference for extracting WonderSwan assets, editing text and RGBA PNGs, applying atomic replace-batch specs, verifying checksums, and round-trip verifying IPS patches with swankit.
---

# swankit-translate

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
- `assets extract` does not write a manifest file; read `asset-map.json` directly (`doc.get("entries") or doc.get("assets")`).

## 2. Edit Text & Graphics

- **Text:** Respect each entry's encoded byte length and charmap/encoding. Default `.txt` import strips one optional trailing LF/CR; pass `--text-framing lf` to strip only one optional trailing LF.
- **Inspecting `.bin` regions as tiles:** If a region extracts as `.bin`, render it with `swankit tiles game.wsc --format 2bpp|4bpp-planar|4bpp-packed --offset 0x... --length 0x... --output check.png`.
- **Editing extracted PNGs:** `assets extract` outputs **RGBA PNGs** with `(0, 0, 0, 0)` as color-0 transparency. Keep exact dimensions and use only existing in-palette colors so `approximated_pixels` stays `0`:

```python
from PIL import Image

im = Image.open("extracted/asset.png").convert("RGBA")
w, h = im.size
colors = sorted(set(im.getdata()))
px = im.load()

src_col = (255, 51, 0, 255)
dst_col = (170, 0, 0, 255)
for y in range(h):
    for x in range(w):
        if px[x, y] == src_col:
            px[x, y] = dst_col

assert im.size == (w, h)
im.save("edited/asset.png", format="PNG")
```

## 3. Replace Single Asset or Batch (`replace-batch`)

Single asset:

```bash
swankit assets replace game.wsc asset-map.json \
  --id ASSET_ID --from edited/asset.png \
  -o patched.wsc --map-out patched-map.json --force --json
```

Batch spec (`edits.json`):

```json
{
  "code_mods": [
    {"label": "nop_check", "offset": "0x1234", "bytes": "90 90", "expected": "74 05"},
    {"label": "hook", "patch": "patches/hook.bps"}
  ],
  "replacements": [
    {"id": "ASSET_ID_1", "input": "edited/asset.png"},
    {"id": "ASSET_ID_2", "input": "edited/text.txt"}
  ],
  "order": "code-mods-first",
  "allow_overlap": false
}
```

- `"from"` is an alias for `"input"`; `"patches"` is an alias for `"code_mods"`.
- `"expected"` guards raw byte hunks and rejects the build if source ROM bytes do not match.

```bash
swankit assets replace-batch game.wsc asset-map.json \
  --spec edits.json -o patched.wsc --map-out patched-map.json --force --json
```

Both `assets replace` and `assets replace-batch` automatically recompute the final 2 cartridge checksum bytes.

## 4. Verify & Export IPS Patch

```bash
swankit info patched.wsc --json
swankit assets verify patched.wsc patched-map.json --json

# Fix checksum manually if ROM bytes were edited outside assets replace:
swankit checksum patched.wsc --fix --output patched.wsc --force

# Export IPS patch and round-trip verify (note: patch apply takes PATCH BASE):
swankit patch create game.wsc patched.wsc --output patch.ips
swankit patch apply patch.ips game.wsc --output check.wsc
sha256sum patched.wsc check.wsc
```
