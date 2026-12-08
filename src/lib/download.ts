/**
 * Client-side file download helpers (binary, PNG from canvas, WAV, ZIP via fflate).
 */
import { zipSync } from 'fflate';

export function downloadBlob(blob: Blob, filename: string): void {
  const url = URL.createObjectURL(blob);
  const a = document.createElement('a');
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  document.body.removeChild(a);
  setTimeout(() => URL.revokeObjectURL(url), 1000);
}

export function downloadBytes(
  bytes: Uint8Array,
  filename: string,
  mime = 'application/octet-stream',
): void {
  const copy = new Uint8Array(bytes.byteLength);
  copy.set(bytes);
  downloadBlob(new Blob([copy], { type: mime }), filename);
}

export function downloadText(
  text: string,
  filename: string,
  mime = 'text/plain;charset=utf-8',
): void {
  downloadBlob(new Blob([text], { type: mime }), filename);
}

export async function downloadCanvasPng(
  canvas: HTMLCanvasElement,
  filename: string,
): Promise<void> {
  const blob = await new Promise<Blob | null>((resolve) =>
    canvas.toBlob((b) => resolve(b), 'image/png'),
  );
  if (blob) {
    downloadBlob(blob, filename);
  }
}

export function downloadZip(
  files: Record<string, Uint8Array>,
  filename: string,
): void {
  const zipped = zipSync(files, { level: 6 });
  downloadBytes(zipped, filename, 'application/zip');
}

export function formatHex(value: number, width = 6): string {
  return `0x${value.toString(16).toUpperCase().padStart(width, '0')}`;
}

export function formatBytes(bytes: number): string {
  if (bytes < 1024) return `${bytes} B`;
  if (bytes < 1024 * 1024) return `${(bytes / 1024).toFixed(1)} KiB`;
  return `${(bytes / (1024 * 1024)).toFixed(2)} MiB`;
}

export function formatHexDump(bytes: Uint8Array, maxBytes = 4096): string {
  const len = Math.min(bytes.length, maxBytes);
  const lines: string[] = [];
  for (let off = 0; off < len; off += 16) {
    const hexParts: string[] = [];
    let ascii = '';
    for (let i = 0; i < 16; i++) {
      if (off + i < len) {
        const b = bytes[off + i];
        hexParts.push(b.toString(16).toUpperCase().padStart(2, '0'));
        ascii += b >= 0x20 && b <= 0x7e ? String.fromCharCode(b) : '.';
      } else {
        hexParts.push('  ');
        ascii += ' ';
      }
    }
    lines.push(
      `${off.toString(16).toUpperCase().padStart(6, '0')}  ${hexParts.slice(0, 8).join(' ')}  ${hexParts.slice(8).join(' ')}  |${ascii}|`,
    );
  }
  if (bytes.length > maxBytes) {
    lines.push(`... (${bytes.length - maxBytes} more bytes truncated; download raw for full binary)`);
  }
  return lines.join('\n');
}
