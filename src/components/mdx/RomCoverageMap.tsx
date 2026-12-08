import React, { useEffect, useMemo, useState } from 'react';
import useBaseUrl from '@docusaurus/useBaseUrl';
import { useHistory } from '@docusaurus/router';
import BankHeatmapCanvas, { colorForClass } from '../shared/BankHeatmapCanvas';
import { fetchRomMap, type RomMapDocument } from '../../lib/dataClient';
import { formatBytes, formatHex } from '../../lib/download';

export interface RomCoverageMapProps {
  slug: string;
}

export default function RomCoverageMap({ slug }: RomCoverageMapProps): React.ReactElement {
  const baseUrl = useBaseUrl('/');
  const workbenchBase = useBaseUrl('/workbench');
  const history = useHistory();
  const [romMap, setRomMap] = useState<RomMapDocument | null>(null);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    let active = true;
    setLoading(true);
    setError(null);
    fetchRomMap(slug, baseUrl)
      .then((doc) => {
        if (!active) return;
        if (!doc) {
          setError(`Coverage map for "${slug}" is not yet published in static/data/rom-maps/.`);
        } else {
          setRomMap(doc);
        }
      })
      .catch((err) => {
        if (!active) return;
        setError(err instanceof Error ? err.message : String(err));
      })
      .finally(() => {
        if (active) setLoading(false);
      });
    return () => {
      active = false;
    };
  }, [slug, baseUrl]);

  const summary = (romMap?.summary ?? null) as
    | {
        rom_size?: number;
        accounted_pct?: number;
        strict_typed_pct?: number;
        bytes?: Record<string, number>;
      }
    | null;
  const effectiveRomSize = romMap?.rom_size ?? summary?.rom_size;
  const effectiveAccountedPct = romMap?.accounted_pct ?? summary?.accounted_pct;
  const effectiveStrictTypedPct = romMap?.strict_typed_pct ?? summary?.strict_typed_pct;

  const CLASS_LABELS: Record<string, string> = {
    code_static: 'Static code',
    code_cdl_only: 'Runtime-only code',
    code_undisassembled: 'Undisassembled V30MZ code',
    asset_typed: 'Decoded assets',
    asset_opaque: 'Unparsed data tables (ws.data.table)',
    cdl_data_unmapped: 'Runtime data (unmapped)',
    padding_free: 'Free space / padding',
    noise_slack: 'DRAM/SRAM Slack (uninitialized noise)',
    dark_matter: 'Unmapped / Dark Matter',
  };

  const CLASS_TOOLTIPS: Record<string, string> = {
    code_undisassembled:
      'Undisassembled V30MZ code (verified via i8086 decode — not yet exercised by CDL or Ghidra)',
    noise_slack:
      'Uninitialized DRAM/SRAM power-on slack — not game assets or uniform free space',
  };

  const classRows = useMemo(() => {
    if (!romMap) return [];
    const totals: Record<string, number> = {
      ...(romMap.class_totals ?? summary?.bytes ?? {}),
    };
    if (Object.keys(totals).length === 0 && romMap.banks) {
      for (const b of romMap.banks) {
        if (b.breakdown) {
          for (const [k, v] of Object.entries(b.breakdown)) {
            totals[k] = (totals[k] ?? 0) + v;
          }
        }
      }
    }
    const totalBytes =
      effectiveRomSize ?? Object.values(totals).reduce((acc, v) => acc + v, 0);
    return Object.entries(totals)
      .filter(([, bytes]) => bytes > 0)
      .sort((a, b) => b[1] - a[1])
      .map(([cls, bytes]) => ({
        cls,
        bytes,
        pct: totalBytes > 0 ? (bytes / totalBytes) * 100 : 0,
      }));
  }, [romMap, summary, effectiveRomSize]);

  return (
    <div className="ws-card">
      <div className="ws-card-header">
        <h4 className="ws-card-title">ROM Bank Coverage Map (64 KiB Banks)</h4>
        <div style={{ display: 'flex', gap: '0.5rem', alignItems: 'center', flexWrap: 'wrap' }}>
          {typeof effectiveAccountedPct === 'number' && (
            <span className="ws-badge ws-badge--ok">
              {effectiveAccountedPct.toFixed(1)}% Accounted
            </span>
          )}
          {typeof effectiveStrictTypedPct === 'number' && (
            <span className="ws-badge ws-badge--info">
              {effectiveStrictTypedPct.toFixed(1)}% Strict Typed
            </span>
          )}
          {typeof effectiveRomSize === 'number' && (
            <span className="ws-badge ws-badge--info">{formatBytes(effectiveRomSize)}</span>
          )}
        </div>
      </div>

      {loading && <div className="ws-muted">Loading ROM coverage map...</div>}
      {!loading && error && <div className="ws-muted">{error}</div>}

      {!loading && romMap && (
        <>
          <BankHeatmapCanvas
            romMap={romMap}
            onSelectBank={(bank) => {
              const target = `${workbenchBase}?title=${encodeURIComponent(slug)}&offset=${formatHex(bank.offset)}&tab=assets`;
              history.push(target);
            }}
          />

          {classRows.length > 0 && (
            <div style={{ marginTop: '0.9rem', overflowX: 'auto' }}>
              <table style={{ width: '100%', fontSize: '0.84rem', marginBottom: 0 }}>
                <thead>
                  <tr>
                    <th>Class</th>
                    <th>Bytes</th>
                    <th>Share</th>
                  </tr>
                </thead>
                <tbody>
                  {classRows.map((row) => (
                    <tr key={row.cls} title={CLASS_TOOLTIPS[row.cls]}>
                      <td>
                        <span
                          style={{
                            display: 'inline-block',
                            width: 10,
                            height: 10,
                            borderRadius: 2,
                            background: colorForClass(row.cls),
                            marginRight: 8,
                          }}
                        />
                        <span>{CLASS_LABELS[row.cls] ?? <code>{row.cls}</code>}</span>
                      </td>
                      <td className="ws-mono">{formatBytes(row.bytes)}</td>
                      <td className="ws-mono">{row.pct.toFixed(2)}%</td>
                    </tr>
                  ))}
                </tbody>
              </table>
            </div>
          )}
        </>
      )}
    </div>
  );
}
