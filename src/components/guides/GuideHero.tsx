import React from 'react';
import useBaseUrl from '@docusaurus/useBaseUrl';
import { getGuideBySlug, type TranslationGuideMeta } from '../../data/translationGuides';

export interface GuideHeroProps {
  slug?: string;
  guide?: TranslationGuideMeta;
  maxPairs?: number;
}

export default function GuideHero({
  slug,
  guide: guideProp,
  maxPairs,
}: GuideHeroProps): React.ReactElement {
  const baseUrl = useBaseUrl('/');
  const guide = guideProp ?? getGuideBySlug(slug);

  if (!guide || guide.screenshotPairs.length === 0) {
    return <></>;
  }

  const pairs = maxPairs ? guide.screenshotPairs.slice(0, maxPairs) : guide.screenshotPairs;
  const cleanBase = baseUrl.replace(/\/+$/, '');
  const isVertical = guide.orientation === 'vertical';

  return (
    <section className="ws-guide-hero" aria-label={`${guide.title} before and after screenshots`}>
      <div className={`ws-guide-hero__grid ${isVertical ? 'ws-guide-hero__grid--vertical' : ''}`}>
        {pairs.map((pair) => (
          <figure key={pair.index} className="ws-guide-pair">
            <div className="ws-guide-pair__frames">
              <div className="ws-guide-pair__frame">
                <span className="ws-guide-pair__tag ws-guide-pair__tag--before">Before (JP)</span>
                <img
                  src={`${cleanBase}/${pair.before.replace(/^\/+/, '')}`}
                  alt={`${guide.title} — ${pair.caption} (Before JP)`}
                  width={pair.width * 2}
                  height={pair.height * 2}
                  loading={pair.index <= 2 ? 'eager' : 'lazy'}
                  className="ws-pixel-img ws-guide-pair__img"
                />
              </div>
              <div className="ws-guide-pair__frame">
                <span className="ws-guide-pair__tag ws-guide-pair__tag--after">After (EN)</span>
                <img
                  src={`${cleanBase}/${pair.after.replace(/^\/+/, '')}`}
                  alt={`${guide.title} — ${pair.caption} (After EN)`}
                  width={pair.width * 2}
                  height={pair.height * 2}
                  loading={pair.index <= 2 ? 'eager' : 'lazy'}
                  className="ws-pixel-img ws-guide-pair__img"
                />
              </div>
            </div>
            <figcaption className="ws-guide-pair__caption">
              <strong>#{pair.index}</strong> &mdash; {pair.caption}
            </figcaption>
          </figure>
        ))}
      </div>
    </section>
  );
}
