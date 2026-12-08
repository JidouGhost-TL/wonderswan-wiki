import React, { useMemo } from 'react';
import Link from '@docusaurus/Link';
import BankHeatmapCanvas from '../shared/BankHeatmapCanvas';
import { getAssetEntries } from '../../lib/dataClient';
import { formatBytes, formatHex } from '../../lib/download';
import { useRomSession } from './RomSessionContext';

export default function OverviewTab(): React.ReactElement {
  const {
    romBytes,
    romInfo,
    romIndex,
    activeSlug,
    matchedTitle,
    assetMapDoc,
    romMapDoc,
    verifyResult,
    selectSlug,
    jumpToOffset,
  } = useRomSession();

  const entries = useMemo(() => getAssetEntries(assetMapDoc), [assetMapDoc]);

  const sortedTitles = useMemo(() => {
    const seen = new Set<string>();
    return Object.values(romIndex)
      .filter((t) => {
        if (seen.has(t.slug)) return false;
        seen.add(t.slug);
        return true;
      })
      .sort((a, b) => a.title.localeCompare(b.title));
  }, [romIndex]);

  const isColor = romInfo?.is_color ?? romInfo?.color;

  return (
    <div>
      <div className="ws-card">
        <div className="ws-card-header">
          <h3 className="ws-card-title">ROM Identification &amp; Title Manifest</h3>
          <div style={{ display: 'flex', gap: '0.5rem', alignItems: 'center', flexWrap: 'wrap', maxWidth: '100%' }}>
            {sortedTitles.length > 0 && (
              <select
                className="ws-select"
                value={activeSlug ?? ''}
                onChange={(e) => void selectSlug(e.target.value || null)}
                aria-label="Select title manifest"
              >
                <option value="">-- Select a documented title --</option>
                {sortedTitles.map((t) => (
                  <option key={t.slug} value={t.slug}>
                    {t.title} ({t.asset_count ?? 0} assets)
                  </option>
                ))}
              </select>
            )}
            {activeSlug && (
              <Link className="ws-btn ws-btn--sm" to={`/titles/${activeSlug}`}>
                Open Wiki Page
              </Link>
            )}
          </div>
        </div>

        {matchedTitle && (
          <div
            style={{
              display: 'flex',
              alignItems: 'center',
              gap: '0.6rem',
              flexWrap: 'wrap',
              marginBottom: '0.85rem',
            }}
          >
            <span className="ws-badge ws-badge--ok">Matched: {matchedTitle.title}</span>
            {typeof matchedTitle.asset_count === 'number' && (
              <span className="ws-badge ws-badge--info">
                {matchedTitle.asset_count} mapped assets
              </span>
            )}
            {typeof matchedTitle.accounted_pct === 'number' && (
              <span className="ws-badge ws-badge--info">
                {matchedTitle.accounted_pct.toFixed(1)}% accounted
              </span>
            )}
            {matchedTitle.has_save_def && (
              <span className="ws-badge ws-badge--ok">Save Editor Available</span>
            )}
            {verifyResult && (
              <span
                className={`ws-badge ${verifyResult.failed === 0 ? 'ws-badge--ok' : 'ws-badge--warn'}`}
              >
                Verified: {verifyResult.passed}/{verifyResult.total}
              </span>
            )}
          </div>
        )}

        {romInfo ? (
          <div className="ws-kv-grid">
            <div className="ws-kv-item">
              <div className="ws-kv-label">SHA-256</div>
              <div className="ws-kv-value" style={{ fontSize: '0.78rem' }}>
                {romInfo.sha256}
              </div>
            </div>
            <div className="ws-kv-item">
              <div className="ws-kv-label">ROM Size</div>
              <div className="ws-kv-value">{formatBytes(romInfo.size ?? romBytes?.length ?? 0)}</div>
            </div>
            <div className="ws-kv-item">
              <div className="ws-kv-label">Hardware</div>
              <div className="ws-kv-value">
                {isColor === undefined ? 'Unknown' : isColor ? 'WonderSwan Color' : 'WonderSwan Mono'}
              </div>
            </div>
            <div className="ws-kv-item">
              <div className="ws-kv-label">Publisher / Game ID</div>
              <div className="ws-kv-value">
                {romInfo.publisher_name ?? (romInfo.publisher_id !== undefined ? formatHex(romInfo.publisher_id, 2) : '—')}
                {romInfo.game_id !== undefined ? ` / ${formatHex(romInfo.game_id, 2)}` : ''}
                {romInfo.game_rev !== undefined ? ` (rev ${romInfo.game_rev})` : ''}
              </div>
            </div>
            <div className="ws-kv-item">
              <div className="ws-kv-label">Mapper / Save Type</div>
              <div className="ws-kv-value">
                {romInfo.mapper ?? '—'} &middot; {romInfo.save_type ?? '—'}
              </div>
            </div>
            <div className="ws-kv-item">
              <div className="ws-kv-label">Header Checksum</div>
              <div className="ws-kv-value">
                {romInfo.checksum_header !== undefined
                  ? formatHex(romInfo.checksum_header, 4)
                  : '—'}
                {romInfo.checksum_valid !== undefined && (
                  <span
                    style={{
                      marginLeft: 6,
                      color: romInfo.checksum_valid
                        ? 'var(--ws-accent-emerald)'
                        : 'var(--ws-accent-rose)',
                    }}
                  >
                    {romInfo.checksum_valid ? 'VALID' : 'MISMATCH'}
                  </span>
                )}
              </div>
            </div>
          </div>
        ) : (
          <div className="ws-muted" style={{ fontSize: '0.88rem' }}>
            Drop a <code>.ws</code> / <code>.wsc</code> / <code>.pc2</code> ROM above to inspect its
            header, compute its SHA-256, and verify every mapped asset locally via{' '}
            <code>swankit-wasm</code>.
          </div>
        )}
      </div>

      <div className="ws-card">
        <div className="ws-card-header">
          <h3 className="ws-card-title">Interactive 64 KiB Bank Heatmap</h3>
          <span className="ws-muted" style={{ fontSize: '0.8rem' }}>
            Click any bank to jump directly to its assets in Tab 2
          </span>
        </div>

        <BankHeatmapCanvas
          romMap={romMapDoc}
          entries={entries}
          romSize={romBytes?.length ?? romInfo?.size}
          onSelectBank={(bank) => jumpToOffset(bank.offset)}
        />
      </div>
    </div>
  );
}
