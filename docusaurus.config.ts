import { themes as prismThemes } from 'prism-react-renderer';
import type { Config } from '@docusaurus/types';
import type * as Preset from '@docusaurus/preset-classic';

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
          routeBasePath: 'docs',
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
        docsRouteBasePath: '/docs',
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
        src: 'img/favicon.svg',
      },
      items: [
        {
          type: 'docSidebar',
          sidebarId: 'wikiSidebar',
          position: 'left',
          label: 'Docs',
        },
        {
          to: '/docs/titles/',
          label: 'Titles',
          position: 'left',
        },
        {
          to: '/docs/guides/',
          label: 'Guides',
          position: 'left',
        },
        {
          to: '/workbench',
          label: 'ROM Workbench',
          position: 'left',
          className: 'navbar-workbench-link',
        },
        {
          href: 'https://discord.gg/jidoughost',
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
            { label: 'Overview', to: '/docs/intro' },
            { label: 'Title Index', to: '/docs/titles/' },
            { label: 'Guides', to: '/docs/guides/' },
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
            { label: 'Discord', href: 'https://discord.gg/jidoughost' },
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
