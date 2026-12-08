#!/usr/bin/env node
/**
 * Persona 4 E2E Suite: QA Adversary & Cartography Researcher ("Chaos Tester")
 *
 * Usage:
 *   node e2e/persona-qa-researcher.mjs [--url http://127.0.0.1:4173/wonderswan-wiki] [--real-corpus] [--corpus-dir /mnt/wicks-files/share/wonderswan-corpus/titles]
 *
 * Tests:
 *   Q1: Title Pages <RomCoverageMap /> & <BankHeatmapCanvas /> Integrity (4 real titles, 0 B dark matter, hover tooltip, bank click -> &tab=assets&offset= deep-link)
 *   Q2: Catalog /indexes/games (204 rows, 0 failed requests) & /workbench Manifest Selector (204 slugs)
 *   Q3: Adversarial Corrupt Inputs (0-byte .wsc, 12-byte garbage .wsc, malformed custom asset-map.json, empty asset-map.json, corrupt .sram)
 *   Q4: Session Lifecycle & Cross-ROM State Isolation (clearRom() full reset + matched ROM A -> unrecognized ROM B zero leakage)
 *   Q5: Rapid 5-Tab Cycling Stress Test (3 full cycles in <50ms intervals, 0 errors, SoundTab scan recovery)
 *   Q6: Mobile 390x844 Viewport Audit (/workbench all 5 tabs & /titles/final-fantasy, no severe horizontal overflow, tooltip left >= 0)
 *   Q7: (--real-corpus) Real Final_Fantasy_Japan.wsc Schema JSON adversarial syntax error handling (textarea preserved, 0 WASM panics)
 */

import assert from 'node:assert/strict';
import crypto from 'node:crypto';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { chromium } from 'playwright-core';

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

function writeFooter(buf, { color = true, gameId = 0x11 } = {}) {
  const f = buf.length - 16;
  buf[f + 0] = 0xea;
  buf[f + 4] = 0xf0;
  buf[f + 6] = 0x01;
  buf[f + 7] = color ? 0x01 : 0x00;
  buf[f + 8] = gameId & 0xff;
  buf[f + 9] = 0x00;
  buf[f + 10] = 0x02;
  buf[f + 11] = 0x02;
  buf[f + 12] = 0x04;
  buf[f + 13] = 0x00;
  let sum = 0;
  for (let i = 0; i < buf.length - 2; i++) sum = (sum + buf[i]) & 0xffff;
  buf[f + 14] = sum & 0xff;
  buf[f + 15] = (sum >> 8) & 0xff;
}

function makeSyntheticRom(tmpDir, fileName, seed = 1) {
  const buf = Buffer.alloc(131072, 0xff);
  for (let i = 0; i < 256; i++) buf[i] = (i * 31 + seed * 19) & 0xff;
  // 0x0200..0x0220 RGB444 palette
  for (let c = 0; c < 16; c++) buf.writeUInt16LE(((c & 0xf) << 8) | ((15 - c) << 4) | c, 0x0200 + c * 2);
  // 0x0600..0x0620 Shift-JIS text block ('あいうえ' + NUL padding)
  buf.fill(0x00, 0x0600, 0x0620);
  Buffer.from([0x82, 0xa0, 0x82, 0xa2, 0x82, 0xa4, 0x82, 0xa6]).copy(buf, 0x0600);
  writeFooter(buf, { color: true, gameId: (0x10 + seed) & 0xff });

  const sha256 = crypto.createHash('sha256').update(buf).digest('hex');
  const sliceSha = (off, len) =>
    crypto.createHash('sha256').update(buf.subarray(off, off + len)).digest('hex');
  const p = path.join(tmpDir, fileName);
  fs.writeFileSync(p, buf);
  return { path: p, sha256, size: buf.length, sliceSha };
}

function makeSyntheticSoundRom(tmpDir, fileName = 'qa_sound_stress.wsc') {
  const buf = Buffer.alloc(131072, 0x00);
  const pt = 0x1000;
  Buffer.from([
    0x3c, 0x02, 0x91, 0x02, 0xdd, 0x02, 0x22, 0x03,
    0x6e, 0x03, 0xb1, 0x03, 0xed, 0x03, 0x23, 0x04,
  ]).copy(buf, pt);
  for (let i = 8; i < 96; i++) buf.writeUInt16LE(Math.min(0x0440 + i * 4, 0x07f0), pt + i * 2);
  Buffer.from([32, 32, 31, 31, 30, 30, 29, 29, 28, 28, 27, 27, 26, 26, 25, 24]).copy(buf, pt + 0x0c0);
  buf.fill(24, pt + 0x0c0 + 16, pt + 0x0c0 + 32);
  buf.fill(24, pt + 0x0e0, pt + 0x0e0 + 32);
  buf.fill(0x00, pt + 0x100, pt + 0x108);
  buf.fill(0xff, pt + 0x108, pt + 0x110);
  buf.fill(0xff, pt + 0x300, pt + 0x300 + 30);

  buf.write('MUSIC   ', 0x2000, 'ascii');
  const ch0 = Buffer.from([0xd0, 0x5e, 0xad, 0x02, 0xb0, 0x0f, 0xb2, 0x10, 0x02, 0x32, 0xa8]);
  const ch0Off = 0x18;
  const ch1Off = ch0Off + ch0.length;
  const ch2Off = ch1Off + 1;
  const ch3Off = ch2Off + 1;
  buf.writeUInt16LE(ch3Off + 1, 0x2008);
  buf[0x200a] = 4;
  buf[0x200b] = 1;
  buf[0x200c] = 0x7f;
  buf.writeUInt16LE(ch0Off - 0x10, 0x2010);
  buf.writeUInt16LE(ch1Off - 0x12, 0x2012);
  buf.writeUInt16LE(ch2Off - 0x14, 0x2014);
  buf.writeUInt16LE(ch3Off - 0x16, 0x2016);
  ch0.copy(buf, 0x2000 + ch0Off);
  buf[0x2000 + ch1Off] = 0xa8;
  buf[0x2000 + ch2Off] = 0xa8;
  buf[0x2000 + ch3Off] = 0xa8;

  writeFooter(buf, { color: true, gameId: 0x61 });
  const sha256 = crypto.createHash('sha256').update(buf).digest('hex');
  const p = path.join(tmpDir, fileName);
  fs.writeFileSync(p, buf);
  return { path: p, sha256 };
}

function makeQaAssetMap(rom) {
  return {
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
        id: 'qa.tiles.000000',
        offset: 0x0000,
        size: 256,
        sha256: rom.sliceSha(0x0000, 256),
        status: 'mapped',
        format_id: 'ws.tiles.2bpp-planar',
        mapping: {
          kind: 'raw-image',
          inner_format: 'tiles',
          params: { format: { bpp: 2, layout: 'planar', width: 8 } },
        },
      },
      {
        id: 'qa.pal.000200',
        offset: 0x0200,
        size: 32,
        sha256: rom.sliceSha(0x0200, 32),
        status: 'mapped',
        format_id: 'ws.palette.rgb444',
        mapping: {
          kind: 'raw-image',
          inner_format: 'palette',
          params: { format: { palette_format: 'rgb444', palette_index: '0x0' } },
        },
      },
      {
        id: 'qa.text.000600',
        offset: 0x0600,
        size: 32,
        sha256: rom.sliceSha(0x0600, 32),
        status: 'mapped',
        format_id: 'ws.text.script-sjis',
        mapping: {
          kind: 'opaque',
          opaque_class: 'script',
          params: { terminators: [[0]] },
        },
      },
    ],
  };
}

async function waitForWasmReady(page) {
  await page.waitForFunction(
    () => !document.body.innerText.includes('Initializing swankit-wasm runtime'),
    { timeout: 25000 },
  );
  const text = await page.textContent('body');
  assert.ok(!text.includes('WASM module not yet installed'), 'swankit-wasm failed to load');
}

async function main() {
  const args = parseArgs(process.argv.slice(2));
  const tmpDir = fs.mkdtempSync(path.join(os.tmpdir(), 'ws-persona-qa-'));
  const chromePath = findChrome();

  const browser = await chromium.launch({
    headless: true,
    ...(chromePath ? { executablePath: chromePath } : {}),
  });

  const consoleErrors = [];
  const pageErrors = [];
  const failedRequests = [];

  const attachListeners = (page) => {
    page.on('console', (msg) => {
      if (msg.type() === 'error') consoleErrors.push(msg.text());
    });
    page.on('pageerror', (err) => pageErrors.push(String(err)));
    page.on('response', (res) => {
      if (res.status() >= 400 && !res.url().includes('favicon')) {
        failedRequests.push(`${res.status()} ${res.url()}`);
      }
    });
  };

  try {
    const context = await browser.newContext();
    const page = await context.newPage();
    attachListeners(page);

    // =========================================================================
    // Q1: Title Pages <RomCoverageMap /> & <BankHeatmapCanvas /> Integrity
    // =========================================================================
    console.log('[Q1] Testing Title Pages <RomCoverageMap /> & <BankHeatmapCanvas /> across 4 titles ...');
    const titleSlugs = [
      'final-fantasy',
      'gunpey',
      'dicing-knight',
      'arc-the-lad-kishin-fukkatsu',
    ];

    for (const slug of titleSlugs) {
      await page.goto(`${args.url}/titles/${slug}`, { waitUntil: 'networkidle' });
      const card = page.locator('.ws-card').filter({ hasText: 'ROM Bank Coverage Map' }).first();
      await card.waitFor({ state: 'visible', timeout: 15000 });
      const canvas = card.locator('.ws-heatmap-wrap canvas');
      await canvas.waitFor({ state: 'visible', timeout: 15000 });

      const accountedBadge = await card.locator('.ws-badge--ok').first().textContent();
      assert.ok(accountedBadge && /% Accounted/.test(accountedBadge), `${slug}: missing Accounted badge (${accountedBadge})`);
      const strictBadge = await card.locator('.ws-badge--info').first().textContent();
      assert.ok(strictBadge && /% Strict Typed/.test(strictBadge), `${slug}: missing Strict Typed badge (${strictBadge})`);

      // Verify NO "Unmapped / Dark Matter" row in <RomCoverageMap /> breakdown table
      const darkMatterRows = await card.locator('table tbody tr', { hasText: /Unmapped \/ Dark Matter/i }).count();
      assert.equal(darkMatterRows, 0, `${slug}: unexpected Unmapped / Dark Matter row inside <RomCoverageMap />`);

      // Hover Bank 0x00 and verify tooltip renders
      await canvas.scrollIntoViewIfNeeded();
      const box = await canvas.boundingBox();
      assert.ok(box && box.width > 0 && box.height > 0, `${slug}: canvas has zero bounding box`);
      await page.mouse.move(box.x + 28, box.y + 23);
      const tooltip = card.locator('.ws-heatmap-tooltip');
      await tooltip.waitFor({ state: 'visible', timeout: 5000 });
      const tipText = await tooltip.textContent();
      assert.ok(tipText && tipText.includes('Bank 0x00'), `${slug}: tooltip missing Bank 0x00 (${tipText})`);
      assert.ok(tipText.includes('Dominant:'), `${slug}: tooltip missing Dominant class`);
    }

    // Verify bank click deep-link on final-fantasy -> /workbench?title=final-fantasy&offset=0x010000&tab=assets
    await page.goto(`${args.url}/titles/final-fantasy`, { waitUntil: 'networkidle' });
    const ffCard = page.locator('.ws-card').filter({ hasText: 'ROM Bank Coverage Map' }).first();
    const ffCanvas = ffCard.locator('.ws-heatmap-wrap canvas');
    await ffCanvas.waitFor({ state: 'visible', timeout: 15000 });
    await ffCanvas.scrollIntoViewIfNeeded();
    const ffBox = await ffCanvas.boundingBox();
    // Bank 0x01 is col 1: x = pad(6) + cellW(44) + gap(4) + cellW/2(22) = 76
    await page.mouse.click(ffBox.x + 76, ffBox.y + 23);
    await page.waitForURL(/\/workbench\?.*title=final-fantasy.*offset=0x010000.*tab=assets|\/workbench\?.*tab=assets.*offset=0x010000/i, {
      timeout: 15000,
    });
    await waitForWasmReady(page);
    await page.waitForSelector('button[role="tab"][aria-selected="true"]:has-text("2. Live Asset Browser")', { timeout: 15000 });
    await page.waitForFunction(() => document.body.innerText.includes('Focus: 0x010000'), { timeout: 15000 });
    console.log('  PASS Q1: 4 title pages verified (0 B dark matter, hover tooltip, &tab=assets&offset=0x010000 deep-link)');

    // =========================================================================
    // Q2: Catalog /indexes/games (204 rows) & Manifest Selector (204 slugs)
    // =========================================================================
    console.log('[Q2] Testing /indexes/games catalog (204 rows) & /workbench manifest selector (204 slugs) ...');
    await page.goto(`${args.url}/indexes/games`, { waitUntil: 'networkidle' });
    const catalogRows = await page.locator('article table tbody tr').count();
    assert.equal(catalogRows, 204, `Expected 204 game rows in /indexes/games, got ${catalogRows}`);
    const catalogText = await page.textContent('article');
    assert.ok(catalogText.includes('Color') && catalogText.includes('mono'), 'Expected both Color and mono systems in catalog');

    await page.goto(`${args.url}/workbench`, { waitUntil: 'networkidle' });
    await waitForWasmReady(page);
    const manifestSelect = page.locator('select[aria-label="Select title manifest"]');
    await page.waitForFunction(
      () => document.querySelectorAll('select[aria-label="Select title manifest"] option').length >= 205,
      { timeout: 15000 },
    );
    const slugOptions = await manifestSelect.locator('option').evaluateAll((opts) =>
      opts.map((o) => o.value).filter((v) => v && v.length > 0),
    );
    const uniqueSlugs = new Set(slugOptions);
    assert.equal(uniqueSlugs.size, 204, `Expected 204 unique slugs in manifest selector, got ${uniqueSlugs.size}`);
    console.log('  PASS Q2: /indexes/games has 204 rows & manifest selector has all 204 unique slugs');

    // =========================================================================
    // Q3: Adversarial Corrupt Inputs (0-byte .wsc, 12-byte garbage, bad JSON, corrupt .sram)
    // =========================================================================
    console.log('[Q3] Testing Adversarial Corrupt Inputs (0-byte ROM, 12-byte garbage, malformed JSON, corrupt SRAM) ...');
    const romInput = page.locator('input[type="file"][accept*=".wsc"]');
    const emptyRomPath = path.join(tmpDir, 'empty.wsc');
    const garbageRomPath = path.join(tmpDir, 'garbage.wsc');
    const badJsonPath = path.join(tmpDir, 'bad.json');
    const emptyMapPath = path.join(tmpDir, 'empty-map.json');
    const corruptSramPath = path.join(tmpDir, 'corrupt.sram');

    fs.writeFileSync(emptyRomPath, Buffer.alloc(0));
    fs.writeFileSync(garbageRomPath, Buffer.from([0xde, 0xad, 0xbe, 0xef, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08]));
    fs.writeFileSync(badJsonPath, '{not-valid-json');
    fs.writeFileSync(emptyMapPath, JSON.stringify({ entries: [] }));
    fs.writeFileSync(corruptSramPath, Buffer.alloc(17, 0xff));

    // 1) 0-byte .wsc
    await romInput.setInputFiles(emptyRomPath);
    await page.waitForTimeout(400);
    // 2) 12-byte garbage .wsc
    await romInput.setInputFiles(garbageRomPath);
    await page.waitForTimeout(400);

    // 3) Malformed custom asset-map.json & empty asset-map.json
    const validRom = makeSyntheticRom(tmpDir, 'qa_valid.wsc', 2);
    await romInput.setInputFiles(validRom.path);
    await page.waitForFunction(
      (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12)),
      validRom.sha256,
      { timeout: 15000 },
    );
    await page.getByRole('tab', { name: /Asset Browser/i }).click();
    const customMapInput = page.locator('input[aria-label="Load custom asset-map.json"]');

    await customMapInput.setInputFiles(badJsonPath);
    await page.waitForFunction(() => document.body.innerText.includes('Invalid JSON'), { timeout: 5000 });

    await customMapInput.setInputFiles(emptyMapPath);
    await page.waitForFunction(() => document.body.innerText.includes('contains no entries/assets'), { timeout: 5000 });

    // 4) Corrupt 17-byte .sram
    const saveInput = page.locator('input[type="file"][accept*=".sram"]').first();
    await saveInput.setInputFiles(corruptSramPath);
    await page.getByRole('tab', { name: /Save Editor/i }).click();
    await page.waitForTimeout(600);
    // Ensure zero WASM panics and page stays interactive
    assert.equal(pageErrors.length, 0, `Page errors after corrupt inputs: ${pageErrors.join('; ')}`);
    const hasWasmPanic = consoleErrors.some((e) => /RuntimeError: unreachable|panicked/i.test(e));
    assert.ok(!hasWasmPanic, `WASM panic detected in console: ${consoleErrors.join('; ')}`);
    console.log('  PASS Q3: 0-byte ROM, 12-byte garbage ROM, malformed/empty asset-map JSON & corrupt SRAM handled gracefully with 0 panics');

    // =========================================================================
    // Q4: Session Lifecycle & Cross-ROM State Isolation (clearRom + ROM A -> ROM B)
    // =========================================================================
    console.log('[Q4] Testing Session Lifecycle (clearRom) & Cross-ROM State Isolation (ROM A -> ROM B) ...');
    const romA = makeSyntheticRom(tmpDir, 'qa_rom_a.wsc', 11);
    const romB = makeSyntheticRom(tmpDir, 'qa_rom_b.wsc', 22);
    const mapA = makeQaAssetMap(romA);

    // Use a fresh page with route interception so ROM A auto-matches in rom-index.json
    const q4Page = await context.newPage();
    attachListeners(q4Page);

    await q4Page.route('**/data/rom-index.json', async (route) => {
      const resp = await route.fetch();
      const orig = await resp.json();
      orig[romA.sha256] = {
        slug: 'syn-qa-roma',
        title: 'Synthetic QA ROM A',
        asset_count: mapA.entries.length,
        has_save_def: false,
      };
      await route.fulfill({
        status: 200,
        contentType: 'application/json',
        body: JSON.stringify(orig),
      });
    });
    await q4Page.route('**/data/asset-maps/syn-qa-roma.json', (route) =>
      route.fulfill({ status: 200, contentType: 'application/json', body: JSON.stringify(mapA) }),
    );
    await q4Page.route('**/data/rom-maps/syn-qa-roma.json', (route) =>
      route.fulfill({
        status: 200,
        contentType: 'application/json',
        body: JSON.stringify({
          slug: 'syn-qa-roma',
          title: 'Synthetic QA ROM A',
          rom_size: romA.size,
          accounted_bytes: 320,
          accounted_pct: 0.2,
          banks: [],
        }),
      }),
    );

    await q4Page.goto(`${args.url}/workbench`, { waitUntil: 'networkidle' });
    await waitForWasmReady(q4Page);
    const q4RomInput = q4Page.locator('input[type="file"][accept*=".wsc"]');

    const loadRomAAndStageState = async () => {
      await q4Page.getByRole('tab', { name: /Overview/i }).click();
      await q4RomInput.setInputFiles(romA.path);
      await q4Page.waitForFunction(
        () => document.body.innerText.includes('Matched: Synthetic QA ROM A'),
        { timeout: 15000 },
      );

      // Go to Tab 2, set a search filter, and stage a text edit
      await q4Page.getByRole('tab', { name: /Asset Browser/i }).click();
      await q4Page.waitForSelector('button.ws-entry-row', { timeout: 10000 });
      await q4Page.getByRole('button', { name: /qa\.text\.000600/i }).click();
      const textArea = q4Page.getByLabel('Edit text asset for mod');
      await textArea.waitFor({ state: 'visible', timeout: 10000 });
      await textArea.fill('テスト');
      await q4Page.getByRole('button', { name: /Test & Queue in Mod|Update Queued Text/i }).click();
      await q4Page.waitForFunction(
        () => {
          const tabs = Array.from(document.querySelectorAll('[role="tab"]'));
          return tabs.some((t) => /Mod Studio.*\(1\)/i.test(t.textContent || ''));
        },
        { timeout: 10000 },
      );

      const searchInput = q4Page.locator('input[placeholder="Search id, kind, or 0x offset..."]');
      await searchInput.fill('qa.pal');
      assert.equal(await searchInput.inputValue(), 'qa.pal');
    };

    // Part 1: clearRom() resets matchedTitle, activeSlug, asset map, and staged edits
    await loadRomAAndStageState();
    await q4Page.locator('button[title="Clear loaded ROM"]').click();
    await q4Page.getByRole('tab', { name: /Overview/i }).click();
    await q4Page.waitForTimeout(300);
    const clearedOverview = await q4Page.textContent('body');
    assert.ok(!clearedOverview.includes('Matched: Synthetic QA ROM A'), 'clearRom() leaked Matched badge');
    assert.ok(!clearedOverview.includes(romA.sha256), 'clearRom() leaked ROM A SHA-256');
    const tab5AfterClear = await q4Page.getByRole('tab', { name: /Patcher/i }).textContent();
    assert.ok(!/\(1\)/.test(tab5AfterClear), `clearRom() leaked staged edit badge: ${tab5AfterClear}`);

    // Part 2: Load ROM A (matched + filter + staged edit), then immediately load unrecognized ROM B
    await loadRomAAndStageState();
    await q4RomInput.setInputFiles(romB.path);
    await q4Page.waitForFunction(
      (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12)),
      romB.sha256,
      { timeout: 15000 },
    );
    await q4Page.waitForTimeout(400);

    // Verify ROM A's asset map, search filter, and staged edits did NOT leak into ROM B
    const q4Tab2Search = q4Page.locator('input[placeholder="Search id, kind, or 0x offset..."]');
    if (await q4Tab2Search.count()) {
      assert.equal(await q4Tab2Search.inputValue(), '', 'ROM A search query leaked into ROM B');
    }
    const q4Tab2Text = await q4Page.textContent('body');
    assert.ok(!q4Tab2Text.includes('qa.tiles.000000'), 'ROM A asset map leaked into unrecognized ROM B');
    const tab5AfterRomB = await q4Page.getByRole('tab', { name: /Patcher/i }).textContent();
    assert.ok(!/\(1\)/.test(tab5AfterRomB), `ROM A staged edit leaked into ROM B: ${tab5AfterRomB}`);

    await q4Page.getByRole('tab', { name: /Overview/i }).click();
    const romBOverview = await q4Page.textContent('body');
    assert.ok(romBOverview.includes(romB.sha256), 'Expected ROM B SHA-256 in Overview');
    assert.ok(!romBOverview.includes('Matched: Synthetic QA ROM A'), 'ROM A Matched badge leaked into ROM B');
    await q4Page.close();
    console.log('  PASS Q4: clearRom() full reset & ROM A -> unrecognized ROM B state isolation verified');

    // =========================================================================
    // Q5: Rapid 5-Tab Cycling Stress Test (3 cycles, < 50ms intervals)
    // =========================================================================
    console.log('[Q5] Testing Rapid 5-Tab Cycling Stress Test (3 cycles x 5 tabs at 25ms intervals) ...');
    const soundRom = makeSyntheticSoundRom(tmpDir);
    await page.getByRole('tab', { name: /Overview/i }).click();
    await romInput.setInputFiles(soundRom.path);
    await page.waitForFunction(
      (sha) => document.body.innerText.toLowerCase().includes(sha.slice(0, 12)),
      soundRom.sha256,
      { timeout: 15000 },
    );

    const tabs = [
      page.getByRole('tab', { name: /1\. ROM Overview/i }),
      page.getByRole('tab', { name: /2\. Live Asset Browser/i }),
      page.getByRole('tab', { name: /3\. Sound Player/i }),
      page.getByRole('tab', { name: /4\. Save Editor/i }),
      page.getByRole('tab', { name: /5\. Patcher/i }),
    ];

    for (let cycle = 0; cycle < 3; cycle++) {
      for (const tab of tabs) {
        await tab.click();
        await page.waitForTimeout(25);
      }
    }

    // Return to Sound Player and confirm lazy discovery finishes cleanly without hanging
    await tabs[2].click();
    await page.waitForSelector('text=WonderSwan Sound Synthesizer', { timeout: 15000 });
    const selectedTabText = await page.locator('button[role="tab"][aria-selected="true"]').textContent();
    assert.ok(selectedTabText && selectedTabText.includes('Sound Player'), `Unexpected selected tab: ${selectedTabText}`);
    console.log('  PASS Q5: 3x rapid 5-tab cycling completed with 0 errors and clean SoundTab recovery');

    // =========================================================================
    // Q6: Mobile 390x844 Viewport Audit (/workbench & /titles/final-fantasy)
    // =========================================================================
    console.log('[Q6] Testing Mobile 390x844 Viewport (/workbench & /titles/final-fantasy) ...');
    const mobileCtx = await browser.newContext({ viewport: { width: 390, height: 844 } });
    const mobilePage = await mobileCtx.newPage();
    attachListeners(mobilePage);

    await mobilePage.goto(`${args.url}/workbench`, { waitUntil: 'networkidle' });
    await waitForWasmReady(mobilePage);
    const mobileTabs = mobilePage.locator('button[role="tab"]');
    const mobileTabCount = await mobileTabs.count();
    assert.equal(mobileTabCount, 5, `Expected 5 tabs on mobile workbench, got ${mobileTabCount}`);

    for (let i = 0; i < mobileTabCount; i++) {
      await mobileTabs.nth(i).click();
      await mobilePage.waitForTimeout(150);
      const overflow = await mobilePage.evaluate(() => ({
        scrollWidth: document.documentElement.scrollWidth,
        innerWidth: window.innerWidth,
      }));
      // Guard against severe layout blowup (allow minor native <select> width on 390px)
      assert.ok(
        overflow.scrollWidth <= overflow.innerWidth * 2,
        `Mobile /workbench tab ${i + 1} severe horizontal overflow: scrollWidth=${overflow.scrollWidth} > 2x innerWidth=${overflow.innerWidth}`,
      );
    }

    await mobilePage.goto(`${args.url}/titles/final-fantasy`, { waitUntil: 'networkidle' });
    const mCard = mobilePage.locator('.ws-card').filter({ hasText: 'ROM Bank Coverage Map' }).first();
    const mCanvas = mCard.locator('.ws-heatmap-wrap canvas');
    await mCanvas.waitFor({ state: 'visible', timeout: 15000 });
    const titleOverflow = await mobilePage.evaluate(() => ({
      scrollWidth: document.documentElement.scrollWidth,
      innerWidth: window.innerWidth,
    }));
    assert.ok(
      titleOverflow.scrollWidth <= titleOverflow.innerWidth + 16,
      `Mobile /titles/final-fantasy horizontal overflow: scrollWidth=${titleOverflow.scrollWidth} > innerWidth=${titleOverflow.innerWidth}`,
    );

    // Hover canvas and verify tooltip left >= 0 (clamped inside mobile viewport)
    await mCanvas.scrollIntoViewIfNeeded();
    const mBox = await mCanvas.boundingBox();
    assert.ok(mBox && mBox.width > 0, 'Mobile heatmap canvas has zero width');
    await mobilePage.mouse.move(mBox.x + 28, mBox.y + 23);
    const mTooltip = mCard.locator('.ws-heatmap-tooltip');
    await mTooltip.waitFor({ state: 'visible', timeout: 5000 });
    const tipRect = await mTooltip.boundingBox();
    assert.ok(tipRect && tipRect.x >= 0, `Mobile BankHeatmapCanvas tooltip clipped left: left=${tipRect?.x}`);
    await mobileCtx.close();
    console.log(`  PASS Q6: Mobile 390x844 verified (no severe overflow, tooltip left=${tipRect.x.toFixed(1)}px >= 0)`);

    // =========================================================================
    // Q7 (--real-corpus): Real Retail Final_Fantasy_Japan.wsc Schema Adversarial JSON Test
    // =========================================================================
    if (args.realCorpus) {
      console.log('[Q7] Testing --real-corpus adversarial malformed JSON in Final_Fantasy_Japan.wsc Schema editor ...');
      const ffRomPath = path.join(args.corpusDir, 'Final_Fantasy_Japan', 'rom', 'Final_Fantasy_Japan.wsc');
      assert.ok(fs.existsSync(ffRomPath), `Real corpus ROM not found: ${ffRomPath}`);
      await page.getByRole('tab', { name: /Overview/i }).click();
      await romInput.setInputFiles(ffRomPath);
      await page.waitForFunction(
        () => document.body.innerText.includes('Matched: Final Fantasy') && document.body.innerText.includes('Verified:'),
        { timeout: 25000 },
      );

      await page.getByRole('tab', { name: /Asset Browser/i }).click();
      await page.getByRole('button', { name: 'Schema', exact: true }).click();
      await page.locator('.ws-entry-list button.ws-entry-row').first().click();
      await page.getByRole('button', { name: 'Edit JSON' }).click();
      const jsonArea = page.locator('textarea[aria-label="Edit schema JSON"]');
      await jsonArea.waitFor({ state: 'visible', timeout: 10000 });

      const brokenJson = '{"broken": [1, 2, }';
      await jsonArea.fill(brokenJson);
      await page.getByRole('button', { name: 'Apply JSON Edit' }).click();
      await page.waitForFunction(() => document.body.innerText.includes('Invalid JSON syntax:'), { timeout: 5000 });
      assert.equal(await jsonArea.inputValue(), brokenJson, 'Malformed JSON textarea content should be preserved');
      console.log('  PASS Q7: Real Final Fantasy matched/verified & malformed Schema JSON rejected gracefully');
    } else {
      console.log('[Q7] Skipped (pass --real-corpus to run retail Schema JSON adversarial test)');
    }

    assert.deepEqual(consoleErrors, [], `Console errors detected:\n${consoleErrors.join('\n')}`);
    assert.deepEqual(pageErrors, [], `Page errors detected:\n${pageErrors.join('\n')}`);
    assert.deepEqual(failedRequests, [], `Failed HTTP requests detected:\n${failedRequests.join('\n')}`);

    console.log('\nALL PERSONA 4 (QA RESEARCHER) E2E TESTS PASSED (0 console errors, 0 page errors, 0 failed requests).');
  } finally {
    await browser.close();
    fs.rmSync(tmpDir, { recursive: true, force: true });
  }
}

main().catch((err) => {
  console.error('\nPERSONA 4 (QA RESEARCHER) E2E FAILED:', err);
  process.exit(1);
});
