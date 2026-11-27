import React from 'react';
import Layout from '@theme/Layout';
import Link from '@docusaurus/Link';

export default function HomePage(): React.ReactElement {
  return (
    <Layout
      title="WonderSwan Wiki"
      description="Cleanroom WonderSwan & WonderSwan Color reverse-engineering reference, asset maps, save schemas, and in-browser ROM Workbench."
    >
      <header className="ws-hero">
        <div style={{ maxWidth: 820, margin: '0 auto' }}>
          <span className="ws-badge ws-badge--ok" style={{ marginBottom: '0.85rem' }}>
            Cleanroom Reference &middot; 0 Bytes Uploaded
          </span>
          <h1 style={{ fontSize: '2.5rem', marginBottom: '0.75rem' }}>WonderSwan Wiki</h1>
          <p className="ws-muted" style={{ fontSize: '1.08rem', marginBottom: '1.5rem' }}>
            Structured asset maps, 64 KiB ROM coverage heatmaps, save-format schemas, and verified
            IPS micro-patches for WonderSwan &amp; WonderSwan Color — paired with a 100% local
            WebAssembly ROM Workbench.
          </p>
          <div style={{ display: 'flex', justifyContent: 'center', gap: '0.75rem', flexWrap: 'wrap' }}>
            <Link className="ws-btn ws-btn--primary" to="/workbench">
              Launch ROM Workbench
            </Link>
            <Link className="ws-btn" to="/docs/titles/">
              Browse Titles
            </Link>
            <Link className="ws-btn" to="/docs/guides/">
              Read Guides
            </Link>
          </div>
        </div>

        <div className="ws-hero-grid">
          <div className="ws-card">
            <h3 className="ws-card-title">ROM Overview &amp; Bank Maps</h3>
            <p className="ws-muted" style={{ fontSize: '0.88rem', marginTop: '0.4rem', marginBottom: 0 }}>
              Instant SHA-256 title matching, header metadata inspection, and interactive 64 KiB
              bank-by-bank coverage heatmaps.
            </p>
          </div>
          <div className="ws-card">
            <h3 className="ws-card-title">Live Asset Browser &amp; Exporter</h3>
            <p className="ws-muted" style={{ fontSize: '0.88rem', marginTop: '0.4rem', marginBottom: 0 }}>
              Render tiles and tilemaps with live ROM palettes, play PCM/RLE-PCM audio as WAV,
              decompress streams, and batch-export to ZIP.
            </p>
          </div>
          <div className="ws-card">
            <h3 className="ws-card-title">142-Title Save Editor</h3>
            <p className="ws-muted" style={{ fontSize: '0.88rem', marginTop: '0.4rem', marginBottom: 0 }}>
              Edit SRAM and EEPROM fields with typed controls and automatic checksum &amp;
              copy-group mirror repair.
            </p>
          </div>
          <div className="ws-card">
            <h3 className="ws-card-title">In-Browser IPS Patcher</h3>
            <p className="ws-muted" style={{ fontSize: '0.88rem', marginTop: '0.4rem', marginBottom: 0 }}>
              Apply curated debug-menu or modding IPS patches, or swap mapped assets live and
              export a shareable <code>.ips</code> diff.
            </p>
          </div>
        </div>
      </header>
    </Layout>
  );
}
