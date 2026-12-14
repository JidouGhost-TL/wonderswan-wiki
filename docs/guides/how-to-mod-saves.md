---
id: how-to-mod-saves
title: "How to mod saves with Swankit"
sidebar_label: "How to mod saves"
slug: /guides/how-to-mod-saves
---

# How to mod saves with Swankit

This guide shows how to back up a natural WonderSwan or WonderSwan Color save, decode it, edit a tested field with the [Swankit CLI](/guides/swankit), verify the result in an emulator, and restore your original backup.

:::tip Want a visual editor instead of the command line?
Use the **[Browser Workbench](/workbench)** to drop your `.sram`, `.eeprom`, or `.ieep` save file right in your browser, inspect fields, edit values, and repair checksums locally via WebAssembly — no installation required.
:::

## Prerequisites

- **Swankit CLI** installed from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases) (see [Getting started with Swankit](/guides/swankit-getting-started)).
- A **copy of a natural save backup** from your emulator or flash cartridge. Keep the original untouched.
- **Know your save file type:**
  - `.sram` — cartridge battery-backed SRAM (typically 8–256 KiB).
  - `.eeprom` — cartridge serial EEPROM (typically 128 B–2 KiB).
  - `.ieep` — console built-in internal EEPROM (128 B–2 KiB; shared across games that store profiles/scores on the console itself).

> **Before you edit:** Every bundled Swankit save definition can decode and verify saves, but only the fields listed under [Tested edits](/guides/swankit-saves#tested-edits) have been verified for editing in-game. Always work on a **copy** of a natural save backup and keep the original untouched.

- [1. Standard save-editing workflow](#1-standard-save-editing-workflow)
- [2. Mirrored saves (`--all-copies`) and validation guardrails](#2-mirrored-saves---all-copies-and-validation-guardrails)
- [3. Verified Before / After examples](#3-verified-before--after-examples)
  - [Final Fantasy IV (cartridge SRAM)](#final-fantasy-iv-cartridge-sram)
  - [Kidou Senshi Gundam Vol. 1: Side 7 (cartridge SRAM)](#kidou-senshi-gundam-vol-1-side-7-cartridge-sram)
  - [Trump Collection 2 (console internal EEPROM)](#trump-collection-2-console-internal-eeprom)
  - [Nihon Pro Mahjong Renmei Kounin: Tetsuman (`--all-copies` mirrored SRAM)](#nihon-pro-mahjong-renmei-kounin-tetsuman---all-copies-mirrored-sram)

---

## 1. Standard save-editing workflow

1. **Back up your natural save.** Export the save from your emulator or flash cartridge and keep a read-only backup (`save.bak`). Keep cartridge saves (`.sram` / `.eeprom`) and console internal EEPROM backups (`.ieep`) separate — they can share the same file size.
2. **Identify and decode the save before editing.** Check the game's save page in [Save data](/guides/save-data) for its bundled definition ID and save medium (or run `swankit detect` on a working copy), then decode it:

```sh
cp "save.bak" "save.work"
swankit detect "save.work" --json
swankit save decode "<definition>" "save.work" --json
```

Expected `detect` output (partial JSON):

```json
{
  "size_bytes": 32768,
  "candidates": [
    {
      "definition": "Final_Fantasy_IV_Japan",
      "medium": "sram",
      "valid": true
    }
  ]
}
```

Expected `save decode` output (partial JSON):

```json
{
  "checksum_ok": true,
  "valid": true,
  "fields": [
    { "index": 11, "name": "play time hours", "value": 0 }
  ]
}
```

Confirm that `"checksum_ok": true` and `"valid": true` appear before modifying anything.

3. **Apply a tested edit.** Pass the field index (`--field`), the new value (`--value`), and a new output path (`--output`). Swankit writes the updated bytes and recomputes any record checksums automatically:

```sh
swankit save set "<definition>" "save.work" \
  --field <index> --value <value> \
  --output "save.edited" --json
```

4. **Verify the edited save with `save decode`.** Confirm that the target field changed and all checksums still pass:

```sh
swankit save decode "<definition>" "save.edited" --json
```

5. **Boot in your emulator or flash cartridge.** Load `save.edited` with a cold boot and check the changed value in-game.
6. **Restore your backup whenever needed.** Putting `save.bak` back restores the original state byte-for-byte.

---

## 2. Mirrored saves (`--all-copies`) and validation guardrails

- **Mirrored save copies (`--all-copies`):** Many WonderSwan games store two or three redundant copies of a save record (for example, primary copy A, mirror copy B, and a working buffer). If you edit only one copy, the game may ignore it or overwrite it from another copy on boot. When a definition declares a copy group, pass `--all-copies` to update every grouped copy and recompute every copy's checksum together:

```sh
swankit save set "<definition>" "save.work" \
  --field <index> --value <value> \
  --all-copies --output "save.edited" --json
```

- **Built-in validation constraints:** `swankit save set` refuses out-of-range values (such as hours above `99` in *Final Fantasy IV*), wrong JSON types (fields expecting a byte array like `[0]` reject plain integers), unreadable/empty records, and edits that would leave the save invalid after repair. Keep validation enabled for normal use; `--skip-validation` is only for experimental copies, and `--no-repair` disables automatic repair while keeping validation active.

---

## 3. Verified Before / After examples

Each pair below was verified by a 3-way cold boot in Mesen 2 (unmodified backup → Swankit-edited save → restored backup matching the unmodified run byte-for-byte). Screenshots are 2× integer-scaled. All four definitions and `--all-copies` are included in current [Swankit releases](https://github.com/JidouGhost-TL/swankit/releases).

### Final Fantasy IV (cartridge SRAM)

Edit field `11` (`play time hours`, valid range `0–99`) from `0` to `1` on [Final Fantasy IV](/titles/final-fantasy-iv#save-data). Swankit updates byte `0x426D` and recomputes the suspend checksum at `0x798C`:

```sh
swankit save decode "Final_Fantasy_IV_Japan" "save.sram" --json
swankit save set "Final_Fantasy_IV_Japan" "save.sram" \
  --field 11 --value 1 --output "edited.sram" --json
swankit save decode "Final_Fantasy_IV_Japan" "edited.sram" --json
```

<table>
<tbody>
<tr>
  <td align="center"><b>Before (<code>TIME 00:07</code>)</b><br /><a href="/images/modding-howtos/save-ff4-before.png"><img src="/images/modding-howtos/save-ff4-before.png" width="224" alt="Final Fantasy IV suspend screen showing TIME 00:07" /></a></td>
  <td align="center"><b>After (<code>TIME 01:07</code>)</b><br /><a href="/images/modding-howtos/save-ff4-after.png"><img src="/images/modding-howtos/save-ff4-after.png" width="224" alt="Final Fantasy IV suspend screen showing TIME 01:07" /></a></td>
</tr>
</tbody>
</table>

### Kidou Senshi Gundam Vol. 1: Side 7 (cartridge SRAM)

Edit field `3` (`episode`) from `2` (`SIDE 7`) to `3` (`LUNA II`) on [Kidou Senshi Gundam Vol. 1: Side 7](/titles/kidou-senshi-gundam-vol-1-side-7#save-data). Swankit updates byte `0x31` and recomputes the record checksum at `0x10E`:

```sh
swankit save decode "Kidou_Senshi_Gundam_Vol_1_-_Side_7_Japan" "save.sram" --json
swankit save set "Kidou_Senshi_Gundam_Vol_1_-_Side_7_Japan" "save.sram" \
  --field 3 --value 3 --output "edited.sram" --json
swankit save decode "Kidou_Senshi_Gundam_Vol_1_-_Side_7_Japan" "edited.sram" --json
```

<table>
<tbody>
<tr>
  <td align="center"><b>Before (<code>SIDE 7</code>, episode 2)</b><br /><a href="/images/modding-howtos/save-gundam-side7-before.png"><img src="/images/modding-howtos/save-gundam-side7-before.png" width="224" alt="Kidou Senshi Gundam Vol. 1: Side 7 map on SIDE 7" /></a></td>
  <td align="center"><b>After (<code>LUNA II</code>, episode 3)</b><br /><a href="/images/modding-howtos/save-gundam-side7-after.png"><img src="/images/modding-howtos/save-gundam-side7-after.png" width="224" alt="Kidou Senshi Gundam Vol. 1: Side 7 map on LUNA II" /></a></td>
</tr>
</tbody>
</table>

### Trump Collection 2 (console internal EEPROM)

[Trump Collection 2: Bottom-Up Teki Sekai Isshuu no Tabi](/titles/trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi#save-data) stores its campaign state in the console's internal EEPROM (`.ieep`), not cartridge SRAM. Always name the definition explicitly when working with internal EEPROM backups. Edit field `6` (`country`, byte `0x10`) from `0` (`IN JAPAN`) to `1` (`IN CHINA`):

```sh
swankit save decode "Trump_Collection_2_-_Bottom-Up_Teki_Sekaiisshuu_no_Tabi_Japan_Rev_1" "console.ieep" --json
swankit save set "Trump_Collection_2_-_Bottom-Up_Teki_Sekaiisshuu_no_Tabi_Japan_Rev_1" "console.ieep" \
  --field 6 --value 1 --output "edited.ieep" --json
swankit save decode "Trump_Collection_2_-_Bottom-Up_Teki_Sekaiisshuu_no_Tabi_Japan_Rev_1" "edited.ieep" --json
```

<table>
<tbody>
<tr>
  <td align="center"><b>Before (<code>IN JAPAN</code>)</b><br /><a href="/images/modding-howtos/save-trump2-before.png"><img src="/images/modding-howtos/save-trump2-before.png" width="224" alt="Trump Collection 2 command screen IN JAPAN" /></a></td>
  <td align="center"><b>After (<code>IN CHINA</code>)</b><br /><a href="/images/modding-howtos/save-trump2-after.png"><img src="/images/modding-howtos/save-trump2-after.png" width="224" alt="Trump Collection 2 command screen IN CHINA" /></a></td>
</tr>
</tbody>
</table>

### Nihon Pro Mahjong Renmei Kounin: Tetsuman (`--all-copies` mirrored SRAM)

[Nihon Pro Mahjong Renmei Kounin: Tetsuman](/titles/nihon-pro-mahjong-renmei-kounin-tetsuman#save-data) keeps three copies of its option block (copy A, copy B, and a working record). Passing `--all-copies` updates `opt_bgm` (field `12`) from `1` (`有り`, on) to `0` (`無し`, off) across all three offsets (`0x1A`, `0x1EE`, `0x1E9E`) and recomputes all three checksums (`0x1E2`, `0x3B6`, `0x2066`):

```sh
swankit save decode "Nihon_Pro_Mahjong_Renmei_Kounin_-_Tetsuman_Japan_Rev_2" "save.sram" --json
swankit save set "Nihon_Pro_Mahjong_Renmei_Kounin_-_Tetsuman_Japan_Rev_2" "save.sram" \
  --field 12 --value 0 --all-copies --output "edited.sram" --json
swankit save decode "Nihon_Pro_Mahjong_Renmei_Kounin_-_Tetsuman_Japan_Rev_2" "edited.sram" --json
```

<table>
<tbody>
<tr>
  <td align="center"><b>Before (<code>BGM 有り</code>)</b><br /><a href="/images/modding-howtos/save-tetsuman-before.png"><img src="/images/modding-howtos/save-tetsuman-before.png" width="224" alt="Nihon Pro Mahjong Tetsuman options showing BGM 有り" /></a></td>
  <td align="center"><b>After (<code>BGM 無し</code>, <code>--all-copies</code>)</b><br /><a href="/images/modding-howtos/save-tetsuman-after.png"><img src="/images/modding-howtos/save-tetsuman-after.png" width="224" alt="Nihon Pro Mahjong Tetsuman options showing BGM 無し" /></a></td>
</tr>
</tbody>
</table>

---

[Swankit overview](/guides/swankit) · [Save guide](/guides/swankit-saves) · [Save data index](/guides/save-data) · [Real-game CLI examples](/guides/swankit-examples)
