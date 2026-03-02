# PDACode - Portable Driver Architecture Code Generator

基于PDA (Portable Driver Architecture) 设计原则的嵌入式驱动代码自动配置与生成工具。

## 项目架构

```
PDACode/
├── core/                          # 核心层（PDA接口定义）
│   ├── driver_interfaces.h        # 硬件抽象接口
│   ├── driver_types.h             # 核心类型定义
│   ├── driver_context.h           # 统一设备上下文
│   ├── driver_config.h            # 编译时配置宏
│   └── driver_registry.h          # 驱动注册机制
│
├── config/                        # 配置系统
│   ├── schema.json                # 配置文件JSON Schema
│   └── mcu_database.json          # MCU引脚数据库
│
├── modules/                       # 驱动模块库
│   └── module_metadata.json       # 模块元数据
│
├── generator/                     # 代码生成引擎
│   ├── generator.py               # 代码生成器主程序
│   ├── template/                  # 代码模板
│   │   ├── main.h.j2
│   │   ├── main.c.j2
│   │   ├── bsp.h.j2
│   │   ├── bsp.c.j2
│   │   ├── drivers.h.j2
│   │   ├── drivers.c.j2
│   │   └── config.h.j2
│   ├── requirements.txt           # Python依赖
│   └── __init__.py
│
├── frontend/                      # 前端可视化界面
│   ├── src/
│   │   ├── components/            # Svelte组件
│   │   │   ├── App.svelte
│   │   │   ├── Canvas.svelte      # 画布组件（原理图绘制）
│   │   │   ├── ModuleNode.svelte  # 模块节点
│   │   │   ├── MCUBoard.svelte    # MCU板子
│   │   │   ├── PropertiesPanel.svelte  # 属性面板
│   │   │   ├── Sidebar.svelte    # 侧边栏
│   │   │   └── Toolbar.svelte    # 工具栏
│   │   ├── stores/               # 状态管理
│   │   │   ├── configStore.js    # 配置状态
│   │   │   └── moduleStore.js    # 模块库状态
│   │   ├── App.svelte            # 主应用
│   │   ├── main.js               # 入口文件
│   │   └── app.css               # 全局样式
│   ├── index.html
│   ├── package.json
│   └── vite.config.js
│
├── backend/                       # 后端服务
│   ├── api/                       # API路由
│   │   ├── modules.js             # 模块库API
│   │   ├── platforms.js           # 平台API
│   │   └── generate.js            # 代码生成API
│   ├── server.js                  # Node.js服务器
│   └── package.json
│
└── README.md
```

## PDA 设计原则

1. **严格的能力注入** - 驱动内部不包含硬件平台头文件，外部依赖通过函数指针注入
2. **上下文与对象化** - 所有API第一个参数是设备句柄指针，零全局状态
3. **内存管理所有权** - 调用者分配内存，驱动不进行动态分配
4. **时序与并发抽象** - 通过注入的延时函数兼容裸机和RTOS
5. **数据与平台无关性** - 使用stdint.h标准类型，通过移位处理字节序
6. **统一错误码** - 返回库内定义的统一枚举

## 快速开始

### 安装依赖

**Python依赖（代码生成器）：**
```bash
cd generator
pip install -r requirements.txt
```

**Node.js依赖（后端）：**
```bash
cd backend
npm install
```

**前端依赖：**
```bash
cd frontend
npm install
```

### 运行项目

**启动后端服务：**
```bash
cd backend
npm start
```

**启动前端开发服务器：**
```bash
cd frontend
npm run dev
```

访问 http://localhost:5173 查看可视化界面。

### 使用代码生成器

```bash
python3 generator/generator.py path/to/project.json -o output
```

### 验证配置

```bash
python3 generator/generator.py path/to/project.json --validate
```

## 配置文件示例

```json
{
  "version": "1.0.0",
  "project_name": "MyProject",
  "mcu": {
    "platform": "stm32",
    "model": "stm32f103c8t6",
    "clock_mhz": 72
  },
  "modules": [
    {
      "id": "mpu6050_1",
      "type": "sensors/mpu6050",
      "name": "IMU",
      "bus": {
        "type": "i2c",
        "instance": "i2c1",
        "address": 104
      },
      "pins": {
        "scl": "pb6",
        "sda": "pb7"
      },
      "config": {
        "accel_range": "2g",
        "gyro_range": "250dps"
      }
    }
  ],
  "connections": [],
  "generator": {
    "output_dir": "./output",
    "include_comments": true,
    "use_assert": false,
    "enable_debug": false
  }
}
```

## 功能特性

### 可视化界面
- 拖拽式模块布局
- MCU板子和模块节点可视化
- 引脚连线绘制
- 实时属性编辑
- 配置导入/导出

### 支持的MCU平台
- STM32 (F1, F4系列)
- ESP32
- NRF52
- Linux用户态

### 模块库
- 传感器: MPU6050, BME280
- 显示: SSD1306, ST7789
- 通信: ESP8266, nRF24L01+
- 输出: LED, Relay
- 输入: Button
- 存储: SD Card

### 生成的代码
- 符合PDA准则的驱动代码
- 平台无关的BSP层
- 可配置的初始化代码
- 统一的错误处理

## API接口

### 健康检查
```
GET /api/health
```

### 获取所有模块
```
GET /api/modules
```

### 获取指定模块
```
GET /api/modules/:type
```

### 获取平台列表
```
GET /api/platforms
```

### 获取MCU列表
```
GET /api/platforms/:platform/mcus
```

### 生成代码
```
POST /api/generate
Body: { config: object, options?: { outputDir?: string, validateOnly?: boolean } }
```

## 许可证

MIT License
