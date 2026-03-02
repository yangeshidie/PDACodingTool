#!/usr/bin/env python3
"""
PDACode Code Generator
基于PDA准则的嵌入式驱动代码生成器
"""

import json
import os
import sys
from pathlib import Path
from typing import Dict, List, Optional, Any
from jinja2 import Environment, FileSystemLoader, Template


class ConfigParser:
    """配置文件解析器"""

    def __init__(self, config_file: str):
        self.config_file = Path(config_file)
        self.config = None
        self.schema = None
        self.mcu_db = None
        self.module_metadata = None

    def load_config(self) -> Dict:
        """加载项目配置文件"""
        with open(self.config_file, 'r', encoding='utf-8') as f:
            self.config = json.load(f)
        return self.config

    def load_schema(self, schema_file: str = "config/schema.json") -> Dict:
        """加载配置Schema"""
        with open(schema_file, 'r', encoding='utf-8') as f:
            self.schema = json.load(f)
        return self.schema

    def load_mcu_database(self, db_file: str = "config/mcu_database.json") -> Dict:
        """加载MCU数据库"""
        with open(db_file, 'r', encoding='utf-8') as f:
            self.mcu_db = json.load(f)
        return self.mcu_db

    def load_module_metadata(self, metadata_file: str = "modules/module_metadata.json") -> Dict:
        """加载模块元数据"""
        with open(metadata_file, 'r', encoding='utf-8') as f:
            self.module_metadata = json.load(f)
        return self.module_metadata

    def get_mcu_info(self, platform: str, model: str) -> Optional[Dict]:
        """获取MCU信息"""
        key = f"{platform}/{model}"
        return self.mcu_db.get("mcus", {}).get(key)

    def get_module_info(self, module_type: str) -> Optional[Dict]:
        """获取模块信息"""
        return self.module_metadata.get("modules", {}).get(module_type)

    def validate_config(self) -> List[str]:
        """验证配置文件"""
        errors = []

        # 检查必需字段
        required = ["version", "project_name", "mcu"]
        for field in required:
            if field not in self.config:
                errors.append(f"Missing required field: {field}")

        # 验证MCU
        if "mcu" in self.config:
            mcu = self.config["mcu"]
            if "platform" not in mcu or "model" not in mcu:
                errors.append("MCU must have platform and model fields")
            else:
                mcu_info = self.get_mcu_info(mcu["platform"], mcu["model"])
                if not mcu_info:
                    errors.append(f"MCU {mcu['platform']}/{mcu['model']} not found in database")

        # 验证模块
        if "modules" in self.config:
            for i, module in enumerate(self.config["modules"]):
                required = ["id", "type", "name", "bus", "pins"]
                for field in required:
                    if field not in module:
                        errors.append(f"Module {i}: Missing required field: {field}")

                # 验证模块类型存在
                if "type" in module:
                    module_info = self.get_module_info(module["type"])
                    if not module_info:
                        errors.append(f"Module {i}: Unknown module type: {module['type']}")

        return errors


class CodeGenerator:
    """代码生成器"""

    def __init__(self, parser: ConfigParser, output_dir: str = "output"):
        self.parser = parser
        self.output_dir = Path(output_dir)
        self.output_dir.mkdir(parents=True, exist_ok=True)
        self.env = Environment(
            loader=FileSystemLoader('generator/template'),
            trim_blocks=True,
            lstrip_blocks=True
        )

        # 注册自定义过滤器
        self.env.filters['to_upper'] = lambda s: s.upper()
        self.env.filters['to_camel'] = self._to_camel_case
        self.env.filters['to_snake'] = self._to_snake_case
        self.env.filters['pin_to_macro'] = self._pin_to_macro

    @staticmethod
    def _to_camel_case(s: str) -> str:
        """转换为大驼峰命名"""
        parts = s.replace('_', ' ').split()
        return ''.join(p.capitalize() for p in parts)

    @staticmethod
    def _to_snake_case(s: str) -> str:
        """转换为蛇形命名"""
        import re
        s1 = re.sub('(.)([A-Z][a-z]+)', r'\1_\2', s)
        return re.sub('([a-z0-9])([A-Z])', r'\1_\2', s1).lower()

    @staticmethod
    def _pin_to_macro(pin: str) -> str:
        """将引脚名称转换为宏定义"""
        pin = pin.upper()
        return f"PIN_{pin.replace('.', '_')}"

    def generate(self) -> Dict[str, str]:
        """生成代码"""
        results = {}

        config = self.parser.config
        mcu = config.get("mcu", {})
        modules = config.get("modules", [])
        generator_config = config.get("generator", {})

        # 生成主头文件
        results["main.h"] = self._generate_main_h(config, mcu, modules)

        # 生成主源文件
        results["main.c"] = self._generate_main_c(config, mcu, modules)

        # 生成BSP层
        results["bsp.h"] = self._generate_bsp_h(config, mcu, modules)
        results["bsp.c"] = self._generate_bsp_c(config, mcu, modules)

        # 生成驱动初始化文件
        results["drivers.h"] = self._generate_drivers_h(config, mcu, modules)
        results["drivers.c"] = self._generate_drivers_c(config, mcu, modules)

        # 生成配置头文件
        results["config.h"] = self._generate_config_h(config, mcu, modules)

        return results

    def _generate_main_h(self, config: Dict, mcu: Dict, modules: List[Dict]) -> str:
        """生成main.h"""
        template = self.env.get_template('main.h.j2')
        return template.render(
            config=config,
            mcu=mcu,
            modules=modules,
            project_name=config.get("project_name", "Project")
        )

    def _generate_main_c(self, config: Dict, mcu: Dict, modules: List[Dict]) -> str:
        """生成main.c"""
        template = self.env.get_template('main.c.j2')
        return template.render(
            config=config,
            mcu=mcu,
            modules=modules,
            project_name=config.get("project_name", "Project")
        )

    def _generate_bsp_h(self, config: Dict, mcu: Dict, modules: List[Dict]) -> str:
        """生成bsp.h"""
        template = self.env.get_template('bsp.h.j2')
        return template.render(
            config=config,
            mcu=mcu,
            modules=modules
        )

    def _generate_bsp_c(self, config: Dict, mcu: Dict, modules: List[Dict]) -> str:
        """生成bsp.c"""
        template = self.env.get_template('bsp.c.j2')
        return template.render(
            config=config,
            mcu=mcu,
            modules=modules
        )

    def _generate_drivers_h(self, config: Dict, mcu: Dict, modules: List[Dict]) -> str:
        """生成drivers.h"""
        template = self.env.get_template('drivers.h.j2')
        return template.render(
            config=config,
            mcu=mcu,
            modules=modules
        )

    def _generate_drivers_c(self, config: Dict, mcu: Dict, modules: List[Dict]) -> str:
        """生成drivers.c"""
        template = self.env.get_template('drivers.c.j2')
        return template.render(
            config=config,
            mcu=mcu,
            modules=modules
        )

    def _generate_config_h(self, config: Dict, mcu: Dict, modules: List[Dict]) -> str:
        """生成config.h"""
        template = self.env.get_template('config.h.j2')
        return template.render(
            config=config,
            mcu=mcu,
            modules=modules
        )

    def write_files(self, files: Dict[str, str]):
        """写入生成的文件"""
        for filename, content in files.items():
            filepath = self.output_dir / filename
            with open(filepath, 'w', encoding='utf-8') as f:
                f.write(content)
            print(f"Generated: {filepath}")


def main():
    """主函数"""
    import argparse

    parser = argparse.ArgumentParser(description="PDACode Code Generator")
    parser.add_argument("config", help="Project configuration file")
    parser.add_argument("-o", "--output", default="output", help="Output directory")
    parser.add_argument("--validate", action="store_true", help="Only validate configuration")
    args = parser.parse_args()

    # 加载解析器
    config_parser = ConfigParser(args.config)

    try:
        config_parser.load_config()
        config_parser.load_schema()
        config_parser.load_mcu_database()
        config_parser.load_module_metadata()
    except FileNotFoundError as e:
        print(f"Error: {e}", file=sys.stderr)
        sys.exit(1)
    except json.JSONDecodeError as e:
        print(f"Error: Invalid JSON in config file: {e}", file=sys.stderr)
        sys.exit(1)

    # 验证配置
    errors = config_parser.validate_config()
    if errors:
        print("Configuration errors:", file=sys.stderr)
        for error in errors:
            print(f"  - {error}", file=sys.stderr)
        sys.exit(1)

    if args.validate:
        print("Configuration is valid!")
        sys.exit(0)

    # 生成代码
    generator = CodeGenerator(config_parser, args.output)
    files = generator.generate()
    generator.write_files(files)

    print(f"\nCode generation completed successfully!")
    print(f"Output directory: {args.output}")


if __name__ == "__main__":
    main()
