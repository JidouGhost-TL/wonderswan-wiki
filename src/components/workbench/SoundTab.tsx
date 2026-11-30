import React, { useEffect, useMemo, useRef, useState } from 'react';
import { getAssetEntries, getEntryKind, type AssetMapEntry } from '../../lib/dataClient';
import { downloadBytes, formatBytes, formatHex } from '../../lib/download';
import type { SoundTrackInfo } from '../../lib/swankitWasm';
import { useRomSession } from './RomSessionContext';

type TrackFilter = 'all' | 'bgm' | 'sfx';

const DURATION_OPTIONS = [15, 30, 60, 120] as const;

function isAudioAssetEntry(entry: AssetMapEntry): boolean {
  const mapping = (entry as Record<string, unknown>).mapping as
    | { inner_format?: string; params?: { inner_format?: string } }
    | undefined;
  const inner = String(mapping?.inner_format ?? mapping?.params?.inner_format ?? '')
    .trim()
    .toLowerCase();
  if (
    inner === 'pcm' ||
    inner === 'audio' ||
    inner === 'music' ||
    inner === 'sfx' ||
    inner.startsWith('ws.audio.') ||
    inner.startsWith('ws.pcm.') ||
    inner.startsWith('music-')
  ) {
    return true;
  }
  const k = getEntryKind(entry).toLowerCase();
  return (
    k.startsWith('ws.audio.') ||
    k.startsWith('ws.pcm.') ||
    k.includes('pcm') ||
    k.includes('dpcm') ||
    k.includes('audio') ||
    k.includes('sound')
  );
}

function formatDuration(seconds: number): string {
  if (!Number.isFinite(seconds) || seconds <= 0) return '--:--';
  const total = Math.round(seconds);
  const mins = Math.floor(total / 60);
  const secs = total % 60;
  return `${mins}:${secs.toString().padStart(2, '0')}`;
}

export default function SoundTab(): React.ReactElement {
  const {
    wasm,
    romBytes,
    romName,
    activeSlug,
    assetMapDoc,
    soundDiscovery,
    soundDiscoveryError,
    soundScanning,
    setActiveTab,
    setSelectedEntryId,
    setAssetKindFilterHint,
  } = useRomSession();

  const [filter, setFilter] = useState<TrackFilter>('all');
  const [query, setQuery] = useState('');
  const [durationSeconds, setDurationSeconds] = useState<number>(30);
  const [selectedTrackIdx, setSelectedTrackIdx] = useState<number | null>(null);
  const [renderingTrackIdx, setRenderingTrackIdx] = useState<number | null>(null);
  const [renderError, setRenderError] = useState<string | null>(null);
  const [activeWavBytes, setActiveWavBytes] = useState<Uint8Array | null>(null);
  const [activeTrack, setActiveTrack] = useState<SoundTrackInfo | null>(null);
  const [audioUrl, setAudioUrl] = useState<string | null>(null);

  const audioUrlRef = useRef<string | null>(null);
  const renderSeqRef = useRef(0);

  const audioAssetEntries = useMemo(
    () => getAssetEntries(assetMapDoc).filter(isAudioAssetEntry),
    [assetMapDoc],
  );

  const tracks = soundDiscovery?.tracks ?? [];
  const bgmCount = useMemo(
    () => tracks.filter((t) => t.kind.toLowerCase() === 'bgm').length,
    [tracks],
  );
  const sfxCount = useMemo(
    () => tracks.filter((t) => t.kind.toLowerCase() === 'sfx').length,
    [tracks],
  );

  const filteredTracks = useMemo(() => {
    const q = query.trim().toLowerCase();
    return tracks.filter((t) => {
      if (filter !== 'all' && t.kind.toLowerCase() !== filter) return false;
      if (!q) return true;
      return (
        t.name.toLowerCase().includes(q) ||
        String(t.index).includes(q) ||
        formatHex(t.offset).toLowerCase().includes(q)
      );
    });
  }, [filter, query, tracks]);

  // Revoke audio blob URL on unmount or ROM change
  useEffect(() => {
    return () => {
      if (audioUrlRef.current) {
        URL.revokeObjectURL(audioUrlRef.current);
        audioUrlRef.current = null;
      }
    };
  }, []);

  useEffect(() => {
    renderSeqRef.current += 1;
    if (audioUrlRef.current) {
      URL.revokeObjectURL(audioUrlRef.current);
      audioUrlRef.current = null;
    }
    setAudioUrl(null);
    setActiveWavBytes(null);
    setActiveTrack(null);
    setSelectedTrackIdx(null);
    setRenderingTrackIdx(null);
    setRenderError(null);
    setFilter('all');
    setQuery('');
  }, [romBytes]);

  const handlePlayTrack = async (track: SoundTrackInfo, overrideDuration?: number) => {
    if (!wasm || !romBytes) return;
    const seq = ++renderSeqRef.current;
    const secs = overrideDuration ?? durationSeconds;
    setSelectedTrackIdx(track.index);
    setRenderingTrackIdx(track.index);
    setRenderError(null);

    // Yield a frame so React paints "Rendering..." and disables buttons before sync WASM work
    await new Promise<void>((resolve) =>
      requestAnimationFrame(() => {
        setTimeout(resolve, 0);
      }),
    );
    if (seq !== renderSeqRef.current) return;

    try {
      const wav = wasm.render_sound_track_wav(romBytes, track.index, secs);
      if (seq !== renderSeqRef.current) return;
      if (audioUrlRef.current) {
        URL.revokeObjectURL(audioUrlRef.current);
        audioUrlRef.current = null;
      }
      const copy = new Uint8Array(wav.byteLength);
      copy.set(wav);
      const url = URL.createObjectURL(new Blob([copy], { type: 'audio/wav' }));
      audioUrlRef.current = url;
      setAudioUrl(url);
      setActiveWavBytes(wav);
      setActiveTrack(track);
    } catch (err) {
      if (seq !== renderSeqRef.current) return;
      if (audioUrlRef.current) {
        URL.revokeObjectURL(audioUrlRef.current);
        audioUrlRef.current = null;
      }
      setAudioUrl(null);
      setActiveWavBytes(null);
      setActiveTrack(null);
      setRenderError(err instanceof Error ? err.message : String(err));
    } finally {
      if (seq === renderSeqRef.current) {
        setRenderingTrackIdx(null);
      }
    }
  };

  const handleDownloadWav = () => {
    if (!activeWavBytes || !activeTrack) return;
    const prefix = activeSlug || (romName ? romName.replace(/\.[^.]+$/, '') : 'wonderswan');
    const safeName = activeTrack.name.replace(/[^a-zA-Z0-9._-]+/g, '_');
    downloadBytes(
      activeWavBytes,
      `${prefix}-track-${String(activeTrack.index).padStart(2, '0')}-${safeName}.wav`,
      'audio/wav',
    );
  };

  const handleJumpToAudioAssets = (entryId?: string) => {
    setAssetKindFilterHint('pcm');
    if (entryId) {
      setSelectedEntryId(entryId);
    } else if (audioAssetEntries.length > 0) {
      setSelectedEntryId(audioAssetEntries[0].id);
    }
    setActiveTab('assets');
  };

  if (!romBytes) {
    return (
      <div className="ws-card">
        <div className="ws-card-header">
          <h3 className="ws-card-title">WonderSwan BGM &amp; Sound Synthesizer</h3>
          <span className="ws-badge ws-badge--info">16-bit Stereo 24 kHz PCM WAV</span>
        </div>
        <p className="ws-muted" style={{ marginBottom: '0.5rem', fontSize: '0.9rem' }}>
          Drop a <code>.ws</code> or <code>.wsc</code> ROM in the bar above to auto-detect supported
          WonderSwan SDK sound drivers and synthesize BGM &amp; SFX tracks directly in your browser.
        </p>
        <p className="ws-muted" style={{ margin: 0, fontSize: '0.82rem' }}>
          All synthesis runs locally via WebAssembly (4-channel wavetable + noise). Zero bytes leave
          your machine.
        </p>
      </div>
    );
  }

  if (soundScanning) {
    return (
      <div className="ws-card">
        <h3 className="ws-card-title">Scanning ROM for Sound Drivers...</h3>
        <p className="ws-muted" style={{ marginTop: '0.4rem', marginBottom: 0 }}>
          Inspecting {romName ?? 'loaded ROM'} for WonderSwan SDK sound tables...
        </p>
      </div>
    );
  }

  if (!soundDiscovery || tracks.length === 0) {
    return (
      <div className="ws-card">
        <div className="ws-card-header">
          <h3 className="ws-card-title">No Supported SDK Sound Driver Auto-Detected</h3>
          <span className="ws-badge ws-badge--warn">Custom / Unrecognized Driver</span>
        </div>
        <p className="ws-muted" style={{ fontSize: '0.9rem', marginBottom: '0.65rem' }}>
          The browser synthesizer currently auto-detects and renders{' '}
          <strong>Bandai / Koto WonderSwan SDK</strong> sequenced sound drivers (4-channel wavetable
          + noise BGM/SFX tables). Titles using custom third-party drivers or streamed PCM/DPCM
          audio are not yet auto-synthesized here.
        </p>
        {soundDiscoveryError && (
          <div
            className="ws-mono ws-muted"
            style={{
              fontSize: '0.78rem',
              padding: '0.5rem 0.7rem',
              borderRadius: 6,
              background: 'var(--ws-surface-0)',
              border: '1px solid var(--ws-border)',
              marginBottom: '0.75rem',
            }}
          >
            Scanner detail: {soundDiscoveryError}
          </div>
        )}
        {audioAssetEntries.length > 0 && (
          <div
            style={{
              padding: '0.75rem',
              borderRadius: 8,
              background: 'var(--ws-surface-2)',
              border: '1px solid var(--ws-border)',
            }}
          >
            <div style={{ fontWeight: 600, fontSize: '0.88rem', marginBottom: '0.4rem' }}>
              Mapped PCM / DPCM Audio Assets Available ({audioAssetEntries.length})
            </div>
            <p className="ws-muted" style={{ fontSize: '0.82rem', marginBottom: '0.6rem' }}>
              This title has mapped audio entries (<code>ws.pcm.*</code> / <code>ws.audio.*</code> /{' '}
              <code>ws.codec.dpcm-*</code>) that you can play and export as WAV in the Asset
              Browser:
            </p>
            <div style={{ display: 'flex', gap: '0.45rem', flexWrap: 'wrap' }}>
              <button
                type="button"
                className="ws-btn ws-btn--primary ws-btn--sm"
                onClick={() => handleJumpToAudioAssets()}
              >
                Open Audio Assets in Asset Browser
              </button>
              {audioAssetEntries.slice(0, 4).map((entry) => (
                <button
                  key={entry.id}
                  type="button"
                  className="ws-btn ws-btn--sm ws-mono"
                  onClick={() => handleJumpToAudioAssets(entry.id)}
                >
                  {entry.id}
                </button>
              ))}
            </div>
          </div>
        )}
      </div>
    );
  }

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem' }}>
      {/* Driver Summary + Active Player */}
      <div className="ws-card" style={{ marginBottom: 0 }}>
        <div className="ws-card-header">
          <div>
            <h3 className="ws-card-title">WonderSwan Sound Synthesizer</h3>
            <div className="ws-muted" style={{ fontSize: '0.82rem', marginTop: '0.15rem' }}>
              Driver: <span className="ws-mono">{soundDiscovery.driver_label}</span> &middot; Data
              Seg <span className="ws-mono">{formatHex(soundDiscovery.data_segment, 4)}</span>{' '}
              (ROM <span className="ws-mono">{formatHex(soundDiscovery.segment_file_offset)}</span>)
            </div>
          </div>
          <div style={{ display: 'flex', gap: '0.45rem', alignItems: 'center', flexWrap: 'wrap' }}>
            <span className="ws-badge ws-badge--ok">{soundDiscovery.driver_label}</span>
            <span className="ws-badge ws-badge--info">
              {tracks.length} Tracks ({bgmCount} BGM / {sfxCount} SFX)
            </span>
          </div>
        </div>

        <div
          style={{
            display: 'flex',
            gap: '0.75rem',
            alignItems: 'center',
            flexWrap: 'wrap',
            marginBottom: activeTrack ? '0.75rem' : 0,
          }}
        >
          <label style={{ fontSize: '0.82rem', display: 'flex', alignItems: 'center', gap: 6 }}>
            Render Length:
            <select
              className="ws-select"
              value={durationSeconds}
              onChange={(e) => {
                const next = Number(e.target.value);
                setDurationSeconds(next);
                if (activeTrack) {
                  void handlePlayTrack(activeTrack, next);
                }
              }}
            >
              {DURATION_OPTIONS.map((sec) => (
                <option key={sec} value={sec}>
                  {sec}s
                </option>
              ))}
            </select>
          </label>

          {activeTrack && activeWavBytes && (
            <button
              type="button"
              className="ws-btn ws-btn--primary ws-btn--sm"
              onClick={handleDownloadWav}
            >
              Download WAV ({formatBytes(activeWavBytes.length)})
            </button>
          )}

          {audioAssetEntries.length > 0 && (
            <button
              type="button"
              className="ws-btn ws-btn--sm"
              onClick={() => handleJumpToAudioAssets()}
            >
              Mapped PCM / DPCM Assets ({audioAssetEntries.length})
            </button>
          )}
        </div>

        {renderError && (
          <div style={{ color: 'var(--ws-accent-rose)', fontSize: '0.85rem', marginBottom: '0.6rem' }}>
            Synthesis error: {renderError}
          </div>
        )}

        {activeTrack && audioUrl && (
          <div
            style={{
              padding: '0.75rem',
              borderRadius: 8,
              background: 'var(--ws-surface-2)',
              border: '1px solid var(--ws-border)',
            }}
          >
            <div
              style={{
                display: 'flex',
                justifyContent: 'space-between',
                alignItems: 'center',
                flexWrap: 'wrap',
                gap: '0.5rem',
                marginBottom: '0.45rem',
              }}
            >
              <div style={{ fontWeight: 700, fontSize: '0.9rem' }}>
                Now Playing:{' '}
                <span className="ws-mono">
                  #{activeTrack.index} {activeTrack.name}
                </span>
              </div>
              <div className="ws-muted ws-mono" style={{ fontSize: '0.78rem' }}>
                {activeTrack.kind.toUpperCase()} &middot; {activeTrack.channels} ch &middot;{' '}
                {formatHex(activeTrack.offset)} &middot; 24 kHz 16-bit Stereo
              </div>
            </div>
            <audio key={audioUrl} controls autoPlay src={audioUrl} style={{ width: '100%' }} />
          </div>
        )}
      </div>

      {/* Track List */}
      <div className="ws-card" style={{ marginBottom: 0 }}>
        <div className="ws-card-header">
          <h3 className="ws-card-title">
            Discovered Tracks ({filteredTracks.length}/{tracks.length})
          </h3>
          <div style={{ display: 'flex', gap: '0.35rem', flexWrap: 'wrap', alignItems: 'center' }}>
            {(
              [
                { id: 'all', label: `All (${tracks.length})` },
                { id: 'bgm', label: `BGM (${bgmCount})` },
                { id: 'sfx', label: `SFX (${sfxCount})` },
              ] as Array<{ id: TrackFilter; label: string }>
            ).map((pill) => (
              <button
                key={pill.id}
                type="button"
                className={`ws-btn ws-btn--sm ${filter === pill.id ? 'ws-btn--primary' : ''}`}
                onClick={() => setFilter(pill.id)}
              >
                {pill.label}
              </button>
            ))}
          </div>
        </div>

        <input
          type="search"
          className="ws-input"
          style={{ width: '100%', marginBottom: '0.65rem' }}
          placeholder="Filter tracks by name, index, or 0x offset..."
          value={query}
          onChange={(e) => setQuery(e.target.value)}
        />

        <div className="ws-entry-list" style={{ maxHeight: 460 }}>
          {filteredTracks.length === 0 ? (
            <div className="ws-muted" style={{ padding: '1rem', fontSize: '0.85rem' }}>
              No tracks match your filter.
            </div>
          ) : (
            filteredTracks.map((track) => {
              const isSelected = selectedTrackIdx === track.index;
              const isRendering = renderingTrackIdx === track.index;
              return (
                <div
                  key={track.index}
                  className={`ws-entry-row ${isSelected ? 'ws-entry-row--selected' : ''}`}
                  style={{
                    flexDirection: 'row',
                    alignItems: 'center',
                    justifyContent: 'space-between',
                    gap: '0.75rem',
                    cursor: 'default',
                  }}
                >
                  <div style={{ display: 'flex', flexDirection: 'column', gap: '0.15rem', minWidth: 0 }}>
                    <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem', flexWrap: 'wrap' }}>
                      <span className="ws-mono" style={{ fontWeight: 700, fontSize: '0.84rem' }}>
                        #{String(track.index).padStart(2, '0')} {track.name}
                      </span>
                      <span
                        className={`ws-badge ${
                          track.kind.toLowerCase() === 'bgm' ? 'ws-badge--ok' : 'ws-badge--info'
                        }`}
                      >
                        {track.kind.toUpperCase()}
                      </span>
                    </div>
                    <div className="ws-muted ws-mono" style={{ fontSize: '0.75rem' }}>
                      {formatHex(track.offset)} &middot; {track.channels} ch &middot; est.{' '}
                      {formatDuration(track.estimated_seconds)}
                    </div>
                  </div>

                  <button
                    type="button"
                    className={`ws-btn ws-btn--sm ${isSelected ? 'ws-btn--primary' : ''}`}
                    disabled={renderingTrackIdx !== null}
                    onClick={() => void handlePlayTrack(track)}
                  >
                    {isRendering ? 'Rendering...' : isSelected ? 'Replay' : 'Play'}
                  </button>
                </div>
              );
            })
          )}
        </div>
      </div>
    </div>
  );
}
