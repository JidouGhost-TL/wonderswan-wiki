---
id: how-to-mod-code
title: "How to mod V30MZ code with NASM and Swankit"
sidebar_label: "How to mod V30MZ code"
slug: /guides/how-to-mod-code
---

# How to mod V30MZ code with NASM and Swankit

Assemble a 16-bit V30MZ (80186) hook, translate Ghidra bank addresses to physical ROM offsets, and apply byte-guarded code patches alongside asset edits in one deterministic build.

By the end of this guide, you will be able to convert any WonderSwan bank address to a `.ws`/`.wsc` file offset, assemble a `CALLF`/`RETF` hook with NASM, and ship a verified IPS or BPS patch using `swankit assets replace-batch`.

## Prerequisites

- **Swankit CLI** from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases) (see [Getting started with Swankit](/guides/swankit-getting-started)).
- **NASM** (`nasm` on your `PATH`) for assembling 16-bit 80186/V30MZ machine code.
- **Ghidra** with the [WonderSwan extension](/guides/installation) (or another V30MZ disassembler) to inspect the target routine and find free space.
- An **unmodified backup** of your `.ws` or `.wsc` ROM. Always write patched outputs to new paths.

---

## 1. Convert bank addresses to physical ROM file offsets

WonderSwan cartridges are **top-aligned** in 64 KiB (`0x10000`-byte) banks, with the final 64 KiB of the ROM always assigned to bank `0xFF` (linear segment `F000:0000`–`F000:FFFF`). Because cartridges vary in size, the physical file offset of any bank depends on `ROM_SIZE`:

```text
num_banks   = ROM_SIZE / 0x10000
first_bank  = 0x100 - num_banks        # (e.g., 0xF0 for 1 MiB, 0xC0 for 4 MiB)
file_offset = ((bank - first_bank) * 0x10000) + offset_in_bank
```

Equivalently, for the fixed linear region `LIN_4000` through `LIN_F000` (`4000:0000`–`F000:FFFF`):

```text
# For bank 0xFF (LIN_F000, segment F000):
file_offset = ROM_SIZE - 0x10000 + offset_in_bank

# For any LIN_x000 block (where x = 4..F, bank = 0xF0 + x):
file_offset = ROM_SIZE - ((0x10 - x) * 0x10000) + offset_in_bank
```

### Quick-reference table by ROM size

| ROM size | `num_banks` | `first_bank` (8-bit bank selector) | `LIN_F000` (`bank 0xFF`) file base | Example: `F000:F800` file offset |
|---|---:|---:|---:|---:|
| 512 KiB (`0x080000`) | 8 | `0xF8` | `0x070000` | `0x07F800` |
| 1 MiB (`0x100000`) | 16 | `0xF0` | `0x0F0000` | `0x0FF800` |
| 2 MiB (`0x200000`) | 32 | `0xE0` | `0x1F0000` | `0x1FF800` |
| 4 MiB (`0x400000`) | 64 | `0xC0` | `0x3F0000` | `0x3FF800` |

### Ghidra block names to bank numbers

| Ghidra memory block | Bank number | File offset formula |
|---|---|---|
| `LIN_F000` (`F000:off`) | `0xFF` | `ROM_SIZE - 0x10000 + off` |
| `LIN_E000` (`E000:off`) | `0xFE` | `ROM_SIZE - 0x20000 + off` |
| `ROM_xx` (`0000:off` in data overlay) | `0xXX` (0-based physical block) | `(0xXX * 0x10000) + off` |
| `ROM0_BANK_00xx` (`2000:off`) | `0xXX` | `((0xXX - first_bank) * 0x10000) + off` |
| `ROM1_BANK_00xx` (`3000:off`) | `0xXX` | `((0xXX - first_bank) * 0x10000) + off` |

Check your ROM's exact size first with `swankit info`:

```sh
swankit info "<rom>" --json
```

Look for `"size_bytes"` (for example, `1048576` = `0x100000` = 1 MiB).

---

## 2. Find safe free space

Place your new hook routine in an unused padding region (usually `0xFF` or `0x00` fill) inside a bank that is already mapped when your hook runs—`LIN_F000` (bank `0xFF`) is always mapped at segment `0xF000`.

You can locate free space in two ways:

1. **In Ghidra:** Run the bundled [`WSFillRun`](/guides/scripts) script or search for long runs of `0xFF`/`0x00` bytes at the end of `LIN_F000` or another fixed `LIN_` block. Confirm no code or data cross-references point into the region.
2. **From the wiki's `rom-map.json`:** Look up your ROM's SHA-256 in `/data/rom-index.json`, download `/data/rom-maps/<slug>.json`, and inspect its `"free_space"` ranges (see [Public JSON API](/guides/swankit#public-json-api-asset-maps--save-ids)).

:::caution Protect the 16-byte cartridge footer
Never overwrite the final 16 bytes of the ROM (`ROM_SIZE - 0x10` through `ROM_SIZE - 1`, i.e., `F000:FFF0`–`F000:FFFF`). Those bytes store the hardware reset vector (`EA ...`), publisher/color/size/mapper metadata, and the 2-byte cartridge checksum.
:::

---

## 3. Assemble a 16-bit V30MZ hook with NASM

The WonderSwan CPU is a NEC **V30MZ**, which is instruction-set compatible with the 16-bit Intel **80186** (`bits 16` and `cpu 186` in NASM).

### Handling displaced instructions safely

A far call (`CALLF seg:off`, opcode `9A`) is **5 bytes** long. When you patch a call site in the original routine:

1. Count the exact byte length of the complete instructions you overwrite (at least 5 bytes). Never split an instruction in half.
2. Pad any leftover bytes (e.g., if the overwritten instructions total 6 or 7 bytes) with `NOP` (`90`).
3. Replay the displaced instructions inside your hook (preserving registers and flags with `push`/`pop` as needed), then return with `retf`.

Example `hook.asm` placed at `F000:F800`:

```nasm
bits 16
cpu 186
org 0xF800

hook:
    ; Replay the displaced instructions from the call site
    mov ax, [bp+0x04]
    push ax

    ; Custom logic (example: clamp or transform AX)
    cmp ax, 0x000A
    jb .done
    mov ax, 0x000A

.done:
    retf
```

Assemble `hook.asm` into raw machine code and print the hex bytes:

```sh
nasm -f bin hook.asm -o hook.bin
python3 -c 'print(" ".join(f"{b:02X}" for b in open("hook.bin","rb").read()))'
```

Expected output:

```text
8B 46 04 50 3D 0A 00 72 03 B8 0A 00 CB
```

For the 5-byte `CALLF 0xF000:0xF800` at the call site, little-endian encoding is:

```text
9A 00 F8 00 F0
```

(`9A` = `CALLF`, `00 F8` = offset `0xF800`, `00 F0` = segment `0xF000`).

---

## 4. Apply byte-guarded `code_mods` via `replace-batch`

Rather than patching bytes manually with a hex editor, describe your code patches in a JSON spec and apply them with `swankit assets replace-batch`.

Why use `replace-batch` for code mods?

- **Byte guards (`expected`):** Swankit checks that the original ROM contains the exact bytes listed in `"expected"` at `"offset"` before writing `"bytes"`. If you accidentally pass the wrong ROM revision or a miscalculated offset, the build fails immediately instead of producing a broken ROM.
- **Overlap protection (`allow_overlap: false`):** Prevents two code mods—or a code mod and a graphic/text replacement—from silently clobbering each other.
- **Atomic code + asset builds:** You can combine V30MZ `code_mods` (inline hex or external `.ips`/`.bps` files) and graphic/text `replacements` in a single spec, and Swankit recomputes the cartridge footer checksum automatically.

Create `spec.json` (assuming a 1 MiB ROM where `F000:F800` maps to file offset `0x0FF800`):

```json
{
  "code_mods": [
    {
      "label": "install_hook_call",
      "offset": "0x0F1234",
      "expected": "8B 46 04 50 90",
      "bytes": "9A 00 F8 00 F0"
    },
    {
      "label": "hook_body",
      "offset": "0x0FF800",
      "expected": "FF FF FF FF FF FF FF FF FF FF FF FF FF",
      "bytes": "8B 46 04 50 3D 0A 00 72 03 B8 0A 00 CB"
    }
  ],
  "replacements": [],
  "order": "code-mods-first",
  "allow_overlap": false
}
```

You can also include an external `.ips` or `.bps` patch inside `"code_mods"`:

```json
{ "label": "external_patch", "patch": "patches/extra.bps" }
```

Apply the spec against your ROM and its `asset-map.json`:

```sh
swankit assets replace-batch "<rom>" "asset-map.json" \
  --spec spec.json -o "<patched>" --map-out "patched-map.json" --force --json
```

---

## 5. Verify checksum and export an IPS/BPS patch

Confirm the cartridge footer checksum is valid, export a distributable patch, and verify that replaying the patch onto a clean ROM reproduces `<patched>` byte-for-byte:

```sh
swankit info "<patched>" --json
swankit checksum "<patched>" --fix --output "<patched>" --force
swankit patch create "<rom>" "<patched>" --output "my-codemod.ips"
swankit patch apply "my-codemod.ips" "<rom>" --output "<replayed>"
sha256sum "<patched>" "<replayed>"
```

Expected output:

- `swankit info` reports `"checksum_ok": true`.
- `sha256sum` prints identical hashes for `<patched>` and `<replayed>`.

Boot `<patched>` in Mesen 2 or Ares and exercise the hooked code path to verify behavior in-game.

---

## Troubleshooting

| Problem | Cause | Fix |
|---|---|---|
| `replace-batch` fails with an `expected` byte mismatch | Wrong ROM revision, or bank-to-file-offset math used the wrong `ROM_SIZE` | Check `swankit info "<rom>" --json` for `"size_bytes"` and recalculate `file_offset` using the table in Step 1. |
| Game crashes or hangs immediately after `CALLF` | Displaced instruction was split mid-instruction, or `CALLF` target segment/offset byte order is swapped | Verify the overwritten bytes end on an instruction boundary, pad leftovers with `90`, and check little-endian `9A <off_lo> <off_hi> <seg_lo> <seg_hi>`. |
| Hook runs once, then corrupts stack or returns to garbage | Hook used `RET` (`C3`) instead of `RETF` (`CB`), or left an extra word on the stack | End far-called hooks with `retf`, and balance every `push`/`pop` before returning. |
| Cartridge fails to boot on real hardware or strict emulators | Footer checksum was not updated, or bytes in `ROM_SIZE - 0x10..ROM_SIZE - 1` were overwritten | Keep all patches below `ROM_SIZE - 0x10` and run `swankit checksum --fix`. |

## Related

- [Ghidra Getting Started (Memory Map & ROM Banks)](/guides/getting-started#memory-map)
- [How to mod graphics and text](/guides/how-to-mod-graphics-and-text)
- [Translation Starter Guides](/guides/translation) (real-world V30MZ VWF/half-width ASM kits)
- [AI Agent Skill: V30MZ Code Mods (`swankit-codemod`)](/guides/agents/codemod)
