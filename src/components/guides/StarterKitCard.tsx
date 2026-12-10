import React, { useMemo } from 'react';
import Link from '@docusaurus/Link';
import useBaseUrl from '@docusaurus/useBaseUrl';
import { getGuideBySlug, type TranslationGuideMeta } from '../../data/translationGuides';
import { formatBytes } from '../../lib/download';
import type { CuratedPatchInfo } from '../../lib/dataClient';
import QuickPatchButton from '../mdx/QuickPatchButton';

export interface StarterKitCardProps {
  slug?: string;
  guide?: TranslationGuideMeta;
}

export default function StarterKitCard({
  slug,
  guide: guideProp,
}: StarterKitCardProps): React.ReactElement {
  const baseUrl = useBaseUrl('/');
  const guide = guideProp ?? getGuideBySlug(slug);

  const quickPatches = useMemo<CuratedPatchInfo[]>(() => {
    if (!guide) return [];
    const list: CuratedPatchInfo[] = [
      {
        name: guide.patch.file,
        file: guide.patch.path,
        description: `Full demo translation (${formatBytes(guide.patch.sizeBytes)}, source CRC32 ${guide.patch.sourceCrc32})`,
      },
    ];
    if (guide.halfWidthKit) {
      list.push({
        name: guide.halfWidthKit.hookBps.file,
        file: guide.halfWidthKit.hookBps.path,
        description: `ASM hook & font only (${formatBytes(guide.halfWidthKit.hookBps.sizeBytes)}, source CRC32 ${guide.halfWidthKit.hookBps.sourceCrc32})`,
      });
    }
    return list;
  }, [guide]);

  if (!guide) {
    return <></>;
  }

  const cleanBase = baseUrl.replace(/\/+$/, '');
  const hrefFor = (relPath: string) => `${cleanBase}/${relPath.replace(/^\/+/, '')}`;
  const kit = guide.halfWidthKit;

  const workbenchUrl = `/workbench?title=${encodeURIComponent(guide.titleSlug)}&tab=patcher&example=${encodeURIComponent(guide.slug)}`;

  return (
    <div className="ws-starter-kit">
      <div className="ws-card">
        <div className="ws-card-header">
          <div>
            <h3 className="ws-card-title">Translation Starter Kit</h3>
            <div className="ws-muted" style={{ fontSize: '0.82rem' }}>
              Download clean patch &amp; ASM files or pre-load directly into the ROM Workbench.
              Requires your own retail Japanese ROM dump (CRC32 <code>{guide.retailRom.crc32}</code>).
            </div>
          </div>
          <Link className="ws-btn ws-btn--primary" to={workbenchUrl}>
            Load in Workbench &rarr;
          </Link>
        </div>

        <div className="ws-starter-kit__downloads">
          <a
            className="ws-btn ws-btn--sm"
            href={hrefFor(guide.patch.path)}
            download={guide.patch.file}
          >
            Download Demo Patch ({guide.patch.file}, {formatBytes(guide.patch.sizeBytes)})
          </a>

          {kit && (
            <>
              <a
                className="ws-btn ws-btn--sm"
                href={hrefFor(kit.codeMod.path)}
                download={kit.codeMod.file}
              >
                Download {kit.codeMod.file} ({kit.codeMod.hunkCount} hunks,{' '}
                {formatBytes(kit.codeMod.totalPatchedBytes)})
              </a>
              <a
                className="ws-btn ws-btn--sm"
                href={hrefFor(kit.hookAsm.path)}
                download={kit.hookAsm.file}
              >
                Download {kit.hookAsm.file} ({kit.hookAsm.lines} lines)
              </a>
              <a
                className="ws-btn ws-btn--sm"
                href={hrefFor(kit.hookBps.path)}
                download={kit.hookBps.file}
              >
                Download Hook-Only {kit.hookBps.file} ({formatBytes(kit.hookBps.sizeBytes)})
              </a>
            </>
          )}
        </div>
      </div>

      <QuickPatchButton slug={guide.titleSlug} patches={quickPatches} />
    </div>
  );
}
