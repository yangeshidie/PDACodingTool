/**
 * Config Store
 * 管理项目配置状态
 */

import { writable, derived } from 'svelte/store';

// Initial config
const initialConfig = {
  version: '1.0.0',
  project_name: 'MyProject',
  description: '',
  mcu: {
    platform: 'stm32',
    model: 'stm32f103c8t6',
    clock_mhz: 72
  },
  modules: [],
  connections: [],
  generator: {
    output_dir: './output',
    include_comments: true,
    use_assert: false,
    enable_debug: false
  }
};

// Create writable store
function createConfigStore() {
  const { subscribe, set, update } = writable(initialConfig);

  return {
    subscribe,
    set,
    update,

    // Update generic config
    updateConfig: (updates) => update(config => ({
      ...config,
      ...updates
    })),

    // Update MCU configuration
    updateMCU: (mcu) => update(config => ({
      ...config,
      mcu: { ...config.mcu, ...mcu }
    })),

    // Add module
    addModule: (module) => update(config => ({
      ...config,
      modules: [...config.modules, module]
    })),

    // Remove module
    removeModule: (moduleId) => update(config => ({
      ...config,
      modules: config.modules.filter(m => m.id !== moduleId),
      connections: config.connections.filter(c =>
        c.from.module !== moduleId && c.to.module !== moduleId
      )
    })),

    // Update module
    updateModule: (moduleId, updates) => update(config => ({
      ...config,
      modules: config.modules.map(m =>
        m.id === moduleId ? { ...m, ...updates } : m
      )
    })),

    // Add connection
    addConnection: (connection) => update(config => ({
      ...config,
      connections: [...config.connections, connection]
    })),

    // Remove connection
    removeConnection: (index) => update(config => ({
      ...config,
      connections: config.connections.filter((_, i) => i !== index)
    })),

    // Update generator options
    updateGenerator: (options) => update(config => ({
      ...config,
      generator: { ...config.generator, ...options }
    })),

    // Reset to initial
    reset: () => set(initialConfig)
  };
}

export const configStore = createConfigStore();

// Derived store for validation
export const configValid = derived(
  configStore,
  ($config) => {
    if (!$config.project_name) return false;
    if (!$config.mcu.platform || !$config.mcu.model) return false;
    return true;
  }
);
