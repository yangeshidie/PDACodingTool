/**
 * Platforms API
 * 处理平台和MCU相关的API请求
 */

import express from 'express';
import { fileURLToPath } from 'url';
import { dirname, join } from 'path';
import { readFileSync } from 'fs';

const __filename = fileURLToPath(import.meta.url);
const __dirname = dirname(__filename);
const router = express.Router();

// Load MCU database
const MCU_DB_PATH = join(__dirname, '../../config/mcu_database.json');

/**
 * GET /api/platforms
 * 获取所有平台列表
 */
router.get('/', (req, res) => {
  try {
    const db = JSON.parse(readFileSync(MCU_DB_PATH, 'utf-8'));
    const platforms = [...new Set(
      Object.keys(db.mcus).map(key => key.split('/')[0])
    )].sort();

    res.json(platforms);
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

/**
 * GET /api/platforms/:platform/mcus
 * 获取指定平台的所有MCU型号
 */
router.get('/:platform/mcus', (req, res) => {
  try {
    const db = JSON.parse(readFileSync(MCU_DB_PATH, 'utf-8'));
    const platform = req.params.platform;
    const mcus = Object.entries(db.mcus)
      .filter(([key]) => key.startsWith(`${platform}/`))
      .map(([key, value]) => ({
        id: key,
        ...value
      }));

    res.json(mcus);
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

/**
 * GET /api/platforms/:platform/mcus/:model
 * 获取指定MCU的详细信息
 */
router.get('/:platform/mcus/:model', (req, res) => {
  try {
    const db = JSON.parse(readFileSync(MCU_DB_PATH, 'utf-8'));
    const key = `${req.params.platform}/${req.params.model}`;
    const mcu = db.mcus[key];

    if (!mcu) {
      return res.status(404).json({ error: 'MCU not found' });
    }

    res.json({
      id: key,
      ...mcu
    });
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

/**
 * GET /api/platforms/:platform/mcus/:model/pins
 * 获取指定MCU的引脚定义
 */
router.get('/:platform/mcus/:model/pins', (req, res) => {
  try {
    const db = JSON.parse(readFileSync(MCU_DB_PATH, 'utf-8'));
    const key = `${req.params.platform}/${req.params.model}`;
    const mcu = db.mcus[key];

    if (!mcu) {
      return res.status(404).json({ error: 'MCU not found' });
    }

    res.json(mcu.pinout || {});
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

/**
 * GET /api/schema
 * 获取配置文件JSON Schema
 */
router.get('/schema', (req, res) => {
  try {
    const schemaPath = join(__dirname, '../../config/schema.json');
    const schema = JSON.parse(readFileSync(schemaPath, 'utf-8'));
    res.json(schema);
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

export default router;
