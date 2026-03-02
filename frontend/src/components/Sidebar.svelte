<script>
  import { moduleStore, filteredModules } from '../stores/moduleStore.js';
  import { configStore } from '../stores/configStore.js';

  let showPanel = true;

  $: categories = $moduleStore.categories;
  $: modules = $filteredModules;
  $: selectedCategory = $moduleStore.selectedCategory;
  $: searchQuery = $moduleStore.searchQuery;

  function selectCategory(category) {
    moduleStore.setCategory(category);
  }

  function searchModules(e) {
    moduleStore.setSearchQuery(e.target.value);
  }

  function addModule(module) {
    // Create new module instance
    const newModule = {
      id: `${module.id}_${Date.now()}`,
      type: module.id,
      name: module.name,
      enabled: true,
      bus: {
        type: module.default_bus || 'gpio',
        instance: '1',
        address: module.default_address || 0
      },
      pins: {},
      config: {}
    };

    // Add default config values
    if (module.config_params) {
      for (const [key, param] of Object.entries(module.config_params)) {
        newModule.config[key] = param.default;
      }
    }

    // Add default pin mappings
    if (module.pins) {
      for (const pin of module.pins) {
        if (pin.required && pin.type !== 'power' && pin.type !== 'ground') {
          newModule.pins[pin.name] = '';  // Will be filled by user
        }
      }
    }

    configStore.addModule(newModule);
  }
</script>

<div class="sidebar" class:collapsed={!showPanel}>
  <div class="sidebar-header">
    <button class="toggle-btn" on:click={() => showPanel = !showPanel}>
      {showPanel ? '◀' : '▶'}
    </button>
    <span class="title">模块库</span>
  </div>

  {#if showPanel}
    <div class="sidebar-content">
      <div class="search-box">
        <input
          type="text"
          bind:value={searchQuery}
          placeholder="搜索模块..."
          on:input={searchModules}
        />
      </div>

      <div class="categories">
        <button
          class="category-btn"
          class:active={selectedCategory === null}
          on:click={() => selectCategory(null)}
        >
          全部
        </button>
        {#each categories as category}
          <button
            class="category-btn"
            class:active={selectedCategory === category}
            on:click={() => selectCategory(category)}
          >
            {category}
          </button>
        {/each}
      </div>

      <div class="modules">
        {#each modules as module}
          <div class="module-card" on:click={() => addModule(module)}>
            <div class="module-icon">
              {#if module.category === 'sensor'}
                📡
              {:else if module.category === 'display'}
                📺
              {:else if module.category === 'communication'}
                📡
              {:else if module.category === 'output'}
                💡
              {:else if module.category === 'input'}
                🔘
              {:else}
                📦
              {/if}
            </div>
            <div class="module-info">
              <div class="module-name">{module.name}</div>
              <div class="module-desc">{module.description}</div>
            </div>
            <div class="module-add">+</div>
          </div>
        {/each}

        {#if modules.length === 0}
          <div class="empty-state">
            <p>没有找到模块</p>
          </div>
        {/if}
      </div>
    </div>
  {/if}
</div>

<style>
  .sidebar {
    width: 300px;
    background: var(--bg-primary);
    border-right: 1px solid var(--border-color);
    display: flex;
    flex-direction: column;
    transition: width 0.2s;
  }

  .sidebar.collapsed {
    width: 40px;
  }

  .sidebar-header {
    display: flex;
    align-items: center;
    padding: var(--spacing-md);
    border-bottom: 1px solid var(--border-color);
  }

  .toggle-btn {
    width: 24px;
    height: 24px;
    display: flex;
    align-items: center;
    justify-content: center;
    border-radius: var(--border-radius);
    background: var(--bg-secondary);
  }

  .toggle-btn:hover {
    background: var(--bg-tertiary);
  }

  .title {
    flex: 1;
    font-weight: 600;
    margin-left: var(--spacing-sm);
  }

  .sidebar.collapsed .title {
    display: none;
  }

  .sidebar-content {
    flex: 1;
    display: flex;
    flex-direction: column;
    overflow: hidden;
  }

  .sidebar.collapsed .sidebar-content {
    display: none;
  }

  .search-box {
    padding: var(--spacing-md);
    border-bottom: 1px solid var(--border-color);
  }

  .search-box input {
    width: 100%;
  }

  .categories {
    display: flex;
    flex-wrap: wrap;
    gap: var(--spacing-xs);
    padding: var(--spacing-md);
    border-bottom: 1px solid var(--border-color);
  }

  .category-btn {
    padding: var(--spacing-xs) var(--spacing-sm);
    border-radius: 12px;
    background: var(--bg-secondary);
    font-size: 12px;
  }

  .category-btn:hover {
    background: var(--bg-tertiary);
  }

  .category-btn.active {
    background: var(--primary-color);
    color: white;
  }

  .modules {
    flex: 1;
    overflow-y: auto;
    padding: var(--spacing-sm);
  }

  .module-card {
    display: flex;
    align-items: center;
    padding: var(--spacing-sm);
    margin-bottom: var(--spacing-sm);
    background: var(--bg-secondary);
    border-radius: var(--border-radius);
    cursor: pointer;
    transition: all 0.2s;
  }

  .module-card:hover {
    background: var(--bg-tertiary);
    transform: translateX(4px);
  }

  .module-icon {
    width: 40px;
    height: 40px;
    display: flex;
    align-items: center;
    justify-content: center;
    font-size: 24px;
  }

  .module-info {
    flex: 1;
    margin-left: var(--spacing-sm);
    overflow: hidden;
  }

  .module-name {
    font-weight: 500;
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
  }

  .module-desc {
    font-size: 12px;
    color: var(--text-secondary);
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
  }

  .module-add {
    width: 24px;
    height: 24px;
    display: flex;
    align-items: center;
    justify-content: center;
    font-size: 20px;
    font-weight: 300;
    color: var(--primary-color);
  }

  .empty-state {
    text-align: center;
    padding: var(--spacing-xl);
    color: var(--text-hint);
  }
</style>
