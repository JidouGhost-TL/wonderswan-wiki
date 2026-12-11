import React, { useMemo, useState } from 'react';
import Link from '@docusaurus/Link';
import useBaseUrl from '@docusaurus/useBaseUrl';
import {
  TRANSLATION_GUIDES,
  type GuideHardware,
  type TranslationGuideMeta,
} from '../../data/translationGuides';

type HardwareFilter = 'all' | GuideHardware;
type TechniqueFilter = 'all' | 'color-dx' | 'hwf' | 'nano-banana-logo' | 'text-gfx';

function GuideCard({
  guide,
  globalShowBefore,
}: {
  guide: TranslationGuideMeta;
  globalShowBefore: boolean;
}): React.ReactElement {
  const baseUrl = useBaseUrl('/');
  const [hoverBefore, setHoverBefore] = useState(false);
  const [localToggle, setLocalToggle] = useState(false);

  const pair = guide.screenshotPairs[0];
  const showingBefore = globalShowBefore ? !localToggle : localToggle || hoverBefore;
  const imgRelPath = pair ? (showingBefore ? pair.before : pair.after) : null;
  const imgSrc = imgRelPath ? `${baseUrl.replace(/\/+$/, '')}/${imgRelPath.replace(/^\/+/, '')}` : '';
  const isVertical = guide.orientation === 'vertical';

  return (
    <article className="ws-guide-card">
      {pair && (
        <div
          className={`ws-guide-card__thumb ${isVertical ? 'ws-guide-card__thumb--vertical' : ''}`}
          onMouseEnter={() => setHoverBefore(true)}
          onMouseLeave={() => setHoverBefore(false)}
        >
          <Link to={`/guides/translation/${guide.slug}`} className="ws-guide-card__img-link">
            <img
              src={imgSrc}
              alt={`${guide.title} — ${showingBefore ? 'Before (JP)' : 'After (EN)'}`}
              width={pair.width}
              height={pair.height}
              loading="lazy"
              className="ws-pixel-img"
            />
          </Link>
          <button
            type="button"
            className="ws-guide-card__ba-pill"
            aria-label={`Toggle before/after preview for ${guide.title}`}
            onClick={(e) => {
              e.preventDefault();
              e.stopPropagation();
              setLocalToggle((v) => !v);
            }}
          >
            {showingBefore ? 'JP Original' : 'EN Patched'}
          </button>
          {guide.isHalfWidthFlagship && (
            <span className="ws-guide-card__flagship-pill">
              {guide.techniques.includes('color-dx')
                ? 'Mono → Color DX'
                : guide.techniques.includes('vwf')
                  ? 'VWF ASM'
                  : 'HWF ASM'}
            </span>
          )}
        </div>
      )}

      <div className="ws-guide-card__body">
        <div className="ws-guide-card__meta">
          <span className={`ws-badge ${guide.hardware === 'color' ? 'ws-badge--info' : 'ws-badge--muted'}`}>
            {guide.hardware === 'color' ? 'WSC Color' : 'WS Mono'}
          </span>
          {guide.techniques.includes('color-dx') && (
            <span className="ws-badge ws-badge--info">Mono → Color DX</span>
          )}
          <span className="ws-badge ws-badge--muted">{guide.codec}</span>
          {guide.densityGain && (
            <span className="ws-badge ws-badge--ok">{guide.densityGain}</span>
          )}
        </div>

        <h3 className="ws-guide-card__title">
          <Link to={`/guides/translation/${guide.slug}`}>{guide.title}</Link>
        </h3>

        <div className="ws-guide-card__sub">
          {guide.publisher} &middot; {guide.genre} &middot; {guide.orientation === 'vertical' ? 'Vertical' : 'Horizontal'}
        </div>

        <p className="ws-guide-card__engine">{guide.textEngine}</p>

        <div className="ws-guide-card__actions">
          <Link className="ws-btn ws-btn--primary ws-btn--sm" to={`/guides/translation/${guide.slug}`}>
            Read Guide &rarr;
          </Link>
          <Link
            className="ws-btn ws-btn--sm"
            to={`/workbench?title=${encodeURIComponent(guide.titleSlug)}&tab=patcher&example=${encodeURIComponent(guide.slug)}`}
          >
            Workbench
          </Link>
        </div>
      </div>
    </article>
  );
}

export default function TranslationGuideGallery(): React.ReactElement {
  const [hardware, setHardware] = useState<HardwareFilter>('all');
  const [technique, setTechnique] = useState<TechniqueFilter>('all');
  const [codec, setCodec] = useState<string>('all');
  const [search, setSearch] = useState<string>('');
  const [globalShowBefore, setGlobalShowBefore] = useState<boolean>(false);

  const codecs = useMemo(() => {
    const set = new Set<string>();
    for (const g of TRANSLATION_GUIDES) {
      set.add(g.codec);
    }
    return Array.from(set).sort();
  }, []);

  const filtered = useMemo(() => {
    const q = search.trim().toLowerCase();
    return TRANSLATION_GUIDES.filter((g) => {
      if (hardware !== 'all' && g.hardware !== hardware) return false;
      if (codec !== 'all' && g.codec !== codec) return false;
      if (technique === 'color-dx' && !g.techniques.includes('color-dx')) return false;
      if (technique === 'hwf' && !g.isHalfWidthFlagship) return false;
      if (technique === 'nano-banana-logo' && !g.techniques.includes('nano-banana-logo')) {
        return false;
      }
      if (technique === 'text-gfx' && !g.techniques.includes('text-gfx')) return false;
      if (q) {
        const hay = `${g.title} ${g.slug} ${g.publisher} ${g.genre} ${g.codec} ${g.textEngine}`.toLowerCase();
        if (!hay.includes(q)) return false;
      }
      return true;
    });
  }, [codec, hardware, search, technique]);

  return (
    <div className="ws-guide-gallery">
      <div className="ws-card ws-guide-filters" aria-label="Filter translation guides">
        <div className="ws-guide-filters__row">
          <div className="ws-guide-filters__group" role="group" aria-label="Hardware filter">
            {(
              [
                ['all', 'All Hardware'],
                ['mono', 'WS Mono'],
                ['color', 'WSC Color'],
              ] as Array<[HardwareFilter, string]>
            ).map(([val, label]) => (
              <button
                key={val}
                type="button"
                className={`ws-btn ws-btn--sm ${hardware === val ? 'ws-btn--primary' : ''}`}
                onClick={() => setHardware(val)}
              >
                {label}
              </button>
            ))}
          </div>

          <div className="ws-guide-filters__group" role="group" aria-label="Technique filter">
            {(
              [
                ['all', 'All Techniques'],
                ['color-dx', 'Mono → Color DX'],
                ['hwf', 'VWF & Half-Width ASM'],
                ['nano-banana-logo', 'Nano Banana Logo'],
                ['text-gfx', 'Text + Graphics'],
              ] as Array<[TechniqueFilter, string]>
            ).map(([val, label]) => (
              <button
                key={val}
                type="button"
                className={`ws-btn ws-btn--sm ${technique === val ? 'ws-btn--primary' : ''}`}
                onClick={() => setTechnique(val)}
              >
                {label}
              </button>
            ))}
          </div>
        </div>

        <div className="ws-guide-filters__row">
          <label className="ws-inspector-field">
            Codec:
            <select
              className="ws-select"
              aria-label="Filter by compression codec"
              value={codec}
              onChange={(e) => setCodec(e.target.value)}
            >
              <option value="all">All Codecs ({codecs.length})</option>
              {codecs.map((c) => (
                <option key={c} value={c}>
                  {c}
                </option>
              ))}
            </select>
          </label>

          <input
            type="search"
            className="ws-input"
            aria-label="Search translation guides"
            placeholder="Search title, publisher, codec, engine..."
            style={{ flex: '1 1 220px', minWidth: 180 }}
            value={search}
            onChange={(e) => setSearch(e.target.value)}
          />

          <button
            type="button"
            className="ws-btn ws-btn--sm"
            onClick={() => setGlobalShowBefore((v) => !v)}
          >
            Preview: {globalShowBefore ? 'Before (JP)' : 'After (EN)'}
          </button>

          <span className="ws-muted" style={{ fontSize: '0.82rem' }}>
            Showing {filtered.length} of {TRANSLATION_GUIDES.length} guides
          </span>
        </div>
      </div>

      {filtered.length === 0 ? (
        <div className="ws-card" style={{ textAlign: 'center', padding: '1.75rem' }}>
          <p className="ws-muted" style={{ marginBottom: '0.75rem' }}>
            No translation guides match the current filters.
          </p>
          <button
            type="button"
            className="ws-btn ws-btn--sm"
            onClick={() => {
              setHardware('all');
              setTechnique('all');
              setCodec('all');
              setSearch('');
            }}
          >
            Reset Filters
          </button>
        </div>
      ) : (
        <div className="ws-guide-grid">
          {filtered.map((g) => (
            <GuideCard key={g.slug} guide={g} globalShowBefore={globalShowBefore} />
          ))}
        </div>
      )}
    </div>
  );
}
