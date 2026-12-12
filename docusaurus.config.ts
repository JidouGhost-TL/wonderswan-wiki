import { themes as prismThemes } from 'prism-react-renderer';
import type { Config } from '@docusaurus/types';
import type * as Preset from '@docusaurus/preset-classic';

const BASE_URL = '/wonderswan-wiki';

/**
 * Remark plugin: MDX v3 compiles raw HTML <a>/<img>/<source> tags written in
 * markdown directly to intrinsic JSX elements (bypassing MDXComponents).
 * Prefix root-relative href/src attributes with baseUrl so GitHub Pages
 * serves all screenshots and links under /wonderswan-wiki/ without 404s.
 */
function remarkPrefixBaseUrlHtml() {
  const TARGET_TAGS = new Set(['a', 'img', 'source']);
  const TARGET_ATTRS = new Set(['href', 'src']);

  function walk(node: any) {
    if (!node || typeof node !== 'object') return;
    if (
      (node.type === 'mdxJsxFlowElement' || node.type === 'mdxJsxTextElement') &&
      typeof node.name === 'string' &&
      TARGET_TAGS.has(node.name) &&
      Array.isArray(node.attributes)
    ) {
      for (const attr of node.attributes) {
        if (
          attr?.type === 'mdxJsxAttribute' &&
          TARGET_ATTRS.has(attr.name) &&
          typeof attr.value === 'string' &&
          attr.value.startsWith('/') &&
          !attr.value.startsWith('//') &&
          attr.value !== BASE_URL &&
          !attr.value.startsWith(`${BASE_URL}/`)
        ) {
          attr.value = `${BASE_URL}${attr.value}`;
        }
      }
    }
    if (Array.isArray(node.children)) {
      for (const child of node.children) walk(child);
    }
  }

  return (tree: any) => {
    walk(tree);
  };
}

const config: Config = {
  title: 'WonderSwan Wiki',
  tagline: 'Cleanroom WonderSwan & WonderSwan Color reverse-engineering reference, asset maps, save schemas, and in-browser ROM Workbench.',
  favicon: 'img/favicon.svg',

  url: 'https://jidoughost-tl.github.io',
  baseUrl: '/wonderswan-wiki/',

  organizationName: 'JidouGhost-TL',
  projectName: 'wonderswan-wiki',
  trailingSlash: false,

  onBrokenLinks: 'throw',

  markdown: {
    hooks: {
      onBrokenMarkdownLinks: 'throw',
    },
  },

  i18n: {
    defaultLocale: 'en',
    locales: ['en'],
  },

  presets: [
    [
      'classic',
      {
        docs: {
          sidebarPath: './sidebars.ts',
          routeBasePath: '/',
          remarkPlugins: [remarkPrefixBaseUrlHtml],
        },
        blog: false,
        theme: {
          customCss: './src/css/custom.css',
        },
      } satisfies Preset.Options,
    ],
  ],

  themes: [
    [
      '@easyops-cn/docusaurus-search-local',
      {
        hashed: true,
        indexBlog: false,
        docsRouteBasePath: '/',
        highlightSearchTermsOnTargetPage: true,
      },
    ],
  ],

  themeConfig: {
    colorMode: {
      defaultMode: 'dark',
      disableSwitch: false,
      respectPrefersColorScheme: false,
    },
    navbar: {
      title: 'WonderSwan Wiki',
      logo: {
        alt: 'WonderSwan Wiki',
        src: 'img/wonderswan-logo.svg',
      },
      items: [
        {
          type: 'docSidebar',
          sidebarId: 'wikiSidebar',
          position: 'left',
          label: 'Docs',
        },
        {
          to: '/indexes/games',
          label: 'Titles',
          position: 'left',
        },
        {
          to: '/guides/swankit',
          label: 'Guides',
          position: 'left',
        },
        {
          to: '/guides/translation',
          label: 'Translation Guides',
          position: 'left',
        },
        {
          to: '/guides/agents',
          label: 'Agents',
          position: 'left',
        },
        {
          to: '/workbench',
          label: 'ROM Workbench',
          position: 'left',
          className: 'navbar-workbench-link',
        },
        {
          href: 'https://discord.gg/VswKtaKyhv',
          label: 'Discord',
          position: 'right',
        },
        {
          href: 'https://github.com/JidouGhost-TL/wonderswan-wiki',
          label: 'GitHub',
          position: 'right',
        },
      ],
    },
    footer: {
      style: 'dark',
      links: [
        {
          title: 'Documentation',
          items: [
            { label: 'Overview', to: '/' },
            { label: 'Title Index', to: '/indexes/games' },
            { label: 'Guides', to: '/guides/swankit' },
          ],
        },
        {
          title: 'Tools',
          items: [
            { label: 'ROM Workbench', to: '/workbench' },
            { label: 'swankit', href: 'https://github.com/JidouGhost-TL/swankit' },
          ],
        },
        {
          title: 'Community',
          items: [
            { label: 'Discord', href: 'https://discord.gg/VswKtaKyhv' },
            { label: 'GitHub', href: 'https://github.com/JidouGhost-TL/wonderswan-wiki' },
          ],
        },
      ],
      copyright: `Copyright © ${new Date().getFullYear()} JidouGhost-TL. Cleanroom documentation — zero ROMs or copyrighted assets hosted.`,
    },
    prism: {
      theme: prismThemes.github,
      darkTheme: prismThemes.dracula,
      additionalLanguages: ['json', 'bash', 'rust', 'c'],
    },
  } satisfies Preset.ThemeConfig,
};

export default config;
