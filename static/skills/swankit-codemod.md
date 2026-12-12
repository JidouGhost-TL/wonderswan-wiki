---
name: swankit-codemod
description: Write 16-bit NEC V30MZ (80186) assembly hooks in NASM, locate Bank 0x0F free-space caves from WonderSwan Wiki cartography, apply byte-guarded code_mods via swankit assets replace-batch, and export verified IPS patches compatible with ROM Workbench Tab 5.
---

# WonderSwan V30MZ Assembly Hooks, VWF/Half-Width & Colorization (`swankit`)

Use this skill when writing 16-bit NEC V30MZ (Intel 80186-compatible) assembly hooks for WonderSwan (`.ws`) or WonderSwan Color (`.wsc`) ROMs — such as half-width / variable-width font (VWF) routines, text pointer expansion, debug-menu unlocks, or Mono-to-Color palette hooks.

## Prerequisites

- `swankit` CLI (`v0.2.7+`)
- `nasm` (Netwide Assembler) for assembling 16-bit 80186/V30MZ binaries (`nasm -f bin`)
- Python 3
- User's own legally dumped `.ws` / `.wsc` ROM

---

## Step 1 — Identify ROM & Find Free-Space Caves (Bank `0x0F` / ROM Tail)

> **CLI Fact:** Use `swankit info game.wsc --json` (NOT `swankit rom info`).

```bash
swankit info game.wsc --json
SHA=$(sha256sum game.wsc | awk '{print $1}')

curl -fsSL https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-index.json -o rom-index.json
SLUG=$(python3 -c 'import json,sys; print(json.load(open("rom-index.json"))[sys.argv[1]]["slug"])' "$SHA")

curl -fsSL "https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-maps/$SLUG.json" -o rom-map.json
curl -fsSL "https://jidoughost-tl.github.io/wonderswan-wiki/data/asset-maps/$SLUG.json" -o asset-map.json
```

### Finding Safe Free Space

- On Bandai 2001/2003 mappers, the **last 64 KiB bank (Bank `0x0F`, CPU segment `0xF000`)** is always mapped at `F000:0000..F000:FFFF` (ROM file offset `ROM_SIZE - 0x10000` through `ROM_SIZE - 0x10`, right before the 16-byte cartridge header/footer).
- Inspect `rom-map.json` (or the **Game Vitals** card on the title's Wiki page) for verified `0xFF` / `0x00` free-space caves in Bank `0x0F` or banked code regions.
- Never overwrite the final 16 bytes (`ROM_SIZE - 0x10 .. ROM_SIZE - 1`), which hold the reset jump (`EA ...`), publisher/game IDs, mapper flags, and the 2-byte cartridge checksum.

---

## Step 2 — Assemble 16-Bit V30MZ (80186) Code with NASM

The WonderSwan CPU is a **NEC V30MZ**, instruction-set compatible with **16-bit 80186** (`bits 16`, `cpu 186`).

Example cave routine (`hook.asm`):

```nasm
; hook.asm — Assemble with: nasm -f bin hook.asm -o hook.bin
bits 16
cpu 186
org 0xF800          ; Offset inside Bank 0x0F (segment 0xF000)

vwf_hook:
    push ax
    push bx
    ; ... your V30MZ / 80186 logic here ...
    pop bx
    pop ax
    retf            ; Use ret for near call, retf for far call across banks
```

Assemble and inspect the exact hex bytes:

```bash
nasm -f bin hook.asm -o hook.bin
python3 -c 'print(" ".join(f"{b:02X}" for b in open("hook.bin","rb").read()))'
```

---

## Step 3 — Build a Byte-Guarded `code_mod.json` / `replace-batch` Spec

Always guard every raw byte hunk with **`"expected"`** so `swankit` refuses to patch the wrong ROM revision or a shifted offset!

`spec.json` (works directly with both `swankit assets replace-batch --spec` and **ROM Workbench Tab 5**):

```json
{
  "code_mods": [
    {
      "label": "install_hook_call",
      "offset": "0x1234",
      "bytes": "9A 00 F8 00 F0",
      "expected": "8B 46 04 50 E8"
    },
    {
      "label": "vwf_cave_bank_0f",
      "offset": "0x0FF800",
      "bytes": "50 53 5B 58 CB",
      "expected": "FF FF FF FF FF"
    },
    {
      "label": "optional_external_bps",
      "patch": "patches/extra.bps"
    }
  ],
  "replacements": [
    {
      "id": "font.halfwidth",
      "input": "edited/font.halfwidth.png"
    }
  ],
  "order": "code-mods-first",
  "allow_overlap": false
}
```

### Exact Schema Rules

- `"patches"` is accepted as an alias for `"code_mods"`.
- `"from"` is accepted as an alias for `"input"` in `"replacements"`.
- `"order"`: `"code-mods-first"` (default) or `"assets-first"`.
- `"allow_overlap": false` prevents accidental collisions between code hunks and replaced assets.
- If a `"code_mods"` entry has `"expected"` bytes that do not match the source ROM, the build fails cleanly before writing output.
- To combine with an existing asset map, remember public wiki maps use top-level `"entries"` (`formatkit.asset-map.v1`), while `--map-out` writes top-level `"assets"` (`swankit-asset-map/1`).

---

## Step 4 — Apply, Fix Checksum & Export Verified IPS Patch

Apply the spec with `swankit assets replace-batch` (which automatically recomputes the final 2 cartridge checksum bytes):

```bash
swankit assets replace-batch game.wsc asset-map.json \
  --spec spec.json \
  --output patched.wsc \
  --map-out patched-map.json \
  --json
```

*(If you apply raw bytes outside `assets replace-batch`, always fix the cartridge footer checksum with positional `ROM` first:)*

```bash
swankit checksum patched.wsc --fix --output patched.wsc --force
```

Export an IPS patch (`swankit patch create` outputs `.ips`, NOT `.bps`) and round-trip verify:

```bash
swankit patch create game.wsc patched.wsc --output codemod.ips
swankit patch apply game.wsc codemod.ips --output check.wsc
sha256sum patched.wsc check.wsc
```

---

## Step 5 — Test in ROM Workbench Tab 5 or Emulator

- Load your clean ROM in the WonderSwan Wiki **ROM Workbench** (`https://jidoughost-tl.github.io/wonderswan-wiki/workbench`), open **Tab 5 (Code Mods / Patches)**, and drop your `spec.json` or `codemod.ips` to verify interactively in the browser.
- Cold boot `patched.wsc` in Mesen2 / Mednafen / Ares and verify your hook under debugger breakpoints before shipping `codemod.ips`.
