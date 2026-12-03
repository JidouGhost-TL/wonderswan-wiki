/**
 * Pure TypeScript IPS patch builder and WonderSwan ROM checksum helper.
 *
 * Used by the Multi-Asset Mod Studio to chain multiple asset replacements
 * into a single clean combined `.ips` patch and repair the 16-bit WonderSwan
 * footer checksum so the patched ROM boots on real hardware and emulators.
 */

const IPS_HEADER = new Uint8Array([0x50, 0x41, 0x54, 0x43, 0x48]); // "PATCH"
const IPS_EOF = new Uint8Array([0x45, 0x4f, 0x46]); // "EOF"
const IPS_EOF_OFFSET = 0x454f46; // 4542278 — forbidden as a record offset in IPS
const MAX_HUNK_SIZE = 0xffff;
const MAX_IPS_OFFSET = 0xffffff;
const MERGE_GAP_THRESHOLD = 5; // Merging gaps <= 5 bytes saves the 5-byte record header

interface DiffSpan {
  start: number;
  end: number; // exclusive
}

/**
 * Counts the number of byte positions that differ between two ROM buffers.
 */
export function countDiffBytes(originalRom: Uint8Array, patchedRom: Uint8Array): number {
  const maxLen = Math.max(originalRom.length, patchedRom.length);
  let diff = 0;
  for (let i = 0; i < maxLen; i++) {
    const a = i < originalRom.length ? originalRom[i] : -1;
    const b = i < patchedRom.length ? patchedRom[i] : -1;
    if (a !== b) diff++;
  }
  return diff;
}

/**
 * Builds a standard IPS patch transforming `originalRom` into `patchedRom`.
 *
 * - Emits `"PATCH"` header, 24-bit BE offset / 16-bit BE length hunks, and `"EOF"` trailer.
 * - Coalesces small gaps (<= 5 bytes) between diff regions for compact output.
 * - Splits hunks larger than 0xFFFF bytes and avoids the `0x454F46` ("EOF") sentinel offset.
 */
export function buildIpsPatch(originalRom: Uint8Array, patchedRom: Uint8Array): Uint8Array {
  if (patchedRom.length > MAX_IPS_OFFSET + 1) {
    throw new Error(
      `ROM size (${patchedRom.length} bytes) exceeds 24-bit IPS addressing limit (16 MiB).`,
    );
  }

  // 1. Collect raw differing spans
  const rawSpans: DiffSpan[] = [];
  const len = patchedRom.length;
  let i = 0;
  while (i < len) {
    const origByte = i < originalRom.length ? originalRom[i] : -1;
    if (patchedRom[i] !== origByte) {
      const start = i;
      i++;
      while (i < len) {
        const ob = i < originalRom.length ? originalRom[i] : -1;
        if (patchedRom[i] === ob) break;
        i++;
      }
      rawSpans.push({ start, end: i });
    } else {
      i++;
    }
  }

  // 2. Merge spans separated by small gaps (<= 5 bytes)
  const merged: DiffSpan[] = [];
  for (const span of rawSpans) {
    const prev = merged[merged.length - 1];
    if (prev && span.start - prev.end <= MERGE_GAP_THRESHOLD) {
      prev.end = span.end;
    } else {
      merged.push({ start: span.start, end: span.end });
    }
  }

  // 3. Split into <= 0xFFFF hunks and guard against the 0x454F46 ("EOF") offset sentinel
  const records: Array<{ offset: number; length: number }> = [];
  for (const span of merged) {
    let cursor = span.start;
    while (cursor < span.end) {
      if (cursor === IPS_EOF_OFFSET) {
        cursor -= 1;
      }
      let chunkLen = Math.min(MAX_HUNK_SIZE, span.end - cursor);
      // If the next chunk would start exactly at IPS_EOF_OFFSET, shorten this chunk by 1
      // so the next chunk starts at IPS_EOF_OFFSET - 1 instead.
      if (cursor + chunkLen < span.end && cursor + chunkLen === IPS_EOF_OFFSET && chunkLen > 1) {
        chunkLen -= 1;
      }
      records.push({ offset: cursor, length: chunkLen });
      cursor += chunkLen;
    }
  }

  // 4. Serialize PATCH + records + EOF
  let totalSize = IPS_HEADER.length + IPS_EOF.length;
  for (const rec of records) {
    totalSize += 5 + rec.length;
  }

  const out = new Uint8Array(totalSize);
  let pos = 0;
  out.set(IPS_HEADER, pos);
  pos += IPS_HEADER.length;

  for (const rec of records) {
    out[pos++] = (rec.offset >>> 16) & 0xff;
    out[pos++] = (rec.offset >>> 8) & 0xff;
    out[pos++] = rec.offset & 0xff;
    out[pos++] = (rec.length >>> 8) & 0xff;
    out[pos++] = rec.length & 0xff;
    out.set(patchedRom.subarray(rec.offset, rec.offset + rec.length), pos);
    pos += rec.length;
  }

  out.set(IPS_EOF, pos);
  return out;
}

/**
 * Recomputes the WonderSwan 16-bit footer checksum (sum of all bytes
 * `0..rom.length - 2` mod `0x10000`, stored little-endian at the final 2 bytes).
 */
export function recomputeWonderSwanChecksum(rom: Uint8Array): {
  rom: Uint8Array;
  oldChecksum: number;
  newChecksum: number;
} {
  const copy = new Uint8Array(rom.byteLength);
  copy.set(rom);
  if (copy.length < 2) {
    return { rom: copy, oldChecksum: 0, newChecksum: 0 };
  }

  const lastIdx = copy.length - 2;
  const oldChecksum = (copy[lastIdx] | (copy[lastIdx + 1] << 8)) & 0xffff;

  let sum = 0;
  for (let i = 0; i < lastIdx; i++) {
    sum = (sum + copy[i]) & 0xffff;
  }

  copy[lastIdx] = sum & 0xff;
  copy[lastIdx + 1] = (sum >>> 8) & 0xff;

  return {
    rom: copy,
    oldChecksum,
    newChecksum: sum,
  };
}
