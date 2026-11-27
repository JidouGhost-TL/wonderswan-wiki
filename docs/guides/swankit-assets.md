---
id: swankit-assets
title: "Work with cartridge assets in Swankit"
sidebar_label: "Work with assets"
slug: /guides/swankit-assets
---

# Work with cartridge assets in Swankit

An [asset map](/indexes/asset-maps) lists data locations and formats for an exact cartridge image. Depending on the map, it can cover graphics, text, audio, or other data. A map's SHA-256 and size identify the image it describes.

## Verify and extract

Find your game in the [asset-map index](/indexes/asset-maps), follow the link to its map section, and download the JSON map. Pass your cartridge image as `ROM`, the downloaded file as `MAP`, and a new folder as `OUTPUT-DIRECTORY`.

```text
swankit assets verify "ROM" "MAP" --json
swankit assets extract "ROM" "MAP" "OUTPUT-DIRECTORY" --json
```

The output format depends on the mapped item. For example, supported images are written as PNG, supported text as UTF-8, and other decoded items as bytes. Read the verification output before using the extracted files.

## Replace a mapped item

Use a map with documented editing support. Provide the item's ID and an edited file in the same decoded representation.

```text
swankit assets replace "ROM" "MAP" --id ID --from "EDITED-ITEM" -o "NEW-ROM" --map-out "NEW-MAP"
swankit assets verify "NEW-ROM" "NEW-MAP" --json
```

Keep the new cartridge file and its returned map together for subsequent edits. If the new data exceeds its allocated space, replacement needs a declared free region and references the tool can update. Test the affected screen, sound or behavior after editing.

## Share an edit as an IPS patch

Use [the game's published SHA-256](/guides/how-to-apply-a-patch) to check the original cartridge before applying any IPS. The IPS format carries no original-file checksum. For a supported same-size tileset edit, keep the extracted PNG dimensions and the palette colors. Generate a patch as part of the replacement:

```text
swankit assets replace "ROM" "MAP" --id ID --from "EDITED-PNG" -o "NEW-ROM" --map-out "NEW-MAP" --ips "EDIT.ips"
swankit assets verify "NEW-ROM" "NEW-MAP" --json
swankit patch apply "EDIT.ips" "ROM" --output "REPLAY-ROM"
```

Compare the SHA-256 of NEW-ROM and REPLAY-ROM and test the changed screen in the game. The [Cardcaptor Sakura example](/titles/cardcaptor-sakura-sakura-to-fushigi-na-clow-card#example-image-swap) identifies the title tiles as `b13r00.tiles`. Keep the original ROM and its map for subsequent patch checks.

## Look for an unknown format

```text
swankit assets search "ROM" --json
```

Search returns candidate locations and format clues. Confirm a lead against the code that reads the bytes and an independently observed output before using it in a map. See [Common data formats](/indexes/common-data-formats) for common signatures and confirmation methods.

[Swankit overview](/guides/swankit) · [Asset maps](/indexes/asset-maps) · [Glossary](/indexes/glossary)
