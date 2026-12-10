/**
 * Client-side fetchers for static/data/ manifests (rom-index, asset-maps, rom-maps, IPS patches).
 */
import { normalizeBaseUrl } from './swankitWasm';

export interface CuratedPatchInfo {
  id?: string;
  name: string;
  file: string;
  description?: string;
  category?: string;
  sha256?: string;
}

export interface RomIndexEntry {
  slug: string;
  title: string;
  sha256?: string;
  has_save_def?: boolean;
  save_def_id?: string;
  asset_count?: number;
  accounted_pct?: number;
  strict_typed_pct?: number;
  patches?: CuratedPatchInfo[];
  [key: string]: unknown;
}

export type RomIndexMap = Record<string, RomIndexEntry>;

export interface AssetMapEntry {
  id: string;
  kind?: string;
  codec?: string;
  format?: string;
  offset?: number;
  rom_offset?: number;
  size?: number;
  length?: number;
  width?: number;
  height?: number;
  description?: string;
  tags?: string[];
  [key: string]: unknown;
}

export interface AssetMapDocument {
  schema?: string;
  title?: string;
  slug?: string;
  entries?: AssetMapEntry[];
  assets?: AssetMapEntry[];
  [key: string]: unknown;
}

export interface RomMapRegion {
  offset: number;
  size: number;
  class?: string;
  kind?: string;
  label?: string;
  id?: string;
}

export interface RomMapBank {
  bank: number;
  offset?: number;
  size?: number;
  dominant_class?: string;
  breakdown?: Record<string, number>;
  regions?: RomMapRegion[];
}

export interface RomMapDocument {
  schema?: string;
  slug?: string;
  title?: string;
  rom_size?: number;
  accounted_bytes?: number;
  accounted_pct?: number;
  strict_typed_bytes?: number;
  strict_typed_pct?: number;
  class_totals?: Record<string, number>;
  banks?: RomMapBank[];
  regions?: RomMapRegion[];
  [key: string]: unknown;
}

let cachedRomIndex: Promise<RomIndexMap> | null = null;

export function getAssetEntries(doc: AssetMapDocument | null | undefined): AssetMapEntry[] {
  if (!doc) return [];
  if (Array.isArray(doc.entries)) return doc.entries;
  if (Array.isArray(doc.assets)) return doc.assets;
  return [];
}

export function getEntryOffset(entry: AssetMapEntry): number {
  if (typeof entry.offset === 'number') return entry.offset;
  if (typeof entry.rom_offset === 'number') return entry.rom_offset;
  return 0;
}

export function getEntrySize(entry: AssetMapEntry): number {
  if (typeof entry.size === 'number') return entry.size;
  if (typeof entry.length === 'number') return entry.length;
  return 0;
}

export function getEntryKind(entry: AssetMapEntry): string {
  const raw = (entry as Record<string, unknown>).format_id ?? entry.kind ?? entry.format ?? entry.codec;
  return String(raw ?? 'unknown');
}

export async function fetchRomIndex(baseUrl = '/'): Promise<RomIndexMap> {
  if (cachedRomIndex) return cachedRomIndex;
  const url = `${normalizeBaseUrl(baseUrl)}data/rom-index.json`;
  cachedRomIndex = fetch(url)
    .then(async (res) => {
      if (!res.ok) return {};
      const data = (await res.json()) as RomIndexMap | RomIndexEntry[];
      if (Array.isArray(data)) {
        const map: RomIndexMap = {};
        for (const item of data) {
          if (item.sha256) {
            map[item.sha256.toLowerCase()] = {
              ...item,
              has_save_def: Boolean(item.has_save_def ?? item.save_def_id),
            };
          }
        }
        return map;
      }
      const normalized: RomIndexMap = {};
      for (const [k, v] of Object.entries(data)) {
        normalized[k.toLowerCase()] = {
          ...v,
          sha256: v.sha256 ?? k.toLowerCase(),
          has_save_def: Boolean(v.has_save_def ?? v.save_def_id),
        };
      }
      return normalized;
    })
    .catch(() => ({}));
  return cachedRomIndex;
}

export async function fetchAssetMap(
  slug: string,
  baseUrl = '/',
): Promise<{ raw: string; doc: AssetMapDocument } | null> {
  const url = `${normalizeBaseUrl(baseUrl)}data/asset-maps/${encodeURIComponent(slug)}.json`;
  try {
    const res = await fetch(url);
    if (!res.ok) return null;
    const raw = await res.text();
    const doc = JSON.parse(raw) as AssetMapDocument;
    return { raw, doc };
  } catch {
    return null;
  }
}

export async function fetchRomMap(
  slug: string,
  baseUrl = '/',
): Promise<RomMapDocument | null> {
  const url = `${normalizeBaseUrl(baseUrl)}data/rom-maps/${encodeURIComponent(slug)}.json`;
  try {
    const res = await fetch(url);
    if (!res.ok) return null;
    return (await res.json()) as RomMapDocument;
  } catch {
    return null;
  }
}

export async function fetchPatchBytes(
  file: string,
  baseUrl = '/',
): Promise<Uint8Array> {
  const cleanFile = file.replace(/^\/+/, '');
  const path =
    cleanFile.startsWith('patches/') ||
    cleanFile.startsWith('data/') ||
    cleanFile.startsWith('guides/')
      ? cleanFile
      : `patches/${cleanFile}`;
  const url = `${normalizeBaseUrl(baseUrl)}${path}`;
  const res = await fetch(url);
  if (!res.ok) {
    throw new Error(`Failed to fetch patch at ${url} (HTTP ${res.status})`);
  }
  return new Uint8Array(await res.arrayBuffer());
}
