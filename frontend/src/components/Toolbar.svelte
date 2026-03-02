<script>
  import { configStore } from '../stores/configStore.js';

  let generating = false;

  async function handleGenerate() {
    generating = true;
    try {
      const response = await fetch('/api/generate', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ config: $configStore })
      });

      const result = await response.json();

      if (result.success) {
        alert('代码生成成功！');
      } else {
        alert('代码生成失败: ' + result.error);
      }
    } catch (error) {
      alert('代码生成失败: ' + error.message);
    } finally {
      generating = false;
    }
  }

  function handleDownload() {
    const dataStr = JSON.stringify($configStore, null, 2);
    const dataBlob = new Blob([dataStr], { type: 'application/json' });
    const url = URL.createObjectURL(dataBlob);
    const link = document.createElement('a');
    link.href = url;
    link.download = 'project.json';
    link.click();
  }

  function handleUpload(event) {
    const file = event.target.files[0];
    if (file) {
      const reader = new FileReader();
      reader.onload = (e) => {
        try {
          const config = JSON.parse(e.target.result);
          configStore.set(config);
        } catch (error) {
          alert('无效的配置文件');
        }
      };
      reader.readAsText(file);
    }
  }
</script>

<div class="toolbar">
  <div class="logo">
    <h1>PDACode</h1>
    <span class="version">v1.0.0</span>
  </div>

  <div class="center">
    <input
      type="text"
      value={$configStore.project_name}
      placeholder="项目名称"
      class="project-input"
      on:change={(e) => configStore.updateConfig({ project_name: e.target.value })}
    />
  </div>

  <div class="actions">
    <label class="btn btn-secondary">
      <span>导入</span>
      <input type="file" accept=".json" on:change={handleUpload} hidden />
    </label>

    <button class="btn btn-secondary" on:click={handleDownload}>
      导出
    </button>

    <button class="btn btn-primary" on:click={handleGenerate} disabled={generating}>
      {generating ? '生成中...' : '生成代码'}
    </button>
  </div>
</div>

<style>
  .toolbar {
    display: flex;
    align-items: center;
    justify-content: space-between;
    height: 60px;
    padding: 0 var(--spacing-md);
    background: var(--bg-primary);
    border-bottom: 1px solid var(--border-color);
  }

  .logo {
    display: flex;
    align-items: baseline;
    gap: var(--spacing-sm);
  }

  .logo h1 {
    font-size: 20px;
    font-weight: 600;
  }

  .version {
    font-size: 12px;
    color: var(--text-hint);
  }

  .center {
    flex: 1;
    display: flex;
    justify-content: center;
  }

  .project-input {
    width: 300px;
    font-size: 16px;
    font-weight: 500;
  }

  .actions {
    display: flex;
    gap: var(--spacing-sm);
  }

  .btn {
    padding: var(--spacing-sm) var(--spacing-md);
    border-radius: var(--border-radius);
    font-weight: 500;
    transition: all 0.2s;
  }

  .btn-primary {
    background: var(--primary-color);
    color: white;
  }

  .btn-primary:hover {
    background: #1976d2;
  }

  .btn-primary:disabled {
    opacity: 0.6;
    cursor: not-allowed;
  }

  .btn-secondary {
    background: var(--bg-tertiary);
    color: var(--text-primary);
  }

  .btn-secondary:hover {
    background: #d0d0d0;
  }
</style>
