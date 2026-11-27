import React from 'react';
import Layout from '@theme/Layout';
import BrowserOnly from '@docusaurus/BrowserOnly';
import WorkbenchApp from '../components/workbench/WorkbenchApp';

export default function WorkbenchPage(): React.ReactElement {
  return (
    <Layout
      title="ROM Workbench"
      description="100% local in-browser WonderSwan ROM inspector, live asset browser, save editor, and IPS patcher powered by swankit-wasm."
    >
      <main>
        <BrowserOnly
          fallback={
            <div className="ws-workbench">
              <div className="ws-card">Loading WonderSwan ROM Workbench...</div>
            </div>
          }
        >
          {() => <WorkbenchApp />}
        </BrowserOnly>
      </main>
    </Layout>
  );
}
