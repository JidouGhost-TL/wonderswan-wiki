---
name: swankit-saves
description: Tool reference for detecting, decoding, editing, repairing checksums, and verifying WonderSwan SRAM and EEPROM save files with swankit.
---

# swankit-saves

## 1. Back Up Save & Resolve Definition ID

Work on a copy:

```bash
cp original.sram original.sram.bak
cp original.sram work.sram
```

Look up `save_def_id` from ROM SHA-256 via `rom-index.json`:

```bash
SHA=$(sha256sum game.wsc | awk '{print $1}')
curl -fsSL https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-index.json -o rom-index.json
python3 -c 'import json,sys; print(json.load(open("rom-index.json"))[sys.argv[1]].get("save_def_id"))' "$SHA"
```

Or probe a save file directly:

```bash
swankit detect work.sram --json
```

Pass the explicit definition ID (rather than `auto`) when writing, since multiple titles and cartridge vs. internal EEPROM (`.ieep`) files can share identical sizes.

## 2. Decode Save & Inspect Fields

```bash
swankit save decode "$DEF" work.sram --json
```

Inspect the decoded field indices, types, and checksum status in the JSON output.

## 3. Edit a Field

```bash
swankit save set "$DEF" work.sram \
  --field INDEX --value JSON_VALUE \
  --output edited.sram --json
```

Optional flags:
- `--all-copies`: update all mirrored copies in a copy group together.
- `--no-repair`: disable automatic repair while keeping validation active.
- `--skip-validation`: bypass semantic range/type validation.
- `--context JSON`: pass extra decode/encode context when required by a definition.

Byte-array fields require JSON array syntax (for example `--value '[0]'` or `--value '[1,0]'`).

## 4. Repair Checksum & Re-Verify

```bash
swankit save fix "$DEF" damaged.sram --output repaired.sram --json
swankit save decode "$DEF" edited.sram --json
```
