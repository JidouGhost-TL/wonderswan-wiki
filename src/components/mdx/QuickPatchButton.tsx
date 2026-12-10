import React, { useRef, useState } from 'react';
import useBaseUrl from '@docusaurus/useBaseUrl';
import { fetchPatchBytes, type CuratedPatchInfo } from '../../lib/dataClient';
import { downloadBytes } from '../../lib/download';
import { applyBps, isBpsPatch } from '../../lib/bpsCodec';
import { loadSwankitWasm } from '../../lib/swankitWasm';

export interface QuickPatchButtonProps {
  slug: string;
  patch?: string;
  patches?: Array<CuratedPatchInfo | string>;
}

export default function QuickPatchButton({
  slug,
  patch,
  patches,
}: QuickPatchButtonProps): React.ReactElement {
  const baseUrl = useBaseUrl('/');
  const fileInputRef = useRef<HTMLInputElement | null>(null);

  const normalizedPatches: CuratedPatchInfo[] = React.useMemo(() => {
    const list: CuratedPatchInfo[] = [];
    if (patch) {
      list.push({ name: patch.split('/').pop() ?? patch, file: patch });
    }
    if (patches) {
      for (const p of patches) {
        if (typeof p === 'string') {
          list.push({ name: p.split('/').pop() ?? p, file: p });
        } else {
          list.push(p);
        }
      }
    }
    return list;
  }, [patch, patches]);

  const [selectedFile, setSelectedFile] = useState<string>(
    normalizedPatches[0]?.file ?? '',
  );
  const [status, setStatus] = useState<string | null>(null);
  const [error, setError] = useState<string | null>(null);
  const [busy, setBusy] = useState(false);
  const [dragging, setDragging] = useState(false);

  const activePatch =
    normalizedPatches.find((p) => p.file === selectedFile) ?? normalizedPatches[0];

  const handleRomFile = async (file: File) => {
    if (!activePatch) return;
    setBusy(true);
    setError(null);
    setStatus(`Applying ${activePatch.name} locally in browser...`);
    try {
      const [romBuf, patchBytes] = await Promise.all([
        file.arrayBuffer(),
        fetchPatchBytes(activePatch.file, baseUrl),
      ]);
      const romBytes = new Uint8Array(romBuf);
      const isBps = isBpsPatch(patchBytes);
      let patched: Uint8Array;
      if (isBps) {
        patched = applyBps(romBytes, patchBytes);
      } else {
        const wasm = await loadSwankitWasm(baseUrl);
        patched = wasm.apply_ips(romBytes, patchBytes);
      }
      const extMatch = file.name.match(/\.(ws|wsc|pc2)$/i);
      const ext = extMatch ? extMatch[0] : '.wsc';
      const stem = file.name.replace(/\.(ws|wsc|pc2)$/i, '');
      const patchStem = activePatch.name.replace(/\.(ips|bps)$/i, '').replace(/[^a-zA-Z0-9_-]+/g, '-');
      const outName = `${stem}-${patchStem}${ext}`;
      downloadBytes(patched, outName);
      setStatus(
        `Applied ${isBps ? 'BPS (CRC32 verified)' : 'IPS'} patch locally (${patched.length.toLocaleString()} bytes) -> downloaded ${outName}`,
      );
    } catch (err) {
      setError(err instanceof Error ? err.message : String(err));
      setStatus(null);
    } finally {
      setBusy(false);
    }
  };

  if (normalizedPatches.length === 0) {
    return <></>;
  }

  return (
    <div className="ws-card">
      <div className="ws-card-header">
        <h4 className="ws-card-title">
          Quick In-Browser {activePatch?.file.toLowerCase().endsWith('.bps') ? 'BPS' : 'IPS / BPS'} Patcher ({slug})
        </h4>
        <span className="ws-badge ws-badge--ok">0 Bytes Uploaded &middot; Local</span>
      </div>

      {normalizedPatches.length > 1 && (
        <div style={{ marginBottom: '0.75rem', display: 'flex', gap: '0.5rem', alignItems: 'center', flexWrap: 'wrap' }}>
          <label htmlFor={`patch-select-${slug}`} style={{ fontSize: '0.85rem', fontWeight: 600 }}>
            Patch:
          </label>
          <select
            id={`patch-select-${slug}`}
            className="ws-select"
            value={activePatch?.file ?? ''}
            onChange={(e) => setSelectedFile(e.target.value)}
          >
            {normalizedPatches.map((p) => (
              <option key={p.file} value={p.file}>
                {p.name}
                {p.description ? ` — ${p.description}` : ''}
              </option>
            ))}
          </select>
        </div>
      )}

      {activePatch?.description && normalizedPatches.length === 1 && (
        <p className="ws-muted" style={{ fontSize: '0.86rem', marginBottom: '0.65rem' }}>
          {activePatch.description}
        </p>
      )}

      <div
        className={`ws-dropzone ${dragging ? 'ws-dropzone--active' : ''}`}
        onDragOver={(e) => {
          e.preventDefault();
          setDragging(true);
        }}
        onDragLeave={() => setDragging(false)}
        onDrop={(e) => {
          e.preventDefault();
          setDragging(false);
          const f = e.dataTransfer.files?.[0];
          if (f) void handleRomFile(f);
        }}
        onClick={() => fileInputRef.current?.click()}
      >
        <input
          ref={fileInputRef}
          type="file"
          accept=".ws,.wsc,.pc2"
          style={{ display: 'none' }}
          onChange={(e) => {
            const f = e.target.files?.[0];
            if (f) void handleRomFile(f);
            e.target.value = '';
          }}
        />
        <div style={{ fontWeight: 600 }}>
          {busy
            ? 'Patching ROM in browser...'
            : `Drop your .ws / .wsc ROM here (or click to browse) to apply ${activePatch?.name}`}
        </div>
        <div className="ws-muted" style={{ fontSize: '0.8rem', marginTop: '0.2rem' }}>
          Processed 100% locally in your browser (CRC32-verified for BPS) — downloads patched ROM immediately.
        </div>
      </div>

      {status && (
        <div style={{ marginTop: '0.65rem', fontSize: '0.84rem', color: 'var(--ws-accent-emerald)' }}>
          {status}
        </div>
      )}
      {error && (
        <div style={{ marginTop: '0.65rem', fontSize: '0.84rem', color: 'var(--ws-accent-rose)' }}>
          {error}
        </div>
      )}
    </div>
  );
}
