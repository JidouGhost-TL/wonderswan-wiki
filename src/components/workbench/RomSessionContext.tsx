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
  normalizeBaseUrl,
  type AssetMapVerifyResult,
  type RomIdentification,
  type SoundDiscoveryResult,
  type SwankitWasmApi,
} from '../../lib/swankitWasm';
import {
  MAX_CODE_MODS,
  bytesToBase64,
  createDefaultModProject,
  deleteProject,
  exportModProjectToJson,
  generateProjectId,
  listProjectsForRom,
  parseCodeModsManifestJson,
  parseImportedModProject,
  saveProject,
  type ModCodeMod,
  type ModCodeModPatch,
  type ModCodeModRaw,
  type ModEdit,
  type ModProject,
} from '../../lib/modProjectDb';
import { getGuideBySlug, type TranslationGuideMeta } from '../../data/translationGuides';

export type NewModCodeModInput =
  | (Omit<ModCodeModRaw, 'id' | 'updatedAt'> & { id?: string; updatedAt?: number })
  | (Omit<ModCodeModPatch, 'id' | 'updatedAt'> & { id?: string; updatedAt?: number });

export type WorkbenchTab = 'overview' | 'assets' | 'sound' | 'saves' | 'patcher';

export type AssetKindFilter =
  | 'all'
  | 'tiles'
  | 'tilemap'
  | 'palette'
  | 'pcm'
  | 'text'
  | 'table'
  | 'schema'
  | 'other';

interface LoadedRomRecord {
  bytes: Uint8Array;
  name: string;
  info: RomIdentification;
}

export interface MergeModResult {
  added: number;
  skippedConflicts: string[];
  unchanged: number;
  totalImported: number;
  project: ModProject;
}

export interface PendingExampleStarterKit {
  guide: TranslationGuideMeta;
  kind: 'codemod' | 'bps';
  fileName: string;
  loading: boolean;
  error: string | null;
  mods: NewModCodeModInput[];
  applied: boolean;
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
  customAssetMapName: string | null;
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
  replaceSaveBytes: (bytes: Uint8Array) => void;
  loadCustomAssetMap: (file: File) => Promise<void>;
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
  addCodeMods: (mods: NewModCodeModInput[]) => Promise<void>;
  toggleCodeMod: (id: string, enabled?: boolean) => Promise<void>;
  removeCodeMod: (id: string) => Promise<void>;
  renameModProject: (name: string) => Promise<void>;
  createNewModProject: (name?: string) => Promise<ModProject | null>;
  switchModProject: (id: string) => Promise<void>;
  deleteModProject: (id: string) => Promise<void>;
  importModProject: (jsonText: string, allowRomMismatch?: boolean) => Promise<ModProject>;
  mergeModProject: (jsonText: string, allowRomMismatch?: boolean) => Promise<MergeModResult>;
  exportModProjectJson: () => string | null;
  pendingExample: PendingExampleStarterKit | null;
  dismissPendingExample: () => void;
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

function codeModDedupKey(m: ModCodeMod | NewModCodeModInput): string {
  return m.kind === 'raw'
    ? `raw:${m.label}:${m.offset}:${m.bytesHex}:${m.expectedHex ?? ''}`
    : `patch:${m.label}:${m.patchFormat}:${m.payloadBase64}`;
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
  const [customAssetMapName, setCustomAssetMapName] = useState<string | null>(null);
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
  const [pendingExample, setPendingExample] = useState<PendingExampleStarterKit | null>(null);
  const pendingExampleRef = useRef<PendingExampleStarterKit | null>(null);
  pendingExampleRef.current = pendingExample;
  const modProjectRef = useRef<ModProject | null>(null);
  modProjectRef.current = modProject;
  const allRomProjectsRef = useRef<ModProject[]>([]);
  allRomProjectsRef.current = allRomProjects;
  const modLoadSeqRef = useRef(0);
  const modMutationQueueRef = useRef<Promise<unknown>>(Promise.resolve());
  const matchedTitleRef = useRef<RomIndexEntry | null>(null);
  matchedTitleRef.current = matchedTitle;
  const activeSlugRef = useRef<string | null>(null);
  activeSlugRef.current = activeSlug;
  const slugSourceRef = useRef<'manual' | 'matched' | null>(null);
  const currentRomShaRef = useRef<string>('');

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
      setCustomAssetMapName(null);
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

  // Initialize WASM, rom-index.json, and URL query params (?title=&offset=&tab=&example=&exampleKind=)
  useEffect(() => {
    let active = true;
    const params = new URLSearchParams(window.location.search);
    const titleParam = params.get('title');
    const offsetParam = parseOffsetParam(params.get('offset'));
    const tabParam = params.get('tab') as WorkbenchTab | null;
    const exampleParam = params.get('example');
    const exampleKindParam = params.get('exampleKind')?.trim().toLowerCase() ?? '';
    const exampleGuide = getGuideBySlug(exampleParam);

    if (offsetParam !== null) {
      setFocusOffset(offsetParam);
    }
    if (tabParam && ['overview', 'assets', 'sound', 'saves', 'patcher'].includes(tabParam)) {
      setActiveTab(tabParam);
    } else if (exampleGuide) {
      setActiveTab('patcher');
    } else if (offsetParam !== null) {
      setActiveTab('assets');
    }

    // Strip ?example= / &exampleKind= from URL so reloads do not re-trigger pre-loading
    if (params.has('example') || params.has('exampleKind')) {
      const cleaned = new URLSearchParams(window.location.search);
      cleaned.delete('example');
      cleaned.delete('exampleKind');
      const qs = cleaned.toString();
      const nextUrl = `${window.location.pathname}${qs ? `?${qs}` : ''}${window.location.hash}`;
      try {
        window.history.replaceState(null, '', nextUrl);
      } catch {
        // Ignore history API restrictions
      }
    }

    // Fetch allowlisted guide starter kit if ?example=<slug> matched a known guide
    if (exampleGuide) {
      const useCodeMod =
        exampleKindParam === 'bps'
          ? false
          : exampleKindParam === 'codemod'
            ? Boolean(exampleGuide.halfWidthKit?.codeMod)
            : Boolean(exampleGuide.halfWidthKit?.codeMod);
      const kind: 'codemod' | 'bps' = useCodeMod ? 'codemod' : 'bps';
      const targetMeta = useCodeMod
        ? exampleGuide.halfWidthKit!.codeMod
        : exampleKindParam === 'bps' && exampleGuide.halfWidthKit?.hookBps
          ? exampleGuide.halfWidthKit.hookBps
          : exampleGuide.patch;
      const targetUrl = `${normalizeBaseUrl(baseUrl)}${targetMeta.path.replace(/^\/+/, '')}`;

      setPendingExample({
        guide: exampleGuide,
        kind,
        fileName: targetMeta.file,
        loading: true,
        error: null,
        mods: [],
        applied: false,
      });

      fetch(targetUrl)
        .then(async (res) => {
          if (!res.ok) {
            throw new Error(`Failed to fetch starter kit "${targetMeta.file}" (HTTP ${res.status}).`);
          }
          if (kind === 'codemod') {
            const text = await res.text();
            const parsed = parseCodeModsManifestJson(text);
            return parsed as NewModCodeModInput[];
          }
          const bytes = new Uint8Array(await res.arrayBuffer());
          const label = targetMeta.file.replace(/\.(bps|ips)$/i, '') || targetMeta.file;
          return [
            {
              kind: 'patch',
              label,
              patchFormat: 'bps',
              fileName: targetMeta.file,
              payloadBase64: bytesToBase64(bytes),
              enabled: true,
              note: `Starter kit from ${exampleGuide.title} guide`,
            } as NewModCodeModInput,
          ];
        })
        .then((mods) => {
          if (!active) return;
          setPendingExample((prev) =>
            prev
              ? {
                  ...prev,
                  loading: false,
                  error: null,
                  mods,
                }
              : null,
          );
        })
        .catch((err) => {
          if (!active) return;
          setPendingExample((prev) =>
            prev
              ? {
                  ...prev,
                  loading: false,
                  error: err instanceof Error ? err.message : String(err),
                }
              : null,
          );
        });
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
      const effectiveTitle = titleParam ?? exampleGuide?.titleSlug ?? null;
      if (effectiveTitle) {
        slugSourceRef.current = 'manual';
        setActiveSlug(effectiveTitle);
        const bySlug = Object.values(idx).find((e) => e.slug === effectiveTitle) ?? null;
        if (bySlug) setMatchedTitle(bySlug);
        void loadTitleData(effectiveTitle, null, null);
      }
    });

    return () => {
      active = false;
    };
  }, [baseUrl]); // eslint-disable-line react-hooks/exhaustive-deps

  const selectSlug = useCallback(
    async (slug: string | null) => {
      slugSourceRef.current = slug ? 'manual' : null;
      setActiveSlug(slug);
      setSelectedEntryId(null);
      if (!slug) {
        loadSeqRef.current += 1;
        setMatchedTitle(null);
        setAssetMapRaw(null);
        setAssetMapDoc(null);
        setCustomAssetMapName(null);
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
          slugSourceRef.current = 'matched';
          setMatchedTitle(matched);
          setActiveSlug(matched.slug);
          await loadTitleData(matched.slug, bytes, activeWasm);
          const hasSaveDef = Boolean(matched.save_def_id || matched.has_save_def);
          setStatusMessage(
            `Detected: ${matched.title} (${matched.asset_count ?? 'mapped'} assets${hasSaveDef ? ', save editor available' : ''})`,
          );
        } else if (activeSlug && slugSourceRef.current === 'manual') {
          setMatchedTitle(null);
          await loadTitleData(activeSlug, bytes, activeWasm);
          setStatusMessage(
            `Loaded ${file.name} (${bytes.length.toLocaleString()} B). SHA-256 not in rom-index.json; using selected title "${activeSlug}".`,
          );
        } else {
          loadSeqRef.current += 1;
          slugSourceRef.current = null;
          setMatchedTitle(null);
          setActiveSlug(null);
          setAssetMapRaw(null);
          setAssetMapDoc(null);
          setCustomAssetMapName(null);
          setRomMapDoc(null);
          setVerifyResult(null);
          setFocusOffset(null);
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

  const loadCustomAssetMap = useCallback(
    async (file: File) => {
      setErrorMessage(null);
      try {
        const raw = await file.text();
        let parsed: unknown;
        try {
          parsed = JSON.parse(raw);
        } catch (err) {
          throw new Error(
            `Invalid JSON in ${file.name}: ${err instanceof Error ? err.message : String(err)}`,
          );
        }
        if (!parsed || typeof parsed !== 'object') {
          throw new Error(`Invalid asset map in ${file.name}: expected a JSON object.`);
        }
        const doc = parsed as AssetMapDocument & {
          media?: { fingerprint?: { rom_sha256?: string } };
        };
        const entries = getAssetEntries(doc);
        if (entries.length === 0) {
          throw new Error(
            `${file.name} contains no entries/assets (expected formatkit.asset-map.v1 or swankit asset map).`,
          );
        }

        loadSeqRef.current += 1;
        setAssetMapRaw(raw);
        setAssetMapDoc(doc);
        setCustomAssetMapName(file.name);
        setSelectedEntryId(null);

        const mapSha = doc.media?.fingerprint?.rom_sha256?.trim().toLowerCase();
        const loadedSha = currentRomShaRef.current;
        const shaMismatch = Boolean(mapSha && loadedSha && mapSha !== loadedSha);

        if (romBytes && wasm) {
          try {
            setVerifyResult(wasm.verify_asset_map(romBytes, raw));
          } catch {
            setVerifyResult(null);
          }
        } else {
          setVerifyResult(null);
        }

        setStatusMessage(
          shaMismatch
            ? `Loaded custom asset map "${file.name}" (${entries.length} entries). Note: map rom_sha256 (${mapSha?.slice(0, 12)}...) differs from loaded ROM (${loadedSha.slice(0, 12)}...).`
            : `Loaded custom asset map "${file.name}" (${entries.length} entries) locally.`,
        );
      } catch (err) {
        setErrorMessage(err instanceof Error ? err.message : String(err));
      }
    },
    [romBytes, wasm],
  );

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
  currentRomShaRef.current = currentRomSha;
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
    // Clear stale project state immediately when ROM changes so mutations cannot target the old ROM
    modProjectRef.current = null;
    allRomProjectsRef.current = [];
    setModProject(null);
    setAllRomProjects([]);

    if (!currentRomSha) {
      setModProjectsLoading(false);
      return;
    }

    setModProjectsLoading(true);
    listProjectsForRom(currentRomSha)
      .then((projects) => {
        if (seq !== modLoadSeqRef.current || currentRomShaRef.current !== currentRomSha) return;
        if (projects.length > 0) {
          const rememberedId = readRememberedProjectId(currentRomSha);
          const active =
            (rememberedId && projects.find((p) => p.id === rememberedId)) || projects[0];
          allRomProjectsRef.current = projects;
          modProjectRef.current = active;
          setAllRomProjects(projects);
          setModProject(active);
        } else {
          const slugHint = matchedTitleRef.current?.slug ?? activeSlugRef.current ?? null;
          const fresh = createDefaultModProject(currentRomSha, slugHint);
          allRomProjectsRef.current = [fresh];
          modProjectRef.current = fresh;
          setAllRomProjects([fresh]);
          setModProject(fresh);
        }
      })
      .finally(() => {
        if (seq === modLoadSeqRef.current) {
          setModProjectsLoading(false);
        }
      });
  }, [currentRomSha]);

  // If ROM title match resolves after an untouched default Mod Project was created, update its slug/name
  useEffect(() => {
    const resolvedSlug = matchedTitle?.slug ?? activeSlug ?? null;
    if (!resolvedSlug || !currentRomSha) return;
    const current = modProjectRef.current;
    if (
      !current ||
      current.romSha256 !== currentRomSha ||
      current.edits.length > 0 ||
      (current.codeMods?.length ?? 0) > 0 ||
      current.titleSlug !== null ||
      current.name !== 'Untitled Mod'
    ) {
      return;
    }
    const updated: ModProject = {
      ...current,
      titleSlug: resolvedSlug,
      name: `${resolvedSlug} Mod`,
    };
    modProjectRef.current = updated;
    const nextList = upsertProjectList(allRomProjectsRef.current, updated);
    allRomProjectsRef.current = nextList;
    setModProject(updated);
    setAllRomProjects(nextList);
  }, [activeSlug, currentRomSha, matchedTitle]);

  const jumpToAssetEntry = useCallback((entryId: string) => {
    setSelectedEntryId(entryId);
    setActiveTab('assets');
  }, []);

  const enqueueModMutation = useCallback(<T,>(fn: () => Promise<T>): Promise<T> => {
    const next = modMutationQueueRef.current.then(fn, fn);
    modMutationQueueRef.current = next.then(
      () => undefined,
      () => undefined,
    );
    return next;
  }, []);

  const ensureActiveModProject = useCallback((): ModProject | null => {
    const sha = currentRomShaRef.current;
    if (modProjectRef.current && modProjectRef.current.romSha256 === sha) {
      return modProjectRef.current;
    }
    if (!sha) return null;
    const fresh = createDefaultModProject(
      sha,
      matchedTitleRef.current?.slug ?? activeSlugRef.current ?? null,
    );
    modProjectRef.current = fresh;
    const nextList = upsertProjectList(allRomProjectsRef.current, fresh);
    allRomProjectsRef.current = nextList;
    setModProject(fresh);
    setAllRomProjects(nextList);
    return fresh;
  }, []);

  const persistAndSetModProject = useCallback(async (project: ModProject): Promise<ModProject> => {
    const seq = modLoadSeqRef.current;
    const sha = currentRomShaRef.current;
    // Optimistically update refs synchronously before awaiting IndexedDB so rapid queued mutations see latest state
    if (seq === modLoadSeqRef.current && sha && project.romSha256 === sha) {
      modProjectRef.current = project;
      allRomProjectsRef.current = upsertProjectList(allRomProjectsRef.current, project);
    }
    const saved = await saveProject(project);
    if (seq !== modLoadSeqRef.current || currentRomShaRef.current !== sha) {
      return saved;
    }
    modProjectRef.current = saved;
    const nextList = upsertProjectList(allRomProjectsRef.current, saved);
    allRomProjectsRef.current = nextList;
    setModProject(saved);
    setAllRomProjects(nextList);
    if (saved.romSha256) {
      rememberActiveProjectId(saved.romSha256, saved.id);
    }
    return saved;
  }, []);

  const queueModEdit = useCallback(
    async (edit: Omit<ModEdit, 'updatedAt'> & { updatedAt?: number }) => {
      await enqueueModMutation(async () => {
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
          titleSlug: base.titleSlug ?? matchedTitleRef.current?.slug ?? activeSlugRef.current ?? null,
          edits: nextEdits,
        });
      });
    },
    [enqueueModMutation, ensureActiveModProject, persistAndSetModProject],
  );

  const toggleModEdit = useCallback(
    async (entryId: string, enabled?: boolean) => {
      await enqueueModMutation(async () => {
        const base = modProjectRef.current;
        if (!base || base.romSha256 !== currentRomShaRef.current) return;
        const nextEdits = base.edits.map((e) =>
          e.entryId === entryId
            ? { ...e, enabled: enabled !== undefined ? enabled : !e.enabled }
            : e,
        );
        await persistAndSetModProject({ ...base, edits: nextEdits });
      });
    },
    [enqueueModMutation, persistAndSetModProject],
  );

  const removeModEdit = useCallback(
    async (entryId: string) => {
      await enqueueModMutation(async () => {
        const base = modProjectRef.current;
        if (!base || base.romSha256 !== currentRomShaRef.current) return;
        const nextEdits = base.edits.filter((e) => e.entryId !== entryId);
        await persistAndSetModProject({ ...base, edits: nextEdits });
      });
    },
    [enqueueModMutation, persistAndSetModProject],
  );

  const addCodeMods = useCallback(
    async (mods: NewModCodeModInput[]) => {
      if (mods.length === 0) return;
      await enqueueModMutation(async () => {
        const base = ensureActiveModProject();
        if (!base) return;
        const existing = Array.isArray(base.codeMods) ? base.codeMods : [];
        if (existing.length + mods.length > MAX_CODE_MODS) {
          throw new Error(
            `Cannot queue ${mods.length} code mod${mods.length === 1 ? '' : 's'}: project limit is ${MAX_CODE_MODS} (currently ${existing.length}).`,
          );
        }
        const now = Date.now();
        const stamped: ModCodeMod[] = mods.map((m) => ({
          ...m,
          id: m.id?.trim() || generateProjectId(),
          updatedAt: m.updatedAt ?? now,
        }));
        await persistAndSetModProject({
          ...base,
          titleSlug: base.titleSlug ?? matchedTitleRef.current?.slug ?? activeSlugRef.current ?? null,
          codeMods: [...existing, ...stamped],
        });
      });
    },
    [enqueueModMutation, ensureActiveModProject, persistAndSetModProject],
  );

  const toggleCodeMod = useCallback(
    async (id: string, enabled?: boolean) => {
      await enqueueModMutation(async () => {
        const base = modProjectRef.current;
        if (!base || base.romSha256 !== currentRomShaRef.current) return;
        const existing = Array.isArray(base.codeMods) ? base.codeMods : [];
        const nextCodeMods = existing.map((m) =>
          m.id === id ? { ...m, enabled: enabled !== undefined ? enabled : !m.enabled } : m,
        );
        await persistAndSetModProject({ ...base, codeMods: nextCodeMods });
      });
    },
    [enqueueModMutation, persistAndSetModProject],
  );

  const removeCodeMod = useCallback(
    async (id: string) => {
      await enqueueModMutation(async () => {
        const base = modProjectRef.current;
        if (!base || base.romSha256 !== currentRomShaRef.current) return;
        const existing = Array.isArray(base.codeMods) ? base.codeMods : [];
        const nextCodeMods = existing.filter((m) => m.id !== id);
        await persistAndSetModProject({ ...base, codeMods: nextCodeMods });
      });
    },
    [enqueueModMutation, persistAndSetModProject],
  );

  const renameModProject = useCallback(
    async (name: string) => {
      const trimmed = name.trim();
      if (!trimmed) return;
      await enqueueModMutation(async () => {
        const base = ensureActiveModProject();
        if (!base) return;
        await persistAndSetModProject({ ...base, name: trimmed });
      });
    },
    [enqueueModMutation, ensureActiveModProject, persistAndSetModProject],
  );

  const createNewModProject = useCallback(
    async (name?: string): Promise<ModProject | null> => {
      return enqueueModMutation(async () => {
        const sha = currentRomShaRef.current;
        if (!sha) return null;
        const slugHint = matchedTitleRef.current?.slug ?? activeSlugRef.current ?? null;
        const fresh = createDefaultModProject(sha, slugHint, name);
        return persistAndSetModProject(fresh);
      });
    },
    [enqueueModMutation, persistAndSetModProject],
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
      await enqueueModMutation(async () => {
        const seq = modLoadSeqRef.current;
        const sha = currentRomShaRef.current;
        await deleteProject(id);
        if (seq !== modLoadSeqRef.current || currentRomShaRef.current !== sha) return;
        const remaining = allRomProjectsRef.current.filter((p) => p.id !== id);
        if (remaining.length > 0) {
          allRomProjectsRef.current = remaining;
          setAllRomProjects(remaining);
          if (modProjectRef.current?.id === id) {
            const nextActive = remaining[0];
            modProjectRef.current = nextActive;
            setModProject(nextActive);
            if (nextActive.romSha256) {
              rememberActiveProjectId(nextActive.romSha256, nextActive.id);
            }
          }
        } else if (sha) {
          const fresh = createDefaultModProject(
            sha,
            matchedTitleRef.current?.slug ?? activeSlugRef.current ?? null,
          );
          modProjectRef.current = fresh;
          allRomProjectsRef.current = [fresh];
          setAllRomProjects([fresh]);
          setModProject(fresh);
        } else {
          modProjectRef.current = null;
          allRomProjectsRef.current = [];
          setAllRomProjects([]);
          setModProject(null);
        }
      });
    },
    [enqueueModMutation],
  );

  const importModProject = useCallback(
    async (jsonText: string, allowRomMismatch = false): Promise<ModProject> => {
      return enqueueModMutation(async () => {
        const parsed = parseImportedModProject(
          jsonText,
          currentRomShaRef.current || undefined,
          matchedTitleRef.current?.slug ?? activeSlugRef.current ?? undefined,
          allowRomMismatch,
        );
        return persistAndSetModProject(parsed);
      });
    },
    [enqueueModMutation, persistAndSetModProject],
  );

  const mergeModProject = useCallback(
    async (jsonText: string, allowRomMismatch = false): Promise<MergeModResult> => {
      return enqueueModMutation(async () => {
        const parsed = parseImportedModProject(
          jsonText,
          currentRomShaRef.current || undefined,
          matchedTitleRef.current?.slug ?? activeSlugRef.current ?? undefined,
          allowRomMismatch,
        );
        const base = ensureActiveModProject();
        if (!base) {
          const saved = await persistAndSetModProject(parsed);
          const savedCodeCount = Array.isArray(saved.codeMods) ? saved.codeMods.length : 0;
          const parsedCodeCount = Array.isArray(parsed.codeMods) ? parsed.codeMods.length : 0;
          return {
            added: saved.edits.length + savedCodeCount,
            skippedConflicts: [],
            unchanged: 0,
            totalImported: parsed.edits.length + parsedCodeCount,
            project: saved,
          };
        }

        const existingById = new Map(base.edits.map((e) => [e.entryId, e]));
        const mergedEdits = [...base.edits];
        const skippedConflicts: string[] = [];
        let added = 0;
        let unchanged = 0;

        for (const edit of parsed.edits) {
          const current = existingById.get(edit.entryId);
          if (!current) {
            mergedEdits.push({ ...edit, updatedAt: Date.now() });
            existingById.set(edit.entryId, edit);
            added++;
          } else if (
            current.kind === edit.kind &&
            current.payloadBase64 === edit.payloadBase64
          ) {
            unchanged++;
          } else {
            skippedConflicts.push(edit.entryId);
          }
        }

        const existingCodeMods = Array.isArray(base.codeMods) ? base.codeMods : [];
        const mergedCodeMods = [...existingCodeMods];
        const existingCodeKeys = new Set(existingCodeMods.map(codeModDedupKey));
        const importedCodeMods = Array.isArray(parsed.codeMods) ? parsed.codeMods : [];
        for (const cm of importedCodeMods) {
          const k = codeModDedupKey(cm);
          if (existingCodeKeys.has(k)) {
            unchanged++;
          } else {
            mergedCodeMods.push({ ...cm, id: generateProjectId(), updatedAt: Date.now() });
            existingCodeKeys.add(k);
            added++;
          }
        }

        const saved = await persistAndSetModProject({
          ...base,
          edits: mergedEdits,
          codeMods: mergedCodeMods,
        });
        return {
          added,
          skippedConflicts,
          unchanged,
          totalImported: parsed.edits.length + importedCodeMods.length,
          project: saved,
        };
      });
    },
    [enqueueModMutation, ensureActiveModProject, persistAndSetModProject],
  );

  const exportModProjectJson = useCallback((): string | null => {
    const current = modProjectRef.current;
    if (!current) return null;
    return exportModProjectToJson(current);
  }, []);

  const dismissPendingExample = useCallback(() => {
    setPendingExample(null);
  }, []);

  // Auto-queue staged ?example= starter kit once a ROM + ModProject are loaded (deduped)
  useEffect(() => {
    if (!currentRomSha || modProjectsLoading || !modProject) return;
    const pending = pendingExampleRef.current;
    if (!pending || pending.loading || pending.error || pending.applied || pending.mods.length === 0) {
      return;
    }
    const existingKeys = new Set(
      (Array.isArray(modProject.codeMods) ? modProject.codeMods : []).map(codeModDedupKey),
    );
    const toAdd = pending.mods.filter((m) => !existingKeys.has(codeModDedupKey(m)));

    setPendingExample((prev) => (prev ? { ...prev, applied: true } : null));
    if (toAdd.length > 0) {
      void addCodeMods(toAdd).then(() => {
        setStatusMessage(
          `Pre-loaded "${pending.guide.title}" starter kit (${toAdd.length} code mod${
            toAdd.length === 1 ? '' : 's'
          } from ${pending.fileName}).`,
        );
      });
    } else {
      setStatusMessage(
        `Starter kit "${pending.fileName}" is already queued in "${modProject.name}".`,
      );
    }
  }, [addCodeMods, currentRomSha, modProject, modProjectsLoading, pendingExample]);

  const clearRom = useCallback(() => {
    loadSeqRef.current += 1;
    soundScanSeqRef.current += 1;
    soundInFlightShaRef.current = null;
    modLoadSeqRef.current += 1;
    currentRomShaRef.current = '';
    modProjectRef.current = null;
    allRomProjectsRef.current = [];
    matchedTitleRef.current = null;
    activeSlugRef.current = null;
    slugSourceRef.current = null;
    setLoadedRom(null);
    setActiveSlug(null);
    setMatchedTitle(null);
    setAssetMapRaw(null);
    setAssetMapDoc(null);
    setCustomAssetMapName(null);
    setRomMapDoc(null);
    setFocusOffset(null);
    setSelectedEntryId(null);
    setAssetKindFilterHint(null);
    setVerifyResult(null);
    setSoundDiscovery(null);
    setSoundDiscoveryError(null);
    setSoundScanning(false);
    setSoundScannedSha(null);
    setModProject(null);
    setAllRomProjects([]);
    setModProjectsLoading(false);
    setStatusMessage(null);
    setErrorMessage(null);
  }, []);

  const replaceSaveBytes = useCallback((bytes: Uint8Array) => {
    setSaveBytes(bytes);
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
      customAssetMapName,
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
      replaceSaveBytes,
      loadCustomAssetMap,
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
    }),
    [
      activeSlug,
      activeTab,
      addCodeMods,
      allRomProjects,
      assetKindFilterHint,
      assetMapDoc,
      assetMapRaw,
      baseUrl,
      clearRom,
      clearSave,
      createNewModProject,
      customAssetMapName,
      deleteModProject,
      dismissPendingExample,
      ensureSoundDiscovery,
      errorMessage,
      exportModProjectJson,
      focusOffset,
      importModProject,
      jumpToAssetEntry,
      jumpToOffset,
      loadCustomAssetMap,
      loadRomFile,
      loadSaveFile,
      matchedTitle,
      mergeModProject,
      modProject,
      modProjectsLoading,
      pendingExample,
      queueModEdit,
      removeCodeMod,
      removeModEdit,
      renameModProject,
      replaceSaveBytes,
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
      toggleCodeMod,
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
