/**
 * Typed catalog of the 18 WonderSwan / WonderSwan Color fan-translation starter guides.
 *
 * Generated from the verified _wiki_export/manifest.json catalog (5 Half-Width / VWF
 * ASM flagships first, followed by 12 graphics & script translation guides).
 * Zero copyrighted ROM binaries are referenced or bundled.
 */

export type GuideHardware = 'mono' | 'color';
export type GuideOrientation = 'horizontal' | 'vertical';
export type GuideTechnique =
  | 'color-dx'
  | 'text-gfx'
  | 'nano-banana-logo'
  | 'vwf'
  | 'half-width-asm'
  | 'font-patch';

export interface GuideRetailRomMeta {
  sha256: string;
  crc32: string;
  mapper: string;
  saveDefId: string;
}

export interface GuideBpsPatchMeta {
  file: string;
  path: string;
  sizeBytes: number;
  sourceCrc32: string;
  targetCrc32: string;
  patchCrc32: string;
}

export interface GuideCodeModMeta {
  file: string;
  path: string;
  hunkCount: number;
  totalPatchedBytes: number;
}

export interface GuideHookAsmMeta {
  file: string;
  path: string;
  sizeBytes: number;
  lines: number;
}

export interface GuideHalfWidthKitMeta {
  hookBps: GuideBpsPatchMeta;
  codeMod: GuideCodeModMeta;
  hookAsm: GuideHookAsmMeta;
}

export interface GuideScreenshotPair {
  index: number;
  caption: string;
  before: string;
  after: string;
  width: number;
  height: number;
}

export interface TranslationGuideMeta {
  slug: string;
  titleSlug: string;
  title: string;
  publisher: string;
  wave: string;
  hardware: GuideHardware;
  orientation: GuideOrientation;
  genre: string;
  codec: string;
  tileLayout: string;
  textEngine: string;
  isHalfWidthFlagship: boolean;
  densityGain: string | null;
  techniques: GuideTechnique[];
  retailRom: GuideRetailRomMeta;
  patch: GuideBpsPatchMeta;
  halfWidthKit: GuideHalfWidthKitMeta | null;
  screenshotPairs: GuideScreenshotPair[];
}

export const TRANSLATION_GUIDES: TranslationGuideMeta[] = [
  {
    "slug": "cardcaptor-sakura-dx",
    "titleSlug": "cardcaptor-sakura-sakura-to-fushigi-na-clow-card",
    "title": "Cardcaptor Sakura DX (Mono → Color .wsc + VWF)",
    "publisher": "Bandai",
    "wave": "DX + VWF",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "Adventure / Board-RPG",
    "codec": "uncompressed",
    "tileLayout": "2bpp-planar (WSC 0x80 RGB444)",
    "textEngine": "WSC 0x80 2bpp Planar Color DX hook (1,734 B ASM + 3 RGB444 CRAM palettes + 4 28×18 attribute maps) layered on 2.55× proportional VWF English",
    "isHalfWidthFlagship": true,
    "densityGain": "16×4 RGB444 Color + 2.55× VWF",
    "techniques": [
      "color-dx",
      "vwf",
      "nano-banana-logo",
      "text-gfx"
    ],
    "retailRom": {
      "sha256": "b2911fc9e3a74f713a46a146483e6b31593d4fa81e005e501859b27aac5d5515",
      "crc32": "7f3a14c0",
      "mapper": "2001",
      "saveDefId": "Cardcaptor_Sakura_-_Sakura_to_Fushigi_na_Clow_Card_Japan"
    },
    "patch": {
      "file": "cardcaptor_sakura_dx_en.bps",
      "sizeBytes": 15610,
      "sourceCrc32": "7f3a14c0",
      "targetCrc32": "447bd319",
      "patchCrc32": "5aeea911",
      "path": "guides/translation/cardcaptor-sakura-dx/cardcaptor_sakura_dx_en.bps"
    },
    "halfWidthKit": {
      "hookBps": {
        "file": "dx_color_only.bps",
        "sizeBytes": 1812,
        "sourceCrc32": "7f3a14c0",
        "targetCrc32": "b20fc810",
        "patchCrc32": "4d2df06d",
        "path": "guides/translation/cardcaptor-sakura-dx/dx_color_only.bps"
      },
      "codeMod": {
        "file": "code_mod.json",
        "hunkCount": 5,
        "totalPatchedBytes": 1746,
        "path": "guides/translation/cardcaptor-sakura-dx/code_mod.json"
      },
      "hookAsm": {
        "file": "hook.asm",
        "sizeBytes": 13447,
        "lines": 315,
        "path": "guides/translation/cardcaptor-sakura-dx/hook.asm"
      }
    },
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Clean Title Screen (Mono → Color DX)",
        "before": "guides/translation/cardcaptor-sakura-dx/before_01.png",
        "after": "guides/translation/cardcaptor-sakura-dx/after_01.png",
        "width": 224,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Opening Bedroom VWF Dialogue (Mono → Color DX)",
        "before": "guides/translation/cardcaptor-sakura-dx/before_02.png",
        "after": "guides/translation/cardcaptor-sakura-dx/after_02.png",
        "width": 224,
        "height": 144
      },
      {
        "index": 3,
        "caption": "The Windy Clow Card Screen (Mono → Color DX)",
        "before": "guides/translation/cardcaptor-sakura-dx/before_03.png",
        "after": "guides/translation/cardcaptor-sakura-dx/after_03.png",
        "width": 224,
        "height": 144
      }
    ]
  },
  {
    "slug": "cardcaptor-sakura",
    "titleSlug": "cardcaptor-sakura-sakura-to-fushigi-na-clow-card",
    "title": "Cardcaptor Sakura: Sakura to Fushigi na Clow Card",
    "publisher": "Bandai",
    "wave": "W2 + HWF",
    "hardware": "mono",
    "orientation": "horizontal",
    "genre": "Adventure / Board-RPG",
    "codec": "uncompressed",
    "tileLayout": "2bpp-planar + index12-flip",
    "textEngine": "Custom charmap (203 strings) + sub-tile proportional VWF ASM hook (3-8 px, 59 1bpp glyphs, 311 B ASM + 1,888 B font)",
    "isHalfWidthFlagship": true,
    "densityGain": "11 -> 28 chars/line (2.55x)",
    "techniques": [
      "text-gfx",
      "nano-banana-logo",
      "vwf",
      "half-width-asm",
      "font-patch"
    ],
    "retailRom": {
      "sha256": "b2911fc9e3a74f713a46a146483e6b31593d4fa81e005e501859b27aac5d5515",
      "crc32": "7f3a14c0",
      "mapper": "2001",
      "saveDefId": "Cardcaptor_Sakura_-_Sakura_to_Fushigi_na_Clow_Card_Japan"
    },
    "patch": {
      "file": "cardcaptor-sakura_hwf_en.bps",
      "sizeBytes": 13828,
      "sourceCrc32": "7f3a14c0",
      "targetCrc32": "b4712233",
      "patchCrc32": "a830b11b",
      "path": "guides/translation/cardcaptor-sakura/cardcaptor-sakura_hwf_en.bps"
    },
    "halfWidthKit": {
      "hookBps": {
        "file": "hwf_hook.bps",
        "sizeBytes": 2190,
        "sourceCrc32": "7f3a14c0",
        "targetCrc32": "cf64afe4",
        "patchCrc32": "e0345deb",
        "path": "guides/translation/cardcaptor-sakura/hwf_hook.bps"
      },
      "codeMod": {
        "file": "code_mod.json",
        "hunkCount": 9,
        "totalPatchedBytes": 2199,
        "path": "guides/translation/cardcaptor-sakura/code_mod.json"
      },
      "hookAsm": {
        "file": "hook.asm",
        "sizeBytes": 10552,
        "lines": 292,
        "path": "guides/translation/cardcaptor-sakura/hook.asm"
      }
    },
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana English Logo)",
        "before": "guides/translation/cardcaptor-sakura/before_01.png",
        "after": "guides/translation/cardcaptor-sakura/after_01.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 2,
        "caption": "Main Menu UI",
        "before": "guides/translation/cardcaptor-sakura/before_02.png",
        "after": "guides/translation/cardcaptor-sakura/after_02.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 3,
        "caption": "Opening Dialogue 1 (Full-Width vs Proportional VWF)",
        "before": "guides/translation/cardcaptor-sakura/before_03.png",
        "after": "guides/translation/cardcaptor-sakura/after_03.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 4,
        "caption": "Opening Dialogue 3 (Full-Width vs Proportional VWF)",
        "before": "guides/translation/cardcaptor-sakura/before_04.png",
        "after": "guides/translation/cardcaptor-sakura/after_04.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 5,
        "caption": "Opening Dialogue 6 (Full-Width vs Proportional VWF)",
        "before": "guides/translation/cardcaptor-sakura/before_05.png",
        "after": "guides/translation/cardcaptor-sakura/after_05.png",
        "width": 224,
        "height": 157
      }
    ]
  },
  {
    "slug": "uchuu-senkan-yamato",
    "titleSlug": "uchuu-senkan-yamato",
    "title": "Uchuu Senkan Yamato",
    "publisher": "Bandai",
    "wave": "W1 + HWF",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "Tactical Strategy / Space Sim",
    "codec": "ws-rle-77ee",
    "tileLayout": "4bpp-planar + 2bpp-planar",
    "textEngine": "Native 1bpp Shift-JIS (303 strings) + 3-hook 6x11 1-byte ASCII pixel-canvas ASM renderer (598 B ASM + 1,056 B font)",
    "isHalfWidthFlagship": true,
    "densityGain": "2x line x 2x byte = 4x capacity",
    "techniques": [
      "text-gfx",
      "half-width-asm",
      "font-patch"
    ],
    "retailRom": {
      "sha256": "68cda4b6bcfd9abdea53c4313d1b84ef7c41986f9909d55dc315f7a41a44ecb8",
      "crc32": "5793bdda",
      "mapper": "2001",
      "saveDefId": "Uchuu_Senkan_Yamato_Japan"
    },
    "patch": {
      "file": "uchuu-senkan-yamato_hwf_en.bps",
      "sizeBytes": 24837,
      "sourceCrc32": "5793bdda",
      "targetCrc32": "0f99ac00",
      "patchCrc32": "327219a5",
      "path": "guides/translation/uchuu-senkan-yamato/uchuu-senkan-yamato_hwf_en.bps"
    },
    "halfWidthKit": {
      "hookBps": {
        "file": "hwf_hook.bps",
        "sizeBytes": 1728,
        "sourceCrc32": "5793bdda",
        "targetCrc32": "41395886",
        "patchCrc32": "23b4d3b5",
        "path": "guides/translation/uchuu-senkan-yamato/hwf_hook.bps"
      },
      "codeMod": {
        "file": "code_mod.json",
        "hunkCount": 4,
        "totalPatchedBytes": 1673,
        "path": "guides/translation/uchuu-senkan-yamato/code_mod.json"
      },
      "hookAsm": {
        "file": "hook.asm",
        "sizeBytes": 22692,
        "lines": 641,
        "path": "guides/translation/uchuu-senkan-yamato/hook.asm"
      }
    },
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (RLE-77EE UI Graphics)",
        "before": "guides/translation/uchuu-senkan-yamato/before_01.png",
        "after": "guides/translation/uchuu-senkan-yamato/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Options Help Box (6x11 Half-Width ASCII)",
        "before": "guides/translation/uchuu-senkan-yamato/before_02.png",
        "after": "guides/translation/uchuu-senkan-yamato/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "Prologue Narration 1 (6x11 Half-Width ASCII)",
        "before": "guides/translation/uchuu-senkan-yamato/before_03.png",
        "after": "guides/translation/uchuu-senkan-yamato/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "Prologue Narration 2 (6x11 Half-Width ASCII)",
        "before": "guides/translation/uchuu-senkan-yamato/before_04.png",
        "after": "guides/translation/uchuu-senkan-yamato/after_04.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 5,
        "caption": "Tactical Battle Map UI",
        "before": "guides/translation/uchuu-senkan-yamato/before_05.png",
        "after": "guides/translation/uchuu-senkan-yamato/after_05.png",
        "width": 237,
        "height": 144
      }
    ]
  },
  {
    "slug": "tokyo-majin-gakuen",
    "titleSlug": "tokyo-majin-gakuen-fuju-houroku",
    "title": "Tokyo Majin Gakuen: Fuju Houroku",
    "publisher": "Asmik Ace",
    "wave": "W3A + HWF",
    "hardware": "mono",
    "orientation": "vertical",
    "genre": "Occult VN / Card-RPG",
    "codec": "uncompressed",
    "tileLayout": "2bpp-planar (vertical --upright)",
    "textEngine": "Shift-JIS VN script (127 strings) + opcode-safe 8x16 vertical-packed 1-byte ASCII ASM hook (256 B ASM + 1,536 B font)",
    "isHalfWidthFlagship": true,
    "densityGain": "8 -> 16 chars/line (4x capacity)",
    "techniques": [
      "text-gfx",
      "nano-banana-logo",
      "half-width-asm",
      "font-patch"
    ],
    "retailRom": {
      "sha256": "5253edac62fd0d872fbc3f4e9b56199d4b2f06edbcab9c2a549a8d486ad78f83",
      "crc32": "91117d1b",
      "mapper": "2001",
      "saveDefId": "Tokyo_Majin_Gakuen_-_Fuju_Houroku_Japan"
    },
    "patch": {
      "file": "tokyo-majin-gakuen_hwf_en.bps",
      "sizeBytes": 2377,
      "sourceCrc32": "91117d1b",
      "targetCrc32": "8f0e6210",
      "patchCrc32": "019c7e25",
      "path": "guides/translation/tokyo-majin-gakuen/tokyo-majin-gakuen_hwf_en.bps"
    },
    "halfWidthKit": {
      "hookBps": {
        "file": "hwf_hook.bps",
        "sizeBytes": 1856,
        "sourceCrc32": "91117d1b",
        "targetCrc32": "88674699",
        "patchCrc32": "942c0638",
        "path": "guides/translation/tokyo-majin-gakuen/hwf_hook.bps"
      },
      "codeMod": {
        "file": "code_mod.json",
        "hunkCount": 3,
        "totalPatchedBytes": 1802,
        "path": "guides/translation/tokyo-majin-gakuen/code_mod.json"
      },
      "hookAsm": {
        "file": "hook.asm",
        "sizeBytes": 7733,
        "lines": 226,
        "path": "guides/translation/tokyo-majin-gakuen/hook.asm"
      }
    },
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana Vertical Logo)",
        "before": "guides/translation/tokyo-majin-gakuen/before_01.png",
        "after": "guides/translation/tokyo-majin-gakuen/after_01.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 2,
        "caption": "Main Menu Seals (--upright UI)",
        "before": "guides/translation/tokyo-majin-gakuen/before_02.png",
        "after": "guides/translation/tokyo-majin-gakuen/after_02.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 3,
        "caption": "VN Dialogue 1 (Vertical 8x16 Half-Width ASCII)",
        "before": "guides/translation/tokyo-majin-gakuen/before_03.png",
        "after": "guides/translation/tokyo-majin-gakuen/after_03.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 4,
        "caption": "VN Dialogue 2 (Vertical 8x16 Half-Width ASCII)",
        "before": "guides/translation/tokyo-majin-gakuen/before_04.png",
        "after": "guides/translation/tokyo-majin-gakuen/after_04.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 5,
        "caption": "VN Dialogue 4 (Vertical 8x16 Half-Width ASCII)",
        "before": "guides/translation/tokyo-majin-gakuen/before_05.png",
        "after": "guides/translation/tokyo-majin-gakuen/after_05.png",
        "width": 157,
        "height": 224
      }
    ]
  },
  {
    "slug": "hunter-x-hunter-sorezore",
    "titleSlug": "hunter-x-hunter-sorezore-no-ketsui",
    "title": "Hunter × Hunter: Sorezore no Ketsui",
    "publisher": "Bandai",
    "wave": "W2 + HWF",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "RPG / Adventure",
    "codec": "ws-lz-rle-7f",
    "tileLayout": "4bpp-planar",
    "textEngine": "Custom charmap (110 strings, 205 pages) + 8x16 4bpp planar GDMA half-width ASM hook (496 B ASM + 6,144 B font)",
    "isHalfWidthFlagship": true,
    "densityGain": "12 -> 24 chars/line (2.0x)",
    "techniques": [
      "text-gfx",
      "nano-banana-logo",
      "half-width-asm",
      "font-patch"
    ],
    "retailRom": {
      "sha256": "49fa53e71ce4c6c1904b0ec0053ce8c004b2683d65d81367ae9cb7d79ee8aaa4",
      "crc32": "d0b20c5a",
      "mapper": "2001",
      "saveDefId": "Hunter_X_Hunter_-_Sorezore_no_Ketsui_Japan"
    },
    "patch": {
      "file": "hunter-x-hunter-sorezore_hwf_en.bps",
      "sizeBytes": 25059,
      "sourceCrc32": "d0b20c5a",
      "targetCrc32": "f1cc902f",
      "patchCrc32": "f4e33b91",
      "path": "guides/translation/hunter-x-hunter-sorezore/hunter-x-hunter-sorezore_hwf_en.bps"
    },
    "halfWidthKit": {
      "hookBps": {
        "file": "hwf_hook.bps",
        "sizeBytes": 6705,
        "sourceCrc32": "d0b20c5a",
        "targetCrc32": "1addd3fc",
        "patchCrc32": "7ac23f0c",
        "path": "guides/translation/hunter-x-hunter-sorezore/hwf_hook.bps"
      },
      "codeMod": {
        "file": "code_mod.json",
        "hunkCount": 3,
        "totalPatchedBytes": 6649,
        "path": "guides/translation/hunter-x-hunter-sorezore/code_mod.json"
      },
      "hookAsm": {
        "file": "hook.asm",
        "sizeBytes": 8780,
        "lines": 265,
        "path": "guides/translation/hunter-x-hunter-sorezore/hook.asm"
      }
    },
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana Subtitle)",
        "before": "guides/translation/hunter-x-hunter-sorezore/before_01.png",
        "after": "guides/translation/hunter-x-hunter-sorezore/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Title Menu (ws-lz-rle-7f UI)",
        "before": "guides/translation/hunter-x-hunter-sorezore/before_02.png",
        "after": "guides/translation/hunter-x-hunter-sorezore/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "Opening Narration (Full-Width vs 8x16 4bpp HWF)",
        "before": "guides/translation/hunter-x-hunter-sorezore/before_03.png",
        "after": "guides/translation/hunter-x-hunter-sorezore/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "Leorio Dialogue (Full-Width vs 8x16 4bpp HWF)",
        "before": "guides/translation/hunter-x-hunter-sorezore/before_04.png",
        "after": "guides/translation/hunter-x-hunter-sorezore/after_04.png",
        "width": 237,
        "height": 144
      }
    ]
  },
  {
    "slug": "chou-aniki-tamafuda",
    "titleSlug": "chou-aniki-otoko-no-tamafuda",
    "title": "Chou Aniki: Otoko no Tamafuda",
    "publisher": "Bandai",
    "wave": "W3A + HWF",
    "hardware": "mono",
    "orientation": "horizontal",
    "genre": "Hanafuda Card",
    "codec": "uncompressed",
    "tileLayout": "2bpp-planar",
    "textEngine": "Script Shift-JIS (116 strings) + 8x16 native variable tile-width 1-byte ASCII ASM hook (96 B ASM + 1,536 B font)",
    "isHalfWidthFlagship": true,
    "densityGain": "13 -> 26 chars/line (4x capacity)",
    "techniques": [
      "text-gfx",
      "nano-banana-logo",
      "half-width-asm",
      "font-patch"
    ],
    "retailRom": {
      "sha256": "137ab3729e16935f7190f99d74ec5cb46f864410aa78fbbf35d65248459d82c6",
      "crc32": "7fff2520",
      "mapper": "2001",
      "saveDefId": "Chou_Aniki_-_Otoko_no_Tamafuda_Japan_Rev_4"
    },
    "patch": {
      "file": "chou-aniki-tamafuda_hwf_en.bps",
      "sizeBytes": 3014,
      "sourceCrc32": "7fff2520",
      "targetCrc32": "ef729821",
      "patchCrc32": "50cc49c9",
      "path": "guides/translation/chou-aniki-tamafuda/chou-aniki-tamafuda_hwf_en.bps"
    },
    "halfWidthKit": {
      "hookBps": {
        "file": "hwf_hook.bps",
        "sizeBytes": 1672,
        "sourceCrc32": "7fff2520",
        "targetCrc32": "48aa56c3",
        "patchCrc32": "0de62e00",
        "path": "guides/translation/chou-aniki-tamafuda/hwf_hook.bps"
      },
      "codeMod": {
        "file": "code_mod.json",
        "hunkCount": 2,
        "totalPatchedBytes": 1642,
        "path": "guides/translation/chou-aniki-tamafuda/code_mod.json"
      },
      "hookAsm": {
        "file": "hook.asm",
        "sizeBytes": 6039,
        "lines": 132,
        "path": "guides/translation/chou-aniki-tamafuda/hook.asm"
      }
    },
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana English Logo)",
        "before": "guides/translation/chou-aniki-tamafuda/before_01.png",
        "after": "guides/translation/chou-aniki-tamafuda/after_01.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 2,
        "caption": "Mode Select (Half-Width ASCII Descriptions)",
        "before": "guides/translation/chou-aniki-tamafuda/before_02.png",
        "after": "guides/translation/chou-aniki-tamafuda/after_02.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 3,
        "caption": "Character Select Bios (26 chars/line HWF)",
        "before": "guides/translation/chou-aniki-tamafuda/before_03.png",
        "after": "guides/translation/chou-aniki-tamafuda/after_03.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 4,
        "caption": "Opening Cutscene 1 (8x16 Half-Width ASCII)",
        "before": "guides/translation/chou-aniki-tamafuda/before_04.png",
        "after": "guides/translation/chou-aniki-tamafuda/after_04.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 5,
        "caption": "Opening Cutscene 2 (8x16 Half-Width ASCII)",
        "before": "guides/translation/chou-aniki-tamafuda/before_05.png",
        "after": "guides/translation/chou-aniki-tamafuda/after_05.png",
        "width": 224,
        "height": 157
      }
    ]
  },
  {
    "slug": "bass-rise",
    "titleSlug": "fishing-freaks-bass-rise-for-wonderswan",
    "title": "Fishing Freaks: Bass Rise for WonderSwan",
    "publisher": "Interbec",
    "wave": "W1",
    "hardware": "mono",
    "orientation": "vertical",
    "genre": "Fishing Sim",
    "codec": "ws-lzss-11-5-direct",
    "tileLayout": "2bpp-planar",
    "textEngine": "Native 12x12 1-byte ASCII + Shift-JIS (226 strings) + 57 LZSS-11-5 graphic assets",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx"
    ],
    "retailRom": {
      "sha256": "72475ae87284adf9abfec4feb39ba916ef90a7059dcc23898cc5007eace25a5f",
      "crc32": "a1fb16fc",
      "mapper": "2001",
      "saveDefId": "Fishing_Freaks_-_Bass_Rise_for_WonderSwan_Japan"
    },
    "patch": {
      "file": "bass-rise_en.bps",
      "sizeBytes": 25046,
      "sourceCrc32": "a1fb16fc",
      "targetCrc32": "b7439ff6",
      "patchCrc32": "72907614",
      "path": "guides/translation/bass-rise/bass-rise_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Main Menu",
        "before": "guides/translation/bass-rise/before_01.png",
        "after": "guides/translation/bass-rise/after_01.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 2,
        "caption": "Lure Manual",
        "before": "guides/translation/bass-rise/before_02.png",
        "after": "guides/translation/bass-rise/after_02.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 3,
        "caption": "Lake Map Select",
        "before": "guides/translation/bass-rise/before_03.png",
        "after": "guides/translation/bass-rise/after_03.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 4,
        "caption": "In-Game HUD",
        "before": "guides/translation/bass-rise/before_04.png",
        "after": "guides/translation/bass-rise/after_04.png",
        "width": 157,
        "height": 224
      }
    ]
  },
  {
    "slug": "rainbow-islands-puttys-party",
    "titleSlug": "rainbow-islands-puttys-party",
    "title": "Rainbow Islands: Putty's Party",
    "publisher": "Megahouse",
    "wave": "W1",
    "hardware": "mono",
    "orientation": "vertical",
    "genre": "Action Platformer",
    "codec": "uncompressed",
    "tileLayout": "2bpp-planar",
    "textEngine": "Subset 83-entry Shift-JIS table (342 strings) + 55-glyph 8x8 Latin font patch",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx",
      "font-patch"
    ],
    "retailRom": {
      "sha256": "60b5ad3e87716d0607e99acca612d38228870691a20328c556c62d212658d968",
      "crc32": "8f8608ad",
      "mapper": "2001",
      "saveDefId": "Rainbow_Islands_-_Putty_s_Party_Japan"
    },
    "patch": {
      "file": "rainbow-islands-puttys-party_en.bps",
      "sizeBytes": 11306,
      "sourceCrc32": "8f8608ad",
      "targetCrc32": "82be896f",
      "patchCrc32": "dc6171a1",
      "path": "guides/translation/rainbow-islands-puttys-party/rainbow-islands-puttys-party_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Intro Narration (Patched 8x8 Font)",
        "before": "guides/translation/rainbow-islands-puttys-party/before_01.png",
        "after": "guides/translation/rainbow-islands-puttys-party/after_01.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 2,
        "caption": "Title Screen",
        "before": "guides/translation/rainbow-islands-puttys-party/before_02.png",
        "after": "guides/translation/rainbow-islands-puttys-party/after_02.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 3,
        "caption": "Main Menu",
        "before": "guides/translation/rainbow-islands-puttys-party/before_03.png",
        "after": "guides/translation/rainbow-islands-puttys-party/after_03.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 4,
        "caption": "Island Select",
        "before": "guides/translation/rainbow-islands-puttys-party/before_04.png",
        "after": "guides/translation/rainbow-islands-puttys-party/after_04.png",
        "width": 157,
        "height": 224
      },
      {
        "index": 5,
        "caption": "Stage 1 Gameplay",
        "before": "guides/translation/rainbow-islands-puttys-party/before_05.png",
        "after": "guides/translation/rainbow-islands-puttys-party/after_05.png",
        "width": 157,
        "height": 224
      }
    ]
  },
  {
    "slug": "final-fantasy-iv",
    "titleSlug": "final-fantasy-iv",
    "title": "Final Fantasy IV",
    "publisher": "Squaresoft",
    "wave": "W1",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "JRPG",
    "codec": "ws-lz-u8-zero",
    "tileLayout": "4bpp-packed",
    "textEngine": "Native uppercase ASCII safe subset (156 strings) + ws-lz-u8-zero title logo",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx"
    ],
    "retailRom": {
      "sha256": "ec2204974b46729b18ba9d9831029b42b48eaaca5e484e2dcb5507121a1de28f",
      "crc32": "f699d6d1",
      "mapper": "2001",
      "saveDefId": "Final_Fantasy_IV_Japan"
    },
    "patch": {
      "file": "final-fantasy-iv_en.bps",
      "sizeBytes": 13457,
      "sourceCrc32": "f699d6d1",
      "targetCrc32": "2722186d",
      "patchCrc32": "2fd58be8",
      "path": "guides/translation/final-fantasy-iv/final-fantasy-iv_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen",
        "before": "guides/translation/final-fantasy-iv/before_01.png",
        "after": "guides/translation/final-fantasy-iv/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Red Wings Airship Dialogue",
        "before": "guides/translation/final-fantasy-iv/before_02.png",
        "after": "guides/translation/final-fantasy-iv/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "Main Party Menu",
        "before": "guides/translation/final-fantasy-iv/before_03.png",
        "after": "guides/translation/final-fantasy-iv/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "Character Status Screen",
        "before": "guides/translation/final-fantasy-iv/before_04.png",
        "after": "guides/translation/final-fantasy-iv/after_04.png",
        "width": 237,
        "height": 144
      }
    ]
  },
  {
    "slug": "one-piece-treasure-wars",
    "titleSlug": "one-piece-treasure-wars",
    "title": "One Piece: Treasure Wars",
    "publisher": "Bandai",
    "wave": "W2",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "Board-RPG / Party",
    "codec": "uncompressed",
    "tileLayout": "4bpp-planar",
    "textEngine": "Shift-JIS / script-sjis (313 strings) + 9 unique graphics across 18 sheets (Nano Banana logo + 8 UI banners)",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx",
      "nano-banana-logo"
    ],
    "retailRom": {
      "sha256": "49681793591c236b0efc90a27f0d1caab27753404959d50b6b4af3ef79b39861",
      "crc32": "3df3e34c",
      "mapper": "2001",
      "saveDefId": "From_TV_Animation_One_Piece_-_Treasure_Wars_Japan_Rev_1"
    },
    "patch": {
      "file": "one-piece-treasure-wars_en.bps",
      "sizeBytes": 24958,
      "sourceCrc32": "3df3e34c",
      "targetCrc32": "ee19d010",
      "patchCrc32": "726fc2ba",
      "path": "guides/translation/one-piece-treasure-wars/one-piece-treasure-wars_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana Logo)",
        "before": "guides/translation/one-piece-treasure-wars/before_01.png",
        "after": "guides/translation/one-piece-treasure-wars/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Main Menu",
        "before": "guides/translation/one-piece-treasure-wars/before_02.png",
        "after": "guides/translation/one-piece-treasure-wars/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "1P / 2P Mode Select",
        "before": "guides/translation/one-piece-treasure-wars/before_03.png",
        "after": "guides/translation/one-piece-treasure-wars/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "Character Select",
        "before": "guides/translation/one-piece-treasure-wars/before_04.png",
        "after": "guides/translation/one-piece-treasure-wars/after_04.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 5,
        "caption": "Map Select",
        "before": "guides/translation/one-piece-treasure-wars/before_05.png",
        "after": "guides/translation/one-piece-treasure-wars/after_05.png",
        "width": 237,
        "height": 144
      }
    ]
  },
  {
    "slug": "o-chan-no-oekaki-logic",
    "titleSlug": "o-chan-no-oekaki-logic",
    "title": "O-chan no Oekaki Logic",
    "publisher": "Sunsoft",
    "wave": "W3A",
    "hardware": "mono",
    "orientation": "horizontal",
    "genre": "Puzzle / Picross",
    "codec": "uncompressed",
    "tileLayout": "2bpp-planar",
    "textEngine": "Shift-JIS (127 strings: 100% tutorial, story, menus) + Nano Banana title logo + Controls UI",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx",
      "nano-banana-logo"
    ],
    "retailRom": {
      "sha256": "458399272e22c7d8d5c588d2e70f0090b50f3475db85a9cdebc17a8e5f7deca3",
      "crc32": "631bd97a",
      "mapper": "2001",
      "saveDefId": "Ou-chan_no_Oekaki_Logic_Japan"
    },
    "patch": {
      "file": "o-chan-no-oekaki-logic_en.bps",
      "sizeBytes": 10077,
      "sourceCrc32": "631bd97a",
      "targetCrc32": "6418ef3c",
      "patchCrc32": "5a6ab370",
      "path": "guides/translation/o-chan-no-oekaki-logic/o-chan-no-oekaki-logic_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana Logo)",
        "before": "guides/translation/o-chan-no-oekaki-logic/before_01.png",
        "after": "guides/translation/o-chan-no-oekaki-logic/after_01.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 2,
        "caption": "Main Menu",
        "before": "guides/translation/o-chan-no-oekaki-logic/before_02.png",
        "after": "guides/translation/o-chan-no-oekaki-logic/after_02.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 3,
        "caption": "Story Intro",
        "before": "guides/translation/o-chan-no-oekaki-logic/before_03.png",
        "after": "guides/translation/o-chan-no-oekaki-logic/after_03.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 4,
        "caption": "Picross Tutorial",
        "before": "guides/translation/o-chan-no-oekaki-logic/before_04.png",
        "after": "guides/translation/o-chan-no-oekaki-logic/after_04.png",
        "width": 224,
        "height": 157
      }
    ]
  },
  {
    "slug": "bakusou-dekotora-densetsu",
    "titleSlug": "bakusou-dekotora-densetsu-for-wonderswan",
    "title": "Bakusou Dekotora Densetsu for WonderSwan",
    "publisher": "Kaga Tech",
    "wave": "W3A",
    "hardware": "mono",
    "orientation": "horizontal",
    "genre": "Art-Truck Racing",
    "codec": "uncompressed",
    "tileLayout": "2bpp-planar",
    "textEngine": "Shift-JIS (178 strings) + Nano Banana title logo + Story / VS Link UI banners",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx",
      "nano-banana-logo"
    ],
    "retailRom": {
      "sha256": "b1c40acd05de3669ce837f03f6700c117146ec2095f8e60062c9faced2a73b9b",
      "crc32": "392dd813",
      "mapper": "2001",
      "saveDefId": "Bakusou_Dekotora_Densetsu_for_WonderSwan_Japan"
    },
    "patch": {
      "file": "bakusou-dekotora-densetsu_en.bps",
      "sizeBytes": 6646,
      "sourceCrc32": "392dd813",
      "targetCrc32": "9a72531a",
      "patchCrc32": "e8fde1a2",
      "path": "guides/translation/bakusou-dekotora-densetsu/bakusou-dekotora-densetsu_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana Logo)",
        "before": "guides/translation/bakusou-dekotora-densetsu/before_01.png",
        "after": "guides/translation/bakusou-dekotora-densetsu/after_01.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 2,
        "caption": "Mode Select",
        "before": "guides/translation/bakusou-dekotora-densetsu/before_02.png",
        "after": "guides/translation/bakusou-dekotora-densetsu/after_02.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 3,
        "caption": "Story Submenu",
        "before": "guides/translation/bakusou-dekotora-densetsu/before_03.png",
        "after": "guides/translation/bakusou-dekotora-densetsu/after_03.png",
        "width": 224,
        "height": 157
      },
      {
        "index": 4,
        "caption": "Opening Office Cutscene",
        "before": "guides/translation/bakusou-dekotora-densetsu/before_04.png",
        "after": "guides/translation/bakusou-dekotora-densetsu/after_04.png",
        "width": 224,
        "height": 157
      }
    ]
  },
  {
    "slug": "digital-monster-d-project",
    "titleSlug": "digital-monster-d-project",
    "title": "Digital Monster: D-Project",
    "publisher": "Bandai",
    "wave": "W3A",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "Monster-Tamer RPG",
    "codec": "ws-lz-u8-zero",
    "tileLayout": "4bpp-packed",
    "textEngine": "Shift-JIS (139 strings) + 2x Nano Banana compressed title layers + UI render",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx",
      "nano-banana-logo"
    ],
    "retailRom": {
      "sha256": "b8a4a641a896e205467b6c209aa5af604472e1779d1aed9888e3ecad84dbce33",
      "crc32": "0e40829c",
      "mapper": "2001",
      "saveDefId": "Digital_Monster_-_D-Project_Japan_Rev_2"
    },
    "patch": {
      "file": "digital-monster-d-project_en.bps",
      "sizeBytes": 13068,
      "sourceCrc32": "0e40829c",
      "targetCrc32": "eaedfcb9",
      "patchCrc32": "8c9cfc2d",
      "path": "guides/translation/digital-monster-d-project/digital-monster-d-project_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (2x Nano Banana LZ Layers)",
        "before": "guides/translation/digital-monster-d-project/before_01.png",
        "after": "guides/translation/digital-monster-d-project/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Kuramon Cutscene",
        "before": "guides/translation/digital-monster-d-project/before_02.png",
        "after": "guides/translation/digital-monster-d-project/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "Data Erasure HUD",
        "before": "guides/translation/digital-monster-d-project/before_03.png",
        "after": "guides/translation/digital-monster-d-project/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "Ophanimon Dialogue",
        "before": "guides/translation/digital-monster-d-project/before_04.png",
        "after": "guides/translation/digital-monster-d-project/after_04.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 5,
        "caption": "Name Entry Screen",
        "before": "guides/translation/digital-monster-d-project/before_05.png",
        "after": "guides/translation/digital-monster-d-project/after_05.png",
        "width": 237,
        "height": 144
      }
    ]
  },
  {
    "slug": "star-hearts",
    "titleSlug": "star-hearts-hoshi-to-daichi-no-shisha",
    "title": "Star Hearts: Hoshi to Daichi no Shisha",
    "publisher": "Bandai",
    "wave": "W3B",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "Action-RPG",
    "codec": "ws-lzss-token-be",
    "tileLayout": "4bpp-packed",
    "textEngine": "Shift-JIS (123 strings) + 6 ws-lzss-token-be compressed streams (Nano Banana subtitle + 4 UI sheets)",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx",
      "nano-banana-logo"
    ],
    "retailRom": {
      "sha256": "64179c9924ec1280861ebd83b99aaeb0770701051e590613430ae9a6dbe31255",
      "crc32": "138d1018",
      "mapper": "2001",
      "saveDefId": "Star_Hearts_-_Hoshi_to_Daichi_no_Shisha_Japan"
    },
    "patch": {
      "file": "star-hearts_en.bps",
      "sizeBytes": 9240,
      "sourceCrc32": "138d1018",
      "targetCrc32": "3a58a0e4",
      "patchCrc32": "550ac5d0",
      "path": "guides/translation/star-hearts/star-hearts_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana Subtitle)",
        "before": "guides/translation/star-hearts/before_01.png",
        "after": "guides/translation/star-hearts/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Main Menu",
        "before": "guides/translation/star-hearts/before_02.png",
        "after": "guides/translation/star-hearts/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "Character Gender Select",
        "before": "guides/translation/star-hearts/before_03.png",
        "after": "guides/translation/star-hearts/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "Name Entry",
        "before": "guides/translation/star-hearts/before_04.png",
        "after": "guides/translation/star-hearts/after_04.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 5,
        "caption": "World Map",
        "before": "guides/translation/star-hearts/before_05.png",
        "after": "guides/translation/star-hearts/after_05.png",
        "width": 237,
        "height": 144
      }
    ]
  },
  {
    "slug": "inuyasha-yume-nikki",
    "titleSlug": "inuyasha-kagome-no-yume-nikki",
    "title": "Inuyasha: Kagome no Yume Nikki",
    "publisher": "Bandai",
    "wave": "W3B",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "Adventure / Board-RPG",
    "codec": "ws.codec.lzs2",
    "tileLayout": "4bpp-planar",
    "textEngine": "Custom charmap (110 strings) + LZS2-compressed Nano Banana logo + BG cleanup + 3 UI banners",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx",
      "nano-banana-logo"
    ],
    "retailRom": {
      "sha256": "ad3f5874c7bba4d83ee4648155e7f07429b7e26e892106661f73096d2afc1d98",
      "crc32": "44453234",
      "mapper": "2001",
      "saveDefId": "Inuyasha_-_Kagome_no_Yume_Nikki_Japan"
    },
    "patch": {
      "file": "inuyasha-yume-nikki_en.bps",
      "sizeBytes": 25460,
      "sourceCrc32": "44453234",
      "targetCrc32": "10f21212",
      "patchCrc32": "e64acb22",
      "path": "guides/translation/inuyasha-yume-nikki/inuyasha-yume-nikki_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (LZS2 Nano Banana Logo)",
        "before": "guides/translation/inuyasha-yume-nikki/before_01.png",
        "after": "guides/translation/inuyasha-yume-nikki/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Title Menu",
        "before": "guides/translation/inuyasha-yume-nikki/before_02.png",
        "after": "guides/translation/inuyasha-yume-nikki/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "Prologue: Kagome",
        "before": "guides/translation/inuyasha-yume-nikki/before_03.png",
        "after": "guides/translation/inuyasha-yume-nikki/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "Prologue: Inuyasha",
        "before": "guides/translation/inuyasha-yume-nikki/before_04.png",
        "after": "guides/translation/inuyasha-yume-nikki/after_04.png",
        "width": 237,
        "height": 144
      }
    ]
  },
  {
    "slug": "gundam-vol3",
    "titleSlug": "kidou-senshi-gundam-vol-3-a-baoa-qu",
    "title": "Kidou Senshi Gundam Vol. 3: A Baoa Qu",
    "publisher": "Bandai",
    "wave": "W3B",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "Mecha Action / Strategy",
    "codec": "uncompressed",
    "tileLayout": "4bpp-planar",
    "textEngine": "Shift-JIS + dictionary-compressed script (202 strings) + Nano Banana metallic crimson logo",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx",
      "nano-banana-logo"
    ],
    "retailRom": {
      "sha256": "b60511cd6dcac1a9a7e8ed4775ee3e8426b0982e1fd5646398f7dd579e35cbfd",
      "crc32": "a9f5bf54",
      "mapper": "2001",
      "saveDefId": "Kidou_Senshi_Gundam_Vol_3_-_A_Baoa_Qu_Japan"
    },
    "patch": {
      "file": "gundam-vol3_en.bps",
      "sizeBytes": 10705,
      "sourceCrc32": "a9f5bf54",
      "targetCrc32": "5ea3fd4c",
      "patchCrc32": "ffa7bd57",
      "path": "guides/translation/gundam-vol3/gundam-vol3_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana Crimson Logo)",
        "before": "guides/translation/gundam-vol3/before_01.png",
        "after": "guides/translation/gundam-vol3/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Briefing Dialogue 1 (Frau Bow)",
        "before": "guides/translation/gundam-vol3/before_02.png",
        "after": "guides/translation/gundam-vol3/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "Briefing Dialogue 3",
        "before": "guides/translation/gundam-vol3/before_03.png",
        "after": "guides/translation/gundam-vol3/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "Mission Narration",
        "before": "guides/translation/gundam-vol3/before_04.png",
        "after": "guides/translation/gundam-vol3/after_04.png",
        "width": 237,
        "height": 144
      }
    ]
  },
  {
    "slug": "wizardry-1",
    "titleSlug": "wizardry-scenario-1-proving-grounds-of-the-mad-overlord",
    "title": "Wizardry Scenario 1: Proving Grounds of the Mad Overlord",
    "publisher": "Bandai",
    "wave": "W3B",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "1st-Person Dungeon RPG",
    "codec": "uncompressed",
    "tileLayout": "4bpp-packed",
    "textEngine": "Shift-JIS (135 strings) + rendered UI kanji tiles via replace-batch",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx"
    ],
    "retailRom": {
      "sha256": "db323701819927473e4f8d3c732fa2b843ba6b8b260bfe454d92d82f7d537ff5",
      "crc32": "15e55706",
      "mapper": "2001",
      "saveDefId": "Wizardry_Scenario_1_-_Proving_Grounds_of_the_Mad_Overlord_Japan"
    },
    "patch": {
      "file": "wizardry-1_en.bps",
      "sizeBytes": 4488,
      "sourceCrc32": "15e55706",
      "targetCrc32": "67574501",
      "patchCrc32": "77c77638",
      "path": "guides/translation/wizardry-1/wizardry-1_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen",
        "before": "guides/translation/wizardry-1/before_01.png",
        "after": "guides/translation/wizardry-1/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Castle Hub Menu",
        "before": "guides/translation/wizardry-1/before_02.png",
        "after": "guides/translation/wizardry-1/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "Boltac's Trading Post",
        "before": "guides/translation/wizardry-1/before_03.png",
        "after": "guides/translation/wizardry-1/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "3D Dungeon Exploration",
        "before": "guides/translation/wizardry-1/before_04.png",
        "after": "guides/translation/wizardry-1/after_04.png",
        "width": 237,
        "height": 144
      }
    ]
  },
  {
    "slug": "senkaiden-ni",
    "titleSlug": "senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori",
    "title": "Senkaiden Ni: TV Animation Senkaiden Houshin Engi Yori",
    "publisher": "Bandai",
    "wave": "W3B",
    "hardware": "color",
    "orientation": "horizontal",
    "genre": "Turn-Based SRPG",
    "codec": "ws-planar-rle",
    "tileLayout": "4bpp-planar + 2bpp-planar",
    "textEngine": "Shift-JIS (134 strings) + Nano Banana title logo + ws-planar-rle compressed graphics",
    "isHalfWidthFlagship": false,
    "densityGain": null,
    "techniques": [
      "text-gfx",
      "nano-banana-logo"
    ],
    "retailRom": {
      "sha256": "c420f7152a080c88bc7b749868dcb781c14fc333a1e93d934de8bde0afa5d2db",
      "crc32": "9f35d00f",
      "mapper": "2001",
      "saveDefId": "Senkaiden_Ni_-_TV_Animation_Senkaiden_Houshin_Engi_Yori_Japan"
    },
    "patch": {
      "file": "senkaiden-ni_en.bps",
      "sizeBytes": 7686,
      "sourceCrc32": "9f35d00f",
      "targetCrc32": "162aa77e",
      "patchCrc32": "88994717",
      "path": "guides/translation/senkaiden-ni/senkaiden-ni_en.bps"
    },
    "halfWidthKit": null,
    "screenshotPairs": [
      {
        "index": 1,
        "caption": "Title Screen (Nano Banana Logo)",
        "before": "guides/translation/senkaiden-ni/before_01.png",
        "after": "guides/translation/senkaiden-ni/after_01.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 2,
        "caption": "Prologue 1",
        "before": "guides/translation/senkaiden-ni/before_02.png",
        "after": "guides/translation/senkaiden-ni/after_02.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 3,
        "caption": "Prologue 2",
        "before": "guides/translation/senkaiden-ni/before_03.png",
        "after": "guides/translation/senkaiden-ni/after_03.png",
        "width": 237,
        "height": 144
      },
      {
        "index": 4,
        "caption": "Prologue 3",
        "before": "guides/translation/senkaiden-ni/before_04.png",
        "after": "guides/translation/senkaiden-ni/after_04.png",
        "width": 237,
        "height": 144
      }
    ]
  }
];

const GUIDE_BY_SLUG = new Map<string, TranslationGuideMeta>(
  TRANSLATION_GUIDES.map((g) => [g.slug, g]),
);

const GUIDE_BY_TITLE_SLUG = new Map<string, TranslationGuideMeta>(
  TRANSLATION_GUIDES.map((g) => [g.titleSlug, g]),
);

export function getGuideBySlug(slug: string | null | undefined): TranslationGuideMeta | undefined {
  if (!slug) return undefined;
  return GUIDE_BY_SLUG.get(slug.trim().toLowerCase());
}

export function getGuideByTitleSlug(
  titleSlug: string | null | undefined,
): TranslationGuideMeta | undefined {
  if (!titleSlug) return undefined;
  return GUIDE_BY_TITLE_SLUG.get(titleSlug.trim().toLowerCase());
}
