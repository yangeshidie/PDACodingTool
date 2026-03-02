<script>
  import { configStore } from '../stores/configStore.js';

  export let x = 0;
  export let y = 0;
  export let module;

  function getCategoryIcon(category) {
    switch (category) {
      case 'sensor': return '📡';
      case 'display': return '📺';
      case 'communication': return '📡';
      case 'output': return '💡';
      case 'input': return '🔘';
      case 'storage': return '💾';
      default: return '📦';
    }
  }

  function removeModule() {
    configStore.removeModule(module.id);
  }

  function startDrag(e) {
    e.stopPropagation();
    isDragging = true;
    dragOffset = {
      x: e.clientX - x,
      y: e.clientY - y
    };
  }

  function onDrag(e) {
    if (!isDragging) return;
    x = e.clientX - dragOffset.x;
    y = e.clientY - dragOffset.y;
    module.x = x;
    module.y = y;
  }

  function endDrag() {
    isDragging = false;
  }

  let isDragging = false;
  let dragOffset = { x: 0, y: 0 };

  // Add drag event listeners to window for smoother dragging
  $: if (isDragging) {
    window.addEventListener('mousemove', onDrag);
    window.addEventListener('mouseup', endDrag);
  } else {
    window.removeEventListener('mousemove', onDrag);
    window.removeEventListener('mouseup', endDrag);
  }
</script>

<div
  class="module-node"
  style="left: {x}px; top: {y}px;"
  on:mousedown={startDrag}
>
  <div class="module-header">
    <div class="module-icon">{getCategoryIcon(module.category)}</div>
    <div class="module-title">{module.name}</div>
    <button class="close-btn" on:click={removeModule}>×</button>
  </div>

  <div class="module-body">
    <div class="module-id">{module.id}</div>

    <div class="module-info">
      <div class="info-label">类型:</div>
      <div class="info-value">{module.type}</div>
    </div>

    <div class="module-info">
      <div class="info-label">总线:</div>
      <div class="info-value">{module.bus.type}</div>
    </div>

    {#if module.bus.instance}
      <div class="module-info">
        <div class="info-label">实例:</div>
        <div class="info-value">{module.bus.instance}</div>
      </div>
    {/if}
  </div>

  <!-- Pin indicators -->
  {#each Object.entries(module.pins || {}) as [pinName, pinValue]}
    <div class="pin" style="left: 100%;">
      <div class="pin-label">{pinName}</div>
      <div class="pin-value">{pinValue || '未连接'}</div>
    </div>
  {/each}
</div>

<style>
  .module-node {
    position: absolute;
    width: 200px;
    background: var(--bg-primary);
    border: 2px solid var(--primary-color);
    border-radius: 8px;
    box-shadow: 0 4px 12px rgba(0,0,0,0.1);
    cursor: move;
    z-index: 10;
    transition: box-shadow 0.2s;
  }

  .module-node:hover {
    box-shadow: 0 6px 20px rgba(0,0,0,0.15);
  }

  .module-header {
    display: flex;
    align-items: center;
    padding: var(--spacing-sm);
    background: linear-gradient(135deg, var(--primary-color), #1976d2);
    color: white;
    border-radius: 6px 6px 0 0;
  }

  .module-icon {
    font-size: 20px;
  }

  .module-title {
    flex: 1;
    margin-left: var(--spacing-sm);
    font-weight: 600;
    font-size: 14px;
  }

  .close-btn {
    width: 24px;
    height: 24px;
    display: flex;
    align-items: center;
    justify-content: center;
    font-size: 18px;
    line-height: 1;
    border-radius: 50%;
    background: rgba(255,255,255,0.2);
    color: white;
  }

  .close-btn:hover {
    background: rgba(255,255,255,0.3);
  }

  .module-body {
    padding: var(--spacing-sm);
  }

  .module-id {
    font-size: 10px;
    color: var(--text-hint);
    margin-bottom: var(--spacing-xs);
  }

  .module-info {
    display: flex;
    font-size: 12px;
    padding: 4px 0;
  }

  .info-label {
    color: var(--text-secondary);
    width: 50px;
  }

  .info-value {
    font-weight: 500;
  }

  .pin {
    position: absolute;
    right: -60px;
    display: flex;
    align-items: center;
    gap: var(--spacing-xs);
    padding: var(--spacing-xs) var(--spacing-sm);
    background: var(--bg-secondary);
    border: 1px solid var(--border-color);
    border-radius: 4px;
    font-size: 10px;
    white-space: nowrap;
  }

  .pin::before {
    content: '';
    position: absolute;
    left: -8px;
    width: 8px;
    height: 2px;
    background: var(--primary-color);
  }

  .pin-label {
    font-weight: 500;
  }

  .pin-value {
    color: var(--text-hint);
  }
</style>
