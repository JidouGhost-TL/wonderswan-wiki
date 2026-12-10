import React from 'react';
import Link from '@docusaurus/Link';
import { getGuideBySlug, type TranslationGuideMeta } from '../../data/translationGuides';

export interface GuideSpecsProps {
  slug?: string;
  guide?: TranslationGuideMeta;
}

export default function GuideSpecs({ slug, guide: guideProp }: GuideSpecsProps): React.ReactElement {
  const guide = guideProp ?? getGuideBySlug(slug);
  if (!guide) {
    return <></>;
  }

  return (
    <div className="ws-card ws-guide-specs">
      <div className="ws-card-header">
        <h3 className="ws-card-title">Technical Specifications</h3>
        <div style={{ display: 'flex', gap: '0.45rem', flexWrap: 'wrap' }}>
          <Link className="ws-btn ws-btn--sm" to={`/titles/${guide.titleSlug}`}>
            Title Database Page &rarr;
          </Link>
          <Link
            className="ws-btn ws-btn--sm"
            to={`/workbench?title=${encodeURIComponent(guide.titleSlug)}`}
          >
            Inspect in Workbench
          </Link>
        </div>
      </div>

      <div className="ws-table-wrap">
        <table className="ws-table ws-guide-specs__table">
          <tbody>
            <tr>
              <th>Hardware</th>
              <td>
                <span className={`ws-badge ${guide.hardware === 'color' ? 'ws-badge--info' : 'ws-badge--muted'}`}>
                  {guide.hardware === 'color' ? 'WonderSwan Color (WSC)' : 'WonderSwan (Mono)'}
                </span>{' '}
                &middot; {guide.orientation === 'vertical' ? 'Vertical (Tate)' : 'Horizontal'}
              </td>
            </tr>
            <tr>
              <th>Publisher / Genre</th>
              <td>
                {guide.publisher} &middot; {guide.genre}
              </td>
            </tr>
            <tr>
              <th>Graphics Codec</th>
              <td className="ws-mono">
                {guide.codec} <span className="ws-muted">({guide.tileLayout})</span>
              </td>
            </tr>
            <tr>
              <th>Text Engine</th>
              <td>{guide.textEngine}</td>
            </tr>
            {guide.densityGain && (
              <tr>
                <th>Text Density Gain</th>
                <td>
                  <span className="ws-badge ws-badge--ok">{guide.densityGain}</span>
                </td>
              </tr>
            )}
            <tr>
              <th>Retail ROM CRC32</th>
              <td className="ws-mono">
                <code>{guide.retailRom.crc32}</code>{' '}
                <span className="ws-muted">(Mapper {guide.retailRom.mapper})</span>
              </td>
            </tr>
            <tr>
              <th>Retail ROM SHA-256</th>
              <td className="ws-mono" style={{ wordBreak: 'break-all', fontSize: '0.78rem' }}>
                <code>{guide.retailRom.sha256}</code>
              </td>
            </tr>
            <tr>
              <th>Demo Patch (.bps)</th>
              <td className="ws-mono" style={{ fontSize: '0.8rem' }}>
                <code>{guide.patch.file}</code> ({guide.patch.sizeBytes.toLocaleString()} B &middot;
                target CRC32 <code>{guide.patch.targetCrc32}</code>)
              </td>
            </tr>
          </tbody>
        </table>
      </div>
    </div>
  );
}
