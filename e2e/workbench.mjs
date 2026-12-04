#!/usr/bin/env node
/**
 * Real headless Chromium E2E test for WonderSwan Wiki + swankit-wasm /workbench.
 *
 * Usage:
 *   node e2e/workbench.mjs [--url http://127.0.0.1:4173/wonderswan-wiki] [--rom path.wsc] [--save path.sram]
 *
 * When --rom is omitted, synthesizes a valid minimal 128 KiB WonderSwan ROM in memory
 * so CI can verify WASM load, ROM identification, live asset preview + options,
 * composite tilemap rendering, pointer table + Hex/ASCII inspector, sound player,
 * save-def listing, and title-page <RomCoverageMap /> rendering without any copyrighted ROM files.
 */

import crypto from 'node:crypto';
import fs from 'node:fs';
import path from 'node:path';
import os from 'node:os';
import zlib from 'node:zlib';
import assert from 'node:assert/strict';
import { chromium } from 'playwright-core';

function parseArgs(argv) {
  const out = { url: 'http://127.0.0.1:4173/wonderswan-wiki', rom: null, save: null };
  for (let i = 0; i < argv.length; i++) {
    if (argv[i] === '--url' && argv[i + 1]) out.url = argv[++i].replace(/\/+$/, '');
    else if (argv[i] === '--rom' && argv[i + 1]) out.rom = argv[++i];
    else if (argv[i] === '--save' && argv[i + 1]) out.save = argv[++i];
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

function crc32(buf) {
  let c = 0xffffffff;
  for (let i = 0; i < buf.length; i++) {
    c ^= buf[i];
    for (let k = 0; k < 8; k++) {
      c = (c >>> 1) ^ (0xedb88320 & -(c & 1));
    }
  }
  return (c ^ 0xffffffff) >>> 0;
}

function pngChunk(type, data) {
  const typeBuf = Buffer.from(type, 'ascii');
  const lenBuf = Buffer.alloc(4);
  lenBuf.writeUInt32BE(data.length, 0);
  const crcBuf = Buffer.alloc(4);
  crcBuf.writeUInt32BE(crc32(Buffer.concat([typeBuf, data])), 0);
  return Buffer.concat([lenBuf, typeBuf, data, crcBuf]);
}

function makeSyntheticPng(width, height) {
  // RGBA 8-bit PNG with alternating high-contrast checkerboard pixels
  const raw = Buffer.alloc(height * (1 + width * 4));
  for (let y = 0; y < height; y++) {
    const rowOff = y * (1 + width * 4);
    raw[rowOff] = 0; // filter: None
    for (let x = 0; x < width; x++) {
      const px = rowOff + 1 + x * 4;
      const hi = ((x >> 1) + (y >> 1)) % 2 === 0;
      raw[px + 0] = hi ? 0xff : 0x00;
      raw[px + 1] = hi ? 0xff : 0x00;
      raw[px + 2] = hi ? 0xff : 0x00;
      raw[px + 3] = 0xff;
    }
  }
  const ihdr = Buffer.alloc(13);
  ihdr.writeUInt32BE(width, 0);
  ihdr.writeUInt32BE(height, 4);
  ihdr[8] = 8; // bit depth
  ihdr[9] = 6; // color type: RGBA
  ihdr[10] = 0;
  ihdr[11] = 0;
  ihdr[12] = 0;
  const sig = Buffer.from([0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a]);
  return Buffer.concat([
    sig,
    pngChunk('IHDR', ihdr),
    pngChunk('IDAT', zlib.deflateSync(raw)),
    pngChunk('IEND', Buffer.alloc(0)),
  ]);
}

function applyIpsInNode(romBuf, ipsBuf) {
  assert.equal(ipsBuf.subarray(0, 5).toString('ascii'), 'PATCH', 'IPS must start with PATCH');
  const out = Buffer.from(romBuf);
  let pos = 5;
  while (pos + 3 <= ipsBuf.length) {
    if (ipsBuf.subarray(pos, pos + 3).toString('ascii') === 'EOF') {
      return out;
    }
    const offset = (ipsBuf[pos] << 16) | (ipsBuf[pos + 1] << 8) | ipsBuf[pos + 2];
    pos += 3;
    const size = ipsBuf.readUInt16BE(pos);
    pos += 2;
    if (size === 0) {
      const rleSize = ipsBuf.readUInt16BE(pos);
      const val = ipsBuf[pos + 2];
      pos += 3;
      out.fill(val, offset, offset + rleSize);
    } else {
      ipsBuf.copy(out, offset, pos, pos + size);
      pos += size;
    }
  }
  throw new Error('IPS patch missing EOF marker');
}

function makeSyntheticRom(tmpDir, fileName = 'synthetic_test.wsc', seed = 0) {
  const buf = Buffer.alloc(131072, 0xff);

  // 0x0000..0x0200: 32 synthetic 2bpp tiles (16 bytes each)
  for (let i = 0; i < 512; i++) {
    buf[i] = (i * 37 + 0x55 + seed) & 0xff;
  }
  // 0x0200..0x0220: 16-color WonderSwan RGB444 palette (32 bytes)
  for (let c = 0; c < 16; c++) {
    const rgb = ((c & 0xf) << 8) | (((15 - c) & 0xf) << 4) | ((c * 3) & 0xf);
    buf.writeUInt16LE(rgb, 0x0200 + c * 2);
  }
  // 0x0400..0x0480: 8x8 WonderSwan ws-word tilemap (128 bytes)
  for (let i = 0; i < 64; i++) {
    const tileIdx = i % 32;
    const hFlip = i % 3 === 0 ? 0x4000 : 0;
    buf.writeUInt16LE(tileIdx | hFlip, 0x0400 + i * 2);
  }
  // 0x0500..0x0510: 8-entry u16 pointer table (16 bytes)
  for (let i = 0; i < 8; i++) {
    buf.writeUInt16LE(0x0600 + i * 0x20, 0x0500 + i * 2);
  }
  // 0x0520..0x0530: 4-entry WonderSwan far seg:off pointer table (16 bytes, LE off:seg)
  // For 128 KiB (0x20000) ROM, linear ROM window starts at 0xE0000 (seg 0xE000).
  const farPtrs = [
    [0x0200, 0xe000], // E000:0200 -> 0x000200 (syn.pal.000200)
    [0x0400, 0xe000], // E000:0400 -> 0x000400 (syn.map.000400)
    [0x0010, 0x2000], // 2000:0010 -> banked window
    [0x0000, 0xffff], // FFFF:0000 -> 0x01FFF0 (ROM footer / reset vector)
  ];
  for (let i = 0; i < farPtrs.length; i++) {
    buf.writeUInt16LE(farPtrs[i][0], 0x0520 + i * 4);
    buf.writeUInt16LE(farPtrs[i][1], 0x0520 + i * 4 + 2);
  }
  // 0x0540..0x0548: 2-entry width:2, stride:4 pointer table with signed negative hex add (-0x0010)
  buf.writeUInt16LE(0x0210, 0x0540);
  buf.writeUInt16LE(0xbeef, 0x0542); // trailing stride payload ignored by width: 2
  buf.writeUInt16LE(0x0410, 0x0544);
  buf.writeUInt16LE(0xcafe, 0x0546);
  // 0x0550..0x0556: 2-entry 24-bit (width: 3) LE pointer table (6 bytes)
  buf[0x0550] = 0x00;
  buf[0x0551] = 0x02;
  buf[0x0552] = 0x00; // 0x000200
  buf[0x0553] = 0x00;
  buf[0x0554] = 0x04;
  buf[0x0555] = 0x00; // 0x000400

  // 0x0600..0x0620: 32-byte Shift-JIS dialogue block ('あいうえ' + NUL padding) for Mod Studio E2E
  buf.fill(0x00, 0x0600, 0x0620);
  Buffer.from([0x82, 0xa0, 0x82, 0xa2, 0x82, 0xa4, 0x82, 0xa6]).copy(buf, 0x0600);

  // 0x0700..0x0800: non-overlapping 16 synthetic 2bpp tiles (256 bytes) for syn.comp.tiles.000000
  buf.copy(buf, 0x0700, 0x0000, 0x0100);
  // 0x0800..0x0880: non-overlapping 8x8 tilemap (128 bytes) for syn.map.strrel.000400
  buf.copy(buf, 0x0800, 0x0400, 0x0480);

  // Minimal WonderSwan 16-byte footer at end of ROM
  const f = buf.length - 16;
  buf[f + 0] = 0xea; // JMPF reset
  buf[f + 1] = 0x00;
  buf[f + 2] = 0x00;
  buf[f + 3] = 0x00;
  buf[f + 4] = 0xf0;
  buf[f + 5] = 0x00;
  buf[f + 6] = 0x01; // publisher
  buf[f + 7] = 0x01; // color
  buf[f + 8] = (0x01 + seed) & 0xff; // game id
  buf[f + 9] = 0x00; // rev
  buf[f + 10] = 0x02; // 4Mbit / size code
  buf[f + 11] = 0x02; // SRAM 256Kbit
  buf[f + 12] = 0x04; // flags
  buf[f + 13] = 0x00; // mapper 2001
  let sum = 0;
  for (let i = 0; i < buf.length - 2; i++) sum = (sum + buf[i]) & 0xffff;
  buf[f + 14] = sum & 0xff;
  buf[f + 15] = (sum >> 8) & 0xff;

  const sha256 = crypto.createHash('sha256').update(buf).digest('hex');
  const sliceSha = (off, len) =>
    crypto.createHash('sha256').update(buf.subarray(off, off + len)).digest('hex');
  const p = path.join(tmpDir, fileName);
  fs.writeFileSync(p, buf);
  return { path: p, sha256, size: buf.length, sliceSha };
}

function makeSyntheticSoundRom(tmpDir, fileName = 'synthetic_music_chunk.wsc') {
  const buf = Buffer.alloc(131072, 0x00);

  // Pitch table + stereo pan + waveform + envelope tables for ws.sound.music-chunk at 0x1000
  const pt = 0x1000;
  const pitchPrefix = [
    0x3c, 0x02, 0x91, 0x02, 0xdd, 0x02, 0x22, 0x03,
    0x6e, 0x03, 0xb1, 0x03, 0xed, 0x03, 0x23, 0x04,
  ];
  Buffer.from(pitchPrefix).copy(buf, pt);
  for (let i = 8; i < 96; i++) {
    const period = Math.min(0x0440 + i * 4, 0x07f0);
    buf.writeUInt16LE(period, pt + i * 2);
  }

  // Pan L (+0x0C0) & Pan R (+0x0E0)
  const panLeftPrefix = [32, 32, 31, 31, 30, 30, 29, 29, 28, 28, 27, 27, 26, 26, 25, 24];
  Buffer.from(panLeftPrefix).copy(buf, pt + 0x0c0);
  buf.fill(24, pt + 0x0c0 + 16, pt + 0x0c0 + 32);
  buf.fill(24, pt + 0x0e0, pt + 0x0e0 + 32);

  // Wave 0 (+0x100): 50% square
  buf.fill(0x00, pt + 0x100, pt + 0x108);
  buf.fill(0xff, pt + 0x108, pt + 0x110);
  // Env 0 (+0x300): full sustain
  buf.fill(0xff, pt + 0x300, pt + 0x300 + 30);
  // Rel 0 (+0x700): immediate silence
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
    buf[offset + 10] = 4; // 4 channels (0..3)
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

  // Minimal WonderSwan 16-byte footer
  const f = buf.length - 16;
  buf[f + 0] = 0xea;
  buf[f + 4] = 0xf0;
  buf[f + 6] = 0x01;
  buf[f + 7] = 0x01;
  buf[f + 8] = 0x55;
  buf[f + 9] = 0x00;
  buf[f + 10] = 0x02;
  buf[f + 11] = 0x02;
  buf[f + 12] = 0x04;
  buf[f + 13] = 0x00;
  let sum = 0;
  for (let i = 0; i < buf.length - 2; i++) sum = (sum + buf[i]) & 0xffff;
  buf[f + 14] = sum & 0xff;
  buf[f + 15] = (sum >> 8) & 0xff;

  const sha256 = crypto.createHash('sha256').update(buf).digest('hex');
  const p = path.join(tmpDir, fileName);
  fs.writeFileSync(p, buf);
  return { path: p, sha256, size: buf.length };
}

function makeSyntheticAssetMap(synthetic) {
  return {
    schema: 'formatkit.asset-map.v1',
    schema_version: 1,
    kit: 'swankit',
    media: {
      kind: 'flat-rom',
      fingerprint: { rom_sha256: synthetic.sha256 },
      total_bytes: synthetic.size,
    },
    entries: [
      {
        id: 'syn.tiles.000000',
        offset: 0x0000,
        size: 512,
        sha256: synthetic.sliceSha(0x0000, 512),
        status: 'mapped',
        format_id: 'ws.tiles.2bpp-planar',
        mapping: {
          kind: 'raw-image',
          inner_format: 'tiles',
          params: {
            format: { bpp: 2, layout: 'planar', width: 8 },
            relations: { palette: 'syn.pal.000200' },
          },
        },
      },
      {
        id: 'syn.comp.tiles.000000',
        offset: 0x0700,
        size: 256,
        sha256: synthetic.sliceSha(0x0700, 256),
        status: 'mapped',
        format_id: 'ws.data.blob',
        mapping: {
          kind: 'opaque',
          params: {
            inner_format: 'ws.tiles.2bpp-planar',
            format: { bpp: 2, layout: 'planar', width: 8 },
          },
        },
      },
      {
        id: 'syn.pal.000200',
        offset: 0x0200,
        size: 32,
        sha256: synthetic.sliceSha(0x0200, 32),
        status: 'mapped',
        format_id: 'ws.palette.rgb444',
        mapping: {
          kind: 'raw-image',
          inner_format: 'palette',
          params: { format: { palette_format: 'rgb444', palette_index: '0x0' } },
        },
      },
      {
        id: 'syn.map.000400',
        offset: 0x0400,
        size: 128,
        sha256: synthetic.sliceSha(0x0400, 128),
        status: 'mapped',
        format_id: 'ws.tilemap.ws-word',
        mapping: {
          kind: 'raw-image',
          inner_format: 'tilemap',
          params: {
            format: { color: true, entry: 'ws-word', width: '0x8', height: '0x8' },
            relations: {
              tiles: [{ id: 'syn.tiles.000000', at: '0x0', skip: '0x0' }],
              palette: 'syn.pal.000200',
            },
          },
        },
      },
      {
        id: 'syn.map.strrel.000400',
        offset: 0x0800,
        size: 128,
        sha256: synthetic.sliceSha(0x0800, 128),
        status: 'mapped',
        format_id: 'ws.tilemap.ws-word',
        mapping: {
          kind: 'raw-image',
          relations: {
            tiles: 'syn.tiles.000000',
            palette: 'syn.pal.000200',
          },
          params: {
            inner_format: 'ws.tilemap.ws-word',
            format: { color: true, entry: 'ws-word', width: '0x8', height: '0x8' },
          },
        },
      },
      {
        id: 'syn.ptrtbl.000500',
        offset: 0x0500,
        size: 16,
        sha256: synthetic.sliceSha(0x0500, 16),
        status: 'mapped',
        format_id: 'ws.data.pointer-table',
        mapping: {
          kind: 'exe-indexed',
          inner_format: 'pointer-table',
          params: {
            format: {
              count: 8,
              stride: 2,
              pointer: { width: 2, add: 0 },
            },
          },
        },
      },
      {
        id: 'syn.farptrs.000520',
        offset: 0x0520,
        size: 16,
        sha256: synthetic.sliceSha(0x0520, 16),
        status: 'mapped',
        format_id: 'ws.pointer-table',
        mapping: {
          kind: 'exe-indexed',
          inner_format: 'pointer-table',
          params: {
            format: {
              count: 4,
              stride: 4,
              pointer: { width: 4, endian: 'little' },
            },
          },
        },
      },
      {
        id: 'syn.ptrtbl.stride4.000540',
        offset: 0x0540,
        size: 8,
        sha256: synthetic.sliceSha(0x0540, 8),
        status: 'mapped',
        format_id: 'ws.pointer-table',
        mapping: {
          kind: 'exe-indexed',
          inner_format: 'pointer-table',
          params: {
            format: {
              count: 2,
              stride: 4,
              pointer: { width: 2, endian: 'little', add: '-0x0010' },
            },
          },
        },
      },
      {
        id: 'syn.ptrtbl.u24.000550',
        offset: 0x0550,
        size: 6,
        sha256: synthetic.sliceSha(0x0550, 6),
        status: 'mapped',
        format_id: 'ws.pointer-table',
        mapping: {
          kind: 'exe-indexed',
          inner_format: 'pointer-table',
          params: {
            format: {
              count: 2,
              stride: 3,
              pointer: { width: 3, endian: 'little' },
            },
          },
        },
      },
      {
        id: 'syn.text.000600',
        offset: 0x0600,
        size: 32,
        sha256: synthetic.sliceSha(0x0600, 32),
        status: 'mapped',
        format_id: 'ws.text.script-sjis',
        mapping: {
          kind: 'opaque',
          opaque_class: 'script',
          params: {
            terminators: [[0]],
          },
        },
      },
    ],
  };
}

async function main() {
  const args = parseArgs(process.argv.slice(2));
  const tmpDir = fs.mkdtempSync(path.join(os.tmpdir(), 'ws-wiki-e2e-'));
  const synthetic = args.rom ? null : makeSyntheticRom(tmpDir);
  const romPath = args.rom || synthetic.path;
  const chromePath = findChrome();

  const browser = await chromium.launch({
    headless: true,
    ...(chromePath ? { executablePath: chromePath } : {}),
  });

  const consoleErrors = [];
  const pageErrors = [];
  const failedRequests = [];

  try {
    const context = await browser.newContext();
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

    if (synthetic) {
      const synMap = makeSyntheticAssetMap(synthetic);
      await page.route('**/data/asset-maps/synthetic-e2e.json', (route) =>
        route.fulfill({
          status: 200,
          contentType: 'application/json',
          body: JSON.stringify(synMap),
        }),
      );
      await page.route('**/data/rom-maps/synthetic-e2e.json', (route) =>
        route.fulfill({
          status: 200,
          contentType: 'application/json',
          body: JSON.stringify({
            slug: 'synthetic-e2e',
            title: 'Synthetic E2E ROM',
            rom_size: synthetic.size,
            accounted_bytes: 688,
            accounted_pct: 0.5,
            banks: [],
          }),
        }),
      );
    }

    const totalSteps = args.rom ? 6 : 8;

    // 1. Verify Title Page <RomCoverageMap />
    console.log(`[1/${totalSteps}] Checking title page /titles/gransta-chronicle ...`);
    await page.goto(`${args.url}/titles/gransta-chronicle`, { waitUntil: 'networkidle' });
    await page.waitForSelector('canvas', { timeout: 15000 });
    const titleText = await page.textContent('body');
    assert.ok(titleText.includes('Accounted'), 'RomCoverageMap accounted badge missing');
    console.log('  PASS: Title page rendered <RomCoverageMap />');

    // 2. Open /workbench & verify WASM loads cleanly
    const wbUrl = synthetic ? `${args.url}/workbench?title=synthetic-e2e` : `${args.url}/workbench`;
    console.log(`[2/${totalSteps}] Opening /workbench & verifying swankit-wasm init ...`);
    await page.goto(wbUrl, { waitUntil: 'networkidle' });
    await page.waitForFunction(
      () => !document.body.innerText.includes('Initializing swankit-wasm runtime'),
      { timeout: 20000 },
    );
    const wbText = await page.textContent('body');
    assert.ok(!wbText.includes('WASM module not yet installed'), `WASM failed to load:\n${wbText.slice(0, 400)}`);
    console.log('  PASS: swankit-wasm initialized with 0 errors');

    // 3. Upload ROM via hidden file input (same path as drag-and-drop)
    console.log(`[3/${totalSteps}] Loading ROM (${path.basename(romPath)}) into /workbench ...`);
    const romInput = page.locator('input[type="file"][accept*=".wsc"]');
    await romInput.setInputFiles(romPath);
    await page.waitForFunction(
      () => document.body.innerText.includes('SHA-256') && /[0-9a-f]{64}/i.test(document.body.innerText),
      { timeout: 15000 },
    );
    const overviewText = await page.textContent('body');
    assert.ok(overviewText.includes('VALID'), 'Expected VALID header checksum in OverviewTab');
    console.log('  PASS: ROM identified via WASM (64-char SHA-256 + VALID checksum)');

    if (args.rom) {
      // Real ROM mode: wait for async fetchAssetMap + verify_asset_map to complete
      await page.waitForFunction(
        () => document.body.innerText.includes('Verified:'),
        { timeout: 15000 },
      );
      const matchedText = await page.textContent('body');
      assert.ok(matchedText.includes('Matched:'), 'Expected real ROM to auto-match in rom-index.json');
      assert.ok(matchedText.includes('Verified:'), 'Expected WASM verify_asset_map badge');
      console.log('  PASS: Real ROM auto-matched in rom-index.json & verified by WASM');

      console.log('[4/6] Testing Tab 2 (Asset Browser) preview ...');
      await page.getByRole('tab', { name: /Asset Browser/i }).click();
      await page.waitForTimeout(800);
      const assetTabText = await page.textContent('body');
      assert.ok(!assetTabText.includes('Decode error:'), 'Asset preview threw an error');
      const pcmBtn = page.getByRole('button', { name: 'Audio / PCM' });
      if (await pcmBtn.isVisible()) {
        await pcmBtn.click();
        await page.waitForTimeout(500);
      }
      console.log('  PASS: Asset Browser rendered entries & preview cleanly');

      console.log('[5/6] Testing Tab 3 (Sound Player) ...');
      await page.getByRole('tab', { name: /Sound/i }).click();
      await page.waitForTimeout(500);
      console.log('  PASS: Sound Player rendered cleanly');

      console.log('[6/6] Testing Tab 4 (Save Editor) & Tab 5 (Patcher) ...');
      await page.getByRole('tab', { name: /Save Editor/i }).click();
      await page.waitForTimeout(500);
      const saveTabText = await page.textContent('body');
      assert.ok(saveTabText.includes('193') || (await page.locator('select option').count()) >= 193, 'Expected 193 bundled save definitions in Save Editor');
      if (args.save) {
        const saveInput = page.locator('input[type="file"][accept*=".sram"]').first();
        await saveInput.setInputFiles(args.save);
        await page.waitForTimeout(800);
        const inspectedText = await page.textContent('body');
        assert.ok(inspectedText.includes('Download Repaired Save'), 'Expected Save Editor to inspect save and enable download');
        console.log('  PASS: Save Editor inspected real save file cleanly');
      }
      await page.getByRole('tab', { name: /Patcher/i }).click();
      await page.waitForTimeout(400);
      console.log('  PASS: Save Editor & Patcher verified');
    } else {
      // Synthetic ROM mode: exercise Asset Browser inspector, compressed ws.tiles.* classification,
      // palette inspector hiding tile-only controls, Composite Tilemap + string relations.tiles auto-pairing,
      // Pointer Table, Hex+ASCII, Sound Player, Save Editor, and second-ROM load reset
      console.log(`[4/${totalSteps}] Testing Tab 2 (Asset Browser: Graphics Options, Compressed Tiles, Palette Inspector, Composite Tilemap, Pointer Table) ...`);
      await page.getByRole('tab', { name: /Asset Browser/i }).click();
      await page.waitForSelector('img.ws-pixel-canvas', { timeout: 10000 });

      // Exercise Tile Order + Transparent Index 0 + Palette dropdown label/index cap
      await page.getByLabel('Tile Order').selectOption('2x2');
      await page.getByLabel('Transparent Index 0').check();
      await page.waitForSelector('img.ws-pixel-canvas--checker', { timeout: 5000 });
      const palOptText = await page.getByLabel('Palette', { exact: true }).textContent();
      assert.ok(palOptText.includes('rgb444'), `Expected rgb444 label in Palette dropdown, got: ${palOptText}`);
      const subPalCount = await page.getByLabel('Palette Index').locator('option').count();
      assert.equal(subPalCount, 1, `Expected 1 sub-palette option for 32-byte palette, got ${subPalCount}`);
      const tilesText = await page.textContent('body');
      assert.ok(!tilesText.includes('Decode error:'), 'Tileset preview_asset_with_options threw an error');
      assert.ok(tilesText.includes('Hex + ASCII Inspector'), 'Expected Hex + ASCII Inspector on tileset');

      // Verify compressed ws.tiles.* (mapping.params.inner_format) classifies into Images / Tiles
      await page.getByRole('button', { name: 'Images / Tiles' }).click();
      const compTileRow = page.getByRole('button', { name: /syn\.comp\.tiles\.000000/i });
      assert.ok(await compTileRow.isVisible(), 'Expected syn.comp.tiles.000000 under Images / Tiles filter');
      await compTileRow.click();
      await page.waitForSelector('[aria-label="Graphics inspector controls"]', { timeout: 5000 });
      await page.getByRole('button', { name: 'All' }).click();

      // Verify Palette entry hides tile-only Graphics Inspector controls while keeping Zoom & Download PNG
      await page.getByRole('button', { name: /syn\.pal\.000200/i }).click();
      await page.waitForSelector('canvas.ws-pixel-canvas', { timeout: 10000 });
      assert.equal(await page.getByLabel('Pixel Format').count(), 0, 'Pixel Format should be hidden on palette entry');
      assert.equal(await page.getByLabel('Tile Order').count(), 0, 'Tile Order should be hidden on palette entry');
      assert.equal(await page.getByLabel('Transparent Index 0').count(), 0, 'Transparent Index 0 should be hidden on palette entry');
      assert.equal(await page.getByLabel('Palette', { exact: true }).count(), 0, 'Palette dropdown should be hidden on palette entry');
      assert.equal(await page.getByLabel('Palette Index').count(), 0, 'Palette Index should be hidden on palette entry');
      assert.equal(await page.getByLabel('Tiles per row preset').count(), 0, 'Tiles/Row should be hidden on palette entry');
      assert.ok(await page.getByRole('button', { name: 'Download PNG' }).isVisible(), 'Download PNG should stay visible on palette entry');

      // Exercise Composite Tilemap Viewer + controls + compressed tileset in dropdown
      await page.getByRole('button', { name: /syn\.map\.000400/i }).click();
      await page.waitForSelector('text=Composite Scene Renderer', { timeout: 10000 });
      await page.waitForSelector('button:has-text("Download Composite PNG")', { timeout: 10000 });
      const compTilesetOpts = await page.getByLabel('Composite Tileset').textContent();
      assert.ok(compTilesetOpts.includes('syn.comp.tiles.000000'), 'Expected compressed ws.tiles.* in Composite Tileset dropdown');
      await page.getByLabel('Composite Width').fill('8');
      await page.getByLabel('Composite Height').fill('8');
      await page.getByLabel('Composite Pixel Format').selectOption('2bpp-planar');
      await page.getByLabel('Composite Tile Base').fill('0');
      await page.getByLabel('Transparent 0').check();
      await page.waitForSelector('img.ws-pixel-canvas--checker', { timeout: 5000 });
      const compText = await page.textContent('body');
      assert.ok(!compText.includes('Composite error:'), 'render_tilemap_composite threw an error');

      // Exercise string relations.tiles auto-pairing on syn.map.strrel.000400
      await page.getByRole('button', { name: /syn\.map\.strrel\.000400/i }).click();
      await page.waitForSelector('text=Composite Scene Renderer', { timeout: 10000 });
      assert.equal(
        await page.getByLabel('Composite Tileset').inputValue(),
        'syn.tiles.000000',
        'Expected string relations.tiles to auto-pair syn.tiles.000000',
      );
      assert.equal(
        await page.getByLabel('Composite Palette').inputValue(),
        'syn.pal.000200',
        'Expected relations.palette to auto-pair syn.pal.000200',
      );

      // Exercise Pointer Table View + Hex + ASCII Inspector
      await page.getByRole('button', { name: /syn\.ptrtbl\.000500/i }).click();
      await page.waitForSelector('text=Pointer Table View', { timeout: 10000 });
      const ptrText = await page.textContent('body');
      assert.ok(ptrText.includes('0x000600'), 'Expected resolved pointer target 0x000600 in Pointer Table View');

      // Exercise width: 2 with stride: 4 + signed negative hex add (-0x0010)
      await page.getByRole('button', { name: /syn\.ptrtbl\.stride4\.000540/i }).click();
      await page.waitForSelector('text=stride 4', { timeout: 10000 });
      const stride4Text = await page.textContent('body');
      assert.ok(stride4Text.includes('16-bit LE, stride 4'), 'Expected 16-bit LE with stride 4 (width: 2 not overridden by stride: 4)');
      assert.ok(stride4Text.includes('-0x000010'), 'Expected signed negative hex base -0x000010');
      assert.ok(stride4Text.includes('0x000200') && stride4Text.includes('0x000400'), 'Expected stride-4 u16 pointers to resolve to 0x000200 and 0x000400');
      assert.equal(await page.getByLabel('Pointer Mode').count(), 0, 'Pointer Mode selector should only appear for 4-byte pointer tables');

      // Exercise 24-bit (width: 3) pointer table
      await page.getByRole('button', { name: /syn\.ptrtbl\.u24\.000550/i }).click();
      await page.waitForSelector('text=24-bit LE', { timeout: 10000 });
      const u24Text = await page.textContent('body');
      assert.ok(u24Text.includes('0x000200') && u24Text.includes('0x000400'), 'Expected 24-bit pointers to resolve to 0x000200 and 0x000400');

      // Exercise 4-byte WonderSwan Far seg:off pointer table + Auto-detection + Mode switcher + jumpToOffset
      await page.getByRole('button', { name: /syn\.farptrs\.000520/i }).click();
      await page.waitForSelector('text=Auto → Far seg:off', { timeout: 10000 });
      const farPtrText = await page.textContent('body');
      assert.ok(farPtrText.includes('E000:0200'), 'Expected raw far pointer E000:0200');
      assert.ok(farPtrText.includes('0x000200'), 'Expected E000:0200 to resolve to ROM offset 0x000200');
      assert.ok(farPtrText.includes('2000:0010 (banked)'), 'Expected banked window pointer 2000:0010 (banked)');
      assert.ok(farPtrText.includes('0x01FFF0'), 'Expected FFFF:0000 to resolve to ROM offset 0x01FFF0');

      // Switch Pointer Mode: Auto -> Linear u32 -> Far seg:off
      const ptrModeSelect = page.getByLabel('Pointer Mode');
      assert.equal(await ptrModeSelect.inputValue(), 'auto', 'Expected Pointer Mode to default to auto');
      await ptrModeSelect.selectOption('linear32');
      await page.waitForSelector('text=0xE0000200', { timeout: 5000 });
      const linText = await page.textContent('body');
      assert.ok(linText.includes('(out of ROM)'), 'Expected out-of-ROM indicator for 0xE0000200 in Linear u32 mode');
      await ptrModeSelect.selectOption('far-seg-off');
      await page.waitForSelector('text=E000:0200', { timeout: 5000 });

      // Click resolved target button 0x000200 -> jumpToOffset selects syn.pal.000200
      await page.locator('.ws-table button', { hasText: '0x000200' }).first().click();
      await page.waitForSelector('h3.ws-card-title:has-text("syn.pal.000200")', { timeout: 10000 });
      const jumpedText = await page.textContent('body');
      assert.ok(jumpedText.includes('Focus: 0x000200'), 'Expected jumpToOffset to set Focus: 0x000200');
      console.log('  PASS: Graphics inspector, Compressed Tiles, Palette Inspector, Composite Tilemap & Pointer Table (u16/stride4/u24/Far seg:off) verified');

      // Verify loading a second unrecognized ROM resets selectedEntryId & clears matchedTitle
      const secondSynthetic = makeSyntheticRom(tmpDir, 'synthetic_test_2.wsc', 7);
      await romInput.setInputFiles(secondSynthetic.path);
      await page.waitForFunction(
        (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12).toLowerCase()),
        secondSynthetic.sha256,
        { timeout: 15000 },
      );
      // Since syn.ptrtbl.000500 was selected before, after reset AssetBrowser auto-selects first entry (syn.tiles.000000)
      await page.waitForSelector('h3.ws-card-title:has-text("syn.tiles.000000")', { timeout: 10000 });
      await page.getByRole('tab', { name: /Overview/i }).click();
      const secondOverview = await page.textContent('body');
      assert.ok(secondOverview.includes(secondSynthetic.sha256), 'Expected second ROM SHA-256 in Overview');
      assert.ok(!secondOverview.includes('Matched:'), 'Expected Matched badge to be cleared for unrecognized second ROM');
      console.log('  PASS: Second ROM load reset selectedEntryId & cleared matchedTitle');

      console.log(`[5/${totalSteps}] Testing Tab 3 (Sound Player empty state on unrecognized synthetic ROM) ...`);
      await page.getByRole('tab', { name: /Sound/i }).click();
      await page.waitForSelector('text=No Supported Sound Driver Auto-Detected', { timeout: 10000 });
      console.log('  PASS: Sound Player rendered graceful empty state with 0 errors');

      console.log(`[6/${totalSteps}] Testing Tab 3 (lazy Sound Player discovery, playback & tab-switch persistence on synthetic sound ROM) ...`);
      // Switch to Overview before loading the sound ROM so we verify discovery stays lazy until Tab 3 is visited
      await page.getByRole('tab', { name: /Overview/i }).click();
      await page.waitForSelector('text=SHA-256', { timeout: 5000 });
      const soundRom = makeSyntheticSoundRom(tmpDir);
      await romInput.setInputFiles(soundRom.path);
      await page.waitForFunction(
        (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12).toLowerCase()),
        soundRom.sha256,
        { timeout: 15000 },
      );
      await page.waitForTimeout(300);
      const soundTabBtnBefore = await page.getByRole('tab', { name: /Sound Player/i }).textContent();
      assert.ok(
        !soundTabBtnBefore.includes('(2)'),
        `Expected sound discovery to stay lazy on Overview tab, got Tab 3 label: ${soundTabBtnBefore}`,
      );

      // Visiting Tab 3 triggers lazy discovery
      await page.getByRole('tab', { name: /Sound Player/i }).click();
      await page.waitForSelector('text=ws.sound.music-chunk', { timeout: 15000 });
      const soundTabBtnText = await page.getByRole('tab', { name: /Sound Player/i }).textContent();
      assert.ok(soundTabBtnText.includes('(2)'), `Expected Tab 3 badge (2), got: ${soundTabBtnText}`);

      const soundTabText = await page.textContent('body');
      assert.ok(soundTabText.includes('Discovered Tracks (2/2)'), 'Expected 2 discovered tracks');
      assert.ok(soundTabText.includes('4 ch'), 'Expected valid 4 ch channel label');
      assert.ok(!soundTabText.includes('0123 ch'), 'Channel label must not render raw array digits (0123 ch)');
      assert.ok(!soundTabText.includes('Data Seg 0x0000'), 'Data Seg 0x0000 should be omitted when data_segment is 0');

      // Click Play on first track and verify <audio> gets a blob: src + Download WAV appears
      await page.getByRole('button', { name: 'Play' }).first().click();
      await page.waitForSelector('button:has-text("Download WAV")', { timeout: 15000 });
      const audioSrc = await page.locator('audio').first().getAttribute('src');
      assert.ok(audioSrc && audioSrc.startsWith('blob:'), `Expected audio src to be a blob: URL, got: ${audioSrc}`);
      const playingText = await page.textContent('body');
      assert.ok(!playingText.includes('synthesized WAV is silent'), 'Expected audible WAV from synthetic MUSIC chunk');

      // Switch to Overview and back to Sound Player; verify SoundTab stayed mounted with same blob URL
      await page.getByRole('tab', { name: /Overview/i }).click();
      await page.waitForSelector('text=SHA-256', { timeout: 5000 });
      await page.getByRole('tab', { name: /Sound Player/i }).click();
      const persistedAudioSrc = await page.locator('audio').first().getAttribute('src');
      assert.equal(persistedAudioSrc, audioSrc, 'Expected SoundTab <audio> blob URL to persist across tab switches');
      console.log('  PASS: Sound Player discovered ws.sound.music-chunk (2 tracks, 4 ch), synthesized WAV blob, and persisted across tab switches');

      console.log(`[7/${totalSteps}] Checking Tab 4 (193 bundled save definitions, bytes field hex editor, no NaN inputs & honest checksum badge) ...`);
      await page.getByRole('tab', { name: /Save Editor/i }).click();
      await page.waitForTimeout(500);
      const saveDefSelect = page.getByLabel('Save Definition');
      const optCount = await saveDefSelect.locator('option').count();
      assert.ok(optCount >= 193, `Expected >= 193 save def options, got ${optCount}`);

      // Upload a synthetic 32 KiB SRAM filled with 0xAA and inspect under a known multi-field definition
      const synSavePath = path.join(tmpDir, 'synthetic_corrupt.sram');
      fs.writeFileSync(synSavePath, Buffer.alloc(32768, 0xaa));
      const saveFileInput = page.locator('input[type="file"][accept*=".sram"]').last();
      await saveFileInput.setInputFiles(synSavePath);
      await saveDefSelect.selectOption('Alchemist_Marie_Elie_-_Futari_no_Atelier_Japan');
      await page.waitForSelector('input[id^="save-field-"]', { timeout: 10000 });

      const saveFieldCheck = await page.evaluate(() => {
        const inputs = Array.from(document.querySelectorAll('input[id^="save-field-"]'));
        const nanInputs = inputs.filter(
          (el) => el.value === 'NaN' || (el.type === 'number' && Number.isNaN(Number(el.value))),
        );
        const hexTextInputs = inputs.filter(
          (el) => el.type === 'text' && el.classList.contains('ws-mono'),
        );
        return {
          total: inputs.length,
          nanCount: nanInputs.length,
          hexCount: hexTextInputs.length,
          sampleHex: hexTextInputs[0]?.value?.slice(0, 11) ?? '',
        };
      });
      assert.ok(saveFieldCheck.total > 0, 'Expected save fields to render');
      assert.equal(saveFieldCheck.nanCount, 0, `Expected 0 NaN save field inputs, got ${saveFieldCheck.nanCount}`);
      assert.ok(saveFieldCheck.hexCount > 0, 'Expected bytes save fields to render as monospace hex text inputs');
      assert.ok(
        /^[0-9A-F]{2}(\s+[0-9A-F]{2})*/i.test(saveFieldCheck.sampleHex),
        `Expected hex byte preview in bytes field, got: ${saveFieldCheck.sampleHex}`,
      );

      const saveBodyText = await page.textContent('body');
      assert.ok(
        !saveBodyText.includes('Checksums & Mirrors Valid'),
        'Corrupted 0xAA save must NOT display green "Checksums & Mirrors Valid" badge',
      );
      assert.ok(
        saveBodyText.includes('Checksum / Mirror Mismatch') ||
          saveBodyText.includes('No Checksum (Marker / Structure Only)'),
        'Expected honest mismatch or no-checksum badge on synthetic 0xAA save',
      );
      console.log(
        `  PASS: Save Editor loaded ${optCount} defs, rendered ${saveFieldCheck.hexCount} bytes fields as hex (0 NaN), and showed honest checksum badge`,
      );

      console.log(`[8/${totalSteps}] Testing Multi-Asset Mod Studio (PNG Tiles + Shift-JIS Text -> Reload -> Build + Byte/IPS Verify -> Export/Import Validation) ...`);
      await page.goto(`${args.url}/workbench?title=synthetic-e2e`, { waitUntil: 'networkidle' });
      await page.waitForFunction(
        () => !document.body.innerText.includes('Initializing swankit-wasm runtime'),
        { timeout: 20000 },
      );
      await page.locator('input[type="file"][accept*=".wsc"]').setInputFiles(synthetic.path);
      await page.waitForFunction(
        (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12).toLowerCase()),
        synthetic.sha256,
        { timeout: 15000 },
      );

      // Open Tab 2 (Asset Browser) and queue Edit #1: real 64x32 PNG tileset replacement on syn.tiles.000000 (32 2bpp tiles = 8x4 grid)
      await page.getByRole('tab', { name: /Asset Browser/i }).click();
      await page.getByRole('button', { name: /syn\.tiles\.000000/i }).click();
      const modPngPath = path.join(tmpDir, 'mod_tiles_64x32.png');
      fs.writeFileSync(modPngPath, makeSyntheticPng(64, 32));
      await page.locator('input[aria-label="Upload replacement PNG for mod"]').setInputFiles(modPngPath);
      await page.waitForSelector('text=Fits!', { timeout: 10000 });
      await page.getByRole('button', { name: /^Queue in Mod$/i }).click();
      await page.waitForFunction(
        () => {
          const tabs = Array.from(document.querySelectorAll('[role="tab"]'));
          return tabs.some((t) => /Mod Studio.*\(1\)/i.test(t.textContent || ''));
        },
        { timeout: 10000 },
      );

      // Queue Edit #2: non-ASCII Japanese Shift-JIS text edit on syn.text.000600 ('テスト' -> CP932 83 65 83 58 83 67)
      await page.getByRole('button', { name: /syn\.text\.000600/i }).click();
      const textArea = page.getByLabel('Edit text asset for mod');
      await textArea.waitFor({ state: 'visible', timeout: 10000 });
      await textArea.fill('テスト');
      await page.getByRole('button', { name: /Test & Queue in Mod/i }).click();
      await page.waitForSelector('text=Queued text edit in Mod Project', { timeout: 10000 });
      await page.waitForFunction(
        () => {
          const tabs = Array.from(document.querySelectorAll('[role="tab"]'));
          return tabs.some((t) => /Mod Studio.*\(2\)/i.test(t.textContent || ''));
        },
        { timeout: 10000 },
      );

      // Reload the page and re-drop the same synthetic ROM to verify IndexedDB persistence
      await page.reload({ waitUntil: 'networkidle' });
      await page.waitForFunction(
        () => !document.body.innerText.includes('Initializing swankit-wasm runtime'),
        { timeout: 20000 },
      );
      await page.locator('input[type="file"][accept*=".wsc"]').setInputFiles(synthetic.path);
      await page.waitForFunction(
        (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12).toLowerCase()),
        synthetic.sha256,
        { timeout: 15000 },
      );
      await page.waitForFunction(
        () => {
          const tabs = Array.from(document.querySelectorAll('[role="tab"]'));
          return tabs.some((t) => /Mod Studio.*\(2\)/i.test(t.textContent || ''));
        },
        { timeout: 10000 },
      );

      // Open Tab 5 (Patcher & Mod Studio) and build the combined mod
      await page.getByRole('tab', { name: /Mod Studio/i }).click();
      await page.waitForSelector('text=Multi-Asset Mod Project Studio', { timeout: 10000 });
      const studioTableText = await page.locator('.ws-table').first().textContent();
      assert.ok(studioTableText.includes('syn.tiles.000000'), 'Expected persisted syn.tiles.000000 PNG edit after reload');
      assert.ok(studioTableText.includes('syn.text.000600'), 'Expected persisted syn.text.000600 text edit after reload');
      assert.ok(await page.getByLabel('Fix WonderSwan ROM Checksum').isChecked(), 'Expected Fix WonderSwan ROM Checksum checked by default');

      await page.getByRole('button', { name: /Build Mod/i }).click();
      await page.waitForSelector('text=2/2 edits applied', { timeout: 15000 });
      const buildSummaryText = await page.textContent('body');
      assert.ok(buildSummaryText.includes('2/2 edits applied'), 'Expected 2/2 edits applied summary');
      assert.ok(/Checksum 0x[0-9A-F]{4} → 0x[0-9A-F]{4}/.test(buildSummaryText), 'Expected old -> new checksum display');

      const dlIpsBtn = page.getByRole('button', { name: /Download Combined \.ips/i });
      const dlRomBtn = page.getByRole('button', { name: /Download Patched ROM/i });
      assert.ok(await dlIpsBtn.isEnabled(), 'Expected Download Combined .ips button to be enabled');
      assert.ok(await dlRomBtn.isEnabled(), 'Expected Download Patched ROM button to be enabled');

      // Download both Patched ROM and Combined .ips and verify actual output bytes
      const [romDl] = await Promise.all([page.waitForEvent('download'), dlRomBtn.click()]);
      const patchedRomPath = await romDl.path();
      const origRomBuf = fs.readFileSync(synthetic.path);
      const patchedRomBuf = fs.readFileSync(patchedRomPath);
      assert.equal(patchedRomBuf.length, origRomBuf.length, 'Patched ROM size should match original');

      // 1) Verify PNG was tile-encoded (NOT raw \x89PNG signature) and actually changed tileset bytes
      assert.ok(
        !(patchedRomBuf[0] === 0x89 && patchedRomBuf[1] === 0x50 && patchedRomBuf[2] === 0x4e && patchedRomBuf[3] === 0x47),
        'PNG must be tile-encoded into WonderSwan tiles, not written as raw \\x89PNG bytes',
      );
      assert.ok(
        !patchedRomBuf.subarray(0, 32).equals(origRomBuf.subarray(0, 32)),
        'Expected encoded PNG tiles to modify syn.tiles.000000 bytes',
      );

      // 2) Verify Shift-JIS text ('テスト' = 83 65 83 58 83 67 in CP932, NOT UTF-8 E3 83 86...)
      const expectedSjis = Buffer.from([0x83, 0x65, 0x83, 0x58, 0x83, 0x67]);
      assert.ok(
        patchedRomBuf.subarray(0x0600, 0x0606).equals(expectedSjis),
        `Expected CP932 Shift-JIS bytes 83 65 83 58 83 67 at 0x0600, got ${patchedRomBuf.subarray(0x0600, 0x0606).toString('hex')}`,
      );

      // 3) Verify WonderSwan footer checksum is repaired accurately
      let expectedSum = 0;
      for (let i = 0; i < patchedRomBuf.length - 2; i++) {
        expectedSum = (expectedSum + patchedRomBuf[i]) & 0xffff;
      }
      const actualFooterSum = patchedRomBuf.readUInt16LE(patchedRomBuf.length - 2);
      assert.equal(actualFooterSum, expectedSum, `Expected repaired footer checksum 0x${expectedSum.toString(16)}, got 0x${actualFooterSum.toString(16)}`);

      // 4) Download Combined .ips and verify applying it to origRomBuf reproduces patchedRomBuf exactly
      const [ipsDl] = await Promise.all([page.waitForEvent('download'), dlIpsBtn.click()]);
      const ipsPath = await ipsDl.path();
      const ipsBuf = fs.readFileSync(ipsPath);
      const ipsAppliedBuf = applyIpsInNode(origRomBuf, ipsBuf);
      assert.ok(ipsAppliedBuf.equals(patchedRomBuf), 'Applying downloaded .ips to original ROM must match downloaded Patched ROM byte-for-byte');

      // 5) Export .swankit-mod.json and verify clean round-trip import + validation rejections
      const [exportDl] = await Promise.all([
        page.waitForEvent('download'),
        page.getByRole('button', { name: /Export \.swankit-mod\.json/i }).click(),
      ]);
      const exportedJsonPath = await exportDl.path();
      const exportedJsonText = fs.readFileSync(exportedJsonPath, 'utf8');
      const exportedObj = JSON.parse(exportedJsonText);
      assert.equal(exportedObj.schema, 'swankit.mod-project.v1', 'Expected swankit.mod-project.v1 schema');
      assert.equal(exportedObj.project.edits.length, 2, 'Expected 2 edits in exported mod project');

      const importInput = page.locator('input[aria-label="Import .swankit-mod.json"]');
      await importInput.setInputFiles(exportedJsonPath);
      await page.waitForSelector('text=2 queued edits', { timeout: 10000 });

      // Rejection test A: duplicate entryId
      const dupObj = JSON.parse(exportedJsonText);
      dupObj.project.edits.push({ ...dupObj.project.edits[0] });
      const dupPath = path.join(tmpDir, 'dup_entry.swankit-mod.json');
      fs.writeFileSync(dupPath, JSON.stringify(dupObj));
      await importInput.setInputFiles(dupPath);
      await page.waitForSelector('text=Duplicate entryId', { timeout: 10000 });

      // Rejection test B: mismatched romSha256
      const mismatchObj = JSON.parse(exportedJsonText);
      mismatchObj.project.romSha256 = '0'.repeat(64);
      const mismatchPath = path.join(tmpDir, 'mismatch_sha.swankit-mod.json');
      fs.writeFileSync(mismatchPath, JSON.stringify(mismatchObj));
      await importInput.setInputFiles(mismatchPath);
      await page.waitForSelector('text=SHA-256 mismatch', { timeout: 10000 });

      console.log('  PASS: Multi-Asset Mod Studio verified PNG tile encoding, Shift-JIS text encoding, reload persistence, byte-exact IPS + checksum, and Export/Import validation');
    }

    assert.equal(consoleErrors.length, 0, `Console errors: ${consoleErrors.join('; ')}`);
    assert.equal(pageErrors.length, 0, `Page errors: ${pageErrors.join('; ')}`);
    assert.equal(failedRequests.length, 0, `Failed HTTP requests: ${failedRequests.join('; ')}`);
    console.log('\nALL E2E CHECKS PASS (0 console errors, 0 page errors, 0 failed requests)');
  } finally {
    await browser.close();
    fs.rmSync(tmpDir, { recursive: true, force: true });
  }
}

main().catch((err) => {
  console.error('E2E FAILED:', err);
  process.exit(1);
});
