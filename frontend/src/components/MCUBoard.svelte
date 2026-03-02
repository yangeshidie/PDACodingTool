<script>
  import { configStore } from '../stores/configStore.js';

  export let x = 0;
  export let y = 0;
  export let platform;
  export let model;

  function getPlatformIcon(platform) {
    switch (platform) {
      case 'stm32': return '🟦';
      case 'esp32': return '🟫';
      case 'nrf52': return '🟪';
      default: return '⬜';
    }
  }
</script>

<div class="mcu-board" style="left: {x}px; top: {y}px;">
  <div class="mcu-header">
    <div class="mcu-icon">{getPlatformIcon(platform)}</div>
    <div class="mcu-title">MCU</div>
  </div>

  <div class="mcu-body">
    <div class="mcu-platform">{platform.toUpperCase()}</div>
    <div class="mcu-model">{model.toUpperCase()}</div>

    <div class="mcu-info">
      <div class="info-row">
        <span class="label">时钟:</span>
        <span class="value">{$configStore.mcu.clock_mhz} MHz</span>
      </div>
    </div>
  </div>

  <!-- GPIO indicators -->
  <div class="gpio-left">
    {#each [0,1,2,3,4,5,6,7] as i}
      <div class="gpio-pin">PA{i}</div>
    {/each}
  </div>

  <div class="gpio-right">
    {#each [8,9,10,11,12,13,14,15] as i}
      <div class="gpio-pin">PA{i}</div>
    {/each}
  </div>

  <div class="gpio-bottom">
    {#each [0,1,2,3,4,5,6,7] as i}
      <div class="gpio-pin">PB{i}</div>
    {/each}
  </div>
</div>

<style>
  .mcu-board {
    position: absolute;
    width: 240px;
    background: linear-gradient(135deg, #1a237e, #0d47a1);
    color: white;
    border-radius: 12px;
    box-shadow: 0 8px 24px rgba(0,0,0,0.2);
    z-index: 5;
  }

  .mcu-header {
    display: flex;
    align-items: center;
    padding: var(--spacing-md);
    background: rgba(255,255,255,0.1);
    border-radius: 12px 12px 0 0;
  }

  .mcu-icon {
    font-size: 28px;
  }

  .mcu-title {
    flex: 1;
    margin-left: var(--spacing-sm);
    font-size: 18px;
    font-weight: 700;
  }

  .mcu-body {
    padding: var(--spacing-md);
  }

  .mcu-platform {
    font-size: 12px;
    opacity: 0.8;
    margin-bottom: 4px;
  }

  .mcu-model {
    font-size: 16px;
    font-weight: 600;
    margin-bottom: var(--spacing-md);
  }

  .mcu-info {
    font-size: 12px;
    opacity: 0.9;
  }

  .info-row {
    display: flex;
    justify-content: space-between;
    padding: 4px 0;
  }

  .label {
    opacity: 0.7;
  }

  .value {
    font-weight: 500;
  }

  .gpio-pin {
    position: absolute;
    display: flex;
    align-items: center;
    justify-content: center;
    width: 32px;
    height: 20px;
    background: rgba(255,255,255,0.9);
    color: #333;
    font-size: 9px;
    font-weight: 600;
    border-radius: 3px;
  }

  .gpio-left {
    left: -32px;
  }

  .gpio-left .gpio-pin {
    top: 80px;
  }

  .gpio-left .gpio-pin:nth-child(1) { top: 60px; }
  .gpio-left .gpio-pin:nth-child(2) { top: 85px; }
  .gpio-left .gpio-pin:nth-child(3) { top: 110px; }
  .gpio-left .gpio-pin:nth-child(4) { top: 135px; }
  .gpio-left .gpio-pin:nth-child(5) { top: 160px; }
  .gpio-left .gpio-pin:nth-child(6) { top: 185px; }
  .gpio-left .gpio-pin:nth-child(7) { top: 210px; }
  .gpio-left .gpio-pin:nth-child(8) { top: 235px; }

  .gpio-right {
    right: -32px;
  }

  .gpio-right .gpio-pin:nth-child(1) { top: 60px; }
  .gpio-right .gpio-pin:nth-child(2) { top: 85px; }
  .gpio-right .gpio-pin:nth-child(3) { top: 110px; }
  .gpio-right .gpio-pin:nth-child(4) { top: 135px; }
  .gpio-right .gpio-pin:nth-child(5) { top: 160px; }
  .gpio-right .gpio-pin:nth-child(6) { top: 185px; }
  .gpio-right .gpio-pin:nth-child(7) { top: 210px; }
  .gpio-right .gpio-pin:nth-child(8) { top: 235px; }

  .gpio-bottom {
    bottom: -20px;
    left: 50%;
    transform: translateX(-50%);
    display: flex;
    gap: 4px;
  }

  .gpio-bottom .gpio-pin {
    position: relative;
    top: 0;
    left: 0;
    right: 0;
  }
</style>
