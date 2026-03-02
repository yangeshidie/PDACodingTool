<script>
  import { configStore } from '../stores/configStore.js';

  $: config = $configStore;
  $: mcu = $configStore.mcu;
  $: generator = $configStore.generator;
</script>

<div class="properties-panel">
  <div class="panel-header">项目属性</div>

  <div class="panel-content">
    <!-- MCU Configuration -->
    <div class="section">
      <div class="section-title">MCU 配置</div>

      <div class="field">
        <label>平台</label>
        <select bind:value={mcu.platform} on:change={() => configStore.updateMCU(mcu)}>
          <option value="stm32">STM32</option>
          <option value="esp32">ESP32</option>
          <option value="nrf52">NRF52</option>
          <option value="linux">Linux</option>
        </select>
      </div>

      <div class="field">
        <label>型号</label>
        <input
          type="text"
          bind:value={mcu.model}
          on:change={() => configStore.updateMCU(mcu)}
        />
      </div>

      <div class="field">
        <label>时钟 (MHz)</label>
        <input
          type="number"
          bind:value={mcu.clock_mhz}
          on:change={() => configStore.updateMCU(mcu)}
        />
      </div>
    </div>

    <!-- Generator Options -->
    <div class="section">
      <div class="section-title">代码生成选项</div>

      <div class="field">
        <label>输出目录</label>
        <input
          type="text"
          bind:value={generator.output_dir}
          on:change={() => configStore.updateGenerator(generator)}
        />
      </div>

      <div class="field checkbox">
        <label>
          <input
            type="checkbox"
            bind:checked={generator.include_comments}
            on:change={() => configStore.updateGenerator(generator)}
          />
          包含注释
        </label>
      </div>

      <div class="field checkbox">
        <label>
          <input
            type="checkbox"
            bind:checked={generator.use_assert}
            on:change={() => configStore.updateGenerator(generator)}
          />
          使用断言
        </label>
      </div>

      <div class="field checkbox">
        <label>
          <input
            type="checkbox"
            bind:checked={generator.enable_debug}
            on:change={() => configStore.updateGenerator(generator)}
          />
          启用调试
        </label>
      </div>
    </div>

    <!-- Module List -->
    <div class="section">
      <div class="section-title">模块列表 ({config.modules.length})</div>

      {#if config.modules.length === 0}
        <div class="empty-state">
          <p>暂无模块</p>
          <small>从左侧拖拽或点击添加模块</small>
        </div>
      {:else}
        <div class="module-list">
          {#each config.modules as module}
            <div class="module-item">
              <div class="module-item-name">{module.name}</div>
              <div class="module-item-id">{module.id}</div>
              <button
                class="module-item-remove"
                on:click={() => configStore.removeModule(module.id)}
              >×</button>
            </div>
          {/each}
        </div>
      {/if}
    </div>

    <!-- Connection List -->
    <div class="section">
      <div class="section-title">连接 ({config.connections.length})</div>

      {#if config.connections.length === 0}
        <div class="empty-state">
          <p>暂无连接</p>
        </div>
      {:else}
        <div class="connection-list">
          {#each config.connections as connection, index}
            <div class="connection-item">
              <div class="connection-path">
                {connection.from.module}/{connection.from.pin}
                →
                {connection.to.module}/{connection.to.pin}
              </div>
              <button
                class="connection-item-remove"
                on:click={() => configStore.removeConnection(index)}
              >×</button>
            </div>
          {/each}
        </div>
      {/if}
    </div>
  </div>
</div>

<style>
  .properties-panel {
    width: 320px;
    background: var(--bg-primary);
    border-left: 1px solid var(--border-color);
    display: flex;
    flex-direction: column;
    overflow: hidden;
  }

  .panel-header {
    padding: var(--spacing-md);
    border-bottom: 1px solid var(--border-color);
    font-weight: 600;
  }

  .panel-content {
    flex: 1;
    overflow-y: auto;
    padding: var(--spacing-md);
  }

  .section {
    margin-bottom: var(--spacing-lg);
  }

  .section-title {
    font-size: 12px;
    text-transform: uppercase;
    color: var(--text-secondary);
    font-weight: 600;
    margin-bottom: var(--spacing-sm);
  }

  .field {
    margin-bottom: var(--spacing-md);
  }

  .field label {
    display: block;
    font-size: 12px;
    color: var(--text-secondary);
    margin-bottom: 4px;
  }

  .field input,
  .field select {
    width: 100%;
  }

  .field.checkbox {
    display: flex;
    align-items: center;
  }

  .field.checkbox label {
    display: flex;
    align-items: center;
    gap: var(--spacing-sm);
    font-size: 13px;
    color: var(--text-primary);
  }

  .field.checkbox input {
    width: auto;
  }

  .empty-state {
    text-align: center;
    padding: var(--spacing-lg);
    color: var(--text-hint);
  }

  .empty-state p {
    margin-bottom: var(--spacing-xs);
  }

  .empty-state small {
    font-size: 11px;
  }

  .module-list,
  .connection-list {
    max-height: 200px;
    overflow-y: auto;
  }

  .module-item,
  .connection-item {
    display: flex;
    align-items: center;
    padding: var(--spacing-sm);
    background: var(--bg-secondary);
    border-radius: var(--border-radius);
    margin-bottom: var(--spacing-xs);
  }

  .module-item-name,
  .connection-path {
    flex: 1;
    font-size: 13px;
  }

  .module-item-id {
    font-size: 11px;
    color: var(--text-hint);
    margin: 0 var(--spacing-sm);
  }

  .module-item-remove,
  .connection-item-remove {
    width: 20px;
    height: 20px;
    display: flex;
    align-items: center;
    justify-content: center;
    border-radius: 50%;
    background: var(--danger-color);
    color: white;
    font-size: 14px;
    line-height: 1;
  }

  .module-item-remove:hover,
  .connection-item-remove:hover {
    background: #d32f2f;
  }
</style>
