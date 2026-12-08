#!/usr/bin/env node
/**
 * Unified E2E Orchestrator for WonderSwan Wiki + swankit-wasm /workbench.
 *
 * Usage:
 *   node e2e/run-all.mjs [--url http://127.0.0.1:4173/wonderswan-wiki] [--real-corpus]
 *
 * Runs all 5 E2E suites sequentially:
 *   1. e2e/workbench.mjs
 *   2. e2e/persona-translator.mjs
 *   3. e2e/persona-save-editor.mjs
 *   4. e2e/persona-archivist.mjs
 *   5. e2e/persona-qa-researcher.mjs
 *
 * Prints a pass/fail summary table with durations and exits 0 iff ALL suites pass.
 */

import { spawnSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

function parseArgs(argv) {
  const out = {
    url: 'http://127.0.0.1:4173/wonderswan-wiki',
    realCorpus: false,
  };
  for (let i = 0; i < argv.length; i++) {
    if (argv[i] === '--url' && argv[i + 1]) out.url = argv[++i].replace(/\/+$/, '');
    else if (argv[i] === '--real-corpus') out.realCorpus = true;
  }
  return out;
}

const SUITES = [
  { name: 'Core Workbench', file: 'workbench.mjs', supportsRealCorpus: false },
  { name: 'Persona 1: Translator', file: 'persona-translator.mjs', supportsRealCorpus: true },
  { name: 'Persona 2: Save Editor', file: 'persona-save-editor.mjs', supportsRealCorpus: true },
  { name: 'Persona 3: Archivist', file: 'persona-archivist.mjs', supportsRealCorpus: true },
  { name: 'Persona 4: QA Researcher', file: 'persona-qa-researcher.mjs', supportsRealCorpus: true },
];

function padRight(str, len) {
  return String(str).padEnd(len, ' ');
}

function padLeft(str, len) {
  return String(str).padStart(len, ' ');
}

function main() {
  const args = parseArgs(process.argv.slice(2));
  const modeLabel = args.realCorpus ? 'synthetic + real-corpus' : 'synthetic';
  console.log(`=== WonderSwan Wiki E2E Suite (${modeLabel}) ===`);
  console.log(`Target URL: ${args.url}\n`);

  const results = [];
  const totalStart = Date.now();

  for (let i = 0; i < SUITES.length; i++) {
    const suite = SUITES[i];
    const scriptPath = path.join(__dirname, suite.file);
    console.log(`\n────────────────────────────────────────────────────────────────────────`);
    console.log(`[${i + 1}/${SUITES.length}] Running ${suite.name} (e2e/${suite.file})`);
    console.log(`────────────────────────────────────────────────────────────────────────`);

    if (!fs.existsSync(scriptPath)) {
      console.error(`ERROR: Suite file not found: ${scriptPath}`);
      results.push({ name: suite.name, file: suite.file, status: 'MISSING', exitCode: 127, durationSec: 0 });
      continue;
    }

    const childArgs = [scriptPath, '--url', args.url];
    if (args.realCorpus && suite.supportsRealCorpus) {
      childArgs.push('--real-corpus');
    }

    const start = Date.now();
    const res = spawnSync(process.execPath, childArgs, {
      stdio: 'inherit',
      env: process.env,
    });
    const durationSec = (Date.now() - start) / 1000;
    const exitCode = res.status ?? 1;
    const status = exitCode === 0 ? 'PASS' : 'FAIL';

    results.push({ name: suite.name, file: suite.file, status, exitCode, durationSec });
  }

  const totalDurationSec = (Date.now() - totalStart) / 1000;
  const passed = results.filter((r) => r.status === 'PASS').length;
  const failed = results.length - passed;

  console.log('\n========================================================================');
  console.log('E2E SUMMARY');
  console.log('========================================================================');
  console.log(
    `${padRight('Suite', 28)} | ${padRight('Script', 26)} | ${padRight('Status', 7)} | ${padLeft('Duration', 8)}`,
  );
  console.log(`${'-'.repeat(28)}-+-${'-'.repeat(26)}-+-${'-'.repeat(7)}-+-${'-'.repeat(8)}`);
  for (const r of results) {
    console.log(
      `${padRight(r.name, 28)} | ${padRight(r.file, 26)} | ${padRight(r.status, 7)} | ${padLeft(`${r.durationSec.toFixed(1)}s`, 8)}`,
    );
  }
  console.log(`${'-'.repeat(28)}-+-${'-'.repeat(26)}-+-${'-'.repeat(7)}-+-${'-'.repeat(8)}`);
  console.log(
    `Total: ${passed}/${results.length} passed, ${failed} failed (${totalDurationSec.toFixed(1)}s total)`,
  );

  process.exit(failed === 0 ? 0 : 1);
}

main();
