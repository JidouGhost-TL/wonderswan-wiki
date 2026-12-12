---
name: swankit-saves
description: Safely back up, detect, decode, edit, repair checksums, and round-trip verify WonderSwan and WonderSwan Color save files across 193 titles using swankit save commands.
---

# WonderSwan Save File Inspection, Editing & Checksum Repair (`swankit`)

Use this skill to inspect, edit, or repair cartridge SRAM / cartridge EEPROM / console internal EEPROM (`.ieep`) save files for 193 WonderSwan & WonderSwan Color titles using `swankit`.

## Safety Rules (Always Follow First)

1. **Always back up the original save first** and work only on a copy:
   ```bash
   cp original.sram original.sram.bak
   cp original.sram work.sram
   ```
2. **Never mix up cartridge saves and console internal EEPROM (`.ieep`):** They can have the exact same file size (e.g., `128 B` or `2048 B`). Always confirm which medium the file came from before editing or repairing.
3. **Use an explicit definition ID for writes:** Auto-detection can match multiple games that share a save size. Pass the confirmed bundled definition ID to `save decode`, `save set`, and `save fix`.

---

## Step 1 — Find the Bundled Save Definition ID

### Option A: Look up from the ROM's SHA-256 (Most Reliable)

```bash
SHA=$(sha256sum game.wsc | awk '{print $1}')
curl -fsSL https://jidoughost-tl.github.io/wonderswan-wiki/data/rom-index.json -o rom-index.json
python3 -c '
import json, sys
entry = json.load(open("rom-index.json")).get(sys.argv[1], {})
print("Title:", entry.get("title"))
print("save_def_id:", entry.get("save_def_id"))
' "$SHA"
```

### Option B: Probe the Save File Directly

```bash
swankit detect work.sram --json
```

Review the candidate list and pick the exact definition matching both the game and the save medium (cartridge SRAM/EEPROM vs. console internal EEPROM).

---

## Step 2 — Decode & Verify Checksums Before Editing

```bash
DEF="<save_def_id>"
swankit save decode "$DEF" work.sram --json
```

Inspect the JSON output:
- Check per-record `"valid"` and `"checksum_ok"` flags.
- Note that unused slots in naturally played saves can legitimately show invalid/empty checksums while populated slots are valid.
- Record the exact numeric field index (`--field`) and current value/type of the field you want to edit.

---

## Step 3 — Edit a Field Safely

```bash
swankit save set "$DEF" work.sram \
  --field <INDEX> \
  --value <VALUE> \
  --output edited.sram \
  --json
```

### Important `save set` Details

- **Byte-array fields:** Some fields expect a JSON byte array (e.g. `--value '[0]'` or `--value '[1,0]'`) instead of a plain integer. `swankit` rejects plain numbers for byte-array fields.
- **Mirrored save copies (`--all-copies`):** Many WonderSwan games store 2 or 3 redundant copies of a save record. If a definition defines a copy group, pass `--all-copies` so every mirrored copy and its checksum are updated together:
  ```bash
  swankit save set "$DEF" work.sram \
    --field <INDEX> \
    --value <VALUE> \
    --all-copies \
    --output edited.sram \
    --json
  ```
- **Validation & Repair Flags:**
  - By default, `save set` validates declared ranges/types and runs the definition's checksum/repair rules.
  - `--no-repair` disables automatic repair while keeping validation active (required on a few titles such as *Mobile WonderGate* text encoding).
  - `--skip-validation` bypasses semantic checks — use **only** on experimental copies.

---

## Step 4 — Repair a Damaged Save Checksum

If a save file has a broken checksum (for example, after a manual hex edit or corrupted transfer):

```bash
swankit save fix "$DEF" damaged.sram --output repaired.sram
```

Always decode `repaired.sram` afterward and compare fields against the original before booting it in an emulator or flash cartridge.

---

## Step 5 — Post-Edit Verification & Round-Trip Restore

```bash
# 1. Re-decode the edited save and confirm checksum_ok + updated value
swankit save decode "$DEF" edited.sram --json
```

2. Close your emulator, place `edited.sram` in the emulator's save directory, and **cold boot** the game.
3. Confirm the edited value appears in-game, then save in-game and cold boot again to verify persistence.
4. To roll back cleanly at any time, replace the save with `original.sram.bak` and confirm byte-exact match (`sha256sum`).
