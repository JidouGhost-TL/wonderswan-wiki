import React from 'react';
import useBaseUrl from '@docusaurus/useBaseUrl';
import MDXComponents from '@theme-original/MDXComponents';
import RomCoverageMap from '@site/src/components/mdx/RomCoverageMap';
import OpenInWorkbench from '@site/src/components/mdx/OpenInWorkbench';
import GameVitals from '@site/src/components/mdx/GameVitals';
import QuickPatchButton from '@site/src/components/mdx/QuickPatchButton';
import TranslationGuideGallery from '@site/src/components/guides/TranslationGuideGallery';
import GuideHero from '@site/src/components/guides/GuideHero';
import GuideSpecs from '@site/src/components/guides/GuideSpecs';
import StarterKitCard from '@site/src/components/guides/StarterKitCard';

const STATIC_PREFIXES = ['/images/', '/patches/', '/saves/', '/formats/', '/data/', '/skills/'];

function needsBaseUrl(url: string | undefined): boolean {
  if (!url) return false;
  return STATIC_PREFIXES.some((p) => url.startsWith(p));
}

function BaseUrlImg(props: React.ImgHTMLAttributes<HTMLImageElement>): React.ReactElement {
  const resolved = useBaseUrl(props.src ?? '');
  const src = needsBaseUrl(props.src) ? resolved : props.src;
  return <img {...props} src={src} />;
}

const OriginalAnchor = MDXComponents.a as React.ComponentType<
  React.AnchorHTMLAttributes<HTMLAnchorElement>
>;

function BaseUrlAnchor(props: React.AnchorHTMLAttributes<HTMLAnchorElement>): React.ReactElement {
  const resolved = useBaseUrl(props.href ?? '');
  if (needsBaseUrl(props.href)) {
    return <a {...props} href={resolved} />;
  }
  return <OriginalAnchor {...props} />;
}

export default {
  ...MDXComponents,
  img: BaseUrlImg,
  a: BaseUrlAnchor,
  RomCoverageMap,
  OpenInWorkbench,
  GameVitals,
  QuickPatchButton,
  TranslationGuideGallery,
  GuideHero,
  GuideSpecs,
  StarterKitCard,
};
