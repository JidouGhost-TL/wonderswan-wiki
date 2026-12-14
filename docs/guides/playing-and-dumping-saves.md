---
id: playing-and-dumping-saves
title: "Playing WonderSwan games and managing saves"
sidebar_label: "Playing and managing saves"
slug: /guides/playing-and-dumping-saves
---

# Playing WonderSwan games and managing saves

Set up a WonderSwan emulator, map horizontal and vertical (tate) controls, locate and back up cartridge and console save files, and prepare patched ROMs and SRAM backups for FlashMasta hardware.

## Prerequisites

- A legally obtained WonderSwan (`.ws`) or WonderSwan Color (`.wsc`) ROM image.
- One of the recommended emulators installed on your system:
  - **Mesen 2** (Windows, Linux, macOS) — high accuracy, built-in debugger, and the emulator used for the *Tested in Mesen 2* checks on this wiki.
  - **Ares** (Windows, Linux, macOS) — multi-system accuracy-focused emulator with WonderSwan and WonderSwan Color support.
  - **RetroArch** with the **Beetle Cygne** (`mednafen_wswan`) core (Windows, Linux, macOS, mobile, handhelds).

## Prepare your ROM files

1. **Unzip compressed archives.** Extract `.ws` or `.wsc` files out of any `.zip` or `.7z` archives into a dedicated ROM folder. Although some emulators can boot zipped ROMs, patchers, checksum tools, and flash cartridges require raw `.ws` / `.wsc` files.
2. **Keep an unmodified backup.** Store your original ROMs in a separate backup folder before applying any `.bps` or `.ips` patches.
3. **Verify the file extension.** Standard WonderSwan monochrome cartridges use `.ws`; WonderSwan Color cartridges use `.wsc`.

## Configure controls and vertical (tate) orientation

The WonderSwan has two directional clusters (**X1–X4** on the left and **Y1–Y4** on the right), plus **A**, **B**, and **Start**. Because players rotate the handheld 90° counterclockwise for vertical (tate) games such as *Gunpey*, *Rhyme Rider Kerorican*, or *Judgement Silversword*, bind both clusters before playing:

| Hardware input | Horizontal (landscape) role | Vertical (tate) role | Suggested keyboard / gamepad mapping |
|---|---|---|---|
| **X1–X4** | Primary D-pad (Up/Right/Down/Left) | Face / action buttons (right hand) | D-pad or Arrow keys / Left stick |
| **Y1–Y4** | Secondary buttons / camera / sub-actions | Primary D-pad (left hand when rotated) | `W`/`A`/`S`/`D` or Right stick / secondary buttons |
| **A / B** | Confirm / Cancel | Secondary or unused (game-dependent) | `Z`/`X` or South/East face buttons |
| **Start** | Pause / Menu | Pause / Menu | `Enter` or Start button |

To switch orientation in each emulator:

- **Mesen 2:** Open **Settings → Input → WonderSwan** to bind **X1–X4** and **Y1–Y4** (including separate vertical bindings if preferred). Toggle screen rotation via **Settings → Video** or the rotation hotkey.
- **Ares:** Open **Settings → Input → WonderSwan** to map both **X** and **Y** directional groups. Use **Settings → Video → Orientation** (or the rotate hotkey) for vertical games.
- **RetroArch (Beetle Cygne):** Open **Quick Menu → Controls** to verify the **X** and **Y** cursor bindings. Enable **Quick Menu → Core Options → Display Rotation** (`Auto` reads the ROM header's orientation flag, or set `90` / `270` manually).

## Locate cartridge saves vs. console internal EEPROM

WonderSwan games store save data in one of two places. Keep them separate when backing up or editing because they can share the same file size (for example, 128 B or 2 KiB):

| Save medium | Typical extensions | Size | What it stores |
|---|---|---|---|
| **Cartridge SRAM** | `.sram`, `.sav` | 8 KiB–256 KiB | Battery-backed cartridge save slots (most RPGs and strategy games). |
| **Cartridge EEPROM** | `.eeprom`, `.eep`, `.sav` | 128 B–2 KiB | Serial EEPROM on the cartridge board (action, puzzle, and card games). |
| **Console internal EEPROM** | `.ieeprom`, `.ieep`, `.eeprom` | 128 B (WS) / 2 KiB (WSC) | Shared console memory holding owner profile (name, birthday, blood type, sound/contrast settings) plus high scores or profiles for select titles. |

### How to tell which save type your game uses

If you are not sure which save medium a game uses, check it in any of three ways:

- **Wiki game index:** Look up the title in the [Games index](/indexes/games) to see its documented save type and size.
- **Browser Workbench:** Drop the ROM onto the [Browser Workbench](/workbench) and check **Mapper / Save Type** on **1. ROM Overview & Map**.
- **Swankit CLI:** Run `swankit info <rom.ws>` in a terminal to print the ROM header's declared save type.

Where each emulator stores these files by default:

- **Mesen 2:**
  - Cartridge saves: `Saves/` inside your Mesen 2 data folder (`<RomName>.sav` for SRAM, or `<RomName>.eeprom` for cartridge EEPROM).
  - Console internal EEPROM: stored in `Saves/` as `<RomName>.ieeprom` (or system-wide internal EEPROM depending on settings).
- **Ares:**
  - Cartridge saves: stored next to the ROM file (or inside the game's `.ws`/`.wsc` folder) as `save.ram` (SRAM) or `save.eeprom` (cartridge EEPROM).
  - Console internal EEPROM: stored in Ares's WonderSwan system directory (`eeprom.ram`).
- **RetroArch (Beetle Cygne):**
  - Cartridge saves: RetroArch `saves/` directory (`<RomName>.srm` or `<RomName>.sav`).
  - Console internal EEPROM: RetroArch `saves/` or `system/` directory (`<RomName>.ieep` or shared internal EEPROM file depending on core option).

:::note File extensions and Swankit / Browser Workbench
Both the [Browser Workbench](/workbench) and `swankit` accept `.sram`, `.eeprom`, `.ieeprom`, `.ieep`, `.sav`, `.eep`, and `.ram` files. If RetroArch saves a cartridge file with a `.srm` extension, copy it to `.sram` (or `.eeprom` for EEPROM titles) before loading it into the editor, then copy the edited file back to `.srm` afterward.
:::

## Back up and edit a save safely

1. **Create a natural save first.** Boot the game in your emulator, save in-game, and close the emulator completely so it flushes the save file to disk.
2. **Make a read-only backup copy.** Copy the save file to a backup folder (for example, `game.sram.bak`) before opening it in any editor.
3. **Inspect and edit the copy:**
   - **In your browser:** Open the [Browser Workbench](/workbench) → **4. Save Editor (193 Titles)**, drop your save copy, edit fields, and click **Download Repaired Save** (see [Using the browser workbench](/guides/workbench-guide)).
   - **On the command line:** Use `swankit detect`, `swankit save decode`, and `swankit save set` (see [How to mod saves with Swankit](/guides/how-to-mod-saves)).
4. **Replace the emulator save file.** Copy the repaired output back into your emulator's save folder using the exact filename the emulator expects, then launch the game to confirm the save loads cleanly.

## Play patched ROMs on FlashMasta and real hardware

Emulators such as Mesen 2 and RetroArch support **soft-patching** (loading a `.bps` or `.ips` file placed next to the ROM with the same base filename). Hardware flash cartridges do not:

- **Always hard-patch for FlashMasta.** Create a permanently patched `.ws` or `.wsc` file using the [Browser Workbench](/workbench), Flips, or `swankit patch apply` before writing it to your FlashMasta cartridge. See [How to apply a patch](/guides/how-to-apply-a-patch) for step-by-step instructions.
- **Verify the header checksum.** Hardware flashers and some games check the 16-bit WonderSwan ROM footer checksum. Both the Browser Workbench's **Fix WonderSwan ROM Checksum** option and `swankit` update this checksum when building mods.
- **Back up and restore SRAM before flashing.** FlashMasta uses banked SRAM slots that can be overwritten or shared across games. Open the FlashMasta desktop client and use **Read Save** to back up your cartridge's SRAM to your computer before flashing a new ROM, and use **Write Save** to restore an SRAM backup or an edited save back onto the cartridge.

## Troubleshooting

| Problem | Cause | Fix |
|---|---|---|
| Game boots sideways or controls feel rotated | Vertical (tate) game running with horizontal bindings | Rotate the display 90° in emulator Video settings and map **Y1–Y4** as your left-hand D-pad. |
| Emulator ignores an edited save | Emulator was still running when the file was overwritten, or filename/extension does not match | Close the emulator completely, match the exact filename (e.g., `.srm` for RetroArch), then relaunch. |
| Save Editor reports a checksum or mirror mismatch | Save file is blank/uninitialized, edited without checksum repair, or matched against the wrong save definition | Confirm you saved in-game first, pick the exact game in **Save Definition**, and keep cartridge saves separate from `.ieep` internal EEPROM dumps. |
| Patched ROM does not load on FlashMasta | Patch was left as a separate `.bps`/`.ips` file (soft-patching) instead of hard-patched | Apply the patch to produce a standalone `.ws`/`.wsc` file, then flash that file to the cartridge. |

## Related

- [How to apply a patch](/guides/how-to-apply-a-patch) — apply `.bps` and `.ips` patches in the browser, desktop, or CLI.
- [Using the browser workbench](/guides/workbench-guide) — inspect ROMs, synthesize audio, edit saves, and build patches locally in your browser.
- [How to mod saves with Swankit](/guides/how-to-mod-saves) — decode, edit, and checksum-repair saves from the command line.
- [Save data](/guides/save-data) — reference index of documented WonderSwan save formats and tested fields.
