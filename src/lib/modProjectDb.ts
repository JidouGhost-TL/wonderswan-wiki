/**
 * Client-side IndexedDB store for Multi-Asset Mod Projects.
 *
 * Persists ModProject records (keyed by project id, indexed by romSha256) in
 * IndexedDB (`wonderswan-workbench-mods`, v1, store `projects`) with an
 * automatic in-memory fallback when IndexedDB is unavailable (SSR, private
 * browsing, or restricted storage contexts).
 */

export type ModEditKind = 'png' | 'text' | 'bytes' | 'json';

export interface ModEdit {
  entryId: string;
  formatId: string;
  offset: number;
  originalSize: number;
  kind: ModEditKind;
  enabled: boolean;
  label?: string;
  payloadBase64: string;
  updatedAt: number;
  note?: string;
}

export interface ModProject {
  id: string;
  name: string;
  romSha256: string;
  titleSlug: string | null;
  createdAt: number;
  updatedAt: number;
  edits: ModEdit[];
}

export interface ModProjectExportEnvelope {
  schema: 'swankit.mod-project.v1';
  exportedAt: string;
  project: ModProject;
}

const DB_NAME = 'wonderswan-workbench-mods';
const DB_VERSION = 1;
const STORE_NAME = 'projects';
const INDEX_ROM_SHA = 'by_romSha256';

const memoryStore = new Map<string, ModProject>();
let dbPromise: Promise<IDBDatabase | null> | null = null;
let usingMemoryFallback = false;

export function isUsingMemoryFallback(): boolean {
  return usingMemoryFallback;
}

export function generateProjectId(): string {
  if (typeof crypto !== 'undefined' && typeof crypto.randomUUID === 'function') {
    return crypto.randomUUID();
  }
  const rand = Math.random().toString(36).slice(2, 10);
  return `mod-${Date.now().toString(36)}-${rand}`;
}

export function bytesToBase64(bytes: Uint8Array): string {
  if (typeof btoa === 'function') {
    const chunkSize = 0x2000;
    let binary = '';
    for (let i = 0; i < bytes.length; i += chunkSize) {
      const slice = bytes.subarray(i, Math.min(i + chunkSize, bytes.length));
      let chunk = '';
      for (let j = 0; j < slice.length; j++) {
        chunk += String.fromCharCode(slice[j]);
      }
      binary += chunk;
    }
    return btoa(binary);
  }
  if (typeof Buffer !== 'undefined') {
    return Buffer.from(bytes).toString('base64');
  }
  throw new Error('Base64 encoding is unavailable in this environment.');
}

export function base64ToBytes(base64: string): Uint8Array {
  const cleaned = base64.trim();
  if (cleaned.length === 0) {
    return new Uint8Array(0);
  }
  if (typeof atob === 'function') {
    const binary = atob(cleaned);
    const out = new Uint8Array(binary.length);
    for (let i = 0; i < binary.length; i++) {
      out[i] = binary.charCodeAt(i);
    }
    return out;
  }
  if (typeof Buffer !== 'undefined') {
    const buf = Buffer.from(cleaned, 'base64');
    return new Uint8Array(buf.buffer, buf.byteOffset, buf.byteLength);
  }
  throw new Error('Base64 decoding is unavailable in this environment.');
}

export function textToBase64(text: string): string {
  return bytesToBase64(new TextEncoder().encode(text));
}

export function base64ToText(base64: string): string {
  return new TextDecoder('utf-8').decode(base64ToBytes(base64));
}

export function getPayloadByteLength(payloadBase64: string): number {
  const cleaned = payloadBase64.trim();
  if (!cleaned) return 0;
  let padding = 0;
  if (cleaned.endsWith('==')) padding = 2;
  else if (cleaned.endsWith('=')) padding = 1;
  return Math.max(0, Math.floor((cleaned.length * 3) / 4) - padding);
}

function cloneProject(project: ModProject): ModProject {
  return {
    ...project,
    edits: project.edits.map((e) => ({ ...e })),
  };
}

function normalizeSha(sha: string): string {
  return sha.trim().toLowerCase();
}

function openDb(): Promise<IDBDatabase | null> {
  if (typeof window === 'undefined' || typeof indexedDB === 'undefined') {
    usingMemoryFallback = true;
    return Promise.resolve(null);
  }
  if (dbPromise) {
    return dbPromise;
  }

  dbPromise = new Promise<IDBDatabase | null>((resolve) => {
    try {
      const req = indexedDB.open(DB_NAME, DB_VERSION);
      req.onupgradeneeded = () => {
        const db = req.result;
        let store: IDBObjectStore;
        if (!db.objectStoreNames.contains(STORE_NAME)) {
          store = db.createObjectStore(STORE_NAME, { keyPath: 'id' });
        } else {
          store = req.transaction!.objectStore(STORE_NAME);
        }
        if (!store.indexNames.contains(INDEX_ROM_SHA)) {
          store.createIndex(INDEX_ROM_SHA, 'romSha256', { unique: false });
        }
      };
      req.onsuccess = () => {
        usingMemoryFallback = false;
        resolve(req.result);
      };
      req.onerror = () => {
        usingMemoryFallback = true;
        resolve(null);
      };
      req.onblocked = () => {
        usingMemoryFallback = true;
        resolve(null);
      };
    } catch {
      usingMemoryFallback = true;
      resolve(null);
    }
  });

  return dbPromise;
}

export function createDefaultModProject(
  romSha256: string,
  titleSlug: string | null,
  name?: string,
): ModProject {
  const now = Date.now();
  return {
    id: generateProjectId(),
    name: name?.trim() || (titleSlug ? `${titleSlug} Mod` : 'Untitled Mod'),
    romSha256: normalizeSha(romSha256),
    titleSlug: titleSlug ?? null,
    createdAt: now,
    updatedAt: now,
    edits: [],
  };
}

export async function listProjectsForRom(romSha256: string): Promise<ModProject[]> {
  const sha = normalizeSha(romSha256);
  if (!sha) return [];

  const db = await openDb();
  if (usingMemoryFallback || !db) {
    return Array.from(memoryStore.values())
      .filter((p) => normalizeSha(p.romSha256) === sha)
      .sort((a, b) => b.updatedAt - a.updatedAt)
      .map(cloneProject);
  }

  return new Promise<ModProject[]>((resolve) => {
    try {
      const tx = db.transaction(STORE_NAME, 'readonly');
      const store = tx.objectStore(STORE_NAME);
      const index = store.index(INDEX_ROM_SHA);
      const req = index.getAll(IDBKeyRange.only(sha));
      req.onsuccess = () => {
        const list = Array.isArray(req.result) ? (req.result as ModProject[]) : [];
        list.sort((a, b) => b.updatedAt - a.updatedAt);
        resolve(list.map(cloneProject));
      };
      req.onerror = () => {
        resolve([]);
      };
    } catch {
      resolve([]);
    }
  });
}

export async function getProject(id: string): Promise<ModProject | null> {
  if (!id) return null;

  const db = await openDb();
  if (usingMemoryFallback || !db) {
    const found = memoryStore.get(id);
    return found ? cloneProject(found) : null;
  }

  return new Promise<ModProject | null>((resolve) => {
    try {
      const tx = db.transaction(STORE_NAME, 'readonly');
      const store = tx.objectStore(STORE_NAME);
      const req = store.get(id);
      req.onsuccess = () => {
        const found = req.result as ModProject | undefined;
        resolve(found ? cloneProject(found) : null);
      };
      req.onerror = () => resolve(null);
    } catch {
      resolve(null);
    }
  });
}

export async function saveProject(project: ModProject): Promise<ModProject> {
  const normalized: ModProject = {
    ...cloneProject(project),
    romSha256: normalizeSha(project.romSha256),
    updatedAt: Date.now(),
  };

  const db = await openDb();
  if (usingMemoryFallback || !db) {
    memoryStore.set(normalized.id, normalized);
    return cloneProject(normalized);
  }

  return new Promise<ModProject>((resolve) => {
    try {
      const tx = db.transaction(STORE_NAME, 'readwrite');
      const store = tx.objectStore(STORE_NAME);
      store.put(normalized);
      tx.oncomplete = () => resolve(cloneProject(normalized));
      tx.onerror = () => {
        // Fallback to memory store if quota/storage error occurs
        usingMemoryFallback = true;
        memoryStore.set(normalized.id, normalized);
        resolve(cloneProject(normalized));
      };
    } catch {
      usingMemoryFallback = true;
      memoryStore.set(normalized.id, normalized);
      resolve(cloneProject(normalized));
    }
  });
}

export async function deleteProject(id: string): Promise<void> {
  if (!id) return;

  const db = await openDb();
  if (usingMemoryFallback || !db) {
    memoryStore.delete(id);
    return;
  }

  return new Promise<void>((resolve) => {
    try {
      const tx = db.transaction(STORE_NAME, 'readwrite');
      const store = tx.objectStore(STORE_NAME);
      store.delete(id);
      tx.oncomplete = () => resolve();
      tx.onerror = () => {
        usingMemoryFallback = true;
        memoryStore.delete(id);
        resolve();
      };
    } catch {
      usingMemoryFallback = true;
      memoryStore.delete(id);
      resolve();
    }
  });
}

export function exportModProjectToJson(project: ModProject): string {
  const envelope: ModProjectExportEnvelope = {
    schema: 'swankit.mod-project.v1',
    exportedAt: new Date().toISOString(),
    project: cloneProject(project),
  };
  return JSON.stringify(envelope, null, 2);
}

const VALID_KINDS = new Set<ModEditKind>(['png', 'text', 'bytes', 'json']);
const SHA256_HEX_RE = /^[0-9a-f]{64}$/;
export const MAX_MOD_IMPORT_BYTES = 25 * 1024 * 1024;
export const MAX_MOD_IMPORT_EDITS = 10000;

export class RomShaMismatchError extends Error {
  readonly importedSha256: string;
  readonly expectedSha256: string;

  constructor(importedSha256: string, expectedSha256: string) {
    super(
      `Mod project ROM SHA-256 mismatch: file targets ${importedSha256.slice(0, 12)}..., but loaded ROM is ${expectedSha256.slice(0, 12)}....`,
    );
    this.name = 'RomShaMismatchError';
    this.importedSha256 = importedSha256;
    this.expectedSha256 = expectedSha256;
  }
}

function validateModEdit(raw: unknown, index: number): ModEdit {
  if (!raw || typeof raw !== 'object') {
    throw new Error(`Invalid edit at index ${index}: expected an object.`);
  }
  const rec = raw as Record<string, unknown>;
  if (typeof rec.entryId !== 'string' || !rec.entryId.trim()) {
    throw new Error(`Invalid edit at index ${index}: missing entryId.`);
  }
  if (typeof rec.formatId !== 'string') {
    throw new Error(`Invalid edit "${rec.entryId}": missing formatId.`);
  }
  if (typeof rec.offset !== 'number' || !Number.isInteger(rec.offset) || rec.offset < 0) {
    throw new Error(`Invalid edit "${rec.entryId}": offset must be a non-negative integer.`);
  }
  if (
    typeof rec.originalSize !== 'number' ||
    !Number.isInteger(rec.originalSize) ||
    rec.originalSize < 0
  ) {
    throw new Error(
      `Invalid edit "${rec.entryId}": originalSize must be a non-negative integer.`,
    );
  }
  if (typeof rec.kind !== 'string' || !VALID_KINDS.has(rec.kind as ModEditKind)) {
    throw new Error(
      `Invalid edit "${rec.entryId}": kind must be "png", "text", "bytes", or "json".`,
    );
  }
  if (typeof rec.payloadBase64 !== 'string') {
    throw new Error(`Invalid edit "${rec.entryId}": missing payloadBase64.`);
  }
  // Verify base64 payload decodes cleanly
  try {
    base64ToBytes(rec.payloadBase64);
  } catch {
    throw new Error(`Invalid edit "${rec.entryId}": payloadBase64 is not valid base64.`);
  }

  return {
    entryId: rec.entryId.trim(),
    formatId: rec.formatId,
    offset: rec.offset,
    originalSize: rec.originalSize,
    kind: rec.kind as ModEditKind,
    enabled: typeof rec.enabled === 'boolean' ? rec.enabled : true,
    label: typeof rec.label === 'string' ? rec.label : undefined,
    payloadBase64: rec.payloadBase64,
    updatedAt:
      typeof rec.updatedAt === 'number' && Number.isFinite(rec.updatedAt)
        ? rec.updatedAt
        : Date.now(),
    note: typeof rec.note === 'string' ? rec.note : undefined,
  };
}

export function parseImportedModProject(
  jsonText: string,
  expectedRomSha256?: string,
  overrideTitleSlug?: string | null,
  allowRomMismatch = false,
): ModProject {
  const byteLen = new TextEncoder().encode(jsonText).byteLength;
  if (byteLen > MAX_MOD_IMPORT_BYTES) {
    throw new Error(
      `Mod project file is too large (${(byteLen / (1024 * 1024)).toFixed(1)} MiB; maximum is 25 MiB).`,
    );
  }

  let parsed: unknown;
  try {
    parsed = JSON.parse(jsonText);
  } catch (err) {
    throw new Error(
      `Failed to parse JSON: ${err instanceof Error ? err.message : String(err)}`,
    );
  }

  if (!parsed || typeof parsed !== 'object') {
    throw new Error('Invalid mod project JSON: expected a JSON object.');
  }

  const root = parsed as Record<string, unknown>;
  let rawProject: Record<string, unknown>;

  if (root.schema === 'swankit.mod-project.v1') {
    if (!root.project || typeof root.project !== 'object') {
      throw new Error('Invalid mod project envelope: missing "project" object.');
    }
    rawProject = root.project as Record<string, unknown>;
  } else if (Array.isArray(root.edits)) {
    rawProject = root;
  } else {
    throw new Error(
      'Unrecognized mod project file format (expected schema "swankit.mod-project.v1").',
    );
  }

  const name =
    typeof rawProject.name === 'string' && rawProject.name.trim()
      ? rawProject.name.trim()
      : 'Imported Mod';

  const rawSha =
    typeof rawProject.romSha256 === 'string' ? normalizeSha(rawProject.romSha256) : '';
  if (rawSha && !SHA256_HEX_RE.test(rawSha)) {
    throw new Error('Invalid mod project: romSha256 must be a 64-character hex string.');
  }

  const expectedSha = expectedRomSha256 ? normalizeSha(expectedRomSha256) : '';
  if (rawSha && expectedSha && rawSha !== expectedSha && !allowRomMismatch) {
    throw new RomShaMismatchError(rawSha, expectedSha);
  }

  const romSha256 = expectedSha || rawSha;
  if (!romSha256) {
    throw new Error('Mod project is missing romSha256 and no ROM is currently loaded.');
  }
  if (!SHA256_HEX_RE.test(romSha256)) {
    throw new Error('Invalid mod project: romSha256 must be a 64-character hex string.');
  }

  if (!Array.isArray(rawProject.edits)) {
    throw new Error('Invalid mod project: "edits" must be an array.');
  }
  if (rawProject.edits.length > MAX_MOD_IMPORT_EDITS) {
    throw new Error(
      `Mod project has too many edits (${rawProject.edits.length}; maximum is ${MAX_MOD_IMPORT_EDITS}).`,
    );
  }

  const seenEntryIds = new Set<string>();
  const edits = rawProject.edits.map((item, idx) => {
    const validated = validateModEdit(item, idx);
    if (seenEntryIds.has(validated.entryId)) {
      throw new Error(`Duplicate entryId "${validated.entryId}" in mod project.`);
    }
    seenEntryIds.add(validated.entryId);
    return validated;
  });
  const now = Date.now();

  return {
    id: generateProjectId(),
    name,
    romSha256,
    titleSlug:
      overrideTitleSlug !== undefined
        ? overrideTitleSlug
        : typeof rawProject.titleSlug === 'string'
          ? rawProject.titleSlug
          : null,
    createdAt:
      typeof rawProject.createdAt === 'number' && Number.isFinite(rawProject.createdAt)
        ? rawProject.createdAt
        : now,
    updatedAt: now,
    edits,
  };
}
