#!/usr/bin/env node
/**
 * Persona 3 E2E Suite: Retro Music & Graphics Archivist ("Sound & Preservation Enthusiast")
 *
 * Usage:
 *   node e2e/persona-archivist.mjs [--url http://127.0.0.1:4173/wonderswan-wiki] [--real-corpus] [--corpus-dir /mnt/wicks-files/share/wonderswan-corpus/titles]
 *
 * Tests:
 *   A1: Mono (.ws) vs Color (.wsc) Header Metadata in OverviewTab (Hardware, SHA-256, VALID vs MISMATCH checksum)
 *   A2: Palette Swatches — ws.palette.rgb444 (chromatic) vs ws.palette.mono-lut (grayscale) + Download PNG & Raw
 *   A3: Composite ws.tilemap.ws-word Renderer, Palette/Transparent Overrides & Download Composite PNG
 *   A4: SoundTab Fallback on Non-Audio ROM + Cross-Tab Jump to Audio/PCM + Synthetic Sound Transport (Play/Replay/Stop)
 *   A5: Bulk Export Filtered ZIP (PK\x03\x04 magic + verified .png / .wav / .bin entries)
 *   A6: (--real-corpus) Real retail Final_Fantasy_Japan.wsc & Makaimura_for_WonderSwan_Japan.ws SoundTab synth, Replay, Stop & WAV verification
 */

import assert from 'node:assert/strict';
import crypto from 'node:crypto';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import zlib from 'node:zlib';
import { chromium } from 'playwright-core';

const PNG_MAGIC = Buffer.from([0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a]);

function parseArgs(argv) {
  const out = {
    url: 'http://127.0.0.1:4173/wonderswan-wiki',
    realCorpus: false,
    corpusDir: '/mnt/wicks-files/share/wonderswan-corpus/titles',
  };
  for (let i = 0; i < argv.length; i++) {
    if (argv[i] === '--url' && argv[i + 1]) out.url = argv[++i].replace(/\/+$/, '');
    else if (argv[i] === '--real-corpus') out.realCorpus = true;
    else if (argv[i] === '--corpus-dir' && argv[i + 1]) out.corpusDir = argv[++i];
  }
  return out;
}

function findChrome() {
  for (const p of [
    process.env.CHROME_PATH,
    '/usr/bin/google-chrome',
    '/usr/bin/chromium',
    '/usr/bin/chromium-browser',
  ]) {
    if (p && fs.existsSync(p)) return p;
  }
  return undefined;
}

async function readDownloadBuffer(download) {
  const stream = await download.createReadStream();
  if (!stream) {
    const p = await download.path();
    assert.ok(p, 'Download had neither stream nor path');
    return fs.readFileSync(p);
  }
  const chunks = [];
  for await (const chunk of stream) chunks.push(chunk);
  return Buffer.concat(chunks);
}

function assertValidPng(buf, label = 'PNG') {
  assert.ok(buf.length >= 24, `${label}: too small (${buf.length} B)`);
  assert.ok(buf.subarray(0, 8).equals(PNG_MAGIC), `${label}: invalid PNG magic`);
  const width = buf.readUInt32BE(16);
  const height = buf.readUInt32BE(20);
  assert.ok(width > 0 && height > 0, `${label}: invalid IHDR dimensions ${width}x${height}`);
  return { width, height };
}

function assertValidWav(buf, label = 'WAV', { expectNonSilent = true, expectSampleRate = null, expectChannels = null } = {}) {
  assert.ok(buf.length > 44, `${label}: too small (${buf.length} B)`);
  assert.equal(buf.subarray(0, 4).toString('ascii'), 'RIFF', `${label}: missing RIFF magic`);
  assert.equal(buf.subarray(8, 12).toString('ascii'), 'WAVE', `${label}: missing WAVE magic`);
  const channels = buf.readUInt16LE(22);
  const sampleRate = buf.readUInt32LE(24);
  const bitsPerSample = buf.readUInt16LE(34);
  if (expectChannels !== null) assert.equal(channels, expectChannels, `${label}: unexpected channel count`);
  if (expectSampleRate !== null) assert.equal(sampleRate, expectSampleRate, `${label}: unexpected sample rate`);
  if (expectNonSilent) {
    let nonZero = 0;
    for (let i = 44; i < buf.length; i++) {
      if (buf[i] !== 0) {
        nonZero++;
        if (nonZero >= 16) break;
      }
    }
    assert.ok(nonZero > 0, `${label}: PCM payload is completely silent (all zero)`);
  }
  return { channels, sampleRate, bitsPerSample };
}

/**
 * Pure-Node ZIP parser for verifying Export Filtered ZIP contents without external deps.
 */
function parseZipEntries(zipBuf) {
  assert.ok(zipBuf.length >= 22, `ZIP too small (${zipBuf.length} B)`);
  assert.equal(zipBuf.readUInt32LE(0), 0x04034b50, 'ZIP must start with PK\\x03\\x04');

  // Locate End of Central Directory (EOCD) signature 0x06054b50
  let eocdOff = -1;
  const minOff = Math.max(0, zipBuf.length - 65557);
  for (let i = zipBuf.length - 22; i >= minOff; i--) {
    if (zipBuf.readUInt32LE(i) === 0x06054b50) {
      eocdOff = i;
      break;
    }
  }
  assert.ok(eocdOff >= 0, 'ZIP EOCD record not found');
  const cdCount = zipBuf.readUInt16LE(eocdOff + 10);
  const cdOffset = zipBuf.readUInt32LE(eocdOff + 16);

  const entries = [];
  let pos = cdOffset;
  for (let idx = 0; idx < cdCount; idx++) {
    assert.equal(zipBuf.readUInt32LE(pos), 0x02014b50, `Invalid Central Directory signature at ${pos}`);
    const method = zipBuf.readUInt16LE(pos + 10);
    const compSize = zipBuf.readUInt32LE(pos + 20);
    const nameLen = zipBuf.readUInt16LE(pos + 28);
    const extraLen = zipBuf.readUInt16LE(pos + 30);
    const commentLen = zipBuf.readUInt16LE(pos + 32);
    const localHeaderOff = zipBuf.readUInt32LE(pos + 42);
    const name = zipBuf.subarray(pos + 46, pos + 46 + nameLen).toString('utf8');
    pos += 46 + nameLen + extraLen + commentLen;

    assert.equal(zipBuf.readUInt32LE(localHeaderOff), 0x04034b50, `Invalid Local Header for ${name}`);
    const lNameLen = zipBuf.readUInt16LE(localHeaderOff + 26);
    const lExtraLen = zipBuf.readUInt16LE(localHeaderOff + 28);
    const dataStart = localHeaderOff + 30 + lNameLen + lExtraLen;
    const rawComp = zipBuf.subarray(dataStart, dataStart + compSize);
    const data = method === 0 ? Buffer.from(rawComp) : method === 8 ? zlib.inflateRawSync(rawComp) : rawComp;
    entries.push({ name, method, data });
  }
  return entries;
}

function writeFooter(buf, { color = true, publisherId = 0x01, gameId = 0x42, gameRev = 0x01, corruptChecksum = false } = {}) {
  const f = buf.length - 16;
  buf[f + 0] = 0xea; // JMPF reset
  buf[f + 1] = 0x00;
  buf[f + 2] = 0x00;
  buf[f + 3] = 0x00;
  buf[f + 4] = 0xf0;
  buf[f + 5] = 0x00;
  buf[f + 6] = publisherId & 0xff;
  buf[f + 7] = color ? 0x01 : 0x00;
  buf[f + 8] = gameId & 0xff;
  buf[f + 9] = gameRev & 0xff;
  buf[f + 10] = buf.length >= 131072 ? 0x02 : 0x01;
  buf[f + 11] = 0x02; // SRAM
  buf[f + 12] = 0x04;
  buf[f + 13] = 0x00;
  let sum = 0;
  for (let i = 0; i < buf.length - 2; i++) sum = (sum + buf[i]) & 0xffff;
  if (corruptChecksum) sum = (sum ^ 0x1234) & 0xffff;
  buf[f + 14] = sum & 0xff;
  buf[f + 15] = (sum >> 8) & 0xff;
}

function makeHeaderTestRom(tmpDir, fileName, { size = 65536, color = false, gameId = 0x42, corruptChecksum = false } = {}) {
  const buf = Buffer.alloc(size, 0xff);
  buf[0] = color ? 0xaa : 0x55;
  buf[1] = gameId & 0xff;
  writeFooter(buf, { color, gameId, corruptChecksum });
  const sha256 = crypto.createHash('sha256').update(buf).digest('hex');
  const p = path.join(tmpDir, fileName);
  fs.writeFileSync(p, buf);
  return { path: p, sha256, size: buf.length, buf };
}

function makeArchivistRomAndMap(tmpDir) {
  const buf = Buffer.alloc(131072, 0xff);

  // 0x0000..0x0200: 32 distinct 2bpp-planar tiles (512 bytes) with rich non-zero patterns
  for (let t = 0; t < 32; t++) {
    for (let row = 0; row < 8; row++) {
      const off = t * 16 + row * 2;
      buf[off] = ((t * 17 + row * 31) ^ 0x5a) & 0xff;
      buf[off + 1] = ((t * 29 + row * 13) ^ 0xa5) & 0xff;
    }
  }

  // 0x0200..0x0220: Palette A — chromatic RGB444 (warm reds/oranges/yellows/magentas)
  const palA = [
    0x0000, 0x0f00, 0x0f40, 0x0f80,
    0x0fc0, 0x0ff0, 0x0c0f, 0x0f08,
    0x0a20, 0x0e62, 0x0f94, 0x0fd8,
    0x0804, 0x0b16, 0x0d38, 0x0fff,
  ];
  for (let i = 0; i < 16; i++) buf.writeUInt16LE(palA[i], 0x0200 + i * 2);

  // 0x0220..0x0240: Palette B — distinctly different chromatic RGB444 (cool blues/cyans/greens)
  const palB = [
    0x0000, 0x000f, 0x004f, 0x008f,
    0x00cf, 0x00ff, 0x00f8, 0x00f0,
    0x02a0, 0x026e, 0x049f, 0x08df,
    0x0048, 0x016b, 0x038d, 0x0eff,
  ];
  for (let i = 0; i < 16; i++) buf.writeUInt16LE(palB[i], 0x0220 + i * 2);

  // 0x0240..0x0250: Mono LUT palette (16 bytes: 8 sub-palettes x 2 bytes, 4 shades each)
  for (let i = 0; i < 8; i++) {
    // 4-bit shade indices in nibbles: 0, 2, 5, 7 -> distinct mono shades
    buf.writeUInt16LE(0x7520, 0x0240 + i * 2);
  }

  // 0x0400..0x0480: 8x8 WonderSwan ws-word tilemap (128 bytes)
  for (let i = 0; i < 64; i++) {
    const tileIdx = i % 32;
    const hFlip = i % 4 === 0 ? 0x4000 : 0;
    buf.writeUInt16LE(tileIdx | hFlip, 0x0400 + i * 2);
  }

  // 0x0600..0x0800: 512 bytes of non-silent unsigned 8-bit PCM sine wave
  for (let i = 0; i < 512; i++) {
    buf[0x0600 + i] = Math.round(128 + 100 * Math.sin((i * 2 * Math.PI) / 16)) & 0xff;
  }

  // 0x0900..0x0920: 32 bytes raw data table
  for (let i = 0; i < 32; i++) buf[0x0900 + i] = (i * 7 + 3) & 0xff;

  writeFooter(buf, { color: true, gameId: 0x77, corruptChecksum: false });

  const sha256 = crypto.createHash('sha256').update(buf).digest('hex');
  const sliceSha = (off, len) =>
    crypto.createHash('sha256').update(buf.subarray(off, off + len)).digest('hex');

  const romPath = path.join(tmpDir, 'synthetic_archivist.wsc');
  fs.writeFileSync(romPath, buf);

  const assetMap = {
    schema: 'formatkit.asset-map.v1',
    schema_version: 1,
    kit: 'swankit',
    media: {
      kind: 'flat-rom',
      fingerprint: { rom_sha256: sha256 },
      total_bytes: buf.length,
    },
    entries: [
      {
        id: 'arch.pal.rgb444',
        offset: 0x0200,
        size: 32,
        sha256: sliceSha(0x0200, 32),
        status: 'mapped',
        format_id: 'ws.palette.rgb444',
        mapping: {
          kind: 'raw-image',
          inner_format: 'palette',
          params: { format: { palette_format: 'rgb444', palette_index: '0x0' } },
        },
      },
      {
        id: 'arch.tiles.000000',
        offset: 0x0000,
        size: 512,
        sha256: sliceSha(0x0000, 512),
        status: 'mapped',
        format_id: 'ws.tiles.2bpp-planar',
        mapping: {
          kind: 'raw-image',
          inner_format: 'tiles',
          params: {
            format: { bpp: 2, layout: 'planar', width: 8 },
            relations: { palette: 'arch.pal.rgb444' },
          },
        },
      },
      {
        id: 'arch.pal.alt',
        offset: 0x0220,
        size: 32,
        sha256: sliceSha(0x0220, 32),
        status: 'mapped',
        format_id: 'ws.palette.rgb444',
        mapping: {
          kind: 'raw-image',
          inner_format: 'palette',
          params: { format: { palette_format: 'rgb444', palette_index: '0x0' } },
        },
      },
      {
        id: 'arch.pal.monolut',
        offset: 0x0240,
        size: 16,
        sha256: sliceSha(0x0240, 16),
        status: 'mapped',
        format_id: 'ws.palette.mono-lut',
        mapping: {
          kind: 'raw-image',
          inner_format: 'palette',
          params: { format: { palette_format: 'mono-lut' } },
        },
      },
      {
        id: 'arch.map.000400',
        offset: 0x0400,
        size: 128,
        sha256: sliceSha(0x0400, 128),
        status: 'mapped',
        format_id: 'ws.tilemap.ws-word',
        mapping: {
          kind: 'raw-image',
          inner_format: 'tilemap',
          params: {
            format: { color: true, entry: 'ws-word', width: '0x8', height: '0x8' },
            relations: {
              tiles: [{ id: 'arch.tiles.000000', at: '0x0', skip: '0x0' }],
              palette: 'arch.pal.rgb444',
            },
          },
        },
      },
      {
        id: 'arch.pcm.000600',
        offset: 0x0600,
        size: 512,
        sha256: sliceSha(0x0600, 512),
        status: 'mapped',
        format_id: 'ws.pcm.u8',
        mapping: {
          kind: 'raw-audio',
          inner_format: 'pcm',
          params: { sample_rate: 12000 },
        },
      },
      {
        id: 'arch.table.000900',
        offset: 0x0900,
        size: 32,
        sha256: sliceSha(0x0900, 32),
        status: 'mapped',
        format_id: 'ws.data.table',
        mapping: { kind: 'opaque', params: {} },
      },
    ],
  };

  const mapPath = path.join(tmpDir, 'synthetic_archivist_map.json');
  fs.writeFileSync(mapPath, JSON.stringify(assetMap, null, 2));

  return { romPath, mapPath, sha256, buf };
}

function makeSyntheticSoundRom(tmpDir, fileName = 'synthetic_archivist_music.wsc') {
  const buf = Buffer.alloc(131072, 0x00);
  const pt = 0x1000;
  const pitchPrefix = [
    0x3c, 0x02, 0x91, 0x02, 0xdd, 0x02, 0x22, 0x03,
    0x6e, 0x03, 0xb1, 0x03, 0xed, 0x03, 0x23, 0x04,
  ];
  Buffer.from(pitchPrefix).copy(buf, pt);
  for (let i = 8; i < 96; i++) {
    buf.writeUInt16LE(Math.min(0x0440 + i * 4, 0x07f0), pt + i * 2);
  }
  const panLeftPrefix = [32, 32, 31, 31, 30, 30, 29, 29, 28, 28, 27, 27, 26, 26, 25, 24];
  Buffer.from(panLeftPrefix).copy(buf, pt + 0x0c0);
  buf.fill(24, pt + 0x0c0 + 16, pt + 0x0c0 + 32);
  buf.fill(24, pt + 0x0e0, pt + 0x0e0 + 32);
  buf.fill(0x00, pt + 0x100, pt + 0x108);
  buf.fill(0xff, pt + 0x108, pt + 0x110);
  buf.fill(0xff, pt + 0x300, pt + 0x300 + 30);
  buf.fill(0x00, pt + 0x700, pt + 0x700 + 30);

  const writeMusicChunk = (offset, songId, notes) => {
    buf.write('MUSIC   ', offset, 'ascii');
    const ch0 = Buffer.from([0xd0, 0x5e, 0xad, 0x02, 0xb0, 0x0f, 0xb2, 0x10, ...notes, 0xa8]);
    const ch0Off = 0x18;
    const ch1Off = ch0Off + ch0.length;
    const ch2Off = ch1Off + 1;
    const ch3Off = ch2Off + 1;
    const chunkSize = ch3Off + 1;
    buf.writeUInt16LE(chunkSize, offset + 8);
    buf[offset + 10] = 4;
    buf[offset + 11] = songId;
    buf[offset + 12] = 0x7f;
    buf.writeUInt16LE(ch0Off - 0x10, offset + 0x10);
    buf.writeUInt16LE(ch1Off - 0x12, offset + 0x12);
    buf.writeUInt16LE(ch2Off - 0x14, offset + 0x14);
    buf.writeUInt16LE(ch3Off - 0x16, offset + 0x16);
    ch0.copy(buf, offset + ch0Off);
    buf[offset + ch1Off] = 0xa8;
    buf[offset + ch2Off] = 0xa8;
    buf[offset + ch3Off] = 0xa8;
  };
  writeMusicChunk(0x2000, 1, [0x02, 0x32, 0x56]);
  writeMusicChunk(0x2100, 2, [0x12, 0x42, 0x66]);

  writeFooter(buf, { color: true, gameId: 0x59, corruptChecksum: false });
  const sha256 = crypto.createHash('sha256').update(buf).digest('hex');
  const p = path.join(tmpDir, fileName);
  fs.writeFileSync(p, buf);
  return { path: p, sha256, size: buf.length };
}

async function waitForWasmReady(page) {
  await page.waitForFunction(
    () => !document.body.innerText.includes('Initializing swankit-wasm runtime'),
    { timeout: 25000 },
  );
  const text = await page.textContent('body');
  assert.ok(!text.includes('WASM module not yet installed'), 'swankit-wasm failed to load');
}

async function readOverviewKvMap(page) {
  return page.evaluate(() => {
    const out = {};
    for (const item of document.querySelectorAll('.ws-kv-grid .ws-kv-item')) {
      const k = item.querySelector('.ws-kv-label')?.textContent?.trim();
      const v = item.querySelector('.ws-kv-value')?.textContent?.trim();
      if (k) out[k] = v ?? '';
    }
    return out;
  });
}

async function sampleImgPixels(page, selector) {
  return page.evaluate((sel) => {
    const img = document.querySelector(sel);
    if (!img || !img.complete || img.naturalWidth === 0) return null;
    const c = document.createElement('canvas');
    c.width = img.naturalWidth;
    c.height = img.naturalHeight;
    const ctx = c.getContext('2d');
    ctx.drawImage(img, 0, 0);
    const data = ctx.getImageData(0, 0, c.width, c.height).data;
    const colors = new Set();
    let transparent = 0;
    let hash = 2166136261;
    for (let i = 0; i < data.length; i += 4) {
      const r = data[i], g = data[i + 1], b = data[i + 2], a = data[i + 3];
      if (a === 0) transparent++;
      else colors.add(`${r},${g},${b}`);
      hash = Math.imul(hash ^ r, 16777619);
      hash = Math.imul(hash ^ g, 16777619);
      hash = Math.imul(hash ^ b, 16777619);
      hash = Math.imul(hash ^ a, 16777619);
    }
    return {
      width: c.width,
      height: c.height,
      distinctOpaqueColors: colors.size,
      transparentPixels: transparent,
      hash: hash >>> 0,
    };
  }, selector);
}

async function main() {
  const args = parseArgs(process.argv.slice(2));
  const tmpDir = fs.mkdtempSync(path.join(os.tmpdir(), 'ws-persona-archivist-'));
  const chromePath = findChrome();

  const browser = await chromium.launch({
    headless: true,
    ...(chromePath ? { executablePath: chromePath } : {}),
  });

  const consoleErrors = [];
  const pageErrors = [];
  const failedRequests = [];

  try {
    const context = await browser.newContext({ acceptDownloads: true });
    const page = await context.newPage();

    page.on('console', (msg) => {
      if (msg.type() === 'error') consoleErrors.push(msg.text());
    });
    page.on('pageerror', (err) => pageErrors.push(String(err)));
    page.on('response', (res) => {
      if (res.status() >= 400 && !res.url().includes('favicon')) {
        failedRequests.push(`${res.status()} ${res.url()}`);
      }
    });

    await page.goto(`${args.url}/workbench`, { waitUntil: 'networkidle' });
    await waitForWasmReady(page);
    const romInput = page.locator('input[type="file"][accept*=".wsc"]');

    // =========================================================================
    // A1: Mono (.ws) vs Color (.wsc) Header Metadata in OverviewTab
    // =========================================================================
    console.log('[A1] Testing Mono (.ws) vs Color (.wsc) header metadata & checksum badges ...');
    const monoRom = makeHeaderTestRom(tmpDir, 'synthetic_mono_valid.ws', { size: 65536, color: false, gameId: 0x42, corruptChecksum: false });
    const colorBadRom = makeHeaderTestRom(tmpDir, 'synthetic_color_badsum.wsc', { size: 131072, color: true, gameId: 0x43, corruptChecksum: true });
    const colorValidRom = makeHeaderTestRom(tmpDir, 'synthetic_color_valid.wsc', { size: 131072, color: true, gameId: 0x44, corruptChecksum: false });

    await romInput.setInputFiles(monoRom.path);
    await page.waitForFunction(
      (sha) => document.body.innerText.toLowerCase().includes(sha),
      monoRom.sha256,
      { timeout: 15000 },
    );
    let kv = await readOverviewKvMap(page);
    assert.equal(kv['Hardware'], 'WonderSwan Mono', `Expected WonderSwan Mono, got: ${kv['Hardware']}`);
    assert.equal(kv['SHA-256'].toLowerCase(), monoRom.sha256, 'Mono ROM SHA-256 mismatch');
    assert.ok(kv['Header Checksum']?.includes('VALID'), `Expected VALID checksum, got: ${kv['Header Checksum']}`);

    // Clear ROM and load Color ROM with corrupted checksum
    await page.locator('button[title="Clear loaded ROM"]').click();
    await page.waitForFunction(() => !document.body.innerText.includes('WonderSwan Mono'), { timeout: 5000 });

    await romInput.setInputFiles(colorBadRom.path);
    await page.waitForFunction(
      (sha) => document.body.innerText.toLowerCase().includes(sha),
      colorBadRom.sha256,
      { timeout: 15000 },
    );
    kv = await readOverviewKvMap(page);
    assert.equal(kv['Hardware'], 'WonderSwan Color', `Expected WonderSwan Color, got: ${kv['Hardware']}`);
    assert.equal(kv['SHA-256'].toLowerCase(), colorBadRom.sha256, 'Color badsum SHA-256 mismatch');
    assert.ok(kv['Header Checksum']?.includes('MISMATCH'), `Expected MISMATCH checksum, got: ${kv['Header Checksum']}`);

    // Load valid Color ROM
    await romInput.setInputFiles(colorValidRom.path);
    await page.waitForFunction(
      (sha) => document.body.innerText.toLowerCase().includes(sha),
      colorValidRom.sha256,
      { timeout: 15000 },
    );
    kv = await readOverviewKvMap(page);
    assert.equal(kv['Hardware'], 'WonderSwan Color');
    assert.ok(kv['Header Checksum']?.includes('VALID'), `Expected VALID checksum, got: ${kv['Header Checksum']}`);
    console.log('  PASS A1: Mono vs Color hardware, SHA-256, VALID & MISMATCH checksums verified');

    // =========================================================================
    // A2: Palette Swatches — ws.palette.rgb444 vs ws.palette.mono-lut
    // =========================================================================
    console.log('[A2] Testing Palette Swatches (ws.palette.rgb444 vs ws.palette.mono-lut) + PNG/Raw downloads ...');
    const arch = makeArchivistRomAndMap(tmpDir);
    await romInput.setInputFiles(arch.romPath);
    await page.waitForFunction(
      (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12)),
      arch.sha256,
      { timeout: 15000 },
    );

    await page.getByRole('tab', { name: /Asset Browser/i }).click();
    await page.locator('input[aria-label="Load custom asset-map.json"]').setInputFiles(arch.mapPath);
    await page.waitForSelector('button.ws-entry-row', { timeout: 10000 });

    await page.getByRole('button', { name: 'Palettes' }).click();

    // 1) RGB444 palette
    await page.getByRole('button', { name: /arch\.pal\.rgb444/i }).click();
    await page.waitForSelector('canvas.ws-pixel-canvas', { timeout: 10000 });
    await page.waitForFunction(() => {
      const c = document.querySelector('canvas.ws-pixel-canvas');
      if (!c || c.width === 0 || c.height === 0) return false;
      const d = c.getContext('2d').getImageData(0, 0, c.width, c.height).data;
      for (let i = 3; i < d.length; i += 4) if (d[i] > 0) return true;
      return false;
    }, { timeout: 10000 });

    const rgbStats = await page.evaluate(() => {
      const c = document.querySelector('canvas.ws-pixel-canvas');
      const ctx = c.getContext('2d');
      const data = ctx.getImageData(0, 0, c.width, c.height).data;
      let chromatic = 0;
      let nonTransparent = 0;
      for (let i = 0; i < data.length; i += 4) {
        if (data[i + 3] > 0) {
          nonTransparent++;
          if (data[i] !== data[i + 1] || data[i + 1] !== data[i + 2]) chromatic++;
        }
      }
      return { width: c.width, height: c.height, chromatic, nonTransparent };
    });
    assert.ok(rgbStats.nonTransparent > 0, 'RGB444 palette canvas is blank');
    assert.ok(rgbStats.chromatic > 0, `Expected chromatic pixels in RGB444 swatch, got ${JSON.stringify(rgbStats)}`);

    const [rgbPngDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download PNG' }).click(),
    ]);
    const rgbPngBuf = await readDownloadBuffer(rgbPngDl);
    const rgbPngDim = assertValidPng(rgbPngBuf, 'RGB444 PNG');
    assert.equal(rgbPngDim.width, rgbStats.width, 'RGB444 PNG width mismatch');
    assert.equal(rgbPngDim.height, rgbStats.height, 'RGB444 PNG height mismatch');

    const [rgbRawDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download Raw' }).click(),
    ]);
    const rgbRawBuf = await readDownloadBuffer(rgbRawDl);
    assert.equal(rgbRawBuf.length, 32, `Expected 32-byte raw RGB444 palette, got ${rgbRawBuf.length}`);
    assert.ok(rgbRawBuf.equals(arch.buf.subarray(0x0200, 0x0220)), 'RGB444 raw bytes mismatch ROM slice');

    // 2) Mono-LUT palette
    await page.getByRole('button', { name: /arch\.pal\.monolut/i }).click();
    await page.waitForSelector('h3.ws-card-title:has-text("arch.pal.monolut")', { timeout: 10000 });
    await page.waitForFunction(() => {
      const c = document.querySelector('canvas.ws-pixel-canvas');
      if (!c || c.width === 0 || c.height === 0) return false;
      const d = c.getContext('2d').getImageData(0, 0, c.width, c.height).data;
      let nonTransparent = 0;
      let chromatic = 0;
      for (let i = 0; i < d.length; i += 4) {
        if (d[i + 3] > 0) {
          nonTransparent++;
          if (d[i] !== d[i + 1] || d[i + 1] !== d[i + 2]) chromatic++;
        }
      }
      return nonTransparent > 0 && chromatic === 0;
    }, { timeout: 10000 });

    const monoStats = await page.evaluate(() => {
      const c = document.querySelector('canvas.ws-pixel-canvas');
      const ctx = c.getContext('2d');
      const data = ctx.getImageData(0, 0, c.width, c.height).data;
      let chromatic = 0;
      let nonTransparent = 0;
      const lumas = new Set();
      for (let i = 0; i < data.length; i += 4) {
        if (data[i + 3] > 0) {
          nonTransparent++;
          if (data[i] !== data[i + 1] || data[i + 1] !== data[i + 2]) chromatic++;
          lumas.add(data[i]);
        }
      }
      return { width: c.width, height: c.height, chromatic, nonTransparent, distinctLumas: lumas.size };
    });
    assert.ok(monoStats.nonTransparent > 0, 'mono-lut palette canvas is blank');
    assert.equal(monoStats.chromatic, 0, `Expected grayscale-only pixels for mono-lut, found ${monoStats.chromatic} chromatic pixels`);
    assert.ok(monoStats.distinctLumas >= 2, `Expected multiple grayscale shades in mono-lut, got ${monoStats.distinctLumas}`);

    const [monoPngDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download PNG' }).click(),
    ]);
    assertValidPng(await readDownloadBuffer(monoPngDl), 'mono-lut PNG');

    const [monoRawDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download Raw' }).click(),
    ]);
    const monoRawBuf = await readDownloadBuffer(monoRawDl);
    assert.equal(monoRawBuf.length, 16, `Expected 16-byte raw mono-lut palette, got ${monoRawBuf.length}`);
    console.log('  PASS A2: rgb444 (chromatic) & mono-lut (grayscale) palettes + PNG/Raw exports verified');

    // =========================================================================
    // A3: Composite ws.tilemap.ws-word Renderer & Overrides
    // =========================================================================
    console.log('[A3] Testing Composite ws.tilemap.ws-word Renderer, Overrides & Composite PNG ...');
    await page.getByRole('button', { name: 'Tilemaps' }).click();
    await page.getByRole('button', { name: /arch\.map\.000400/i }).click();
    await page.waitForSelector('text=Composite Scene Renderer', { timeout: 10000 });
    const compImgSel = 'img.ws-pixel-canvas[alt$=" composite"]';
    await page.waitForFunction((sel) => {
      const img = document.querySelector(sel);
      return img && img.complete && img.naturalWidth > 0 && img.naturalHeight > 0;
    }, compImgSel, { timeout: 10000 });

    const beforeSrc = await page.locator(compImgSel).getAttribute('src');
    const beforePixels = await sampleImgPixels(page, compImgSel);
    assert.ok(beforePixels && beforePixels.distinctOpaqueColors >= 2, `Composite render appears blank: ${JSON.stringify(beforePixels)}`);

    // Switch palette from arch.pal.rgb444 -> arch.pal.alt
    await page.getByLabel('Composite Palette').selectOption('arch.pal.alt');
    await page.waitForFunction(
      ({ sel, prev }) => {
        const img = document.querySelector(sel);
        return img && img.getAttribute('src') !== prev && img.complete && img.naturalWidth > 0;
      },
      { sel: compImgSel, prev: beforeSrc },
      { timeout: 10000 },
    );
    const afterPalSrc = await page.locator(compImgSel).getAttribute('src');
    const afterPalPixels = await sampleImgPixels(page, compImgSel);
    assert.notEqual(afterPalPixels.hash, beforePixels.hash, 'Switching Composite Palette did not change rendered pixels');

    // Toggle Transparent 0 checkbox
    await page.getByLabel('Transparent 0').check();
    await page.waitForSelector('img.ws-pixel-canvas--checker[alt$=" composite"]', { timeout: 5000 });
    await page.waitForFunction(
      ({ sel, prev }) => {
        const img = document.querySelector(sel);
        return img && img.getAttribute('src') !== prev && img.complete && img.naturalWidth > 0;
      },
      { sel: compImgSel, prev: afterPalSrc },
      { timeout: 10000 },
    );
    const afterTransPixels = await sampleImgPixels(page, compImgSel);
    assert.ok(
      afterTransPixels.hash !== afterPalPixels.hash || afterTransPixels.transparentPixels > afterPalPixels.transparentPixels,
      'Toggling Transparent 0 did not update composite pixels',
    );

    // Download Composite PNG
    const [compPngDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download Composite PNG' }).click(),
    ]);
    const compPngDim = assertValidPng(await readDownloadBuffer(compPngDl), 'Composite PNG');
    assert.equal(compPngDim.width, 64, `Expected 64px composite width, got ${compPngDim.width}`);
    assert.equal(compPngDim.height, 64, `Expected 64px composite height, got ${compPngDim.height}`);
    console.log('  PASS A3: Composite tilemap rendered non-blank, palette & transparent overrides updated pixels, Composite PNG verified');

    // =========================================================================
    // A5 (run while archivist ROM + map are loaded): Export Filtered ZIP
    // =========================================================================
    console.log('[A5] Testing Export Filtered ZIP (PK\\x03\\x04 + .png/.wav/.bin entries) ...');
    await page.getByRole('button', { name: 'All' }).click();
    const [zipDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: /Export Filtered ZIP/i }).click(),
    ]);
    const zipBuf = await readDownloadBuffer(zipDl);
    const zipEntries = parseZipEntries(zipBuf);
    assert.ok(zipEntries.length >= 6, `Expected >= 6 ZIP entries, got ${zipEntries.length}`);
    const names = zipEntries.map((e) => e.name);
    const pngEntry = zipEntries.find((e) => e.name.endsWith('.png'));
    const wavEntry = zipEntries.find((e) => e.name.endsWith('.wav'));
    const binEntry = zipEntries.find((e) => e.name.endsWith('.bin'));
    assert.ok(pngEntry, `Expected .png entry in ZIP, got: ${names.join(', ')}`);
    assert.ok(wavEntry, `Expected .wav entry in ZIP, got: ${names.join(', ')}`);
    assert.ok(binEntry, `Expected .bin entry in ZIP, got: ${names.join(', ')}`);
    assertValidPng(pngEntry.data, `ZIP/${pngEntry.name}`);
    assertValidWav(wavEntry.data, `ZIP/${wavEntry.name}`, { expectNonSilent: true });
    console.log(`  PASS A5: Export Filtered ZIP valid (${zipEntries.length} entries: ${names.join(', ')})`);

    // =========================================================================
    // A4: SoundTab Fallback + Cross-Tab Jump + Transport Controls (Play/Replay/Stop)
    // =========================================================================
    console.log('[A4] Testing SoundTab Fallback, Cross-Tab Jump to Audio/PCM & Transport Controls ...');
    await page.getByRole('tab', { name: /Sound Player/i }).click();
    await page.waitForSelector('text=No Supported Sound Driver Auto-Detected', { timeout: 10000 });
    const fallbackText = await page.textContent('body');
    assert.ok(fallbackText.includes('Unrecognized / Non-Audio ROM'), 'Expected Unrecognized / Non-Audio ROM badge');

    const jumpBtn = page.getByRole('button', { name: /Open Audio Assets in Asset Browser/i });
    assert.ok(await jumpBtn.isVisible(), 'Expected Open Audio Assets in Asset Browser button');
    await jumpBtn.click();

    // Verify we landed on Tab 2 with Audio / PCM filter active and <audio> rendered
    await page.waitForSelector('button[role="tab"][aria-selected="true"]:has-text("2. Live Asset Browser")', { timeout: 10000 });
    await page.waitForSelector('button.ws-btn--primary:has-text("Audio / PCM")', { timeout: 5000 });
    await page.waitForSelector('audio[src^="blob:"]', { timeout: 10000 });

    const [pcmWavDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download WAV' }).click(),
    ]);
    assertValidWav(await readDownloadBuffer(pcmWavDl), 'PCM Audio WAV', { expectNonSilent: true });

    // Load synthetic sound ROM to verify Play -> Replay (instant seek) -> Stop transport controls
    const synSound = makeSyntheticSoundRom(tmpDir);
    await romInput.setInputFiles(synSound.path);
    await page.waitForFunction(
      (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12)),
      synSound.sha256,
      { timeout: 15000 },
    );
    await page.getByRole('tab', { name: /Sound Player/i }).click();
    await page.waitForSelector('text=WonderSwan Sound Synthesizer', { timeout: 15000 });
    await page.getByRole('button', { name: 'Play' }).first().click();
    await page.waitForSelector('button:has-text("Download WAV")', { timeout: 15000 });

    const synBlobSrc = await page.locator('.ws-sound-transport audio').getAttribute('src');
    assert.ok(synBlobSrc && synBlobSrc.startsWith('blob:'), 'Expected blob: audio src');
    await page.evaluate(() => {
      const a = document.querySelector('.ws-sound-transport audio');
      if (a) a.currentTime = 1.0;
    });
    await page.getByRole('button', { name: 'Replay' }).first().click();
    await page.waitForTimeout(100);
    const replaySrc = await page.locator('.ws-sound-transport audio').getAttribute('src');
    assert.equal(replaySrc, synBlobSrc, 'Replay should reuse rendered blob URL (instant seek, no re-synth)');
    const currentTimeAfterReplay = await page.evaluate(() => {
      const a = document.querySelector('.ws-sound-transport audio');
      return a ? a.currentTime : -1;
    });
    assert.ok(currentTimeAfterReplay >= 0 && currentTimeAfterReplay < 0.5, `Expected Replay to seek to 0, got ${currentTimeAfterReplay}`);

    // Click Stop (pauses audio and seeks to 0)
    await page.evaluate(() => {
      const a = document.querySelector('.ws-sound-transport audio');
      if (a) a.currentTime = 1.5;
    });
    await page.getByRole('button', { name: 'Stop', exact: true }).click();
    const stoppedState = await page.evaluate(() => {
      const a = document.querySelector('.ws-sound-transport audio');
      return a ? { paused: a.paused, currentTime: a.currentTime } : null;
    });
    assert.ok(stoppedState && stoppedState.paused === true && stoppedState.currentTime === 0, `Expected Stop to pause & reset currentTime to 0, got ${JSON.stringify(stoppedState)}`);

    // Verify PSG Channel Mute / Solo toggles (CH1..CH4) re-synthesize with channel_mask
    const psgGroup = page.locator('[aria-label="PSG channel mute and solo controls"]');
    await psgGroup.waitFor({ state: 'visible', timeout: 5000 });
    for (const chLabel of ['CH1', 'CH2', 'CH3', 'CH4']) {
      const chBtn = psgGroup.getByRole('button', { name: chLabel, exact: true });
      assert.equal(await chBtn.getAttribute('aria-pressed'), 'true', `${chLabel} should be enabled by default`);
    }

    // Mute CH1 -> triggers re-synthesis with channel_mask=0x0E and reveals Reset button
    const ch1Btn = psgGroup.getByRole('button', { name: 'CH1', exact: true });
    await ch1Btn.click();
    await page.waitForFunction(
      (prev) => {
        const a = document.querySelector('.ws-sound-transport audio');
        return a && a.getAttribute('src') && a.getAttribute('src') !== prev;
      },
      synBlobSrc,
      { timeout: 15000 },
    );
    assert.equal(await ch1Btn.getAttribute('aria-pressed'), 'false', 'CH1 should be muted after click');
    const mutedSrc = await page.locator('.ws-sound-transport audio').getAttribute('src');
    assert.notEqual(mutedSrc, synBlobSrc, 'Muting CH1 should produce a newly synthesized WAV blob URL');
    await page.waitForSelector('text=Active: CH2, CH3, CH4', { timeout: 5000 });

    // Click Reset -> re-enables all 4 PSG channels and re-synthesizes
    const resetBtn = psgGroup.getByRole('button', { name: 'Reset', exact: true });
    await resetBtn.waitFor({ state: 'visible', timeout: 5000 });
    await resetBtn.click();
    await page.waitForFunction(
      (prev) => {
        const a = document.querySelector('.ws-sound-transport audio');
        return a && a.getAttribute('src') && a.getAttribute('src') !== prev;
      },
      mutedSrc,
      { timeout: 15000 },
    );
    assert.equal(await ch1Btn.getAttribute('aria-pressed'), 'true', 'Reset should re-enable CH1');
    console.log('  PASS A4: SoundTab fallback, cross-tab PCM jump, Play/Replay/Stop transport & PSG CH1..CH4 mute/reset verified');

    // =========================================================================
    // A6 (--real-corpus): Real retail Final_Fantasy_Japan.wsc & Makaimura_for_WonderSwan_Japan.ws
    // =========================================================================
    if (args.realCorpus) {
      console.log('[A6] Testing --real-corpus retail ROMs (Final Fantasy WSC & Makaimura WS) ...');
      const retailRoms = [
        {
          label: 'Final Fantasy (WSC)',
          file: path.join(args.corpusDir, 'Final_Fantasy_Japan', 'rom', 'Final_Fantasy_Japan.wsc'),
          // Note: Square famously set footer color=0x00 on FF1 WSC so it boots on Mono to display a WSC-only notice
          expectedHardware: 'WonderSwan Mono',
          expectedTitle: 'Final Fantasy',
        },
        {
          label: 'Makaimura for WonderSwan (WS)',
          file: path.join(args.corpusDir, 'Makaimura_for_WonderSwan_Japan', 'rom', 'Makaimura_for_WonderSwan_Japan.ws'),
          expectedHardware: 'WonderSwan Mono',
          expectedTitle: 'Makaimura',
        },
      ];

      for (const item of retailRoms) {
        assert.ok(fs.existsSync(item.file), `Real corpus ROM not found: ${item.file}`);
        await page.getByRole('tab', { name: /Overview/i }).click();
        await romInput.setInputFiles(item.file);
        await page.waitForFunction(
          (title) => document.body.innerText.includes(`Matched:`) && document.body.innerText.includes(title),
          item.expectedTitle,
          { timeout: 25000 },
        );
        const rKv = await readOverviewKvMap(page);
        assert.equal(rKv['Hardware'], item.expectedHardware, `${item.label}: unexpected hardware ${rKv['Hardware']}`);
        assert.ok(rKv['Header Checksum']?.includes('VALID'), `${item.label}: expected VALID checksum`);

        // Switch to Sound Player and verify driver + tracks
        await page.getByRole('tab', { name: /Sound Player/i }).click();
        await page.waitForSelector('text=WonderSwan Sound Synthesizer', { timeout: 25000 });
        const driverBadge = await page.locator('.ws-sound-transport .ws-badge--ok').first().textContent();
        assert.ok(driverBadge && driverBadge.trim().length > 0, `${item.label}: missing driver badge`);

        // Filter BGM if available so we pick a guaranteed musical track
        const bgmPill = page.locator('button:has-text("BGM (")');
        if (await bgmPill.isVisible()) await bgmPill.click();

        // Click Play on first track
        await page.locator('.ws-entry-list .ws-entry-row button:has-text("Play")').first().click();
        await page.waitForSelector('.ws-sound-transport button:has-text("Download WAV")', { timeout: 30000 });
        await page.waitForSelector('.ws-sound-transport audio[src^="blob:"]', { timeout: 10000 });

        const silentWarn = await page.locator('.ws-sound-transport .ws-badge--warn:has-text("silent")').count();
        assert.equal(silentWarn, 0, `${item.label}: synthesized BGM track was unexpectedly silent`);

        // Verify downloaded WAV is 24 kHz 16-bit stereo non-silent PCM
        const [wavDl] = await Promise.all([
          page.waitForEvent('download'),
          page.locator('.ws-sound-transport button:has-text("Download WAV")').click(),
        ]);
        const wavBuf = await readDownloadBuffer(wavDl);
        const wavMeta = assertValidWav(wavBuf, `${item.label} WAV`, {
          expectNonSilent: true,
          expectChannels: 2,
          expectSampleRate: 24000,
        });
        assert.equal(wavMeta.bitsPerSample, 16, `${item.label}: expected 16-bit WAV`);

        // Test Replay (instant seek to 0, reuses same blob URL)
        const srcBefore = await page.locator('.ws-sound-transport audio').getAttribute('src');
        await page.evaluate(() => {
          const a = document.querySelector('.ws-sound-transport audio');
          if (a) a.currentTime = 2.0;
        });
        await page.locator('.ws-entry-list .ws-entry-row button:has-text("Replay")').first().click();
        await page.waitForTimeout(100);
        const srcAfter = await page.locator('.ws-sound-transport audio').getAttribute('src');
        assert.equal(srcAfter, srcBefore, `${item.label}: Replay should not re-synthesize WAV`);
        const tAfter = await page.evaluate(() => {
          const a = document.querySelector('.ws-sound-transport audio');
          return a ? a.currentTime : -1;
        });
        assert.ok(tAfter >= 0 && tAfter < 0.5, `${item.label}: Replay did not seek to 0 (got ${tAfter})`);

        // Test Stop (pauses audio and seeks to 0)
        await page.evaluate(() => {
          const a = document.querySelector('.ws-sound-transport audio');
          if (a) a.currentTime = 1.5;
        });
        await page.getByRole('button', { name: 'Stop', exact: true }).click();
        const stopSt = await page.evaluate(() => {
          const a = document.querySelector('.ws-sound-transport audio');
          return a ? { paused: a.paused, currentTime: a.currentTime } : null;
        });
        assert.ok(stopSt && stopSt.paused === true && stopSt.currentTime === 0, `${item.label}: Stop did not pause/reset audio (${JSON.stringify(stopSt)})`);
        console.log(`  PASS A6 (${item.label}): driver="${driverBadge.trim()}", WAV=${wavBuf.length} B (24kHz 16-bit stereo), Replay & Stop OK`);
      }
    } else {
      console.log('[A6] Skipped (pass --real-corpus to run retail ROM SoundTab tests)');
    }

    assert.deepEqual(consoleErrors, [], `Console errors detected:\n${consoleErrors.join('\n')}`);
    assert.deepEqual(pageErrors, [], `Page errors detected:\n${pageErrors.join('\n')}`);
    assert.deepEqual(failedRequests, [], `Failed HTTP requests detected:\n${failedRequests.join('\n')}`);

    console.log('\nALL PERSONA 3 (ARCHIVIST) E2E TESTS PASSED (0 console errors, 0 page errors, 0 failed requests).');
  } finally {
    await browser.close();
    fs.rmSync(tmpDir, { recursive: true, force: true });
  }
}

main().catch((err) => {
  console.error('\nPERSONA 3 (ARCHIVIST) E2E FAILED:', err);
  process.exit(1);
});
