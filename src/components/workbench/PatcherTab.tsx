import React, { useEffect, useMemo, useRef, useState } from 'react';
import { fetchPatchBytes, type CuratedPatchInfo } from '../../lib/dataClient';
import { downloadBytes, downloadText, formatBytes, formatHex } from '../../lib/download';
import {
  buildIpsPatch,
  countDiffBytes,
  recomputeWonderSwanChecksum,
} from '../../lib/ipsBuilder';
import { applyBps, buildBps, isBpsPatch } from '../../lib/bpsCodec';
import {
  MAX_MOD_IMPORT_BYTES,
  base64ToBytes,
  getPayloadByteLength,
  isUsingMemoryFallback,
} from '../../lib/modProjectDb';
import { useRomSession } from './RomSessionContext';

interface EditBuildStatus {
  entryId: string;
  ok: boolean;
  message: string;
  diffBytes?: number;
}

interface ModBuildResult {
  appliedCount: number;
  totalEnabled: number;
  perEdit: Record<string, EditBuildStatus>;
  totalDiffBytes: number;
  origChecksum: number;
  finalChecksum: number;
  checksumFixed: boolean;
  ipsPatch: Uint8Array;
  bpsPatch: Uint8Array;
  patchedRom: Uint8Array;
}

function readFooterChecksum(rom: Uint8Array): number {
  if (rom.length < 2) return 0;
  return (rom[rom.length - 2] | (rom[rom.length - 1] << 8)) & 0xffff;
}

export default function PatcherTab(): React.ReactElement {
  const {
    baseUrl,
    wasm,
    romBytes,
    romName,
    matchedTitle,
    assetMapRaw,
    activeSlug,
    setActiveTab,
    jumpToAssetEntry,
    modProject,
    allRomProjects,
    modProjectsLoading,
    toggleModEdit,
    removeModEdit,
    renameModProject,
    createNewModProject,
    switchModProject,
    deleteModProject,
    importModProject,
    mergeModProject,
    exportModProjectJson,
  } = useRomSession();

  const ipsInputRef = useRef<HTMLInputElement | null>(null);
  const importModInputRef = useRef<HTMLInputElement | null>(null);
  const mergeModInputRef = useRef<HTMLInputElement | null>(null);

  const curatedPatches = useMemo<CuratedPatchInfo[]>(
    () => matchedTitle?.patches ?? [],
    [matchedTitle],
  );

  // Curated / Custom IPS Patcher state
  const [patchStatus, setPatchStatus] = useState<string | null>(null);
  const [patchError, setPatchError] = useState<string | null>(null);
  const [draggingIps, setDraggingIps] = useState(false);

  // Multi-Asset Mod Project Studio state
  const [fixChecksum, setFixChecksum] = useState(true);
  const [buildResult, setBuildResult] = useState<ModBuildResult | null>(null);
  const [modStatus, setModStatus] = useState<string | null>(null);
  const [modError, setModError] = useState<string | null>(null);

  const [renaming, setRenaming] = useState(false);
  const [renameDraft, setRenameDraft] = useState('');
  const [creatingNew, setCreatingNew] = useState(false);
  const [newProjectName, setNewProjectName] = useState('');

  const romExt = romName?.match(/\.(ws|wsc|pc2)$/i)?.[0] ?? '.wsc';
  const romStem = romName?.replace(/\.(ws|wsc|pc2)$/i, '') ?? activeSlug ?? 'patched';

  const enabledEdits = useMemo(
    () => (modProject ? modProject.edits.filter((e) => e.enabled) : []),
    [modProject],
  );

  // Clear previous build result when the project edits or loaded ROM change
  useEffect(() => {
    setBuildResult(null);
  }, [modProject, romBytes, fixChecksum]);

  // Clear stale status/error banners when the loaded ROM changes
  useEffect(() => {
    setPatchStatus(null);
    setPatchError(null);
    setModStatus(null);
    setModError(null);
  }, [romBytes]);

  const applyPatchBytes = (patchBytes: Uint8Array, label: string) => {
    setPatchError(null);
    setPatchStatus(null);
    if (!romBytes) {
      setPatchError('Load a ROM first in the top dropzone.');
      return;
    }
    const isBps = isBpsPatch(patchBytes);
    if (!isBps && !wasm) {
      setPatchError('swankit-wasm is not loaded yet.');
      return;
    }
    try {
      const patched = isBps ? applyBps(romBytes, patchBytes) : wasm!.apply_ips(romBytes, patchBytes);
      const safeLabel = label.replace(/\.(ips|bps)$/i, '').replace(/[^a-zA-Z0-9_-]+/g, '-');
      const outName = `${romStem}-${safeLabel}${romExt}`;
      downloadBytes(patched, outName);
      setPatchStatus(
        `Applied ${isBps ? 'BPS (CRC32 verified)' : 'IPS'} patch ${label} locally (${formatBytes(patched.length)}) -> downloaded ${outName}`,
      );
    } catch (err) {
      setPatchError(err instanceof Error ? err.message : String(err));
    }
  };

  const handleCuratedPatch = async (patch: CuratedPatchInfo) => {
    setPatchError(null);
    setPatchStatus(`Fetching ${patch.name}...`);
    try {
      const patchBytes = await fetchPatchBytes(patch.file, baseUrl);
      applyPatchBytes(patchBytes, patch.name);
    } catch (err) {
      setPatchError(err instanceof Error ? err.message : String(err));
      setPatchStatus(null);
    }
  };

  const handleCustomPatchFile = async (file: File) => {
    const patchBytes = new Uint8Array(await file.arrayBuffer());
    applyPatchBytes(patchBytes, file.name);
  };

  const handleExportProject = () => {
    setModError(null);
    const json = exportModProjectJson();
    if (!json || !modProject) {
      setModError('No active Mod Project to export.');
      return;
    }
    const safeName = modProject.name.replace(/[^a-zA-Z0-9._-]+/g, '-').replace(/^-+|-+$/g, '') || 'mod-project';
    downloadText(json, `${safeName}.swankit-mod.json`);
    setModStatus(`Exported ${safeName}.swankit-mod.json`);
  };

  const handleImportProjectFile = async (file: File) => {
    setModError(null);
    setModStatus(null);
    try {
      if (file.size > MAX_MOD_IMPORT_BYTES) {
        throw new Error(
          `Mod project file is too large (${(file.size / (1024 * 1024)).toFixed(1)} MiB; maximum is 25 MiB).`,
        );
      }
      const text = await file.text();
      const imported = await importModProject(text);
      setModStatus(
        `Imported "${imported.name}" (${imported.edits.length} queued edit${imported.edits.length === 1 ? '' : 's'}).`,
      );
    } catch (err) {
      setModError(err instanceof Error ? err.message : String(err));
    }
  };

  const handleMergeProjectFile = async (file: File) => {
    setModError(null);
    setModStatus(null);
    try {
      if (file.size > MAX_MOD_IMPORT_BYTES) {
        throw new Error(
          `Mod project file is too large (${(file.size / (1024 * 1024)).toFixed(1)} MiB; maximum is 25 MiB).`,
        );
      }
      const text = await file.text();
      const res = await mergeModProject(text);
      const parts: string[] = [
        `Merged ${res.added} new edit${res.added === 1 ? '' : 's'} into "${res.project.name}"`,
      ];
      if (res.unchanged > 0) {
        parts.push(`${res.unchanged} identical skipped`);
      }
      setModStatus(`${parts.join(' · ')}.`);
      if (res.skippedConflicts.length > 0) {
        const preview = res.skippedConflicts.slice(0, 6).join(', ');
        const more =
          res.skippedConflicts.length > 6
            ? ` (+${res.skippedConflicts.length - 6} more)`
            : '';
        setModError(
          `Kept existing edits for ${res.skippedConflicts.length} conflicting entryId${
            res.skippedConflicts.length === 1 ? '' : 's'
          }: ${preview}${more}`,
        );
      }
    } catch (err) {
      setModError(err instanceof Error ? err.message : String(err));
    }
  };

  const handleCreateProject = async () => {
    setModError(null);
    const created = await createNewModProject(newProjectName.trim() || undefined);
    if (created) {
      setModStatus(`Created project "${created.name}".`);
    }
    setCreatingNew(false);
    setNewProjectName('');
  };

  const handleSaveRename = async () => {
    setModError(null);
    const trimmed = renameDraft.trim();
    if (trimmed) {
      await renameModProject(trimmed);
      setModStatus(`Renamed project to "${trimmed}".`);
    }
    setRenaming(false);
  };

  const handleDeleteCurrentProject = async () => {
    if (!modProject) return;
    if (
      typeof window !== 'undefined' &&
      !window.confirm(
        `Permanently delete Mod Project "${modProject.name}" (${modProject.edits.length} edit${modProject.edits.length === 1 ? '' : 's'})?`,
      )
    ) {
      return;
    }
    setModError(null);
    const oldName = modProject.name;
    await deleteModProject(modProject.id);
    setModStatus(`Deleted project "${oldName}".`);
  };

  const handleBuildMod = () => {
    setModError(null);
    setModStatus(null);
    setBuildResult(null);

    if (!wasm || !romBytes || !assetMapRaw) {
      setModError('Load a ROM with an active asset map and swankit-wasm runtime first.');
      return;
    }
    if (!modProject || enabledEdits.length === 0) {
      setModError('Enable at least one queued edit before building.');
      return;
    }

    let currentRom: Uint8Array = new Uint8Array(romBytes);
    let currentMapJson: string = assetMapRaw;
    const footerStart = Math.max(0, romBytes.length - 2);
    const touchedByteOwner = new Map<number, string>();
    const overlapWarnings: string[] = [];
    const perEdit: Record<string, EditBuildStatus> = {};
    let appliedCount = 0;

    for (const edit of enabledEdits) {
      try {
        const payloadBytes = base64ToBytes(edit.payloadBase64);
        const res = wasm.replace_asset_with_kind(
          currentRom,
          currentMapJson,
          edit.entryId,
          edit.kind,
          payloadBytes,
        );
        const nextRom = res.patched_rom;
        const limit = Math.min(currentRom.length, nextRom.length, footerStart);
        const changedOffsets: number[] = [];
        let conflictOwner: string | null = null;
        let conflictOffset = -1;

        for (let i = 0; i < limit; i++) {
          if (nextRom[i] !== currentRom[i]) {
            changedOffsets.push(i);
            const owner = touchedByteOwner.get(i);
            if (owner && owner !== edit.entryId && conflictOwner === null) {
              conflictOwner = owner;
              conflictOffset = i;
            }
          }
        }

        if (conflictOwner !== null) {
          const msg = `Byte overlap conflict with "${conflictOwner}" at ${formatHex(conflictOffset)}`;
          overlapWarnings.push(`"${edit.entryId}" overlaps "${conflictOwner}" at ${formatHex(conflictOffset)}`);
          perEdit[edit.entryId] = {
            entryId: edit.entryId,
            ok: false,
            message: msg,
          };
          continue;
        }

        for (const off of changedOffsets) {
          touchedByteOwner.set(off, edit.entryId);
        }

        currentRom = nextRom;
        currentMapJson = res.updated_map_json || currentMapJson;
        appliedCount++;
        perEdit[edit.entryId] = {
          entryId: edit.entryId,
          ok: true,
          message: `Applied (${changedOffsets.length.toLocaleString()} B changed)`,
          diffBytes: changedOffsets.length,
        };
      } catch (err) {
        perEdit[edit.entryId] = {
          entryId: edit.entryId,
          ok: false,
          message: err instanceof Error ? err.message : String(err),
        };
      }
    }

    const origChecksum = readFooterChecksum(romBytes);
    let finalRom: Uint8Array = currentRom;
    let finalChecksum = readFooterChecksum(finalRom);

    if (fixChecksum) {
      const repaired = recomputeWonderSwanChecksum(currentRom);
      finalRom = repaired.rom;
      finalChecksum = repaired.newChecksum;
    } else if (finalRom.length >= 2 && romBytes.length >= 2) {
      // Restore original footer checksum when user explicitly unchecked checksum repair
      const copy = new Uint8Array(finalRom);
      copy[copy.length - 2] = romBytes[romBytes.length - 2];
      copy[copy.length - 1] = romBytes[romBytes.length - 1];
      finalRom = copy;
      finalChecksum = origChecksum;
    }

    if (overlapWarnings.length > 0) {
      setModError(`Overlap detected (skipped conflicting edits): ${overlapWarnings.join('; ')}`);
    }

    try {
      const ipsPatch = buildIpsPatch(romBytes, finalRom);
      const bpsPatch = buildBps(romBytes, finalRom);
      const totalDiffBytes = countDiffBytes(romBytes, finalRom);

      setBuildResult({
        appliedCount,
        totalEnabled: enabledEdits.length,
        perEdit,
        totalDiffBytes,
        origChecksum,
        finalChecksum,
        checksumFixed: fixChecksum,
        ipsPatch,
        bpsPatch,
        patchedRom: finalRom,
      });
    } catch (err) {
      setModError(err instanceof Error ? err.message : String(err));
    }
  };

  const modSafeStem = useMemo(() => {
    const raw = modProject?.name || `${romStem}-mod`;
    return raw.replace(/[^a-zA-Z0-9._-]+/g, '-').replace(/^-+|-+$/g, '') || 'mod';
  }, [modProject, romStem]);

  return (
    <div>
      {/* Multi-Asset Mod Project Studio */}
      <div className="ws-card">
        <div className="ws-card-header">
          <div>
            <h3 className="ws-card-title">Multi-Asset Mod Project Studio</h3>
            <div className="ws-muted" style={{ fontSize: '0.8rem' }}>
              Queue multiple graphics, text, palette, and binary edits in Tab 2, persist projects
              locally in IndexedDB, and build one combined <code>.ips</code> / <code>.bps</code>{' '}
              patch or patched ROM.
            </div>
          </div>
          <span className="ws-badge ws-badge--info">
            {isUsingMemoryFallback()
              ? 'In-Memory Fallback (not persisted across reload)'
              : 'IndexedDB Persisted'}
          </span>
        </div>

        {!romBytes ? (
          <div className="ws-muted" style={{ fontSize: '0.86rem' }}>
            Load a <code>.ws</code> / <code>.wsc</code> ROM in the top dropzone to open or create
            Mod Projects bound to its SHA-256.
          </div>
        ) : modProjectsLoading ? (
          <div className="ws-muted" style={{ fontSize: '0.86rem' }}>
            Loading saved Mod Projects from IndexedDB...
          </div>
        ) : (
          <>
            {/* Project Toolbar */}
            <div
              className="ws-inspector-bar"
              style={{ justifyContent: 'space-between' }}
              aria-label="Mod Project toolbar"
            >
              <div style={{ display: 'flex', gap: '0.5rem', alignItems: 'center', flexWrap: 'wrap' }}>
                <label className="ws-inspector-field">
                  Project:
                  <select
                    className="ws-select"
                    aria-label="Active Mod Project"
                    style={{ minWidth: 210 }}
                    value={modProject?.id ?? ''}
                    onChange={(e) => void switchModProject(e.target.value)}
                  >
                    {allRomProjects.map((p) => (
                      <option key={p.id} value={p.id}>
                        {p.name} ({p.edits.length} edit{p.edits.length === 1 ? '' : 's'})
                      </option>
                    ))}
                  </select>
                </label>

                <button
                  type="button"
                  className="ws-btn ws-btn--sm"
                  onClick={() => {
                    setCreatingNew((v) => !v);
                    setRenaming(false);
                    setNewProjectName('');
                  }}
                >
                  New Project
                </button>

                <button
                  type="button"
                  className="ws-btn ws-btn--sm"
                  disabled={!modProject}
                  onClick={() => {
                    setRenaming((v) => !v);
                    setCreatingNew(false);
                    setRenameDraft(modProject?.name ?? '');
                  }}
                >
                  Rename
                </button>

                <button
                  type="button"
                  className="ws-btn ws-btn--sm"
                  disabled={!modProject}
                  onClick={() => void handleDeleteCurrentProject()}
                >
                  Delete
                </button>
              </div>

              <div style={{ display: 'flex', gap: '0.45rem', alignItems: 'center', flexWrap: 'wrap' }}>
                <button
                  type="button"
                  className="ws-btn ws-btn--sm"
                  disabled={!modProject}
                  onClick={handleExportProject}
                >
                  Export .swankit-mod.json
                </button>

                <input
                  ref={importModInputRef}
                  type="file"
                  accept=".json,.swankit-mod.json"
                  aria-label="Import .swankit-mod.json"
                  style={{ display: 'none' }}
                  onChange={(e) => {
                    const f = e.target.files?.[0];
                    if (f) void handleImportProjectFile(f);
                    e.target.value = '';
                  }}
                />
                <button
                  type="button"
                  className="ws-btn ws-btn--sm"
                  onClick={() => importModInputRef.current?.click()}
                >
                  Import .swankit-mod.json
                </button>

                <input
                  ref={mergeModInputRef}
                  type="file"
                  accept=".json,.swankit-mod.json"
                  aria-label="Merge .swankit-mod.json"
                  style={{ display: 'none' }}
                  onChange={(e) => {
                    const f = e.target.files?.[0];
                    if (f) void handleMergeProjectFile(f);
                    e.target.value = '';
                  }}
                />
                <button
                  type="button"
                  className="ws-btn ws-btn--sm"
                  disabled={!modProject}
                  title="Merge non-conflicting edits from another .swankit-mod.json into the active project"
                  onClick={() => mergeModInputRef.current?.click()}
                >
                  Merge .swankit-mod.json
                </button>
              </div>
            </div>

            {creatingNew && (
              <div
                style={{
                  display: 'flex',
                  gap: '0.5rem',
                  alignItems: 'center',
                  flexWrap: 'wrap',
                  marginBottom: '0.75rem',
                }}
              >
                <input
                  type="text"
                  className="ws-input"
                  aria-label="New project name"
                  placeholder="New project name (e.g. English Translation v1)"
                  style={{ minWidth: 260 }}
                  value={newProjectName}
                  onChange={(e) => setNewProjectName(e.target.value)}
                  onKeyDown={(e) => {
                    if (e.key === 'Enter') void handleCreateProject();
                  }}
                />
                <button
                  type="button"
                  className="ws-btn ws-btn--primary ws-btn--sm"
                  onClick={() => void handleCreateProject()}
                >
                  Create
                </button>
                <button
                  type="button"
                  className="ws-btn ws-btn--sm"
                  onClick={() => setCreatingNew(false)}
                >
                  Cancel
                </button>
              </div>
            )}

            {renaming && (
              <div
                style={{
                  display: 'flex',
                  gap: '0.5rem',
                  alignItems: 'center',
                  flexWrap: 'wrap',
                  marginBottom: '0.75rem',
                }}
              >
                <input
                  type="text"
                  className="ws-input"
                  aria-label="Rename project"
                  style={{ minWidth: 260 }}
                  value={renameDraft}
                  onChange={(e) => setRenameDraft(e.target.value)}
                  onKeyDown={(e) => {
                    if (e.key === 'Enter') void handleSaveRename();
                  }}
                />
                <button
                  type="button"
                  className="ws-btn ws-btn--primary ws-btn--sm"
                  onClick={() => void handleSaveRename()}
                >
                  Save Name
                </button>
                <button
                  type="button"
                  className="ws-btn ws-btn--sm"
                  onClick={() => setRenaming(false)}
                >
                  Cancel
                </button>
              </div>
            )}

            {modStatus && (
              <div
                role="status"
                style={{ color: 'var(--ws-accent-emerald)', fontSize: '0.83rem', marginBottom: '0.6rem' }}
              >
                {modStatus}
              </div>
            )}
            {modError && (
              <div
                role="alert"
                style={{ color: 'var(--ws-accent-rose)', fontSize: '0.83rem', marginBottom: '0.6rem' }}
              >
                {modError}
              </div>
            )}

            {/* Queued Edits Table */}
            {!modProject || modProject.edits.length === 0 ? (
              <div
                className="ws-kv-item"
                style={{
                  display: 'flex',
                  justifyContent: 'space-between',
                  alignItems: 'center',
                  gap: '0.75rem',
                  flexWrap: 'wrap',
                  marginBottom: '0.85rem',
                }}
              >
                <div className="ws-muted" style={{ fontSize: '0.85rem' }}>
                  No asset edits queued yet for <strong>{modProject?.name ?? 'this ROM'}</strong>.
                  Open Tab 2 (Live Asset Browser) to edit text or upload modified PNG/BIN assets.
                </div>
                <button
                  type="button"
                  className="ws-btn ws-btn--primary ws-btn--sm"
                  onClick={() => setActiveTab('assets')}
                >
                  Browse Assets to Queue Edits
                </button>
              </div>
            ) : (
              <div className="ws-table-wrap" style={{ marginBottom: '0.85rem' }}>
                <table className="ws-table">
                  <thead>
                    <tr>
                      <th>On</th>
                      <th>Asset Entry</th>
                      <th>Format</th>
                      <th>Kind</th>
                      <th>Offset / Size</th>
                      <th>Payload</th>
                      <th>Status</th>
                      <th></th>
                    </tr>
                  </thead>
                  <tbody>
                    {modProject.edits.map((edit) => {
                      const step = buildResult?.perEdit[edit.entryId];
                      return (
                        <tr key={edit.entryId} style={edit.enabled ? undefined : { opacity: 0.55 }}>
                          <td>
                            <input
                              type="checkbox"
                              aria-label={`Toggle ${edit.entryId}`}
                              checked={edit.enabled}
                              onChange={(e) => void toggleModEdit(edit.entryId, e.target.checked)}
                            />
                          </td>
                          <td>
                            <button
                              type="button"
                              className="ws-btn ws-btn--sm ws-mono"
                              style={{ padding: '0.1rem 0.45rem', fontSize: '0.76rem' }}
                              title="Jump to asset in Tab 2"
                              onClick={() => jumpToAssetEntry(edit.entryId)}
                            >
                              {edit.entryId}
                            </button>
                          </td>
                          <td className="ws-mono">{edit.formatId}</td>
                          <td>
                            <span className="ws-badge ws-badge--info">{edit.kind}</span>
                          </td>
                          <td className="ws-mono">
                            {formatHex(edit.offset)} &middot; {formatBytes(edit.originalSize)}
                          </td>
                          <td className="ws-mono">
                            {formatBytes(getPayloadByteLength(edit.payloadBase64))}
                            {edit.label ? (
                              <span className="ws-muted" style={{ marginLeft: '0.35rem' }}>
                                ({edit.label})
                              </span>
                            ) : null}
                          </td>
                          <td>
                            {step ? (
                              <span
                                className={`ws-badge ${step.ok ? 'ws-badge--ok' : 'ws-badge--err'}`}
                                title={step.message}
                              >
                                {step.ok ? step.message : `Failed: ${step.message}`}
                              </span>
                            ) : (
                              <span className="ws-muted" style={{ fontSize: '0.76rem' }}>
                                {edit.enabled ? 'Ready' : 'Skipped'}
                              </span>
                            )}
                          </td>
                          <td>
                            <button
                              type="button"
                              className="ws-btn ws-btn--sm"
                              onClick={() => void removeModEdit(edit.entryId)}
                            >
                              Remove
                            </button>
                          </td>
                        </tr>
                      );
                    })}
                  </tbody>
                </table>
              </div>
            )}

            {/* Build Mod Controls */}
            <div
              style={{
                display: 'flex',
                justifyContent: 'space-between',
                alignItems: 'center',
                gap: '0.75rem',
                flexWrap: 'wrap',
              }}
            >
              <label className="ws-inspector-field" style={{ cursor: 'pointer' }}>
                <input
                  type="checkbox"
                  aria-label="Fix WonderSwan ROM Checksum"
                  checked={fixChecksum}
                  onChange={(e) => setFixChecksum(e.target.checked)}
                />
                Fix WonderSwan ROM Checksum
              </label>

              <button
                type="button"
                className="ws-btn ws-btn--primary"
                disabled={!wasm || !romBytes || !assetMapRaw || enabledEdits.length === 0}
                onClick={handleBuildMod}
              >
                Build Mod ({enabledEdits.length} enabled edit{enabledEdits.length === 1 ? '' : 's'})
              </button>
            </div>

            {/* Build Summary & Downloads */}
            {buildResult && (() => {
              const isPartialBuild = buildResult.appliedCount < buildResult.totalEnabled;
              const failedCount = buildResult.totalEnabled - buildResult.appliedCount;
              return (
                <div style={{ marginTop: '0.85rem', display: 'flex', flexDirection: 'column', gap: '0.6rem' }}>
                  {isPartialBuild && (
                    <div
                      role="alert"
                      style={{
                        padding: '0.65rem 0.85rem',
                        borderRadius: 7,
                        border: '1px solid rgba(245, 158, 11, 0.55)',
                        background: 'rgba(245, 158, 11, 0.12)',
                        fontSize: '0.83rem',
                      }}
                    >
                      <strong>Partial Build Warning:</strong> {failedCount} of{' '}
                      {buildResult.totalEnabled} enabled edit{buildResult.totalEnabled === 1 ? '' : 's'}{' '}
                      failed or conflicted and were skipped. Review the failed rows in the table
                      above before distributing this build.
                    </div>
                  )}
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
                      <strong
                        style={{
                          color: isPartialBuild
                            ? 'var(--ws-accent-amber)'
                            : 'var(--ws-accent-emerald)',
                        }}
                      >
                        {buildResult.appliedCount}/{buildResult.totalEnabled} edits applied
                        {isPartialBuild ? ' (Partial)' : ''}
                      </strong>{' '}
                      <span className="ws-mono ws-muted">
                        &middot; {buildResult.totalDiffBytes.toLocaleString()} bytes changed &middot;
                        IPS: {formatBytes(buildResult.ipsPatch.length)} &middot; BPS:{' '}
                        {formatBytes(buildResult.bpsPatch.length)} &middot; Checksum{' '}
                        {formatHex(buildResult.origChecksum, 4)} &rarr;{' '}
                        {formatHex(buildResult.finalChecksum, 4)}
                      </span>
                    </div>
                    <div style={{ display: 'flex', gap: '0.5rem', flexWrap: 'wrap' }}>
                      <button
                        type="button"
                        className={`ws-btn ws-btn--sm ${isPartialBuild ? '' : 'ws-btn--primary'}`}
                        disabled={buildResult.appliedCount === 0}
                        onClick={() =>
                          downloadBytes(
                            buildResult.ipsPatch,
                            isPartialBuild ? `${modSafeStem}.partial.ips` : `${modSafeStem}.ips`,
                          )
                        }
                      >
                        {isPartialBuild
                          ? 'Download Partial Build (.ips)'
                          : 'Download Combined .ips'}
                      </button>
                      <button
                        type="button"
                        className={`ws-btn ws-btn--sm ${isPartialBuild ? '' : 'ws-btn--primary'}`}
                        disabled={buildResult.appliedCount === 0}
                        onClick={() =>
                          downloadBytes(
                            buildResult.bpsPatch,
                            isPartialBuild ? `${modSafeStem}.partial.bps` : `${modSafeStem}.bps`,
                          )
                        }
                      >
                        {isPartialBuild
                          ? 'Download Partial Build (.bps)'
                          : 'Download Combined .bps'}
                      </button>
                      <button
                        type="button"
                        className={`ws-btn ws-btn--sm ${isPartialBuild ? '' : 'ws-btn--emerald'}`}
                        disabled={buildResult.appliedCount === 0}
                        onClick={() =>
                          downloadBytes(
                            buildResult.patchedRom,
                            isPartialBuild
                              ? `${modSafeStem}.partial${romExt}`
                              : `${modSafeStem}${romExt}`,
                          )
                        }
                      >
                        {isPartialBuild
                          ? `Download Partial Build (${romExt})`
                          : `Download Patched ROM (${romExt})`}
                      </button>
                    </div>
                  </div>
                </div>
              );
            })()}
          </>
        )}
      </div>

      {/* Curated & Custom IPS / BPS Patcher */}
      <div className="ws-card">
        <div className="ws-card-header">
          <h3 className="ws-card-title">IPS / BPS Patcher (Curated Wiki &amp; Custom .ips / .bps)</h3>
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
            any custom <code>.ips</code> or <code>.bps</code> patch below.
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
            if (f) void handleCustomPatchFile(f);
          }}
          onClick={() => ipsInputRef.current?.click()}
        >
          <input
            ref={ipsInputRef}
            type="file"
            accept=".ips,.bps"
            style={{ display: 'none' }}
            onChange={(e) => {
              const f = e.target.files?.[0];
              if (f) void handleCustomPatchFile(f);
              e.target.value = '';
            }}
          />
          <div style={{ fontWeight: 600 }}>
            Drop a custom <code>.ips</code> or <code>.bps</code> patch here (or click to browse)
          </div>
          <div className="ws-muted" style={{ fontSize: '0.8rem', marginTop: '0.2rem' }}>
            Auto-detects IPS and BPS1 (with full CRC32 verification) locally and downloads the
            patched ROM.
          </div>
        </div>

        {patchStatus && (
          <div
            role="status"
            style={{ color: 'var(--ws-accent-emerald)', fontSize: '0.84rem', marginTop: '0.6rem' }}
          >
            {patchStatus}
          </div>
        )}
        {patchError && (
          <div
            role="alert"
            style={{ color: 'var(--ws-accent-rose)', fontSize: '0.84rem', marginTop: '0.6rem' }}
          >
            {patchError}
          </div>
        )}
      </div>
    </div>
  );
}
