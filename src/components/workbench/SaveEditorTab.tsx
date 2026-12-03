import React, { useEffect, useMemo, useRef, useState } from 'react';
import { downloadBytes, formatBytes } from '../../lib/download';
import type {
  SaveDefSummary,
  SaveFieldDescriptor,
  SaveInspectResult,
} from '../../lib/swankitWasm';
import { useRomSession } from './RomSessionContext';

function fieldKey(f: SaveFieldDescriptor, idx: number): string {
  return f.key ?? f.name ?? f.id ?? `field_${idx}`;
}

export default function SaveEditorTab(): React.ReactElement {
  const {
    wasm,
    saveBytes,
    saveName,
    loadSaveFile,
    matchedTitle,
    activeSlug,
  } = useRomSession();

  const fileInputRef = useRef<HTMLInputElement | null>(null);
  const [saveDefs, setSaveDefs] = useState<SaveDefSummary[]>([]);
  const [selectedTitleId, setSelectedTitleId] = useState<string>('');
  const [inspectResult, setInspectResult] = useState<SaveInspectResult | null>(null);
  const [edits, setEdits] = useState<Record<string, unknown>>({});
  const [activeSlot, setActiveSlot] = useState<number>(0);
  const [error, setError] = useState<string | null>(null);
  const [status, setStatus] = useState<string | null>(null);

  // Load bundled save definitions from WASM (193 retail titles)
  useEffect(() => {
    if (!wasm) return;
    try {
      const defs = wasm.list_save_defs();
      setSaveDefs(Array.isArray(defs) ? defs : []);
    } catch (err) {
      setError(err instanceof Error ? err.message : String(err));
    }
  }, [wasm]);

  // Pre-select title if a ROM is loaded with a matching save def
  useEffect(() => {
    if (selectedTitleId || saveDefs.length === 0) return;
    const candidate = matchedTitle?.save_def_id ?? activeSlug;
    if (!candidate) return;
    const found = saveDefs.find(
      (d) =>
        d.id === candidate ||
        d.id.toLowerCase() === candidate.toLowerCase(),
    );
    if (found) {
      setSelectedTitleId(found.id);
    }
  }, [activeSlug, matchedTitle, saveDefs, selectedTitleId]);

  // Inspect save whenever saveBytes or selectedTitleId changes
  useEffect(() => {
    setError(null);
    setStatus(null);
    setEdits({});
    setActiveSlot(0);

    if (!saveBytes || !wasm) {
      setInspectResult(null);
      return;
    }

    try {
      const res = wasm.inspect_save(saveBytes, selectedTitleId || undefined);
      setInspectResult(res);
      if (!selectedTitleId && res.title_id) {
        setSelectedTitleId(res.title_id);
      }
    } catch (err) {
      setInspectResult(null);
      setError(err instanceof Error ? err.message : String(err));
    }
  }, [saveBytes, selectedTitleId, wasm]);

  const slots = useMemo(() => {
    const fields = inspectResult?.fields ?? [];
    const slotSet = new Set<number>();
    for (const f of fields) {
      if (typeof f.slot === 'number') slotSet.add(f.slot);
    }
    return Array.from(slotSet).sort((a, b) => a - b);
  }, [inspectResult]);

  const visibleFields = useMemo(() => {
    const fields = inspectResult?.fields ?? [];
    if (slots.length <= 1) return fields;
    return fields.filter((f) => f.slot === undefined || f.slot === activeSlot);
  }, [activeSlot, inspectResult, slots]);

  const checksumSummary = useMemo(() => {
    if (!inspectResult) return null;
    if (inspectResult.checksums && inspectResult.checksums.length > 0) {
      const allValid = inspectResult.checksums.every((c) => c.valid);
      const validCount = inspectResult.checksums.filter((c) => c.valid).length;
      return {
        ok: allValid && inspectResult.mirrors_valid !== false,
        text: `${validCount}/${inspectResult.checksums.length} checksums valid${
          inspectResult.mirrors_valid === false ? ' · mirror mismatch' : ''
        }`,
      };
    }
    if (typeof inspectResult.valid === 'boolean') {
      return {
        ok: inspectResult.valid,
        text: inspectResult.valid ? 'Checksums & Mirrors Valid' : 'Checksum / Mirror Needs Repair',
      };
    }
    return null;
  }, [inspectResult]);

  const setFieldValue = (key: string, value: unknown) => {
    setEdits((prev) => ({ ...prev, [key]: value }));
  };

  const handleDownloadRepaired = () => {
    if (!wasm || !saveBytes) return;
    const titleId = selectedTitleId || inspectResult?.title_id;
    if (!titleId) {
      setError('Please select a save definition before exporting.');
      return;
    }
    setError(null);
    try {
      const updated = wasm.edit_save(saveBytes, titleId, JSON.stringify(edits));
      const outName = saveName
        ? saveName.replace(/(\.[^.]+)$/, '.edited$1')
        : `${titleId}.sram`;
      downloadBytes(updated, outName);
      setStatus(
        `Applied ${Object.keys(edits).length} edit(s), recalculated checksums & mirrors -> downloaded ${outName}`,
      );
    } catch (err) {
      setError(err instanceof Error ? err.message : String(err));
    }
  };

  return (
    <div>
      <div className="ws-card">
        <div className="ws-card-header">
          <div>
            <h3 className="ws-card-title">
              Interactive Save Editor ({saveDefs.length || 193} Titles)
            </h3>
            <div className="ws-muted" style={{ fontSize: '0.8rem' }}>
              Works standalone without a ROM, or pre-selects the game when a ROM is loaded.
            </div>
          </div>

          <div style={{ display: 'flex', gap: '0.5rem', alignItems: 'center', flexWrap: 'wrap' }}>
            {checksumSummary && (
              <span
                className={`ws-badge ${checksumSummary.ok ? 'ws-badge--ok' : 'ws-badge--warn'}`}
              >
                {checksumSummary.text}
              </span>
            )}
            <input
              ref={fileInputRef}
              type="file"
              accept=".sram,.eeprom,.ieep,.sav,.eep,.ram"
              style={{ display: 'none' }}
              onChange={(e) => {
                const f = e.target.files?.[0];
                if (f) void loadSaveFile(f);
                e.target.value = '';
              }}
            />
            <button
              type="button"
              className="ws-btn ws-btn--sm"
              onClick={() => fileInputRef.current?.click()}
            >
              {saveName ? 'Replace Save File' : 'Choose Save File'}
            </button>
            <button
              type="button"
              className="ws-btn ws-btn--emerald ws-btn--sm"
              disabled={!wasm || !saveBytes || (!selectedTitleId && !inspectResult?.title_id)}
              onClick={handleDownloadRepaired}
            >
              Download Repaired Save
            </button>
          </div>
        </div>

        <div
          style={{
            display: 'flex',
            gap: '0.75rem',
            alignItems: 'center',
            flexWrap: 'wrap',
            marginBottom: '0.75rem',
          }}
        >
          <label style={{ fontSize: '0.84rem', fontWeight: 600 }}>
            Save Definition:
          </label>
          <select
            className="ws-select"
            value={selectedTitleId}
            onChange={(e) => setSelectedTitleId(e.target.value)}
            style={{ minWidth: 280 }}
          >
            <option value="">-- Auto-detect from save file --</option>
            {saveDefs.map((d) => (
              <option key={d.id} value={d.id}>
                {d.title} ({d.id}
                {d.save_type ? ` · ${d.save_type}` : ''})
              </option>
            ))}
          </select>

          {saveName && saveBytes && (
            <span className="ws-muted ws-mono" style={{ fontSize: '0.8rem' }}>
              {saveName} ({formatBytes(saveBytes.length)})
            </span>
          )}
        </div>

        {status && (
          <div style={{ color: 'var(--ws-accent-emerald)', fontSize: '0.84rem', marginBottom: '0.6rem' }}>
            {status}
          </div>
        )}
        {error && (
          <div style={{ color: 'var(--ws-accent-rose)', fontSize: '0.84rem', marginBottom: '0.6rem' }}>
            {error}
          </div>
        )}

        {slots.length > 1 && (
          <div style={{ display: 'flex', gap: '0.35rem', marginBottom: '0.8rem', flexWrap: 'wrap' }}>
            {slots.map((slot) => (
              <button
                key={slot}
                type="button"
                className={`ws-btn ws-btn--sm ${activeSlot === slot ? 'ws-btn--primary' : ''}`}
                onClick={() => setActiveSlot(slot)}
              >
                Slot {slot + 1}
              </button>
            ))}
          </div>
        )}

        {!saveBytes ? (
          <div className="ws-muted" style={{ fontSize: '0.88rem' }}>
            Drop a <code>.sram</code>, <code>.eeprom</code>, or <code>.ieep</code> file to inspect
            typed fields, repair broken checksums/copy-group mirrors, and export a ready-to-play save.
          </div>
        ) : visibleFields.length === 0 ? (
          <div className="ws-muted" style={{ fontSize: '0.88rem' }}>
            {wasm
              ? 'No editable fields returned for this save/title combination. Try choosing a specific save definition above.'
              : 'Waiting for swankit-wasm module to inspect save fields.'}
          </div>
        ) : (
          <div
            style={{
              display: 'grid',
              gridTemplateColumns: 'repeat(auto-fill, minmax(280px, 1fr))',
              gap: '0.75rem',
            }}
          >
            {visibleFields.map((field, idx) => {
              const key = fieldKey(field, idx);
              const currentValue = key in edits ? edits[key] : field.value;
              const fType = field.type.toLowerCase();

              return (
                <div key={key} className="ws-kv-item">
                  <div
                    style={{
                      display: 'flex',
                      justifyContent: 'space-between',
                      gap: '0.4rem',
                      marginBottom: '0.35rem',
                    }}
                  >
                    <label
                      htmlFor={`save-field-${key}`}
                      style={{ fontWeight: 600, fontSize: '0.84rem' }}
                    >
                      {field.label ?? field.name ?? key}
                    </label>
                    <span className="ws-muted ws-mono" style={{ fontSize: '0.72rem' }}>
                      {field.type}
                    </span>
                  </div>

                  {field.options && field.options.length > 0 ? (
                    <select
                      id={`save-field-${key}`}
                      className="ws-select"
                      style={{ width: '100%' }}
                      disabled={field.readonly}
                      value={String(currentValue ?? '')}
                      onChange={(e) => {
                        const raw = e.target.value;
                        const match = field.options?.find((o) => String(o.value) === raw);
                        setFieldValue(key, match ? match.value : raw);
                      }}
                    >
                      {field.options.map((opt) => (
                        <option key={String(opt.value)} value={String(opt.value)}>
                          {opt.label}
                        </option>
                      ))}
                    </select>
                  ) : fType === 'bitflags' || fType === 'flags' ? (
                    <div style={{ display: 'flex', flexDirection: 'column', gap: '0.25rem' }}>
                      {(field.flags ?? []).map((flag) => {
                        const mask = flag.mask ?? (1 << flag.bit);
                        const numVal = Number(currentValue ?? 0);
                        const checked = (numVal & mask) !== 0;
                        return (
                          <label
                            key={flag.label}
                            style={{ display: 'flex', alignItems: 'center', gap: '0.4rem', fontSize: '0.82rem' }}
                          >
                            <input
                              type="checkbox"
                              disabled={field.readonly}
                              checked={checked}
                              onChange={(e) => {
                                const next = e.target.checked ? numVal | mask : numVal & ~mask;
                                setFieldValue(key, next);
                              }}
                            />
                            {flag.label}
                          </label>
                        );
                      })}
                    </div>
                  ) : fType === 'bool' || fType === 'boolean' ? (
                    <label style={{ display: 'flex', alignItems: 'center', gap: '0.45rem', fontSize: '0.84rem' }}>
                      <input
                        id={`save-field-${key}`}
                        type="checkbox"
                        disabled={field.readonly}
                        checked={Boolean(currentValue)}
                        onChange={(e) => setFieldValue(key, e.target.checked)}
                      />
                      {Boolean(currentValue) ? 'Enabled' : 'Disabled'}
                    </label>
                  ) : fType === 'string' || fType === 'text' ? (
                    <input
                      id={`save-field-${key}`}
                      type="text"
                      className="ws-input"
                      style={{ width: '100%' }}
                      disabled={field.readonly}
                      maxLength={field.max_length}
                      value={String(currentValue ?? '')}
                      onChange={(e) => setFieldValue(key, e.target.value)}
                    />
                  ) : (
                    <div style={{ display: 'flex', flexDirection: 'column', gap: '0.3rem' }}>
                      <input
                        id={`save-field-${key}`}
                        type="number"
                        className="ws-input"
                        style={{ width: '100%' }}
                        disabled={field.readonly}
                        min={field.min}
                        max={field.max}
                        value={Number(currentValue ?? 0)}
                        onChange={(e) => setFieldValue(key, Number(e.target.value))}
                      />
                      {typeof field.min === 'number' &&
                        typeof field.max === 'number' &&
                        field.max - field.min <= 10000 && (
                          <input
                            type="range"
                            disabled={field.readonly}
                            min={field.min}
                            max={field.max}
                            value={Number(currentValue ?? 0)}
                            onChange={(e) => setFieldValue(key, Number(e.target.value))}
                          />
                        )}
                    </div>
                  )}

                  {field.description && (
                    <div className="ws-muted" style={{ fontSize: '0.74rem', marginTop: '0.3rem' }}>
                      {field.description}
                    </div>
                  )}
                </div>
              );
            })}
          </div>
        )}
      </div>
    </div>
  );
}
