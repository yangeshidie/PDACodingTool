/**
 * Module Store
 * 管理模块库状态
 */

import { writable, derived } from 'svelte/store';

// Initial state
const initialState = {
  modules: [],
  categories: [],
  loading: false,
  error: null,
  selectedCategory: null,
  searchQuery: ''
};

// Create writable store
function createModuleStore() {
  const { subscribe, set, update } = writable(initialState);

  return {
    subscribe,
    set,
    update,

    // Load modules from backend
    loadModules: async () => {
      update(state => ({ ...state, loading: true, error: null }));

      try {
        const response = await fetch('/api/modules');
        const modules = await response.json();

        const categories = [...new Set(modules.map(m => m.category))].sort();

        update(state => ({
          ...state,
          modules,
          categories,
          loading: false
        }));
      } catch (error) {
        update(state => ({
          ...state,
          loading: false,
          error: error.message
        }));
      }
    },

    // Get module by type
    getModule: (type) => {
      let module = null;
      update(state => {
        module = state.modules.find(m => m.id === type);
        return state;
      });
      return module;
    },

    // Set selected category
    setCategory: (category) => update(state => ({
      ...state,
      selectedCategory: category
    })),

    // Set search query
    setSearchQuery: (query) => update(state => ({
      ...state,
      searchQuery: query
    }))
  };
}

export const moduleStore = createModuleStore();

// Derived store for filtered modules
export const filteredModules = derived(
  moduleStore,
  ($store) => {
    let filtered = $store.modules;

    // Filter by category
    if ($store.selectedCategory) {
      filtered = filtered.filter(m => m.category === $store.selectedCategory);
    }

    // Filter by search query
    if ($store.searchQuery) {
      const query = $store.searchQuery.toLowerCase();
      filtered = filtered.filter(m =>
        m.name.toLowerCase().includes(query) ||
        m.description.toLowerCase().includes(query) ||
        m.id.toLowerCase().includes(query)
      );
    }

    return filtered;
  }
);
