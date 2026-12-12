import React, { useState } from 'react';
import Link from '@docusaurus/Link';
import gameVitalsRaw from '../../data/gameVitals.json';
import { getGuideByTitleSlug } from '../../data/translationGuides';

export type ReadinessLevel = 'easy' | 'moderate' | 'advanced';

export interface LiveProbeInfo {
  encoding: string;
  lineWidth: string;
  quirks: string;
  hasHalfWidthKit: boolean;
}

export interface GameVitalsEntry {
  slug: string;
  readiness: ReadinessLevel;
  readinessReason: string;
  text: {
    formats: string[];
    entryCount: number;
    totalBytes: number;
    charmaps: string[];
    fontCount: number;
    fontFormats: string[];
    sampleAssetId: string | null;
    liveProbe?: LiveProbeInfo;
  };
  graphics: {
    tileFormats: string[];
    tilemapFormats: string[];
    codecs: string[];
    gfxEntryCount: number;
    vertical: boolean;
  };
  codeAndRe: {
    fixedBankCaveOffset: string;
    fixedBankCaveBytes: number;
    fixedBankCaveFill: string;
    totalFreeSpaceBytes: number;
    ghidraFunctions: number | null;
    saveType: string;
  };
  day1Command: string;
}

const GAME_VITALS = gameVitalsRaw as Record<string, GameVitalsEntry>;

function formatBytes(bytes: number): string {
  if (bytes >= 1024 * 1024) {
    return `${(bytes / (1024 * 1024)).toFixed(2)} MiB`;
  }
  if (bytes >= 1024) {
    return `${(bytes / 1024).toFixed(1)} KiB`;
  }
  return `${bytes.toLocaleString('en-US')} B`;
}

function formatOffset(hex: string): string {
  if (!hex) return '—';
  const body = hex.startsWith('0x') || hex.startsWith('0X') ? hex.slice(2) : hex;
  return `0x${body.toUpperCase()}`;
}

function readinessMeta(level: ReadinessLevel): { label: string; className: string } {
  switch (level) {
    case 'easy':
      return { label: 'Easy', className: 'ws-badge ws-badge--ok' };
    case 'moderate':
      return { label: 'Moderate', className: 'ws-badge ws-badge--warn' };
    case 'advanced':
      return { label: 'Advanced', className: 'ws-badge ws-badge--slate' };
  }
}

export interface GameVitalsProps {
  slug?: string;
}

export default function GameVitals({ slug }: GameVitalsProps): React.ReactElement | null {
  const [copied, setCopied] = useState(false);

  if (!slug) return null;
  const vitals = GAME_VITALS[slug];
  if (!vitals) return null;

  const guide = getGuideByTitleSlug(slug);
  const badge = readinessMeta(vitals.readiness);
  const liveProbe = vitals.text.liveProbe;
  const isCompressed =
    vitals.graphics.codecs.length > 0 &&
    !(vitals.graphics.codecs.length === 1 && vitals.graphics.codecs[0] === 'uncompressed');

  const handleCopy = () => {
    if (typeof navigator !== 'undefined' && navigator.clipboard?.writeText) {
      navigator.clipboard
        .writeText(vitals.day1Command)
        .then(() => {
          setCopied(true);
          window.setTimeout(() => setCopied(false), 1800);
        })
        .catch(() => {
          setCopied(false);
        });
    }
  };

  return (
    <section className="ws-card ws-vitals" aria-label="Game Vitals">
      <div className="ws-vitals__header">
        <div className="ws-vitals__title-group">
          <h2 className="ws-vitals__title">Game Vitals</h2>
          <span className="ws-vitals__subtitle">Internals Overview</span>
        </div>
        <div className="ws-vitals__badges">
          <span className={badge.className} title={vitals.readinessReason}>
            {badge.label}
          </span>
          {liveProbe && (
            <span className="ws-badge ws-badge--info">Live-Verified</span>
          )}
          {liveProbe?.hasHalfWidthKit && guide && (
            <Link
              className="ws-badge ws-badge--violet ws-vitals__badge-link"
              to={`/guides/translation/${guide.slug}`}
            >
              Half-Width / VWF Kit &rarr;
            </Link>
          )}
        </div>
      </div>

      <p className="ws-vitals__reason">{vitals.readinessReason}</p>

      <div className="ws-vitals__grid">
        {/* 1. Text & Encoding */}
        <div className="ws-vitals__panel">
          <h3 className="ws-vitals__panel-title">Text &amp; Encoding</h3>
          <dl className="ws-vitals__dl">
            <div className="ws-vitals__row">
              <dt>Formats</dt>
              <dd>
                {vitals.text.formats.length > 0 ? (
                  <span className="ws-vitals__chips">
                    {vitals.text.formats.map((f) => (
                      <code key={f} className="ws-vitals__chip">
                        {f}
                      </code>
                    ))}
                  </span>
                ) : (
                  <span className="ws-muted">None mapped yet</span>
                )}
              </dd>
            </div>
            <div className="ws-vitals__row">
              <dt>Mapped Text</dt>
              <dd className="ws-mono">
                {vitals.text.entryCount.toLocaleString('en-US')} entries &middot;{' '}
                {formatBytes(vitals.text.totalBytes)}
              </dd>
            </div>
            <div className="ws-vitals__row">
              <dt>Charmaps / Fonts</dt>
              <dd>
                {vitals.text.charmaps.length > 0 && (
                  <span>
                    Charmap:{' '}
                    <code className="ws-vitals__chip">{vitals.text.charmaps.join(', ')}</code>
                    {' · '}
                  </span>
                )}
                {vitals.text.fontCount > 0 ? (
                  <span className="ws-mono">
                    {vitals.text.fontCount} font{vitals.text.fontCount === 1 ? '' : 's'} (
                    {vitals.text.fontFormats.join(', ')})
                  </span>
                ) : vitals.graphics.gfxEntryCount > 0 ? (
                  <span className="ws-muted">Tileset-embedded (not separately tagged)</span>
                ) : (
                  <span className="ws-muted">None mapped yet</span>
                )}
              </dd>
            </div>
            {vitals.text.sampleAssetId && (
              <div className="ws-vitals__row">
                <dt>Starter Asset</dt>
                <dd>
                  <code className="ws-vitals__chip">{vitals.text.sampleAssetId}</code>
                </dd>
              </div>
            )}
          </dl>

          {liveProbe && (
            <div className="ws-vitals__probe">
              <div className="ws-vitals__probe-title">Verified Engine Notes</div>
              <div className="ws-vitals__probe-item">
                <strong>Encoding:</strong> {liveProbe.encoding}
              </div>
              <div className="ws-vitals__probe-item">
                <strong>Line width:</strong> {liveProbe.lineWidth}
              </div>
              <div className="ws-vitals__probe-item">
                <strong>Quirks:</strong> {liveProbe.quirks}
              </div>
            </div>
          )}
        </div>

        {/* 2. Graphics & Codecs */}
        <div className="ws-vitals__panel">
          <h3 className="ws-vitals__panel-title">Graphics &amp; Codecs</h3>
          <dl className="ws-vitals__dl">
            <div className="ws-vitals__row">
              <dt>Tile Layout</dt>
              <dd>
                {vitals.graphics.tileFormats.length > 0 ? (
                  <span className="ws-vitals__chips">
                    {vitals.graphics.tileFormats.map((f) => (
                      <code key={f} className="ws-vitals__chip">
                        {f}
                      </code>
                    ))}
                  </span>
                ) : (
                  <span className="ws-muted">Compressed / none raw</span>
                )}
              </dd>
            </div>
            <div className="ws-vitals__row">
              <dt>Tilemaps</dt>
              <dd>
                {vitals.graphics.tilemapFormats.length > 0 ? (
                  <span className="ws-vitals__chips">
                    {vitals.graphics.tilemapFormats.map((f) => (
                      <code key={f} className="ws-vitals__chip">
                        {f}
                      </code>
                    ))}
                  </span>
                ) : (
                  <span className="ws-muted">None mapped</span>
                )}
              </dd>
            </div>
            <div className="ws-vitals__row">
              <dt>Codecs</dt>
              <dd>
                <span className="ws-vitals__chips">
                  {vitals.graphics.codecs.map((c) => (
                    <code key={c} className="ws-vitals__chip">
                      {c}
                    </code>
                  ))}
                  {isCompressed ? (
                    <span className="ws-badge ws-badge--ok ws-vitals__mini-badge">
                      swankit R/W
                    </span>
                  ) : (
                    <span className="ws-badge ws-vitals__mini-badge">raw</span>
                  )}
                </span>
              </dd>
            </div>
            <div className="ws-vitals__row">
              <dt>Graphics Assets</dt>
              <dd className="ws-mono">
                {vitals.graphics.gfxEntryCount.toLocaleString('en-US')} entries
              </dd>
            </div>
          </dl>

          {vitals.graphics.vertical && (
            <div className="ws-vitals__callout ws-vitals__callout--warn">
              <strong>Vertical ROM:</strong> pass <code>--upright</code> when extracting or
              replacing tilemaps so PNGs export rotated upright.
            </div>
          )}
        </div>

        {/* 3. Code Caves & RE */}
        <div className="ws-vitals__panel">
          <h3 className="ws-vitals__panel-title">Code Caves &amp; RE</h3>
          <dl className="ws-vitals__dl">
            <div className="ws-vitals__row">
              <dt>Fixed Bank (0xF) Cave</dt>
              <dd className="ws-mono">
                <strong>{formatOffset(vitals.codeAndRe.fixedBankCaveOffset)}</strong> &middot;{' '}
                {formatBytes(vitals.codeAndRe.fixedBankCaveBytes)}{' '}
                <span className="ws-muted">({vitals.codeAndRe.fixedBankCaveFill})</span>
              </dd>
            </div>
            <div className="ws-vitals__row">
              <dt>Total Free Space</dt>
              <dd className="ws-mono">{formatBytes(vitals.codeAndRe.totalFreeSpaceBytes)}</dd>
            </div>
            <div className="ws-vitals__row">
              <dt>Ghidra V30MZ</dt>
              <dd className="ws-mono">
                {vitals.codeAndRe.ghidraFunctions !== null
                  ? `${vitals.codeAndRe.ghidraFunctions.toLocaleString('en-US')} functions`
                  : 'Not indexed'}
              </dd>
            </div>
            <div className="ws-vitals__row">
              <dt>Save Hardware</dt>
              <dd className="ws-mono">{vitals.codeAndRe.saveType}</dd>
            </div>
          </dl>
        </div>

        {/* 4. CLI Quick-Start */}
        <div className="ws-vitals__panel">
          <h3 className="ws-vitals__panel-title">CLI Quick-Start</h3>
          <div className="ws-vitals__cmd-wrap">
            <pre className="ws-vitals__cmd">
              <code>{vitals.day1Command}</code>
            </pre>
            <button
              type="button"
              className="ws-btn ws-btn--sm ws-vitals__copy-btn"
              onClick={handleCopy}
              aria-label="Copy swankit command"
            >
              {copied ? 'Copied!' : 'Copy'}
            </button>
          </div>

          <div className="ws-vitals__links">
            {guide ? (
              <Link className="ws-btn ws-btn--sm ws-btn--primary" to={`/guides/translation/${guide.slug}`}>
                Starter Guide &rarr;
              </Link>
            ) : null}
            <Link className="ws-btn ws-btn--sm" to="/guides/translation">
              All 17 Translation Guides
            </Link>
          </div>
        </div>
      </div>
    </section>
  );
}
