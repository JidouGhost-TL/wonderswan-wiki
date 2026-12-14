---
id: how-to-extract-sound
title: "How to extract and render WonderSwan soundtracks"
sidebar_label: "Extract and render sound"
slug: /guides/how-to-extract-sound
---

# How to extract and render WonderSwan soundtracks

This guide shows how to list tracks, render stereo WAV audio, isolate individual hardware sound channels, and dump register logs or raw audio data from WonderSwan and WonderSwan Color ROMs with [Swankit](/guides/swankit).

The WonderSwan sound chip has four hardware channels: four programmable wavetable channels ([PSG](/indexes/glossary#psg-dma-and-dpcm-audio)) for chiptune melodies, with Channel 2 also able to stream digital voice/DMA samples and Channel 4 able to generate noise for percussion. Because WonderSwan games store music in studio-specific formats rather than one universal file type, Swankit includes 33 auto-detected sound drivers that recognize and play back tracks directly from retail ROMs.

:::tip Fastest option: Browser Workbench
Open the **[Browser Workbench](/workbench)** and switch to the **3. Sound Player** tab to drop a `.ws` or `.wsc` ROM in your browser, play back discovered tracks immediately, and export WAV files locally via WebAssembly — no CLI installation required.
:::

## Prerequisites

- **Swankit CLI** installed from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases) (see [Getting started with Swankit](/guides/swankit-getting-started)) or built from source with `cargo build -p swankit-cli --locked`.
- An uncompressed WonderSwan (`.ws`) or WonderSwan Color (`.wsc`) ROM image.

## List tracks in a ROM

Probe the ROM across all 33 built-in WonderSwan sound drivers (covering PSG wavetables, LFSR noise, Channel 2 voice/DMA, and DPCM/PCM streamers):

```sh
swankit sound list --rom cartridge.ws --json
```

`sound list` reports the detected driver ID, label, segment offset, and every discovered BGM and SFX track index. Use those track indices with `sound render`.

## Render one track or a full soundtrack

Render a single track to 24 kHz 16-bit stereo PCM WAV:

```sh
swankit sound render --rom cartridge.ws --track 0 \
  --seconds 30 --fade-seconds 2 --channels 0,1,2,3 \
  --out-wav track0.wav --json
```

Batch-render every discovered track in a ROM into a directory (`001_bgm_01.wav`, etc.):

```sh
swankit sound render-all --rom cartridge.ws --out-dir soundtrack \
  --seconds 30 --fade-seconds 2 --json
```

Key options for `sound render` and `sound render-all`:

| Flag | Default | Behavior |
|---|---|---|
| `--seconds S` | `30.0` | Render duration, clamped to `1.0..=180.0` seconds. |
| `--fade-seconds F` | `2.0` (when `>= 10s`) | Fade-out tail at the end of the render. Pass `0` to disable fading. |
| `--channels LIST` | `0,1,2,3` | Comma-separated hardware channels to include. |
| `--force` | Off | Allow `render-all` to overwrite existing `.wav` files. |
| `--json` | Off | Emit machine-readable metadata, including both requested `seconds` and actual `rendered_seconds`. |

All renders apply a first-order DC-blocking high-pass filter (`R = 0.996`) per stereo channel.

## Isolate per-channel stems

The WonderSwan sound chip has four hardware channels. Pass a subset to `--channels` to mute the other channels and export isolated stems:

| Channel index | Hardware role |
|---|---|
| `0` | Channel 1 — 4-bit wavetable PSG |
| `1` | Channel 2 — wavetable PSG or PCM Voice / DMA |
| `2` | Channel 3 — wavetable PSG with hardware frequency sweep |
| `3` | Channel 4 — wavetable PSG or LFSR noise |

Render only the Channel 2 voice/DMA stem or only the Channel 4 noise/percussion stem:

```sh
swankit sound render --rom cartridge.ws --track 0 --channels 1 --out-wav ch2-voice.wav
swankit sound render --rom cartridge.ws --track 0 --channels 3 --out-wav ch4-noise.wav
```

Export all four stems for track `0` in a loop:

```sh
for ch in 0 1 2 3; do
  swankit sound render --rom cartridge.ws --track 0 \
    --seconds 30 --fade-seconds 2 --channels "$ch" \
    --out-wav "track0_ch$((ch + 1)).wav"
done
```

## Inspect SDK and four-byte-cell drivers

"SDK two-byte-cell" and "four-byte-cell" drivers are common WonderSwan sound engines used by Bandai and third-party studios, named for the size of each note and command cell in their music sequences. When you need tick-accurate register logs (`events.tsv`) or custom driver link parameters rather than auto-detected playback, drive these low-level sound models directly.

### Discover and simulate a standard SDK two-byte-cell driver

1. Scan the ROM for a linked SDK two-byte-cell driver (including jump-table extended and inline-sweep variants) and save its link table:

```sh
swankit sound sdk-discover --rom cartridge.ws --out-json link.json --json
```

2. Simulate a song tick-for-tick using `--auto-link` or the generated `--link link.json`:

```sh
swankit sound sdk-render --rom cartridge.ws --auto-link --song 1 --ticks 2400 \
  --out-json meta.json --out-wav song.wav --out-events events.tsv \
  --reload-mode next-period
```

To override discovered addresses or tune playback, pass `--link link.json` instead of `--auto-link`. Optional flags:

- `--tracks N`: Override tracks per song (`1..=8`).
- `--initial-phase N`: Set the initial vibrato phase counter (`0..=255`).
- `--reload-mode`: `next-period` (default) or `immediate`.
- `--ticks`: Bounded at `100000` ticks per run.

Expected `meta.json` excerpt (for example, on [Gunpey](/titles/gunpey#sampled-sound)):

```json
{
  "schema": "swankit-sdk-sound/1",
  "song": 1,
  "ticks": 2400,
  "completed_ticks": 2400,
  "cycles_per_tick": 40704,
  "port_writes": 14814,
  "total_writes": 14846,
  "reload_mode": "next-period"
}
```

### Simulate a four-byte-cell ADSR driver

For titles that use the four-byte-cell ADSR driver (such as [Cardcaptor Sakura: Sakura to Fushigi na Clow Card](/titles/cardcaptor-sakura-sakura-to-fushigi-na-clow-card#sampled-sound)), pass a caller-supplied `cell-link.json` to `cell-render`:

```sh
swankit sound cell-render --rom cartridge.ws --link cell-link.json \
  --song 1 --ticks 4800 \
  --out-json meta.json --out-wav song.wav --out-events events.tsv \
  --reload-mode next-period
```

`--out-events` accepts either a `.tsv` path (columns: `tick`, `cycle`, `kind`, `target`, `value`) or a `.json` path (array of register-write objects).

## Extract raw sound data from a definition

Use `extract sound` when you already know the ROM offset and length of a wavetable, raw PCM sample, or sequence buffer and want a structured JSON dump without running a full driver simulation.

1. Create a `swankit-sound-def/1` JSON file (`sound.json`):

```json
{
  "schema": "swankit-sound-def/1",
  "format": "sdk-sequence",
  "offset": 8192,
  "length": 256
}
```

Supported `format` values:

| Format | Behavior |
|---|---|
| `wave` | Decodes complete 16-byte hardware wavetables into arrays of 32 four-bit samples (`0..15`, low nibble first). |
| `unsigned-pcm` | Requires a positive `sample_rate` and exact `length`; returns signed 16-bit samples `(n - 128) * 256` in JSON. |
| `sdk-sequence` | Decodes two-byte-cell sequence records up to the first terminator (does not follow calls, loops, or bank changes). |
| `cell-sequence` | Decodes four-byte-cell sequence records up to the first terminator. |
| `byte-sequence` | Decodes byte-oriented sequences; accepts `dialect` (`a`, `b`, or `c`, default `a`), `direct`, `direct_divisor`, `channel`, and `call_depth_bytes`. |

2. Run `extract sound` against your ROM:

```sh
swankit extract sound cartridge.wsc --def sound.json --output sound-dump.json
```

Omit `--output` and pass `--json` to print the decoded structure directly to `stdout`.

## Verify it worked

Confirm that `sound render` wrote a non-empty 24 kHz stereo WAV and check the reported duration:

```sh
swankit sound render --rom cartridge.ws --track 0 --seconds 15 \
  --out-wav verify.wav --json
```

Check that the JSON output reports `rendered_seconds` greater than `0` and play `verify.wav` in any audio player.

## Troubleshooting

| Problem | Cause | Fix |
|---|---|---|
| `sound list` detects no driver | The ROM uses a custom or unsupported driver outside the 33 built-in probes. | Check whether the title uses a raw wavetable or sequence format and dump it with `extract sound`, or inspect the driver in Ghidra. |
| `sound render-all` refuses to write files | Output `.wav` files already exist in `--out-dir`. | Choose a new directory or pass `--force` to overwrite existing files. |
| Rendered track cuts off before `--seconds` | The track is a short jingle or SFX that ended naturally. | Compare `rendered_seconds` against `seconds` in `--json` output; this is expected for non-looping tracks. |
| `sound render` produces silence on one stem | The selected `--channels` index is unused during that track or muted in the chosen window. | Re-run with `--channels 0,1,2,3` to confirm audio plays, then isolate active channels one by one. |
| `sdk-render` fails with an error | `--ticks` exceeds `100000`, or `--auto-link` could not locate an SDK two-byte-cell driver. | Lower `--ticks` to `<= 100000`, or run `sdk-discover` first and verify the generated `link.json`. |

## Related

- [Browser Workbench](/workbench) — play and export soundtracks in your browser
- [Real-game Swankit CLI examples: Discover and render sound](/guides/swankit-examples#5-discover-and-render-sound-swankit-sound) — worked `Gunpey` and `Cardcaptor Sakura` dumps
- [Getting started with Swankit](/guides/swankit-getting-started) — CLI installation and checksum verification
- [Swankit overview](/guides/swankit) — full tool summary
