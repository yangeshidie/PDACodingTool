/**
 * Modules API
 * 处理模块相关的API请求
 */

import express from 'express';
import { fileURLToPath } from 'url';
import { dirname, join } from 'path';
import { readFileSync } from 'fs';

const __filename = fileURLToPath(import.meta.url);
const __dirname = dirname(__filename);
const router = express.Router();

// Load module metadata
const MODULE_METADATA_PATH = join(__dirname, '../../modules/module_metadata.json');

/**
 * GET /api/modules
 * 获取所有模块列表
 */
router.get('/', (req, res) => {
  try {
    const metadata = JSON.parse(readFileSync(MODULE_METADATA_PATH, 'utf-8'));
    const modules = Object.entries(metadata.modules).map(([key, value]) => ({
      id: key,
      ...value
    }));
    res.json(modules);
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

/**
 * GET /api/modules/:type
 * 获取指定类型的模块
 */
router.get('/:type', (req, res) => {
  try {
    const metadata = JSON.parse(readFileSync(MODULE_METADATA_PATH, 'utf-8'));
    const module = metadata.modules[req.params.type];

    if (!module) {
      return res.status(404).json({ error: 'Module not found' });
    }

    res.json({
      id: req.params.type,
      ...module
    });
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

/**
 * GET /api/modules/categories/:category
 * 获取指定分类的模块
 */
router.get('/categories/:category', (req, res) => {
  try {
    const metadata = JSON.parse(readFileSync(MODULE_METADATA_PATH, 'utf-8'));
    const modules = Object.entries(metadata.modules)
      .filter(([_, value]) => value.category === req.params.category)
      .map(([key, value]) => ({
        id: key,
        ...value
      }));

    res.json(modules);
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

/**
 * GET /api/modules/categories
 * 获取所有模块分类
 */
router.get('/categories', (req, res) => {
  try {
    const metadata = JSON.parse(readFileSync(MODULE_METADATA_PATH, 'utf-8'));
    const categories = [...new Set(
      Object.values(metadata.modules).map(m => m.category)
    )].sort();

    res.json(categories);
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

export default router;
