import React, { useEffect, useState } from 'react';
import AssetBrowserTab from './AssetBrowserTab';
import DropZoneBar from './DropZoneBar';
import OverviewTab from './OverviewTab';
import PatcherTab from './PatcherTab';
import {
  RomSessionProvider,
  useRomSession,
  type WorkbenchTab,
} from './RomSessionContext';
import SaveEditorTab from './SaveEditorTab';
import SoundTab from './SoundTab';

const TABS: Array<{ id: WorkbenchTab; label: string }> = [
  { id: 'overview', label: '1. ROM Overview & Map' },
  { id: 'assets', label: '2. Live Asset Browser' },
  { id: 'sound', label: '3. Sound Player' },
  { id: 'saves', label: '4. Save Editor (193 Titles)' },
  { id: 'patcher', label: '5. Patcher & Mod Studio' },
];

function WorkbenchShell(): React.ReactElement {
  const { activeTab, setActiveTab, romBytes, soundDiscovery, modProject } = useRomSession();
  const [soundMounted, setSoundMounted] = useState(activeTab === 'sound');
  const soundTrackCount = soundDiscovery?.tracks.length ?? 0;
  const enabledModEdits =
    (modProject?.edits.filter((e) => e.enabled).length ?? 0) +
    (modProject?.codeMods?.filter((m) => m.enabled).length ?? 0);

  useEffect(() => {
    if (activeTab === 'sound') {
      setSoundMounted(true);
    }
  }, [activeTab]);

  return (
    <div className="ws-workbench">
      <div className="ws-workbench-header">
        <div>
          <h1 style={{ marginBottom: '0.25rem', fontSize: '1.7rem' }}>
            WonderSwan ROM Workbench
          </h1>
          <p className="ws-muted" style={{ margin: 0, fontSize: '0.92rem' }}>
            Inspect ROM headers, browse mapped graphics/tilemaps/audio, synthesize BGM tracks, edit
            &amp; repair saves, and apply IPS patches directly in your browser.
          </p>
        </div>

        <div style={{ display: 'flex', gap: '0.5rem', alignItems: 'center', flexWrap: 'wrap' }}>
          <span className="ws-badge ws-badge--ok">0 Bytes Uploaded &middot; 100% Local WASM</span>
        </div>
      </div>

      <DropZoneBar />

      <div className="ws-tabs" role="tablist" aria-label="ROM Workbench sections">
        {TABS.map((tab) => (
          <button
            key={tab.id}
            type="button"
            role="tab"
            aria-selected={activeTab === tab.id}
            className={`ws-tab ${activeTab === tab.id ? 'ws-tab--active' : ''}`}
            onClick={() => setActiveTab(tab.id)}
          >
            {tab.id === 'sound' && soundTrackCount > 0
              ? `${tab.label} (${soundTrackCount})`
              : tab.id === 'patcher' && enabledModEdits > 0
                ? `${tab.label} (${enabledModEdits})`
                : tab.label}
          </button>
        ))}
      </div>

      <div role="tabpanel">
        {activeTab === 'overview' && <OverviewTab />}
        {activeTab === 'assets' && <AssetBrowserTab />}
        {(activeTab === 'sound' || (soundMounted && romBytes !== null)) && (
          <div hidden={activeTab !== 'sound'} style={activeTab === 'sound' ? undefined : { display: 'none' }}>
            <SoundTab />
          </div>
        )}
        {activeTab === 'saves' && <SaveEditorTab />}
        {activeTab === 'patcher' && <PatcherTab />}
      </div>
    </div>
  );
}

export default function WorkbenchApp(): React.ReactElement {
  return (
    <RomSessionProvider>
      <WorkbenchShell />
    </RomSessionProvider>
  );
}
