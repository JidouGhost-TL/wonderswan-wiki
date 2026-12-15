#!/usr/bin/env node
/**
 * Automated built-site QA audit for wonderswan-wiki.
 * Scans every generated HTML file in build/ to catch:
 *   1. Unprefixed root-relative href="/..." or src="/..." missing baseUrl (/wonderswan-wiki/)
 *   2. Broken internal href targets or missing static assets (images, patches, JSON, etc.)
 *   3. Accidentally escaped raw HTML tags (&lt;b>, &lt;code>, etc.) in rendered body text
 *   4. Unrendered Markdown links (](...)) or JS leaks ([object Object]) in body text
 *
 * Exits non-zero if any issue is found. Wired into `npm run audit:site` and CI.
 */
import fs from 'node:fs';
import path from 'node:path';

const ROOT = process.cwd();
const BUILD_DIR = path.join(ROOT, 'build');
const BASE = '/wonderswan-wiki';

if (!fs.existsSync(BUILD_DIR)) {
  console.error(`[audit-site] build directory not found: ${BUILD_DIR}. Run 'npm run build' first.`);
  process.exit(2);
}

function walkHtml(dir, out = []) {
  for (const ent of fs.readdirSync(dir, { withFileTypes: true })) {
    const full = path.join(dir, ent.name);
    if (ent.isDirectory()) {
      walkHtml(full, out);
    } else if (ent.isFile() && ent.name.endsWith('.html')) {
      out.push(full);
    }
  }
  return out;
}

function resolveLocal(urlStr) {
  let clean = urlStr.split('?')[0].split('#')[0];
  try {
    clean = decodeURIComponent(clean);
  } catch {
    // keep as-is
  }
  if (clean === BASE || clean === `${BASE}/`) {
    return path.join(BUILD_DIR, 'index.html');
  }
  if (!clean.startsWith(`${BASE}/`)) return null;
  const sub = clean.slice(BASE.length + 1);
  if (!sub) return path.join(BUILD_DIR, 'index.html');

  const trimmed = sub.replace(/\/+$/, '');
  const candidates = [
    path.join(BUILD_DIR, sub),
    path.join(BUILD_DIR, `${trimmed}.html`),
    path.join(BUILD_DIR, trimmed, 'index.html'),
  ];
  for (const c of candidates) {
    if (fs.existsSync(c) && fs.statSync(c).isFile()) return c;
  }
  return null;
}

const htmlFiles = walkHtml(BUILD_DIR).sort();
const issues = {
  unprefixedHref: [],
  unprefixedSrc: [],
  brokenHref: [],
  brokenSrc: [],
  escapedHtml: [],
  rawMarkdown: [],
  jsLeak: [],
  tileLayoutAsCodec: [],
};

// A raw tile layout belongs in params.format. The CLI treats mapping.codec
// as a compression algorithm and rejects the entire map on an unknown name.
const mapsDir = path.join(BUILD_DIR, 'data', 'asset-maps');
for (const file of fs.readdirSync(mapsDir).filter(name => name.endsWith('.json'))) {
  const map = JSON.parse(fs.readFileSync(path.join(mapsDir, file), 'utf8'));
  for (const entry of map.entries) {
    const { kind, codec } = entry.mapping ?? {};
    if (kind === 'raw-image' && /^\d+bpp-(planar|packed)$/.test(codec)) {
      issues.tileLayoutAsCodec.push(`${file} -> ${entry.id} uses ${codec} as a codec`);
    }
  }
}

const HREF_RE = /<a\b[^>]*\bhref="([^"]+)"/gi;
const SRC_RE = /<(?:img|source)\b[^>]*\bsrc="([^"]+)"/gi;
const STRIP_NON_TEXT_RE = /<(script|style|noscript|pre|code)\b[^>]*>[\s\S]*?<\/\1>/gi;
const ESCAPED_HTML_RE =
  /&lt;\/?(?:b|i|em|strong|code|br|a|sub|sup|p|td|tr|table|img|div|span)\b[^&]{0,30}&gt;|&lt;\/?(?:b|i|em|strong|br|sub|sup)\s*\/?>/gi;
const RAW_MD_LINK_RE = /\]\((?:https?:\/\/|\/|#)/g;

for (const file of htmlFiles) {
  const rel = path.relative(BUILD_DIR, file);
  if (rel === '404.html') continue;
  const raw = fs.readFileSync(file, 'utf8');

  // 1. Check <a href="...">
  for (const m of raw.matchAll(HREF_RE)) {
    const h = m[1];
    if (
      h.startsWith('#') ||
      h.startsWith('http://') ||
      h.startsWith('https://') ||
      h.startsWith('mailto:') ||
      h.startsWith('javascript:')
    ) {
      continue;
    }
    if (h.startsWith('/') && h !== BASE && !h.startsWith(`${BASE}/`)) {
      issues.unprefixedHref.push(`${rel} -> ${h}`);
    } else if (h.startsWith(BASE)) {
      if (!resolveLocal(h)) {
        issues.brokenHref.push(`${rel} -> ${h}`);
      }
    }
  }

  // 2. Check <img|source src="...">
  for (const m of raw.matchAll(SRC_RE)) {
    const s = m[1];
    if (s.startsWith('data:') || s.startsWith('http://') || s.startsWith('https://')) {
      continue;
    }
    if (s.startsWith('/') && !s.startsWith(`${BASE}/`)) {
      issues.unprefixedSrc.push(`${rel} -> ${s}`);
    } else if (s.startsWith(BASE)) {
      if (!resolveLocal(s)) {
        issues.brokenSrc.push(`${rel} -> ${s}`);
      }
    }
  }

  // 3. Check body text (outside script/style/pre/code) for escaped HTML, raw MD, JS leaks
  const bodyMatch = raw.match(/<body\b[^>]*>([\s\S]*)<\/body>/i);
  const body = bodyMatch ? bodyMatch[1] : raw;
  const stripped = body.replace(STRIP_NON_TEXT_RE, ' ');

  for (const m of stripped.matchAll(ESCAPED_HTML_RE)) {
    issues.escapedHtml.push(`${rel} -> ${m[0]}`);
  }

  const textOnly = stripped.replace(/<[^>]+>/g, ' ');
  if (textOnly.includes('[object Object]')) {
    issues.jsLeak.push(`${rel} -> [object Object]`);
  }
  for (const m of textOnly.matchAll(RAW_MD_LINK_RE)) {
    const start = Math.max(0, m.index - 20);
    const snippet = textOnly.slice(start, start + 70).replace(/\s+/g, ' ').trim();
    issues.rawMarkdown.push(`${rel} -> ${snippet}`);
  }
}

let total = 0;
console.log(`[audit-site] Scanned ${htmlFiles.length} built HTML pages under ${BUILD_DIR}`);
for (const [key, list] of Object.entries(issues)) {
  total += list.length;
  if (list.length > 0) {
    console.error(`\n[FAIL] ${key}: ${list.length}`);
    for (const item of list.slice(0, 15)) {
      console.error(`  - ${item}`);
    }
    if (list.length > 15) {
      console.error(`  ... (+${list.length - 15} more)`);
    }
  } else {
    console.log(`[PASS] ${key}: 0`);
  }
}

if (total > 0) {
  console.error(`\n[audit-site] FAILED with ${total} total issue(s).`);
  process.exit(1);
}
console.log('\n[audit-site] ALL CHECKS PASSED (0 issues).');
