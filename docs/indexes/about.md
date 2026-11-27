---
id: about
title: "About this wiki"
sidebar_label: "About this wiki"
slug: /indexes/about
---

# About this wiki

This wiki documents WonderSwan games and how they work. It brings together game research, the [Swankit toolkit](/guides/swankit), and the [ghidra-wonderswan extension](/guides/extension-home).

## How the information was gathered

- **Game facts** (release date, developer, publisher) come from public lists and the games' own credits; the sources are linked on each page. Dates or developers we are not sure of say so.
- **Hidden features** were found by reading the game code for menus and text that the game never shows, then checked by running the game in Mesen 2, with a patch where needed, and taking screenshots. Pages say which features were tested this way and which are only known from the code.
- **Passwords** were read from the tables the games check typed codes against; where marked, each code was then typed into the game's own entry screen in Mesen 2 to confirm it.
- **Save data** was found by watching which code reads and writes the save memory and following the saved values back to the game code that sets them.
- **Screenshots** are taken in the reference emulator (Mesen 2) from the unmodified game, by pressing buttons on a schedule; debug screens may come from a patched game. Link-play screenshots use the extension's two-console emulator.

## What is not here

No game data: no ROMs, graphics, music or script dumps, only screenshots, facts and small patches. The [asset maps](/indexes/asset-maps) list only where data is stored and how, never the data itself.

## Corrections

If you find a mistake, or know how to reach a feature listed as not reachable, please open an issue on the ghidra-wonderswan repository.
