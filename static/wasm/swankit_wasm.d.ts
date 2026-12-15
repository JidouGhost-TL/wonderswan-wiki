/* tslint:disable */
/* eslint-disable */

/**
 * Apply raw byte-hunk code mods from JSON, recompute the WonderSwan footer
 * checksum once, and return `{ patched_rom, ips_patch, checksum, sha256, code_mods_applied_json }`.
 */
export function apply_code_mods(rom: Uint8Array | number[], code_mods_json: string): any;

/**
 * Apply an IPS patch to a ROM image and return the patched bytes.
 */
export function apply_ips(rom: Uint8Array | number[], ips: Uint8Array | number[]): Uint8Array;

/**
 * Apply an IPS or BPS1 patch (auto-detected by header) to a ROM image and return the patched bytes.
 */
export function apply_patch(rom: Uint8Array | number[], patch: Uint8Array | number[]): Uint8Array;

/**
 * Auto-detect a supported WonderSwan sound driver in `rom` and return JSON
 * `{ driver, driver_label, segment_file_offset, data_segment, tracks: [...] }`.
 */
export function discover_sound_tracks(rom: Uint8Array | number[]): string;

/**
 * Apply typed edits to a WonderSwan save image, synchronize any declared
 * `copy_groups`, repair checksums/mirrors, and return the patched save bytes.
 */
export function edit_save(save: Uint8Array | number[], title_id: string, edits_json: string): Uint8Array;

/**
 * Identify a WonderSwan ROM image and return its SHA-256 and parsed footer
 * metadata as a JSON string.
 */
export function identify_rom(rom: Uint8Array | number[]): string;

/**
 * Inspect a WonderSwan save image (auto-detecting its definition when
 * `title_id` is omitted) and return validity, decoded tree, and field metadata.
 */
export function inspect_save(save: Uint8Array | number[], title_id?: string | null): string;

/**
 * Return a JSON array describing all bundled WonderSwan save definitions.
 */
export function list_save_defs(): string;

/**
 * Decode and preview a single mapped asset from a ROM image.
 *
 * Returns a JS object discriminated by `kind`:
 * - `{ kind: "image", width, height, rgba: Uint8Array }`
 * - `{ kind: "wav", sample_rate, wav: Uint8Array }`
 * - `{ kind: "bytes", data: Uint8Array, format_id }`
 * - `{ kind: "text", text }`
 * - `{ kind: "json", schema_id, json, format_id }`
 */
export function preview_asset(rom: Uint8Array | number[], map_json: string, entry_id: string, palette_override?: Uint8Array | number[] | null, tiles_per_row?: number | null, sample_rate?: number | null): any;

/**
 * Decode and preview a mapped asset as RGBA PNG bytes with optional overrides
 * (`pixel_format`, `tile_order`, `transparent_zero`, `tiles_per_row`,
 * `palette_id`, `palette_index`).
 */
export function preview_asset_with_options(rom: Uint8Array | number[], map_json: string, asset_id: string, options_json: string): Uint8Array;

/**
 * Synthesize a discovered sound track from `rom` to a 16-bit stereo 24 kHz
 * PCM WAV buffer (`max_seconds` clamped to `1.0..=180.0`, default `30.0`).
 */
export function render_sound_track_wav(rom: Uint8Array | number[], track_index: number, max_seconds: number): Uint8Array;

/**
 * Synthesize a discovered sound track from `rom` with explicit fade-out
 * duration (in seconds, `0.0` = no fade) and 4-bit PSG channel enable mask
 * (`bit 0..=3` = Ch1..=Ch4, `0x0F` = all 4 channels enabled).
 */
export function render_sound_track_wav_with_options(rom: Uint8Array | number[], track_index: number, max_seconds: number, fade_out_seconds: number, channel_mask: number): Uint8Array;

/**
 * Composite a WonderSwan tilemap (raw or compressed) with a tileset (raw or
 * compressed) and optional palette, returning RGBA PNG bytes.
 */
export function render_tilemap_composite(rom: Uint8Array | number[], map_json: string, tilemap_id: string, tileset_id: string, palette_id?: string | null, options_json?: string | null): Uint8Array;

/**
 * Replace a mapped asset's decoded payload (recompressing if needed and
 * updating the ROM footer checksum) and return `{ patched_rom, ips_patch }`.
 */
export function replace_asset_and_diff(rom: Uint8Array | number[], map_json: string, entry_id: string, new_bytes: Uint8Array | number[]): any;

/**
 * Replace a mapped asset with typed input (`"bytes"`, `"text"`, or `"png"`),
 * encoding tiles/text and recompressing as needed, updating the ROM footer
 * checksum, and returning `{ patched_rom, ips_patch, updated_map_json }`.
 */
export function replace_asset_with_kind(rom: Uint8Array | number[], map_json: string, entry_id: string, input_kind: string, new_bytes: Uint8Array | number[]): any;

/**
 * Split a WonderSwan Work RAM dump (>= 16 KiB Mono or 64 KiB WSC) and a 256-byte
 * I/O port dump into `{ width, height, mode, bg1_enabled, bg2_enabled, oam_enabled,
 * sprite_count, composite, bg1, bg2, oam }` where each layer is a PNG `Uint8Array`.
 */
export function split_ppu_layers(ram: Uint8Array | number[], ports: Uint8Array | number[]): any;

/**
 * Verify a `formatkit.asset-map.v1` or `swankit-asset-map/1` JSON manifest
 * against a ROM image, returning a JSON summary with per-entry status.
 */
export function verify_asset_map(rom: Uint8Array | number[], map_json: string): string;

export type InitInput = RequestInfo | URL | Response | BufferSource | WebAssembly.Module;

export interface InitOutput {
    readonly memory: WebAssembly.Memory;
    readonly apply_code_mods: (a: number, b: number, c: number, d: number) => [number, number, number];
    readonly apply_ips: (a: number, b: number, c: number, d: number) => [number, number, number, number];
    readonly apply_patch: (a: number, b: number, c: number, d: number) => [number, number, number, number];
    readonly discover_sound_tracks: (a: number, b: number) => [number, number, number, number];
    readonly edit_save: (a: number, b: number, c: number, d: number, e: number, f: number) => [number, number, number, number];
    readonly identify_rom: (a: number, b: number) => [number, number, number, number];
    readonly inspect_save: (a: number, b: number, c: number, d: number) => [number, number, number, number];
    readonly list_save_defs: () => [number, number, number, number];
    readonly preview_asset: (a: number, b: number, c: number, d: number, e: number, f: number, g: number, h: number, i: number, j: number) => [number, number, number];
    readonly preview_asset_with_options: (a: number, b: number, c: number, d: number, e: number, f: number, g: number, h: number) => [number, number, number, number];
    readonly render_sound_track_wav: (a: number, b: number, c: number, d: number) => [number, number, number, number];
    readonly render_sound_track_wav_with_options: (a: number, b: number, c: number, d: number, e: number, f: number) => [number, number, number, number];
    readonly render_tilemap_composite: (a: number, b: number, c: number, d: number, e: number, f: number, g: number, h: number, i: number, j: number, k: number, l: number) => [number, number, number, number];
    readonly replace_asset_and_diff: (a: number, b: number, c: number, d: number, e: number, f: number, g: number, h: number) => [number, number, number];
    readonly replace_asset_with_kind: (a: number, b: number, c: number, d: number, e: number, f: number, g: number, h: number, i: number, j: number) => [number, number, number];
    readonly split_ppu_layers: (a: number, b: number, c: number, d: number) => [number, number, number];
    readonly verify_asset_map: (a: number, b: number, c: number, d: number) => [number, number, number, number];
    readonly __wbindgen_exn_store: (a: number) => void;
    readonly __externref_table_alloc: () => number;
    readonly __wbindgen_externrefs: WebAssembly.Table;
    readonly __wbindgen_malloc: (a: number, b: number) => number;
    readonly __wbindgen_free: (a: number, b: number, c: number) => void;
    readonly __wbindgen_realloc: (a: number, b: number, c: number, d: number) => number;
    readonly __externref_table_dealloc: (a: number) => void;
    readonly __wbindgen_start: () => void;
}

export type SyncInitInput = BufferSource | WebAssembly.Module;

/**
 * Instantiates the given `module`, which can either be bytes or
 * a precompiled `WebAssembly.Module`.
 *
 * @param {{ module: SyncInitInput }} module - Passing `SyncInitInput` directly is deprecated.
 *
 * @returns {InitOutput}
 */
export function initSync(module: { module: SyncInitInput } | SyncInitInput): InitOutput;

/**
 * If `module_or_path` is {RequestInfo} or {URL}, makes a request and
 * for everything else, calls `WebAssembly.instantiate` directly.
 *
 * @param {{ module_or_path: InitInput | Promise<InitInput> }} module_or_path - Passing `InitInput` directly is deprecated.
 *
 * @returns {Promise<InitOutput>}
 */
export default function __wbg_init (module_or_path?: { module_or_path: InitInput | Promise<InitInput> } | InitInput | Promise<InitInput>): Promise<InitOutput>;
