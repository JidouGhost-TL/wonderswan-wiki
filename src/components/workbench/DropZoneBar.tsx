import React, { useRef, useState } from 'react';
import { formatBytes } from '../../lib/download';
import { useRomSession } from './RomSessionContext';

const SAVE_EXT_RE = /\.(sram|eeprom|ieep|sav|eep|ram)$/i;
const ROM_EXT_RE = /\.(ws|wsc|pc2)$/i;

export default function DropZoneBar(): React.ReactElement {
  const {
    romName,
    romBytes,
    saveName,
    saveBytes,
    loadRomFile,
    loadSaveFile,
    clearRom,
    clearSave,
    matchedTitle,
    statusMessage,
    errorMessage,
    wasmLoading,
    wasmError,
  } = useRomSession();

  const romInputRef = useRef<HTMLInputElement | null>(null);
  const saveInputRef = useRef<HTMLInputElement | null>(null);
  const [dragging, setDragging] = useState(false);

  const handleFiles = async (files: FileList | null) => {
    if (!files || files.length === 0) return;
    for (const file of Array.from(files)) {
      if (SAVE_EXT_RE.test(file.name)) {
        await loadSaveFile(file, !romBytes);
      } else if (ROM_EXT_RE.test(file.name)) {
        await loadRomFile(file);
      } else if (file.size <= 0x20000) {
        await loadSaveFile(file, !romBytes);
      } else {
        await loadRomFile(file);
      }
    }
  };

  return (
    <div className="ws-card">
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
          void handleFiles(e.dataTransfer.files);
        }}
      >
        <div
          style={{
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'space-between',
            gap: '1rem',
            flexWrap: 'wrap',
          }}
        >
          <div>
            <div style={{ fontWeight: 700, fontSize: '0.96rem' }}>
              Drop a WonderSwan ROM (<code>.ws</code> / <code>.wsc</code> / <code>.pc2</code>) or Save (<code>.sram</code> / <code>.eeprom</code> / <code>.ieep</code>)
            </div>
            <div className="ws-muted" style={{ fontSize: '0.82rem', marginTop: '0.2rem' }}>
              One drop powers all 5 tabs. 100% local in-browser via WebAssembly — your ROMs and saves never leave your device (only static title asset maps are fetched; Mod Projects are stored locally in browser IndexedDB).
            </div>
          </div>

          <div style={{ display: 'flex', gap: '0.5rem', flexWrap: 'wrap' }}>
            <input
              ref={romInputRef}
              type="file"
              accept=".ws,.wsc,.pc2"
              style={{ display: 'none' }}
              onChange={(e) => {
                const f = e.target.files?.[0];
                if (f) void loadRomFile(f);
                e.target.value = '';
              }}
            />
            <button
              type="button"
              className="ws-btn ws-btn--primary ws-btn--sm"
              onClick={() => romInputRef.current?.click()}
            >
              Load ROM
            </button>

            <input
              ref={saveInputRef}
              type="file"
              accept=".sram,.eeprom,.ieep,.sav,.eep,.ram"
              style={{ display: 'none' }}
              onChange={(e) => {
                const f = e.target.files?.[0];
                if (f) void loadSaveFile(f, true);
                e.target.value = '';
              }}
            />
            <button
              type="button"
              className="ws-btn ws-btn--sm"
              onClick={() => saveInputRef.current?.click()}
            >
              Load Save
            </button>
          </div>
        </div>

        {(romName || saveName) && (
          <div style={{ display: 'flex', gap: '0.6rem', flexWrap: 'wrap', marginTop: '0.75rem' }}>
            {romName && romBytes && (
              <span className="ws-badge ws-badge--info">
                ROM: {romName} ({formatBytes(romBytes.length)})
                {matchedTitle ? ` · ${matchedTitle.title}` : ''}
                <button
                  type="button"
                  onClick={(e) => {
                    e.stopPropagation();
                    clearRom();
                  }}
                  style={{
                    background: 'none',
                    border: 'none',
                    color: 'inherit',
                    cursor: 'pointer',
                    marginLeft: 4,
                    padding: 0,
                    fontWeight: 700,
                  }}
                  title="Clear loaded ROM"
                >
                  ×
                </button>
              </span>
            )}
            {saveName && saveBytes && (
              <span className="ws-badge ws-badge--ok">
                Save: {saveName} ({formatBytes(saveBytes.length)})
                <button
                  type="button"
                  onClick={(e) => {
                    e.stopPropagation();
                    clearSave();
                  }}
                  style={{
                    background: 'none',
                    border: 'none',
                    color: 'inherit',
                    cursor: 'pointer',
                    marginLeft: 4,
                    padding: 0,
                    fontWeight: 700,
                  }}
                  title="Clear loaded save"
                >
                  ×
                </button>
              </span>
            )}
          </div>
        )}
      </div>

      {wasmLoading && (
        <div className="ws-muted" style={{ fontSize: '0.8rem', marginTop: '0.55rem' }}>
          Initializing swankit-wasm runtime...
        </div>
      )}
      {wasmError && (
        <div
          style={{
            marginTop: '0.65rem',
            padding: '0.6rem 0.8rem',
            borderRadius: 7,
            border: '1px solid rgba(245, 158, 11, 0.45)',
            background: 'rgba(245, 158, 11, 0.1)',
            fontSize: '0.82rem',
          }}
        >
          <strong>WASM module not yet installed:</strong> {wasmError}
        </div>
      )}
      {statusMessage && (
        <div style={{ marginTop: '0.55rem', fontSize: '0.83rem', color: 'var(--ws-accent-emerald)' }}>
          {statusMessage}
        </div>
      )}
      {errorMessage && (
        <div style={{ marginTop: '0.55rem', fontSize: '0.83rem', color: 'var(--ws-accent-rose)' }}>
          {errorMessage}
        </div>
      )}
    </div>
  );
}
