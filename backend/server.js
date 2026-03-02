/**
 * PDACode Backend Server
 * 提供 API 服务：模块管理、平台管理、代码生成
 */

import express from 'express';
import cors from 'cors';
import bodyParser from 'body-parser';
import { fileURLToPath } from 'url';
import { dirname, join } from 'path';
import modulesRouter from './api/modules.js';
import platformsRouter from './api/platforms.js';
import generateRouter from './api/generate.js';

const __filename = fileURLToPath(import.meta.url);
const __dirname = dirname(__filename);

// Create Express app
const app = express();
const PORT = process.env.PORT || 3000;

// Middleware
app.use(cors());
app.use(bodyParser.json());
app.use(bodyParser.urlencoded({ extended: true }));

// Serve static files from frontend (if in production)
app.use(express.static(join(__dirname, '../frontend/dist')));

// API Routes
app.use('/api/modules', modulesRouter);
app.use('/api/platforms', platformsRouter);
app.use('/api/generate', generateRouter);

// Health check endpoint
app.get('/api/health', (req, res) => {
  res.json({
    status: 'ok',
    version: '1.0.0',
    timestamp: new Date().toISOString()
  });
});

// Serve frontend for all other routes (SPA fallback)
app.get('*', (req, res) => {
  res.sendFile(join(__dirname, '../frontend/dist/index.html'));
});

// Error handling middleware
app.use((err, req, res, next) => {
  console.error('Error:', err);
  res.status(500).json({
    error: err.message || 'Internal server error'
  });
});

// Start server
app.listen(PORT, () => {
  console.log(`PDACode Backend Server running on port ${PORT}`);
  console.log(`Health check: http://localhost:${PORT}/api/health`);
  console.log(`API modules: http://localhost:${PORT}/api/modules`);
  console.log(`API platforms: http://localhost:${PORT}/api/platforms`);
  console.log(`API generate: http://localhost:${PORT}/api/generate`);
});

export default app;
