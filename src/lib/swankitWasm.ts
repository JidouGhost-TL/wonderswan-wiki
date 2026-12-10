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
    }
  | {
      kind: 'json';
      schema_id: string;
      json: string;
      format_id: string;
    };

export interface ReplaceAssetResult {
  patched_rom: Uint8Array | number[];
  ips_patch: Uint8Array | number[];
  checksum_before?: number;
  checksum_after?: number;
}

export type ReplaceAssetInputKind = 'bytes' | 'text' | 'png' | 'json';

export interface ReplaceAssetWithKindResult {
  patched_rom: Uint8Array;
  ips_patch: Uint8Array;
  updated_map_json: string;
}

export interface CodeModReport {
  label: string;
  kind: string;
  offset?: number;
  bytes_written: number;
  spans: Array<[number, number]>;
}

export interface ApplyCodeModsResult {
  patched_rom: Uint8Array;
  ips_patch: Uint8Array;
  checksum: number;
  sha256: string;
  code_mods_applied: CodeModReport[];
  code_mods_applied_json: string;
}

export interface SaveDefSummary {
  id: string;
  title: string;
  save_type?: string;
  media?: string;
  size?: number;
  sizes?: number[];
  slots?: number;
  field_count?: number;
  [key: string]: unknown;
}

export interface SaveFieldOption {
  value: number | string;
  label: string;
}

export type SaveFieldConstraint =
  | {
      kind: 'unsigned-range';
      minimum?: number;
      maximum?: number;
      min?: number;
      max?: number;
    }
  | {
      kind: 'enum';
      values: Array<number | string | { value: number | string; label?: string }>;
      labels?: Record<string, string>;
    }
  | {
      kind: 'packed-bcd';
      digits?: number;
      byte_order?: 'little' | 'big' | string;
      minimum?: number;
      maximum?: number;
    }
  | {
      kind: string;
      [key: string]: unknown;
    };

export interface SaveFieldDescriptor {
  index?: number;
  key?: string;
  name?: string;
  id?: string;
  label?: string;
  slot?: number;
  kind?: string;
  encoding?: string;
  offset?: number;
  size?: number;
  medium?: string;
  copy_group?: string | null;
  type?: 'number' | 'int' | 'uint' | 'enum' | 'bitflags' | 'flags' | 'string' | 'text' | 'bool' | 'boolean' | 'bytes' | string | null;
  value: unknown;
  min?: number;
  max?: number;
  max_length?: number;
  options?: SaveFieldOption[];
  flags?: Array<{ bit: number; mask?: number; label: string }>;
  constraint?: SaveFieldConstraint | null;
  confidence?: string | null;
  description?: string | null;
  meaning?: string | null;
  readonly?: boolean;
}

export interface SaveChecksumStatus {
  name?: string;
  valid?: boolean;
  ok?: boolean;
  expected?: number | string;
  actual?: number | string;
}

export interface SaveInspectResult {
  title_id?: string;
  title?: string;
  matched?: boolean;
  valid?: boolean;
  checks?: Record<string, boolean> | SaveChecksumStatus[];
  checks_ok?: boolean;
  repair_supported?: boolean;
  checksums?: SaveChecksumStatus[];
  mirrors_valid?: boolean;
  slots?: number;
  fields: SaveFieldDescriptor[];
  [key: string]: unknown;
}

export type PixelFormatOption =
  | '2bpp-planar'
  | '4bpp-planar'
  | '4bpp-packed'
  | '1bpp';

export type TileOrderOption = 'linear' | '1x2' | '2x2' | '2x2-col';

export interface PreviewAssetOptions {
  pixel_format?: PixelFormatOption;
  tile_order?: TileOrderOption;
  transparent_zero?: boolean;
  tiles_per_row?: number;
  palette_id?: string;
  palette_index?: number;
}

export interface TilemapCompositeOptions {
  width_tiles?: number;
  height_tiles?: number;
  pixel_format?: PixelFormatOption;
  transparent_zero?: boolean;
  tile_base?: number;
  palette_offset?: number;
}

export interface SoundTrackInfo {
  index: number;
  name: string;
  offset: number;
  first_track: number;
  track_count: number;
  channels: number[];
  estimated_seconds: number;
  kind: 'bgm' | 'sfx' | string;
}

export interface SoundDiscoveryResult {
  driver: string;
  driver_label: string;
  segment_file_offset: number;
  data_segment: number;
  tracks: SoundTrackInfo[];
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
  preview_asset_with_options(
    rom: Uint8Array,
    mapJson: string,
    assetId: string,
    options?: PreviewAssetOptions,
  ): Uint8Array;
  render_tilemap_composite(
    rom: Uint8Array,
    mapJson: string,
    tilemapId: string,
    tilesetId: string,
    paletteId?: string | null,
    options?: TilemapCompositeOptions | null,
  ): Uint8Array;
  discover_sound_tracks(rom: Uint8Array): SoundDiscoveryResult;
  render_sound_track_wav(
    rom: Uint8Array,
    trackIndex: number,
    maxSeconds?: number,
  ): Uint8Array;
  render_sound_track_wav_with_options(
    rom: Uint8Array,
    trackIndex: number,
    maxSeconds?: number,
    fadeOutSeconds?: number,
    channelMask?: number,
  ): Uint8Array;
  replace_asset_and_diff(
    rom: Uint8Array,
    mapJson: string,
    entryId: string,
    newBytes: Uint8Array,
  ): ReplaceAssetResult;
  replace_asset_with_kind(
    rom: Uint8Array,
    mapJson: string,
    entryId: string,
    inputKind: ReplaceAssetInputKind,
    newBytes: Uint8Array,
  ): ReplaceAssetWithKindResult;
  apply_ips(rom: Uint8Array, ips: Uint8Array): Uint8Array;
  apply_patch(rom: Uint8Array, patch: Uint8Array): Uint8Array;
  apply_code_mods(rom: Uint8Array, codeModsJson: string): ApplyCodeModsResult;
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
  preview_asset_with_options: (
    rom: Uint8Array,
    mapJson: string,
    assetId: string,
    optionsJson: string,
  ) => Uint8Array | number[];
  render_tilemap_composite: (
    rom: Uint8Array,
    mapJson: string,
    tilemapId: string,
    tilesetId: string,
    paletteId?: string | null,
    optionsJson?: string | null,
  ) => Uint8Array | number[];
  discover_sound_tracks: (rom: Uint8Array) => string | SoundDiscoveryResult;
  render_sound_track_wav: (
    rom: Uint8Array,
    trackIndex: number,
    maxSeconds: number,
  ) => Uint8Array | number[];
  render_sound_track_wav_with_options: (
    rom: Uint8Array,
    trackIndex: number,
    maxSeconds: number,
    fadeOutSeconds: number,
    channelMask: number,
  ) => Uint8Array | number[];
  replace_asset_and_diff: (
    rom: Uint8Array,
    mapJson: string,
    entryId: string,
    newBytes: Uint8Array,
  ) => ReplaceAssetResult;
  replace_asset_with_kind: (
    rom: Uint8Array,
    mapJson: string,
    entryId: string,
    inputKind: string,
    newBytes: Uint8Array,
  ) => {
    patched_rom: Uint8Array | number[];
    ips_patch: Uint8Array | number[];
    updated_map_json: string;
  };
  apply_ips: (rom: Uint8Array, ips: Uint8Array) => Uint8Array | number[];
  apply_patch: (rom: Uint8Array, patch: Uint8Array) => Uint8Array | number[];
  apply_code_mods: (
    rom: Uint8Array,
    codeModsJson: string,
  ) => {
    patched_rom: Uint8Array | number[];
    ips_patch: Uint8Array | number[];
    checksum: number;
    sha256: string;
    code_mods_applied_json: string;
  };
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
        preview_asset_with_options: (rom, mapJson, assetId, options) =>
          toUint8Array(
            mod.preview_asset_with_options(
              rom,
              mapJson,
              assetId,
              options ? JSON.stringify(options) : '{}',
            ),
          ),
        render_tilemap_composite: (rom, mapJson, tilemapId, tilesetId, paletteId, options) =>
          toUint8Array(
            mod.render_tilemap_composite(
              rom,
              mapJson,
              tilemapId,
              tilesetId,
              paletteId ?? null,
              options ? JSON.stringify(options) : null,
            ),
          ),
        discover_sound_tracks: (rom) =>
          parseJsonResult<SoundDiscoveryResult>(mod.discover_sound_tracks(rom)),
        render_sound_track_wav: (rom, trackIndex, maxSeconds = 30.0) =>
          toUint8Array(mod.render_sound_track_wav(rom, trackIndex, maxSeconds)),
        render_sound_track_wav_with_options: (
          rom,
          trackIndex,
          maxSeconds = 30.0,
          fadeOutSeconds = 2.0,
          channelMask = 0x0f,
        ) =>
          toUint8Array(
            mod.render_sound_track_wav_with_options(
              rom,
              trackIndex,
              maxSeconds,
              fadeOutSeconds,
              channelMask & 0x0f,
            ),
          ),
        replace_asset_and_diff: (rom, mapJson, entryId, newBytes) =>
          mod.replace_asset_and_diff(rom, mapJson, entryId, newBytes),
        replace_asset_with_kind: (rom, mapJson, entryId, inputKind, newBytes) => {
          const res = mod.replace_asset_with_kind(rom, mapJson, entryId, inputKind, newBytes);
          return {
            patched_rom: toUint8Array(res.patched_rom),
            ips_patch: toUint8Array(res.ips_patch),
            updated_map_json: String(res.updated_map_json ?? ''),
          };
        },
        apply_ips: (rom, ips) => toUint8Array(mod.apply_ips(rom, ips)),
        apply_patch: (rom, patch) => toUint8Array(mod.apply_patch(rom, patch)),
        apply_code_mods: (rom, codeModsJson) => {
          const res = mod.apply_code_mods(rom, codeModsJson);
          const reportsJson = String(res.code_mods_applied_json ?? '[]');
          let reports: CodeModReport[] = [];
          try {
            const parsed = JSON.parse(reportsJson);
            if (Array.isArray(parsed)) {
              reports = parsed as CodeModReport[];
            }
          } catch {
            reports = [];
          }
          return {
            patched_rom: toUint8Array(res.patched_rom),
            ips_patch: toUint8Array(res.ips_patch),
            checksum: Number(res.checksum ?? 0) & 0xffff,
            sha256: String(res.sha256 ?? ''),
            code_mods_applied: reports,
            code_mods_applied_json: reportsJson,
          };
        },
        list_save_defs: () => {
          const defs = parseJsonResult<SaveDefSummary[]>(mod.list_save_defs());
          return Array.isArray(defs)
            ? defs.map((d) => ({
                ...d,
                save_type: d.save_type ?? d.media,
              }))
            : [];
        },
        inspect_save: (save, titleId) => {
          const parsed = parseJsonResult<SaveInspectResult>(mod.inspect_save(save, titleId ?? null));
          const rawFields = Array.isArray(parsed.fields) ? parsed.fields : [];
          return {
            ...parsed,
            title_id: parsed.title_id ?? (parsed.id as string | undefined),
            fields: rawFields.map((f, idx) => ({
              ...f,
              index: typeof f.index === 'number' ? f.index : idx,
              description: f.description ?? f.meaning ?? undefined,
            })),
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
