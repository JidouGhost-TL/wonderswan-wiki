import React from 'react';
import Link from '@docusaurus/Link';
import { getGuideByTitleSlug } from '../../data/translationGuides';
import GameVitals from './GameVitals';

export interface OpenInWorkbenchProps {
  slug?: string;
  offset?: string;
  label?: string;
}

export default function OpenInWorkbench({
  slug,
  offset,
  label,
}: OpenInWorkbenchProps): React.ReactElement {
  const params = new URLSearchParams();
  if (slug) params.set('title', slug);
  if (offset) params.set('offset', offset);
  const query = params.toString();
  const to = query ? `/workbench?${query}` : '/workbench';
  const guide = getGuideByTitleSlug(slug);

  return (
    <>
      <div style={{ margin: '0.85rem 0', display: 'flex', gap: '0.6rem', flexWrap: 'wrap', alignItems: 'center' }}>
        <Link className="ws-btn ws-btn--primary" to={to}>
          {label ?? (slug ? `Open ${slug} in ROM Workbench` : 'Open ROM Workbench')}
        </Link>
        {guide && (
          <Link className="ws-btn" to={`/guides/translation/${guide.slug}`}>
            Translation Starter Guide &rarr;
          </Link>
        )}
      </div>
      {slug && <GameVitals slug={slug} />}
    </>
  );
}
