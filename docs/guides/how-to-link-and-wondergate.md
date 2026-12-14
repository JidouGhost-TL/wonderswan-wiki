---
id: how-to-link-and-wondergate
title: "How to set up Link Play and WonderGate"
sidebar_label: "Link Play and WonderGate"
slug: /guides/how-to-link-and-wondergate
---

# How to set up Link Play and WonderGate

This guide shows how to relay WonderSwan serial link play between emulators or serial devices with `swankit link`, run a local Mobile WonderGate server with `swankit wg-server` and `swankit wg-adapter`, and decode captured WonderGate traffic with `swankit wg-decode`.

**Link Play** connects two WonderSwan consoles over a link cable plugged into the handheld's EXT serial port for multiplayer matches and item trading. **Mobile WonderGate** was Bandai's 2000 Japan-only cell-phone online adapter for that same port, letting supported games download rankings, DLC, and messages over mobile data (see [WonderGate](/indexes/glossary#wondergate)).

## Serial Link Play vs. Mobile WonderGate

Both features use the WonderSwan EXT serial port, but they connect to different partners:

| Mode | Partner | Swankit commands | Typical use |
|---|---|---|---|
| **Serial Link Play** | A second WonderSwan console or emulator | `swankit link` | Two-player multiplayer, save or item trading, loopback echo tests |
| **Mobile WonderGate** | Bandai's mobile phone adapter protocol (PDC/PPP, HTTP, BPL) | `swankit wg-server`, `swankit wg-adapter`, `swankit link`, `swankit wg-decode` | Local online rankings, DLC/service testing, protocol inspection |

## Prerequisites

- **Unix host** (Linux or macOS) for `swankit link`; `device:` serial endpoints require Linux.
- **Swankit CLI** from [GitHub Releases](https://github.com/JidouGhost-TL/swankit/releases) (see [Getting started with Swankit](/guides/swankit-getting-started)), or built from source with `cargo build -p swankit-cli --locked --bins` (which builds `swankit`, `wg-adapter`, and `wg-decode`).
- An emulator that exposes the WonderSwan serial port over TCP or an external helper executable (such as Mednafen's `wswan.excomm`).

## Relay two serial endpoints with `swankit link`

`swankit link A B` relays raw binary bytes between two endpoints. Each direction buffers up to 65,536 bytes with backpressure. The relay carries data bytes only; each emulator or device controls its own baud rate, UART status, and timing.

### Supported endpoints

| Endpoint | Behavior |
|---|---|
| `tcp:HOST:PORT` | Connects and retries every second, including after disconnect (`TCP_NODELAY`). |
| `listen:[HOST:]PORT` | Accepts one peer at a time; omitting `HOST` binds `127.0.0.1` only. |
| `stdio` | Binary `stdin`/`stdout` (diagnostics stay on `stderr`); allowed once per relay. |
| `exec:COMMAND` | Runs `/bin/sh -c COMMAND` with binary pipes; terminates the process group on exit. |
| `device:PATH` | Linux raw serial device, 8N1, no flow control. |
| `wondergate[:CONFIG.ini]` | Built-in WonderGate adapter core using its configured TCP backend. |

### Connect two emulators over TCP

Start a loopback relay with two listeners and a fresh TSV log:

```sh
swankit link listen:3000 listen:3001 --log cable.tsv
```

Point the first emulator's TCP serial port to `127.0.0.1:3000` and the second emulator to `127.0.0.1:3001`. To connect from another machine on your LAN, bind an explicit host IP (for example, `listen:192.168.1.10:3000`). The stream has no authentication or encryption.

### Connect an emulator that forks a serial helper (Mednafen)

1. Create an executable wrapper script on your `PATH` (for example, `ws-serial-helper`):

```sh
#!/bin/sh
exec swankit link stdio tcp:127.0.0.1:3000 --log helper.tsv
```

The wrapper ignores extra arguments passed by the emulator and keeps `stdout` strictly binary.

2. Start the main cable relay and launch Mednafen with `excomm` enabled:

```sh
swankit link listen:3000 listen:3001 --log cable.tsv
mednafen -wswan.excomm 1 -wswan.excomm.path ws-serial-helper cartridge.ws
```

To test a single emulator without a second peer, attach an echo helper:

```sh
swankit link listen:3000 'exec:cat' --log echo.tsv
```

### Bridge a Linux USB serial adapter

Connect a Linux serial device to a local TCP listener:

```sh
swankit link device:/dev/ttyUSB0 listen:3000 --baud 9600 --log device.tsv
```

`--baud` applies only to `device:` endpoints and accepts `9600`, `38400` (the two WonderSwan console UART rates documented on [WSdev UART](https://ws.nesdev.org/wiki/UART)), or `192000` (an adapter-side rate).

### Simulate latency and jitter

Add deterministic one-way delay and uniform jitter (each bounded to `600000` ms) to test link tolerance:

```sh
swankit link listen:3000 listen:3001 --latency-ms 20 --log delay.tsv
swankit link listen:3000 listen:3001 --latency-ms 100 \
  --jitter-ms 30 --seed 22 --log jitter.tsv
```

Byte order is preserved in both directions.

### Read `swankit link` logs

`--log FILE.tsv` requires a new file path and never overwrites an existing log. Each row contains four tab-separated columns:

```text
direction	time_us	value	result
A>B	14210	a0	FORWARDED
B>A	14985	e0	FORWARDED
```

- `direction`: `A>B` or `B>A`
- `time_us`: Microseconds since relay start at forward/drop time
- `value`: Two-digit hex byte
- `result`: `FORWARDED` or `DROPPED: <reason>` (connection events appear as `#` comment lines)

## Set up a local WonderGate server and adapter

Running WonderGate locally takes three pieces: an INI file for the adapter, `swankit wg-server` for the local HTTP and BPL services, and either `swankit link` or `swankit wg-adapter` to connect your emulator.

### 1. Create `adapter.ini`

Save an adapter configuration that redirects requests to loopback and disables system DNS:

```ini
[pdc]
reception = 15

[ppp]
user = username
pass = password

[bpl_proxy]
enabled = 0

[socket_hack]
127.0.0.1:80 = 127.0.0.1:8080
127.0.0.1:5555 = 127.0.0.1:5556

[swankit]
profile = revival
backend = tcp
allow_system_dns = false
resolve_all = 127.0.0.1
recv_timeout_ms = 5000
```

Notes on `[swankit]` options:

- `profile`: `revival` (default) or `upstream`.
- `header`: Defaults to the profile (`len16be` for `revival`, `zero-then-len8` for `upstream`). Set `header = zero-then-len8` explicitly when a title uses the 8-bit client header grammar while keeping `revival` socket and EOF behavior.
- `probe`: `framed` (default), `ignore`, or `echo` for standalone `8F` detector bytes at frame boundaries.
- `resolve_all = 127.0.0.1` routes all hostnames to loopback for isolated local testing. Use `[hostname_hack]` or `resolve.NAME` for exact host mappings instead of enabling `allow_system_dns`.

### 2. Start `swankit wg-server`

Launch the local WonderGate server with fresh data and wire-log directories:

```sh
swankit wg-server \
  --data wg-data --wire wg-wire \
  --bind 127.0.0.1 --http-port 8080 --bpl-port 5556
```

- `--data` and `--wire` (alias `--logs`) are required. `wg-server` appends journal entries to `DATA_DIR/journal.jsonl` and lossless HTTP/BPL transactions to `WIRE_DIR/wire.jsonl` with raw byte sidecars.
- `--bind` defaults to `127.0.0.1`; `--http-port` defaults to `80` and `--bpl-port` defaults to `5555`. Pass `0` for either port to bind an ephemeral port and print both addresses at startup.
- For deterministic testing, pass a fixed UTC clock and 64-bit decimal seed:

```sh
swankit wg-server \
  --data test-data --wire test-wire \
  --bind 127.0.0.1 --http-port 8080 --bpl-port 5556 \
  --clock fixed:20261005200403 --seed 123
```

### 3. Connect your emulator to the adapter

Choose the connection mode that matches your emulator:

- **TCP serial emulator (via `swankit link`):**

```sh
swankit link listen:127.0.0.1:4300 wondergate:adapter.ini --log adapter.tsv
```

Point the emulator's TCP serial endpoint to `127.0.0.1:4300`. The WonderGate endpoint starts a fresh protocol session after each peer disconnect.

- **Mednafen `excomm` (via `swankit wg-adapter` or standalone `wg-adapter`):**

`swankit wg-adapter` and the standalone `wg-adapter` binary share the same implementation. Run directly from the command line with a lossless tap log:

```sh
swankit wg-adapter --config adapter.ini --tap serial.log
```

For Mednafen, set `wswan.excomm.path` to `wg-adapter` and pass the config path through `WG_INI` (Mednafen passes the literal sentinel `ASDF` as its first argument, which `wg-adapter` ignores):

```sh
WG_INI=adapter.ini WG_SERIAL_LOG=serial.log \
  mednafen -wswan.excomm 1 -wswan.excomm.path wg-adapter cartridge.wsc
```

`--tap FILE` creates a new log and refuses to overwrite an existing file; `WG_SERIAL_LOG` creates or appends to the log file. Tap files store raw wire bytes (`T <ms> > <hex>` for console input, `T <ms> < <hex>` for adapter replies), including PPP credentials, so keep them out of version control.

### 4. Decode captured WonderGate traffic

Decode a tap log into readable frame offsets, command names, hex parameters, and ASCII columns with `swankit wg-decode` (or standalone `wg-decode`):

```sh
swankit wg-decode serial.log
```

Useful flags:

- `--header len16be` (default) or `--header zero-then-len8`: Match the framing mode used by the client.
- `--session N`: Select a one-based session inside an appended `WG_SERIAL_LOG` file so earlier incomplete frames do not merge into later runs.

## Reverse-engineer linked games in Ghidra

To debug serial link code or capture deterministic execution coverage, use the Ghidra WonderSwan extension scripts from [GitHub Releases](https://github.com/JidouGhost-TL/ghidra-wonderswan/releases) (documented in [Scripts](/guides/scripts)):

- **[`WSLinkEmulate`](/guides/scripts#wslinkemulate)**: Runs two consoles connected by an emulated cycle-timed serial cable inside one deterministic headless Ghidra run, writing per-console screenshots, `coverage.tsv`, and `serial.tsv`. See the [scripted Puyo Puyo Tsuu walkthrough](/guides/scripts#play-a-scripted-puyo-puyo-tsuu-round).
- **[`WSSerialEndpointRun`](/guides/scripts#wsserialendpointrun)**: Runs one console in Ghidra with its serial port bridged over TCP (`tcp:` or `listen:`), letting you connect Ghidra directly to `swankit link` and `swankit wg-server`. See the [offline Gunpey EX rankings walkthrough](/guides/scripts#check-gunpey-ex-rankings-with-an-offline-server).

## Verify it worked

1. For `swankit link`, inspect `cable.tsv` after a session and confirm `FORWARDED` rows appear in both `A>B` and `B>A` directions with no unexpected `DROPPED:` rows.
2. For `swankit wg-server`, confirm records were written to the journal and wire logs:

```sh
wc -l wg-wire/wire.jsonl wg-data/journal.jsonl
```

3. For `wg-adapter`, run `swankit wg-decode serial.log` and confirm the command frames decode without framing errors.

## Troubleshooting

| Problem | Cause | Fix |
|---|---|---|
| `swankit link` or `wg-adapter --tap` exits immediately with a file error | The target `--log` or `--tap` file already exists. | Pass a new filename; Swankit never overwrites link or tap logs. |
| `swankit link` exits when `stdio` or `exec:` closes | Permanent endpoints (`stdio`, `exec:`, `device:`) cannot reopen after EOF. | Restart the relay, or use a `listen:`/`tcp:` pair when peers need to reconnect. |
| WonderGate DNS lookup fails in the emulator | System DNS is disabled by default (`allow_system_dns = false`). | Add `resolve_all = 127.0.0.1` under `[swankit]` for local testing, or map the exact host under `[hostname_hack]`. |
| `wg-decode` reports a framing or length error | The client used 8-bit length headers (`zero-then-len8`), or an appended tap contains an incomplete earlier session. | Re-run with `--header zero-then-len8`, or isolate the run with `--session N`. |
| Emulator cannot reach `wg-server` on port 80 | Binding port 80 requires elevated privileges, or `[socket_hack]` ports do not match `wg-server`. | Start `wg-server` on unprivileged ports (such as `--http-port 8080 --bpl-port 5556`) and map `127.0.0.1:80` and `127.0.0.1:5555` to them in `[socket_hack]`. |

## Related

- [Scripts: `WSLinkEmulate` and `WSSerialEndpointRun`](/guides/scripts#link-and-serial) — deterministic headless linking and offline WonderGate testing in Ghidra
- [Emulator: Linking consoles](/guides/emulator#linking-consoles-the-serial-port) — hardware serial port behavior in the Ghidra emulator
- [Getting started with Swankit](/guides/swankit-getting-started) — CLI installation and verification
- [WSdev WonderGate protocol notes](https://ws.nesdev.org/wiki/WonderGate) — wire-level protocol reference
