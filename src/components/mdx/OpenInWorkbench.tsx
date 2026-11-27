import React from 'react';
import Link from '@docusaurus/Link';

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

  return (
    <div style={{ margin: '0.85rem 0' }}>
      <Link className="ws-btn ws-btn--primary" to={to}>
        {label ?? (slug ? `Open ${slug} in ROM Workbench` : 'Open ROM Workbench')}
      </Link>
    </div>
  );
}
