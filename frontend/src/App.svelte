<script>
  import { onMount } from 'svelte';
  import Canvas from './components/Canvas.svelte';
  import Toolbar from './components/Toolbar.svelte';
  import Sidebar from './components/Sidebar.svelte';
  import PropertiesPanel from './components/PropertiesPanel.svelte';
  import { configStore } from './stores/configStore.js';
  import { moduleStore } from './stores/moduleStore.js';

  // Load modules from backend
  async function loadModules() {
    try {
      const response = await fetch('/api/modules');
      const modules = await response.json();
      moduleStore.set({
        modules,
        categories: [...new Set(modules.map(m => m.category))].sort(),
        loading: false,
        error: null
      });
    } catch (error) {
      console.error('Failed to load modules:', error);
      moduleStore.update(state => ({
        ...state,
        loading: false,
        error: error.message
      }));
    }
  }

  // Load modules on mount
  onMount(loadModules);
</script>

<div class="app">
  <Toolbar />
  <div class="main-content">
    <Sidebar />
    <Canvas />
    <PropertiesPanel />
  </div>
</div>

<style>
  .app {
    display: flex;
    flex-direction: column;
    height: 100vh;
    overflow: hidden;
  }

  .main-content {
    display: flex;
    flex: 1;
    overflow: hidden;
  }
</style>
