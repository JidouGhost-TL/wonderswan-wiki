import React, { useEffect, useMemo, useRef, useState } from 'react';
import {
  getAssetEntries,
  getEntryKind,
  getEntryOffset,
  getEntrySize,
  type AssetMapEntry,
} from '../../lib/dataClient';
import {
  downloadBytes,
  downloadCanvasPng,
  downloadText,
  downloadZip,
  formatBytes,
  formatHex,
  formatHexDump,
} from '../../lib/download';
import {
  toUint8Array,
  type AssetPreviewResult,
  type PixelFormatOption,
  type PreviewAssetOptions,
  type TilemapCompositeOptions,
  type TileOrderOption,
} from '../../lib/swankitWasm';
import { countDiffBytes } from '../../lib/ipsBuilder';
import {
  base64ToText,
  bytesToBase64,
  getPayloadByteLength,
  textToBase64,
  type ModEdit,
  type ModEditKind,
} from '../../lib/modProjectDb';
import { useRomSession, type AssetKindFilter } from './RomSessionContext';

type KindFilter = AssetKindFilter;

interface EntryRelationsShape {
  tiles?: string | Array<{ id?: string } | string>;
  palette?: string | Array<{ id?: string } | string>;
  palettes?: string | Array<{ id?: string } | string>;
}

interface EntryMappingShape {
  inner_format?: string;
  kind?: string;
  paired_with?: string | string[];
  relations?: EntryRelationsShape;
  params?: {
    inner_format?: string;
    codec?: string;
    paired_with?: string | string[];
    format?: {
      width?: number | string;
      height?: number | string;
      count?: number;
      stride?: number | string;
      palette_format?: string;
      pointer?: {
        width?: number | string;
        endian?: string;
        add?: number | string;
        base?: number | string;
      };
    };
    relations?: EntryRelationsShape;
  };
}

function getEntryMapping(entry: AssetMapEntry): EntryMappingShape | undefined {
  return (entry as Record<string, unknown>).mapping as EntryMappingShape | undefined;
}

function getInnerFormat(entry: AssetMapEntry): string {
  const mapping = getEntryMapping(entry);
  const raw = mapping?.inner_format ?? mapping?.params?.inner_format ?? '';
  return String(raw).trim().toLowerCase();
}

function getCodecBadge(entry: AssetMapEntry): string | null {
  const mapping = getEntryMapping(entry);
  if (mapping?.params?.codec) return mapping.params.codec;
  const fid = getEntryKind(entry).toLowerCase();
  if (fid.startsWith('ws.codec.')) return fid.slice('ws.codec.'.length);
  return null;
}

function parseNumericMeta(val: number | string | undefined): number | null {
  if (typeof val === 'number' && Number.isFinite(val)) return val;
  if (typeof val === 'string') {
    const trimmed = val.trim();
    if (!trimmed) return null;
    const hexMatch = /^([+-])?0x([0-9a-f]+)$/i.exec(trimmed);
    if (hexMatch) {
      const sign = hexMatch[1] === '-' ? -1 : 1;
      const magnitude = Number.parseInt(hexMatch[2], 16);
      if (Number.isFinite(magnitude)) {
        const result = sign * magnitude;
        return Object.is(result, -0) ? 0 : result;
      }
      return null;
    }
    if (/^[+-]?\d+$/.test(trimmed)) {
      const parsed = Number.parseInt(trimmed, 10);
      if (Number.isFinite(parsed)) return Object.is(parsed, -0) ? 0 : parsed;
    }
  }
  return null;
}

function formatSignedHex(value: number, width = 6): string {
  if (value < 0) {
    return `-0x${Math.abs(value).toString(16).toUpperCase().padStart(width, '0')}`;
  }
  return formatHex(value, width);
}

function isSchemaEntry(entry: AssetMapEntry): boolean {
  const k = getEntryKind(entry).toLowerCase();
  const inner = getInnerFormat(entry);
  return k === 'ws.data.schema' || inner === 'data-schema' || inner === 'ws.data.schema';
}

function classifySemanticCategory(entry: AssetMapEntry): Exclude<KindFilter, 'all'> {
  if (isSchemaEntry(entry)) return 'schema';
  const inner = getInnerFormat(entry);
  if (
    inner === 'tiles' ||
    inner === 'font' ||
    inner === 'sprite' ||
    inner === 'sprite-table' ||
    inner === 'image' ||
    inner.startsWith('ws.tiles.') ||
    inner.startsWith('tiles-') ||
    inner.startsWith('ws.font.') ||
    inner.startsWith('font-') ||
    inner === '2bpp-planar' ||
    inner === '4bpp-planar' ||
    inner === '4bpp-packed' ||
    inner === '1bpp'
  ) {
    return 'tiles';
  }
  if (
    inner === 'tilemap' ||
    inner === 'ws-word' ||
    inner.startsWith('ws.tilemap.') ||
    inner.startsWith('tilemap')
  ) {
    return 'tilemap';
  }
  if (
    inner === 'palette' ||
    inner.startsWith('palette-') ||
    inner.startsWith('ws.palette.') ||
    inner === 'rgb444' ||
    inner === 'mono-lut'
  ) {
    return 'palette';
  }
  if (
    inner === 'pcm' ||
    inner === 'audio' ||
    inner === 'music' ||
    inner === 'sfx' ||
    inner.startsWith('ws.audio.') ||
    inner.startsWith('ws.pcm.') ||
    inner.startsWith('music-')
  ) {
    return 'pcm';
  }
  if (inner === 'text' || inner === 'script' || inner.startsWith('ws.text.')) return 'text';
  if (
    inner === 'table' ||
    inner === 'pointer-table' ||
    inner === 'data-table' ||
    inner === 'structured-table' ||
    inner === 'ws.data.table' ||
    inner.startsWith('ws.data.pointer')
  ) {
    return 'table';
  }

  const k = getEntryKind(entry).toLowerCase();
  if (
    (k.includes('tile') && !k.includes('tilemap')) ||
    k.includes('font') ||
    k.includes('sprite') ||
    k.includes('4bpp') ||
    k.includes('2bpp') ||
    k.includes('1bpp')
  ) {
    return 'tiles';
  }
  if (k.includes('tilemap')) return 'tilemap';
  if (k.includes('palette') || k.includes('pal')) return 'palette';
  if (
    k.includes('pcm') ||
    k.includes('dpcm') ||
    k.includes('audio') ||
    k.includes('sound') ||
    k.includes('rle-pcm')
  ) {
    return 'pcm';
  }
  if (k.includes('text') || k.includes('string') || k.includes('script')) return 'text';
  if (k.includes('table') || k.includes('ptr')) return 'table';
  return 'other';
}

function isTilemapEntry(entry: AssetMapEntry): boolean {
  const k = getEntryKind(entry).toLowerCase();
  const inner = getInnerFormat(entry);
  return (
    k.startsWith('ws.tilemap.') ||
    k.includes('tilemap') ||
    inner === 'tilemap' ||
    inner === 'ws-word' ||
    inner.startsWith('ws.tilemap.') ||
    inner.startsWith('tilemap')
  );
}

function getPaletteKindLabel(entry: AssetMapEntry): 'mono-lut' | 'rgb444-4color' | 'rgb444' {
  const k = getEntryKind(entry).toLowerCase();
  const inner = getInnerFormat(entry);
  const pf = String(getEntryMapping(entry)?.params?.format?.palette_format ?? '').toLowerCase();
  if (k.includes('mono') || inner.includes('mono') || pf.includes('mono')) {
    return 'mono-lut';
  }
  if (k.includes('4color') || inner.includes('4color') || pf.includes('4color')) {
    return 'rgb444-4color';
  }
  return 'rgb444';
}

function getSubPaletteCount(entry: AssetMapEntry): number {
  const sz = getEntrySize(entry);
  const kind = getPaletteKindLabel(entry);
  if (kind === 'mono-lut') {
    return Math.max(1, Math.min(16, sz >= 4 ? Math.floor(sz / 4) : 1));
  }
  if (kind === 'rgb444-4color') {
    return Math.max(1, Math.min(16, sz >= 8 ? Math.floor(sz / 8) : 1));
  }
  return Math.max(1, Math.min(16, sz >= 32 ? Math.floor(sz / 32) : 1));
}

function isPointerTableEntry(entry: AssetMapEntry): boolean {
  const k = getEntryKind(entry).toLowerCase();
  const inner = getInnerFormat(entry);
  return (
    k === 'ws.data.pointer-table' ||
    k === 'ws.pointer-table' ||
    k.includes('pointer-table') ||
    inner === 'pointer-table'
  );
}

function matchesFilter(entry: AssetMapEntry, filter: KindFilter): boolean {
  if (filter === 'all') return true;
  return classifySemanticCategory(entry) === filter;
}

function readPngDimensions(png: Uint8Array): { width: number; height: number } | null {
  if (png.length < 24) return null;
  // PNG signature: 89 50 4E 47 0D 0A 1A 0A
  if (png[0] !== 0x89 || png[1] !== 0x50 || png[2] !== 0x4e || png[3] !== 0x47) {
    return null;
  }
  const view = new DataView(png.buffer, png.byteOffset, png.byteLength);
  const width = view.getUint32(16, false);
  const height = view.getUint32(20, false);
  if (width === 0 || height === 0) return null;
  return { width, height };
}

function collectRelatedIds(val: unknown, target: string[]): void {
  if (typeof val === 'string' && val) {
    target.push(val);
  } else if (Array.isArray(val)) {
    for (const item of val) {
      if (typeof item === 'string' && item) {
        target.push(item);
      } else if (
        item &&
        typeof item === 'object' &&
        typeof (item as { id?: unknown }).id === 'string'
      ) {
        const id = (item as { id: string }).id;
        if (id) target.push(id);
      }
    }
  } else if (val && typeof val === 'object' && typeof (val as { id?: unknown }).id === 'string') {
    const id = (val as { id: string }).id;
    if (id) target.push(id);
  }
}

function extractRelatedIds(entry: AssetMapEntry): { tiles: string[]; palettes: string[] } {
  const tiles: string[] = [];
  const palettes: string[] = [];
  const rec = entry as Record<string, unknown>;
  const mapping = getEntryMapping(entry);

  const relSources: Array<EntryRelationsShape | undefined> = [
    mapping?.params?.relations,
    mapping?.relations,
    rec.relations as EntryRelationsShape | undefined,
  ];

  for (const rel of relSources) {
    if (!rel) continue;
    collectRelatedIds(rel.tiles, tiles);
    collectRelatedIds(rel.palette, palettes);
    collectRelatedIds(rel.palettes, palettes);
  }

  const pairedSources = [mapping?.params?.paired_with, mapping?.paired_with, rec.paired_with];
  for (const paired of pairedSources) {
    collectRelatedIds(paired, tiles);
    collectRelatedIds(paired, palettes);
  }

  return { tiles, palettes };
}

type PointerMode = 'auto' | 'far-seg-off' | 'linear32' | 'table-relative';
type ResolvedPointerMode = Exclude<PointerMode, 'auto'>;

interface PointerRow {
  index: number;
  tableOffset: number;
  rawHex: string;
  targetOffset: number | null;
  targetNote?: string;
}

interface DecodedPointerTable {
  rows: PointerRow[];
  pointerWidth: 2 | 3 | 4;
  stride: number;
  littleEndian: boolean;
  baseAdd: number;
  requestedMode: PointerMode;
  resolvedMode: ResolvedPointerMode | null;
}

const POINTER_MODE_OPTIONS: Array<{ value: PointerMode; label: string }> = [
  { value: 'auto', label: 'Auto' },
  { value: 'far-seg-off', label: 'Far seg:off' },
  { value: 'linear32', label: 'Linear u32' },
  { value: 'table-relative', label: 'Table-relative' },
];

const POINTER_MODE_LABELS: Record<ResolvedPointerMode, string> = {
  'far-seg-off': 'Far seg:off',
  linear32: 'Linear u32',
  'table-relative': 'Table-relative',
};

function readPointerValue(
  view: DataView,
  rawSlice: Uint8Array,
  offset: number,
  width: 2 | 3 | 4,
  littleEndian: boolean,
): number {
  if (width === 2) {
    return view.getUint16(offset, littleEndian);
  }
  if (width === 3) {
    const b0 = rawSlice[offset];
    const b1 = rawSlice[offset + 1];
    const b2 = rawSlice[offset + 2];
    return littleEndian
      ? (b0 | (b1 << 8) | (b2 << 16)) >>> 0
      : ((b0 << 16) | (b1 << 8) | b2) >>> 0;
  }
  return view.getUint32(offset, littleEndian);
}

function detectFourBytePointerMode(
  rawValues: number[],
  entryOffset: number,
  baseAdd: number,
  romSize: number,
): ResolvedPointerMode {
  let sampled = 0;
  let linearValid = 0;
  let tableRelValid = 0;
  let farValid = 0;
  let farHighSeg = 0;

  for (let i = 0; i < rawValues.length && sampled < 32; i++) {
    const rawVal = rawValues[i];
    if (rawVal === 0) continue;
    sampled++;

    const linearTarget = baseAdd + rawVal;
    const isValidLinear = romSize > 0 && linearTarget >= 0 && linearTarget < romSize;
    if (isValidLinear) linearValid++;

    const relTarget = entryOffset + rawVal + baseAdd;
    if (romSize > 0 && relTarget >= 0 && relTarget < romSize) {
      tableRelValid++;
    }

    const hi16 = (rawVal >>> 16) & 0xffff;
    const lo16 = rawVal & 0xffff;
    if (hi16 >= 0x2000 && !isValidLinear) {
      farHighSeg++;
      if (hi16 <= 0x3fff) {
        farValid++;
      } else {
        const addr20 = ((hi16 << 4) + lo16) & 0xfffff;
        const romOff = romSize > 0 ? romSize - (0x100000 - addr20) : addr20;
        if (romSize === 0 || (romOff >= 0 && romOff < romSize)) {
          farValid++;
        }
      }
    }
  }

  if (sampled === 0) return 'linear32';
  if (farValid * 2 >= sampled || (farHighSeg * 2 >= sampled && farHighSeg > linearValid)) {
    return 'far-seg-off';
  }
  if (linearValid * 2 >= sampled || (linearValid >= tableRelValid && linearValid > 0)) {
    return 'linear32';
  }
  if (tableRelValid > 0) {
    return 'table-relative';
  }
  return 'linear32';
}

function decodePointerTable(
  entry: AssetMapEntry,
  rawSlice: Uint8Array,
  romSize: number,
  mode: PointerMode = 'auto',
): DecodedPointerTable {
  const fmt = getEntryMapping(entry)?.params?.format;
  const ptrMeta = fmt?.pointer;
  const explicitWidth = parseNumericMeta(ptrMeta?.width);
  const explicitStride = parseNumericMeta(fmt?.stride);

  let pointerWidth: 2 | 3 | 4;
  if (explicitWidth === 2 || explicitWidth === 3 || explicitWidth === 4) {
    pointerWidth = explicitWidth;
  } else if (explicitStride === 2 || explicitStride === 3 || explicitStride === 4) {
    pointerWidth = explicitStride;
  } else {
    pointerWidth = 2;
  }

  const stride = Math.max(
    pointerWidth,
    explicitStride !== null && explicitStride > 0 ? explicitStride : pointerWidth,
  );
  const littleEndian = String(ptrMeta?.endian ?? '').trim().toLowerCase() !== 'big';
  const entryOffset = getEntryOffset(entry);
  const explicitAdd =
    parseNumericMeta(ptrMeta?.add) ?? parseNumericMeta(ptrMeta?.base);
  const baseAdd = explicitAdd ?? (pointerWidth === 2 ? entryOffset & ~0xffff : 0);

  const count = Math.floor(rawSlice.length / stride);
  const view = new DataView(rawSlice.buffer, rawSlice.byteOffset, rawSlice.byteLength);
  const rawValues: number[] = [];
  for (let i = 0; i < count; i++) {
    const relOff = i * stride;
    if (relOff + pointerWidth > rawSlice.length) break;
    rawValues.push(readPointerValue(view, rawSlice, relOff, pointerWidth, littleEndian));
  }

  const resolvedMode: ResolvedPointerMode | null =
    pointerWidth === 4
      ? mode === 'auto'
        ? detectFourBytePointerMode(rawValues, entryOffset, baseAdd, romSize)
        : mode
      : null;

  const rows: PointerRow[] = [];
  for (let i = 0; i < rawValues.length; i++) {
    const relOff = i * stride;
    const rawVal = rawValues[i];

    if (pointerWidth === 4 && resolvedMode === 'far-seg-off') {
      const off = rawVal & 0xffff;
      const seg = (rawVal >>> 16) & 0xffff;
      const rawHex = `${seg.toString(16).toUpperCase().padStart(4, '0')}:${off
        .toString(16)
        .toUpperCase()
        .padStart(4, '0')}`;

      let targetOffset: number | null = null;
      let targetNote: string | undefined;

      if (rawVal === 0) {
        targetNote = '0000:0000 (null)';
      } else if (seg >= 0x4000) {
        const addr20 = ((seg << 4) + off) & 0xfffff;
        const romOffset = romSize > 0 ? romSize - (0x100000 - addr20) : addr20;
        if (romSize === 0 || (romOffset >= 0 && romOffset < romSize)) {
          targetOffset = romOffset;
        } else {
          targetNote = `${rawHex} (out of ROM)`;
        }
      } else if (seg >= 0x2000 && seg <= 0x3fff) {
        targetNote = `${rawHex} (banked)`;
      } else {
        targetNote = `${rawHex} (RAM/SRAM)`;
      }

      rows.push({
        index: i,
        tableOffset: entryOffset + relOff,
        rawHex,
        targetOffset,
        targetNote,
      });
      continue;
    }

    const rawHex = formatHex(rawVal, pointerWidth * 2);
    const target =
      pointerWidth === 4 && resolvedMode === 'table-relative'
        ? entryOffset + rawVal + baseAdd
        : baseAdd + rawVal;
    const inBounds = target >= 0 && (romSize === 0 || target < romSize);

    rows.push({
      index: i,
      tableOffset: entryOffset + relOff,
      rawHex,
      targetOffset: inBounds ? target : null,
      targetNote: inBounds ? undefined : `${formatSignedHex(target)} (out of ROM)`,
    });
  }

  return {
    rows,
    pointerWidth,
    stride,
    littleEndian,
    baseAdd,
    requestedMode: mode,
    resolvedMode,
  };
}

const FILTER_OPTIONS: Array<{ id: KindFilter; label: string }> = [
  { id: 'all', label: 'All' },
  { id: 'tiles', label: 'Images / Tiles' },
  { id: 'tilemap', label: 'Tilemaps' },
  { id: 'palette', label: 'Palettes' },
  { id: 'pcm', label: 'Audio / PCM' },
  { id: 'text', label: 'Text' },
  { id: 'table', label: 'Tables' },
  { id: 'schema', label: 'Schema' },
  { id: 'other', label: 'Other' },
];

const MAX_SCHEMA_TABLE_ROWS = 100;

interface SchemaTablePreview {
  kind: 'records' | 'lut';
  sourceKey: string | null;
  totalCount: number;
  columns: string[];
  rows: Array<Record<string, unknown>>;
  values: unknown[];
}

function formatSchemaCell(val: unknown): string {
  if (val === null) return 'null';
  if (val === undefined) return '—';
  if (typeof val === 'string' || typeof val === 'number' || typeof val === 'boolean') {
    return String(val);
  }
  try {
    const s = JSON.stringify(val);
    return s.length > 64 ? `${s.slice(0, 61)}...` : s;
  } catch {
    return String(val);
  }
}

function extractSchemaTablePreview(parsed: unknown): SchemaTablePreview | null {
  let arr: unknown[] | null = null;
  let sourceKey: string | null = null;

  if (Array.isArray(parsed)) {
    arr = parsed;
  } else if (parsed && typeof parsed === 'object') {
    const obj = parsed as Record<string, unknown>;
    for (const preferred of ['rows', 'values', 'entries', 'items', 'records', 'table']) {
      if (Array.isArray(obj[preferred])) {
        arr = obj[preferred] as unknown[];
        sourceKey = preferred;
        break;
      }
    }
    if (!arr) {
      const arrayKeys = Object.keys(obj).filter((k) => Array.isArray(obj[k]));
      if (arrayKeys.length === 1) {
        sourceKey = arrayKeys[0];
        arr = obj[sourceKey] as unknown[];
      }
    }
  }

  if (!arr || arr.length === 0) return null;

  const sample = arr.slice(0, MAX_SCHEMA_TABLE_ROWS);
  const allPlainObjects = sample.every(
    (item) => item !== null && typeof item === 'object' && !Array.isArray(item),
  );
  if (allPlainObjects) {
    const colSet = new Set<string>();
    for (const item of sample) {
      for (const key of Object.keys(item as Record<string, unknown>)) {
        colSet.add(key);
      }
    }
    const columns = Array.from(colSet);
    if (columns.length > 0) {
      return {
        kind: 'records',
        sourceKey,
        totalCount: arr.length,
        columns,
        rows: sample as Array<Record<string, unknown>>,
        values: [],
      };
    }
  }

  const allPrimitives = sample.every(
    (item) =>
      item === null ||
      typeof item === 'number' ||
      typeof item === 'string' ||
      typeof item === 'boolean',
  );
  if (allPrimitives) {
    return {
      kind: 'lut',
      sourceKey,
      totalCount: arr.length,
      columns: [],
      rows: [],
      values: sample,
    };
  }

  return null;
}

const PIXEL_FORMAT_OPTIONS: Array<{ value: '' | PixelFormatOption; label: string }> = [
  { value: '', label: 'Auto' },
  { value: '2bpp-planar', label: '2bpp-planar' },
  { value: '4bpp-planar', label: '4bpp-planar' },
  { value: '4bpp-packed', label: '4bpp-packed' },
  { value: '1bpp', label: '1bpp' },
];

const TILE_ORDER_OPTIONS: Array<{ value: TileOrderOption; label: string }> = [
  { value: 'linear', label: 'linear' },
  { value: '1x2', label: '1x2' },
  { value: '2x2', label: '2x2' },
  { value: '2x2-col', label: '2x2-col' },
];

function estimateScriptSjisBytes(text: string): number {
  let bytes = 0;
  let i = 0;
  while (i < text.length) {
    if (text[i] === '<' && /^<0x[0-9a-fA-F]{2}>/.test(text.slice(i, i + 6))) {
      bytes += 1;
      i += 6;
      continue;
    }
    const cp = text.codePointAt(i) ?? 0;
    const step = cp > 0xffff ? 2 : 1;
    if (cp <= 0x7f || (cp >= 0xff61 && cp <= 0xff9f)) {
      bytes += 1;
    } else {
      bytes += 2;
    }
    i += step;
  }
  return bytes;
}

async function rgbaToPngBytes(
  rgba: Uint8Array,
  width: number,
  height: number,
): Promise<Uint8Array | null> {
  if (typeof document === 'undefined' || width <= 0 || height <= 0) return null;
  const canvas = document.createElement('canvas');
  canvas.width = width;
  canvas.height = height;
  const ctx = canvas.getContext('2d');
  if (!ctx) return null;
  const clamped = new Uint8ClampedArray(rgba.byteLength);
  clamped.set(rgba);
  ctx.putImageData(new ImageData(clamped, width, height), 0, 0);
  const blob = await new Promise<Blob | null>((resolve) => canvas.toBlob(resolve, 'image/png'));
  if (!blob) return null;
  return new Uint8Array(await blob.arrayBuffer());
}

export default function AssetBrowserTab(): React.ReactElement {
  const {
    wasm,
    romBytes,
    assetMapRaw,
    assetMapDoc,
    customAssetMapName,
    loadCustomAssetMap,
    activeSlug,
    selectedEntryId,
    setSelectedEntryId,
    assetKindFilterHint,
    setAssetKindFilterHint,
    focusOffset,
    setFocusOffset,
    jumpToOffset,
    modProject,
    queueModEdit,
    removeModEdit,
    setActiveTab,
  } = useRomSession();

  const allEntries = useMemo(() => getAssetEntries(assetMapDoc), [assetMapDoc]);
  const paletteEntries = useMemo(
    () => allEntries.filter((e) => matchesFilter(e, 'palette') && getEntrySize(e) > 0),
    [allEntries],
  );
  const tilesetEntries = useMemo(
    () => allEntries.filter((e) => classifySemanticCategory(e) === 'tiles'),
    [allEntries],
  );

  const [query, setQuery] = useState('');
  const [kindFilter, setKindFilter] = useState<KindFilter>('all');
  const [syncedEntryId, setSyncedEntryId] = useState<string | null>(null);

  useEffect(() => {
    if (assetKindFilterHint) {
      setKindFilter(assetKindFilterHint);
      setQuery('');
      setAssetKindFilterHint(null);
    }
  }, [assetKindFilterHint, setAssetKindFilterHint]);

  // Graphics inspector state
  const [zoom, setZoom] = useState(3);
  const [pixelFormat, setPixelFormat] = useState<'' | PixelFormatOption>('');
  const [tileOrder, setTileOrder] = useState<TileOrderOption>('linear');
  const [transparentZero, setTransparentZero] = useState(false);
  const [tilesPerRow, setTilesPerRow] = useState<number>(0); // 0 = auto
  const [customTilesPerRow, setCustomTilesPerRow] = useState<string>('');
  const [paletteId, setPaletteId] = useState<string>('');
  const [subPaletteIdx, setSubPaletteIdx] = useState<number>(0);

  // Preview output state (either PNG bytes from preview_asset_with_options or legacy AssetPreviewResult)
  const [pngBytes, setPngBytes] = useState<Uint8Array | null>(null);
  const [pngUrl, setPngUrl] = useState<string | null>(null);
  const [pngDims, setPngDims] = useState<{ width: number; height: number } | null>(null);
  const [preview, setPreview] = useState<AssetPreviewResult | null>(null);
  const [previewError, setPreviewError] = useState<string | null>(null);
  const [audioUrl, setAudioUrl] = useState<string | null>(null);

  // Composite tilemap viewer state
  const [compTilesetId, setCompTilesetId] = useState<string>('');
  const [compPaletteId, setCompPaletteId] = useState<string>('');
  const [compWidthTiles, setCompWidthTiles] = useState<string>('');
  const [compHeightTiles, setCompHeightTiles] = useState<string>('');
  const [compPixelFormat, setCompPixelFormat] = useState<'' | PixelFormatOption>('');
  const [compTileBase, setCompTileBase] = useState<number>(0);
  const [compTransparentZero, setCompTransparentZero] = useState<boolean>(false);
  const [compZoom, setCompZoom] = useState<number>(2);
  const [compPngBytes, setCompPngBytes] = useState<Uint8Array | null>(null);
  const [compPngUrl, setCompPngUrl] = useState<string | null>(null);
  const [compDims, setCompDims] = useState<{ width: number; height: number } | null>(null);
  const [compError, setCompError] = useState<string | null>(null);

  // Hex + Pointer table state
  const [hexLimit, setHexLimit] = useState<number>(512);
  const [showAllPointers, setShowAllPointers] = useState(false);
  const [pointerMode, setPointerMode] = useState<PointerMode>('auto');
  const [exportingZip, setExportingZip] = useState(false);
  const [zipNotice, setZipNotice] = useState<string | null>(null);

  const canvasRef = useRef<HTMLCanvasElement | null>(null);
  const customMapInputRef = useRef<HTMLInputElement | null>(null);
  const modPngInputRef = useRef<HTMLInputElement | null>(null);
  const modBinInputRef = useRef<HTMLInputElement | null>(null);

  // Mod Queue staging state
  const [modTextDraft, setModTextDraft] = useState<string>('');
  const modTextDirtyRef = useRef<boolean>(false);
  const wipTextDraftsRef = useRef<Map<string, string>>(new Map());
  const [isEditingJson, setIsEditingJson] = useState<boolean>(false);
  const [modJsonDraft, setModJsonDraft] = useState<string>('');
  const modJsonDirtyRef = useRef<boolean>(false);
  const wipJsonDraftsRef = useRef<Map<string, string>>(new Map());
  const [jsonEditStatus, setJsonEditStatus] = useState<{
    ok: boolean;
    message: string;
  } | null>(null);
  const [modStagedFile, setModStagedFile] = useState<{
    name: string;
    bytes: Uint8Array;
    kind: ModEditKind;
  } | null>(null);
  const [modValidation, setModValidation] = useState<{
    ok: boolean;
    message: string;
  } | null>(null);
  const [modBusy, setModBusy] = useState(false);

  const queuedEditMap = useMemo(() => {
    const map = new Map<string, ModEdit>();
    if (modProject) {
      for (const edit of modProject.edits) {
        map.set(edit.entryId, edit);
      }
    }
    return map;
  }, [modProject]);

  const focusBankStart = focusOffset !== null ? (focusOffset & ~0xffff) : null;
  const focusBankEnd = focusBankStart !== null ? focusBankStart + 0x10000 : null;

  const filteredEntries = useMemo(() => {
    const q = query.trim().toLowerCase();
    return allEntries.filter((e) => {
      if (!matchesFilter(e, kindFilter)) return false;
      if (focusBankStart !== null && focusBankEnd !== null) {
        const start = getEntryOffset(e);
        const end = start + Math.max(1, getEntrySize(e));
        if (start >= focusBankEnd || end <= focusBankStart) return false;
      }
      if (!q) return true;
      const offHex = formatHex(getEntryOffset(e)).toLowerCase();
      return (
        e.id.toLowerCase().includes(q) ||
        getEntryKind(e).toLowerCase().includes(q) ||
        offHex.includes(q) ||
        (e.description?.toLowerCase().includes(q) ?? false)
      );
    });
  }, [allEntries, focusBankEnd, focusBankStart, kindFilter, query]);

  // Select matching entry when focusOffset is set (including URL deep-links on >500-entry ROMs)
  const lastAppliedFocusRef = useRef<number | null>(null);
  useEffect(() => {
    if (focusOffset === null) {
      lastAppliedFocusRef.current = null;
      return;
    }
    if (allEntries.length === 0) return;

    const bankStart = focusOffset & ~0xffff;
    const bankEnd = bankStart + 0x10000;
    const current = selectedEntryId ? allEntries.find((e) => e.id === selectedEntryId) ?? null : null;
    const currentInBank =
      current !== null &&
      getEntryOffset(current) < bankEnd &&
      getEntryOffset(current) + Math.max(1, getEntrySize(current)) > bankStart;

    if (lastAppliedFocusRef.current === focusOffset && currentInBank) {
      return;
    }

    const containing = allEntries.find((e) => {
      const start = getEntryOffset(e);
      const size = Math.max(1, getEntrySize(e));
      return focusOffset >= start && focusOffset < start + size;
    });
    const inBank =
      containing ??
      allEntries.find((e) => {
        const start = getEntryOffset(e);
        const end = start + Math.max(1, getEntrySize(e));
        return start < bankEnd && end > bankStart;
      });

    lastAppliedFocusRef.current = focusOffset;
    if (inBank && inBank.id !== selectedEntryId) {
      setSelectedEntryId(inBank.id);
    }
  }, [allEntries, focusOffset, selectedEntryId, setSelectedEntryId]);

  // Auto-select first entry if none selected
  useEffect(() => {
    if (!selectedEntryId && filteredEntries.length > 0) {
      setSelectedEntryId(filteredEntries[0].id);
    }
  }, [filteredEntries, selectedEntryId, setSelectedEntryId]);

  const selectedEntry = useMemo(
    () => allEntries.find((e) => e.id === selectedEntryId) ?? null,
    [allEntries, selectedEntryId],
  );

  const selectedCategory = useMemo(
    () => (selectedEntry ? classifySemanticCategory(selectedEntry) : 'other'),
    [selectedEntry],
  );
  const isTilemap = useMemo(
    () => (selectedEntry ? isTilemapEntry(selectedEntry) : false),
    [selectedEntry],
  );
  const isPointerTable = useMemo(
    () => (selectedEntry ? isPointerTableEntry(selectedEntry) : false),
    [selectedEntry],
  );

  // Reset per-entry overrides & auto-select composite tilemap defaults on entry switch
  useEffect(() => {
    setPixelFormat('');
    setTileOrder('linear');
    setTilesPerRow(0);
    setCustomTilesPerRow('');
    setSubPaletteIdx(0);
    setShowAllPointers(false);
    setPointerMode('auto');

    if (!selectedEntry) {
      setPaletteId('');
      setCompTilesetId('');
      setCompPaletteId('');
      setSyncedEntryId(null);
      return;
    }
    const related = extractRelatedIds(selectedEntry);

    // Auto-select palette if related
    const relPal = related.palettes.find((id) => paletteEntries.some((p) => p.id === id)) ?? '';
    setPaletteId(relPal);

    if (isTilemapEntry(selectedEntry)) {
      const entryOff = getEntryOffset(selectedEntry);
      const relTile =
        related.tiles.find((id) => tilesetEntries.some((t) => t.id === id)) ??
        [...tilesetEntries].sort(
          (a, b) =>
            Math.abs(getEntryOffset(a) - entryOff) - Math.abs(getEntryOffset(b) - entryOff),
        )[0]?.id ??
        '';
      setCompTilesetId(relTile);
      setCompPaletteId(relPal);

      const fmt = getEntryMapping(selectedEntry)?.params?.format;
      const w = parseNumericMeta(fmt?.width);
      const h = parseNumericMeta(fmt?.height);
      setCompWidthTiles(w ? String(w) : '32');
      setCompHeightTiles(h ? String(h) : '');
      setCompPixelFormat('');
      setCompTileBase(0);
    }

    setSyncedEntryId(selectedEntry.id);
  }, [selectedEntry, paletteEntries, tilesetEntries]);

  const selectedPaletteEntry = useMemo(
    () => paletteEntries.find((p) => p.id === paletteId) ?? null,
    [paletteEntries, paletteId],
  );
  const maxSubPalettes = selectedPaletteEntry ? getSubPaletteCount(selectedPaletteEntry) : 1;

  const effectiveTilesPerRow = useMemo(() => {
    if (customTilesPerRow.trim() !== '') {
      const n = Number.parseInt(customTilesPerRow.trim(), 10);
      if (Number.isFinite(n) && n >= 1 && n <= 256) return n;
    }
    return tilesPerRow;
  }, [customTilesPerRow, tilesPerRow]);

  const hasGraphicsOverrides =
    pixelFormat !== '' ||
    tileOrder !== 'linear' ||
    transparentZero ||
    effectiveTilesPerRow > 0 ||
    paletteId !== '' ||
    subPaletteIdx > 0;

  // Decode preview whenever selection, ROM, or inspector options change
  useEffect(() => {
    if (!selectedEntry || !romBytes || !assetMapRaw || !wasm) {
      setPreviewError(null);
      setPreview(null);
      setPngBytes(null);
      setPngDims(null);
      return;
    }
    if (syncedEntryId !== selectedEntry.id) {
      return;
    }

    setPreviewError(null);
    setPreview(null);
    setPngBytes(null);
    setPngDims(null);

    const useOptionsPng =
      selectedCategory === 'tiles' ||
      (pixelFormat !== '' && selectedCategory !== 'palette' && !isTilemap);

    if (useOptionsPng) {
      try {
        const opts: PreviewAssetOptions = {};
        if (pixelFormat) opts.pixel_format = pixelFormat;
        if (tileOrder !== 'linear') opts.tile_order = tileOrder;
        if (transparentZero) opts.transparent_zero = true;
        if (effectiveTilesPerRow > 0) opts.tiles_per_row = effectiveTilesPerRow;
        if (paletteId) opts.palette_id = paletteId;
        if (subPaletteIdx > 0 || paletteId) opts.palette_index = subPaletteIdx;

        const png = wasm.preview_asset_with_options(
          romBytes,
          assetMapRaw,
          selectedEntry.id,
          opts,
        );
        setPngBytes(png);
        setPngDims(readPngDimensions(png));
        return;
      } catch (err) {
        // If user forced overrides, surface the exact error; otherwise fall back to preview_asset
        if (hasGraphicsOverrides) {
          setPreviewError(err instanceof Error ? err.message : String(err));
          return;
        }
      }
    }

    try {
      const res = wasm.preview_asset(
        romBytes,
        assetMapRaw,
        selectedEntry.id,
        undefined,
        effectiveTilesPerRow > 0 ? effectiveTilesPerRow : undefined,
      );
      setPreview(res);
    } catch (err) {
      setPreviewError(err instanceof Error ? err.message : String(err));
    }
  }, [
    assetMapRaw,
    effectiveTilesPerRow,
    hasGraphicsOverrides,
    isTilemap,
    paletteId,
    pixelFormat,
    romBytes,
    selectedCategory,
    selectedEntry,
    subPaletteIdx,
    syncedEntryId,
    tileOrder,
    transparentZero,
    wasm,
  ]);

  // Manage PNG ObjectURL lifecycle for preview_asset_with_options
  useEffect(() => {
    if (!pngBytes) {
      setPngUrl(null);
      return undefined;
    }
    const copy = new Uint8Array(pngBytes.byteLength);
    copy.set(pngBytes);
    const url = URL.createObjectURL(new Blob([copy], { type: 'image/png' }));
    setPngUrl(url);
    return () => URL.revokeObjectURL(url);
  }, [pngBytes]);

  // Render composite tilemap PNG when viewing a tilemap entry
  useEffect(() => {
    if (!isTilemap || !selectedEntry || !romBytes || !assetMapRaw || !wasm || !compTilesetId) {
      setCompError(null);
      setCompPngBytes(null);
      setCompDims(null);
      return;
    }
    if (syncedEntryId !== selectedEntry.id) {
      return;
    }

    setCompError(null);
    setCompPngBytes(null);
    setCompDims(null);

    try {
      const opts: TilemapCompositeOptions = {};
      const w = Number.parseInt(compWidthTiles.trim(), 10);
      if (Number.isFinite(w) && w > 0) opts.width_tiles = w;
      const h = Number.parseInt(compHeightTiles.trim(), 10);
      if (Number.isFinite(h) && h > 0) opts.height_tiles = h;
      if (compPixelFormat) opts.pixel_format = compPixelFormat;
      if (compTransparentZero) opts.transparent_zero = true;
      if (compTileBase > 0) opts.tile_base = compTileBase;

      const png = wasm.render_tilemap_composite(
        romBytes,
        assetMapRaw,
        selectedEntry.id,
        compTilesetId,
        compPaletteId || null,
        opts,
      );
      setCompPngBytes(png);
      setCompDims(readPngDimensions(png));
    } catch (err) {
      setCompError(err instanceof Error ? err.message : String(err));
    }
  }, [
    assetMapRaw,
    compHeightTiles,
    compPaletteId,
    compPixelFormat,
    compTileBase,
    compTilesetId,
    compTransparentZero,
    compWidthTiles,
    isTilemap,
    romBytes,
    selectedEntry,
    syncedEntryId,
    wasm,
  ]);

  // Manage composite PNG ObjectURL lifecycle
  useEffect(() => {
    if (!compPngBytes) {
      setCompPngUrl(null);
      return undefined;
    }
    const copy = new Uint8Array(compPngBytes.byteLength);
    copy.set(compPngBytes);
    const url = URL.createObjectURL(new Blob([copy], { type: 'image/png' }));
    setCompPngUrl(url);
    return () => URL.revokeObjectURL(url);
  }, [compPngBytes]);

  // Render legacy RGBA image preview onto crisp nearest-neighbor canvas
  useEffect(() => {
    if (!preview || preview.kind !== 'image') return;
    const canvas = canvasRef.current;
    if (!canvas) return;
    const rgba = toUint8Array(preview.rgba);
    canvas.width = preview.width;
    canvas.height = preview.height;
    const ctx = canvas.getContext('2d');
    if (!ctx) return;
    const clamped = new Uint8ClampedArray(rgba.byteLength);
    clamped.set(rgba);
    const imgData = new ImageData(clamped, preview.width, preview.height);
    ctx.putImageData(imgData, 0, 0);
  }, [preview, pngUrl, isTilemap]);

  // Manage audio ObjectURL lifecycle
  useEffect(() => {
    if (preview && preview.kind === 'wav') {
      const wavBytes = toUint8Array(preview.wav);
      const copy = new Uint8Array(wavBytes.byteLength);
      copy.set(wavBytes);
      const url = URL.createObjectURL(new Blob([copy], { type: 'audio/wav' }));
      setAudioUrl(url);
      return () => URL.revokeObjectURL(url);
    }
    setAudioUrl(null);
    return undefined;
  }, [preview]);

  const rawSlice = useMemo(() => {
    if (!selectedEntry || !romBytes) return null;
    const start = getEntryOffset(selectedEntry);
    const size = getEntrySize(selectedEntry);
    if (start < 0 || size <= 0 || start >= romBytes.length) return null;
    return romBytes.slice(start, Math.min(romBytes.length, start + size));
  }, [romBytes, selectedEntry]);

  const pointerTableData = useMemo(() => {
    if (!selectedEntry || !rawSlice || !isPointerTable) return null;
    return decodePointerTable(selectedEntry, rawSlice, romBytes?.length ?? 0, pointerMode);
  }, [isPointerTable, pointerMode, rawSlice, romBytes, selectedEntry]);

  const showGraphicsControls =
    Boolean(romBytes && selectedEntry) &&
    (selectedCategory === 'tiles' || Boolean(pngUrl) || preview?.kind === 'image');

  const selectedQueuedEdit = selectedEntry ? queuedEditMap.get(selectedEntry.id) ?? null : null;
  const selectedEntryIdRef = useRef<string | null>(null);
  selectedEntryIdRef.current = selectedEntry?.id ?? null;

  const isTextAsset = useMemo(() => {
    if (!selectedEntry) return false;
    const fid = getEntryKind(selectedEntry).toLowerCase();
    return selectedCategory === 'text' || preview?.kind === 'text' || fid.startsWith('ws.text.');
  }, [preview, selectedCategory, selectedEntry]);

  const isSchemaAsset = useMemo(() => {
    if (!selectedEntry) return false;
    return isSchemaEntry(selectedEntry) || preview?.kind === 'json';
  }, [preview, selectedEntry]);

  const isGraphicsAsset = useMemo(() => {
    if (!selectedEntry || isTextAsset || isSchemaAsset || isTilemap || selectedCategory === 'palette') {
      return false;
    }
    return selectedCategory === 'tiles' || Boolean(pngUrl) || preview?.kind === 'image';
  }, [isSchemaAsset, isTextAsset, isTilemap, pngUrl, preview, selectedCategory, selectedEntry]);

  const isCompressedAsset = useMemo(() => {
    if (!selectedEntry) return false;
    const fid = getEntryKind(selectedEntry).toLowerCase();
    return fid.startsWith('ws.codec.') || Boolean(getCodecBadge(selectedEntry));
  }, [selectedEntry]);

  // Clear WIP text & JSON drafts and browser filters/notices when ROM changes
  const prevRomBytesRef = useRef<Uint8Array | null>(romBytes);
  useEffect(() => {
    wipTextDraftsRef.current.clear();
    wipJsonDraftsRef.current.clear();
    if (prevRomBytesRef.current !== romBytes) {
      prevRomBytesRef.current = romBytes;
      setZipNotice(null);
      setQuery('');
      setKindFilter('all');
    }
  }, [romBytes]);

  // Reset Mod Queue staging state when selected entry or ROM changes
  useEffect(() => {
    setModStagedFile(null);
    setModValidation(null);
    setIsEditingJson(false);
    setJsonEditStatus(null);
    const hasWip = selectedEntryId ? wipTextDraftsRef.current.has(selectedEntryId) : false;
    modTextDirtyRef.current = hasWip;
    const hasJsonWip = selectedEntryId ? wipJsonDraftsRef.current.has(selectedEntryId) : false;
    modJsonDirtyRef.current = hasJsonWip;
  }, [selectedEntryId, romBytes]);

  const selectedQueuedTextUpdatedAt =
    selectedQueuedEdit?.kind === 'text' ? selectedQueuedEdit.updatedAt : null;
  const selectedQueuedTextBase64 =
    selectedQueuedEdit?.kind === 'text' ? selectedQueuedEdit.payloadBase64 : null;
  const previewText = preview?.kind === 'text' ? preview.text : null;

  const selectedQueuedJsonUpdatedAt =
    selectedQueuedEdit?.kind === 'json' ? selectedQueuedEdit.updatedAt : null;
  const selectedQueuedJsonBase64 =
    selectedQueuedEdit?.kind === 'json' ? selectedQueuedEdit.payloadBase64 : null;
  const previewJson = preview?.kind === 'json' ? preview.json : null;

  const schemaPreviewData = useMemo(() => {
    if (previewJson === null) return null;
    try {
      const parsed: unknown = JSON.parse(previewJson);
      return {
        prettyJson: JSON.stringify(parsed, null, 2),
        tablePreview: extractSchemaTablePreview(parsed),
      };
    } catch {
      return {
        prettyJson: previewJson,
        tablePreview: null,
      };
    }
  }, [previewJson]);

  // Pre-fill JSON draft from WIP draft, queued JSON edit, or decoded schema JSON
  useEffect(() => {
    if (!selectedEntryId || !isSchemaAsset) {
      setModJsonDraft('');
      return;
    }
    const savedWip = wipJsonDraftsRef.current.get(selectedEntryId);
    if (savedWip !== undefined) {
      setModJsonDraft(savedWip);
      modJsonDirtyRef.current = true;
      return;
    }
    if (modJsonDirtyRef.current) {
      return;
    }
    if (selectedQueuedJsonBase64 !== null) {
      try {
        setModJsonDraft(base64ToText(selectedQueuedJsonBase64));
        return;
      } catch {
        // Fall through to preview JSON
      }
    }
    if (schemaPreviewData) {
      setModJsonDraft(schemaPreviewData.prettyJson);
    } else if (previewJson !== null) {
      setModJsonDraft(previewJson);
    } else {
      setModJsonDraft('');
    }
  }, [
    isSchemaAsset,
    previewJson,
    schemaPreviewData,
    selectedEntryId,
    selectedQueuedJsonBase64,
    selectedQueuedJsonUpdatedAt,
  ]);

  // Pre-fill text draft from WIP draft, queued edit, or decoded text preview (never wipe dirty user input on validation error)
  useEffect(() => {
    if (!selectedEntryId || !isTextAsset) {
      setModTextDraft('');
      return;
    }
    const savedWip = wipTextDraftsRef.current.get(selectedEntryId);
    if (savedWip !== undefined) {
      setModTextDraft(savedWip);
      modTextDirtyRef.current = true;
      return;
    }
    if (modTextDirtyRef.current) {
      return;
    }
    if (selectedQueuedTextBase64 !== null) {
      try {
        setModTextDraft(base64ToText(selectedQueuedTextBase64));
        return;
      } catch {
        // Fall through to preview text
      }
    }
    if (previewText !== null) {
      setModTextDraft(previewText);
    } else if (rawSlice) {
      setModTextDraft(new TextDecoder('utf-8', { fatal: false }).decode(rawSlice));
    } else {
      setModTextDraft('');
    }
  }, [
    isTextAsset,
    previewText,
    rawSlice,
    selectedEntryId,
    selectedQueuedTextBase64,
    selectedQueuedTextUpdatedAt,
  ]);

  const validateReplacementBytes = (
    payloadBytes: Uint8Array,
    kind: ModEditKind,
  ): { ok: boolean; message: string } => {
    if (!wasm || !romBytes || !assetMapRaw || !selectedEntry) {
      return { ok: false, message: 'Load a ROM with an active asset map and WASM runtime first.' };
    }
    try {
      const res = wasm.replace_asset_with_kind(
        romBytes,
        assetMapRaw,
        selectedEntry.id,
        kind,
        payloadBytes,
      );
      const diffBytes = countDiffBytes(romBytes, res.patched_rom);
      return {
        ok: true,
        message: `Fits! ${diffBytes.toLocaleString()} B changed (IPS ${formatBytes(res.ips_patch.length)})`,
      };
    } catch (err) {
      return {
        ok: false,
        message: err instanceof Error ? err.message : String(err),
      };
    }
  };

  const handleStageModFile = async (file: File, kind: ModEditKind) => {
    const targetId = selectedEntry?.id ?? null;
    if (!targetId) return;
    const bytes = new Uint8Array(await file.arrayBuffer());
    if (selectedEntryIdRef.current !== targetId) return;
    setModStagedFile({ name: file.name, bytes, kind });
    setModValidation(validateReplacementBytes(bytes, kind));
  };

  const handleQueueStagedFile = async () => {
    if (!selectedEntry || !modStagedFile) return;
    const check = validateReplacementBytes(modStagedFile.bytes, modStagedFile.kind);
    setModValidation(check);
    if (!check.ok) return;
    setModBusy(true);
    try {
      await queueModEdit({
        entryId: selectedEntry.id,
        formatId: getEntryKind(selectedEntry),
        offset: getEntryOffset(selectedEntry),
        originalSize: getEntrySize(selectedEntry),
        kind: modStagedFile.kind,
        enabled: true,
        label: modStagedFile.name,
        payloadBase64: bytesToBase64(modStagedFile.bytes),
      });
      setModValidation({
        ok: true,
        message: `Queued "${modStagedFile.name}" in Mod Project (${check.message})`,
      });
    } finally {
      setModBusy(false);
    }
  };

  const handleTestAndQueueText = async () => {
    if (!selectedEntry) return;
    const bytes = new TextEncoder().encode(modTextDraft);
    const check = validateReplacementBytes(bytes, 'text');
    setModValidation(check);
    if (!check.ok) {
      // Preserve unsaved WIP draft so validation errors never wipe the textarea
      wipTextDraftsRef.current.set(selectedEntry.id, modTextDraft);
      modTextDirtyRef.current = true;
      return;
    }
    setModBusy(true);
    try {
      await queueModEdit({
        entryId: selectedEntry.id,
        formatId: getEntryKind(selectedEntry),
        offset: getEntryOffset(selectedEntry),
        originalSize: getEntrySize(selectedEntry),
        kind: 'text',
        enabled: true,
        label: 'Inline text edit',
        payloadBase64: textToBase64(modTextDraft),
      });
      wipTextDraftsRef.current.delete(selectedEntry.id);
      modTextDirtyRef.current = false;
      setModValidation({
        ok: true,
        message: `Queued text edit in Mod Project (${check.message})`,
      });
    } finally {
      setModBusy(false);
    }
  };

  const handleApplyJsonEdit = async () => {
    if (!selectedEntry) return;
    setModValidation(null);
    try {
      JSON.parse(modJsonDraft);
    } catch (err) {
      const msg = `Invalid JSON syntax: ${err instanceof Error ? err.message : String(err)}`;
      setJsonEditStatus({ ok: false, message: msg });
      wipJsonDraftsRef.current.set(selectedEntry.id, modJsonDraft);
      modJsonDirtyRef.current = true;
      return;
    }

    const bytes = new TextEncoder().encode(modJsonDraft);
    const check = validateReplacementBytes(bytes, 'json');
    setJsonEditStatus(check);
    if (!check.ok) {
      wipJsonDraftsRef.current.set(selectedEntry.id, modJsonDraft);
      modJsonDirtyRef.current = true;
      return;
    }

    setModBusy(true);
    try {
      await queueModEdit({
        entryId: selectedEntry.id,
        formatId: getEntryKind(selectedEntry),
        offset: getEntryOffset(selectedEntry),
        originalSize: getEntrySize(selectedEntry),
        kind: 'json',
        enabled: true,
        label: 'Schema JSON edit',
        payloadBase64: textToBase64(modJsonDraft),
      });
      wipJsonDraftsRef.current.delete(selectedEntry.id);
      modJsonDirtyRef.current = false;
      const okMsg = `Queued JSON edit in Mod Project (${check.message})`;
      setJsonEditStatus({ ok: true, message: okMsg });
    } finally {
      setModBusy(false);
    }
  };

  const handleExportZip = async () => {
    if (!romBytes || filteredEntries.length === 0) return;
    setExportingZip(true);
    setZipNotice(null);
    try {
      const files: Record<string, Uint8Array> = {};
      const limit = Math.min(filteredEntries.length, 500);
      for (let i = 0; i < limit; i++) {
        const entry = filteredEntries[i];
        const safeName = entry.id.replace(/[^a-zA-Z0-9._-]+/g, '_');
        const cat = classifySemanticCategory(entry);
        if (wasm && assetMapRaw) {
          // Export graphics/tilesets/palettes as actual .png images
          if (cat === 'tiles' || cat === 'palette') {
            try {
              const png = wasm.preview_asset_with_options(romBytes, assetMapRaw, entry.id, {});
              if (png && png.byteLength > 0) {
                files[`${safeName}.png`] = png;
                continue;
              }
            } catch {
              // Fall back to preview_asset RGBA -> PNG below
            }
          }
          try {
            const decoded = wasm.preview_asset(romBytes, assetMapRaw, entry.id);
            if (decoded.kind === 'image') {
              const png = await rgbaToPngBytes(
                toUint8Array(decoded.rgba),
                decoded.width,
                decoded.height,
              );
              if (png && png.byteLength > 0) {
                files[`${safeName}.png`] = png;
                continue;
              }
            }
            if (decoded.kind === 'wav') {
              files[`${safeName}.wav`] = toUint8Array(decoded.wav);
              continue;
            }
            if (decoded.kind === 'bytes') {
              files[`${safeName}.bin`] = toUint8Array(decoded.data);
              continue;
            }
            if (decoded.kind === 'text') {
              files[`${safeName}.txt`] = new TextEncoder().encode(decoded.text);
              continue;
            }
            if (decoded.kind === 'json') {
              files[`${safeName}.json`] = new TextEncoder().encode(decoded.json);
              continue;
            }
          } catch {
            // Fall through to raw ROM slice
          }
        }
        const start = getEntryOffset(entry);
        const size = getEntrySize(entry);
        if (start >= 0 && size > 0 && start + size <= romBytes.length) {
          files[`${safeName}.bin`] = romBytes.slice(start, start + size);
        }
      }
      downloadZip(files, `${activeSlug ?? 'wonderswan'}-assets.zip`);
      if (filteredEntries.length > 500) {
        setZipNotice(
          `Exported first 500 of ${filteredEntries.length.toLocaleString()} filtered entries. Refine your search or category filter to export specific subsets.`,
        );
      }
    } finally {
      setExportingZip(false);
    }
  };

  return (
    <div className="ws-split">
      {/* Left pane: Search + Filter + Entry List */}
      <div className="ws-card" style={{ marginBottom: 0 }}>
        <div className="ws-card-header">
          <div>
            <h3 className="ws-card-title">
              Mapped Assets ({filteredEntries.length}/{allEntries.length})
            </h3>
            {customAssetMapName && (
              <div style={{ marginTop: '0.2rem' }}>
                <span className="ws-badge ws-badge--info">Custom: {customAssetMapName}</span>
              </div>
            )}
          </div>
          <div style={{ display: 'flex', gap: '0.35rem', flexWrap: 'wrap', alignItems: 'center' }}>
            <input
              ref={customMapInputRef}
              type="file"
              accept=".json,application/json"
              aria-label="Load custom asset-map.json"
              style={{ display: 'none' }}
              onChange={(e) => {
                const f = e.target.files?.[0];
                if (f) void loadCustomAssetMap(f);
                e.target.value = '';
              }}
            />
            <button
              type="button"
              className="ws-btn ws-btn--sm"
              title="Load a local formatkit.asset-map.v1 JSON file to test against the loaded ROM"
              onClick={() => customMapInputRef.current?.click()}
            >
              Load Custom asset-map.json
            </button>
            <button
              type="button"
              className="ws-btn ws-btn--sm"
              disabled={!romBytes || filteredEntries.length === 0 || exportingZip}
              onClick={() => void handleExportZip()}
            >
              {exportingZip
                ? 'Zipping...'
                : filteredEntries.length > 500
                  ? 'Export Filtered ZIP (first 500)'
                  : 'Export Filtered ZIP'}
            </button>
          </div>
        </div>

        {zipNotice && (
          <div
            style={{
              marginBottom: '0.55rem',
              padding: '0.45rem 0.65rem',
              borderRadius: 6,
              border: '1px solid rgba(245, 158, 11, 0.45)',
              background: 'rgba(245, 158, 11, 0.1)',
              fontSize: '0.78rem',
            }}
          >
            {zipNotice}
          </div>
        )}

        <input
          type="search"
          className="ws-input"
          style={{ width: '100%', marginBottom: '0.55rem' }}
          placeholder="Search id, kind, or 0x offset..."
          value={query}
          onChange={(e) => setQuery(e.target.value)}
        />

        <div style={{ display: 'flex', flexWrap: 'wrap', gap: '0.3rem', marginBottom: '0.65rem' }}>
          {FILTER_OPTIONS.map((f) => (
            <button
              key={f.id}
              type="button"
              className={`ws-btn ws-btn--sm ${kindFilter === f.id ? 'ws-btn--primary' : ''}`}
              onClick={() => setKindFilter(f.id)}
            >
              {f.label}
            </button>
          ))}
        </div>

        {focusOffset !== null && (
          <div style={{ marginBottom: '0.5rem', display: 'flex', alignItems: 'center', gap: '0.5rem', flexWrap: 'wrap' }}>
            <span className="ws-badge ws-badge--info">
              Focus: {formatHex(focusOffset)} (Bank 0x
              {(focusOffset >>> 16).toString(16).toUpperCase().padStart(2, '0')})
            </span>
            <button
              type="button"
              className="ws-btn ws-btn--sm"
              onClick={() => setFocusOffset(null)}
            >
              Clear
            </button>
          </div>
        )}

        <div className="ws-entry-list">
          {filteredEntries.length === 0 ? (
            <div className="ws-muted" style={{ padding: '1rem', fontSize: '0.85rem' }}>
              {allEntries.length === 0
                ? 'Load a recognized ROM or select a title in Tab 1 to browse its asset map.'
                : focusOffset !== null
                  ? `No mapped entries in Bank 0x${(focusOffset >>> 16).toString(16).toUpperCase().padStart(2, '0')} match your filter. Click Clear to view all banks.`
                  : 'No entries match your filter.'}
            </div>
          ) : (
            filteredEntries.slice(0, 500).map((entry) => {
              const selected = entry.id === selectedEntryId;
              const queued = queuedEditMap.get(entry.id);
              return (
                <button
                  key={entry.id}
                  type="button"
                  className={`ws-entry-row ${selected ? 'ws-entry-row--selected' : ''}`}
                  onClick={() => setSelectedEntryId(entry.id)}
                >
                  <div
                    style={{
                      display: 'flex',
                      justifyContent: 'space-between',
                      gap: '0.5rem',
                      alignItems: 'center',
                    }}
                  >
                    <span
                      className="ws-mono"
                      style={{
                        fontSize: '0.82rem',
                        fontWeight: 700,
                        display: 'inline-flex',
                        alignItems: 'center',
                        gap: '0.35rem',
                        flexWrap: 'wrap',
                      }}
                    >
                      {entry.id}
                      {isSchemaEntry(entry) && (
                        <span
                          className="ws-badge ws-badge--info"
                          style={{ padding: '0.02rem 0.35rem', fontSize: '0.66rem' }}
                        >
                          Schema
                        </span>
                      )}
                      {queued && (
                        <span
                          className={`ws-badge ${queued.enabled ? 'ws-badge--ok' : 'ws-badge--warn'}`}
                          style={{ padding: '0.02rem 0.35rem', fontSize: '0.66rem' }}
                        >
                          Queued in Mod
                        </span>
                      )}
                    </span>
                    <span className="ws-mono ws-muted" style={{ fontSize: '0.75rem' }}>
                      {formatHex(getEntryOffset(entry))}
                    </span>
                  </div>
                  <div
                    style={{
                      display: 'flex',
                      justifyContent: 'space-between',
                      fontSize: '0.75rem',
                    }}
                    className="ws-muted"
                  >
                    <span>
                      {getInnerFormat(entry) || getEntryKind(entry)}
                      {getCodecBadge(entry) ? ` · ${getCodecBadge(entry)}` : ''}
                    </span>
                    <span className="ws-mono">{formatBytes(getEntrySize(entry))}</span>
                  </div>
                </button>
              );
            })
          )}
          {filteredEntries.length > 500 && (
            <div
              className="ws-muted"
              style={{
                padding: '0.55rem 0.7rem',
                fontSize: '0.76rem',
                textAlign: 'center',
                borderTop: '1px solid var(--ws-border)',
              }}
            >
              Showing first 500 of {filteredEntries.length.toLocaleString()} entries — refine your
              search or filter to narrow results.
            </div>
          )}
        </div>
      </div>

      {/* Right pane: Live Preview, Inspector Controls, Composite Tilemap & Hex/Pointer Views */}
      <div className="ws-card" style={{ marginBottom: 0 }}>
        {!selectedEntry ? (
          <div className="ws-muted">Select an asset from the list to inspect and export it.</div>
        ) : (
          <>
            <div className="ws-card-header">
              <div>
                <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem', flexWrap: 'wrap' }}>
                  <h3 className="ws-card-title ws-mono">{selectedEntry.id}</h3>
                  {isSchemaAsset && (
                    <span className="ws-badge ws-badge--info">Schema</span>
                  )}
                  {selectedQueuedEdit && (
                    <span
                      className={`ws-badge ${selectedQueuedEdit.enabled ? 'ws-badge--ok' : 'ws-badge--warn'}`}
                    >
                      {selectedQueuedEdit.enabled ? 'Queued in Mod' : 'Queued (Disabled)'}
                    </span>
                  )}
                </div>
                <div className="ws-muted" style={{ fontSize: '0.8rem' }}>
                  {getEntryKind(selectedEntry)} &middot; {formatHex(getEntryOffset(selectedEntry))}{' '}
                  &middot; {formatBytes(getEntrySize(selectedEntry))}
                </div>
              </div>

              <div style={{ display: 'flex', gap: '0.45rem', flexWrap: 'wrap' }}>
                {rawSlice && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--sm"
                    onClick={() => downloadBytes(rawSlice, `${selectedEntry.id}.bin`)}
                  >
                    Download Raw
                  </button>
                )}
                {pngBytes && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() => downloadBytes(pngBytes, `${selectedEntry.id}.png`, 'image/png')}
                  >
                    Download PNG
                  </button>
                )}
                {!pngBytes && preview?.kind === 'image' && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() => {
                      if (canvasRef.current) {
                        void downloadCanvasPng(canvasRef.current, `${selectedEntry.id}.png`);
                      }
                    }}
                  >
                    Download PNG
                  </button>
                )}
                {preview?.kind === 'wav' && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() =>
                      downloadBytes(toUint8Array(preview.wav), `${selectedEntry.id}.wav`, 'audio/wav')
                    }
                  >
                    Download WAV
                  </button>
                )}
                {preview?.kind === 'bytes' && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() =>
                      downloadBytes(toUint8Array(preview.data), `${selectedEntry.id}.dec.bin`)
                    }
                  >
                    Download Decompressed
                  </button>
                )}
                {preview?.kind === 'text' && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() => downloadText(preview.text, `${selectedEntry.id}.txt`)}
                  >
                    Download TXT
                  </button>
                )}
                {preview?.kind === 'json' && (
                  <button
                    type="button"
                    className="ws-btn ws-btn--primary ws-btn--sm"
                    onClick={() =>
                      downloadText(
                        schemaPreviewData?.prettyJson ?? preview.json,
                        `${selectedEntry.id}.json`,
                        'application/json;charset=utf-8',
                      )
                    }
                  >
                    Download JSON
                  </button>
                )}
              </div>
            </div>

            {!romBytes && (
              <div className="ws-muted" style={{ fontSize: '0.86rem' }}>
                Drop the matching <code>.ws</code> / <code>.wsc</code> ROM above to decode live
                pixels, composite tilemaps, audio, and decompressed streams in your browser.
              </div>
            )}

            {/* Graphics / Tileset Inspector Controls */}
            {showGraphicsControls && !isTilemap && (
              <div className="ws-inspector-bar" aria-label="Graphics inspector controls">
                {selectedCategory !== 'palette' && (
                  <>
                    <label className="ws-inspector-field">
                      Pixel Format:
                      <select
                        className="ws-select"
                        aria-label="Pixel Format"
                        value={pixelFormat}
                        onChange={(e) => setPixelFormat(e.target.value as '' | PixelFormatOption)}
                      >
                        {PIXEL_FORMAT_OPTIONS.map((opt) => (
                          <option key={opt.value || 'auto'} value={opt.value}>
                            {opt.label}
                          </option>
                        ))}
                      </select>
                    </label>

                    <label className="ws-inspector-field">
                      Tile Order:
                      <select
                        className="ws-select"
                        aria-label="Tile Order"
                        value={tileOrder}
                        onChange={(e) => setTileOrder(e.target.value as TileOrderOption)}
                      >
                        {TILE_ORDER_OPTIONS.map((opt) => (
                          <option key={opt.value} value={opt.value}>
                            {opt.label}
                          </option>
                        ))}
                      </select>
                    </label>

                    <label className="ws-inspector-field" style={{ cursor: 'pointer' }}>
                      <input
                        type="checkbox"
                        checked={transparentZero}
                        onChange={(e) => setTransparentZero(e.target.checked)}
                      />
                      Transparent Index 0
                    </label>

                    <label className="ws-inspector-field">
                      Tiles/Row:
                      <select
                        className="ws-select"
                        aria-label="Tiles per row preset"
                        value={tilesPerRow}
                        onChange={(e) => {
                          setTilesPerRow(Number(e.target.value));
                          setCustomTilesPerRow('');
                        }}
                      >
                        <option value={0}>Auto</option>
                        {[8, 16, 24, 32].map((w) => (
                          <option key={w} value={w}>
                            {w}
                          </option>
                        ))}
                      </select>
                      <input
                        type="number"
                        min={1}
                        max={256}
                        className="ws-input"
                        style={{ width: 64 }}
                        placeholder="Custom"
                        aria-label="Custom tiles per row"
                        value={customTilesPerRow}
                        onChange={(e) => setCustomTilesPerRow(e.target.value)}
                      />
                    </label>

                    {paletteEntries.length > 0 && (
                      <label className="ws-inspector-field">
                        Palette:
                        <select
                          className="ws-select"
                          aria-label="Palette"
                          value={paletteId}
                          onChange={(e) => {
                            setPaletteId(e.target.value);
                            setSubPaletteIdx(0);
                          }}
                        >
                          <option value="">Default / Grayscale</option>
                          {paletteEntries.map((p) => {
                            const pKind = getPaletteKindLabel(p);
                            const cnt = getSubPaletteCount(p);
                            return (
                              <option key={p.id} value={p.id}>
                                {p.id} ({formatHex(getEntryOffset(p))} &middot; {pKind}
                                {cnt > 1 ? ` · ${cnt} pals` : ''})
                              </option>
                            );
                          })}
                        </select>
                      </label>
                    )}

                    {paletteId && (
                      <label className="ws-inspector-field">
                        Palette Index:
                        <select
                          className="ws-select"
                          aria-label="Palette Index"
                          value={subPaletteIdx}
                          onChange={(e) => setSubPaletteIdx(Number(e.target.value))}
                        >
                          {Array.from({ length: maxSubPalettes }, (_, i) => (
                            <option key={i} value={i}>
                              #{i}
                            </option>
                          ))}
                        </select>
                      </label>
                    )}
                  </>
                )}

                <label className="ws-inspector-field">
                  Zoom ({zoom}×):
                  <input
                    type="range"
                    min={1}
                    max={8}
                    value={zoom}
                    onChange={(e) => setZoom(Number(e.target.value))}
                  />
                </label>

                {(pngDims || preview?.kind === 'image') && (
                  <span className="ws-badge ws-badge--info">
                    {pngDims
                      ? `${pngDims.width} × ${pngDims.height} px`
                      : preview?.kind === 'image'
                        ? `${preview.width} × ${preview.height} px`
                        : ''}
                  </span>
                )}
              </div>
            )}

            {previewError && (
              <div style={{ color: 'var(--ws-accent-rose)', fontSize: '0.85rem', marginBottom: '0.75rem' }}>
                Decode error: {previewError}
              </div>
            )}

            {/* PNG Preview from preview_asset_with_options */}
            {pngUrl && !isTilemap && (
              <div style={{ overflow: 'auto', maxHeight: 500 }}>
                <img
                  src={pngUrl}
                  alt={selectedEntry.id}
                  className={`ws-pixel-canvas ${transparentZero ? 'ws-pixel-canvas--checker' : ''}`}
                  style={
                    pngDims
                      ? { width: pngDims.width * zoom, height: pngDims.height * zoom }
                      : undefined
                  }
                />
              </div>
            )}

            {/* Legacy RGBA Canvas Preview (palettes, default tilemaps, etc.) */}
            {!pngUrl && preview?.kind === 'image' && !isTilemap && (
              <div style={{ overflow: 'auto', maxHeight: 500 }}>
                <canvas
                  ref={canvasRef}
                  className={`ws-pixel-canvas ${
                    transparentZero && selectedCategory !== 'palette'
                      ? 'ws-pixel-canvas--checker'
                      : ''
                  }`}
                  style={{
                    width: preview.width * zoom,
                    height: preview.height * zoom,
                  }}
                />
              </div>
            )}

            {/* Composite Tilemap Scene Renderer */}
            {isTilemap && romBytes && (
              <div style={{ marginBottom: '0.75rem' }}>
                <div
                  style={{
                    display: 'flex',
                    justifyContent: 'space-between',
                    alignItems: 'center',
                    flexWrap: 'wrap',
                    gap: '0.5rem',
                    marginBottom: '0.5rem',
                  }}
                >
                  <div style={{ fontWeight: 700, fontSize: '0.92rem' }}>
                    Composite Scene Renderer
                  </div>
                  <div style={{ display: 'flex', gap: '0.45rem', alignItems: 'center' }}>
                    {compDims && (
                      <span className="ws-badge ws-badge--info">
                        {compDims.width} × {compDims.height} px
                      </span>
                    )}
                    {compPngBytes && (
                      <button
                        type="button"
                        className="ws-btn ws-btn--primary ws-btn--sm"
                        onClick={() =>
                          downloadBytes(
                            compPngBytes,
                            `${selectedEntry.id}-composite.png`,
                            'image/png',
                          )
                        }
                      >
                        Download Composite PNG
                      </button>
                    )}
                  </div>
                </div>

                {tilesetEntries.length === 0 ? (
                  <div className="ws-muted" style={{ fontSize: '0.84rem' }}>
                    No mapped tilesets available in this asset map to composite with this tilemap.
                  </div>
                ) : (
                  <>
                    <div className="ws-inspector-bar" aria-label="Composite tilemap controls">
                      <label className="ws-inspector-field">
                        Tileset:
                        <select
                          className="ws-select"
                          aria-label="Composite Tileset"
                          value={compTilesetId}
                          onChange={(e) => setCompTilesetId(e.target.value)}
                        >
                          {tilesetEntries.map((t) => (
                            <option key={t.id} value={t.id}>
                              {t.id} ({formatHex(getEntryOffset(t))})
                            </option>
                          ))}
                        </select>
                      </label>

                      <label className="ws-inspector-field">
                        Palette:
                        <select
                          className="ws-select"
                          aria-label="Composite Palette"
                          value={compPaletteId}
                          onChange={(e) => setCompPaletteId(e.target.value)}
                        >
                          <option value="">Auto / Grayscale</option>
                          {paletteEntries.map((p) => {
                            const pKind = getPaletteKindLabel(p);
                            const cnt = getSubPaletteCount(p);
                            return (
                              <option key={p.id} value={p.id}>
                                {p.id} ({formatHex(getEntryOffset(p))} &middot; {pKind}
                                {cnt > 1 ? ` · ${cnt} pals` : ''})
                              </option>
                            );
                          })}
                        </select>
                      </label>

                      <label className="ws-inspector-field">
                        Width (tiles):
                        <input
                          type="number"
                          min={1}
                          max={128}
                          className="ws-input"
                          style={{ width: 64 }}
                          aria-label="Composite Width"
                          value={compWidthTiles}
                          onChange={(e) => setCompWidthTiles(e.target.value)}
                        />
                      </label>

                      <label className="ws-inspector-field">
                        Height (tiles):
                        <input
                          type="number"
                          min={1}
                          max={128}
                          className="ws-input"
                          style={{ width: 64 }}
                          placeholder="Auto"
                          aria-label="Composite Height"
                          value={compHeightTiles}
                          onChange={(e) => setCompHeightTiles(e.target.value)}
                        />
                      </label>

                      <label className="ws-inspector-field">
                        Pixel Format:
                        <select
                          className="ws-select"
                          aria-label="Composite Pixel Format"
                          value={compPixelFormat}
                          onChange={(e) =>
                            setCompPixelFormat(e.target.value as '' | PixelFormatOption)
                          }
                        >
                          {PIXEL_FORMAT_OPTIONS.map((opt) => (
                            <option key={opt.value || 'auto'} value={opt.value}>
                              {opt.label}
                            </option>
                          ))}
                        </select>
                      </label>

                      <label className="ws-inspector-field">
                        Tile Base:
                        <input
                          type="number"
                          min={0}
                          max={1024}
                          className="ws-input"
                          style={{ width: 64 }}
                          aria-label="Composite Tile Base"
                          value={compTileBase}
                          onChange={(e) =>
                            setCompTileBase(Math.max(0, Number.parseInt(e.target.value || '0', 10) || 0))
                          }
                        />
                      </label>

                      <label className="ws-inspector-field" style={{ cursor: 'pointer' }}>
                        <input
                          type="checkbox"
                          checked={compTransparentZero}
                          onChange={(e) => setCompTransparentZero(e.target.checked)}
                        />
                        Transparent 0
                      </label>

                      <label className="ws-inspector-field">
                        Zoom ({compZoom}×):
                        <input
                          type="range"
                          min={1}
                          max={6}
                          value={compZoom}
                          onChange={(e) => setCompZoom(Number(e.target.value))}
                        />
                      </label>
                    </div>

                    {compError && (
                      <div style={{ color: 'var(--ws-accent-rose)', fontSize: '0.84rem', marginBottom: '0.5rem' }}>
                        Composite error: {compError}
                      </div>
                    )}

                    {compPngUrl && (
                      <div style={{ overflow: 'auto', maxHeight: 500 }}>
                        <img
                          src={compPngUrl}
                          alt={`${selectedEntry.id} composite`}
                          className={`ws-pixel-canvas ${
                            compTransparentZero ? 'ws-pixel-canvas--checker' : ''
                          }`}
                          style={
                            compDims
                              ? { width: compDims.width * compZoom, height: compDims.height * compZoom }
                              : undefined
                          }
                        />
                      </div>
                    )}
                  </>
                )}
              </div>
            )}

            {preview?.kind === 'wav' && audioUrl && (
              <div>
                <audio controls src={audioUrl} style={{ width: '100%', marginBottom: '0.6rem' }} />
                <div className="ws-muted" style={{ fontSize: '0.82rem' }}>
                  Decoded WAV ({formatBytes(toUint8Array(preview.wav).length)}
                  {preview.sample_rate ? `, ${preview.sample_rate} Hz` : ''})
                </div>
              </div>
            )}

            {preview?.kind === 'text' && (
              <pre className="ws-hex-view" style={{ whiteSpace: 'pre-wrap' }}>
                {preview.text}
              </pre>
            )}

            {/* Structured Schema JSON Preview & Inline Editor */}
            {preview?.kind === 'json' && (
              <div style={{ marginTop: '0.35rem', marginBottom: '0.85rem' }}>
                <div
                  style={{
                    display: 'flex',
                    justifyContent: 'space-between',
                    alignItems: 'center',
                    flexWrap: 'wrap',
                    gap: '0.5rem',
                    marginBottom: '0.55rem',
                  }}
                >
                  <div
                    style={{
                      display: 'flex',
                      alignItems: 'center',
                      flexWrap: 'wrap',
                      gap: '0.45rem',
                    }}
                  >
                    <strong style={{ fontSize: '0.9rem' }}>Schema Preview</strong>
                    <span className="ws-badge ws-badge--info ws-mono">{preview.schema_id}</span>
                    {preview.format_id && (
                      <span className="ws-muted ws-mono" style={{ fontSize: '0.76rem' }}>
                        {preview.format_id}
                      </span>
                    )}
                  </div>
                  <div style={{ display: 'flex', gap: '0.4rem', flexWrap: 'wrap' }}>
                    <button
                      type="button"
                      className={`ws-btn ws-btn--sm ${isEditingJson ? 'ws-btn--primary' : ''}`}
                      onClick={() => setIsEditingJson((v) => !v)}
                    >
                      {isEditingJson ? 'Hide JSON Editor' : 'Edit JSON'}
                    </button>
                  </div>
                </div>

                {isEditingJson && (
                  <div
                    className="ws-kv-item"
                    style={{ marginBottom: '0.75rem', padding: '0.7rem 0.85rem' }}
                  >
                    <textarea
                      className="ws-input ws-mono"
                      aria-label="Edit schema JSON"
                      rows={12}
                      style={{
                        width: '100%',
                        resize: 'vertical',
                        fontSize: '0.8rem',
                        lineHeight: 1.45,
                        marginBottom: '0.45rem',
                      }}
                      value={modJsonDraft}
                      onChange={(e) => {
                        const nextVal = e.target.value;
                        modJsonDirtyRef.current = true;
                        wipJsonDraftsRef.current.set(selectedEntry.id, nextVal);
                        setModJsonDraft(nextVal);
                        setJsonEditStatus(null);
                      }}
                    />
                    <div
                      style={{
                        display: 'flex',
                        justifyContent: 'space-between',
                        alignItems: 'center',
                        flexWrap: 'wrap',
                        gap: '0.5rem',
                      }}
                    >
                      <div style={{ display: 'flex', gap: '0.45rem', alignItems: 'center', flexWrap: 'wrap' }}>
                        <button
                          type="button"
                          className="ws-btn ws-btn--emerald ws-btn--sm"
                          disabled={!wasm || modBusy}
                          onClick={() => void handleApplyJsonEdit()}
                        >
                          Apply JSON Edit
                        </button>
                        {wipJsonDraftsRef.current.has(selectedEntry.id) && (
                          <button
                            type="button"
                            className="ws-btn ws-btn--sm"
                            onClick={() => {
                              wipJsonDraftsRef.current.delete(selectedEntry.id);
                              modJsonDirtyRef.current = false;
                              setJsonEditStatus(null);
                              if (selectedQueuedJsonBase64 !== null) {
                                try {
                                  setModJsonDraft(base64ToText(selectedQueuedJsonBase64));
                                  return;
                                } catch {
                                  // Fall through
                                }
                              }
                              setModJsonDraft(schemaPreviewData?.prettyJson ?? preview.json);
                            }}
                          >
                            Revert Draft
                          </button>
                        )}
                      </div>
                      <span className="ws-muted" style={{ fontSize: '0.75rem' }}>
                        Validates bounds via formatkit-schema and queues in Mod Project.
                      </span>
                    </div>
                    {jsonEditStatus && (
                      <div
                        role={jsonEditStatus.ok ? 'status' : 'alert'}
                        style={{
                          marginTop: '0.5rem',
                          fontSize: '0.8rem',
                          color: jsonEditStatus.ok
                            ? 'var(--ws-accent-emerald)'
                            : 'var(--ws-accent-rose)',
                        }}
                      >
                        {jsonEditStatus.message}
                      </div>
                    )}
                  </div>
                )}

                {schemaPreviewData?.tablePreview && (
                  <div style={{ marginBottom: '0.7rem' }}>
                    <div
                      className="ws-muted"
                      style={{ fontSize: '0.78rem', marginBottom: '0.35rem' }}
                    >
                      {schemaPreviewData.tablePreview.kind === 'records'
                        ? `Table Preview${schemaPreviewData.tablePreview.sourceKey ? ` (${schemaPreviewData.tablePreview.sourceKey})` : ''}`
                        : `LUT Preview${schemaPreviewData.tablePreview.sourceKey ? ` (${schemaPreviewData.tablePreview.sourceKey})` : ''}`}{' '}
                      &middot;{' '}
                      {schemaPreviewData.tablePreview.totalCount > MAX_SCHEMA_TABLE_ROWS
                        ? `Showing first ${MAX_SCHEMA_TABLE_ROWS} of ${schemaPreviewData.tablePreview.totalCount.toLocaleString()} entries`
                        : `${schemaPreviewData.tablePreview.totalCount.toLocaleString()} ${schemaPreviewData.tablePreview.totalCount === 1 ? 'entry' : 'entries'}`}
                    </div>
                    <div className="ws-table-wrap" style={{ maxHeight: 320, overflow: 'auto' }}>
                      {schemaPreviewData.tablePreview.kind === 'records' ? (
                        <table className="ws-table ws-mono">
                          <thead>
                            <tr>
                              <th>#</th>
                              {schemaPreviewData.tablePreview.columns.map((col) => (
                                <th key={col}>{col}</th>
                              ))}
                            </tr>
                          </thead>
                          <tbody>
                            {schemaPreviewData.tablePreview.rows.map((row, idx) => (
                              <tr key={idx}>
                                <td>{idx}</td>
                                {schemaPreviewData.tablePreview!.columns.map((col) => (
                                  <td key={col}>{formatSchemaCell(row[col])}</td>
                                ))}
                              </tr>
                            ))}
                          </tbody>
                        </table>
                      ) : (
                        <table className="ws-table ws-mono">
                          <thead>
                            <tr>
                              <th>#</th>
                              <th>Value</th>
                            </tr>
                          </thead>
                          <tbody>
                            {schemaPreviewData.tablePreview.values.map((val, idx) => (
                              <tr key={idx}>
                                <td>{idx}</td>
                                <td>{formatSchemaCell(val)}</td>
                              </tr>
                            ))}
                          </tbody>
                        </table>
                      )}
                    </div>
                  </div>
                )}

                <pre
                  className="ws-hex-view"
                  style={{ whiteSpace: 'pre-wrap', maxHeight: 420, overflow: 'auto' }}
                >
                  {schemaPreviewData?.prettyJson ?? preview.json}
                </pre>
              </div>
            )}

            {/* Structured Pointer Table View */}
            {pointerTableData && pointerTableData.rows.length > 0 && (
              <div style={{ marginTop: '0.5rem', marginBottom: '0.75rem' }}>
                <div
                  style={{
                    display: 'flex',
                    justifyContent: 'space-between',
                    alignItems: 'center',
                    flexWrap: 'wrap',
                    gap: '0.5rem',
                    marginBottom: '0.45rem',
                  }}
                >
                  <div
                    style={{
                      display: 'flex',
                      alignItems: 'center',
                      flexWrap: 'wrap',
                      gap: '0.45rem',
                    }}
                  >
                    <div style={{ fontWeight: 700, fontSize: '0.88rem' }}>
                      Pointer Table View ({pointerTableData.rows.length} entries &middot;{' '}
                      {pointerTableData.pointerWidth * 8}-bit{' '}
                      {pointerTableData.littleEndian ? 'LE' : 'BE'}
                      {pointerTableData.stride > pointerTableData.pointerWidth
                        ? `, stride ${pointerTableData.stride}`
                        : ''}
                      {(pointerTableData.pointerWidth !== 4 ||
                        pointerTableData.resolvedMode !== 'far-seg-off' ||
                        pointerTableData.baseAdd !== 0) && (
                        <>
                          , base{' '}
                          <span className="ws-mono">
                            {formatSignedHex(pointerTableData.baseAdd)}
                          </span>
                        </>
                      )}
                      )
                    </div>
                    {pointerTableData.pointerWidth === 4 &&
                      pointerMode === 'auto' &&
                      pointerTableData.resolvedMode && (
                        <span className="ws-badge ws-badge--info">
                          Auto &rarr; {POINTER_MODE_LABELS[pointerTableData.resolvedMode]}
                        </span>
                      )}
                  </div>
                  <div style={{ display: 'flex', alignItems: 'center', gap: '0.45rem', flexWrap: 'wrap' }}>
                    {pointerTableData.pointerWidth === 4 && (
                      <label className="ws-inspector-field">
                        Pointer Mode:
                        <select
                          className="ws-select"
                          aria-label="Pointer Mode"
                          value={pointerMode}
                          onChange={(e) => setPointerMode(e.target.value as PointerMode)}
                        >
                          {POINTER_MODE_OPTIONS.map((opt) => (
                            <option key={opt.value} value={opt.value}>
                              {opt.label}
                            </option>
                          ))}
                        </select>
                      </label>
                    )}
                    {pointerTableData.rows.length > 256 && (
                      <button
                        type="button"
                        className="ws-btn ws-btn--sm"
                        onClick={() => setShowAllPointers((v) => !v)}
                      >
                        {showAllPointers
                          ? 'Show First 256'
                          : `Show All (${pointerTableData.rows.length})`}
                      </button>
                    )}
                  </div>
                </div>
                <div className="ws-table-wrap">
                  <table className="ws-table ws-mono">
                    <thead>
                      <tr>
                        <th>#</th>
                        <th>Table Offset</th>
                        <th>Raw Value</th>
                        <th>Resolved Target</th>
                      </tr>
                    </thead>
                    <tbody>
                      {(showAllPointers
                        ? pointerTableData.rows
                        : pointerTableData.rows.slice(0, 256)
                      ).map((row) => (
                        <tr key={row.index}>
                          <td>{row.index}</td>
                          <td>{formatHex(row.tableOffset)}</td>
                          <td>{row.rawHex}</td>
                          <td>
                            {row.targetOffset !== null ? (
                              <button
                                type="button"
                                className="ws-btn ws-btn--sm ws-mono"
                                style={{ padding: '0.1rem 0.45rem', fontSize: '0.75rem' }}
                                onClick={() => jumpToOffset(row.targetOffset!)}
                              >
                                {formatHex(row.targetOffset)}
                              </button>
                            ) : (
                              <span className="ws-muted" style={{ fontSize: '0.78rem' }}>
                                {row.targetNote ?? '—'}
                              </span>
                            )}
                          </td>
                        </tr>
                      ))}
                    </tbody>
                  </table>
                </div>
              </div>
            )}

            {preview?.kind === 'bytes' && !isPointerTable && !isTilemap && (
              <div>
                <div className="ws-muted" style={{ fontSize: '0.8rem', marginBottom: '0.4rem' }}>
                  {preview.decompressed ? 'Decompressed' : 'Decoded'} payload:{' '}
                  {formatBytes(toUint8Array(preview.data).length)}
                </div>
                <pre className="ws-hex-view">{formatHexDump(toUint8Array(preview.data), 2048)}</pre>
              </div>
            )}

            {/* Queue in Mod Studio Controls */}
            {romBytes && assetMapRaw && (
              <div
                className="ws-kv-item"
                style={{ marginTop: '0.85rem', padding: '0.75rem 0.9rem' }}
                aria-label="Queue asset edit in Mod Studio"
              >
                <div
                  style={{
                    display: 'flex',
                    justifyContent: 'space-between',
                    alignItems: 'center',
                    gap: '0.5rem',
                    flexWrap: 'wrap',
                    marginBottom: '0.55rem',
                  }}
                >
                  <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem', flexWrap: 'wrap' }}>
                    <strong style={{ fontSize: '0.88rem' }}>
                      {isTextAsset
                        ? 'Edit Text & Queue in Mod'
                        : isSchemaAsset
                          ? 'Replace Schema Asset (.bin) & Queue in Mod'
                          : isGraphicsAsset
                            ? 'Replace Graphics (.png) & Queue in Mod'
                            : 'Replace Asset (.bin) & Queue in Mod'}
                    </strong>
                    {modProject && (
                      <span className="ws-muted" style={{ fontSize: '0.76rem' }}>
                        Project: <span className="ws-mono">{modProject.name}</span>
                      </span>
                    )}
                  </div>
                  <div style={{ display: 'flex', gap: '0.4rem', flexWrap: 'wrap' }}>
                    {selectedQueuedEdit && (
                      <>
                        <button
                          type="button"
                          className="ws-btn ws-btn--sm"
                          onClick={() => setActiveTab('patcher')}
                        >
                          Open Mod Studio
                        </button>
                        <button
                          type="button"
                          className="ws-btn ws-btn--sm"
                          disabled={modBusy}
                          onClick={() => {
                            void removeModEdit(selectedEntry.id);
                            setModValidation(null);
                            setJsonEditStatus(null);
                          }}
                        >
                          Remove from Mod
                        </button>
                      </>
                    )}
                  </div>
                </div>

                {isTextAsset ? (() => {
                  const sjisEstBytes = estimateScriptSjisBytes(modTextDraft);
                  const utf8Bytes = new TextEncoder().encode(modTextDraft).byteLength;
                  const slotCap = getEntrySize(selectedEntry);
                  const overBudget = slotCap > 0 && sjisEstBytes > slotCap;
                  const hasWipDraft = wipTextDraftsRef.current.has(selectedEntry.id);
                  return (
                    <div>
                      <textarea
                        className="ws-input ws-mono"
                        aria-label="Edit text asset for mod"
                        rows={5}
                        style={{
                          width: '100%',
                          resize: 'vertical',
                          fontSize: '0.82rem',
                          lineHeight: 1.45,
                          marginBottom: '0.4rem',
                        }}
                        value={modTextDraft}
                        onChange={(e) => {
                          const nextVal = e.target.value;
                          modTextDirtyRef.current = true;
                          wipTextDraftsRef.current.set(selectedEntry.id, nextVal);
                          setModTextDraft(nextVal);
                          setModValidation(null);
                        }}
                      />
                      <div
                        style={{
                          display: 'flex',
                          justifyContent: 'space-between',
                          alignItems: 'center',
                          flexWrap: 'wrap',
                          gap: '0.5rem',
                          marginBottom: '0.45rem',
                          fontSize: '0.76rem',
                        }}
                      >
                        <span
                          className="ws-mono"
                          style={{
                            color: overBudget
                              ? 'var(--ws-accent-rose)'
                              : 'var(--ws-accent-emerald)',
                          }}
                        >
                          ~{sjisEstBytes} B Shift-JIS ({utf8Bytes} B UTF-8)
                          {slotCap > 0 ? ` / ${slotCap} B slot` : ''}
                          {overBudget ? ' — over slot capacity' : ''}
                        </span>
                        {hasWipDraft && (
                          <div style={{ display: 'flex', alignItems: 'center', gap: '0.4rem' }}>
                            <span className="ws-badge ws-badge--warn">Unsaved WIP Draft</span>
                            <button
                              type="button"
                              className="ws-btn ws-btn--sm"
                              onClick={() => {
                                wipTextDraftsRef.current.delete(selectedEntry.id);
                                modTextDirtyRef.current = false;
                                setModValidation(null);
                                if (selectedQueuedTextBase64 !== null) {
                                  try {
                                    setModTextDraft(base64ToText(selectedQueuedTextBase64));
                                    return;
                                  } catch {
                                    // Fall through
                                  }
                                }
                                setModTextDraft(previewText ?? '');
                              }}
                            >
                              Revert Draft
                            </button>
                          </div>
                        )}
                      </div>
                      <div style={{ display: 'flex', gap: '0.5rem', alignItems: 'center', flexWrap: 'wrap' }}>
                        <button
                          type="button"
                          className="ws-btn ws-btn--emerald ws-btn--sm"
                          disabled={!wasm || modBusy}
                          onClick={() => void handleTestAndQueueText()}
                        >
                          {selectedQueuedEdit ? 'Update Queued Text' : 'Test & Queue in Mod'}
                        </button>
                        <span className="ws-muted" style={{ fontSize: '0.76rem' }}>
                          Re-encodes via swankit-wasm ({getEntryKind(selectedEntry)}) and persists in IndexedDB.
                        </span>
                      </div>
                    </div>
                  );
                })() : (
                  <div style={{ display: 'flex', gap: '0.5rem', alignItems: 'center', flexWrap: 'wrap' }}>
                    {isGraphicsAsset && (
                      <>
                        <input
                          ref={modPngInputRef}
                          type="file"
                          accept=".png,image/png"
                          aria-label="Upload replacement PNG for mod"
                          style={{ display: 'none' }}
                          onChange={(e) => {
                            const f = e.target.files?.[0];
                            if (f) void handleStageModFile(f, 'png');
                            e.target.value = '';
                          }}
                        />
                        <button
                          type="button"
                          className="ws-btn ws-btn--sm"
                          disabled={!wasm || modBusy}
                          onClick={() => modPngInputRef.current?.click()}
                        >
                          {modStagedFile?.kind === 'png'
                            ? `PNG: ${modStagedFile.name} (${formatBytes(modStagedFile.bytes.length)})`
                            : 'Choose Modified .png'}
                        </button>
                      </>
                    )}

                    <input
                      ref={modBinInputRef}
                      type="file"
                      accept=".bin,application/octet-stream,*"
                      aria-label="Upload replacement binary for mod"
                      style={{ display: 'none' }}
                      onChange={(e) => {
                        const f = e.target.files?.[0];
                        if (f) void handleStageModFile(f, 'bytes');
                        e.target.value = '';
                      }}
                    />
                    <button
                      type="button"
                      className="ws-btn ws-btn--sm"
                      disabled={!wasm || modBusy}
                      onClick={() => modBinInputRef.current?.click()}
                    >
                      {modStagedFile?.kind === 'bytes'
                        ? `BIN: ${modStagedFile.name} (${formatBytes(modStagedFile.bytes.length)})`
                        : isGraphicsAsset
                          ? isCompressedAsset
                            ? 'Or Choose Decompressed .bin'
                            : 'Or Choose Raw .bin'
                          : isCompressedAsset
                            ? 'Choose Decompressed .bin'
                            : 'Choose Replacement .bin'}
                    </button>

                    <button
                      type="button"
                      className="ws-btn ws-btn--emerald ws-btn--sm"
                      disabled={!wasm || !modStagedFile || !modValidation?.ok || modBusy}
                      onClick={() => void handleQueueStagedFile()}
                    >
                      {selectedQueuedEdit ? 'Update in Mod' : 'Queue in Mod'}
                    </button>

                    {selectedQueuedEdit && !modStagedFile && (
                      <span className="ws-muted ws-mono" style={{ fontSize: '0.76rem' }}>
                        Saved: {selectedQueuedEdit.label ?? selectedQueuedEdit.kind} (
                        {formatBytes(getPayloadByteLength(selectedQueuedEdit.payloadBase64))})
                      </span>
                    )}
                  </div>
                )}

                {modValidation && (
                  <div
                    role={modValidation.ok ? 'status' : 'alert'}
                    style={{
                      marginTop: '0.5rem',
                      fontSize: '0.8rem',
                      color: modValidation.ok ? 'var(--ws-accent-emerald)' : 'var(--ws-accent-rose)',
                    }}
                  >
                    {modValidation.message}
                  </div>
                )}
              </div>
            )}

            {/* Collapsible Hex + ASCII Inspector */}
            {rawSlice && (
              <details
                className="ws-details"
                open={
                  isPointerTable ||
                  selectedCategory === 'table' ||
                  selectedCategory === 'other' ||
                  (!pngUrl && !preview && !isTilemap)
                }
              >
                <summary>
                  Hex + ASCII Inspector ({formatBytes(rawSlice.length)} raw slice @{' '}
                  {formatHex(getEntryOffset(selectedEntry))})
                </summary>
                <div
                  style={{
                    display: 'flex',
                    gap: '0.4rem',
                    alignItems: 'center',
                    marginTop: '0.55rem',
                    marginBottom: '0.45rem',
                    flexWrap: 'wrap',
                  }}
                >
                  <span className="ws-muted" style={{ fontSize: '0.78rem' }}>
                    Display limit:
                  </span>
                  {[512, 1024, 2048].map((lim) => (
                    <button
                      key={lim}
                      type="button"
                      className={`ws-btn ws-btn--sm ${hexLimit === lim ? 'ws-btn--primary' : ''}`}
                      onClick={() => setHexLimit(lim)}
                    >
                      {formatBytes(lim)}
                    </button>
                  ))}
                </div>
                <pre className="ws-hex-view">{formatHexDump(rawSlice, hexLimit)}</pre>
              </details>
            )}
          </>
        )}
      </div>
    </div>
  );
}
