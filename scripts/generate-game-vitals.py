#!/usr/bin/env python3
"""
Deterministic 204-Title "Game Vitals · Day 1 Translation Sheet" generator.

Reads WonderSwan Wiki static datasets (rom-index.json, asset-maps/*.json,
rom-maps/*.json) plus optional local research inputs (--ghidra-summary,
--corpus-dir) and emits src/data/gameVitals.json.

Zero personal paths are hardcoded; pass optional CLI flags when running
against a local ROM corpus or Ghidra cartography run.
"""

from __future__ import annotations

import argparse
import glob
import json
import os
import re
from pathlib import Path
from typing import Any

# Authentic, live-verified Day-1 probe notes for the 17 WonderSwan fan-translation
# starter guides (sourced from src/data/translationGuides.ts and live Mesen2 runs).
LIVE_PROBES: dict[str, dict[str, Any]] = {
    "cardcaptor-sakura-sakura-to-fushigi-na-clow-card": {
        "encoding": "Custom prefix-bank charmap (2-byte kana/kanji); VWF ASM kit adds 1-byte ASCII",
        "lineWidth": "11 full-width chars/line (28 chars/line with VWF kit)",
        "quirks": "Sub-tile proportional VWF hook (3-8 px, 59 1bpp glyphs) gives 2.55x line density without pointer shifts.",
        "hasHalfWidthKit": True,
    },
    "uchuu-senkan-yamato": {
        "encoding": "Strict 2-byte full-width Shift-JIS (1bpp); HWF ASM kit adds 6x11 1-byte ASCII",
        "lineWidth": "10-12 full-width chars/line (2x line x 2x byte = 4x capacity with HWF kit)",
        "quirks": "Unpatched renderer rejects 1-byte ASCII; some RLE77 UI sheets are 2bpp-planar despite 4bpp map tags.",
        "hasHalfWidthKit": True,
    },
    "tokyo-majin-gakuen-fuju-houroku": {
        "encoding": "Full-width Shift-JIS VN script; HWF ASM kit adds opcode-safe 8x16 1-byte ASCII",
        "lineWidth": "8 full-width chars/line (16 chars/line, 4x capacity with HWF kit)",
        "quirks": "Vertical ROM (pass --upright). Script uses inline control opcodes; HWF hook preserves all opcodes.",
        "hasHalfWidthKit": True,
    },
    "hunter-x-hunter-sorezore-no-ketsui": {
        "encoding": "Custom charmap (word-dialog-1); HWF ASM kit adds 8x16 4bpp-planar GDMA half-width",
        "lineWidth": "12 full-width chars/line (24 chars/line, 2.0x with HWF kit)",
        "quirks": "Graphics use ws-lz-rle-7f compression; HWF hook streams 8x16 glyphs via Color GDMA.",
        "hasHalfWidthKit": True,
    },
    "chou-aniki-otoko-no-tamafuda": {
        "encoding": "Strict 2-byte full-width Shift-JIS (script-sjis); HWF ASM kit adds 8x16 1-byte ASCII",
        "lineWidth": "13 full-width chars/line (26 chars/line, 4x capacity with HWF kit)",
        "quirks": "Unpatched 1-byte ASCII renders as garbage tiles; engine natively supports variable tile-width.",
        "hasHalfWidthKit": True,
    },
    "fishing-freaks-bass-rise-for-wonderswan": {
        "encoding": "Native 12x12 1-byte ASCII (0x20-0x7E) + Shift-JIS",
        "lineWidth": "7 chars/line (dialog), 10 chars/line (lure manual & descriptions)",
        "quirks": "Vertical ROM (pass --upright). 57 ws-lzss-11-5-direct gfx assets; auto-wraps at 7 chars with \\r newlines.",
        "hasHalfWidthKit": False,
    },
    "rainbow-islands-puttys-party": {
        "encoding": "Subset 83-entry Shift-JIS glyph table (only 3 native Latin glyphs: D, H, O)",
        "lineWidth": "10-14 chars/line (8x8 tiles)",
        "quirks": "Vertical ROM (pass --upright). Requires 55-glyph 8x8 Latin font patch; Mono all-zero palette needs grayscale fallback.",
        "hasHalfWidthKit": False,
    },
    "final-fantasy-iv": {
        "encoding": "Native uppercase 1-byte ASCII safe subset + Shift-JIS",
        "lineWidth": "16-24 chars/line (menus ~8-10 chars)",
        "quirks": "Avoid '@' punctuation (corrupts subsequent text). Title logo is ws-lz-u8-zero 4bpp-packed.",
        "hasHalfWidthKit": False,
    },
    "one-piece-treasure-wars": {
        "encoding": "Full-width Shift-JIS / script-sjis (313 strings verified)",
        "lineWidth": "12-16 full-width chars/line",
        "quirks": "Uncompressed 4bpp-planar UI banners duplicated across 18 sheets (9 unique graphics).",
        "hasHalfWidthKit": False,
    },
    "o-chan-no-oekaki-logic": {
        "encoding": "Full-width Shift-JIS (100% tutorial, story, names, puzzle titles)",
        "lineWidth": "19 cols x 3 lines (tutorial), 21 cols x 2 lines (story), 16 B fixed names",
        "quirks": "Raw uncompressed 2bpp-planar Mono graphics; strictly in-place full-width Shift-JIS is 100% safe.",
        "hasHalfWidthKit": False,
    },
    "bakusou-dekotora-densetsu-for-wonderswan": {
        "encoding": "Full-width Shift-JIS (menus, story, parts list)",
        "lineWidth": "10 chars/line (submenu limit), 12-16 chars/line (story)",
        "quirks": "Raw uncompressed 2bpp-planar Mono graphics; keep submenu labels within 10-char fixed slots.",
        "hasHalfWidthKit": False,
    },
    "digital-monster-d-project": {
        "encoding": "Shift-JIS (dialogue, status screens, 68 item names/descriptions)",
        "lineWidth": "12-18 chars/line (menus 8-12 chars)",
        "quirks": "4bpp-packed ws-lz-u8-zero compressed title layers; main menu strings sit in Bank 0x32.",
        "hasHalfWidthKit": False,
    },
    "star-hearts-hoshi-to-daichi-no-shisha": {
        "encoding": "Strict 2-byte full-width Shift-JIS (CP932) only — upper/lower/digits supported",
        "lineWidth": "12-16 full-width chars/line (auto-centers title text)",
        "quirks": "1-byte ASCII (0x20-0x7E) crashes/blacks out text renderer! Graphics use ws-lzss-token-be 4bpp-packed.",
        "hasHalfWidthKit": False,
    },
    "inuyasha-kagome-no-yume-nikki": {
        "encoding": "Custom charmap (inuyasha-12x12)",
        "lineWidth": "12-16 chars/line",
        "quirks": "Hero logo and UI use ws-lzs2 compression over 4bpp-planar tiles; charmap maps cleanly in-place.",
        "hasHalfWidthKit": False,
    },
    "kidou-senshi-gundam-vol-3-a-baoa-qu": {
        "encoding": "Full-width uppercase Shift-JIS + dictionary-compressed script",
        "lineWidth": "13 chars/line x 3 lines (dialogue box)",
        "quirks": "Font only contains uppercase full-width A-Z, 0-9, and basic punctuation; raw 4bpp-planar graphics.",
        "hasHalfWidthKit": False,
    },
    "wizardry-scenario-1-proving-grounds-of-the-mad-overlord": {
        "encoding": "Shift-JIS (menus, dungeon text, tavern/temple UI)",
        "lineWidth": "14-20 chars/line",
        "quirks": "Raw 4bpp-packed tiles; several UI kanji labels are tile graphics rather than string tables.",
        "hasHalfWidthKit": False,
    },
    "senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori": {
        "encoding": "Native 8x12 half-width 1-byte ASCII (6px advance) + Shift-JIS",
        "lineWidth": "18-24 half-width chars/line",
        "quirks": "Native 6px ASCII renders cleanly with zero clipping; key UI banners use ws-planar-rle compression.",
        "hasHalfWidthKit": False,
    },
}

AUDIO_CODEC_RE = re.compile(r"(dpcm|pcm)", re.IGNORECASE)
FONT_TOKEN_RE = re.compile(
    r"(?:^|[^a-z0-9])(font(?:[0-9a-z]*)?|kanji|kana|glyphs?[0-9]*|elisa)(?:[^a-z0-9]|$)",
    re.IGNORECASE,
)
NON_FONT_DATA_ID_RE = re.compile(
    r"(?:^|[^a-z0-9])(glyph_script|glyph_text|glyph_lut|font_desc|font_idx_table|charset)(?:[^a-z0-9]|$)",
    re.IGNORECASE,
)


def extract_font_format(fid: str) -> str:
    if fid.startswith("ws.font."):
        return fid[len("ws.font.") :]
    if fid.startswith("ws.tiles."):
        return fid[len("ws.tiles.") :]
    if fid.startswith("ws.codec."):
        return normalize_codec_name(fid)
    if fid.startswith("ws.data."):
        return fid[len("ws.data.") :]
    return fid or "bitmap"


def is_font_tagged_entry(entry: dict[str, Any]) -> bool:
    fid = entry.get("format_id") or ""
    if fid.startswith("ws.font."):
        return True
    if any(fid.startswith(pfx) for pfx in ("ws.text.", "ws.audio.", "ws.tilemap.", "ws.palette.")):
        return False
    eid = entry.get("id") or ""
    mapping = entry.get("mapping") or {}
    kind = mapping.get("kind") or ""
    inner = mapping.get("inner_format") or entry.get("inner_format") or ""
    haystack = " ".join(str(x) for x in (eid, inner, kind) if x)
    if not FONT_TOKEN_RE.search(haystack):
        return False
    if fid.startswith("ws.data.") and NON_FONT_DATA_ID_RE.search(eid):
        return False
    return True


def find_largest_cave(rom_bytes: bytes) -> tuple[str, int, str]:
    """Scan the last 64 KiB fixed Bank 0xF (excluding final 16-byte WS header)."""
    rom_size = len(rom_bytes)
    bank_start = max(0, rom_size - 65536)
    bank_end = max(bank_start, rom_size - 16)
    region = rom_bytes[bank_start:bank_end]

    best_off = bank_start
    best_len = 0
    best_fill = 0xFF

    for fill in (0xFF, 0x00):
        cur_start = -1
        cur_len = 0
        for i, b in enumerate(region):
            if b == fill:
                if cur_start < 0:
                    cur_start = i
                    cur_len = 1
                else:
                    cur_len += 1
            else:
                if cur_len > best_len:
                    best_len = cur_len
                    best_off = bank_start + cur_start
                    best_fill = fill
                cur_start = -1
                cur_len = 0
        if cur_len > best_len:
            best_len = cur_len
            best_off = bank_start + cur_start
            best_fill = fill

    return f"0x{best_off:06x}", best_len, f"0x{best_fill:02X}"


def normalize_codec_name(raw: str) -> str:
    s = raw.strip()
    if s.startswith("ws.codec."):
        s = "ws-" + s[len("ws.codec.") :]
    return s


def load_ghidra_functions(ghidra_summary_path: Path | None) -> tuple[dict[str, int], dict[str, int]]:
    """Return (by_program_stem, by_slug) maps of Ghidra function counts."""
    by_prog: dict[str, int] = {}
    by_slug: dict[str, int] = {}
    if not ghidra_summary_path:
        return by_prog, by_slug

    summaries_dir = (
        ghidra_summary_path
        if ghidra_summary_path.is_dir()
        else ghidra_summary_path.parent / "summaries"
    )
    if not summaries_dir.is_dir():
        return by_prog, by_slug

    for p in sorted(summaries_dir.glob("*.json")):
        try:
            d = json.loads(p.read_text(encoding="utf-8"))
        except Exception:
            continue
        funcs = d.get("funcs_after")
        if funcs is None:
            funcs = d.get("funcs_before")
        if not isinstance(funcs, int):
            continue
        prog = d.get("program")
        if isinstance(prog, str) and prog:
            by_prog[Path(prog).stem] = funcs
        slug = d.get("slug")
        if isinstance(slug, str) and slug:
            by_slug[slug] = funcs
    return by_prog, by_slug


def classify_readiness(
    text_formats: list[str],
    text_entries: int,
    codecs: list[str],
    cave_bytes: int,
    total_free_bytes: int,
    vertical: bool,
) -> tuple[str, str]:
    has_text = text_entries > 0
    has_standard_text = any(
        f in ("ws.text.shift-jis", "ws.text.script-sjis", "ws.text.ascii")
        for f in text_formats
    )
    has_charmap_only = has_text and not has_standard_text
    uncompressed = codecs == ["uncompressed"]
    codec_count = 0 if uncompressed else len(codecs)
    good_space = cave_bytes >= 1024 or total_free_bytes >= 16384

    if has_standard_text and uncompressed and not vertical and good_space:
        return (
            "easy",
            "Standard Shift-JIS/ASCII text, uncompressed graphics, and ample Bank 0xF free space.",
        )
    if has_standard_text and uncompressed and vertical and good_space:
        return (
            "easy",
            "Standard Shift-JIS/ASCII text and uncompressed graphics; pass --upright for vertical layout.",
        )
    if not has_text and codec_count >= 2:
        return (
            "advanced",
            f"No mapped text tables yet and {codec_count} compression codecs require deeper RE.",
        )
    if codec_count >= 3:
        return (
            "advanced",
            f"Uses {codec_count} distinct compression codecs across graphics/data banks.",
        )
    if has_charmap_only and codec_count >= 2:
        return (
            "advanced",
            f"Custom charmap text paired with {codec_count} compression codecs.",
        )
    if not has_text and not uncompressed:
        return (
            "advanced",
            f"Text tables not yet mapped and graphics use {codecs[0]} compression.",
        )
    if not has_text and uncompressed:
        return (
            "moderate",
            "Uncompressed graphics ready for edits, but text strings still need table discovery.",
        )
    if has_charmap_only and uncompressed:
        if vertical:
            return (
                "moderate",
                "Custom charmap text with uncompressed vertical graphics (pass --upright).",
            )
        return (
            "moderate",
            "Uncompressed graphics, with custom charmap text tables already mapped.",
        )
    if has_charmap_only and codec_count == 1:
        return (
            "moderate",
            f"Custom charmap text and single {codecs[0]} codec (supported by swankit).",
        )
    if has_standard_text and codec_count >= 1:
        codec_label = codecs[0] if codec_count == 1 else f"{codec_count} codecs"
        if vertical:
            return (
                "moderate",
                f"Standard Shift-JIS/ASCII text with {codec_label} and vertical layout (--upright).",
            )
        return (
            "moderate",
            f"Standard Shift-JIS/ASCII text with {codec_label} graphics (supported by swankit).",
        )
    return (
        "moderate",
        "Mapped assets ready for extraction; verify text renderer and Bank 0xF space before patching.",
    )


def build_vitals(
    repo_root: Path,
    ghidra_summary: Path | None,
    corpus_dir: Path | None,
    existing_vitals: dict[str, Any] | None = None,
) -> dict[str, Any]:
    rom_index_path = repo_root / "static" / "data" / "rom-index.json"
    asset_maps_dir = repo_root / "static" / "data" / "asset-maps"
    rom_maps_dir = repo_root / "static" / "data" / "rom-maps"
    discovered_fonts_path = repo_root / "src" / "data" / "discoveredFonts.json"

    rom_index = json.loads(rom_index_path.read_text(encoding="utf-8"))
    by_prog, by_slug = load_ghidra_functions(ghidra_summary)
    discovered_fonts: dict[str, list[dict[str, Any]]] = (
        json.loads(discovered_fonts_path.read_text(encoding="utf-8"))
        if discovered_fonts_path.is_file()
        else {}
    )
    prev_map = existing_vitals or {}

    vitals: dict[str, Any] = {}

    # Sort deterministically by slug
    items = sorted(rom_index.values(), key=lambda x: x["slug"])

    for meta in items:
        slug: str = meta["slug"]
        is_color: bool = bool(meta.get("color", False))

        am_path = asset_maps_dir / f"{slug}.json"
        rm_path = rom_maps_dir / f"{slug}.json"
        am = json.loads(am_path.read_text(encoding="utf-8"))
        rm = json.loads(rm_path.read_text(encoding="utf-8"))
        rm_summary = rm.get("summary") or {}
        revision: str = rm_summary.get("revision") or meta.get("save_def_id") or ""

        # --- Text & Fonts ---
        text_formats_set: set[str] = set()
        text_entry_count = 0
        text_total_bytes = 0
        charmaps_set: set[str] = set()
        font_count = 0
        font_formats_set: set[str] = set()
        seen_font_ids: set[str] = set()
        best_text_id: str | None = None
        best_text_score = -1

        shared = am.get("shared") or {}
        if isinstance(shared.get("charmaps"), dict):
            charmaps_set.update(shared["charmaps"].keys())

        # --- Graphics & Codecs ---
        tile_formats_set: set[str] = set()
        tilemap_formats_set: set[str] = set()
        codecs_set: set[str] = set()
        gfx_entry_count = 0

        for entry in am.get("entries", []):
            fid = entry.get("format_id") or ""
            size = int(entry.get("size") or 0)
            eid = entry.get("id") or ""
            mapping = entry.get("mapping") or {}
            params = mapping.get("params") or {}
            fmt_obj = params.get("format") if isinstance(params.get("format"), dict) else {}

            if fid.startswith("ws.text."):
                text_formats_set.add(fid)
                text_entry_count += 1
                text_total_bytes += size
                cm = params.get("charmap") or fmt_obj.get("charmap")
                if isinstance(cm, str) and cm:
                    charmaps_set.add(cm)
                # Prefer larger standard/charmap text blocks as the Day-1 probe target
                score = size
                if fid in ("ws.text.shift-jis", "ws.text.script-sjis", "ws.text.charmap"):
                    score += 1000
                if score > best_text_score and eid:
                    best_text_score = score
                    best_text_id = eid

            elif fid.startswith("ws.font."):
                font_count += 1
                font_formats_set.add(extract_font_format(fid))
                if eid:
                    seen_font_ids.add(eid)

            elif fid.startswith("ws.tiles."):
                tile_formats_set.add(fid[len("ws.tiles.") :])
                gfx_entry_count += 1
                if is_font_tagged_entry(entry):
                    font_count += 1
                    font_formats_set.add(extract_font_format(fid))
                    if eid:
                        seen_font_ids.add(eid)

            elif fid.startswith("ws.tilemap."):
                tilemap_formats_set.add(fid[len("ws.tilemap.") :])
                gfx_entry_count += 1

            elif fid.startswith("ws.codec."):
                codec_name = normalize_codec_name(fid)
                if not AUDIO_CODEC_RE.search(codec_name):
                    codecs_set.add(codec_name)
                    gfx_entry_count += 1
                    # Also pick up inner tile format if declared
                    inner_fmt = fmt_obj.get("tile_format") or params.get("tile_format")
                    if isinstance(inner_fmt, str) and inner_fmt:
                        tile_formats_set.add(inner_fmt)
                    if is_font_tagged_entry(entry):
                        font_count += 1
                        font_formats_set.add(extract_font_format(fid))
                        if eid:
                            seen_font_ids.add(eid)

            elif is_font_tagged_entry(entry):
                font_count += 1
                font_formats_set.add(extract_font_format(fid))
                if eid:
                    seen_font_ids.add(eid)

            # Check params.codec on any non-audio entry
            param_codec = params.get("codec") or fmt_obj.get("codec")
            if isinstance(param_codec, str) and param_codec:
                nc = normalize_codec_name(param_codec)
                if not AUDIO_CODEC_RE.search(nc):
                    codecs_set.add(nc)

        # Merge visually verified empirical font discoveries (src/data/discoveredFonts.json)
        for df in discovered_fonts.get(slug, []):
            df_id = df.get("assetId") or ""
            if df_id and df_id in seen_font_ids:
                continue
            font_count += 1
            df_fmt = df.get("format") or "bitmap"
            font_formats_set.add(df_fmt)
            if df_id:
                seen_font_ids.add(df_id)

        text_formats = sorted(text_formats_set)
        charmaps = sorted(charmaps_set)
        font_formats = sorted(font_formats_set)
        tile_formats = sorted(tile_formats_set)
        tilemap_formats = sorted(tilemap_formats_set)
        codecs = sorted(codecs_set) if codecs_set else ["uncompressed"]

        # --- Free space & ROM scan ---
        free_space_entries = am.get("free_space") or []
        if free_space_entries:
            total_free_space = sum(int(fs.get("size") or 0) for fs in free_space_entries)
        else:
            total_free_space = int((rm_summary.get("bytes") or {}).get("padding_free") or 0)

        vertical = False
        cave_offset = None
        cave_bytes = 0
        cave_fill = "0xFF"

        if corpus_dir and revision:
            rom_dir = corpus_dir / revision / "rom"
            rom_files = sorted(glob.glob(str(rom_dir / "*.ws*"))) if rom_dir.is_dir() else []
            if rom_files:
                rom_bytes = Path(rom_files[0]).read_bytes()
                if len(rom_bytes) >= 16:
                    vertical = bool(rom_bytes[-4] & 1)
                    cave_offset, cave_bytes, cave_fill = find_largest_cave(rom_bytes)

        # Preserve live-scanned ROM metadata from existing vitals if --corpus-dir not passed
        prev_entry = prev_map.get(slug) if isinstance(prev_map.get(slug), dict) else None
        if cave_offset is None and prev_entry:
            prev_gfx = prev_entry.get("graphics") or {}
            prev_code = prev_entry.get("codeAndRe") or {}
            if isinstance(prev_gfx.get("vertical"), bool):
                vertical = prev_gfx["vertical"]
            if prev_code.get("fixedBankCaveOffset"):
                cave_offset = prev_code["fixedBankCaveOffset"]
                cave_bytes = int(prev_code.get("fixedBankCaveBytes") or 0)
                cave_fill = prev_code.get("fixedBankCaveFill") or "0xFF"

        # Fallback cave calculation from asset-map free_space in last 64 KiB if corpus not passed
        if cave_offset is None:
            rom_size = int(rm_summary.get("rom_size") or 0)
            bank_start = max(0, rom_size - 65536)
            bank_end = max(bank_start, rom_size - 16)
            best_fs_off = bank_start
            best_fs_len = 0
            for fs in free_space_entries:
                off = int(fs.get("offset") or 0)
                sz = int(fs.get("size") or 0)
                s = max(off, bank_start)
                e = min(off + sz, bank_end)
                if e - s > best_fs_len:
                    best_fs_len = e - s
                    best_fs_off = s
            cave_offset = f"0x{best_fs_off:06x}"
            cave_bytes = best_fs_len
            cave_fill = "0xFF"

        # --- Ghidra Functions ---
        ghidra_funcs: int | None = None
        if revision and revision in by_prog:
            ghidra_funcs = by_prog[revision]
        elif slug in by_slug:
            ghidra_funcs = by_slug[slug]
        elif prev_entry and isinstance((prev_entry.get("codeAndRe") or {}).get("ghidraFunctions"), int):
            ghidra_funcs = prev_entry["codeAndRe"]["ghidraFunctions"]
        elif isinstance(rm_summary.get("c4aa54a_functions"), int):
            ghidra_funcs = rm_summary["c4aa54a_functions"]

        save_type: str = rm_summary.get("save") or "None"

        readiness, readiness_reason = classify_readiness(
            text_formats=text_formats,
            text_entries=text_entry_count,
            codecs=codecs,
            cave_bytes=cave_bytes,
            total_free_bytes=total_free_space,
            vertical=vertical,
        )

        rom_ext = "rom.wsc" if is_color else "rom.ws"
        day1_cmd = f"swankit assets extract {rom_ext} {slug}.json out/"
        if vertical:
            day1_cmd += " --upright"

        text_obj: dict[str, Any] = {
            "formats": text_formats,
            "entryCount": text_entry_count,
            "totalBytes": text_total_bytes,
            "charmaps": charmaps,
            "fontCount": font_count,
            "fontFormats": font_formats,
            "sampleAssetId": best_text_id,
        }
        if slug in LIVE_PROBES:
            text_obj["liveProbe"] = LIVE_PROBES[slug]

        vitals[slug] = {
            "slug": slug,
            "readiness": readiness,
            "readinessReason": readiness_reason,
            "text": text_obj,
            "graphics": {
                "tileFormats": tile_formats,
                "tilemapFormats": tilemap_formats,
                "codecs": codecs,
                "gfxEntryCount": gfx_entry_count,
                "vertical": vertical,
            },
            "codeAndRe": {
                "fixedBankCaveOffset": cave_offset,
                "fixedBankCaveBytes": cave_bytes,
                "fixedBankCaveFill": cave_fill,
                "totalFreeSpaceBytes": total_free_space,
                "ghidraFunctions": ghidra_funcs,
                "saveType": save_type,
            },
            "day1Command": day1_cmd,
        }

    return vitals


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate src/data/gameVitals.json for all 204 WonderSwan titles."
    )
    parser.add_argument(
        "--repo-root",
        type=Path,
        default=Path(__file__).resolve().parent.parent,
        help="Path to wonderswan-wiki repository root (default: parent of scripts/)",
    )
    parser.add_argument(
        "--ghidra-summary",
        type=Path,
        default=None,
        help="Optional path to ghidra-codeseed aggregate_summary.json or summaries/ directory",
    )
    parser.add_argument(
        "--corpus-dir",
        type=Path,
        default=None,
        help="Optional path to local WonderSwan ROM corpus titles/ directory",
    )
    parser.add_argument(
        "--out",
        type=Path,
        default=None,
        help="Output JSON path (default: <repo-root>/src/data/gameVitals.json)",
    )
    args = parser.parse_args()

    out_path = args.out or (args.repo_root / "src" / "data" / "gameVitals.json")
    existing_vitals: dict[str, Any] | None = None
    if out_path.is_file():
        try:
            existing_vitals = json.loads(out_path.read_text(encoding="utf-8"))
        except Exception:
            existing_vitals = None
    vitals = build_vitals(
        repo_root=args.repo_root,
        ghidra_summary=args.ghidra_summary,
        corpus_dir=args.corpus_dir,
        existing_vitals=existing_vitals,
    )

    out_path.parent.mkdir(parents=True, exist_ok=True)
    lines = ["{"]
    items_list = list(vitals.items())
    for idx, (k, v) in enumerate(items_list):
        comma = "," if idx + 1 < len(items_list) else ""
        lines.append(
            f"  {json.dumps(k, ensure_ascii=False)}: {json.dumps(v, separators=(',', ':'), ensure_ascii=False)}{comma}"
        )
    lines.append("}\n")
    out_path.write_text("\n".join(lines), encoding="utf-8")

    # Print concise stats
    counts = {"easy": 0, "moderate": 0, "advanced": 0}
    probed = 0
    vertical_n = 0
    with_ghidra = 0
    with_cave = 0
    with_font = 0
    for v in vitals.values():
        counts[v["readiness"]] += 1
        if "liveProbe" in v["text"]:
            probed += 1
        if v["graphics"]["vertical"]:
            vertical_n += 1
        if v["codeAndRe"]["ghidraFunctions"] is not None:
            with_ghidra += 1
        if v["codeAndRe"]["fixedBankCaveBytes"] > 0:
            with_cave += 1
        if v["text"]["fontCount"] > 0:
            with_font += 1

    size_kb = out_path.stat().st_size / 1024
    print(
        f"Wrote {len(vitals)} titles to {out_path} ({size_kb:.1f} KB) | "
        f"readiness: easy={counts['easy']}, moderate={counts['moderate']}, advanced={counts['advanced']} | "
        f"withFont={with_font}/{len(vitals)}, liveProbed={probed}, vertical={vertical_n}, ghidra={with_ghidra}, bankFCave={with_cave}"
    )


if __name__ == "__main__":
    main()
