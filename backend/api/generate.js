/**
 * Generate API
 * 处理代码生成相关的API请求
 */

import express from 'express';
import { fileURLToPath } from 'url';
import { dirname, join } from 'path';
import { readFileSync, writeFileSync, existsSync } from 'fs';
import { execa } from 'execa';

const __filename = fileURLToPath(import.meta.url);
const __dirname = dirname(__filename);
const router = express.Router();

// Paths
const GENERATOR_SCRIPT = join(__dirname, '../../generator/generator.py');
const OUTPUT_DIR = join(__dirname, '../output');

/**
 * POST /api/generate
 * 生成代码
 * Body: { config: object, options?: { outputDir?: string, validateOnly?: boolean } }
 */
router.post('/', async (req, res) => {
  try {
    const { config, options = {} } = req.body;

    // Validate request
    if (!config) {
      return res.status(400).json({ error: 'Missing config object' });
    }

    // Create temporary config file
    const tempConfigPath = join(__dirname, `temp_${Date.now()}.json`);
    writeFileSync(tempConfigPath, JSON.stringify(config, null, 2));

    // Prepare command arguments
    const args = [tempConfigPath];
    if (options.outputDir) {
      args.push('-o', options.outputDir);
    }
    if (options.validateOnly) {
      args.push('--validate');
    }

    // Run generator
    const result = await execa('python3', [GENERATOR_SCRIPT, ...args]);

    // Clean up temp file
    if (existsSync(tempConfigPath)) {
      // Could delete, but keeping for debug purposes
    }

    res.json({
      success: true,
      output: result.stdout,
      error: result.stderr || null
    });

  } catch (error) {
    console.error('Generation error:', error);
    res.status(500).json({
      success: false,
      error: error.message,
      output: error.stdout || null,
      stderr: error.stderr || null
    });
  }
});

/**
 * POST /api/generate/validate
 * 仅验证配置
 * Body: { config: object }
 */
router.post('/validate', async (req, res) => {
  try {
    const { config } = req.body;

    if (!config) {
      return res.status(400).json({ error: 'Missing config object' });
    }

    // Create temporary config file
    const tempConfigPath = join(__dirname, `temp_validate_${Date.now()}.json`);
    writeFileSync(tempConfigPath, JSON.stringify(config, null, 2));

    // Run validator
    const result = await execa('python3', [GENERATOR_SCRIPT, tempConfigPath, '--validate']);

    res.json({
      valid: true,
      output: result.stdout
    });

  } catch (error) {
    res.status(400).json({
      valid: false,
      error: error.message,
      output: error.stdout || null,
      stderr: error.stderr || null
    });
  }
});

/**
 * GET /api/generate/output
 * 获取生成的文件列表
 */
router.get('/output', (req, res) => {
  try {
    const { readFileSync, existsSync, readdirSync } = await import('fs');

    if (!existsSync(OUTPUT_DIR)) {
      return res.json({ files: [] });
    }

    const files = readdirSync(OUTPUT_DIR, { withFileTypes: true })
      .filter(dirent => dirent.isFile())
      .map(dirent => ({
        name: dirent.name,
        path: `/api/generate/output/${dirent.name}`
      }));

    res.json({ files });
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

/**
 * GET /api/generate/output/:filename
 * 获取生成的文件内容
 */
router.get('/output/:filename', (req, res) => {
  try {
    const filePath = join(OUTPUT_DIR, req.params.filename);

    if (!existsSync(filePath)) {
      return res.status(404).json({ error: 'File not found' });
    }

    const content = readFileSync(filePath, 'utf-8');
    res.send(content);

  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

export default router;
