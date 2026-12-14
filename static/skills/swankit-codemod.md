---
name: swankit-codemod
description: Tool reference for assembling 16-bit NEC V30MZ (80186) code with NASM, applying byte-guarded code_mods via swankit assets replace-batch, fixing ROM checksums, and exporting verified IPS patches.
---

# swankit-codemod

## 1. Identify ROM & Fetch Maps

```bash
swankit info game.wsc --json
SHA=$(sha256sum game.wsc | awk '{print $1}')

curl -fsSL https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-index.json -o rom-index.json
SLUG=$(python3 -c 'import json,sys; print(json.load(open("rom-index.json"))[sys.argv[1]]["slug"])' "$SHA")

curl -fsSL "https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-maps/$SLUG.json" -o rom-map.json
curl -fsSL "https://jidoughost-tl.github.io/wonderswan-wiki/data/asset-maps/$SLUG.json" -o asset-map.json
```

- Do not overwrite the final 16 bytes of the ROM (`ROM_SIZE - 0x10 .. ROM_SIZE - 1`), which contain the reset vector, header metadata, and 2-byte cartridge checksum.
- WonderSwan 64 KiB banks are top-aligned ending at bank `0xFF` (`F000:0000`–`F000:FFFF`):
  - `file_offset(bank_FF, off) = ROM_SIZE - 0x10000 + off`
  - `file_offset(bank_XX, off) = ((bank_XX - (0x100 - ROM_SIZE / 0x10000)) * 0x10000) + off`

## 2. Assemble 16-Bit V30MZ (80186) Code with NASM

```nasm
bits 16
cpu 186
org 0xF800

hook:
    push ax
    ; ... V30MZ / 80186 instructions ...
    pop ax
    retf
```

```bash
nasm -f bin hook.asm -o hook.bin
python3 -c 'print(" ".join(f"{b:02X}" for b in open("hook.bin","rb").read()))'
```

## 3. Apply Byte-Guarded `code_mods` via `replace-batch`

Write `spec.json`:

```json
{
  "code_mods": [
    {
      "label": "install_call",
      "offset": "0x1234",
      "bytes": "9A 00 F8 00 F0",
      "expected": "8B 46 04 50 E8"
    },
    {
      "label": "hook_body",
      "offset": "0x0FF800",
      "bytes": "50 58 CB",
      "expected": "FF FF FF"
    },
    {
      "label": "external_patch",
      "patch": "patches/extra.bps"
    }
  ],
  "replacements": [],
  "order": "code-mods-first",
  "allow_overlap": false
}
```

- `"patches"` is an alias for `"code_mods"`; `"from"` is an alias for `"input"` in `"replacements"`.
- `"patch"` entries accept `.ips` or `.bps` (`BPS1`) files.
- `"expected"` rejects the build if source ROM bytes at `"offset"` do not match.
- `"order"` accepts `"code-mods-first"` (default) or `"replacements-first"`.
- `"0x0FF800"` above is `F000:F800` for a **1 MiB** ROM (`ROM_SIZE - 0x10000 + 0xF800`). For other ROM sizes, compute `ROM_SIZE - 0x10000 + offset_in_bank_FF` (e.g., `0x1FF800` for 2 MiB, `0x3FF800` for 4 MiB).

```bash
swankit assets replace-batch game.wsc asset-map.json \
  --spec spec.json -o patched.wsc --map-out patched-map.json --force --json
```

`assets replace-batch` automatically recomputes the final 2 cartridge checksum bytes.

## 4. Verify Checksum & Export IPS Patch

```bash
swankit info patched.wsc --json

# Fix checksum manually if ROM bytes were edited outside assets replace-batch:
swankit checksum patched.wsc --fix --output patched.wsc --force

# Export IPS patch and round-trip verify (patch apply takes PATCH BASE):
swankit patch create game.wsc patched.wsc --output codemod.ips
swankit patch apply codemod.ips game.wsc --output check.wsc
sha256sum patched.wsc check.wsc
```
