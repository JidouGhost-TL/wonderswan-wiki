import React, { useMemo, useRef, useState } from 'react';
import {
  fetchPatchBytes,
  getAssetEntries,
  getEntryKind,
  getEntryOffset,
  getEntrySize,
  type CuratedPatchInfo,
} from '../../lib/dataClient';
import { downloadBytes, formatBytes, formatHex } from '../../lib/download';
import { toUint8Array, type ReplaceAssetResult } from '../../lib/swankitWasm';
import { useRomSession } from './RomSessionContext';

export default function PatcherTab(): React.ReactElement {
  const {
    baseUrl,
    wasm,
    romBytes,
    romName,
    matchedTitle,
    assetMapRaw,
    assetMapDoc,
    activeSlug,
  } = useRomSession();

  const ipsInputRef = useRef<HTMLInputElement | null>(null);
  const replacementInputRef = useRef<HTMLInputElement | null>(null);

  const curatedPatches = useMemo<CuratedPatchInfo[]>(
    () => matchedTitle?.patches ?? [],
    [matchedTitle],
  );
  const entries = useMemo(() => getAssetEntries(assetMapDoc), [assetMapDoc]);

  const [patchStatus, setPatchStatus] = useState<string | null>(null);
  const [patchError, setPatchError] = useState<string | null>(null);
  const [draggingIps, setDraggingIps] = useState(false);

  const [targetEntryId, setTargetEntryId] = useState<string>('');
  const [replacementFile, setReplacementFile] = useState<{
    name: string;
    bytes: Uint8Array;
  } | null>(null);
  const [replaceResult, setReplaceResult] = useState<ReplaceAssetResult | null>(null);
  const [replaceError, setReplaceError] = useState<string | null>(null);

  const romExt = romName?.match(/\.(ws|wsc|pc2)$/i)?.[0] ?? '.wsc';
  const romStem = romName?.replace(/\.(ws|wsc|pc2)$/i, '') ?? activeSlug ?? 'patched';

  const applyIpsBytes = (ips: Uint8Array, label: string) => {
    setPatchError(null);
    setPatchStatus(null);
    if (!romBytes) {
      setPatchError('Load a ROM first in the top dropzone.');
      return;
    }
    if (!wasm) {
      setPatchError('swankit-wasm is not loaded yet.');
      return;
    }
    try {
      const patched = wasm.apply_ips(romBytes, ips);
      const safeLabel = label.replace(/\.ips$/i, '').replace(/[^a-zA-Z0-9_-]+/g, '-');
      const outName = `${romStem}-${safeLabel}${romExt}`;
      downloadBytes(patched, outName);
      setPatchStatus(`Applied ${label} locally (${formatBytes(patched.length)}) -> downloaded ${outName}`);
    } catch (err) {
      setPatchError(err instanceof Error ? err.message : String(err));
    }
  };

  const handleCuratedPatch = async (patch: CuratedPatchInfo) => {
    setPatchError(null);
    setPatchStatus(`Fetching ${patch.name}...`);
    try {
      const ips = await fetchPatchBytes(patch.file, baseUrl);
      applyIpsBytes(ips, patch.name);
    } catch (err) {
      setPatchError(err instanceof Error ? err.message : String(err));
      setPatchStatus(null);
    }
  };

  const handleCustomIpsFile = async (file: File) => {
    const ips = new Uint8Array(await file.arrayBuffer());
    applyIpsBytes(ips, file.name);
  };

  const handleReplaceAsset = () => {
    setReplaceError(null);
    setReplaceResult(null);
    if (!wasm || !romBytes || !assetMapRaw) {
      setReplaceError('Load a ROM with an active asset map and swankit-wasm runtime first.');
      return;
    }
    const entryId = targetEntryId || entries[0]?.id;
    if (!entryId) {
      setReplaceError('Select a target asset entry to replace.');
      return;
    }
    if (!replacementFile) {
      setReplaceError('Choose a replacement file (raw binary, PNG, or WAV) first.');
      return;
    }
    try {
      const res = wasm.replace_asset_and_diff(
        romBytes,
        assetMapRaw,
        entryId,
        replacementFile.bytes,
      );
      setReplaceResult(res);
    } catch (err) {
      setReplaceError(err instanceof Error ? err.message : String(err));
    }
  };

  return (
    <div>
      {/* Curated & Custom IPS Patcher */}
      <div className="ws-card">
        <div className="ws-card-header">
          <h3 className="ws-card-title">IPS Patcher (Curated Wiki &amp; Custom .ips)</h3>
          <span className="ws-badge ws-badge--ok">100% Client-Side</span>
        </div>

        {curatedPatches.length > 0 ? (
          <div style={{ display: 'flex', flexDirection: 'column', gap: '0.5rem', marginBottom: '1rem' }}>
            {curatedPatches.map((p) => (
              <div
                key={p.file}
                className="ws-kv-item"
                style={{
                  display: 'flex',
                  justifyContent: 'space-between',
                  alignItems: 'center',
                  gap: '0.75rem',
                  flexWrap: 'wrap',
                }}
              >
                <div>
                  <div style={{ fontWeight: 700, fontSize: '0.9rem' }}>{p.name}</div>
                  {p.description && (
                    <div className="ws-muted" style={{ fontSize: '0.8rem' }}>
                      {p.description}
                    </div>
                  )}
                </div>
                <button
                  type="button"
                  className="ws-btn ws-btn--primary ws-btn--sm"
                  disabled={!romBytes || !wasm}
                  onClick={() => void handleCuratedPatch(p)}
                >
                  Apply &amp; Download Patched ROM
                </button>
              </div>
            ))}
          </div>
        ) : (
          <p className="ws-muted" style={{ fontSize: '0.86rem', marginBottom: '0.8rem' }}>
            No curated wiki IPS patches listed for the currently selected title. You can still apply
            any custom <code>.ips</code> patch below.
          </p>
        )}

        <div
          className={`ws-dropzone ${draggingIps ? 'ws-dropzone--active' : ''}`}
          onDragOver={(e) => {
            e.preventDefault();
            setDraggingIps(true);
          }}
          onDragLeave={() => setDraggingIps(false)}
          onDrop={(e) => {
            e.preventDefault();
            setDraggingIps(false);
            const f = e.dataTransfer.files?.[0];
            if (f) void handleCustomIpsFile(f);
          }}
          onClick={() => ipsInputRef.current?.click()}
        >
          <input
            ref={ipsInputRef}
            type="file"
            accept=".ips"
            style={{ display: 'none' }}
            onChange={(e) => {
              const f = e.target.files?.[0];
              if (f) void handleCustomIpsFile(f);
              e.target.value = '';
            }}
          />
          <div style={{ fontWeight: 600 }}>
            Drop a custom <code>.ips</code> patch here (or click to browse)
          </div>
          <div className="ws-muted" style={{ fontSize: '0.8rem', marginTop: '0.2rem' }}>
            Applies directly to the loaded ROM in WebAssembly and downloads the patched ROM.
          </div>
        </div>

        {patchStatus && (
          <div style={{ color: 'var(--ws-accent-emerald)', fontSize: '0.84rem', marginTop: '0.6rem' }}>
            {patchStatus}
          </div>
        )}
        {patchError && (
          <div style={{ color: 'var(--ws-accent-rose)', fontSize: '0.84rem', marginTop: '0.6rem' }}>
            {patchError}
          </div>
        )}
      </div>

      {/* Live Asset Replacer */}
      <div className="ws-card">
        <div className="ws-card-header">
          <h3 className="ws-card-title">Live Asset Swap &amp; IPS Diff Generator</h3>
          <span className="ws-muted" style={{ fontSize: '0.8rem' }}>
            Re-encodes / recompresses asset, repairs ROM checksum, and emits patched ROM + shareable .ips
          </span>
        </div>

        <div style={{ display: 'flex', gap: '0.75rem', flexWrap: 'wrap', alignItems: 'center', marginBottom: '0.8rem' }}>
          <select
            className="ws-select"
            style={{ minWidth: 280, flex: '1 1 280px' }}
            value={targetEntryId || entries[0]?.id || ''}
            onChange={(e) => {
              setTargetEntryId(e.target.value);
              setReplaceResult(null);
            }}
          >
            {entries.length === 0 ? (
              <option value="">-- Load a ROM with an asset map --</option>
            ) : (
              entries.map((e) => (
                <option key={e.id} value={e.id}>
                  {e.id} ({getEntryKind(e)} · {formatHex(getEntryOffset(e))} · {formatBytes(getEntrySize(e))})
                </option>
              ))
            )}
          </select>

          <input
            ref={replacementInputRef}
            type="file"
            style={{ display: 'none' }}
            onChange={async (e) => {
              const f = e.target.files?.[0];
              if (f) {
                const bytes = new Uint8Array(await f.arrayBuffer());
                setReplacementFile({ name: f.name, bytes });
                setReplaceResult(null);
              }
              e.target.value = '';
            }}
          />
          <button
            type="button"
            className="ws-btn ws-btn--sm"
            onClick={() => replacementInputRef.current?.click()}
          >
            {replacementFile
              ? `Payload: ${replacementFile.name} (${formatBytes(replacementFile.bytes.length)})`
              : 'Select Replacement File'}
          </button>

          <button
            type="button"
            className="ws-btn ws-btn--primary ws-btn--sm"
            disabled={!wasm || !romBytes || !assetMapRaw || !replacementFile}
            onClick={handleReplaceAsset}
          >
            Build Patched ROM &amp; IPS
          </button>
        </div>

        {replaceError && (
          <div style={{ color: 'var(--ws-accent-rose)', fontSize: '0.84rem', marginBottom: '0.6rem' }}>
            {replaceError}
          </div>
        )}

        {replaceResult && (
          <div
            className="ws-kv-item"
            style={{
              display: 'flex',
              justifyContent: 'space-between',
              alignItems: 'center',
              gap: '0.75rem',
              flexWrap: 'wrap',
            }}
          >
            <div style={{ fontSize: '0.85rem' }}>
              <strong style={{ color: 'var(--ws-accent-emerald)' }}>Asset replaced &amp; checksum updated.</strong>{' '}
              <span className="ws-mono ws-muted">
                IPS size: {formatBytes(toUint8Array(replaceResult.ips_patch).length)}
                {replaceResult.checksum_before !== undefined &&
                  replaceResult.checksum_after !== undefined &&
                  ` · Checksum ${formatHex(replaceResult.checksum_before, 4)} -> ${formatHex(replaceResult.checksum_after, 4)}`}
              </span>
            </div>
            <div style={{ display: 'flex', gap: '0.5rem', flexWrap: 'wrap' }}>
              <button
                type="button"
                className="ws-btn ws-btn--emerald ws-btn--sm"
                onClick={() =>
                  downloadBytes(
                    toUint8Array(replaceResult.patched_rom),
                    `${romStem}-mod${romExt}`,
                  )
                }
              >
                Download Patched ROM
              </button>
              <button
                type="button"
                className="ws-btn ws-btn--primary ws-btn--sm"
                onClick={() =>
                  downloadBytes(
                    toUint8Array(replaceResult.ips_patch),
                    `${romStem}-${targetEntryId || 'mod'}.ips`,
                  )
                }
              >
                Download .IPS Patch
              </button>
            </div>
          </div>
        )}
      </div>
    </div>
  );
}
