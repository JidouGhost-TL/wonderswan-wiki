import React, { useEffect, useMemo, useRef, useState } from 'react';
import {
  getAssetEntries,
  getEntryKind,
  getEntryOffset,
  getEntrySize,
  type AssetMapEntry,
} from '../../lib/dataClient';
import {
  downloadBytes,
  downloadCanvasPng,
  downloadText,
  downloadZip,
  formatBytes,
  formatHex,
  formatHexDump,
} from '../../lib/download';
import { toUint8Array, type AssetPreviewResult } from '../../lib/swankitWasm';
import { useRomSession } from './RomSessionContext';

type KindFilter =
  | 'all'
  | 'tiles'
  | 'tilemap'
  | 'palette'
  | 'pcm'
  | 'text'
  | 'table'
  | 'other';

function getInnerFormat(entry: AssetMapEntry): string {
  const mapping = (entry as Record<string, unknown>).mapping as
    | { inner_format?: string; kind?: string; params?: { codec?: string } }
    | undefined;
  return String(mapping?.inner_format ?? '').toLowerCase();
}

function getCodecBadge(entry: AssetMapEntry): string | null {
  const mapping = (entry as Record<string, unknown>).mapping as
    | { kind?: string; params?: { codec?: string } }
    | undefined;
  if (mapping?.params?.codec) return mapping.params.codec;
  const fid = getEntryKind(entry).toLowerCase();
  if (fid.startsWith('ws.codec.')) return fid.slice('ws.codec.'.length);
  return null;
}

function classifySemanticCategory(entry: AssetMapEntry): Exclude<KindFilter, 'all'> {
  const inner = getInnerFormat(entry);
  if (inner === 'tiles' || inner === 'font' || inner === 'sprite' || inner === 'sprite-table' || inner === 'image') {
    return 'tiles';
  }
  if (inner === 'tilemap') return 'tilemap';
  if (inner === 'palette') return 'palette';
  if (inner === 'pcm' || inner === 'audio' || inner === 'music' || inner === 'sfx') return 'pcm';
  if (inner === 'text' || inner === 'script') return 'text';
  if (inner === 'table' || inner === 'pointer-table' || inner === 'data-table') return 'table';

  const k = getEntryKind(entry).toLowerCase();
  if ((k.includes('tile') && !k.includes('tilemap')) || k.includes('font') || k.includes('sprite') || k.includes('4bpp') || k.includes('2bpp')) {
    return 'tiles';
  }
  if (k.includes('tilemap')) return 'tilemap';
  if (k.includes('palette') || k.includes('pal')) return 'palette';
  if (k.includes('pcm') || k.includes('audio') || k.includes('sound') || k.includes('rle-pcm')) return 'pcm';
  if (k.includes('text') || k.includes('string') || k.includes('script')) return 'text';
  if (k.includes('table') || k.includes('ptr')) return 'table';
  return 'other';
}

function matchesFilter(entry: AssetMapEntry, filter: KindFilter): boolean {
  if (filter === 'all') return true;
  return classifySemanticCategory(entry) === filter;
}

const FILTER_OPTIONS: Array<{ id: KindFilter; label: string }> = [
  { id: 'all', label: 'All' },
  { id: 'tiles', label: 'Images / Tiles' },
  { id: 'tilemap', label: 'Tilemaps' },
  { id: 'palette', label: 'Palettes' },
  { id: 'pcm', label: 'Audio / PCM' },
  { id: 'text', label: 'Text' },
  { id: 'table', label: 'Tables' },
  { id: 'other', label: 'Other' },
];

export default function AssetBrowserTab(): React.ReactElement {
  const {
    wasm,
    romBytes,
    assetMapRaw,
    assetMapDoc,
    activeSlug,
    selectedEntryId,
    setSelectedEntryId,
    focusOffset,
    setFocusOffset,
  } = useRomSession();

  const allEntries = useMemo(() => getAssetEntries(assetMapDoc), [assetMapDoc]);
  const paletteEntries = useMemo(
    () =>
      allEntries.filter((e) => {
        if (!matchesFilter(e, 'palette')) return false;
        const sz = getEntrySize(e);
        return (sz >= 32 && sz % 32 === 0) || sz === 2;
      }),
    [allEntries],
  );

  const [query, setQuery] = useState('');
  const [kindFilter, setKindFilter] = useState<KindFilter>('all');
  const [zoom, setZoom] = useState(3);
  const [tilesPerRow, setTilesPerRow] = useState<number>(0); // 0 = auto (from map)
  const [paletteId, setPaletteId] = useState<string>('');
  const [subPaletteIdx, setSubPaletteIdx] = useState<number>(0);
  const [preview, setPreview] = useState<AssetPreviewResult | null>(null);
  const [previewError, setPreviewError] = useState<string | null>(null);
  const [audioUrl, setAudioUrl] = useState<string | null>(null);
  const [exportingZip, setExportingZip] = useState(false);

  const canvasRef = useRef<HTMLCanvasElement | null>(null);

  const filteredEntries = useMemo(() => {
    const q = query.trim().toLowerCase();
    return allEntries.filter((e) => {
      if (!matchesFilter(e, kindFilter)) return false;
      if (!q) return true;
      const offHex = formatHex(getEntryOffset(e)).toLowerCase();
      return (
        e.id.toLowerCase().includes(q) ||
        getEntryKind(e).toLowerCase().includes(q) ||
        offHex.includes(q) ||
        (e.description?.toLowerCase().includes(q) ?? false)
      );
    });
  }, [allEntries, kindFilter, query]);

  // Auto-select first entry if none selected
  useEffect(() => {
    if (!selectedEntryId && filteredEntries.length > 0) {
      setSelectedEntryId(filteredEntries[0].id);
    }
  }, [filteredEntries, selectedEntryId, setSelectedEntryId]);

  const selectedEntry = useMemo(
    () => allEntries.find((e) => e.id === selectedEntryId) ?? null,
    [allEntries, selectedEntryId],
  );

  const selectedPalette = useMemo(
    () => paletteEntries.find((p) => p.id === paletteId) ?? null,
    [paletteEntries, paletteId],
  );
  const subPaletteCount = useMemo(() => {
    if (!selectedPalette) return 1;
    const sz = getEntrySize(selectedPalette);
    return sz >= 32 && sz % 32 === 0 ? Math.floor(sz / 32) : 1;
  }, [selectedPalette]);

  // Decode preview whenever selection, ROM, palette, or tile width changes
  useEffect(() => {
    setPreviewError(null);
    setPreview(null);

    if (!selectedEntry || !romBytes || !assetMapRaw || !wasm) {
      return;
    }

    try {
      let paletteOverride: Uint8Array | undefined;
      if (selectedPalette) {
        const start = getEntryOffset(selectedPalette);
        const size = Math.max(0, getEntrySize(selectedPalette));
        if (start >= 0 && start + size <= romBytes.length && size > 0) {
          if (size >= 32 && size % 32 === 0) {
            const idx = Math.min(subPaletteIdx, Math.floor(size / 32) - 1);
            const sliceStart = start + idx * 32;
            paletteOverride = romBytes.slice(sliceStart, sliceStart + 32);
          } else {
            paletteOverride = romBytes.slice(start, start + size);
          }
        }
      }
      const res = wasm.preview_asset(
        romBytes,
        assetMapRaw,
        selectedEntry.id,
        paletteOverride,
        tilesPerRow > 0 ? tilesPerRow : undefined,
      );
      setPreview(res);
    } catch (err) {
      setPreviewError(err instanceof Error ? err.message : String(err));
    }
  }, [assetMapRaw, romBytes, selectedEntry, selectedPalette, subPaletteIdx, tilesPerRow, wasm]);

  // Render image preview onto crisp nearest-neighbor canvas
  useEffect(() => {
    if (!preview || preview.kind !== 'image') return;
    const canvas = canvasRef.current;
    if (!canvas) return;
    const rgba = toUint8Array(preview.rgba);
    canvas.width = preview.width;
    canvas.height = preview.height;
    const ctx = canvas.getContext('2d');
    if (!ctx) return;
    const clamped = new Uint8ClampedArray(rgba.byteLength);
    clamped.set(rgba);
    const imgData = new ImageData(clamped, preview.width, preview.height);
    ctx.putImageData(imgData, 0, 0);
  }, [preview]);

  // Manage audio ObjectURL lifecycle
  useEffect(() => {
    if (preview && preview.kind === 'wav') {
      const wavBytes = toUint8Array(preview.wav);
      const copy = new Uint8Array(wavBytes.byteLength);
      copy.set(wavBytes);
      const url = URL.createObjectURL(new Blob([copy], { type: 'audio/wav' }));
      setAudioUrl(url);
      return () => URL.revokeObjectURL(url);
    }
    setAudioUrl(null);
    return undefined;
  }, [preview]);

  const rawSlice = useMemo(() => {
    if (!selectedEntry || !romBytes) return null;
    const start = getEntryOffset(selectedEntry);
    const size = getEntrySize(selectedEntry);
    if (start < 0 || size <= 0 || start >= romBytes.length) return null;
    return romBytes.slice(start, Math.min(romBytes.length, start + size));
  }, [romBytes, selectedEntry]);

  const handleExportZip = async () => {
    if (!romBytes || filteredEntries.length === 0) return;
    setExportingZip(true);
    try {
      const files: Record<string, Uint8Array> = {};
      const limit = Math.min(filteredEntries.length, 500);
      for (let i = 0; i < limit; i++) {
        const entry = filteredEntries[i];
        const safeName = entry.id.replace(/[^a-zA-Z0-9._-]+/g, '_');
        if (wasm && assetMapRaw) {
          try {
            const decoded = wasm.preview_asset(romBytes, assetMapRaw, entry.id);
            if (decoded.kind === 'wav') {
              files[`${safeName}.wav`] = toUint8Array(decoded.wav);
              continue;
            }
            if (decoded.kind === 'bytes') {
              files[`${safeName}.bin`] = toUint8Array(decoded.data);
              continue;
            }
            if (decoded.kind === 'text') {
              files[`${safeName}.txt`] = new TextEncoder().encode(decoded.text);
              continue;
            }
          } catch {
            // Fall through to raw ROM slice
          }
        }
        const start = getEntryOffset(entry);
        const size = getEntrySize(entry);
        if (start >= 0 && size > 0 && start + size <= romBytes.length) {
          files[`${safeName}.bin`] = romBytes.slice(start, start + size);
        }
      }
      downloadZip(files, `${activeSlug ?? 'wonderswan'}-assets.zip`);
    } finally {
      setExportingZip(false);
    }
  };

  return (
    <div className="ws-split">
      {/* Left pane: Search + Filter + Entry List */}
      <div className="ws-card" style={{ marginBottom: 0 }}>
        <div className="ws-card-header">
          <h3 className="ws-card-title">
            Mapped Assets ({filteredEntries.length}/{allEntries.length})
          </h3>
          <button
            type="button"
            className="ws-btn ws-btn--sm"
            disabled={!romBytes || filteredEntries.length === 0 || exportingZip}
            onClick={() => void handleExportZip()}
          >
            {exportingZip ? 'Zipping...' : 'Export Filtered ZIP'}
          </button>
        </div>

        <input
          type="search"
          className="ws-input"
          style={{ width: '100%', marginBottom: '0.55rem' }}
          placeholder="Search id, kind, or 0x offset..."
          value={query}
          onChange={(e) => setQuery(e.target.value)}
        />

        <div style={{ display: 'flex', flexWrap: 'wrap', gap: '0.3rem', marginBottom: '0.65rem' }}>
          {FILTER_OPTIONS.map((f) => (
            <button
              key={f.id}
              type="button"
              className={`ws-btn ws-btn--sm ${kindFilter === f.id ? 'ws-btn--primary' : ''}`}
              onClick={() => setKindFilter(f.id)}
            >
              {f.label}
            </button>
          ))}
        </div>

        {focusOffset !== null && (
          <div style={{ marginBottom: '0.5rem', display: 'flex', alignItems: 'center', gap: '0.5rem' }}>
            <span className="ws-badge ws-badge--info">Focus: {formatHex(focusOffset)}</span>
            <button
              type="button"
              className="ws-btn ws-btn--sm"
              onClick={() => setFocusOffset(null)}
            >
              Clear
            </button>
          </div>
        )}

        <div className="ws-entry-list">
          {filteredEntries.length === 0 ? (
            <div className="ws-muted" style={{ padding: '1rem', fontSize: '0.85rem' }}>
              {allEntries.length === 0
                ? 'Load a recognized ROM or select a title in Tab 1 to browse its asset map.'
                : 'No entries match your filter.'}
            </div>
          ) : (
            filteredEntries.slice(0, 500).map((entry) => {
              const selected = entry.id === selectedEntryId;
              return (
                <button
                  key={entry.id}
                  type="button"
                  className={`ws-entry-row ${selected ? 'ws-entry-row--selected' : ''}`}
                  onClick={() => setSelectedEntryId(entry.id)}
                >
                  <div
                    style={{
                      display: 'flex',
                      justifyContent: 'space-between',
                      gap: '0.5rem',
                      alignItems: 'center',
                    }}
                  >
                    <span className="ws-mono" style={{ fontSize: '0.82rem', fontWeight: 700 }}>
                      {entry.id}
                    </span>
                    <span className="ws-mono ws-muted" style={{ fontSize: '0.75rem' }}>
                      {formatHex(getEntryOffset(entry))}
                    </span>
                  </div>
                  <div
                    style={{
                      display: 'flex',
                      justifyContent: 'space-between',
                      fontSize: '0.75rem',
                    }}
                    className="ws-muted"
                  >
                    <span>
                      {getInnerFormat(entry) || getEntryKind(entry)}
                      {getCodecBadge(entry) ? ` · ${getCodecBadge(entry)}` : ''}
                    </span>
                    <span className="ws-mono">{formatBytes(getEntrySize(entry))}</span>
                  </div>
                </button>
              );
            })
          )}
        </div>
      </div>

      {/* Right pane: Live Preview & Exporter */}
      <div className="ws-card" style={{ marginBottom: 0 }}>
        {!selectedEntry ? (
          <div className="ws-muted">Select an asset from the list to inspect and export it.</div>
        ) : (
          <>
            <div className="ws-card-header">
              <div>
                <h3 className="ws-card-title ws-mono">{selectedEntry.id}</h3>
                <div className="ws-muted" style={{ fontSize: '0.8rem' }}>
                  {getEntryKind(selectedEntry)} &middot; {formatHex(getEntryOffset(selectedEntry))}{' '}
                  &middot; {formatBytes(getEntrySize(selectedEntry))}
                </div>
              </div>

              <div style={{ display: 'flex', gap: '0.45rem', flexWrap: 'wrap' }}>
                {rawSlice && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--sm"
                    onClick={() => downloadBytes(rawSlice, `${selectedEntry.id}.bin`)}
                  >
                    Download Raw
                  </button>
                )}
                {preview?.kind === 'image' && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() => {
                      if (canvasRef.current) {
                        void downloadCanvasPng(canvasRef.current, `${selectedEntry.id}.png`);
                      }
                    }}
                  >
                    Download PNG
                  </button>
                )}
                {preview?.kind === 'wav' && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() =>
                      downloadBytes(toUint8Array(preview.wav), `${selectedEntry.id}.wav`, 'audio/wav')
                    }
                  >
                    Download WAV
                  </button>
                )}
                {preview?.kind === 'bytes' && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() =>
                      downloadBytes(toUint8Array(preview.data), `${selectedEntry.id}.dec.bin`)
                    }
                  >
                    Download Decompressed
                  </button>
                )}
                {preview?.kind === 'text' && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() => downloadText(preview.text, `${selectedEntry.id}.txt`)}
                  >
                    Download TXT
                  </button>
                )}
              </div>
            </div>

            {!romBytes && (
              <div className="ws-muted" style={{ fontSize: '0.86rem' }}>
                Drop the matching <code>.ws</code> / <code>.wsc</code> ROM above to decode live
                pixels, audio, and decompressed streams in your browser.
              </div>
            )}

            {previewError && (
              <div style={{ color: 'var(--ws-accent-rose)', fontSize: '0.85rem', marginBottom: '0.75rem' }}>
                Decode error: {previewError}
              </div>
            )}

            {preview?.kind === 'image' && (
              <div>
                <div
                  style={{
                    display: 'flex',
                    gap: '0.75rem',
                    alignItems: 'center',
                    flexWrap: 'wrap',
                    marginBottom: '0.75rem',
                  }}
                >
                  <label style={{ fontSize: '0.82rem', display: 'flex', alignItems: 'center', gap: 6 }}>
                    Zoom ({zoom}×):
                    <input
                      type="range"
                      min={1}
                      max={8}
                      value={zoom}
                      onChange={(e) => setZoom(Number(e.target.value))}
                    />
                  </label>

                  <label style={{ fontSize: '0.82rem', display: 'flex', alignItems: 'center', gap: 6 }}>
                    Tiles/Row:
                    <select
                      className="ws-select"
                      value={tilesPerRow}
                      onChange={(e) => setTilesPerRow(Number(e.target.value))}
                    >
                      <option value={0}>Auto</option>
                      {[1, 2, 4, 5, 6, 8, 10, 12, 16, 20, 24, 28, 32].map((w) => (
                        <option key={w} value={w}>
                          {w}
                        </option>
                      ))}
                    </select>
                  </label>

                  {paletteEntries.length > 0 && (
                    <label style={{ fontSize: '0.82rem', display: 'flex', alignItems: 'center', gap: 6 }}>
                      Palette:
                      <select
                        className="ws-select"
                        value={paletteId}
                        onChange={(e) => {
                          setPaletteId(e.target.value);
                          setSubPaletteIdx(0);
                        }}
                      >
                        <option value="">Default / Grayscale</option>
                        {paletteEntries.map((p) => {
                          const sz = getEntrySize(p);
                          const cnt = sz >= 32 && sz % 32 === 0 ? Math.floor(sz / 32) : 1;
                          return (
                            <option key={p.id} value={p.id}>
                              {p.id} ({formatHex(getEntryOffset(p))}
                              {cnt > 1 ? ` · ${cnt} pals` : ''})
                            </option>
                          );
                        })}
                      </select>
                    </label>
                  )}

                  {subPaletteCount > 1 && (
                    <label style={{ fontSize: '0.82rem', display: 'flex', alignItems: 'center', gap: 6 }}>
                      Sub-pal:
                      <select
                        className="ws-select"
                        value={subPaletteIdx}
                        onChange={(e) => setSubPaletteIdx(Number(e.target.value))}
                      >
                        {Array.from({ length: subPaletteCount }, (_, i) => (
                          <option key={i} value={i}>
                            #{i}
                          </option>
                        ))}
                      </select>
                    </label>
                  )}

                  <span className="ws-badge ws-badge--info">
                    {preview.width} × {preview.height} px
                  </span>
                </div>

                <div style={{ overflow: 'auto', maxHeight: 480 }}>
                  <canvas
                    ref={canvasRef}
                    className="ws-pixel-canvas"
                    style={{
                      width: preview.width * zoom,
                      height: preview.height * zoom,
                    }}
                  />
                </div>
              </div>
            )}

            {preview?.kind === 'wav' && audioUrl && (
              <div>
                <audio controls src={audioUrl} style={{ width: '100%', marginBottom: '0.6rem' }} />
                <div className="ws-muted" style={{ fontSize: '0.82rem' }}>
                  Decoded WAV ({formatBytes(toUint8Array(preview.wav).length)}
                  {preview.sample_rate ? `, ${preview.sample_rate} Hz` : ''})
                </div>
              </div>
            )}

            {preview?.kind === 'text' && (
              <pre className="ws-hex-view" style={{ whiteSpace: 'pre-wrap' }}>
                {preview.text}
              </pre>
            )}

            {preview?.kind === 'bytes' && (
              <div>
                <div className="ws-muted" style={{ fontSize: '0.8rem', marginBottom: '0.4rem' }}>
                  {preview.decompressed ? 'Decompressed' : 'Decoded'} payload:{' '}
                  {formatBytes(toUint8Array(preview.data).length)}
                </div>
                <pre className="ws-hex-view">{formatHexDump(toUint8Array(preview.data))}</pre>
              </div>
            )}

            {!preview && rawSlice && (
              <div>
                <div className="ws-muted" style={{ fontSize: '0.8rem', marginBottom: '0.4rem' }}>
                  Raw ROM bytes ({formatBytes(rawSlice.length)})
                </div>
                <pre className="ws-hex-view">{formatHexDump(rawSlice)}</pre>
              </div>
            )}
          </>
        )}
      </div>
    </div>
  );
}
