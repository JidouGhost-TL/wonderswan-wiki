#!/usr/bin/env node
/**
 * Persona 1 E2E Test Suite: ROM Hacker & Fan Translator ("Modder")
 *
 * Usage:
 *   node e2e/persona-translator.mjs [--url http://127.0.0.1:4173/wonderswan-wiki] [--real-corpus]
 *
 * Self-contained Playwright E2E suite (playwright-core + Node stdlib only).
 * Exercises ws.data.schema (formatkit.schema/1) viewing/editing/negative validation,
 * ws.text.ascii editing & overflow guard, ws.tiles.2bpp-planar PNG export & replacement,
 * multi-asset Mod Studio build + .ips round-trip parity, and optional --real-corpus
 * verification against Front_Mission_Japan.wsc.
 */

import crypto from 'node:crypto';
import fs from 'node:fs';
import path from 'node:path';
import os from 'node:os';
import zlib from 'node:zlib';
import assert from 'node:assert/strict';
import { chromium } from 'playwright-core';

const FRONT_MISSION_ROM =
  '/mnt/wicks-files/share/wonderswan-corpus/titles/Front_Mission_Japan/rom/Front_Mission_Japan.wsc';

function parseArgs(argv) {
  const out = {
    url: 'http://127.0.0.1:4173/wonderswan-wiki',
    realCorpus: false,
  };
  for (let i = 0; i < argv.length; i++) {
    if (argv[i] === '--url' && argv[i + 1]) {
      out.url = argv[++i].replace(/\/+$/, '');
    } else if (argv[i] === '--real-corpus') {
      out.realCorpus = true;
    }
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

function makeSyntheticBps(source, target) {
  const chunks = [0x42, 0x50, 0x53, 0x31]; // "BPS1"
  const writeVarInt = (val) => {
    let n = val;
    for (;;) {
      const x = n & 0x7f;
      n = Math.floor(n / 128);
      if (n === 0) {
        chunks.push(0x80 | x);
        return;
      }
      chunks.push(x);
      n -= 1;
    }
  };
  writeVarInt(source.length);
  writeVarInt(target.length);
  writeVarInt(0);

  let pos = 0;
  while (pos < target.length) {
    if (pos < source.length && source[pos] === target[pos]) {
      const start = pos;
      pos++;
      while (pos < target.length && pos < source.length && source[pos] === target[pos]) pos++;
      writeVarInt((pos - start - 1) * 4 + 0); // SourceRead
    } else {
      const start = pos;
      pos++;
      while (pos < target.length && (pos >= source.length || source[pos] !== target[pos])) pos++;
      writeVarInt((pos - start - 1) * 4 + 1); // TargetRead
      for (let i = start; i < pos; i++) chunks.push(target[i]);
    }
  }

  const out = Buffer.alloc(chunks.length + 12);
  Buffer.from(chunks).copy(out, 0);
  out.writeUInt32LE(crc32(source), chunks.length);
  out.writeUInt32LE(crc32(target), chunks.length + 4);
  out.writeUInt32LE(crc32(out.subarray(0, chunks.length + 8)), chunks.length + 8);
  return out;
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
  const sig = Buffer.from([0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a]);
  return Buffer.concat([
    sig,
    pngChunk('IHDR', ihdr),
    pngChunk('IDAT', zlib.deflateSync(raw)),
    pngChunk('IEND', Buffer.alloc(0)),
  ]);
}

function computeWsChecksum(buf) {
  let sum = 0;
  for (let i = 0; i < buf.length - 2; i++) {
    sum = (sum + buf[i]) & 0xffff;
  }
  return sum;
}

/**
 * Synthesize a 128 KiB WonderSwan Color ROM with:
 *   0x0000..0x0010 (16 B): ws.data.schema RecordTable (4 records x 4B: hp u16, atk u8, def u8)
 *   0x0100..0x0120 (32 B): ws.text.ascii ("HELLO WONDERSWAN\0" + NUL padding)
 *   0x0200..0x0400 (512 B): ws.tiles.2bpp-planar (32 tiles, 8x4 = 64x32 px)
 *   0x0400..0x0420 (32 B): ws.palette.rgb444 (16 colors)
 *   0x0500..0x0580 (128 B): ws.tilemap.ws-word (8x8 tilemap)
 *   0x0800..0x0810 (16 B): Untouched sentinel bytes
 *   0x1FFF0..0x20000 (16 B): Valid WonderSwan ROM footer + checksum
 */
function makeSyntheticRom(tmpDir) {
  const buf = Buffer.alloc(131072, 0xff);

  // 0x0000..0x0010: Schema record table (4 records x 4B)
  const records = [
    [100, 20, 10],
    [200, 30, 15],
    [300, 40, 20],
    [400, 50, 25],
  ];
  records.forEach(([hp, atk, def], i) => {
    const off = i * 4;
    buf.writeUInt16LE(hp, off);
    buf[off + 2] = atk;
    buf[off + 3] = def;
  });

  // 0x0100..0x0120: 32-byte ASCII text slot
  buf.fill(0x00, 0x0100, 0x0120);
  buf.write('HELLO WONDERSWAN', 0x0100, 'ascii');

  // 0x0200..0x0400: 32 synthetic 2bpp-planar tiles (16 bytes each = 512 bytes)
  for (let i = 0; i < 512; i++) {
    buf[0x0200 + i] = (i * 37 + 0x55) & 0xff;
  }

  // 0x0400..0x0420: 16-color RGB444 palette (32 bytes)
  for (let c = 0; c < 16; c++) {
    const rgb = ((c & 0xf) << 8) | (((15 - c) & 0xf) << 4) | ((c * 3) & 0xf);
    buf.writeUInt16LE(rgb, 0x0400 + c * 2);
  }

  // 0x0500..0x0580: 8x8 WonderSwan ws-word tilemap (128 bytes)
  for (let i = 0; i < 64; i++) {
    buf.writeUInt16LE(i % 32, 0x0500 + i * 2);
  }

  // 0x0800..0x0810: Untouched sentinel bytes for conservation verification
  Buffer.from([
    0xde, 0xad, 0xbe, 0xef, 0xca, 0xfe, 0xba, 0xbe,
    0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
  ]).copy(buf, 0x0800);

  // WonderSwan 16-byte ROM footer
  const f = buf.length - 16;
  buf[f + 0] = 0xea;
  buf[f + 1] = 0x00;
  buf[f + 2] = 0x00;
  buf[f + 3] = 0x00;
  buf[f + 4] = 0xf0;
  buf[f + 5] = 0x00;
  buf[f + 6] = 0x01; // publisher
  buf[f + 7] = 0x01; // WSC color
  buf[f + 8] = 0x42; // game id
  buf[f + 9] = 0x00; // rev
  buf[f + 10] = 0x02; // size code
  buf[f + 11] = 0x02; // SRAM
  buf[f + 12] = 0x04; // flags
  buf[f + 13] = 0x00; // mapper
  const sum = computeWsChecksum(buf);
  buf[f + 14] = sum & 0xff;
  buf[f + 15] = (sum >> 8) & 0xff;

  const sha256 = crypto.createHash('sha256').update(buf).digest('hex');
  const sliceSha = (off, len) =>
    crypto.createHash('sha256').update(buf.subarray(off, off + len)).digest('hex');
  const romPath = path.join(tmpDir, 'persona1_translator.wsc');
  fs.writeFileSync(romPath, buf);
  return { path: romPath, buf, sha256, size: buf.length, sliceSha };
}

function makeSyntheticAssetMap(tmpDir, rom) {
  const mapObj = {
    schema: 'formatkit.asset-map.v1',
    schema_version: 1,
    kit: 'swankit',
    media: {
      kind: 'flat-rom',
      fingerprint: { rom_sha256: rom.sha256 },
      total_bytes: rom.size,
    },
    entries: [
      {
        id: 'test.schema.stats',
        offset: 0x0000,
        size: 16,
        sha256: rom.sliceSha(0x0000, 16),
        status: 'mapped',
        format_id: 'ws.data.schema',
        mapping: {
          kind: 'exe-indexed',
          inner_format: 'data-schema',
          params: {
            schema: {
              schema_version: 'formatkit.schema/1',
              id: 'ws.test.schema.stats',
              endian: 'little',
              coverage: 'exact',
              outer_guards: [{ kind: 'exact_size', bytes: 16 }],
              body: {
                kind: 'record_table',
                header_bytes: 0,
                trailer_bytes: 0,
                stride: 4,
                count: { kind: 'fixed', count: 4 },
                fields: [
                  {
                    name: 'hp',
                    offset: 0,
                    field_type: { kind: 'u16' },
                    bounds: { min: 1, max: 999 },
                  },
                  {
                    name: 'atk',
                    offset: 2,
                    field_type: { kind: 'u8' },
                    bounds: { min: 0, max: 99 },
                  },
                  {
                    name: 'def',
                    offset: 3,
                    field_type: { kind: 'u8' },
                    bounds: { min: 0, max: 99 },
                  },
                ],
              },
            },
          },
        },
      },
      {
        id: 'test.text.greeting',
        offset: 0x0100,
        size: 32,
        sha256: rom.sliceSha(0x0100, 32),
        status: 'mapped',
        format_id: 'ws.text.ascii',
        mapping: {
          kind: 'opaque',
          inner_format: 'text',
          opaque_class: 'script',
          relations: { charmap: 'ascii' },
          params: {
            terminators: [[0]],
            charmap_source: {
              inline: {
                schema: 'swankit-charmap/1',
                encoding: 'jis-x0201',
              },
            },
          },
        },
      },
      {
        id: 'test.tiles.hero',
        offset: 0x0200,
        size: 512,
        sha256: rom.sliceSha(0x0200, 512),
        status: 'mapped',
        format_id: 'ws.tiles.2bpp-planar',
        mapping: {
          kind: 'raw-image',
          inner_format: 'tiles',
          params: {
            format: { bpp: 2, layout: 'planar', width: 8 },
            relations: { palette: 'test.pal.hero' },
          },
        },
      },
      {
        id: 'test.pal.hero',
        offset: 0x0400,
        size: 32,
        sha256: rom.sliceSha(0x0400, 32),
        status: 'mapped',
        format_id: 'ws.palette.rgb444',
        mapping: {
          kind: 'raw-image',
          inner_format: 'palette',
          params: {
            format: { palette_format: 'rgb444', palette_index: '0x0' },
          },
        },
      },
      {
        id: 'test.tilemap.hud',
        offset: 0x0500,
        size: 128,
        sha256: rom.sliceSha(0x0500, 128),
        status: 'mapped',
        format_id: 'ws.tilemap.ws-word',
        mapping: {
          kind: 'raw-image',
          inner_format: 'tilemap',
          params: {
            format: { color: true, entry: 'ws-word', width: '0x8', height: '0x8' },
            relations: {
              tiles: [{ id: 'test.tiles.hero', at: '0x0', skip: '0x0' }],
              palette: 'test.pal.hero',
            },
          },
        },
      },
    ],
  };

  const mapPath = path.join(tmpDir, 'persona1_asset_map.json');
  fs.writeFileSync(mapPath, JSON.stringify(mapObj, null, 2));
  return mapPath;
}

async function waitForWasmReady(page) {
  await page.waitForFunction(
    () => !document.body.innerText.includes('Initializing swankit-wasm runtime'),
    { timeout: 20000 },
  );
  const body = await page.textContent('body');
  assert.ok(!body.includes('WASM module not yet installed'), 'swankit-wasm failed to initialize');
}

async function main() {
  const args = parseArgs(process.argv.slice(2));
  const tmpDir = fs.mkdtempSync(path.join(os.tmpdir(), 'ws-persona1-'));
  const rom = makeSyntheticRom(tmpDir);
  const assetMapPath = makeSyntheticAssetMap(tmpDir, rom);
  const chromePath = findChrome();

  const browser = await chromium.launch({
    headless: true,
    ...(chromePath ? { executablePath: chromePath } : {}),
  });

  const consoleErrors = [];
  const pageErrors = [];
  const failedRequests = [];

  const assertZeroErrors = (label) => {
    assert.equal(consoleErrors.length, 0, `[${label}] Console errors: ${consoleErrors.join('; ')}`);
    assert.equal(pageErrors.length, 0, `[${label}] Page errors: ${pageErrors.join('; ')}`);
    assert.equal(failedRequests.length, 0, `[${label}] Failed HTTP requests: ${failedRequests.join('; ')}`);
  };

  let passed = 0;
  const totalTests = args.realCorpus ? 7 : 6;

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

    // Open /workbench and load synthetic ROM + custom asset-map.json
    await page.goto(`${args.url}/workbench`, { waitUntil: 'networkidle' });
    await waitForWasmReady(page);

    const romInput = page.locator('input[type="file"][accept*=".wsc"]');
    await romInput.setInputFiles(rom.path);
    await page.waitForFunction(
      (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12).toLowerCase()),
      rom.sha256,
      { timeout: 15000 },
    );

    await page.getByRole('tab', { name: /2\. Live Asset Browser/ }).click();
    await page.locator('input[aria-label="Load custom asset-map.json"]').setInputFiles(assetMapPath);
    await page.waitForSelector('button.ws-entry-row', { timeout: 10000 });

    // =========================================================================
    // T1: ws.data.schema View, Table Preview, Download JSON, & Live JSON Edit Round-Trip
    // =========================================================================
    console.log(`[T1/${totalTests}] ws.data.schema View, Table Preview, Download JSON & Live JSON Edit Round-Trip ...`);
    await page.getByRole('button', { name: 'Schema', exact: true }).click();
    const schemaRow = page.locator('button.ws-entry-row', { hasText: 'test.schema.stats' });
    await schemaRow.waitFor({ state: 'visible', timeout: 10000 });
    await schemaRow.click();

    await page.waitForSelector('text=Schema Preview', { timeout: 10000 });
    await page.waitForSelector('text=ws.test.schema.stats', { timeout: 10000 });
    await page.waitForSelector('text=Table Preview', { timeout: 10000 });

    // Verify table headers and 4 rows (BTreeMap keys may be sorted alphabetically)
    const tableHeaders = await page.locator('table.ws-table.ws-mono thead th').allTextContents();
    assert.equal(tableHeaders[0], '#', `Expected first header to be '#', got ${tableHeaders[0]}`);
    assert.deepEqual(
      [...tableHeaders.slice(1)].sort(),
      ['atk', 'def', 'hp'],
      `Unexpected schema table headers: ${tableHeaders}`,
    );
    const tableRowCount = await page.locator('table.ws-table.ws-mono tbody tr').count();
    assert.equal(tableRowCount, 4, `Expected 4 schema records, got ${tableRowCount}`);

    // Verify JSON <pre>
    const preJsonText = await page.locator('pre.ws-hex-view').first().textContent();
    const parsedPreview = JSON.parse(preJsonText);
    assert.ok(parsedPreview, 'Expected valid JSON in <pre.ws-hex-view>');

    // Click Download JSON and verify valid JSON payload
    const [jsonDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download JSON' }).click(),
    ]);
    assert.equal(jsonDl.suggestedFilename(), 'test.schema.stats.json');
    const downloadedJson = JSON.parse(fs.readFileSync(await jsonDl.path(), 'utf8'));
    const downloadedRecords = Array.isArray(downloadedJson)
      ? downloadedJson
      : downloadedJson.records ?? downloadedJson.rows ?? downloadedJson.entries;
    assert.ok(Array.isArray(downloadedRecords) && downloadedRecords.length === 4, 'Downloaded JSON should contain 4 records');
    assert.equal(downloadedRecords[0].hp, 100);
    assert.equal(downloadedRecords[0].atk, 20);
    assert.equal(downloadedRecords[0].def, 10);

    // Click Edit JSON, modify record 0 (hp: 100 -> 250, atk: 20 -> 75), apply
    await page.getByRole('button', { name: 'Edit JSON' }).click();
    const jsonTextarea = page.getByLabel('Edit schema JSON');
    await jsonTextarea.waitFor({ state: 'visible', timeout: 5000 });
    const draftObj = JSON.parse(await jsonTextarea.inputValue());
    const draftRecs = Array.isArray(draftObj) ? draftObj : draftObj.records ?? draftObj.rows ?? draftObj.entries;
    draftRecs[0].hp = 250;
    draftRecs[0].atk = 75;
    await jsonTextarea.fill(JSON.stringify(draftObj, null, 2));
    await page.getByRole('button', { name: 'Apply JSON Edit' }).click();

    const statusBanner = page.locator('[role="status"]', {
      hasText: /Queued JSON edit in Mod Project/i,
    });
    await statusBanner.waitFor({ state: 'visible', timeout: 10000 });
    const statusText = await statusBanner.textContent();
    assert.match(statusText, /Queued JSON edit in Mod Project/i, `Unexpected JSON status: ${statusText}`);

    // Build in PatcherTab and verify exact bytes + conserved untouched bytes
    await page.getByRole('tab', { name: /5\. Patcher & Mod Studio \(1\)/ }).click();
    await page.getByRole('button', { name: /Build Mod \(1 enabled edit\)/ }).click();
    await page.waitForSelector('text=1/1 edits applied', { timeout: 15000 });

    const [t1RomDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: /Download Patched ROM \(\.wsc\)/ }).click(),
    ]);
    const t1PatchedBuf = fs.readFileSync(await t1RomDl.path());
    assert.equal(t1PatchedBuf.length, rom.size, 'Patched ROM size mismatch');
    // Record 0 at 0x0000..0x0003: hp=250 (0x00FA LE), atk=75 (0x4B), def=10 (0x0A)
    assert.deepEqual(
      Array.from(t1PatchedBuf.subarray(0x0000, 0x0004)),
      [0xfa, 0x00, 0x4b, 0x0a],
      'Expected record 0 bytes [FA 00 4B 0A] at 0x0000..0x0003',
    );
    // Untouched records 1..3 and sentinel block must be conserved bit-for-bit
    assert.ok(
      t1PatchedBuf.subarray(0x0004, 0x0010).equals(rom.buf.subarray(0x0004, 0x0010)),
      'Untouched schema records 1..3 were unexpectedly modified',
    );
    assert.ok(
      t1PatchedBuf.subarray(0x0800, 0x0810).equals(rom.buf.subarray(0x0800, 0x0810)),
      'Untouched sentinel bytes at 0x0800..0x080F were unexpectedly modified',
    );
    // Footer checksum must be valid
    assert.equal(
      t1PatchedBuf.readUInt16LE(t1PatchedBuf.length - 2),
      computeWsChecksum(t1PatchedBuf),
      'Patched ROM WonderSwan footer checksum mismatch',
    );
    assertZeroErrors('T1');
    passed++;
    console.log('  PASS: T1 (ws.data.schema view, Table Preview, Download JSON, live edit & byte-exact ROM patch)');

    // =========================================================================
    // T2: ws.data.schema Negative Validation (Malformed JSON + Out-of-Bounds)
    // =========================================================================
    console.log(`[T2/${totalTests}] ws.data.schema Negative Validation (malformed JSON & out-of-bounds) ...`);
    await page.getByRole('tab', { name: /2\. Live Asset Browser/ }).click();
    await page.getByRole('button', { name: 'Schema', exact: true }).click();
    await page.locator('button.ws-entry-row', { hasText: 'test.schema.stats' }).click();
    await page.waitForSelector('text=Schema Preview', { timeout: 10000 });

    const editJsonBtn = page.getByRole('button', { name: 'Edit JSON' });
    if (await editJsonBtn.isVisible()) {
      await editJsonBtn.click();
    }
    const negTextarea = page.getByLabel('Edit schema JSON');
    await negTextarea.waitFor({ state: 'visible', timeout: 5000 });

    // Sub-case A: Malformed JSON
    const brokenDraft = '{ invalid json [';
    await negTextarea.fill(brokenDraft);
    await page.getByRole('button', { name: 'Apply JSON Edit' }).click();
    const alertA = page.locator('[role="alert"]').first();
    await alertA.waitFor({ state: 'visible', timeout: 10000 });
    assert.match(await alertA.textContent(), /Invalid JSON syntax/i, 'Expected Invalid JSON syntax alert');
    assert.equal(await negTextarea.inputValue(), brokenDraft, 'WIP broken draft should be preserved');

    // Sub-case B: Out-of-bounds integer (atk: 250 > max 99)
    const oobObj = JSON.parse(JSON.stringify(draftObj));
    const oobRecs = Array.isArray(oobObj) ? oobObj : oobObj.records ?? oobObj.rows ?? oobObj.entries;
    oobRecs[0].atk = 250;
    const oobStr = JSON.stringify(oobObj, null, 2);
    await negTextarea.fill(oobStr);
    await page.getByRole('button', { name: 'Apply JSON Edit' }).click();
    const alertB = page.locator('[role="alert"]').first();
    await alertB.waitFor({ state: 'visible', timeout: 10000 });
    const alertBText = await alertB.textContent();
    assert.ok(alertBText.trim().length > 0, 'Expected non-empty bounds validation error in role="alert"');
    assert.equal(await negTextarea.inputValue(), oobStr, 'WIP out-of-bounds draft should be preserved');

    // Revert Draft -> restores previously queued valid JSON (hp=250, atk=75)
    await page.getByRole('button', { name: 'Revert Draft' }).first().click();
    const revertedObj = JSON.parse(await negTextarea.inputValue());
    const revertedRecs = Array.isArray(revertedObj)
      ? revertedObj
      : revertedObj.records ?? revertedObj.rows ?? revertedObj.entries;
    assert.equal(revertedRecs[0].hp, 250, 'Revert Draft should restore queued hp=250');
    assert.equal(revertedRecs[0].atk, 75, 'Revert Draft should restore queued atk=75');

    // Verify prior staged edit still builds cleanly in Mod Studio
    await page.getByRole('tab', { name: /5\. Patcher & Mod Studio \(1\)/ }).click();
    await page.getByRole('button', { name: /Build Mod \(1 enabled edit\)/ }).click();
    await page.waitForSelector('text=1/1 edits applied', { timeout: 15000 });
    assertZeroErrors('T2');
    passed++;
    console.log('  PASS: T2 (malformed JSON & out-of-bounds rejected cleanly; WIP draft & prior staged edit preserved)');

    // =========================================================================
    // T3: ws.text.* Edit & Slot Overflow Guard
    // =========================================================================
    console.log(`[T3/${totalTests}] ws.text.* Edit & Slot Overflow Guard ...`);
    await page.getByRole('tab', { name: /2\. Live Asset Browser/ }).click();
    await page.getByRole('button', { name: 'Text', exact: true }).click();
    const textRow = page.locator('button.ws-entry-row', { hasText: 'test.text.greeting' });
    await textRow.waitFor({ state: 'visible', timeout: 10000 });
    await textRow.click();
    await page.waitForSelector('h3.ws-card-title:has-text("test.text.greeting")', { timeout: 10000 });
    await page.waitForSelector('pre.ws-hex-view:has-text("HELLO WONDERSWAN")', { timeout: 10000 });

    const textPre = await page.locator('pre.ws-hex-view').first().textContent();
    assert.ok(textPre.includes('HELLO WONDERSWAN'), `Expected decoded ASCII text, got: ${textPre}`);

    const textArea = page.getByLabel('Edit text asset for mod');
    await textArea.waitFor({ state: 'visible', timeout: 10000 });

    // Overflow negative check: 64 chars into 32-byte slot
    await textArea.fill('A'.repeat(64));
    await page.waitForSelector('text=over slot capacity', { timeout: 5000 });
    await page.getByRole('button', { name: /Test & Queue in Mod/i }).click();
    const overflowAlert = page.locator('[role="alert"]').first();
    await overflowAlert.waitFor({ state: 'visible', timeout: 10000 });
    const overflowAlertText = await overflowAlert.textContent();
    assert.ok(
      overflowAlertText && overflowAlertText.trim().length > 0,
      'Expected visible validation error banner after clicking Test & Queue in Mod on overflow text',
    );
    const modTabTextAfterOverflow = await page
      .getByRole('tab', { name: /5\. Patcher & Mod Studio/ })
      .textContent();
    assert.match(
      modTabTextAfterOverflow || '',
      /5\. Patcher & Mod Studio \(1\)/,
      `Overflow edit must not be queued; expected (1), got: ${modTabTextAfterOverflow}`,
    );

    // Valid edit: 15 bytes <= 32-byte slot
    await textArea.fill('PATCHED BY MOD!');
    await page.getByRole('button', { name: /Test & Queue in Mod/i }).click();
    await page.waitForSelector('text=Queued text edit in Mod Project', { timeout: 10000 });
    await page.waitForFunction(
      () => {
        const tabs = Array.from(document.querySelectorAll('[role="tab"]'));
        return tabs.some((t) => /5\. Patcher & Mod Studio \(2\)/.test(t.textContent || ''));
      },
      { timeout: 10000 },
    );
    assertZeroErrors('T3');
    passed++;
    console.log('  PASS: T3 (ws.text.ascii overflow guard warned & valid edit queued in Mod Project)');

    // =========================================================================
    // T4: ws.tiles.* PNG Export & Replacement
    // =========================================================================
    console.log(`[T4/${totalTests}] ws.tiles.* PNG Export & Replacement ...`);
    await page.getByRole('button', { name: 'Images / Tiles', exact: true }).click();
    const tilesRow = page.locator('button.ws-entry-row', { hasText: 'test.tiles.hero' });
    await tilesRow.waitFor({ state: 'visible', timeout: 10000 });
    await tilesRow.click();
    await page.waitForSelector('img.ws-pixel-canvas', { timeout: 10000 });

    // Download PNG and verify \x89PNG magic
    const [pngDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download PNG' }).click(),
    ]);
    const exportedPng = fs.readFileSync(await pngDl.path());
    assert.deepEqual(
      Array.from(exportedPng.subarray(0, 4)),
      [0x89, 0x50, 0x4e, 0x47],
      'Downloaded tile PNG must start with \\x89PNG signature',
    );

    // Upload modified 64x32 PNG (32 tiles at 8 tiles/row)
    const modPngPath = path.join(tmpDir, 'modified_hero_64x32.png');
    fs.writeFileSync(modPngPath, makeSyntheticPng(64, 32));
    await page.locator('input[aria-label="Upload replacement PNG for mod"]').setInputFiles(modPngPath);
    await page.waitForSelector('text=Fits!', { timeout: 10000 });
    await page.getByRole('button', { name: /^Queue in Mod$/i }).click();
    await page.waitForFunction(
      () => {
        const tabs = Array.from(document.querySelectorAll('[role="tab"]'));
        return tabs.some((t) => /5\. Patcher & Mod Studio \(3\)/.test(t.textContent || ''));
      },
      { timeout: 10000 },
    );
    assertZeroErrors('T4');
    passed++;
    console.log('  PASS: T4 (ws.tiles.2bpp-planar PNG exported & modified PNG staged in Mod Project)');

    // =========================================================================
    // T5: Multi-Asset Mod Studio & .ips Round-Trip Parity
    // =========================================================================
    console.log(`[T5/${totalTests}] Multi-Asset Mod Studio (json + text + png) & .ips Round-Trip Parity ...`);
    await page.getByRole('tab', { name: /5\. Patcher & Mod Studio \(3\)/ }).click();
    await page.waitForSelector('text=Multi-Asset Mod Project Studio', { timeout: 10000 });

    const tableText = await page.locator('.ws-table').first().textContent();
    assert.ok(tableText.includes('test.schema.stats'), 'Missing schema edit row');
    assert.ok(tableText.includes('test.text.greeting'), 'Missing text edit row');
    assert.ok(tableText.includes('test.tiles.hero'), 'Missing tiles PNG edit row');

    await page.getByRole('button', { name: /Build Mod \(3 enabled edits\)/ }).click();
    await page.waitForSelector('text=3/3 edits applied', { timeout: 15000 });

    const [t5RomDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: /Download Patched ROM \(\.wsc\)/ }).click(),
    ]);
    const t5PatchedBuf = fs.readFileSync(await t5RomDl.path());

    const [t5IpsDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: /Download Combined \.ips/ }).click(),
    ]);
    const ipsPath = await t5IpsDl.path();
    const ipsBuf = fs.readFileSync(ipsPath);

    // Verify IPS header & EOF trailer
    assert.equal(ipsBuf.subarray(0, 5).toString('ascii'), 'PATCH', 'IPS must start with PATCH');
    assert.equal(ipsBuf.subarray(ipsBuf.length - 3).toString('ascii'), 'EOF', 'IPS must end with EOF');

    // Verify all 3 asset modifications landed in patched ROM
    assert.deepEqual(Array.from(t5PatchedBuf.subarray(0x0000, 0x0004)), [0xfa, 0x00, 0x4b, 0x0a]);
    assert.equal(t5PatchedBuf.subarray(0x0100, 0x010f).toString('ascii'), 'PATCHED BY MOD!');
    assert.ok(!t5PatchedBuf.subarray(0x0200, 0x0220).equals(rom.buf.subarray(0x0200, 0x0220)));

    // Re-apply downloaded .ips to the clean ROM via Custom Patch dropzone in PatcherTab
    const customPatchInput = page.locator('input[aria-label="Apply custom .ips or .bps patch"]');
    const [ipsAppliedDl] = await Promise.all([
      page.waitForEvent('download'),
      customPatchInput.setInputFiles(ipsPath),
    ]);
    const ipsAppliedBuf = fs.readFileSync(await ipsAppliedDl.path());
    assert.ok(
      ipsAppliedBuf.equals(t5PatchedBuf),
      'Re-applying downloaded .ips via Custom Patch dropzone must match Mod Studio patched .wsc byte-for-byte',
    );

    // Download Combined .bps, verify BPS1 magic, and re-apply via Custom Patch dropzone for byte-exact parity
    const [t5BpsDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: /Download Combined \.bps/ }).click(),
    ]);
    const bpsPath = await t5BpsDl.path();
    const bpsBuf = fs.readFileSync(bpsPath);
    assert.equal(bpsBuf.subarray(0, 4).toString('ascii'), 'BPS1', 'BPS must start with BPS1 magic');
    assert.ok(bpsBuf.length >= 16, `BPS patch unexpectedly small (${bpsBuf.length} B)`);

    const [bpsAppliedDl] = await Promise.all([
      page.waitForEvent('download'),
      customPatchInput.setInputFiles(bpsPath),
    ]);
    const bpsAppliedBuf = fs.readFileSync(await bpsAppliedDl.path());
    assert.ok(
      bpsAppliedBuf.equals(t5PatchedBuf),
      'Re-applying downloaded .bps via Custom Patch dropzone must match Mod Studio patched .wsc byte-for-byte',
    );
    await page.waitForSelector('text=BPS (CRC32 verified)', { timeout: 5000 });

    // Negative check: corrupt CRC32 .bps must be rejected cleanly with an error banner and 0 console/page errors
    const corruptBpsBuf = Buffer.from(bpsBuf);
    corruptBpsBuf[corruptBpsBuf.length - 1] ^= 0xff;
    const corruptBpsPath = path.join(tmpDir, 'corrupt_crc.bps');
    fs.writeFileSync(corruptBpsPath, corruptBpsBuf);
    await customPatchInput.setInputFiles(corruptBpsPath);
    const bpsErrAlert = page.locator('[role="alert"]', { hasText: /BPS patch CRC32 mismatch/i });
    await bpsErrAlert.waitFor({ state: 'visible', timeout: 10000 });
    assertZeroErrors('T5');
    passed++;
    console.log('  PASS: T5 (3-edit combined build + .ips & .bps round-trip parity + corrupt .bps rejected)');

    // =========================================================================
    // T6: Code / Hex Mods (Unified Build + .bps Parity + Expected-Bytes Guard)
    // =========================================================================
    console.log(`[T6/${totalTests}] Code / Hex Mods (labeled hex hunk + expected guard + bad guard rejection) ...`);
    await page.getByLabel('Code mod label').fill('VWF Sentinel Hook');
    await page.getByLabel('Code mod offset').fill('0x0800');
    await page.getByLabel('Code mod expected bytes (optional)').fill('DE AD BE EF');
    await page.getByLabel('Code mod replacement bytes').fill('90 90 90 90');
    await page.getByRole('button', { name: 'Add Hex Hunk' }).click();

    await page.waitForFunction(
      () => {
        const tabs = Array.from(document.querySelectorAll('[role="tab"]'));
        return tabs.some((t) => /5\. Patcher & Mod Studio \(4\)/.test(t.textContent || ''));
      },
      { timeout: 10000 },
    );

    // Queue a .bps code patch built against the unmodified base ROM (0x0808..0x080B -> 55 AA 55 AA)
    // alongside asset edits + raw hex hunk to verify base-ROM BPS splicing (P0-1)
    const bpsCodeTarget = Buffer.from(rom.buf);
    Buffer.from([0x55, 0xaa, 0x55, 0xaa]).copy(bpsCodeTarget, 0x0808);
    const bpsCodePath = path.join(tmpDir, 'hwf_hook_test.bps');
    fs.writeFileSync(bpsCodePath, makeSyntheticBps(rom.buf, bpsCodeTarget));
    await page.locator('input[aria-label="Queue .bps or .ips code patch"]').setInputFiles(bpsCodePath);
    await page.waitForSelector('text=hwf_hook_test', { timeout: 10000 });

    await page.waitForFunction(
      () => {
        const tabs = Array.from(document.querySelectorAll('[role="tab"]'));
        return tabs.some((t) => /5\. Patcher & Mod Studio \(5\)/.test(t.textContent || ''));
      },
      { timeout: 10000 },
    );

    const codeModTable = page.locator('table[aria-label="Queued Code / Hex Mods"]');
    await codeModTable.waitFor({ state: 'visible', timeout: 5000 });
    const codeTableText = await codeModTable.textContent();
    assert.ok(codeTableText.includes('VWF Sentinel Hook'), 'Expected VWF Sentinel Hook row in Code / Hex Mods table');
    assert.ok(codeTableText.includes('DE AD BE EF'), 'Expected guard bytes preview in Code / Hex Mods table');
    assert.ok(codeTableText.includes('hwf_hook_test'), 'Expected queued .bps code patch row in Code / Hex Mods table');

    await page.getByRole('button', { name: /Build Mod \(5 enabled edits\)/ }).click();
    await page.waitForSelector('text=5/5 edits applied', { timeout: 15000 });

    const [t6RomDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: /Download Patched ROM \(\.wsc\)/ }).click(),
    ]);
    const t6PatchedBuf = fs.readFileSync(await t6RomDl.path());
    assert.equal(t6PatchedBuf.length, rom.size, 'Unified patched ROM size mismatch');
    // Verify asset edits + hex code mod + .bps code patch all landed in one unified ROM
    assert.deepEqual(Array.from(t6PatchedBuf.subarray(0x0000, 0x0004)), [0xfa, 0x00, 0x4b, 0x0a]);
    assert.equal(t6PatchedBuf.subarray(0x0100, 0x010f).toString('ascii'), 'PATCHED BY MOD!');
    assert.deepEqual(
      Array.from(t6PatchedBuf.subarray(0x0800, 0x0804)),
      [0x90, 0x90, 0x90, 0x90],
      'Expected hex code mod bytes [90 90 90 90] at 0x0800..0x0803',
    );
    assert.ok(
      t6PatchedBuf.subarray(0x0804, 0x0808).equals(rom.buf.subarray(0x0804, 0x0808)),
      'Untouched sentinel bytes at 0x0804..0x0807 should remain intact',
    );
    assert.deepEqual(
      Array.from(t6PatchedBuf.subarray(0x0808, 0x080c)),
      [0x55, 0xaa, 0x55, 0xaa],
      'Expected .bps code patch bytes [55 AA 55 AA] at 0x0808..0x080B',
    );
    assert.ok(
      t6PatchedBuf.subarray(0x080c, 0x0810).equals(rom.buf.subarray(0x080c, 0x0810)),
      'Untouched sentinel bytes at 0x080C..0x080F should remain intact',
    );
    assert.equal(
      t6PatchedBuf.readUInt16LE(t6PatchedBuf.length - 2),
      computeWsChecksum(t6PatchedBuf),
      'Unified patched ROM WonderSwan footer checksum mismatch',
    );

    // Download Combined .bps and verify round-trip parity
    const [t6BpsDl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: /Download Combined \.bps/ }).click(),
    ]);
    const t6BpsPath = await t6BpsDl.path();
    const [t6BpsAppliedDl] = await Promise.all([
      page.waitForEvent('download'),
      customPatchInput.setInputFiles(t6BpsPath),
    ]);
    const t6BpsAppliedBuf = fs.readFileSync(await t6BpsAppliedDl.path());
    assert.ok(
      t6BpsAppliedBuf.equals(t6PatchedBuf),
      'Re-applying unified .bps (asset edits + code mods) must match patched .wsc byte-for-byte',
    );

    // Negative check: import a code_mod.json with a bad expected-bytes guard -> must surface in [role="alert"]
    const badCodeModPath = path.join(tmpDir, 'bad_code_mod.json');
    fs.writeFileSync(
      badCodeModPath,
      JSON.stringify({
        code_mods: [
          {
            label: 'Bad Guard Hook',
            offset: '0x0804',
            expected: '00 00 00 00',
            bytes: 'AA BB CC DD',
          },
        ],
      }),
    );
    await page.locator('input[aria-label="Import code_mod.json"]').setInputFiles(badCodeModPath);
    await page.waitForSelector('text=Bad Guard Hook', { timeout: 10000 });
    await page.getByRole('button', { name: /Build Mod \(6 enabled edits\)/ }).click();

    const guardAlert = page.locator('[role="alert"]', { hasText: /Bad Guard Hook/i }).first();
    await guardAlert.waitFor({ state: 'visible', timeout: 10000 });
    const guardAlertText = await guardAlert.textContent();
    assert.match(
      guardAlertText || '',
      /expected|mismatch|differ/i,
      `Expected mismatch details in [role="alert"], got: ${guardAlertText}`,
    );
    await page.waitForSelector('text=5/6 edits applied (Partial)', { timeout: 10000 });
    assertZeroErrors('T6');
    passed++;
    console.log('  PASS: T6 (Code / Hex Mods + base-ROM .bps patch unified build + .bps parity + bad expected-bytes guard rejected)');

    // =========================================================================
    // T7 (--real-corpus): Real retail Front_Mission_Japan.wsc auto-loaded schema check
    // =========================================================================
    if (args.realCorpus) {
      console.log(`[T7/${totalTests}] Real Corpus: Front_Mission_Japan.wsc auto-loaded ws.data.schema ...`);
      assert.ok(
        fs.existsSync(FRONT_MISSION_ROM),
        `Real corpus ROM not found at ${FRONT_MISSION_ROM}`,
      );

      // Fresh workbench load to test clean auto-match
      await page.goto(`${args.url}/workbench`, { waitUntil: 'networkidle' });
      await waitForWasmReady(page);
      await page.locator('input[type="file"][accept*=".wsc"]').setInputFiles(FRONT_MISSION_ROM);

      await page.waitForFunction(
        () =>
          document.body.innerText.includes('Matched:') &&
          document.body.innerText.includes('Verified:'),
        { timeout: 25000 },
      );

      await page.getByRole('tab', { name: /2\. Live Asset Browser/ }).click();
      const schemaFilterBtn = page.getByRole('button', { name: 'Schema', exact: true });
      await schemaFilterBtn.waitFor({ state: 'visible', timeout: 15000 });
      await schemaFilterBtn.click();

      const firstRealSchemaRow = page.locator('button.ws-entry-row').first();
      await firstRealSchemaRow.waitFor({ state: 'visible', timeout: 15000 });
      await firstRealSchemaRow.click();

      await page.waitForSelector('text=Schema Preview', { timeout: 15000 });
      const realJsonText = await page.locator('pre.ws-hex-view').first().textContent();
      assert.ok(realJsonText && realJsonText.trim().length > 2, 'Expected non-empty decoded JSON for real schema');
      const realParsed = JSON.parse(realJsonText);
      assert.ok(realParsed !== null && typeof realParsed === 'object', 'Expected valid JSON object/array');
      assertZeroErrors('T7');
      passed++;
      console.log('  PASS: T7 (Front_Mission_Japan.wsc auto-matched, Schema filtered, real ws.data.schema decoded with 0 errors)');
    }

    assertZeroErrors('FINAL');
    console.log(
      `\nPERSONA 1 (TRANSLATOR) E2E PASS: ${passed}/${totalTests} tests passed (0 console errors, 0 page errors, 0 failed requests)`,
    );
  } finally {
    await browser.close();
    fs.rmSync(tmpDir, { recursive: true, force: true });
  }
}

main().catch((err) => {
  console.error('PERSONA 1 E2E FAILED:', err);
  process.exit(1);
});
