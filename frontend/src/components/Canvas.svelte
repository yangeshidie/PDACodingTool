<script>
  import { configStore } from '../stores/configStore.js';
  import ModuleNode from './ModuleNode.svelte';
  import MCUBoard from './MCUBoard.svelte';

  let canvasRef;
  let isDragging = false;
  let draggedNode = null;
  let dragOffset = { x: 0, y: 0 };

  // Canvas zoom and pan
  let zoom = 1;
  let pan = { x: 0, y: 0 };

  $: modules = $configStore.modules;
  $: connections = $configStore.connections;
  $: mcu = $configStore.mcu;

  function handleMouseDown(e) {
    if (e.target === canvasRef) {
      isDragging = true;
      draggedNode = null;
      dragOffset = {
        x: e.clientX - pan.x,
        y: e.clientY - pan.y
      };
    }
  }

  function handleMouseMove(e) {
    if (!isDragging) return;

    if (draggedNode) {
      // Drag node
      draggedNode.x = (e.clientX - dragOffset.x - pan.x) / zoom;
      draggedNode.y = (e.clientY - dragOffset.y - pan.y) / zoom;
    } else {
      // Pan canvas
      pan.x = e.clientX - dragOffset.x;
      pan.y = e.clientY - dragOffset.y;
    }
  }

  function handleMouseUp() {
    isDragging = false;
    draggedNode = null;
  }

  function handleWheel(e) {
    e.preventDefault();
    const delta = e.deltaY > 0 ? 0.9 : 1.1;
    zoom = Math.min(Math.max(0.5, zoom * delta), 2);
  }
</script>

<div class="canvas-container">
  <div class="toolbar">
    <button on:click={() => zoom = Math.min(zoom * 1.2, 2)}>+</button>
    <button on:click={() => zoom = Math.max(zoom / 1.2, 0.5)}>-</button>
    <button on:click={() => { zoom = 1; pan = { x: 0, y: 0 }; }}>重置</button>
    <span class="zoom-level">{Math.round(zoom * 100)}%</span>
  </div>

  <div
    class="canvas"
    bind:this={canvasRef}
    style="transform: translate({pan.x}px, {pan.y}px) scale({zoom})"
    on:mousedown={handleMouseDown}
    on:mousemove={handleMouseMove}
    on:mouseup={handleMouseUp}
    on:mouseleave={handleMouseUp}
    on:wheel={handleWheel}
  >
    <!-- MCU Board -->
    <MCUBoard
      x={100}
      y={200}
      platform={mcu.platform}
      model={mcu.model}
    />

    <!-- Module Nodes -->
    {#each modules as module}
      <ModuleNode
        x={module.x || 400 + modules.indexOf(module) * 200}
        y={module.y || 200}
        module={module}
      />
    {/each}

    <!-- Connections (SVG lines) -->
    <svg class="connections">
      {#each connections as connection}
        <line
          class="connection-line"
          x1={connection.x1}
          y1={connection.y1}
          x2={connection.x2}
          y2={connection.y2}
          stroke={connection.color || '#000'}
          stroke-width="2"
        />
      {/each}
    </svg>
  </div>
</div>

<style>
  .canvas-container {
    flex: 1;
    position: relative;
    overflow: hidden;
    background: var(--bg-secondary);
    background-image:
      linear-gradient(rgba(0,0,0,0.03) 1px, transparent 1px),
      linear-gradient(90deg, rgba(0,0,0,0.03) 1px, transparent 1px);
    background-size: 20px 20px;
  }

  .toolbar {
    position: absolute;
    top: var(--spacing-md);
    right: var(--spacing-md);
    display: flex;
    gap: var(--spacing-sm);
    background: var(--bg-primary);
    padding: var(--spacing-sm);
    border-radius: var(--border-radius);
    box-shadow: 0 2px 8px rgba(0,0,0,0.1);
    z-index: 100;
  }

  .toolbar button {
    padding: var(--spacing-xs) var(--spacing-sm);
    border: 1px solid var(--border-color);
    background: var(--bg-primary);
    border-radius: var(--border-radius);
  }

  .toolbar button:hover {
    background: var(--bg-secondary);
  }

  .zoom-level {
    padding: var(--spacing-xs) var(--spacing-sm);
    font-size: 12px;
    color: var(--text-secondary);
  }

  .canvas {
    position: absolute;
    top: 0;
    left: 0;
    width: 100%;
    height: 100%;
    transform-origin: 0 0;
    cursor: grab;
  }

  .canvas:active {
    cursor: grabbing;
  }

  .connections {
    position: absolute;
    top: 0;
    left: 0;
    width: 100%;
    height: 100%;
    pointer-events: none;
    z-index: 1;
  }

  .connection-line {
    stroke-linecap: round;
  }
</style>
