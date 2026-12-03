import React, {
  createContext,
  useCallback,
  useContext,
  useEffect,
  useMemo,
  useRef,
  useState,
} from 'react';
import useBaseUrl from '@docusaurus/useBaseUrl';
import {
  fetchAssetMap,
  fetchRomIndex,
  fetchRomMap,
  getAssetEntries,
  getEntryOffset,
  getEntrySize,
  type AssetMapDocument,
  type RomIndexEntry,
  type RomIndexMap,
  type RomMapDocument,
} from '../../lib/dataClient';
import {
  loadSwankitWasm,
  type AssetMapVerifyResult,
  type RomIdentification,
  type SoundDiscoveryResult,
  type SwankitWasmApi,
} from '../../lib/swankitWasm';
import {
  createDefaultModProject,
  deleteProject,
  exportModProjectToJson,
  listProjectsForRom,
  parseImportedModProject,
  saveProject,
  type ModEdit,
  type ModProject,
} from '../../lib/modProjectDb';

export type WorkbenchTab = 'overview' | 'assets' | 'sound' | 'saves' | 'patcher';

export type AssetKindFilter =
  | 'all'
  | 'tiles'
  | 'tilemap'
  | 'palette'
  | 'pcm'
  | 'text'
  | 'table'
  | 'other';

interface LoadedRomRecord {
  bytes: Uint8Array;
  name: string;
  info: RomIdentification;
}

export interface RomSessionState {
  baseUrl: string;
  wasm: SwankitWasmApi | null;
  wasmLoading: boolean;
  wasmError: string | null;

  romIndex: RomIndexMap;
  activeSlug: string | null;
  matchedTitle: RomIndexEntry | null;

  romBytes: Uint8Array | null;
  romName: string | null;
  romInfo: RomIdentification | null;

  assetMapRaw: string | null;
  assetMapDoc: AssetMapDocument | null;
  romMapDoc: RomMapDocument | null;
  verifyResult: AssetMapVerifyResult | null;

  soundDiscovery: SoundDiscoveryResult | null;
  soundDiscoveryError: string | null;
  soundScanning: boolean;
  soundScanned: boolean;
  ensureSoundDiscovery: () => void;

  saveBytes: Uint8Array | null;
  saveName: string | null;

  activeTab: WorkbenchTab;
  setActiveTab: (tab: WorkbenchTab) => void;
  focusOffset: number | null;
  setFocusOffset: (offset: number | null) => void;
  selectedEntryId: string | null;
  setSelectedEntryId: (id: string | null) => void;
  assetKindFilterHint: AssetKindFilter | null;
  setAssetKindFilterHint: (hint: AssetKindFilter | null) => void;

  loadRomFile: (file: File) => Promise<void>;
  loadSaveFile: (file: File, switchToTab?: boolean) => Promise<void>;
  selectSlug: (slug: string | null) => Promise<void>;
  jumpToOffset: (offset: number) => void;
  jumpToAssetEntry: (entryId: string) => void;
  clearRom: () => void;
  clearSave: () => void;
  statusMessage: string | null;
  errorMessage: string | null;

  modProject: ModProject | null;
  allRomProjects: ModProject[];
  modProjectsLoading: boolean;
  queueModEdit: (edit: Omit<ModEdit, 'updatedAt'> & { updatedAt?: number }) => Promise<void>;
  toggleModEdit: (entryId: string, enabled?: boolean) => Promise<void>;
  removeModEdit: (entryId: string) => Promise<void>;
  renameModProject: (name: string) => Promise<void>;
  createNewModProject: (name?: string) => Promise<ModProject | null>;
  switchModProject: (id: string) => Promise<void>;
  deleteModProject: (id: string) => Promise<void>;
  importModProject: (jsonText: string) => Promise<ModProject>;
  exportModProjectJson: () => string | null;
}

const RomSessionContext = createContext<RomSessionState | null>(null);

function rememberActiveProjectId(romSha: string, projectId: string): void {
  if (typeof window === 'undefined') return;
  try {
    window.localStorage.setItem(`ws-mod-active:${romSha}`, projectId);
  } catch {
    // Ignore storage quota / privacy mode errors
  }
}

function readRememberedProjectId(romSha: string): string | null {
  if (typeof window === 'undefined') return null;
  try {
    return window.localStorage.getItem(`ws-mod-active:${romSha}`);
  } catch {
    return null;
  }
}

function upsertProjectList(list: ModProject[], project: ModProject): ModProject[] {
  const next = list.filter((p) => p.id !== project.id);
  next.unshift(project);
  next.sort((a, b) => b.updatedAt - a.updatedAt);
  return next;
}

async function computeSha256Hex(bytes: Uint8Array): Promise<string> {
  const copy = new Uint8Array(bytes.byteLength);
  copy.set(bytes);
  const digest = await crypto.subtle.digest('SHA-256', copy.buffer);
  return Array.from(new Uint8Array(digest))
    .map((b) => b.toString(16).padStart(2, '0'))
    .join('');
}

function parseOffsetParam(raw: string | null): number | null {
  if (!raw) return null;
  const trimmed = raw.trim();
  const parsed = trimmed.startsWith('0x') || trimmed.startsWith('0X')
    ? Number.parseInt(trimmed.slice(2), 16)
    : Number.parseInt(trimmed, 10);
  return Number.isFinite(parsed) && parsed >= 0 ? parsed : null;
}

export function RomSessionProvider({
  children,
}: {
  children: React.ReactNode;
}): React.ReactElement {
  const baseUrl = useBaseUrl('/');

  const [wasm, setWasm] = useState<SwankitWasmApi | null>(null);
  const [wasmLoading, setWasmLoading] = useState(true);
  const [wasmError, setWasmError] = useState<string | null>(null);

  const [romIndex, setRomIndex] = useState<RomIndexMap>({});
  const [activeSlug, setActiveSlug] = useState<string | null>(null);
  const [matchedTitle, setMatchedTitle] = useState<RomIndexEntry | null>(null);

  const [loadedRom, setLoadedRom] = useState<LoadedRomRecord | null>(null);
  const romBytes = loadedRom?.bytes ?? null;
  const romName = loadedRom?.name ?? null;
  const romInfo = loadedRom?.info ?? null;

  const [assetMapRaw, setAssetMapRaw] = useState<string | null>(null);
  const [assetMapDoc, setAssetMapDoc] = useState<AssetMapDocument | null>(null);
  const [romMapDoc, setRomMapDoc] = useState<RomMapDocument | null>(null);
  const [verifyResult, setVerifyResult] = useState<AssetMapVerifyResult | null>(null);
  const loadSeqRef = useRef(0);

  const [soundDiscovery, setSoundDiscovery] = useState<SoundDiscoveryResult | null>(null);
  const [soundDiscoveryError, setSoundDiscoveryError] = useState<string | null>(null);
  const [soundScanning, setSoundScanning] = useState(false);
  const [soundScannedSha, setSoundScannedSha] = useState<string | null>(null);
  const soundCacheRef = useRef<
    Map<string, { result: SoundDiscoveryResult | null; error: string | null }>
  >(new Map());
  const soundScanSeqRef = useRef(0);
  const soundInFlightShaRef = useRef<string | null>(null);

  const [saveBytes, setSaveBytes] = useState<Uint8Array | null>(null);
  const [saveName, setSaveName] = useState<string | null>(null);

  const [activeTab, setActiveTab] = useState<WorkbenchTab>('overview');
  const [focusOffset, setFocusOffset] = useState<number | null>(null);
  const [selectedEntryId, setSelectedEntryId] = useState<string | null>(null);
  const [assetKindFilterHint, setAssetKindFilterHint] = useState<AssetKindFilter | null>(null);
  const [statusMessage, setStatusMessage] = useState<string | null>(null);
  const [errorMessage, setErrorMessage] = useState<string | null>(null);

  const [modProject, setModProject] = useState<ModProject | null>(null);
  const [allRomProjects, setAllRomProjects] = useState<ModProject[]>([]);
  const [modProjectsLoading, setModProjectsLoading] = useState(false);
  const modProjectRef = useRef<ModProject | null>(null);
  modProjectRef.current = modProject;
  const allRomProjectsRef = useRef<ModProject[]>([]);
  allRomProjectsRef.current = allRomProjects;
  const modLoadSeqRef = useRef(0);

  const loadTitleData = useCallback(
    async (slug: string, currentRom?: Uint8Array | null, currentWasm?: SwankitWasmApi | null) => {
      const seq = ++loadSeqRef.current;
      const [assetRes, mapRes] = await Promise.all([
        fetchAssetMap(slug, baseUrl),
        fetchRomMap(slug, baseUrl),
      ]);
      if (seq !== loadSeqRef.current) return;

      setAssetMapRaw(assetRes?.raw ?? null);
      setAssetMapDoc(assetRes?.doc ?? null);
      setRomMapDoc(mapRes ?? null);

      const activeRom = currentRom !== undefined ? currentRom : romBytes;
      const activeWasm = currentWasm !== undefined ? currentWasm : wasm;
      if (activeRom && activeWasm && assetRes?.raw) {
        try {
          setVerifyResult(activeWasm.verify_asset_map(activeRom, assetRes.raw));
        } catch {
          setVerifyResult(null);
        }
      } else {
        setVerifyResult(null);
      }
    },
    [baseUrl, romBytes, wasm],
  );

  // Initialize WASM, rom-index.json, and URL query params (?title=&offset=)
  useEffect(() => {
    let active = true;
    const params = new URLSearchParams(window.location.search);
    const titleParam = params.get('title');
    const offsetParam = parseOffsetParam(params.get('offset'));
    const tabParam = params.get('tab') as WorkbenchTab | null;

    if (offsetParam !== null) {
      setFocusOffset(offsetParam);
    }
    if (tabParam && ['overview', 'assets', 'sound', 'saves', 'patcher'].includes(tabParam)) {
      setActiveTab(tabParam);
    }

    loadSwankitWasm(baseUrl)
      .then((api) => {
        if (!active) return;
        setWasm(api);
        setWasmError(null);
      })
      .catch((err) => {
        if (!active) return;
        setWasmError(err instanceof Error ? err.message : String(err));
      })
      .finally(() => {
        if (active) setWasmLoading(false);
      });

    fetchRomIndex(baseUrl).then((idx) => {
      if (!active) return;
      setRomIndex(idx);
      if (titleParam) {
        setActiveSlug(titleParam);
        const bySlug = Object.values(idx).find((e) => e.slug === titleParam) ?? null;
        if (bySlug) setMatchedTitle(bySlug);
        void loadTitleData(titleParam, null, null);
      }
    });

    return () => {
      active = false;
    };
  }, [baseUrl]); // eslint-disable-line react-hooks/exhaustive-deps

  const selectSlug = useCallback(
    async (slug: string | null) => {
      setActiveSlug(slug);
      setSelectedEntryId(null);
      if (!slug) {
        loadSeqRef.current += 1;
        setMatchedTitle(null);
        setAssetMapRaw(null);
        setAssetMapDoc(null);
        setRomMapDoc(null);
        setVerifyResult(null);
        return;
      }
      const entry = Object.values(romIndex).find((e) => e.slug === slug) ?? null;
      setMatchedTitle(entry);
      await loadTitleData(slug);
    },
    [loadTitleData, romIndex],
  );

  const loadRomFile = useCallback(
    async (file: File) => {
      setErrorMessage(null);
      setSelectedEntryId(null);
      setStatusMessage(`Reading ${file.name} locally...`);
      try {
        const bytes = new Uint8Array(await file.arrayBuffer());

        let info: RomIdentification;
        let activeWasm = wasm;
        if (!activeWasm && !wasmError) {
          try {
            activeWasm = await loadSwankitWasm(baseUrl);
            setWasm(activeWasm);
          } catch {
            // Handled below via fallback
          }
        }

        if (activeWasm) {
          info = activeWasm.identify_rom(bytes);
        } else {
          const sha256 = await computeSha256Hex(bytes);
          info = { sha256, size: bytes.length };
        }
        setLoadedRom({ bytes, name: file.name, info });

        const sha = (info.sha256 ?? '').toLowerCase();
        const activeIndex = Object.keys(romIndex).length > 0 ? romIndex : await fetchRomIndex(baseUrl);
        if (Object.keys(romIndex).length === 0 && Object.keys(activeIndex).length > 0) {
          setRomIndex(activeIndex);
        }
        const matched = sha ? activeIndex[sha] ?? null : null;
        if (matched) {
          setMatchedTitle(matched);
          setActiveSlug(matched.slug);
          await loadTitleData(matched.slug, bytes, activeWasm);
          setStatusMessage(
            `Detected: ${matched.title} (${matched.asset_count ?? 'mapped'} assets${matched.has_save_def ? ', save editor available' : ''})`,
          );
        } else if (activeSlug) {
          setMatchedTitle(null);
          await loadTitleData(activeSlug, bytes, activeWasm);
          setStatusMessage(
            `Loaded ${file.name} (${bytes.length.toLocaleString()} B). SHA-256 not in rom-index.json; using selected title "${activeSlug}".`,
          );
        } else {
          setMatchedTitle(null);
          setVerifyResult(null);
          setStatusMessage(
            `Loaded ${file.name} (${bytes.length.toLocaleString()} B, SHA-256 ${sha.slice(0, 12)}...).`,
          );
        }
      } catch (err) {
        setErrorMessage(err instanceof Error ? err.message : String(err));
        setStatusMessage(null);
      }
    },
    [activeSlug, baseUrl, loadTitleData, romIndex, wasm, wasmError],
  );

  const loadSaveFile = useCallback(async (file: File, switchToTab = false) => {
    setErrorMessage(null);
    try {
      const bytes = new Uint8Array(await file.arrayBuffer());
      setSaveBytes(bytes);
      setSaveName(file.name);
      setStatusMessage(`Loaded save file ${file.name} (${bytes.length.toLocaleString()} B) locally.`);
      if (switchToTab) {
        setActiveTab('saves');
      }
    } catch (err) {
      setErrorMessage(err instanceof Error ? err.message : String(err));
    }
  }, []);

  const jumpToOffset = useCallback(
    (offset: number) => {
      setFocusOffset(offset);
      const entries = getAssetEntries(assetMapDoc);
      if (entries.length > 0) {
        const containing = entries.find((e) => {
          const start = getEntryOffset(e);
          const size = Math.max(1, getEntrySize(e));
          return offset >= start && offset < start + size;
        });
        if (containing) {
          setSelectedEntryId(containing.id);
        } else {
          // Pick closest entry in the same 64 KiB bank
          const bankStart = offset & ~0xffff;
          const bankEnd = bankStart + 0x10000;
          const inBank = entries.find((e) => {
            const o = getEntryOffset(e);
            return o >= bankStart && o < bankEnd;
          });
          if (inBank) setSelectedEntryId(inBank.id);
        }
      }
      setActiveTab('assets');
    },
    [assetMapDoc],
  );

  const currentRomSha = (loadedRom?.info.sha256 ?? '').trim().toLowerCase();
  const soundScanned = !currentRomSha || soundScannedSha === currentRomSha;

  // Reset or hydrate cached sound discovery whenever the loaded ROM changes
  useEffect(() => {
    soundScanSeqRef.current += 1;
    soundInFlightShaRef.current = null;
    if (!loadedRom) {
      setSoundDiscovery(null);
      setSoundDiscoveryError(null);
      setSoundScanning(false);
      setSoundScannedSha(null);
      return;
    }
    const cacheKey = (loadedRom.info.sha256 ?? '').trim().toLowerCase();
    if (!cacheKey) {
      setSoundDiscovery(null);
      setSoundDiscoveryError(null);
      setSoundScanning(false);
      setSoundScannedSha(null);
      return;
    }
    const cached = soundCacheRef.current.get(cacheKey);
    if (cached) {
      setSoundDiscovery(cached.result);
      setSoundDiscoveryError(cached.error);
      setSoundScanning(false);
      setSoundScannedSha(cacheKey);
    } else {
      setSoundDiscovery(null);
      setSoundDiscoveryError(null);
      setSoundScanning(false);
      setSoundScannedSha(null);
    }
  }, [loadedRom]);

  const ensureSoundDiscovery = useCallback(() => {
    if (!loadedRom || !wasm) return;
    const cacheKey = (loadedRom.info.sha256 ?? '').trim().toLowerCase();
    if (!cacheKey) {
      setSoundDiscovery(null);
      setSoundDiscoveryError(null);
      setSoundScanning(false);
      setSoundScannedSha(null);
      return;
    }
    const cached = soundCacheRef.current.get(cacheKey);
    if (cached) {
      setSoundDiscovery(cached.result);
      setSoundDiscoveryError(cached.error);
      setSoundScanning(false);
      setSoundScannedSha(cacheKey);
      return;
    }
    if (soundInFlightShaRef.current === cacheKey) {
      return;
    }

    const seq = ++soundScanSeqRef.current;
    soundInFlightShaRef.current = cacheKey;
    setSoundScanning(true);
    const romSnapshot = loadedRom.bytes;
    const wasmSnapshot = wasm;

    const run = async () => {
      await new Promise<void>((resolve) =>
        requestAnimationFrame(() => {
          setTimeout(resolve, 0);
        }),
      );
      if (seq !== soundScanSeqRef.current) return;
      try {
        const result = wasmSnapshot.discover_sound_tracks(romSnapshot);
        if (seq !== soundScanSeqRef.current) return;
        soundCacheRef.current.set(cacheKey, { result, error: null });
        setSoundDiscovery(result);
        setSoundDiscoveryError(null);
        setSoundScannedSha(cacheKey);
      } catch (err) {
        if (seq !== soundScanSeqRef.current) return;
        const msg = err instanceof Error ? err.message : String(err);
        soundCacheRef.current.set(cacheKey, { result: null, error: msg });
        setSoundDiscovery(null);
        setSoundDiscoveryError(msg);
        setSoundScannedSha(cacheKey);
      } finally {
        if (seq === soundScanSeqRef.current) {
          soundInFlightShaRef.current = null;
          setSoundScanning(false);
        }
      }
    };
    void run();
  }, [loadedRom, wasm]);

  // Lazily discover sound tracks only when the Sound Player tab is active
  useEffect(() => {
    if (activeTab !== 'sound') return;
    ensureSoundDiscovery();
    return () => {
      if (soundInFlightShaRef.current !== null) {
        soundScanSeqRef.current += 1;
        soundInFlightShaRef.current = null;
        setSoundScanning(false);
      }
    };
  }, [activeTab, ensureSoundDiscovery]);

  useEffect(() => {
    return () => {
      soundScanSeqRef.current += 1;
      soundInFlightShaRef.current = null;
    };
  }, []);

  // Hydrate Mod Projects from IndexedDB whenever the loaded ROM changes
  useEffect(() => {
    const seq = ++modLoadSeqRef.current;
    if (!currentRomSha) {
      setModProject(null);
      setAllRomProjects([]);
      setModProjectsLoading(false);
      return;
    }

    setModProjectsLoading(true);
    const slugHint = matchedTitle?.slug ?? activeSlug ?? null;
    listProjectsForRom(currentRomSha)
      .then((projects) => {
        if (seq !== modLoadSeqRef.current) return;
        if (projects.length > 0) {
          const rememberedId = readRememberedProjectId(currentRomSha);
          const active =
            (rememberedId && projects.find((p) => p.id === rememberedId)) || projects[0];
          setAllRomProjects(projects);
          setModProject(active);
        } else {
          const fresh = createDefaultModProject(currentRomSha, slugHint);
          setAllRomProjects([fresh]);
          setModProject(fresh);
        }
      })
      .finally(() => {
        if (seq === modLoadSeqRef.current) {
          setModProjectsLoading(false);
        }
      });
  }, [currentRomSha]); // eslint-disable-line react-hooks/exhaustive-deps

  const jumpToAssetEntry = useCallback((entryId: string) => {
    setSelectedEntryId(entryId);
    setActiveTab('assets');
  }, []);

  const ensureActiveModProject = useCallback((): ModProject | null => {
    if (modProjectRef.current) return modProjectRef.current;
    if (!currentRomSha) return null;
    const fresh = createDefaultModProject(
      currentRomSha,
      matchedTitle?.slug ?? activeSlug ?? null,
    );
    modProjectRef.current = fresh;
    setModProject(fresh);
    setAllRomProjects((prev) => upsertProjectList(prev, fresh));
    return fresh;
  }, [activeSlug, currentRomSha, matchedTitle]);

  const persistAndSetModProject = useCallback(async (project: ModProject): Promise<ModProject> => {
    const saved = await saveProject(project);
    modProjectRef.current = saved;
    setModProject(saved);
    setAllRomProjects((prev) => upsertProjectList(prev, saved));
    if (saved.romSha256) {
      rememberActiveProjectId(saved.romSha256, saved.id);
    }
    return saved;
  }, []);

  const queueModEdit = useCallback(
    async (edit: Omit<ModEdit, 'updatedAt'> & { updatedAt?: number }) => {
      const base = ensureActiveModProject();
      if (!base) return;
      const stamped: ModEdit = {
        ...edit,
        updatedAt: edit.updatedAt ?? Date.now(),
      };
      const existingIdx = base.edits.findIndex((e) => e.entryId === stamped.entryId);
      const nextEdits =
        existingIdx >= 0
          ? base.edits.map((e, i) => (i === existingIdx ? stamped : e))
          : [...base.edits, stamped];
      await persistAndSetModProject({
        ...base,
        titleSlug: base.titleSlug ?? matchedTitle?.slug ?? activeSlug ?? null,
        edits: nextEdits,
      });
    },
    [activeSlug, ensureActiveModProject, matchedTitle, persistAndSetModProject],
  );

  const toggleModEdit = useCallback(
    async (entryId: string, enabled?: boolean) => {
      const base = modProjectRef.current;
      if (!base) return;
      const nextEdits = base.edits.map((e) =>
        e.entryId === entryId
          ? { ...e, enabled: enabled !== undefined ? enabled : !e.enabled }
          : e,
      );
      await persistAndSetModProject({ ...base, edits: nextEdits });
    },
    [persistAndSetModProject],
  );

  const removeModEdit = useCallback(
    async (entryId: string) => {
      const base = modProjectRef.current;
      if (!base) return;
      const nextEdits = base.edits.filter((e) => e.entryId !== entryId);
      await persistAndSetModProject({ ...base, edits: nextEdits });
    },
    [persistAndSetModProject],
  );

  const renameModProject = useCallback(
    async (name: string) => {
      const trimmed = name.trim();
      if (!trimmed) return;
      const base = ensureActiveModProject();
      if (!base) return;
      await persistAndSetModProject({ ...base, name: trimmed });
    },
    [ensureActiveModProject, persistAndSetModProject],
  );

  const createNewModProject = useCallback(
    async (name?: string): Promise<ModProject | null> => {
      if (!currentRomSha) return null;
      const slugHint = matchedTitle?.slug ?? activeSlug ?? null;
      const fresh = createDefaultModProject(currentRomSha, slugHint, name);
      return persistAndSetModProject(fresh);
    },
    [activeSlug, currentRomSha, matchedTitle, persistAndSetModProject],
  );

  const switchModProject = useCallback(async (id: string) => {
    const found = allRomProjectsRef.current.find((p) => p.id === id);
    if (!found) return;
    modProjectRef.current = found;
    setModProject(found);
    if (found.romSha256) {
      rememberActiveProjectId(found.romSha256, found.id);
    }
  }, []);

  const deleteModProject = useCallback(
    async (id: string) => {
      await deleteProject(id);
      const remaining = allRomProjectsRef.current.filter((p) => p.id !== id);
      if (remaining.length > 0) {
        setAllRomProjects(remaining);
        if (modProjectRef.current?.id === id) {
          const nextActive = remaining[0];
          modProjectRef.current = nextActive;
          setModProject(nextActive);
          if (nextActive.romSha256) {
            rememberActiveProjectId(nextActive.romSha256, nextActive.id);
          }
        }
      } else if (currentRomSha) {
        const fresh = createDefaultModProject(
          currentRomSha,
          matchedTitle?.slug ?? activeSlug ?? null,
        );
        modProjectRef.current = fresh;
        setAllRomProjects([fresh]);
        setModProject(fresh);
      } else {
        modProjectRef.current = null;
        setAllRomProjects([]);
        setModProject(null);
      }
    },
    [activeSlug, currentRomSha, matchedTitle],
  );

  const importModProject = useCallback(
    async (jsonText: string): Promise<ModProject> => {
      const parsed = parseImportedModProject(
        jsonText,
        currentRomSha || undefined,
        matchedTitle?.slug ?? activeSlug ?? undefined,
      );
      return persistAndSetModProject(parsed);
    },
    [activeSlug, currentRomSha, matchedTitle, persistAndSetModProject],
  );

  const exportModProjectJson = useCallback((): string | null => {
    const current = modProjectRef.current;
    if (!current) return null;
    return exportModProjectToJson(current);
  }, []);

  const clearRom = useCallback(() => {
    soundScanSeqRef.current += 1;
    soundInFlightShaRef.current = null;
    modLoadSeqRef.current += 1;
    setLoadedRom(null);
    setSelectedEntryId(null);
    setVerifyResult(null);
    setSoundDiscovery(null);
    setSoundDiscoveryError(null);
    setSoundScanning(false);
    setSoundScannedSha(null);
    setModProject(null);
    setAllRomProjects([]);
    setModProjectsLoading(false);
    setStatusMessage(null);
  }, []);

  const clearSave = useCallback(() => {
    setSaveBytes(null);
    setSaveName(null);
  }, []);

  const value = useMemo<RomSessionState>(
    () => ({
      baseUrl,
      wasm,
      wasmLoading,
      wasmError,
      romIndex,
      activeSlug,
      matchedTitle,
      romBytes,
      romName,
      romInfo,
      assetMapRaw,
      assetMapDoc,
      romMapDoc,
      verifyResult,
      soundDiscovery,
      soundDiscoveryError,
      soundScanning,
      soundScanned,
      ensureSoundDiscovery,
      saveBytes,
      saveName,
      activeTab,
      setActiveTab,
      focusOffset,
      setFocusOffset,
      selectedEntryId,
      setSelectedEntryId,
      assetKindFilterHint,
      setAssetKindFilterHint,
      loadRomFile,
      loadSaveFile,
      selectSlug,
      jumpToOffset,
      jumpToAssetEntry,
      clearRom,
      clearSave,
      statusMessage,
      errorMessage,
      modProject,
      allRomProjects,
      modProjectsLoading,
      queueModEdit,
      toggleModEdit,
      removeModEdit,
      renameModProject,
      createNewModProject,
      switchModProject,
      deleteModProject,
      importModProject,
      exportModProjectJson,
    }),
    [
      activeSlug,
      activeTab,
      allRomProjects,
      assetKindFilterHint,
      assetMapDoc,
      assetMapRaw,
      baseUrl,
      clearRom,
      clearSave,
      createNewModProject,
      deleteModProject,
      ensureSoundDiscovery,
      errorMessage,
      exportModProjectJson,
      focusOffset,
      importModProject,
      jumpToAssetEntry,
      jumpToOffset,
      loadRomFile,
      loadSaveFile,
      matchedTitle,
      modProject,
      modProjectsLoading,
      queueModEdit,
      removeModEdit,
      renameModProject,
      romBytes,
      romIndex,
      romInfo,
      romMapDoc,
      romName,
      saveBytes,
      saveName,
      selectSlug,
      selectedEntryId,
      soundDiscovery,
      soundDiscoveryError,
      soundScanned,
      soundScanning,
      statusMessage,
      switchModProject,
      toggleModEdit,
      verifyResult,
      wasm,
      wasmError,
      wasmLoading,
    ],
  );

  return (
    <RomSessionContext.Provider value={value}>
      {children}
    </RomSessionContext.Provider>
  );
}

export function useRomSession(): RomSessionState {
  const ctx = useContext(RomSessionContext);
  if (!ctx) {
    throw new Error('useRomSession must be used inside RomSessionProvider');
  }
  return ctx;
}
