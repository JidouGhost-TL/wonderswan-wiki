/**
 * Zero-dependency, spec-compliant BPS (Beat Patch System v1) encoder and decoder.
 *
 * Implements:
 * - "BPS1" magic header
 * - Bijective variable-length integer (VLQ) encoding/decoding
 * - All 4 BPS actions on decode: SourceRead (0), TargetRead (1), SourceCopy (2), TargetCopy (3)
 * - Compact SourceRead / TargetRead encoding on build
 * - Full IEEE 802.3 CRC32 verification for source, target, and patch streams
 */

const BPS_MAGIC = [0x42, 0x50, 0x53, 0x31] as const; // "BPS1"
const MAX_BPS_TARGET_SIZE = 64 * 1024 * 1024; // 64 MiB safety cap
const MAX_BPS_VARINT_BYTES = 8; // keeps decoded VLQ values within JS safe integer range

const ACTION_SOURCE_READ = 0;
const ACTION_TARGET_READ = 1;
const ACTION_SOURCE_COPY = 2;
const ACTION_TARGET_COPY = 3;

const CRC32_TABLE = (() => {
  const table = new Uint32Array(256);
  for (let i = 0; i < 256; i++) {
    let c = i;
    for (let k = 0; k < 8; k++) {
      c = (c & 1) !== 0 ? 0xedb88320 ^ (c >>> 1) : c >>> 1;
    }
    table[i] = c >>> 0;
  }
  return table;
})();

/**
 * Computes standard IEEE 802.3 CRC32 over `data` (unsigned 32-bit integer).
 */
export function crc32(data: Uint8Array, start = 0, end = data.length): number {
  let c = 0xffffffff;
  for (let i = start; i < end; i++) {
    c = CRC32_TABLE[(c ^ data[i]) & 0xff] ^ (c >>> 8);
  }
  return (c ^ 0xffffffff) >>> 0;
}

/**
 * Returns true if `bytes` begins with the 4-byte `"BPS1"` magic signature.
 */
export function isBpsPatch(bytes: Uint8Array): boolean {
  return (
    bytes.length >= 4 &&
    bytes[0] === BPS_MAGIC[0] &&
    bytes[1] === BPS_MAGIC[1] &&
    bytes[2] === BPS_MAGIC[2] &&
    bytes[3] === BPS_MAGIC[3]
  );
}

function formatCrcHex(val: number): string {
  return `0x${(val >>> 0).toString(16).padStart(8, '0')}`;
}

function writeVarInt(out: number[], value: number): void {
  if (!Number.isInteger(value) || value < 0) {
    throw new Error(`Invalid BPS variable-length integer: ${value}`);
  }
  let n = value;
  for (;;) {
    const x = n & 0x7f;
    n = Math.floor(n / 128);
    if (n === 0) {
      out.push(0x80 | x);
      return;
    }
    out.push(x);
    n -= 1;
  }
}

function writeU32LE(buf: Uint8Array, offset: number, value: number): void {
  const v = value >>> 0;
  buf[offset] = v & 0xff;
  buf[offset + 1] = (v >>> 8) & 0xff;
  buf[offset + 2] = (v >>> 16) & 0xff;
  buf[offset + 3] = (v >>> 24) & 0xff;
}

function readU32LE(buf: Uint8Array, offset: number): number {
  return (
    (buf[offset] |
      (buf[offset + 1] << 8) |
      (buf[offset + 2] << 16) |
      (buf[offset + 3] << 24)) >>>
    0
  );
}

/**
 * Builds a spec-compliant `.bps` patch transforming `source` into `target`.
 *
 * Emits `SourceRead` for matching spans and `TargetRead` for differing spans,
 * followed by the 12-byte little-endian CRC32 footer (`source`, `target`, `patch`).
 */
export function buildBps(source: Uint8Array, target: Uint8Array): Uint8Array {
  const chunks: number[] = [...BPS_MAGIC];
  writeVarInt(chunks, source.length);
  writeVarInt(chunks, target.length);
  writeVarInt(chunks, 0); // empty metadata

  const targetLen = target.length;
  const sourceLen = source.length;
  let pos = 0;

  while (pos < targetLen) {
    if (pos < sourceLen && source[pos] === target[pos]) {
      const start = pos;
      pos++;
      while (pos < targetLen && pos < sourceLen && source[pos] === target[pos]) {
        pos++;
      }
      const runLen = pos - start;
      writeVarInt(chunks, (runLen - 1) * 4 + ACTION_SOURCE_READ);
    } else {
      const start = pos;
      pos++;
      while (pos < targetLen && !(pos < sourceLen && source[pos] === target[pos])) {
        pos++;
      }
      const runLen = pos - start;
      writeVarInt(chunks, (runLen - 1) * 4 + ACTION_TARGET_READ);
      for (let i = start; i < pos; i++) {
        chunks.push(target[i]);
      }
    }
  }

  const totalLen = chunks.length + 12;
  const out = new Uint8Array(totalLen);
  out.set(chunks, 0);

  const footerOff = chunks.length;
  writeU32LE(out, footerOff, crc32(source));
  writeU32LE(out, footerOff + 4, crc32(target));
  const patchCrc = crc32(out, 0, totalLen - 4);
  writeU32LE(out, footerOff + 8, patchCrc);

  return out;
}

/**
 * Applies a `.bps` patch to `source`, verifying patch, source, and target CRC32 checksums.
 */
export function applyBps(source: Uint8Array, patch: Uint8Array): Uint8Array {
  if (patch.length < 16 || !isBpsPatch(patch)) {
    throw new Error('Invalid BPS patch: missing "BPS1" header.');
  }

  const footerOff = patch.length - 12;
  const expectedSourceCrc = readU32LE(patch, footerOff);
  const expectedTargetCrc = readU32LE(patch, footerOff + 4);
  const expectedPatchCrc = readU32LE(patch, footerOff + 8);

  const actualPatchCrc = crc32(patch, 0, patch.length - 4);
  if (actualPatchCrc !== expectedPatchCrc) {
    throw new Error(
      `BPS patch CRC32 mismatch (expected ${formatCrcHex(expectedPatchCrc)}, got ${formatCrcHex(actualPatchCrc)}). The patch file may be corrupted.`,
    );
  }

  let cursor = 4;
  const readVarInt = (): number => {
    let data = 0;
    let shift = 1;
    for (let bytesRead = 0; ; bytesRead++) {
      if (bytesRead >= MAX_BPS_VARINT_BYTES) {
        throw new Error('Invalid BPS patch: variable-length integer overflow (exceeds 8 bytes).');
      }
      if (cursor >= footerOff) {
        throw new Error('Unexpected end of BPS patch while decoding variable-length integer.');
      }
      const x = patch[cursor++];
      data += (x & 0x7f) * shift;
      if (!Number.isSafeInteger(data)) {
        throw new Error('Invalid BPS patch: variable-length integer exceeds safe integer range.');
      }
      if ((x & 0x80) !== 0) {
        return data;
      }
      shift *= 128;
      data += shift;
      if (!Number.isSafeInteger(data) || !Number.isSafeInteger(shift)) {
        throw new Error('Invalid BPS patch: variable-length integer exceeds safe integer range.');
      }
    }
  };

  const sourceSize = readVarInt();
  const targetSize = readVarInt();
  const metadataSize = readVarInt();

  if (cursor + metadataSize > footerOff) {
    throw new Error('Invalid BPS patch: metadata extends past patch body.');
  }
  cursor += metadataSize;

  if (source.length !== sourceSize) {
    throw new Error(
      `BPS source ROM size mismatch (patch expects ${sourceSize.toLocaleString()} bytes, loaded ROM is ${source.length.toLocaleString()} bytes).`,
    );
  }

  const actualSourceCrc = crc32(source);
  if (actualSourceCrc !== expectedSourceCrc) {
    throw new Error(
      `BPS source ROM CRC32 mismatch (patch expects ${formatCrcHex(expectedSourceCrc)}, loaded ROM is ${formatCrcHex(actualSourceCrc)}). Verify you loaded the matching base ROM.`,
    );
  }

  if (targetSize > MAX_BPS_TARGET_SIZE) {
    throw new Error(
      `BPS target ROM size (${targetSize.toLocaleString()} bytes) exceeds maximum supported size (${MAX_BPS_TARGET_SIZE.toLocaleString()} bytes).`,
    );
  }

  const target = new Uint8Array(targetSize);
  let outputOffset = 0;
  let sourceRelativeOffset = 0;
  let targetRelativeOffset = 0;

  while (cursor < footerOff) {
    const data = readVarInt();
    const command = data & 3;
    const length = Math.floor(data / 4) + 1;

    if (outputOffset + length > targetSize) {
      throw new Error('Invalid BPS patch: action writes past target ROM size.');
    }

    switch (command) {
      case ACTION_SOURCE_READ: {
        if (outputOffset + length > source.length) {
          throw new Error('Invalid BPS patch: SourceRead exceeds source ROM size.');
        }
        target.set(source.subarray(outputOffset, outputOffset + length), outputOffset);
        outputOffset += length;
        break;
      }
      case ACTION_TARGET_READ: {
        if (cursor + length > footerOff) {
          throw new Error('Invalid BPS patch: TargetRead exceeds patch body.');
        }
        target.set(patch.subarray(cursor, cursor + length), outputOffset);
        cursor += length;
        outputOffset += length;
        break;
      }
      case ACTION_SOURCE_COPY: {
        const rel = readVarInt();
        const delta = (rel & 1) !== 0 ? -Math.floor(rel / 2) : Math.floor(rel / 2);
        sourceRelativeOffset += delta;
        if (sourceRelativeOffset < 0 || sourceRelativeOffset + length > source.length) {
          throw new Error('Invalid BPS patch: SourceCopy out of bounds.');
        }
        target.set(
          source.subarray(sourceRelativeOffset, sourceRelativeOffset + length),
          outputOffset,
        );
        sourceRelativeOffset += length;
        outputOffset += length;
        break;
      }
      case ACTION_TARGET_COPY: {
        const rel = readVarInt();
        const delta = (rel & 1) !== 0 ? -Math.floor(rel / 2) : Math.floor(rel / 2);
        targetRelativeOffset += delta;
        if (targetRelativeOffset < 0 || targetRelativeOffset >= outputOffset) {
          throw new Error('Invalid BPS patch: TargetCopy out of bounds.');
        }
        // Byte-by-byte copy preserves overlapping RLE semantics required by BPS
        for (let i = 0; i < length; i++) {
          target[outputOffset++] = target[targetRelativeOffset++];
        }
        break;
      }
      default:
        throw new Error(`Unknown BPS action command: ${command}`);
    }
  }

  if (outputOffset !== targetSize) {
    throw new Error(
      `Invalid BPS patch: wrote ${outputOffset.toLocaleString()} bytes, expected ${targetSize.toLocaleString()}.`,
    );
  }

  const actualTargetCrc = crc32(target);
  if (actualTargetCrc !== expectedTargetCrc) {
    throw new Error(
      `BPS target ROM CRC32 mismatch (expected ${formatCrcHex(expectedTargetCrc)}, got ${formatCrcHex(actualTargetCrc)}).`,
    );
  }

  return target;
}
