import React, { useDeferredValue, useEffect, useMemo, useRef, useState } from 'react';
import { getAssetEntries, getEntryKind, type AssetMapEntry } from '../../lib/dataClient';
import { downloadBytes, formatBytes, formatHex } from '../../lib/download';
import type { SoundTrackInfo } from '../../lib/swankitWasm';
import { useRomSession } from './RomSessionContext';

type TrackFilter = 'all' | 'bgm' | 'sfx';
type DurationOption = 'auto' | 15 | 30 | 60 | 120;

const FIXED_DURATION_OPTIONS = [15, 30, 60, 120] as const;
const PSG_CHANNELS = [
  { bit: 0x01, label: 'CH1' },
  { bit: 0x02, label: 'CH2' },
  { bit: 0x04, label: 'CH3' },
  { bit: 0x08, label: 'CH4' },
] as const;
const ALL_CHANNELS_MASK = 0x0f;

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

function getChannelList(channels: number[] | number | undefined): number[] {
  if (Array.isArray(channels)) {
    return channels;
  }
  if (typeof channels === 'number' && Number.isFinite(channels) && channels > 0) {
    return Array.from({ length: channels }, (_, idx) => idx);
  }
  return [];
}

function resolveDurationSeconds(option: DurationOption, track: SoundTrackInfo): number {
  if (option !== 'auto') {
    return option;
  }
  if (track.kind.toLowerCase() === 'sfx') {
    const est = Number.isFinite(track.estimated_seconds) ? track.estimated_seconds : 4;
    return Math.max(4, Math.ceil(est));
  }
  return 30;
}

function isWavSilent(wav: Uint8Array): boolean {
  if (wav.byteLength <= 44) return true;
  for (let i = 44; i < wav.byteLength; i += 1) {
    if (wav[i] !== 0) return false;
  }
  return true;
}

export default function SoundTab(): React.ReactElement {
  const {
    wasm,
    wasmLoading,
    romBytes,
    romName,
    activeSlug,
    assetMapDoc,
    soundDiscovery,
    soundDiscoveryError,
    soundScanning,
    soundScanned,
    setActiveTab,
    setSelectedEntryId,
    setAssetKindFilterHint,
  } = useRomSession();

  const [filter, setFilter] = useState<TrackFilter>('all');
  const [query, setQuery] = useState('');
  const deferredQuery = useDeferredValue(query);
  const [durationOption, setDurationOption] = useState<DurationOption>('auto');
  const [channelMask, setChannelMask] = useState<number>(ALL_CHANNELS_MASK);
  const [autoNext, setAutoNext] = useState(false);
  const [selectedTrackIdx, setSelectedTrackIdx] = useState<number | null>(null);
  const [renderingTrackIdx, setRenderingTrackIdx] = useState<number | null>(null);
  const [renderError, setRenderError] = useState<string | null>(null);
  const [activeWavBytes, setActiveWavBytes] = useState<Uint8Array | null>(null);
  const [activeWavSilent, setActiveWavSilent] = useState(false);
  const [activeTrack, setActiveTrack] = useState<SoundTrackInfo | null>(null);
  const [activeRenderedSecs, setActiveRenderedSecs] = useState<number | null>(null);
  const [activeRenderedMask, setActiveRenderedMask] = useState<number | null>(null);
  const [audioUrl, setAudioUrl] = useState<string | null>(null);

  const audioRef = useRef<HTMLAudioElement | null>(null);
  const audioUrlRef = useRef<string | null>(null);
  const renderSeqRef = useRef(0);

  const audioAssetEntries = useMemo(
    () => getAssetEntries(assetMapDoc).filter(isAudioAssetEntry),
    [assetMapDoc],
  );

  const tracks = soundDiscovery?.tracks ?? [];
  const indexPadWidth = tracks.length >= 100 ? 3 : 2;
  const formatTrackIndex = (index: number): string => String(index).padStart(indexPadWidth, '0');

  const bgmCount = useMemo(
    () => tracks.filter((t) => t.kind.toLowerCase() === 'bgm').length,
    [tracks],
  );
  const sfxCount = useMemo(
    () => tracks.filter((t) => t.kind.toLowerCase() === 'sfx').length,
    [tracks],
  );

  const filteredTracks = useMemo(() => {
    const q = deferredQuery.trim().toLowerCase();
    return tracks.filter((t) => {
      if (filter !== 'all' && t.kind.toLowerCase() !== filter) return false;
      if (!q) return true;
      return (
        t.name.toLowerCase().includes(q) ||
        String(t.index).includes(q) ||
        formatHex(t.offset).toLowerCase().includes(q)
      );
    });
  }, [deferredQuery, filter, tracks]);

  const currentFilteredPos = useMemo(() => {
    const targetIdx = activeTrack?.index ?? selectedTrackIdx;
    if (targetIdx === null) return -1;
    return filteredTracks.findIndex((t) => t.index === targetIdx);
  }, [activeTrack, filteredTracks, selectedTrackIdx]);

  // Revoke audio blob URL and invalidate in-flight renders on unmount
  useEffect(() => {
    return () => {
      renderSeqRef.current += 1;
      if (audioUrlRef.current) {
        URL.revokeObjectURL(audioUrlRef.current);
        audioUrlRef.current = null;
      }
    };
  }, []);

  // Trigger playback when audioUrl changes without remounting <audio> (preserves volume & mute state)
  useEffect(() => {
    const el = audioRef.current;
    if (!el || !audioUrl) return;
    el.load();
    const playPromise = el.play();
    if (playPromise && typeof playPromise.catch === 'function') {
      playPromise.catch(() => {
        // Ignore browser autoplay policy rejections; user can press play manually
      });
    }
  }, [audioUrl]);

  // Reset player state when loaded ROM changes
  useEffect(() => {
    renderSeqRef.current += 1;
    if (audioUrlRef.current) {
      URL.revokeObjectURL(audioUrlRef.current);
      audioUrlRef.current = null;
    }
    setAudioUrl(null);
    setActiveWavBytes(null);
    setActiveWavSilent(false);
    setActiveTrack(null);
    setActiveRenderedSecs(null);
    setActiveRenderedMask(null);
    setChannelMask(ALL_CHANNELS_MASK);
    setSelectedTrackIdx(null);
    setRenderingTrackIdx(null);
    setRenderError(null);
    setFilter('all');
    setQuery('');
  }, [romBytes]);

  const handlePlayTrack = async (
    track: SoundTrackInfo,
    overrideDuration?: DurationOption,
    overrideMask?: number,
  ) => {
    if (!wasm || !romBytes) return;
    const mode = overrideDuration ?? durationOption;
    const secs = resolveDurationSeconds(mode, track);
    const mask = (overrideMask ?? channelMask) & ALL_CHANNELS_MASK;

    // Instant replay without re-running blocking WASM synthesis when this track is already rendered
    if (
      overrideDuration === undefined &&
      overrideMask === undefined &&
      activeTrack?.index === track.index &&
      audioUrl &&
      activeRenderedSecs === secs &&
      activeRenderedMask === mask &&
      audioRef.current
    ) {
      const el = audioRef.current;
      el.currentTime = 0;
      const playPromise = el.play();
      if (playPromise && typeof playPromise.catch === 'function') {
        playPromise.catch(() => {
          // Ignore browser autoplay policy rejections
        });
      }
      return;
    }

    const seq = ++renderSeqRef.current;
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
      const fadeOutSecs = track.kind.toLowerCase() === 'sfx' ? 0.0 : 2.0;
      const wav =
        mask === ALL_CHANNELS_MASK
          ? wasm.render_sound_track_wav(romBytes, track.index, secs)
          : wasm.render_sound_track_wav_with_options(
              romBytes,
              track.index,
              secs,
              fadeOutSecs,
              mask,
            );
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
      setActiveWavSilent(isWavSilent(wav));
      setActiveTrack(track);
      setActiveRenderedSecs(secs);
      setActiveRenderedMask(mask);
    } catch (err) {
      if (seq !== renderSeqRef.current) return;
      if (audioUrlRef.current) {
        URL.revokeObjectURL(audioUrlRef.current);
        audioUrlRef.current = null;
      }
      setAudioUrl(null);
      setActiveWavBytes(null);
      setActiveWavSilent(false);
      setActiveTrack(null);
      setActiveRenderedSecs(null);
      setActiveRenderedMask(null);
      setSelectedTrackIdx(null);
      setRenderError(err instanceof Error ? err.message : String(err));
    } finally {
      if (seq === renderSeqRef.current) {
        setRenderingTrackIdx(null);
      }
    }
  };

  const applyChannelMask = (nextMask: number) => {
    const clamped = nextMask & ALL_CHANNELS_MASK;
    setChannelMask(clamped);
    if (activeTrack) {
      void handlePlayTrack(activeTrack, undefined, clamped);
    }
  };

  const handleToggleChannel = (bit: number, solo: boolean) => {
    if (solo) {
      applyChannelMask(channelMask === bit ? ALL_CHANNELS_MASK : bit);
    } else {
      applyChannelMask(channelMask ^ bit);
    }
  };

  const handleStopTrack = () => {
    const el = audioRef.current;
    if (!el) return;
    el.pause();
    el.currentTime = 0;
  };

  const handleStepTrack = (delta: -1 | 1) => {
    if (renderingTrackIdx !== null || filteredTracks.length === 0) return;
    if (currentFilteredPos < 0) {
      if (delta > 0) {
        void handlePlayTrack(filteredTracks[0]);
      }
      return;
    }
    const nextPos = currentFilteredPos + delta;
    if (nextPos >= 0 && nextPos < filteredTracks.length) {
      void handlePlayTrack(filteredTracks[nextPos]);
    }
  };

  const handleAudioEnded = () => {
    if (!autoNext || renderingTrackIdx !== null) return;
    if (currentFilteredPos >= 0 && currentFilteredPos + 1 < filteredTracks.length) {
      void handlePlayTrack(filteredTracks[currentFilteredPos + 1]);
    }
  };

  const handleDownloadWav = () => {
    if (!activeWavBytes || !activeTrack) return;
    const prefix = activeSlug || (romName ? romName.replace(/\.[^.]+$/, '') : 'wonderswan');
    const safeName = activeTrack.name.replace(/[^a-zA-Z0-9._-]+/g, '_');
    downloadBytes(
      activeWavBytes,
      `${prefix}-track-${formatTrackIndex(activeTrack.index)}-${safeName}.wav`,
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
          Drop a <code>.ws</code>, <code>.wsc</code>, or <code>.pc2</code> ROM in the bar above to
          auto-detect any of 33 supported WonderSwan sound drivers (covering all retail musical
          WonderSwan titles) and synthesize BGM &amp; SFX tracks directly in your browser.
        </p>
        <p className="ws-muted" style={{ margin: 0, fontSize: '0.82rem' }}>
          All synthesis runs locally via WebAssembly (4-channel PSG wavetable, noise, and
          DMA/voice/DPCM streaming). Zero bytes leave your machine.
        </p>
      </div>
    );
  }

  if (soundScanning || (!soundScanned && (wasm || wasmLoading))) {
    return (
      <div className="ws-card">
        <h3 className="ws-card-title">Scanning ROM for Sound Drivers...</h3>
        <p className="ws-muted" style={{ marginTop: '0.4rem', marginBottom: 0 }}>
          Inspecting {romName ?? 'loaded ROM'} across 33 WonderSwan sound drivers...
        </p>
      </div>
    );
  }

  if (!soundDiscovery || tracks.length === 0) {
    return (
      <div className="ws-card">
        <div className="ws-card-header">
          <h3 className="ws-card-title">No Supported Sound Driver Auto-Detected</h3>
          <span className="ws-badge ws-badge--warn">Unrecognized / Non-Audio ROM</span>
        </div>
        <p className="ws-muted" style={{ fontSize: '0.9rem', marginBottom: '0.65rem' }}>
          The browser synthesizer auto-detects and renders{' '}
          <strong>33 WonderSwan sound drivers</strong> (4-channel PSG wavetable, noise, and
          DMA/voice/DPCM streaming across Bandai / Koto SDK and third-party engines). Non-audio
          utility cartridges or unrecognized homebrew drivers are not auto-synthesized here.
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

  const activeChannels = activeTrack ? getChannelList(activeTrack.channels) : [];
  const canStepPrev = renderingTrackIdx === null && currentFilteredPos > 0;
  const canStepNext =
    renderingTrackIdx === null &&
    filteredTracks.length > 0 &&
    (currentFilteredPos < 0 || currentFilteredPos + 1 < filteredTracks.length);

  return (
    <div style={{ display: 'flex', flexDirection: 'column', gap: '1rem' }}>
      {/* Sticky Driver Summary + Transport Bar */}
      <div className="ws-card ws-sound-transport" style={{ marginBottom: 0 }}>
        <div className="ws-card-header">
          <div>
            <h3 className="ws-card-title">WonderSwan Sound Synthesizer</h3>
            <div className="ws-muted" style={{ fontSize: '0.82rem', marginTop: '0.15rem' }}>
              Driver: <span className="ws-mono">{soundDiscovery.driver_label}</span> (
              <span className="ws-mono">{soundDiscovery.driver}</span>)
              {soundDiscovery.data_segment !== 0 && (
                <>
                  {' '}
                  &middot; Data Seg{' '}
                  <span className="ws-mono">{formatHex(soundDiscovery.data_segment, 4)}</span>
                </>
              )}{' '}
              &middot; ROM <span className="ws-mono">{formatHex(soundDiscovery.segment_file_offset)}</span>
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
            gap: '0.6rem',
            alignItems: 'center',
            flexWrap: 'wrap',
            marginBottom: '0.75rem',
          }}
        >
          <button
            type="button"
            className="ws-btn ws-btn--sm"
            disabled={!canStepPrev}
            onClick={() => handleStepTrack(-1)}
          >
            Prev
          </button>
          <button
            type="button"
            className="ws-btn ws-btn--sm"
            disabled={!canStepNext}
            onClick={() => handleStepTrack(1)}
          >
            Next
          </button>
          <button
            type="button"
            className="ws-btn ws-btn--sm"
            disabled={!audioUrl || renderingTrackIdx !== null}
            onClick={handleStopTrack}
          >
            Stop
          </button>

          <label style={{ fontSize: '0.82rem', display: 'inline-flex', alignItems: 'center', gap: 5, cursor: 'pointer' }}>
            <input
              type="checkbox"
              checked={autoNext}
              onChange={(e) => setAutoNext(e.target.checked)}
            />
            Auto-next
          </label>

          <label style={{ fontSize: '0.82rem', display: 'inline-flex', alignItems: 'center', gap: 6 }}>
            Render Length:
            <select
              className="ws-select"
              value={String(durationOption)}
              onChange={(e) => {
                const raw = e.target.value;
                const next: DurationOption =
                  raw === 'auto' ? 'auto' : (Number(raw) as 15 | 30 | 60 | 120);
                setDurationOption(next);
                if (activeTrack) {
                  void handlePlayTrack(activeTrack, next);
                }
              }}
            >
              <option value="auto">Auto</option>
              {FIXED_DURATION_OPTIONS.map((sec) => (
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

        {/* PSG Channel Mute / Solo Controls */}
        <div
          role="group"
          aria-label="PSG channel mute and solo controls"
          style={{
            display: 'flex',
            gap: '0.4rem',
            alignItems: 'center',
            flexWrap: 'wrap',
            marginBottom: '0.75rem',
          }}
        >
          <span className="ws-muted" style={{ fontSize: '0.8rem', marginRight: '0.15rem' }}>
            PSG Channels:
          </span>
          {PSG_CHANNELS.map(({ bit, label }) => {
            const enabled = (channelMask & bit) !== 0;
            const isSolo = channelMask === bit;
            return (
              <button
                key={label}
                type="button"
                aria-pressed={enabled}
                disabled={renderingTrackIdx !== null}
                title={`Click to ${enabled ? 'mute' : 'unmute'} ${label} (Shift/Alt+Click to solo)`}
                className={`ws-btn ws-btn--sm ws-mono ${enabled ? 'ws-btn--primary' : ''}`}
                style={enabled ? undefined : { opacity: 0.55 }}
                onClick={(e) => handleToggleChannel(bit, e.shiftKey || e.altKey)}
                onDoubleClick={() => handleToggleChannel(bit, true)}
              >
                {label}
                {isSolo ? ' (Solo)' : ''}
              </button>
            );
          })}
          {channelMask !== ALL_CHANNELS_MASK && (
            <button
              type="button"
              className="ws-btn ws-btn--sm"
              disabled={renderingTrackIdx !== null}
              title="Re-enable all 4 PSG channels (CH1–CH4)"
              onClick={() => applyChannelMask(ALL_CHANNELS_MASK)}
            >
              Reset
            </button>
          )}
          <span className="ws-muted" style={{ fontSize: '0.75rem', marginLeft: '0.2rem' }}>
            Click to mute/unmute &middot; Shift+Click to solo
          </span>
        </div>

        {renderError && (
          <div
            role="alert"
            style={{ color: 'var(--ws-accent-rose)', fontSize: '0.85rem', marginBottom: '0.6rem' }}
          >
            Synthesis error: {renderError}
          </div>
        )}

        <div
          style={{
            padding: '0.65rem 0.75rem',
            borderRadius: 8,
            background: 'var(--ws-surface-2)',
            border: '1px solid var(--ws-border)',
          }}
        >
          {activeTrack && audioUrl ? (
            <>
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
                <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem', flexWrap: 'wrap' }}>
                  <span style={{ fontWeight: 700, fontSize: '0.9rem' }}>
                    Now Playing:{' '}
                    <span className="ws-mono">
                      #{formatTrackIndex(activeTrack.index)} {activeTrack.name}
                    </span>
                  </span>
                  {activeRenderedMask !== null && activeRenderedMask !== ALL_CHANNELS_MASK && (
                    <span className="ws-badge ws-badge--info ws-mono">
                      {activeRenderedMask === 0
                        ? 'All Channels Muted'
                        : `Active: ${PSG_CHANNELS.filter((c) => (activeRenderedMask & c.bit) !== 0)
                            .map((c) => c.label)
                            .join(', ')}`}
                    </span>
                  )}
                  {activeWavSilent && (
                    <span className="ws-badge ws-badge--warn">
                      Note: synthesized WAV is silent (empty or unemulated track)
                    </span>
                  )}
                </div>
                <div className="ws-muted ws-mono" style={{ fontSize: '0.78rem' }}>
                  {activeTrack.kind.toUpperCase()} &middot;{' '}
                  <span title={activeChannels.length > 0 ? `Ch ${activeChannels.join(', ')}` : undefined}>
                    {activeChannels.length} ch
                    {activeChannels.length > 0 ? ` (Ch ${activeChannels.join(', ')})` : ''}
                  </span>{' '}
                  &middot; {formatHex(activeTrack.offset)} &middot; 24 kHz 16-bit Stereo
                </div>
              </div>
              <audio
                ref={audioRef}
                controls
                src={audioUrl}
                onEnded={handleAudioEnded}
                style={{ width: '100%' }}
              />
            </>
          ) : (
            <div className="ws-muted" style={{ fontSize: '0.84rem' }}>
              {renderingTrackIdx !== null
                ? `Synthesizing track #${formatTrackIndex(renderingTrackIdx)}...`
                : 'Select a track below or click Next to synthesize and play.'}
            </div>
          )}
        </div>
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
              const channels = getChannelList(track.channels);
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
                        #{formatTrackIndex(track.index)} {track.name}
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
                      {formatHex(track.offset)} &middot;{' '}
                      <span title={channels.length > 0 ? `Ch ${channels.join(', ')}` : undefined}>
                        {channels.length} ch
                      </span>{' '}
                      &middot; est. {formatDuration(track.estimated_seconds)}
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
