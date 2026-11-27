/**
 * Singleton browser loader and TypeScript API wrapper for swankit-wasm.
 *
 * The compiled wasm-pack (--target web) bundle lives under static/wasm/:
 *   - static/wasm/swankit_wasm.js
 *   - static/wasm/swankit_wasm_bg.wasm
 */

export interface RomIdentification {
  sha256: string;
  size: number;
  publisher_id?: number;
  publisher_name?: string;
  game_id?: number;
  game_rev?: number;
  is_color?: boolean;
  color?: boolean;
  rom_size_code?: number;
  save_type?: string;
  mapper?: string;
  orientation?: string;
  rtc?: boolean;
  checksum_header?: number;
  checksum_computed?: number;
  checksum_valid?: boolean;
  [key: string]: unknown;
}

export interface AssetVerifyEntry {
  id: string;
  ok: boolean;
  kind?: string;
  offset?: number;
  size?: number;
  message?: string;
  [key: string]: unknown;
}

export interface AssetMapVerifyResult {
  total: number;
  passed: number;
  failed: number;
  entries: AssetVerifyEntry[];
  [key: string]: unknown;
}

export type AssetPreviewResult =
  | {
      kind: 'image';
      width: number;
      height: number;
      rgba: Uint8Array | number[];
      palette_used?: string;
    }
  | {
      kind: 'wav';
      wav: Uint8Array | number[];
      sample_rate?: number;
    }
  | {
      kind: 'bytes';
      data: Uint8Array | number[];
      decompressed?: boolean;
    }
  | {
      kind: 'text';
      text: string;
    };

export interface ReplaceAssetResult {
  patched_rom: Uint8Array | number[];
  ips_patch: Uint8Array | number[];
  checksum_before?: number;
  checksum_after?: number;
}

export interface SaveDefSummary {
  id: string;
  title: string;
  save_type?: string;
  size?: number;
  slots?: number;
  [key: string]: unknown;
}

export interface SaveFieldOption {
  value: number | string;
  label: string;
}

export interface SaveFieldDescriptor {
  key?: string;
  name?: string;
  id?: string;
  label?: string;
  slot?: number;
  type: 'number' | 'int' | 'uint' | 'enum' | 'bitflags' | 'flags' | 'string' | 'text' | 'bool' | 'boolean' | 'bytes' | string;
  value: unknown;
  min?: number;
  max?: number;
  max_length?: number;
  options?: SaveFieldOption[];
  flags?: Array<{ bit: number; mask?: number; label: string }>;
  description?: string;
  readonly?: boolean;
}

export interface SaveChecksumStatus {
  name?: string;
  valid: boolean;
  expected?: number | string;
  actual?: number | string;
}

export interface SaveInspectResult {
  title_id?: string;
  title?: string;
  matched?: boolean;
  valid?: boolean;
  checksums?: SaveChecksumStatus[];
  mirrors_valid?: boolean;
  slots?: number;
  fields: SaveFieldDescriptor[];
  [key: string]: unknown;
}

export interface SwankitWasmApi {
  identify_rom(rom: Uint8Array): RomIdentification;
  verify_asset_map(rom: Uint8Array, mapJson: string): AssetMapVerifyResult;
  preview_asset(
    rom: Uint8Array,
    mapJson: string,
    entryId: string,
    paletteOverride?: Uint8Array,
    tilesPerRow?: number,
  ): AssetPreviewResult;
  replace_asset_and_diff(
    rom: Uint8Array,
    mapJson: string,
    entryId: string,
    newBytes: Uint8Array,
  ): ReplaceAssetResult;
  apply_ips(rom: Uint8Array, ips: Uint8Array): Uint8Array;
  list_save_defs(): SaveDefSummary[];
  inspect_save(save: Uint8Array, titleId?: string): SaveInspectResult;
  edit_save(save: Uint8Array, titleId: string, editsJson: string): Uint8Array;
}

interface RawWasmModule {
  default: (moduleOrPath?: string | URL | RequestInfo | { module_or_path: string }) => Promise<unknown>;
  identify_rom: (rom: Uint8Array) => string | RomIdentification;
  verify_asset_map: (rom: Uint8Array, mapJson: string) => string | AssetMapVerifyResult;
  preview_asset: (
    rom: Uint8Array,
    mapJson: string,
    entryId: string,
    paletteOverride?: Uint8Array | null,
    tilesPerRow?: number | null,
    sampleRate?: number | null,
  ) => AssetPreviewResult;
  replace_asset_and_diff: (
    rom: Uint8Array,
    mapJson: string,
    entryId: string,
    newBytes: Uint8Array,
  ) => ReplaceAssetResult;
  apply_ips: (rom: Uint8Array, ips: Uint8Array) => Uint8Array | number[];
  list_save_defs: () => string | SaveDefSummary[];
  inspect_save: (save: Uint8Array, titleId?: string | null) => string | SaveInspectResult;
  edit_save: (save: Uint8Array, titleId: string, editsJson: string) => Uint8Array | number[];
}

function parseJsonResult<T>(raw: string | T): T {
  return typeof raw === 'string' ? (JSON.parse(raw) as T) : raw;
}

let cachedPromise: Promise<SwankitWasmApi> | null = null;
let cachedApi: SwankitWasmApi | null = null;

export class WasmUnavailableError extends Error {
  constructor(message: string) {
    super(message);
    this.name = 'WasmUnavailableError';
  }
}

export function normalizeBaseUrl(baseUrl?: string): string {
  const raw = baseUrl ?? '/';
  return raw.endsWith('/') ? raw : `${raw}/`;
}

export function toUint8Array(data: Uint8Array | number[]): Uint8Array {
  return data instanceof Uint8Array ? data : new Uint8Array(data);
}

/**
 * Loads and initializes the swankit-wasm singleton once per browser session.
 */
export async function loadSwankitWasm(baseUrl = '/'): Promise<SwankitWasmApi> {
  if (cachedApi) {
    return cachedApi;
  }
  if (typeof window === 'undefined') {
    throw new WasmUnavailableError('swankit-wasm can only be loaded in the browser.');
  }
  if (cachedPromise) {
    return cachedPromise;
  }

  const base = normalizeBaseUrl(baseUrl);
  const jsUrl = `${base}wasm/swankit_wasm.js`;
  const wasmUrl = `${base}wasm/swankit_wasm_bg.wasm`;

  cachedPromise = (async () => {
    try {
      // Preflight check so missing static/wasm artifacts produce a clear diagnostic.
      const headResp = await fetch(jsUrl, { method: 'GET' });
      if (!headResp.ok) {
        throw new WasmUnavailableError(
          `swankit-wasm bundle not found at ${jsUrl} (HTTP ${headResp.status}). ` +
            'Build crates/swankit-wasm with wasm-pack (--target web) and copy swankit_wasm.js + swankit_wasm_bg.wasm into static/wasm/.',
        );
      }

      const nativeImport = new Function('url', 'return import(url);') as (
        url: string,
      ) => Promise<RawWasmModule>;
      const mod = await nativeImport(jsUrl);
      if (typeof mod.default !== 'function') {
        throw new WasmUnavailableError(
          `Loaded ${jsUrl} but default wasm-bindgen init export is missing.`,
        );
      }

      await mod.default(wasmUrl);

      const api: SwankitWasmApi = {
        identify_rom: (rom) => {
          const parsed = parseJsonResult<RomIdentification>(mod.identify_rom(rom));
          return {
            ...parsed,
            publisher_name: parsed.publisher_name ?? (parsed.publisher as string | undefined),
            is_color: parsed.is_color ?? parsed.color,
            game_rev: parsed.game_rev ?? (parsed.version as number | undefined),
            checksum_header: parsed.checksum_header ?? (parsed.checksum_footer as number | undefined),
            checksum_valid: parsed.checksum_valid ?? (parsed.checksum_ok as boolean | undefined),
          };
        },
        verify_asset_map: (rom, mapJson) => {
          const parsed = parseJsonResult<Record<string, unknown>>(mod.verify_asset_map(rom, mapJson));
          const entries = Array.isArray(parsed.entries) ? (parsed.entries as AssetVerifyEntry[]) : [];
          const total = typeof parsed.total === 'number' ? parsed.total : (typeof parsed.assets === 'number' ? parsed.assets : entries.length);
          const failed = typeof parsed.failed === 'number' ? parsed.failed : (typeof parsed.error_count === 'number' ? parsed.error_count : entries.filter((e) => !e.ok).length);
          const passed = typeof parsed.passed === 'number' ? parsed.passed : Math.max(0, total - failed);
          return { ...parsed, total, passed, failed, entries } as AssetMapVerifyResult;
        },
        preview_asset: (rom, mapJson, entryId, paletteOverride, tilesPerRow) =>
          mod.preview_asset(rom, mapJson, entryId, paletteOverride ?? null, tilesPerRow ?? null, null),
        replace_asset_and_diff: (rom, mapJson, entryId, newBytes) =>
          mod.replace_asset_and_diff(rom, mapJson, entryId, newBytes),
        apply_ips: (rom, ips) => toUint8Array(mod.apply_ips(rom, ips)),
        list_save_defs: () => parseJsonResult<SaveDefSummary[]>(mod.list_save_defs()),
        inspect_save: (save, titleId) => {
          const parsed = parseJsonResult<SaveInspectResult>(mod.inspect_save(save, titleId ?? null));
          return {
            ...parsed,
            title_id: parsed.title_id ?? (parsed.id as string | undefined),
            fields: Array.isArray(parsed.fields) ? parsed.fields : [],
          };
        },
        edit_save: (save, titleId, editsJson) =>
          toUint8Array(mod.edit_save(save, titleId, editsJson)),
      };

      cachedApi = api;
      return api;
    } catch (err) {
      cachedPromise = null;
      if (err instanceof WasmUnavailableError) {
        throw err;
      }
      throw new WasmUnavailableError(
        `Failed to initialize swankit-wasm from ${jsUrl}: ${
          err instanceof Error ? err.message : String(err)
        }`,
      );
    }
  })();

  return cachedPromise;
}
