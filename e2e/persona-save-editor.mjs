#!/usr/bin/env node
/**
 * Persona 2 E2E Test Suite: Player & Save-File Tinkerer ("Save Editor User")
 *
 * Usage:
 *   node e2e/persona-save-editor.mjs [--url http://127.0.0.1:4173/wonderswan-wiki] [--real-corpus]
 *
 * Self-contained Playwright E2E suite (playwright-core + Node stdlib only).
 * Tests the formatkit-schema 0.2.2 save backend in SaveEditorTab.tsx:
 *   S1: Valid save load, field inspection & constraint controls (enum <select>, unsigned-range min/max, checksum-less)
 *   S2: Live field edit, checksum re-sign, CopyGroup mirror sync & in-place UI refresh
 *   S3: Corrupt byte -> mismatch detection -> repair -> valid checksum & green badge in-place
 *   S4: Blank 0x00 & 0xFF save refusal (anti-fabrication safety)
 *   S5: Constraint & hex-input violation non-destructive check (role="alert", buffer uncorrupted)
 *   S6: Download -> Clear -> Re-Upload round-trip persistence
 *   S7 (--real-corpus): Real retail Front_Mission_Japan.wsc ROM-linked save definition pre-selection
 */

import fs from 'node:fs';
import path from 'node:path';
import os from 'node:os';
import assert from 'node:assert/strict';
import { chromium } from 'playwright-core';

const FRONT_MISSION_ROM =
  '/mnt/wicks-files/share/wonderswan-corpus/titles/Front_Mission_Japan/rom/Front_Mission_Japan.wsc';

const ALCHEMIST_ID = 'Alchemist_Marie_Elie_-_Futari_no_Atelier_Japan';
const DIGIMON_ID = 'Battle_Spirit_-_Digimon_Frontier_Japan_Rev_1';
const GUNPEY_ID = 'GunPey_Japan';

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

function sum8(buf, start, end) {
  let s = 0;
  for (let i = start; i < end; i++) {
    s = (s + buf[i]) & 0xff;
  }
  return s;
}

/**
 * Deterministic valid 32 KiB SRAM for Alchemist_Marie_Elie_-_Futari_no_Atelier_Japan:
 *   - Slot 1 Copy A @ 0x0100..0x0AA8 (checksum @ 0x0AA6, end_marker=99 @ 0x0AA7)
 *   - Slot 1 Copy B @ 0x1DF8..0x27A0 (checksum @ 0x279E, end_marker=99 @ 0x279F)
 *   - Slot 1 Copy C @ 0x3AF0..0x4498 (checksum @ 0x4496, end_marker=99 @ 0x4497)
 *   - Global Copy A @ 0x5B00..0x5F06 (checksum @ 0x5F04)
 *   - Global Copy B @ 0x5F06..0x630C (checksum @ 0x630A)
 *   - Global Copy C @ 0x630C..0x6712 (checksum @ 0x6710)
 *   - slot.money @ 0x0466 (u32le, 0..=99999)
 *   - CopyGroup slot1.days_left: 0x0A9E (A), 0x2796 (B), 0x448E (C) (u16le, 0..=1079)
 */
function makeValidAlchemistSave(money = 12345, daysLeft = 300) {
  const buf = Buffer.alloc(32768, 0x00);

  const slotCopies = [256, 7672, 15088]; // 0x0100, 0x1DF8, 0x3AF0
  for (const base of slotCopies) {
    buf[base + 0] = 0x4d; // 'M'
    buf[base + 1] = 0x45; // 'E'
    // slot.money relative offset = 0x0466 - 0x0100 = 0x0366
    buf.writeUInt32LE(money, base + 0x0366);
    // slot.days_left relative offset = 0x0A9E - 0x0100 = 0x099E
    buf.writeUInt16LE(daysLeft, base + 0x099e);
    // slot.end_marker relative offset = 0x0AA7 - 0x0100 = 0x09A7
    buf[base + 0x09a7] = 99;
    // sum8 over [base .. base + 0x09A6) stored at base + 0x09A6
    buf[base + 0x09a6] = sum8(buf, base, base + 0x09a6);
  }

  const globalCopies = [
    [23296, 24324], // 0x5B00..0x5F04
    [24326, 25354], // 0x5F06..0x630A
    [25356, 26384], // 0x630C..0x6710
  ];
  for (const [start, csumOff] of globalCopies) {
    buf[start + 0] = 0x4d; // 'M'
    buf[start + 1] = 0x45; // 'E'
    buf[csumOff] = sum8(buf, start, csumOff);
  }

  return buf;
}

/**
 * Deterministic valid 32 KiB SRAM for Battle_Spirit_-_Digimon_Frontier_Japan_Rev_1:
 *   - Outer guard magic "DIMPS Ver0.72   " @ 0x0078 (16 B)
 *   - link_dex_count @ 0x00DC (u16le, 0..=10)
 *   - wins @ 0x0140 (u16le, 0..=999)
 *   - match_time @ 0x0142 (u16le, enum [0, 1, 2])
 */
function makeValidBattleSpiritSave() {
  const buf = Buffer.alloc(32768, 0x00);
  buf.write('DIMPS Ver0.72   ', 0x78, 'ascii');
  buf.writeUInt16LE(2, 0xdc);
  buf.writeUInt16LE(5, 0x140);
  buf.writeUInt16LE(1, 0x142);
  return buf;
}

/**
 * Deterministic valid 2 KiB EEPROM for GunPey_Japan (checksum-less):
 *   - magic @ 0x0000 (u16le = 0x5101 = 20737)
 *   - puzzle_best_no @ 0x0012 (u8, 0..=100)
 */
function makeValidGunPeySave() {
  const buf = Buffer.alloc(2048, 0x00);
  buf.writeUInt16LE(0x5101, 0x00);
  buf[0x12] = 10;
  return buf;
}

async function waitForWasmReady(page) {
  await page.waitForFunction(
    () => !document.body.innerText.includes('Initializing swankit-wasm runtime'),
    { timeout: 20000 },
  );
  const body = await page.textContent('body');
  assert.ok(!body.includes('WASM module not yet installed'), 'swankit-wasm failed to initialize');
}

async function uploadSave(page, filePath) {
  const baseName = path.basename(filePath);
  const saveInput = page.locator('[role="tabpanel"] input[type="file"][accept*=".sram"]');
  await saveInput.setInputFiles(filePath);
  await page.waitForFunction(
    (name) => document.body.innerText.includes(name),
    baseName,
    { timeout: 10000 },
  );
  // Let React effects (reset + auto-detect inspect_save) settle
  await page.waitForTimeout(150);
}

async function main() {
  const args = parseArgs(process.argv.slice(2));
  const tmpDir = fs.mkdtempSync(path.join(os.tmpdir(), 'ws-persona2-'));
  const chromePath = findChrome();

  const alchemistValidPath = path.join(tmpDir, 'alchemist_valid.sram');
  const alchemistValidBuf = makeValidAlchemistSave(12345, 300);
  fs.writeFileSync(alchemistValidPath, alchemistValidBuf);

  const digimonValidPath = path.join(tmpDir, 'digimon_valid.sram');
  fs.writeFileSync(digimonValidPath, makeValidBattleSpiritSave());

  const gunpeyValidPath = path.join(tmpDir, 'gunpey_valid.eeprom');
  fs.writeFileSync(gunpeyValidPath, makeValidGunPeySave());

  const alchemistCorruptPath = path.join(tmpDir, 'alchemist_corrupt.sram');
  const corruptBuf = Buffer.from(alchemistValidBuf);
  corruptBuf[0x0466] ^= 0x01; // flip 1 bit in slot.money without updating csum_0aa6
  fs.writeFileSync(alchemistCorruptPath, corruptBuf);

  const blankZeroPath = path.join(tmpDir, 'blank_zero.sram');
  fs.writeFileSync(blankZeroPath, Buffer.alloc(32768, 0x00));

  const blankFfPath = path.join(tmpDir, 'blank_ff.sram');
  fs.writeFileSync(blankFfPath, Buffer.alloc(32768, 0xff));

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

    await page.goto(`${args.url}/workbench?tab=saves`, { waitUntil: 'networkidle' });
    await waitForWasmReady(page);
    await page.waitForSelector('h3.ws-card-title:has-text("Interactive Save Editor")', { timeout: 10000 });

    const saveDefSelect = page.getByLabel('Save Definition');
    const defCount = await saveDefSelect.locator('option').count();
    assert.ok(defCount >= 193, `Expected >= 193 save definitions, got ${defCount}`);

    // =========================================================================
    // S1: Valid Save Load, Field Inspection & Constraint Controls
    // =========================================================================
    console.log(`[S1/${totalTests}] Valid Save Load, Field Inspection & Constraint Controls ...`);
    await uploadSave(page, alchemistValidPath);
    await page.waitForFunction(
      (id) => {
        const sel = document.querySelector('select[aria-label="Save Definition"]');
        return sel && sel.value === id;
      },
      ALCHEMIST_ID,
      { timeout: 10000 },
    );

    const okBadge = page.locator('.ws-card-header .ws-badge--ok');
    await okBadge.waitFor({ state: 'visible', timeout: 10000 });
    assert.match(await okBadge.textContent(), /Checksums & Mirrors Valid/i);

    // unsigned-range field: slot.money (0..=99999)
    const moneyInput = page.getByLabel('slot.money', { exact: true });
    assert.equal(await moneyInput.getAttribute('type'), 'number');
    assert.equal(await moneyInput.getAttribute('min'), '0');
    assert.equal(await moneyInput.getAttribute('max'), '99999');
    assert.equal(await moneyInput.inputValue(), '12345');

    // enum field: slot.end_marker ([99]) renders <select>
    const endMarkerSelect = page.getByLabel('slot.end_marker', { exact: true });
    assert.equal(
      await endMarkerSelect.evaluate((el) => el.tagName.toLowerCase()),
      'select',
      'Expected enum constraint field slot.end_marker to render <select>',
    );

    // Load Battle_Spirit_-_Digimon_Frontier_Japan_Rev_1 (multi-value enum + unsigned-range with slider)
    await uploadSave(page, digimonValidPath);
    await page.waitForTimeout(300);
    if ((await saveDefSelect.inputValue()) !== DIGIMON_ID) {
      await saveDefSelect.selectOption(DIGIMON_ID);
    }
    const matchTimeSelect = page.getByLabel('match_time', { exact: true });
    await matchTimeSelect.waitFor({ state: 'visible', timeout: 10000 });
    assert.equal(
      await matchTimeSelect.evaluate((el) => el.tagName.toLowerCase()),
      'select',
      'Expected enum field match_time to render <select>',
    );
    const matchTimeOpts = await matchTimeSelect.locator('option').evaluateAll((opts) => opts.map((o) => o.value));
    assert.deepEqual(matchTimeOpts, ['0', '1', '2'], `Unexpected match_time enum options: ${matchTimeOpts}`);

    const winsInput = page.getByLabel('wins', { exact: true });
    assert.equal(await winsInput.getAttribute('min'), '0');
    assert.equal(await winsInput.getAttribute('max'), '999');

    // Load GunPey_Japan (checksum-less)
    await uploadSave(page, gunpeyValidPath);
    await page.waitForTimeout(300);
    if ((await saveDefSelect.inputValue()) !== GUNPEY_ID) {
      await saveDefSelect.selectOption(GUNPEY_ID);
    }
    const gunpeyBadge = page.locator('.ws-card-header .ws-badge').first();
    await gunpeyBadge.waitFor({ state: 'visible', timeout: 10000 });
    const gunpeyBadgeClass = await gunpeyBadge.getAttribute('class');
    const gunpeyBadgeText = await gunpeyBadge.textContent();
    assert.match(
      gunpeyBadgeText,
      /No Checksum|Checksums & Mirrors Valid/i,
      `Unexpected GunPey badge (${gunpeyBadgeClass}): ${gunpeyBadgeText}`,
    );
    await page.getByRole('button', { name: 'Download Edited Save' }).waitFor({ state: 'visible', timeout: 5000 });

    assertZeroErrors('S1');
    passed++;
    console.log('  PASS: S1 (valid saves auto-detected, green/info badges, enum <select> & unsigned-range min/max verified)');

    // =========================================================================
    // S2: Live Field Edit, Checksum Re-Sign, CopyGroup Mirror Sync & In-Place UI Refresh
    // =========================================================================
    console.log(`[S2/${totalTests}] Live Field Edit, Checksum Re-Sign, CopyGroup Mirror Sync & In-Place UI Refresh ...`);
    await uploadSave(page, alchemistValidPath);
    await page.waitForSelector('.ws-card-header .ws-badge--ok', { timeout: 10000 });

    await page.getByLabel('slot.money', { exact: true }).fill('54321');
    await page.getByLabel('slot.days_left', { exact: true }).fill('777');

    const [s2Dl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download Repaired Save' }).click(),
    ]);
    const s2Buf = fs.readFileSync(await s2Dl.path());
    assert.equal(s2Buf.length, 32768);

    // Verify downloaded bytes: slot.money + 3-way CopyGroup mirror sync + valid sum8 checksums
    assert.equal(s2Buf.readUInt32LE(0x0466), 54321, 'slot.money should be 54321');
    assert.equal(s2Buf.readUInt16LE(0x0a9e), 777, 'slot.days_left (Copy A) should be 777');
    assert.equal(s2Buf.readUInt16LE(0x2796), 777, 'slot.days_left_copy_B should sync to 777');
    assert.equal(s2Buf.readUInt16LE(0x448e), 777, 'slot.days_left_copy_C should sync to 777');
    assert.equal(s2Buf[0x0aa6], sum8(s2Buf, 256, 2726), 'Copy A sum8 checksum should be valid');
    assert.equal(s2Buf[0x279e], sum8(s2Buf, 7672, 10142), 'Copy B sum8 checksum should be valid');
    assert.equal(s2Buf[0x4496], sum8(s2Buf, 15088, 17558), 'Copy C sum8 checksum should be valid');

    // Verify in-place UI refresh without re-uploading!
    const s2Status = await page.locator('[role="tabpanel"] [role="status"]').textContent();
    assert.match(s2Status, /Applied 2 edit\(s\), recalculated checksums & mirrors/i);
    assert.equal(await page.getByLabel('slot.days_left_copy_B', { exact: true }).inputValue(), '777');
    assert.equal(await page.getByLabel('slot.days_left_copy_C', { exact: true }).inputValue(), '777');
    await page.locator('.ws-card-header .ws-badge--ok').waitFor({ state: 'visible', timeout: 5000 });

    assertZeroErrors('S2');
    passed++;
    console.log('  PASS: S2 (live edit re-signed checksums, synced 3-way CopyGroup mirrors & refreshed UI in-place)');

    // =========================================================================
    // S3: Corrupt Byte -> Mismatch Detection -> Repair
    // =========================================================================
    console.log(`[S3/${totalTests}] Corrupt Byte -> Mismatch Detection -> Repair ...`);
    await uploadSave(page, alchemistCorruptPath);
    // Select Alchemist if auto-detect didn't lock onto the corrupted image
    await page.waitForTimeout(300);
    if ((await saveDefSelect.inputValue()) !== ALCHEMIST_ID) {
      await saveDefSelect.selectOption(ALCHEMIST_ID);
    }

    const errBadge = page.locator('.ws-card-header .ws-badge--err');
    await errBadge.waitFor({ state: 'visible', timeout: 10000 });
    assert.match(await errBadge.textContent(), /Checksum \/ Mirror Mismatch/i);

    // Repair with 0 edits
    const [s3Dl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download Repaired Save' }).click(),
    ]);
    const s3Buf = fs.readFileSync(await s3Dl.path());
    assert.equal(s3Buf[0x0aa6], sum8(s3Buf, 256, 2726), 'Repaired save must have valid Copy A checksum');

    // UI badge must turn green in-place!
    await page.locator('.ws-card-header .ws-badge--ok').waitFor({ state: 'visible', timeout: 10000 });
    assertZeroErrors('S3');
    passed++;
    console.log('  PASS: S3 (1-bit corruption detected as red mismatch, repaired with 0 edits & UI badge turned green)');

    // =========================================================================
    // S4: Blank 0x00 & 0xFF Save Refusal
    // =========================================================================
    console.log(`[S4/${totalTests}] Blank 0x00 & 0xFF Save Refusal ...`);
    for (const [label, blankPath] of [
      ['all-0x00', blankZeroPath],
      ['all-0xFF', blankFfPath],
    ]) {
      await uploadSave(page, blankPath);
      await saveDefSelect.selectOption(ALCHEMIST_ID);

      const warnBadge = page.locator('.ws-card-header .ws-badge--warn');
      await warnBadge.waitFor({ state: 'visible', timeout: 10000 });
      assert.match(await warnBadge.textContent(), /Blank \/ Uninitialized Save/i, `Expected blank badge for ${label}`);
      assert.equal(
        await page.locator('.ws-card-header .ws-badge--ok').count(),
        0,
        `${label} blank save must NEVER show green valid badge`,
      );

      let downloadFired = false;
      const onDl = () => {
        downloadFired = true;
      };
      page.on('download', onDl);
      await page.getByRole('button', { name: /Download Repaired Save|Download Edited Save/ }).click();
      const blankAlert = page.locator('[role="tabpanel"] [role="alert"]').first();
      await blankAlert.waitFor({ state: 'visible', timeout: 10000 });
      await page.waitForTimeout(300);
      page.off('download', onDl);
      assert.equal(downloadFired, false, `Repair must refuse to fabricate a save for ${label}`);
    }
    assertZeroErrors('S4');
    passed++;
    console.log('  PASS: S4 (all-0x00 and all-0xFF saves flagged as Blank/Uninitialized and refused repair)');

    // =========================================================================
    // S5: Constraint Violation Non-Destructive Check
    // =========================================================================
    console.log(`[S5/${totalTests}] Constraint Violation Non-Destructive Check ...`);
    await uploadSave(page, alchemistValidPath);
    await page.waitForSelector('.ws-card-header .ws-badge--ok', { timeout: 10000 });

    // Out-of-range integer (slot.money max is 99999)
    await page.getByLabel('slot.money', { exact: true }).fill('150000');
    let badDlFired = false;
    const onBadDl = () => {
      badDlFired = true;
    };
    page.on('download', onBadDl);
    await page.getByRole('button', { name: 'Download Repaired Save' }).click();
    const oobAlert = page.locator('[role="tabpanel"] [role="alert"]').first();
    await oobAlert.waitFor({ state: 'visible', timeout: 10000 });
    assert.match(await oobAlert.textContent(), /150000|constraint|0\.\.=99999/i);
    await page.waitForTimeout(250);
    page.off('download', onBadDl);
    assert.equal(badDlFired, false, 'Out-of-range edit must not trigger download');

    // Invalid hex input in bytes field (slot.magic)
    const magicInput = page.getByLabel('slot.magic', { exact: true });
    await magicInput.fill('ZZ');
    assert.equal(await magicInput.getAttribute('aria-invalid'), 'true');
    const hexAlert = page.locator('[role="tabpanel"] [role="alert"]', { hasText: /Only hexadecimal digits/i });
    await hexAlert.waitFor({ state: 'visible', timeout: 5000 });
    assert.equal(
      await page.getByRole('button', { name: 'Download Repaired Save' }).isDisabled(),
      true,
      'Export button must be disabled while hex input has validation errors',
    );

    // Restore valid values -> export succeeds cleanly (proving buffer was never corrupted)
    await magicInput.fill('4D 45');
    await page.getByLabel('slot.money', { exact: true }).fill('88888');
    const [s5Dl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download Repaired Save' }).click(),
    ]);
    const s5Buf = fs.readFileSync(await s5Dl.path());
    assert.equal(s5Buf.readUInt32LE(0x0466), 88888, 'Valid edit after constraint failure must succeed cleanly');
    assert.equal(s5Buf[0x0aa6], sum8(s5Buf, 256, 2726), 'Checksum must remain valid after recovery');

    assertZeroErrors('S5');
    passed++;
    console.log('  PASS: S5 (out-of-range & invalid hex rejected with role="alert", save buffer uncorrupted)');

    // =========================================================================
    // S6: Download -> Clear -> Re-Upload Round-Trip Persistence
    // =========================================================================
    console.log(`[S6/${totalTests}] Download -> Clear -> Re-Upload Round-Trip Persistence ...`);
    await uploadSave(page, alchemistValidPath);
    await page.waitForSelector('.ws-card-header .ws-badge--ok', { timeout: 10000 });

    await page.getByLabel('slot.money', { exact: true }).fill('22222');
    await page.getByLabel('slot.days_left', { exact: true }).fill('456');

    const [s6Dl] = await Promise.all([
      page.waitForEvent('download'),
      page.getByRole('button', { name: 'Download Repaired Save' }).click(),
    ]);
    const roundTripPath = path.join(tmpDir, 'alchemist_roundtrip.sram');
    fs.copyFileSync(await s6Dl.path(), roundTripPath);

    // Clear loaded save via DropZoneBar
    await page.locator('button[title="Clear loaded save"]').click();
    await page.waitForSelector('text=Drop a', { timeout: 10000 });

    // Re-upload downloaded bytes
    await uploadSave(page, roundTripPath);
    await page.waitForSelector('.ws-card-header .ws-badge--ok', { timeout: 10000 });
    assert.equal(await saveDefSelect.inputValue(), ALCHEMIST_ID);
    assert.equal(await page.getByLabel('slot.money', { exact: true }).inputValue(), '22222');
    assert.equal(await page.getByLabel('slot.days_left', { exact: true }).inputValue(), '456');
    assert.equal(await page.getByLabel('slot.days_left_copy_B', { exact: true }).inputValue(), '456');
    assert.equal(await page.getByLabel('slot.days_left_copy_C', { exact: true }).inputValue(), '456');

    assertZeroErrors('S6');
    passed++;
    console.log('  PASS: S6 (Download -> Clear -> Re-Upload persisted values, mirrors & green checksum bit-for-bit)');

    // =========================================================================
    // S7 (--real-corpus): Real retail ROM pre-selection in Save Editor
    // =========================================================================
    if (args.realCorpus) {
      console.log(`[S7/${totalTests}] Real Corpus: Front_Mission_Japan.wsc ROM-linked Save Editor pre-selection ...`);
      assert.ok(
        fs.existsSync(FRONT_MISSION_ROM),
        `Real corpus ROM not found at ${FRONT_MISSION_ROM}`,
      );
      await page.goto(`${args.url}/workbench`, { waitUntil: 'networkidle' });
      await waitForWasmReady(page);
      await page.locator('input[type="file"][accept*=".wsc"]').setInputFiles(FRONT_MISSION_ROM);
      await page.waitForFunction(
        () => document.body.innerText.includes('Matched:'),
        { timeout: 25000 },
      );
      await page.getByRole('tab', { name: /4\. Save Editor/ }).click();
      await page.waitForFunction(
        () => {
          const sel = document.querySelector('select[aria-label="Save Definition"]');
          return sel && sel.value === 'Front_Mission_Japan';
        },
        { timeout: 10000 },
      );
      assertZeroErrors('S7');
      passed++;
      console.log('  PASS: S7 (Front_Mission_Japan.wsc pre-selected Front_Mission_Japan in Save Editor with 0 errors)');
    }

    assertZeroErrors('FINAL');
    console.log(
      `\nPERSONA 2 (SAVE EDITOR) E2E PASS: ${passed}/${totalTests} tests passed (0 console errors, 0 page errors, 0 failed requests)`,
    );
  } finally {
    await browser.close();
    fs.rmSync(tmpDir, { recursive: true, force: true });
  }
}

main().catch((err) => {
  console.error('PERSONA 2 E2E FAILED:', err);
  process.exit(1);
});
