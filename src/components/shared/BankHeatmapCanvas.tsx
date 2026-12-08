import React, { useEffect, useMemo, useRef, useState } from 'react';
import type { AssetMapEntry, RomMapBank, RomMapDocument } from '../../lib/dataClient';
import { getEntryKind, getEntryOffset, getEntrySize } from '../../lib/dataClient';
import { formatBytes, formatHex } from '../../lib/download';

const BANK_SIZE = 0x10000; // 64 KiB

export const CLASS_COLORS: Record<string, string> = {
  code_static: '#6366f1',
  code_cdl_only: '#ef4444',
  code_undisassembled: '#7c5cbf',
  asset_typed: '#10b981',
  asset_opaque: '#38bdf8',
  cdl_data_unmapped: '#f59e0b',
  padding_free: '#14161c',
  noise_slack: '#52525b',
  dark_matter: '#2a2c36',
  code: '#6366f1',
  tiles: '#10b981',
  gfx: '#10b981',
  graphics: '#10b981',
  tilemap: '#818cf8',
  palette: '#f472b6',
  audio: '#34d399',
  pcm: '#34d399',
  sound: '#34d399',
  compressed: '#fbbf24',
  text: '#fb7185',
  table: '#60a5fa',
  data: '#60a5fa',
  header: '#22d3ee',
  padding: '#14161c',
  empty: '#14161c',
  unmapped: '#2a2c36',
  unknown: '#2a2c36',
};

export function classifyKind(raw: string): string {
  const k = raw.toLowerCase();
  if (k === 'code_undisassembled' || k.includes('undisassembled')) return 'code_undisassembled';
  if (k.includes('code') || k.includes('func') || k.includes('asm')) return 'code';
  if (k.includes('palette') || k.includes('pal')) return 'palette';
  if (k.includes('tilemap') || k.includes('map')) return 'tilemap';
  if (k.includes('tile') || k.includes('gfx') || k.includes('font') || k.includes('sprite') || k.includes('4bpp') || k.includes('2bpp')) return 'tiles';
  if (k.includes('pcm') || k.includes('audio') || k.includes('sound') || k.includes('wav') || k.includes('music')) return 'audio';
  if (k.includes('codec') || k.includes('lz') || k.includes('rle') || k.includes('comp')) return 'compressed';
  if (k.includes('text') || k.includes('str') || k.includes('script')) return 'text';
  if (k.includes('table') || k.includes('ptr') || k.includes('data')) return 'table';
  if (k.includes('header')) return 'header';
  if (k.includes('noise') || k.includes('slack')) return 'noise_slack';
  if (k.includes('pad') || k.includes('empty') || k.includes('fill') || k.includes('free')) return 'padding';
  return 'unmapped';
}

export function colorForClass(cls: string): string {
  const key = classifyKind(cls);
  return CLASS_COLORS[cls.toLowerCase()] ?? CLASS_COLORS[key] ?? '#475569';
}

export interface NormalizedBank {
  bank: number;
  offset: number;
  size: number;
  dominant: string;
  breakdown: Record<string, number>;
  topLabel?: string;
}

export function buildNormalizedBanks(
  romMap: RomMapDocument | null,
  entries?: AssetMapEntry[],
  fallbackRomSize?: number,
): NormalizedBank[] {
  if (romMap?.banks && romMap.banks.length > 0) {
    return romMap.banks.map((b: RomMapBank, idx: number) => {
      const rawBank = b as unknown as Record<string, unknown>;
      const bankNum = typeof b.bank === 'number' ? b.bank : idx;
      const offset = typeof b.offset === 'number' ? b.offset : bankNum * BANK_SIZE;
      const size = typeof b.size === 'number' ? b.size : BANK_SIZE;
      const breakdown: Record<string, number> = { ...(b.breakdown ?? {}) };
      if (Object.keys(breakdown).length === 0) {
        const flatKeys = [
          'code_static',
          'code_cdl_only',
          'code_undisassembled',
          'asset_typed',
          'asset_opaque',
          'cdl_data_unmapped',
          'padding_free',
          'noise_slack',
          'dark_matter',
        ];
        for (const fk of flatKeys) {
          const val = rawBank[fk];
          if (typeof val === 'number' && val > 0) breakdown[fk] = val;
        }
      }
      if (Object.keys(breakdown).length === 0 && b.regions) {
        for (const r of b.regions) {
          const c = classifyKind(r.class ?? r.kind ?? 'data');
          breakdown[c] = (breakdown[c] ?? 0) + (r.size ?? 0);
        }
      }
      const explicitDom = (b.dominant_class ?? rawBank.dominant) as string | undefined;
      let dominant = explicitDom ?? 'dark_matter';
      if (!explicitDom) {
        let best = 0;
        for (const [k, v] of Object.entries(breakdown)) {
          if (
            k !== 'padding' &&
            k !== 'padding_free' &&
            k !== 'noise_slack' &&
            k !== 'unmapped' &&
            k !== 'dark_matter' &&
            v > best
          ) {
            best = v;
            dominant = k;
          }
        }
        if (best === 0) {
          if ((breakdown.padding ?? 0) > 0 || (breakdown.padding_free ?? 0) > 0) {
            dominant = 'padding_free';
          } else if ((breakdown.noise_slack ?? 0) > 0) {
            dominant = 'noise_slack';
          }
        }
      }
      return {
        bank: bankNum,
        offset,
        size,
        dominant,
        breakdown,
        topLabel: b.regions?.[0]?.label ?? b.regions?.[0]?.id,
      };
    });
  }

  let totalSize = romMap?.rom_size ?? fallbackRomSize ?? 0;
  const regions = romMap?.regions ?? [];
  for (const r of regions) {
    totalSize = Math.max(totalSize, r.offset + r.size);
  }
  if (entries) {
    for (const e of entries) {
      totalSize = Math.max(totalSize, getEntryOffset(e) + getEntrySize(e));
    }
  }
  if (totalSize === 0) return [];

  const bankCount = Math.max(1, Math.ceil(totalSize / BANK_SIZE));
  const banks: NormalizedBank[] = Array.from({ length: bankCount }, (_, i) => ({
    bank: i,
    offset: i * BANK_SIZE,
    size: Math.min(BANK_SIZE, totalSize - i * BANK_SIZE),
    dominant: 'unmapped',
    breakdown: {},
  }));

  const addSpan = (offset: number, size: number, cls: string, label?: string) => {
    if (size <= 0) return;
    let cur = offset;
    let rem = size;
    while (rem > 0) {
      const bIdx = Math.floor(cur / BANK_SIZE);
      if (bIdx < 0 || bIdx >= banks.length) break;
      const bankEnd = (bIdx + 1) * BANK_SIZE;
      const take = Math.min(rem, bankEnd - cur);
      const bank = banks[bIdx];
      bank.breakdown[cls] = (bank.breakdown[cls] ?? 0) + take;
      if (!bank.topLabel && label) bank.topLabel = label;
      cur += take;
      rem -= take;
    }
  };

  for (const r of regions) {
    addSpan(r.offset, r.size, classifyKind(r.class ?? r.kind ?? 'data'), r.label ?? r.id);
  }
  if (regions.length === 0 && entries) {
    for (const e of entries) {
      addSpan(getEntryOffset(e), getEntrySize(e), classifyKind(getEntryKind(e)), e.id);
    }
  }

  for (const b of banks) {
    let accounted = 0;
    let best = 0;
    let dom = 'unmapped';
    for (const [k, v] of Object.entries(b.breakdown)) {
      accounted += v;
      if (k !== 'padding' && k !== 'unmapped' && v > best) {
        best = v;
        dom = k;
      }
    }
    if (accounted < b.size) {
      b.breakdown.unmapped = (b.breakdown.unmapped ?? 0) + (b.size - accounted);
    }
    if (best === 0 && (b.breakdown.padding ?? 0) > 0) {
      dom = 'padding';
    }
    b.dominant = dom;
  }

  return banks;
}

export interface BankHeatmapCanvasProps {
  romMap: RomMapDocument | null;
  entries?: AssetMapEntry[];
  romSize?: number;
  onSelectBank?: (bank: NormalizedBank) => void;
  title?: string;
}

export default function BankHeatmapCanvas({
  romMap,
  entries,
  romSize,
  onSelectBank,
  title,
}: BankHeatmapCanvasProps): React.ReactElement {
  const canvasRef = useRef<HTMLCanvasElement | null>(null);
  const [hovered, setHovered] = useState<{
    bank: NormalizedBank;
    clientX: number;
    clientY: number;
  } | null>(null);

  const banks = useMemo(
    () => buildNormalizedBanks(romMap, entries, romSize),
    [romMap, entries, romSize],
  );

  const cols = banks.length <= 16 ? Math.max(1, banks.length) : 16;
  const rows = Math.max(1, Math.ceil(banks.length / cols));
  const cellW = 44;
  const cellH = 34;
  const pad = 6;
  const gap = 4;
  const width = pad * 2 + cols * cellW + (cols - 1) * gap;
  const height = pad * 2 + rows * cellH + (rows - 1) * gap;

  useEffect(() => {
    const canvas = canvasRef.current;
    if (!canvas || banks.length === 0) return;
    const dpr = window.devicePixelRatio || 1;
    canvas.width = width * dpr;
    canvas.height = height * dpr;
    canvas.style.width = `${width}px`;
    canvas.style.height = `${height}px`;

    const ctx = canvas.getContext('2d');
    if (!ctx) return;
    ctx.scale(dpr, dpr);

    ctx.fillStyle = '#0b101b';
    ctx.fillRect(0, 0, width, height);

    banks.forEach((b, idx) => {
      const col = idx % cols;
      const row = Math.floor(idx / cols);
      const x = pad + col * (cellW + gap);
      const y = pad + row * (cellH + gap);

      // Draw proportional horizontal stacked bar inside each 64 KiB bank cell
      const total = Math.max(1, b.size);
      const segments = Object.entries(b.breakdown)
        .filter(([, v]) => v > 0)
        .sort((a, c) => c[1] - a[1]);

      if (segments.length === 0) {
        ctx.fillStyle = colorForClass(b.dominant);
        ctx.fillRect(x, y, cellW, cellH);
      } else {
        let curX = x;
        for (const [cls, bytes] of segments) {
          const segW = Math.max(1, Math.round((bytes / total) * cellW));
          const clampedW = Math.min(x + cellW - curX, segW);
          if (clampedW <= 0) break;
          ctx.fillStyle = colorForClass(cls);
          ctx.fillRect(curX, y, clampedW, cellH);
          curX += clampedW;
        }
        if (curX < x + cellW) {
          ctx.fillStyle = colorForClass('unmapped');
          ctx.fillRect(curX, y, x + cellW - curX, cellH);
        }
      }

      // Subtle border
      const isHovered = hovered?.bank.bank === b.bank;
      ctx.strokeStyle = isHovered ? '#ffffff' : 'rgba(15, 23, 42, 0.85)';
      ctx.lineWidth = isHovered ? 2 : 1;
      ctx.strokeRect(x + 0.5, y + 0.5, cellW - 1, cellH - 1);

      // Bank index label
      ctx.fillStyle = 'rgba(8, 12, 20, 0.72)';
      ctx.fillRect(x + 2, y + cellH - 13, 24, 11);
      ctx.fillStyle = '#f8fafc';
      ctx.font = '600 9px monospace';
      ctx.fillText(b.bank.toString(16).toUpperCase().padStart(2, '0'), x + 5, y + cellH - 4);
    });
  }, [banks, cols, height, hovered, width]);

  const hitTest = (e: React.MouseEvent<HTMLCanvasElement>): NormalizedBank | null => {
    const canvas = canvasRef.current;
    if (!canvas) return null;
    const rect = canvas.getBoundingClientRect();
    const x = ((e.clientX - rect.left) / rect.width) * width;
    const y = ((e.clientY - rect.top) / rect.height) * height;
    const col = Math.floor((x - pad) / (cellW + gap));
    const row = Math.floor((y - pad) / (cellH + gap));
    if (col < 0 || col >= cols || row < 0 || row >= rows) return null;
    const idx = row * cols + col;
    return banks[idx] ?? null;
  };

  if (banks.length === 0) {
    return (
      <div className="ws-muted" style={{ fontSize: '0.88rem' }}>
        No bank map data available yet.
      </div>
    );
  }

  const isCartographyMap = Boolean(romMap?.banks && romMap.banks.length > 0);
  const CLASS_TOOLTIPS: Record<string, string> = {
    code_undisassembled:
      'Undisassembled V30MZ code (verified via i8086 decode — not yet exercised by CDL or Ghidra)',
    noise_slack:
      'Uninitialized DRAM/SRAM power-on slack — not game assets or uniform free space',
  };
  const CLASS_DISPLAY_NAMES: Record<string, string> = {
    code_undisassembled: 'Undisassembled Code',
    noise_slack: 'DRAM/SRAM Slack',
  };
  const legendItems: Array<[string, string]> = isCartographyMap
    ? [
        ['code_static', 'Static Code'],
        ['code_cdl_only', 'Runtime Code'],
        ['code_undisassembled', 'Undisassembled Code'],
        ['asset_typed', 'Decoded Assets'],
        ['asset_opaque', 'Data Tables (ws.data.table)'],
        ['cdl_data_unmapped', 'Runtime Data'],
        ['padding_free', 'Free Space'],
        ['noise_slack', 'DRAM/SRAM Slack'],
        ['dark_matter', 'Unmapped'],
      ]
    : [
        ['code', 'Code'],
        ['tiles', 'Tiles / GFX'],
        ['tilemap', 'Tilemaps'],
        ['palette', 'Palettes'],
        ['audio', 'Audio / PCM'],
        ['compressed', 'Compressed'],
        ['text', 'Text'],
        ['table', 'Tables / Data'],
        ['padding', 'Padding'],
        ['unmapped', 'Unmapped'],
      ];

  return (
    <div>
      {title && <div style={{ fontWeight: 700, marginBottom: '0.4rem' }}>{title}</div>}
      <div style={{ display: 'flex', flexWrap: 'wrap', gap: '0.55rem', marginBottom: '0.6rem', fontSize: '0.76rem' }}>
        {legendItems.map(([key, label]) => (
          <span
            key={key}
            title={CLASS_TOOLTIPS[key]}
            style={{
              display: 'inline-flex',
              alignItems: 'center',
              gap: '0.3rem',
              cursor: CLASS_TOOLTIPS[key] ? 'help' : undefined,
            }}
          >
            <span
              style={{
                width: 10,
                height: 10,
                borderRadius: 2,
                background: colorForClass(key),
                display: 'inline-block',
                border: '1px solid rgba(255,255,255,0.2)',
              }}
            />
            {label}
          </span>
        ))}
      </div>

      <div className="ws-heatmap-wrap">
        <canvas
          ref={canvasRef}
          style={{ cursor: onSelectBank ? 'pointer' : 'crosshair', borderRadius: 8 }}
          onMouseMove={(e) => {
            const hit = hitTest(e);
            if (hit) {
              setHovered({ bank: hit, clientX: e.clientX, clientY: e.clientY });
            } else {
              setHovered(null);
            }
          }}
          onMouseLeave={() => setHovered(null)}
          onClick={(e) => {
            const hit = hitTest(e);
            if (hit && onSelectBank) {
              onSelectBank(hit);
            }
          }}
        />
      </div>

      {hovered && (
        <div
          className="ws-heatmap-tooltip"
          style={{
            left: Math.max(8, Math.min(window.innerWidth - 350, hovered.clientX + 14)),
            top: Math.max(8, Math.min(window.innerHeight - 180, hovered.clientY + 14)),
          }}
        >
          <div className="ws-mono" style={{ fontWeight: 700, color: '#38bdf8' }}>
            Bank 0x{hovered.bank.bank.toString(16).toUpperCase().padStart(2, '0')} &middot;{' '}
            {formatHex(hovered.bank.offset)} ({formatBytes(hovered.bank.size)})
          </div>
          <div style={{ marginTop: 2 }}>
            Dominant: <strong>{CLASS_DISPLAY_NAMES[hovered.bank.dominant] ?? hovered.bank.dominant}</strong>
            {hovered.bank.topLabel ? ` · ${hovered.bank.topLabel}` : ''}
          </div>
          <div style={{ marginTop: 4, display: 'flex', flexDirection: 'column', gap: 2 }}>
            {Object.entries(hovered.bank.breakdown)
              .filter(([, v]) => v > 0)
              .sort((a, b) => b[1] - a[1])
              .slice(0, 5)
              .map(([cls, bytes]) => (
                <div key={cls} style={{ display: 'flex', justifyContent: 'space-between', gap: 12 }}>
                  <span>{CLASS_DISPLAY_NAMES[cls] ?? cls}</span>
                  <span className="ws-mono">
                    {formatBytes(bytes)} ({((bytes / Math.max(1, hovered.bank.size)) * 100).toFixed(1)}%)
                  </span>
                </div>
              ))}
          </div>
          {(hovered.bank.breakdown.code_undisassembled ?? 0) > 0 && (
            <div style={{ marginTop: 4, fontSize: '0.72rem', color: '#c4b5fd' }}>
              Undisassembled Code: Undisassembled V30MZ code (verified via i8086 decode — not yet exercised by CDL or Ghidra).
            </div>
          )}
          {(hovered.bank.breakdown.noise_slack ?? 0) > 0 && (
            <div style={{ marginTop: 4, fontSize: '0.72rem', color: '#a1a1aa' }}>
              DRAM/SRAM Slack: Uninitialized DRAM/SRAM power-on slack — not game assets or uniform free space.
            </div>
          )}
          {onSelectBank && (
            <div style={{ marginTop: 5, fontSize: '0.72rem', color: '#94a3b8' }}>
              Click to inspect bank in ROM Workbench
            </div>
          )}
        </div>
      )}
    </div>
  );
}
