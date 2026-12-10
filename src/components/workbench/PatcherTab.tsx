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
  MAX_CODE_PATCH_BYTES,
  MAX_MOD_IMPORT_BYTES,
  base64ToBytes,
  bytesToBase64,
  formatHexBytesSpaced,
  getPayloadByteLength,
  isUsingMemoryFallback,
  parseCodeModsManifestJson,
  parseHexByteString,
  parseOffsetInput,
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
  perCodeMod: Record<string, EditBuildStatus>;
  totalDiffBytes: number;
  origChecksum: number;
  finalChecksum: number;
  checksumFixed: boolean;
  ipsPatch: Uint8Array | null;
  bpsPatch: Uint8Array;
  patchedRom: Uint8Array;
}

interface ByteOwner {
  id: string;
  label: string;
}

function isIpsPatch(bytes: Uint8Array): boolean {
  return (
    bytes.length >= 8 &&
    bytes[0] === 0x50 &&
    bytes[1] === 0x41 &&
    bytes[2] === 0x54 &&
    bytes[3] === 0x43 &&
    bytes[4] === 0x48
  );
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
    addCodeMods,
    toggleCodeMod,
    removeCodeMod,
    renameModProject,
    createNewModProject,
    switchModProject,
    deleteModProject,
    importModProject,
    mergeModProject,
    exportModProjectJson,
    pendingExample,
    dismissPendingExample,
  } = useRomSession();

  const ipsInputRef = useRef<HTMLInputElement | null>(null);
  const importModInputRef = useRef<HTMLInputElement | null>(null);
  const mergeModInputRef = useRef<HTMLInputElement | null>(null);
  const codeModJsonInputRef = useRef<HTMLInputElement | null>(null);
  const codeModPatchInputRef = useRef<HTMLInputElement | null>(null);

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

  // Code / Hex Mod manual entry form state
  const [hexLabel, setHexLabel] = useState('');
  const [hexOffset, setHexOffset] = useState('');
  const [hexExpected, setHexExpected] = useState('');
  const [hexBytes, setHexBytes] = useState('');

  const romExt = romName?.match(/\.(ws|wsc|pc2)$/i)?.[0] ?? '.wsc';
  const romStem = romName?.replace(/\.(ws|wsc|pc2)$/i, '') ?? activeSlug ?? 'patched';

  const enabledEdits = useMemo(
    () => (modProject ? modProject.edits.filter((e) => e.enabled) : []),
    [modProject],
  );
  const codeMods = useMemo(
    () => (modProject && Array.isArray(modProject.codeMods) ? modProject.codeMods : []),
    [modProject],
  );
  const enabledCodeMods = useMemo(
    () => codeMods.filter((m) => m.enabled),
    [codeMods],
  );
  const totalEnabledItems = enabledEdits.length + enabledCodeMods.length;

  // Clear previous build result when the project edits or loaded ROM change
  useEffect(() => {
    setBuildResult(null);
  }, [modProject, romBytes, fixChecksum]);

  // Clear stale status/error banners and hex form inputs when the loaded ROM changes
  useEffect(() => {
    setPatchStatus(null);
    setPatchError(null);
    setModStatus(null);
    setModError(null);
    setHexLabel('');
    setHexOffset('');
    setHexExpected('');
    setHexBytes('');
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
    if (file.size > MAX_CODE_PATCH_BYTES) {
      setPatchStatus(null);
      setPatchError(
        `Patch file "${file.name}" is too large (${(file.size / (1024 * 1024)).toFixed(1)} MiB; maximum is 16 MiB).`,
      );
      return;
    }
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
      const codeCount = imported.codeMods?.length ?? 0;
      const summary =
        codeCount > 0
          ? `${imported.edits.length} asset edit${imported.edits.length === 1 ? '' : 's'}, ${codeCount} code mod${codeCount === 1 ? '' : 's'}`
          : `${imported.edits.length} queued edit${imported.edits.length === 1 ? '' : 's'}`;
      setModStatus(`Imported "${imported.name}" (${summary}).`);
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
    const codeCount = modProject.codeMods?.length ?? 0;
    const summary =
      codeCount > 0
        ? `${modProject.edits.length} asset edit${modProject.edits.length === 1 ? '' : 's'}, ${codeCount} code mod${codeCount === 1 ? '' : 's'}`
        : `${modProject.edits.length} edit${modProject.edits.length === 1 ? '' : 's'}`;
    if (
      typeof window !== 'undefined' &&
      !window.confirm(`Permanently delete Mod Project "${modProject.name}" (${summary})?`)
    ) {
      return;
    }
    setModError(null);
    const oldName = modProject.name;
    await deleteModProject(modProject.id);
    setModStatus(`Deleted project "${oldName}".`);
  };

  const handleImportCodeModJsonFile = async (file: File) => {
    setModError(null);
    setModStatus(null);
    try {
      if (file.size > MAX_MOD_IMPORT_BYTES) {
        throw new Error(
          `code_mod JSON file is too large (${(file.size / (1024 * 1024)).toFixed(1)} MiB; maximum is 25 MiB).`,
        );
      }
      const text = await file.text();
      const parsed = parseCodeModsManifestJson(text);
      await addCodeMods(parsed);
      setModStatus(
        `Queued ${parsed.length} code mod${parsed.length === 1 ? '' : 's'} from ${file.name}.`,
      );
    } catch (err) {
      setModError(err instanceof Error ? err.message : String(err));
    }
  };

  const handleQueueCodePatchFile = async (file: File) => {
    setModError(null);
    setModStatus(null);
    try {
      if (file.size > MAX_CODE_PATCH_BYTES) {
        throw new Error(
          `Patch file is too large (${(file.size / (1024 * 1024)).toFixed(1)} MiB; maximum is 16 MiB).`,
        );
      }
      const bytes = new Uint8Array(await file.arrayBuffer());
      const bps = isBpsPatch(bytes);
      const ips = isIpsPatch(bytes);
      if (!bps && !ips) {
        throw new Error(
          `Unrecognized patch format in "${file.name}": expected IPS (PATCH) or BPS1.`,
        );
      }
      const label = file.name.replace(/\.(ips|bps)$/i, '') || file.name;
      await addCodeMods([
        {
          kind: 'patch',
          label,
          patchFormat: bps ? 'bps' : 'ips',
          fileName: file.name,
          payloadBase64: bytesToBase64(bytes),
          enabled: true,
        },
      ]);
      setModStatus(`Queued ${bps ? 'BPS' : 'IPS'} code patch "${file.name}" (${formatBytes(bytes.length)}).`);
    } catch (err) {
      setModError(err instanceof Error ? err.message : String(err));
    }
  };

  const handleAddManualHexHunk = async () => {
    setModError(null);
    setModStatus(null);
    try {
      const offset = parseOffsetInput(hexOffset);
      const bytesHex = parseHexByteString(hexBytes, 'Bytes');
      const expectedHex = hexExpected.trim()
        ? parseHexByteString(hexExpected, 'Expected bytes')
        : undefined;
      const label = hexLabel.trim() || `Hex @ ${formatHex(offset)}`;
      await addCodeMods([
        {
          kind: 'raw',
          label,
          offset,
          bytesHex,
          expectedHex,
          enabled: true,
        },
      ]);
      setHexLabel('');
      setHexOffset('');
      setHexExpected('');
      setHexBytes('');
      setModStatus(
        `Queued hex mod "${label}" at ${formatHex(offset)} (${bytesHex.length / 2} B).`,
      );
    } catch (err) {
      setModError(err instanceof Error ? err.message : String(err));
    }
  };

  const handleBuildMod = () => {
    setModError(null);
    setModStatus(null);
    setBuildResult(null);

    if (!wasm || !romBytes) {
      setModError('Load a ROM and wait for the swankit-wasm runtime first.');
      return;
    }
    if (enabledEdits.length > 0 && !assetMapRaw) {
      setModError('Load an active asset map to build queued asset edits.');
      return;
    }
    if (!modProject || totalEnabledItems === 0) {
      setModError('Enable at least one queued asset edit or code mod before building.');
      return;
    }

    let currentRom: Uint8Array = new Uint8Array(romBytes);
    let currentMapJson: string = assetMapRaw ?? '';
    const baseFooterStart = Math.max(0, romBytes.length - 2);
    const touchedByteOwner = new Map<number, ByteOwner>();
    const buildErrors: string[] = [];
    const perEdit: Record<string, EditBuildStatus> = {};
    const perCodeMod: Record<string, EditBuildStatus> = {};
    let appliedCount = 0;

    // 1. Apply enabled Asset Browser edits in deterministic order
    for (const edit of enabledEdits) {
      const owner: ByteOwner = { id: `edit:${edit.entryId}`, label: edit.entryId };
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
        const currentFooterStart = Math.max(0, currentRom.length - 2);
        const nextFooterStart = Math.max(0, nextRom.length - 2);
        const commonLimit = Math.min(currentRom.length, nextRom.length, currentFooterStart, nextFooterStart);
        const changedOffsets: number[] = [];
        let conflictOwner: ByteOwner | null = null;
        let conflictOffset = -1;

        for (let i = 0; i < commonLimit; i++) {
          if (nextRom[i] !== currentRom[i]) {
            changedOffsets.push(i);
            const prevOwner = touchedByteOwner.get(i);
            if (prevOwner && prevOwner.id !== owner.id && conflictOwner === null) {
              conflictOwner = prevOwner;
              conflictOffset = i;
            }
          }
        }

        // Count appended bytes if ROM expanded
        if (nextRom.length > currentRom.length) {
          for (let i = currentRom.length; i < nextFooterStart; i++) {
            changedOffsets.push(i);
            const prevOwner = touchedByteOwner.get(i);
            if (prevOwner && prevOwner.id !== owner.id && conflictOwner === null) {
              conflictOwner = prevOwner;
              conflictOffset = i;
            }
          }
        }

        // Also check full declared [offset, offset + originalSize) asset span
        const spanEnd = Math.min(edit.offset + edit.originalSize, commonLimit);
        if (conflictOwner === null) {
          for (let i = edit.offset; i < spanEnd; i++) {
            const prevOwner = touchedByteOwner.get(i);
            if (prevOwner && prevOwner.id !== owner.id) {
              conflictOwner = prevOwner;
              conflictOffset = i;
              break;
            }
          }
        }

        if (conflictOwner !== null) {
          const msg = `Byte overlap conflict with "${conflictOwner.label}" at ${formatHex(conflictOffset)}`;
          buildErrors.push(`"${edit.entryId}" overlaps "${conflictOwner.label}" at ${formatHex(conflictOffset)}`);
          perEdit[edit.entryId] = {
            entryId: edit.entryId,
            ok: false,
            message: msg,
          };
          continue;
        }

        for (const off of changedOffsets) {
          touchedByteOwner.set(off, owner);
        }
        for (let i = edit.offset; i < spanEnd; i++) {
          touchedByteOwner.set(i, owner);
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
        const msg = err instanceof Error ? err.message : String(err);
        buildErrors.push(`${edit.entryId}: ${msg}`);
        perEdit[edit.entryId] = {
          entryId: edit.entryId,
          ok: false,
          message: msg,
        };
      }
    }

    // 2. Apply enabled Code / Hex Mods in deterministic order
    for (const cm of enabledCodeMods) {
      const owner: ByteOwner = { id: `code:${cm.id}`, label: `code:${cm.label}` };
      try {
        let nextRom: Uint8Array;
        const changedOffsets: number[] = [];
        let conflictOwner: ByteOwner | null = null;
        let conflictOffset = -1;

        if (cm.kind === 'raw') {
          const spec: Record<string, unknown> = {
            label: cm.label,
            offset: cm.offset,
            bytes: cm.bytesHex,
          };
          if (cm.expectedHex) {
            spec.expected = cm.expectedHex;
          }
          const res = wasm.apply_code_mods(currentRom, JSON.stringify([spec]));
          nextRom = res.patched_rom;

          const currentFooterStart = Math.max(0, currentRom.length - 2);
          const nextFooterStart = Math.max(0, nextRom.length - 2);
          const commonLimit = Math.min(currentRom.length, nextRom.length, currentFooterStart, nextFooterStart);

          for (let i = 0; i < commonLimit; i++) {
            if (nextRom[i] !== currentRom[i]) {
              changedOffsets.push(i);
              const prevOwner = touchedByteOwner.get(i);
              if (prevOwner && prevOwner.id !== owner.id && conflictOwner === null) {
                conflictOwner = prevOwner;
                conflictOffset = i;
              }
            }
          }

          // Check declared span for raw hunks even if a byte happened to match currentRom
          const spanLen = Math.floor(cm.bytesHex.length / 2);
          const spanEnd = Math.min(cm.offset + spanLen, commonLimit);
          if (conflictOwner === null) {
            for (let i = cm.offset; i < spanEnd; i++) {
              const prevOwner = touchedByteOwner.get(i);
              if (prevOwner && prevOwner.id !== owner.id) {
                conflictOwner = prevOwner;
                conflictOffset = i;
                break;
              }
            }
          }

          if (conflictOwner !== null) {
            const msg = `Byte overlap conflict with "${conflictOwner.label}" at ${formatHex(conflictOffset)}`;
            buildErrors.push(`"${cm.label}" overlaps "${conflictOwner.label}" at ${formatHex(conflictOffset)}`);
            perCodeMod[cm.id] = {
              entryId: cm.id,
              ok: false,
              message: msg,
            };
            continue;
          }

          for (const off of changedOffsets) {
            touchedByteOwner.set(off, owner);
          }
          for (let i = cm.offset; i < spanEnd; i++) {
            touchedByteOwner.set(i, owner);
          }
        } else if (cm.patchFormat === 'bps') {
          const patchBytes = base64ToBytes(cm.payloadBase64);
          let basePatched: Uint8Array | null = null;
          try {
            // Apply BPS against unmodified base ROM first so source CRC32 matches retail ROM
            // even when asset edits or prior code mods have already modified currentRom.
            basePatched = wasm.apply_patch(romBytes, patchBytes);
          } catch {
            // Fallback to currentRom for chained BPS patches built on top of earlier edits
            basePatched = null;
          }

          if (basePatched !== null) {
            const basePatchedFooterStart = Math.max(0, basePatched.length - 2);
            const commonLimit = Math.min(romBytes.length, basePatched.length, baseFooterStart, basePatchedFooterStart);

            for (let i = 0; i < commonLimit; i++) {
              if (basePatched[i] !== romBytes[i]) {
                changedOffsets.push(i);
                const prevOwner = touchedByteOwner.get(i);
                if (prevOwner && prevOwner.id !== owner.id && conflictOwner === null) {
                  conflictOwner = prevOwner;
                  conflictOffset = i;
                }
              }
            }

            if (basePatched.length > romBytes.length) {
              for (let i = romBytes.length; i < basePatchedFooterStart; i++) {
                changedOffsets.push(i);
                const prevOwner = touchedByteOwner.get(i);
                if (prevOwner && prevOwner.id !== owner.id && conflictOwner === null) {
                  conflictOwner = prevOwner;
                  conflictOffset = i;
                }
              }
            }

            if (conflictOwner !== null) {
              const msg = `Byte overlap conflict with "${conflictOwner.label}" at ${formatHex(conflictOffset)}`;
              buildErrors.push(`"${cm.label}" overlaps "${conflictOwner.label}" at ${formatHex(conflictOffset)}`);
              perCodeMod[cm.id] = {
                entryId: cm.id,
                ok: false,
                message: msg,
              };
              continue;
            }

            // Splice every changed offset from basePatched onto currentRom
            const targetLen = Math.max(currentRom.length, basePatched.length);
            const spliced = new Uint8Array(targetLen);
            spliced.set(currentRom, 0);
            if (basePatched.length > currentRom.length) {
              spliced.set(basePatched.subarray(currentRom.length), currentRom.length);
            }
            for (const off of changedOffsets) {
              spliced[off] = basePatched[off];
              touchedByteOwner.set(off, owner);
            }
            nextRom = spliced;
          } else {
            nextRom = wasm.apply_patch(currentRom, patchBytes);
            const currentFooterStart = Math.max(0, currentRom.length - 2);
            const nextFooterStart = Math.max(0, nextRom.length - 2);
            const commonLimit = Math.min(currentRom.length, nextRom.length, currentFooterStart, nextFooterStart);

            for (let i = 0; i < commonLimit; i++) {
              if (nextRom[i] !== currentRom[i]) {
                changedOffsets.push(i);
                const prevOwner = touchedByteOwner.get(i);
                if (prevOwner && prevOwner.id !== owner.id && conflictOwner === null) {
                  conflictOwner = prevOwner;
                  conflictOffset = i;
                }
              }
            }
            if (nextRom.length > currentRom.length) {
              for (let i = currentRom.length; i < nextFooterStart; i++) {
                changedOffsets.push(i);
                const prevOwner = touchedByteOwner.get(i);
                if (prevOwner && prevOwner.id !== owner.id && conflictOwner === null) {
                  conflictOwner = prevOwner;
                  conflictOffset = i;
                }
              }
            }

            if (conflictOwner !== null) {
              const msg = `Byte overlap conflict with "${conflictOwner.label}" at ${formatHex(conflictOffset)}`;
              buildErrors.push(`"${cm.label}" overlaps "${conflictOwner.label}" at ${formatHex(conflictOffset)}`);
              perCodeMod[cm.id] = {
                entryId: cm.id,
                ok: false,
                message: msg,
              };
              continue;
            }

            for (const off of changedOffsets) {
              touchedByteOwner.set(off, owner);
            }
          }
        } else {
          // IPS patch
          const patchBytes = base64ToBytes(cm.payloadBase64);
          nextRom = wasm.apply_patch(currentRom, patchBytes);
          const currentFooterStart = Math.max(0, currentRom.length - 2);
          const nextFooterStart = Math.max(0, nextRom.length - 2);
          const commonLimit = Math.min(currentRom.length, nextRom.length, currentFooterStart, nextFooterStart);

          for (let i = 0; i < commonLimit; i++) {
            if (nextRom[i] !== currentRom[i]) {
              changedOffsets.push(i);
              const prevOwner = touchedByteOwner.get(i);
              if (prevOwner && prevOwner.id !== owner.id && conflictOwner === null) {
                conflictOwner = prevOwner;
                conflictOffset = i;
              }
            }
          }
          if (nextRom.length > currentRom.length) {
            for (let i = currentRom.length; i < nextFooterStart; i++) {
              changedOffsets.push(i);
              const prevOwner = touchedByteOwner.get(i);
              if (prevOwner && prevOwner.id !== owner.id && conflictOwner === null) {
                conflictOwner = prevOwner;
                conflictOffset = i;
              }
            }
          }

          if (conflictOwner !== null) {
            const msg = `Byte overlap conflict with "${conflictOwner.label}" at ${formatHex(conflictOffset)}`;
            buildErrors.push(`"${cm.label}" overlaps "${conflictOwner.label}" at ${formatHex(conflictOffset)}`);
            perCodeMod[cm.id] = {
              entryId: cm.id,
              ok: false,
              message: msg,
            };
            continue;
          }

          for (const off of changedOffsets) {
            touchedByteOwner.set(off, owner);
          }
        }

        currentRom = nextRom;
        appliedCount++;
        perCodeMod[cm.id] = {
          entryId: cm.id,
          ok: true,
          message: `Applied (${changedOffsets.length.toLocaleString()} B changed)`,
          diffBytes: changedOffsets.length,
        };
      } catch (err) {
        const msg = err instanceof Error ? err.message : String(err);
        buildErrors.push(`${cm.label}: ${msg}`);
        perCodeMod[cm.id] = {
          entryId: cm.id,
          ok: false,
          message: msg,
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

    if (buildErrors.length > 0) {
      setModError(buildErrors.join('; '));
    }

    try {
      const ipsPatch = finalRom.length > 0xffffff ? null : buildIpsPatch(romBytes, finalRom);
      const bpsPatch = buildBps(romBytes, finalRom);
      const totalDiffBytes = countDiffBytes(romBytes, finalRom);

      setBuildResult({
        appliedCount,
        totalEnabled: totalEnabledItems,
        perEdit,
        perCodeMod,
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

        {pendingExample && !pendingExample.applied && (
          <div
            role={pendingExample.error ? 'alert' : 'status'}
            className="ws-kv-item"
            style={{
              marginBottom: '0.85rem',
              borderColor: pendingExample.error
                ? 'rgba(244, 63, 94, 0.55)'
                : 'rgba(56, 189, 248, 0.55)',
              background: pendingExample.error
                ? 'rgba(244, 63, 94, 0.08)'
                : 'rgba(56, 189, 248, 0.08)',
              display: 'flex',
              justifyContent: 'space-between',
              alignItems: 'center',
              gap: '0.75rem',
              flexWrap: 'wrap',
            }}
          >
            <div style={{ fontSize: '0.85rem' }}>
              <strong style={{ color: pendingExample.error ? 'var(--ws-accent-rose)' : 'var(--ws-accent-cyan)' }}>
                {pendingExample.loading
                  ? 'Loading Starter Kit...'
                  : pendingExample.error
                    ? 'Starter Kit Load Error'
                    : 'Starter Kit Pre-Loaded'}
              </strong>{' '}
              &mdash; <strong>{pendingExample.guide.title}</strong>{' '}
              <code style={{ fontSize: '0.78rem' }}>{pendingExample.fileName}</code>
              {!pendingExample.loading && !pendingExample.error && (
                <div className="ws-muted" style={{ fontSize: '0.79rem', marginTop: '0.2rem' }}>
                  {pendingExample.mods.length} {pendingExample.kind === 'codemod' ? 'ASM / hex hunk' : 'BPS patch'}
                  {pendingExample.mods.length === 1 ? '' : 's'} staged. Drop your retail ROM (CRC32{' '}
                  <code>{pendingExample.guide.retailRom.crc32}</code>) in the top dropzone to
                  auto-queue into your Mod Project.
                </div>
              )}
              {pendingExample.error && (
                <div style={{ color: 'var(--ws-accent-rose)', fontSize: '0.79rem', marginTop: '0.2rem' }}>
                  {pendingExample.error}
                </div>
              )}
            </div>
            <button
              type="button"
              className="ws-btn ws-btn--sm"
              onClick={dismissPendingExample}
            >
              Dismiss
            </button>
          </div>
        )}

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
                    {allRomProjects.map((p) => {
                      const cmCount = p.codeMods?.length ?? 0;
                      const summary =
                        cmCount > 0
                          ? `${p.edits.length} asset, ${cmCount} code`
                          : `${p.edits.length} edit${p.edits.length === 1 ? '' : 's'}`;
                      return (
                        <option key={p.id} value={p.id}>
                          {p.name} ({summary})
                        </option>
                      );
                    })}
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

            {/* Code / Hex Mods Panel */}
            <div
              className="ws-kv-item"
              style={{
                marginBottom: '0.85rem',
                display: 'flex',
                flexDirection: 'column',
                gap: '0.65rem',
              }}
              aria-label="Code / Hex Mods"
            >
              <div
                style={{
                  display: 'flex',
                  justifyContent: 'space-between',
                  alignItems: 'center',
                  gap: '0.5rem',
                  flexWrap: 'wrap',
                }}
              >
                <div>
                  <strong style={{ fontSize: '0.9rem' }}>Code / Hex Mods</strong>{' '}
                  <span className="ws-badge ws-badge--info" style={{ marginLeft: '0.25rem' }}>
                    {codeMods.length} queued
                  </span>
                  <div className="ws-muted" style={{ fontSize: '0.78rem', marginTop: '0.15rem' }}>
                    Queue raw hex hunks (with optional <code>expected</code> byte guards), import a{' '}
                    <code>code_mod.json</code> manifest, or attach <code>.bps</code> /{' '}
                    <code>.ips</code> code patches to build one unified ROM/patch alongside asset edits.
                  </div>
                </div>
                <div style={{ display: 'flex', gap: '0.45rem', flexWrap: 'wrap' }}>
                  <input
                    ref={codeModJsonInputRef}
                    type="file"
                    accept=".json,application/json"
                    aria-label="Import code_mod.json"
                    style={{ display: 'none' }}
                    onChange={(e) => {
                      const f = e.target.files?.[0];
                      if (f) void handleImportCodeModJsonFile(f);
                      e.target.value = '';
                    }}
                  />
                  <button
                    type="button"
                    className="ws-btn ws-btn--sm"
                    onClick={() => codeModJsonInputRef.current?.click()}
                  >
                    Import code_mod.json
                  </button>

                  <input
                    ref={codeModPatchInputRef}
                    type="file"
                    accept=".ips,.bps"
                    aria-label="Queue .bps or .ips code patch"
                    style={{ display: 'none' }}
                    onChange={(e) => {
                      const f = e.target.files?.[0];
                      if (f) void handleQueueCodePatchFile(f);
                      e.target.value = '';
                    }}
                  />
                  <button
                    type="button"
                    className="ws-btn ws-btn--sm"
                    onClick={() => codeModPatchInputRef.current?.click()}
                  >
                    Queue .bps / .ips Patch
                  </button>
                </div>
              </div>

              {/* Manual Hex Hunk Form */}
              <div
                style={{
                  display: 'flex',
                  gap: '0.45rem',
                  alignItems: 'center',
                  flexWrap: 'wrap',
                }}
              >
                <input
                  type="text"
                  className="ws-input"
                  aria-label="Code mod label"
                  placeholder="Label (e.g. VWF Hook)"
                  style={{ flex: '1 1 150px', minWidth: 130 }}
                  value={hexLabel}
                  onChange={(e) => setHexLabel(e.target.value)}
                />
                <input
                  type="text"
                  className="ws-input ws-mono"
                  aria-label="Code mod offset"
                  placeholder="Offset (0x0800)"
                  style={{ width: 130 }}
                  value={hexOffset}
                  onChange={(e) => setHexOffset(e.target.value)}
                />
                <input
                  type="text"
                  className="ws-input ws-mono"
                  aria-label="Code mod expected bytes (optional)"
                  placeholder="Expected hex (optional)"
                  style={{ flex: '1 1 160px', minWidth: 140 }}
                  value={hexExpected}
                  onChange={(e) => setHexExpected(e.target.value)}
                />
                <input
                  type="text"
                  className="ws-input ws-mono"
                  aria-label="Code mod replacement bytes"
                  placeholder="Bytes hex (e.g. 90 90 90 90)"
                  style={{ flex: '1 1 180px', minWidth: 150 }}
                  value={hexBytes}
                  onChange={(e) => setHexBytes(e.target.value)}
                  onKeyDown={(e) => {
                    if (e.key === 'Enter') void handleAddManualHexHunk();
                  }}
                />
                <button
                  type="button"
                  className="ws-btn ws-btn--primary ws-btn--sm"
                  onClick={() => void handleAddManualHexHunk()}
                >
                  Add Hex Hunk
                </button>
              </div>

              {/* Queued Code Mods Table */}
              {codeMods.length > 0 && (
                <div className="ws-table-wrap">
                  <table className="ws-table" aria-label="Queued Code / Hex Mods">
                    <thead>
                      <tr>
                        <th>On</th>
                        <th>Label</th>
                        <th>Kind</th>
                        <th>Offset / Guard</th>
                        <th>Payload</th>
                        <th>Status</th>
                        <th></th>
                      </tr>
                    </thead>
                    <tbody>
                      {codeMods.map((cm) => {
                        const step = buildResult?.perCodeMod[cm.id];
                        return (
                          <tr key={cm.id} style={cm.enabled ? undefined : { opacity: 0.55 }}>
                            <td>
                              <input
                                type="checkbox"
                                aria-label={`Toggle code mod ${cm.label}`}
                                checked={cm.enabled}
                                onChange={(e) => void toggleCodeMod(cm.id, e.target.checked)}
                              />
                            </td>
                            <td className="ws-mono">{cm.label}</td>
                            <td>
                              <span className="ws-badge ws-badge--info">
                                {cm.kind === 'raw' ? 'hex' : cm.patchFormat}
                              </span>
                            </td>
                            <td className="ws-mono">
                              {cm.kind === 'raw' ? (
                                <>
                                  {formatHex(cm.offset)}
                                  {cm.expectedHex ? (
                                    <span
                                      className="ws-muted"
                                      style={{ marginLeft: '0.4rem', fontSize: '0.76rem' }}
                                      title={`Expected original bytes: ${formatHexBytesSpaced(cm.expectedHex, 32)}`}
                                    >
                                      expect: {formatHexBytesSpaced(cm.expectedHex, 4)}
                                    </span>
                                  ) : null}
                                </>
                              ) : (
                                <span className="ws-muted">{cm.fileName ?? `${cm.patchFormat} patch`}</span>
                              )}
                            </td>
                            <td className="ws-mono">
                              {cm.kind === 'raw' ? (
                                <>
                                  {formatBytes(Math.floor(cm.bytesHex.length / 2))}{' '}
                                  <span className="ws-muted" style={{ fontSize: '0.76rem' }}>
                                    ({formatHexBytesSpaced(cm.bytesHex, 6)})
                                  </span>
                                </>
                              ) : (
                                formatBytes(getPayloadByteLength(cm.payloadBase64))
                              )}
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
                                  {cm.enabled ? 'Ready' : 'Skipped'}
                                </span>
                              )}
                            </td>
                            <td>
                              <button
                                type="button"
                                className="ws-btn ws-btn--sm"
                                aria-label={`Remove code mod ${cm.label}`}
                                onClick={() => void removeCodeMod(cm.id)}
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
            </div>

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
                disabled={
                  !wasm ||
                  !romBytes ||
                  (enabledEdits.length > 0 && !assetMapRaw) ||
                  totalEnabledItems === 0
                }
                onClick={handleBuildMod}
              >
                Build Mod ({totalEnabledItems} enabled edit{totalEnabledItems === 1 ? '' : 's'})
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
                        IPS: {buildResult.ipsPatch ? formatBytes(buildResult.ipsPatch.length) : 'N/A (>16 MiB)'} &middot; BPS:{' '}
                        {formatBytes(buildResult.bpsPatch.length)} &middot; Checksum{' '}
                        {formatHex(buildResult.origChecksum, 4)} &rarr;{' '}
                        {formatHex(buildResult.finalChecksum, 4)}
                      </span>
                    </div>
                    <div style={{ display: 'flex', gap: '0.5rem', flexWrap: 'wrap' }}>
                      <button
                        type="button"
                        className={`ws-btn ws-btn--sm ${isPartialBuild ? '' : 'ws-btn--primary'}`}
                        disabled={buildResult.appliedCount === 0 || !buildResult.ipsPatch}
                        title={
                          !buildResult.ipsPatch
                            ? 'IPS format does not support ROMs larger than 16 MiB; use BPS instead.'
                            : undefined
                        }
                        onClick={() => {
                          if (!buildResult.ipsPatch) return;
                          downloadBytes(
                            buildResult.ipsPatch,
                            isPartialBuild ? `${modSafeStem}.partial.ips` : `${modSafeStem}.ips`,
                          );
                        }}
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
            aria-label="Apply custom .ips or .bps patch"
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
