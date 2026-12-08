import React, { useEffect, useMemo, useRef, useState } from 'react';
import { downloadBytes, formatBytes, formatHex } from '../../lib/download';
import type {
  SaveDefSummary,
  SaveFieldDescriptor,
  SaveFieldOption,
  SaveInspectResult,
} from '../../lib/swankitWasm';
import { useRomSession } from './RomSessionContext';

function isBlankSaveBytes(bytes: Uint8Array | null): boolean {
  if (!bytes || bytes.length === 0) return false;
  const first = bytes[0];
  if (first !== 0x00 && first !== 0xff) return false;
  for (let i = 1; i < bytes.length; i++) {
    if (bytes[i] !== first) return false;
  }
  return true;
}

function getConstraintRange(field: SaveFieldDescriptor): { min?: number; max?: number } {
  const c = field.constraint;
  let min = field.min;
  let max = field.max;
  if (c && c.kind === 'unsigned-range') {
    const cMin = typeof c.minimum === 'number' ? c.minimum : typeof c.min === 'number' ? c.min : undefined;
    const cMax = typeof c.maximum === 'number' ? c.maximum : typeof c.max === 'number' ? c.max : undefined;
    if (min === undefined && cMin !== undefined) min = cMin;
    if (max === undefined && cMax !== undefined) max = cMax;
  }
  return { min, max };
}

function getEnumOptions(field: SaveFieldDescriptor): SaveFieldOption[] | null {
  if (field.options && field.options.length > 0) {
    return field.options;
  }
  const c = field.constraint;
  if (c && c.kind === 'enum' && Array.isArray(c.values) && c.values.length > 0) {
    const labels =
      c.labels && typeof c.labels === 'object' ? (c.labels as Record<string, string>) : undefined;
    return c.values.map((item) => {
      if (item !== null && typeof item === 'object' && 'value' in item) {
        const val = (item as { value: number | string; label?: string }).value;
        const lbl = (item as { value: number | string; label?: string }).label;
        return { value: val, label: lbl ?? String(val) };
      }
      const val = item as number | string;
      const customLabel = labels?.[String(val)];
      if (customLabel) {
        return { value: val, label: `${customLabel} (${val})` };
      }
      if (typeof val === 'number') {
        const hex = `0x${val.toString(16).toUpperCase()}`;
        return { value: val, label: val >= 10 ? `${val} (${hex})` : String(val) };
      }
      return { value: val, label: String(val) };
    });
  }
  return null;
}

function decodePackedBcdHint(val: unknown, byteOrder?: string): string | null {
  if (!Array.isArray(val) || val.length === 0) return null;
  const isLittle = (byteOrder ?? 'little').toLowerCase() !== 'big';
  const ordered = isLittle ? [...val].reverse() : val;
  let digits = '';
  for (const rawByte of ordered) {
    const b = Number(rawByte) & 0xff;
    const hi = (b >> 4) & 0x0f;
    const lo = b & 0x0f;
    if (hi > 9 || lo > 9) {
      return 'invalid BCD nibble (>9)';
    }
    digits += `${hi}${lo}`;
  }
  const num = Number(digits);
  return Number.isSafeInteger(num) ? `= ${num.toLocaleString()}` : `= ${digits.replace(/^0+(?=\d)/, '')}`;
}

function getFieldIndex(f: SaveFieldDescriptor, idx: number): number {
  return typeof f.index === 'number' ? f.index : idx;
}

function fieldKey(f: SaveFieldDescriptor, idx: number): string {
  return String(getFieldIndex(f, idx));
}

function isBytesField(field: SaveFieldDescriptor, currentValue: unknown): boolean {
  const kind = (field.kind ?? '').toLowerCase();
  const fType = (field.type ?? '').toLowerCase();
  const enc = (field.encoding ?? '').toLowerCase();
  if (kind === 'bytes' || fType === 'bytes' || enc === 'bytes') {
    return true;
  }
  if (Array.isArray(currentValue) || Array.isArray(field.value)) {
    return true;
  }
  return false;
}

function bytesToHex(val: unknown): string {
  if (Array.isArray(val)) {
    return val
      .map((b) => (Number(b) & 0xff).toString(16).toUpperCase().padStart(2, '0'))
      .join(' ');
  }
  if (typeof val === 'string') {
    return val.trim();
  }
  return '';
}

function parseHexBytes(
  raw: string,
  expectedSize?: number,
): { ok: true; bytes: number[] } | { ok: false; error: string } {
  const trimmed = raw.trim();
  if (!trimmed) {
    if (typeof expectedSize === 'number' && expectedSize > 0) {
      return { ok: false, error: `Expected ${expectedSize} byte(s) of hex` };
    }
    return { ok: true, bytes: [] };
  }

  const cleaned = trimmed.replace(/0x/gi, '').replace(/[\s,_-]+/g, '');
  if (!/^[0-9a-fA-F]+$/.test(cleaned)) {
    return { ok: false, error: 'Only hexadecimal digits (0-9, A-F) and spaces are allowed' };
  }
  if (cleaned.length % 2 !== 0) {
    return { ok: false, error: 'Incomplete byte: enter pairs of hex digits (e.g. 01 02 FF)' };
  }

  const bytes: number[] = [];
  for (let i = 0; i < cleaned.length; i += 2) {
    bytes.push(Number.parseInt(cleaned.slice(i, i + 2), 16));
  }

  if (typeof expectedSize === 'number' && expectedSize > 0 && bytes.length !== expectedSize) {
    return {
      ok: false,
      error: `Expected exactly ${expectedSize} byte${expectedSize === 1 ? '' : 's'}, got ${bytes.length}`,
    };
  }

  return { ok: true, bytes };
}

interface NormalizedCheck {
  name: string;
  ok: boolean;
}

function extractNormalizedChecks(res: SaveInspectResult): NormalizedCheck[] {
  const out: NormalizedCheck[] = [];
  if (Array.isArray(res.checks)) {
    res.checks.forEach((c, idx) => {
      const ok = typeof c.ok === 'boolean' ? c.ok : Boolean(c.valid);
      out.push({ name: c.name ?? `check_${idx}`, ok });
    });
    return out;
  }
  if (res.checks && typeof res.checks === 'object') {
    for (const [k, v] of Object.entries(res.checks)) {
      if (typeof v === 'boolean') {
        out.push({ name: k, ok: v });
      }
    }
    return out;
  }
  if (Array.isArray(res.checksums)) {
    res.checksums.forEach((c, idx) => {
      const ok = typeof c.ok === 'boolean' ? c.ok : Boolean(c.valid);
      out.push({ name: c.name ?? `checksum_${idx}`, ok });
    });
  }
  return out;
}

export default function SaveEditorTab(): React.ReactElement {
  const {
    wasm,
    saveBytes,
    saveName,
    loadSaveFile,
    replaceSaveBytes,
    matchedTitle,
    activeSlug,
  } = useRomSession();

  const fileInputRef = useRef<HTMLInputElement | null>(null);
  const prevSaveBytesRef = useRef<Uint8Array | null>(saveBytes);
  const inPlaceUpdateRef = useRef<boolean>(false);

  const [saveDefs, setSaveDefs] = useState<SaveDefSummary[]>([]);
  const [selectedTitleId, setSelectedTitleId] = useState<string>('');
  const [inspectResult, setInspectResult] = useState<SaveInspectResult | null>(null);
  const [edits, setEdits] = useState<Record<string, unknown>>({});
  const [byteDrafts, setByteDrafts] = useState<Record<string, string>>({});
  const [byteErrors, setByteErrors] = useState<Record<string, string>>({});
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

  // Reset selectedTitleId whenever a new save file is dropped/replaced
  useEffect(() => {
    if (prevSaveBytesRef.current !== saveBytes) {
      prevSaveBytesRef.current = saveBytes;
      setSelectedTitleId('');
      setEdits({});
      setByteDrafts({});
      setByteErrors({});
      setActiveSlot(0);
      setStatus(null);
      setError(null);
    }
  }, [saveBytes]);

  // Pre-select title from loaded ROM only when no save is loaded yet
  useEffect(() => {
    if (saveBytes || selectedTitleId || saveDefs.length === 0) return;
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
  }, [activeSlug, matchedTitle, saveBytes, saveDefs, selectedTitleId]);

  // Inspect save whenever saveBytes or selectedTitleId changes
  useEffect(() => {
    if (inPlaceUpdateRef.current) {
      inPlaceUpdateRef.current = false;
      return;
    }
    setError(null);
    setStatus(null);
    setEdits({});
    setByteDrafts({});
    setByteErrors({});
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
      // If auto-detect failed and a ROM with a matching save def is loaded, try that definition once
      if (!selectedTitleId) {
        const candidate = matchedTitle?.save_def_id ?? activeSlug;
        const fallbackDef = candidate
          ? saveDefs.find(
              (d) =>
                d.id === candidate ||
                d.id.toLowerCase() === candidate.toLowerCase(),
            )
          : undefined;
        if (fallbackDef) {
          try {
            const fallbackRes = wasm.inspect_save(saveBytes, fallbackDef.id);
            setInspectResult(fallbackRes);
            setSelectedTitleId(fallbackDef.id);
            return;
          } catch {
            // Fall through to original auto-detect error
          }
        }
      }
      setInspectResult(null);
      setError(err instanceof Error ? err.message : String(err));
    }
  }, [activeSlug, matchedTitle, saveBytes, saveDefs, selectedTitleId, wasm]);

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
    const checks = extractNormalizedChecks(inspectResult);
    const hasChecks = checks.length > 0;
    const repairSupported =
      inspectResult.repair_supported === true ||
      (hasChecks && inspectResult.repair_supported !== false);
    const blank = isBlankSaveBytes(saveBytes);

    if (!hasChecks) {
      if (blank && (inspectResult.valid === false || inspectResult.checks_ok === false)) {
        return {
          tone: 'warn' as const,
          hasChecks: false,
          repairSupported,
          text: 'Blank / Uninitialized Save',
        };
      }
      if (inspectResult.checks_ok === false) {
        return {
          tone: 'err' as const,
          hasChecks: false,
          repairSupported,
          text: 'Checksum / Mirror Mismatch',
        };
      }
      if (inspectResult.valid === false) {
        return {
          tone: 'warn' as const,
          hasChecks: false,
          repairSupported,
          text: 'Unrecognized Save Structure',
        };
      }
      return {
        tone: 'info' as const,
        hasChecks: false,
        repairSupported,
        text: 'No Checksum (Marker / Structure Only)',
      };
    }

    const passedCount = checks.filter((c) => c.ok).length;
    const allOk =
      passedCount === checks.length &&
      inspectResult.checks_ok !== false &&
      inspectResult.mirrors_valid !== false &&
      inspectResult.valid !== false;

    if (allOk) {
      return {
        tone: 'ok' as const,
        hasChecks: true,
        repairSupported,
        text: `${passedCount}/${checks.length} Checksums & Mirrors Valid`,
      };
    }

    if (blank) {
      return {
        tone: 'warn' as const,
        hasChecks: true,
        repairSupported,
        text: `Blank / Uninitialized Save (${passedCount}/${checks.length} valid)`,
      };
    }

    return {
      tone: 'err' as const,
      hasChecks: true,
      repairSupported,
      text: `Checksum / Mirror Mismatch (${passedCount}/${checks.length} valid)`,
    };
  }, [inspectResult, saveBytes]);

  const hasByteErrors = Object.keys(byteErrors).length > 0;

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
    if (hasByteErrors) {
      setError('Fix invalid hex byte field(s) before exporting.');
      return;
    }
    setError(null);
    try {
      const allFields = inspectResult?.fields ?? [];
      const editPayload = Object.entries(edits).map(([idxStr, value]) => {
        const index = Number.parseInt(idxStr, 10);
        const matched = allFields.find((f, i) => getFieldIndex(f, i) === index);
        return {
          index,
          ...(matched?.name ? { name: matched.name } : {}),
          value,
        };
      });

      const updated = wasm.edit_save(saveBytes, titleId, JSON.stringify(editPayload));
      const outName = saveName
        ? saveName.replace(/(\.[^.]+)$/, '.edited$1')
        : `${titleId}.sram`;
      downloadBytes(updated, outName);

      // Update saveBytes in-place and re-inspect immediately so badge & CopyGroup mirrors refresh
      prevSaveBytesRef.current = updated;
      inPlaceUpdateRef.current = true;
      replaceSaveBytes(updated);
      try {
        const refreshed = wasm.inspect_save(updated, titleId);
        setInspectResult(refreshed);
      } catch {
        // Keep previous inspectResult if re-inspection fails
      }
      setEdits({});
      setByteDrafts({});
      setByteErrors({});

      const editCount = editPayload.length;
      if (checksumSummary?.repairSupported) {
        setStatus(
          `Applied ${editCount} edit(s), recalculated checksums & mirrors -> downloaded ${outName}`,
        );
      } else {
        setStatus(
          `Applied ${editCount} edit(s) (no checksum/mirror repair for this format) -> downloaded ${outName}`,
        );
      }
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
                className={`ws-badge ${
                  checksumSummary.tone === 'ok'
                    ? 'ws-badge--ok'
                    : checksumSummary.tone === 'err'
                      ? 'ws-badge--err'
                      : checksumSummary.tone === 'warn'
                        ? 'ws-badge--warn'
                        : 'ws-badge--info'
                }`}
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
              disabled={
                !wasm ||
                !saveBytes ||
                hasByteErrors ||
                (!selectedTitleId && !inspectResult?.title_id)
              }
              onClick={handleDownloadRepaired}
            >
              {checksumSummary?.repairSupported
                ? 'Download Repaired Save'
                : 'Download Edited Save'}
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
            aria-label="Save Definition"
            value={selectedTitleId}
            onChange={(e) => setSelectedTitleId(e.target.value)}
            style={{ minWidth: 260, maxWidth: '100%' }}
          >
            <option value="">-- Auto-detect from save file --</option>
            {saveDefs.map((d) => {
              const mediaLabel = d.save_type ?? d.media;
              return (
                <option key={d.id} value={d.id}>
                  {d.title} ({d.id}
                  {mediaLabel ? ` · ${mediaLabel}` : ''}
                  {typeof d.size === 'number' && d.size > 0 ? ` · ${formatBytes(d.size)}` : ''})
                </option>
              );
            })}
          </select>

          {saveName && saveBytes && (
            <span className="ws-muted ws-mono" style={{ fontSize: '0.8rem' }}>
              {saveName} ({formatBytes(saveBytes.length)})
            </span>
          )}
        </div>

        {status && (
          <div
            role="status"
            style={{ color: 'var(--ws-accent-emerald)', fontSize: '0.84rem', marginBottom: '0.6rem' }}
          >
            {status}
          </div>
        )}
        {error && (
          <div
            role="alert"
            style={{ color: 'var(--ws-accent-rose)', fontSize: '0.84rem', marginBottom: '0.6rem' }}
          >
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
            Drop a <code>.sram</code>, <code>.eeprom</code>, <code>.ieep</code>, <code>.sav</code>,
            or <code>.eep</code> file to inspect typed fields, check or repair checksums/copy-group
            mirrors, and export a ready-to-play save.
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
              const isUnavailable = field.value === null && !(key in edits);
              const currentValue = key in edits ? edits[key] : field.value;
              const bytesField = isBytesField(field, currentValue);
              const fType = (field.type ?? field.encoding ?? (bytesField ? 'bytes' : 'number')).toLowerCase();
              const description = field.description ?? field.meaning;
              const hexValue = key in byteDrafts ? byteDrafts[key] : bytesToHex(currentValue);
              const hexError = byteErrors[key];
              const numericVal = Number.isFinite(Number(currentValue)) ? Number(currentValue) : 0;
              const enumOptions = getEnumOptions(field);
              const { min: effectiveMin, max: effectiveMax } = getConstraintRange(field);
              const packedBcdConstraint =
                field.constraint?.kind === 'packed-bcd' ? field.constraint : null;
              const bcdDecodedHint = packedBcdConstraint
                ? decodePackedBcdHint(
                    currentValue,
                    typeof packedBcdConstraint.byte_order === 'string'
                      ? packedBcdConstraint.byte_order
                      : undefined,
                  )
                : null;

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
                      {field.label ?? field.name ?? `field_${key}`}
                    </label>
                    <span className="ws-muted ws-mono" style={{ fontSize: '0.72rem' }}>
                      {bytesField ? 'bytes' : fType}
                      {typeof field.size === 'number' && field.size > 0 ? ` · ${field.size}B` : ''}
                      {typeof field.offset === 'number' ? ` @ ${formatHex(field.offset, 4)}` : ''}
                    </span>
                  </div>

                  {isUnavailable ? (
                    <input
                      id={`save-field-${key}`}
                      type="text"
                      className="ws-input"
                      style={{ width: '100%', opacity: 0.7 }}
                      disabled
                      value="Unavailable (not present in this save)"
                    />
                  ) : enumOptions && enumOptions.length > 0 ? (() => {
                    const currentStr = String(currentValue ?? '');
                    const hasCurrent = enumOptions.some((o) => String(o.value) === currentStr);
                    return (
                      <select
                        id={`save-field-${key}`}
                        className="ws-select"
                        style={{ width: '100%' }}
                        disabled={field.readonly}
                        value={currentStr}
                        onChange={(e) => {
                          const raw = e.target.value;
                          const match = enumOptions.find((o) => String(o.value) === raw);
                          setFieldValue(key, match ? match.value : raw);
                        }}
                      >
                        {!hasCurrent && currentValue !== undefined && currentValue !== null && (
                          <option value={currentStr}>
                            {currentStr} (current — outside enum)
                          </option>
                        )}
                        {enumOptions.map((opt) => (
                          <option key={String(opt.value)} value={String(opt.value)}>
                            {opt.label}
                          </option>
                        ))}
                      </select>
                    );
                  })() : bytesField ? (
                    <div style={{ display: 'flex', flexDirection: 'column', gap: '0.25rem' }}>
                      <input
                        id={`save-field-${key}`}
                        type="text"
                        className="ws-input ws-mono"
                        style={{ width: '100%', fontSize: '0.8rem' }}
                        disabled={field.readonly}
                        placeholder="00 01 FF ..."
                        aria-invalid={Boolean(hexError)}
                        value={hexValue}
                        onChange={(e) => {
                          const nextRaw = e.target.value;
                          setByteDrafts((prev) => ({ ...prev, [key]: nextRaw }));
                          const parsed = parseHexBytes(nextRaw, field.size);
                          if (parsed.ok) {
                            setByteErrors((prev) => {
                              if (!(key in prev)) return prev;
                              const copy = { ...prev };
                              delete copy[key];
                              return copy;
                            });
                            setFieldValue(key, parsed.bytes);
                          } else {
                            setByteErrors((prev) => ({ ...prev, [key]: parsed.error }));
                          }
                        }}
                      />
                      {packedBcdConstraint && (
                        <div className="ws-muted ws-mono" style={{ fontSize: '0.72rem' }}>
                          Packed BCD
                          {typeof packedBcdConstraint.digits === 'number'
                            ? ` (${packedBcdConstraint.digits} digits`
                            : ' ('}
                          {typeof packedBcdConstraint.byte_order === 'string'
                            ? `${typeof packedBcdConstraint.digits === 'number' ? ', ' : ''}${packedBcdConstraint.byte_order}-endian`
                            : ''}
                          )
                          {typeof packedBcdConstraint.minimum === 'number' &&
                          typeof packedBcdConstraint.maximum === 'number'
                            ? ` · ${packedBcdConstraint.minimum.toLocaleString()}..${packedBcdConstraint.maximum.toLocaleString()}`
                            : ''}
                          {bcdDecodedHint ? ` · ${bcdDecodedHint}` : ''}
                        </div>
                      )}
                      {hexError && (
                        <div role="alert" style={{ color: 'var(--ws-accent-rose)', fontSize: '0.73rem' }}>
                          {hexError}
                        </div>
                      )}
                    </div>
                  ) : fType === 'bitflags' || fType === 'flags' ? (
                    <div style={{ display: 'flex', flexDirection: 'column', gap: '0.25rem' }}>
                      {(field.flags ?? []).map((flag) => {
                        const mask = flag.mask ?? (1 << flag.bit);
                        const checked = (numericVal & mask) !== 0;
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
                                const next = e.target.checked ? numericVal | mask : numericVal & ~mask;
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
                        min={effectiveMin}
                        max={effectiveMax}
                        value={numericVal}
                        onChange={(e) => {
                          const n = Number(e.target.value);
                          if (Number.isFinite(n)) setFieldValue(key, n);
                        }}
                      />
                      {typeof effectiveMin === 'number' &&
                        typeof effectiveMax === 'number' &&
                        effectiveMax - effectiveMin <= 10000 && (
                          <input
                            type="range"
                            disabled={field.readonly}
                            min={effectiveMin}
                            max={effectiveMax}
                            value={numericVal}
                            onChange={(e) => setFieldValue(key, Number(e.target.value))}
                          />
                        )}
                      {(typeof effectiveMin === 'number' || typeof effectiveMax === 'number') && (
                        <div className="ws-muted ws-mono" style={{ fontSize: '0.72rem' }}>
                          Range: {effectiveMin !== undefined ? effectiveMin.toLocaleString() : '0'}..
                          {effectiveMax !== undefined ? effectiveMax.toLocaleString() : '∞'}
                        </div>
                      )}
                    </div>
                  )}

                  {description && (
                    <div className="ws-muted" style={{ fontSize: '0.74rem', marginTop: '0.3rem' }}>
                      {description}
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
