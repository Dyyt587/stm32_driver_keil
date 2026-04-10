#!/usr/bin/env python3
"""
STM32Community CMSIS-Pack 生成器
自动版本管理 - 严格遵循 CMSIS-Pack 1.7.7 标准
"""

import os
import sys
import shutil
import zipfile
import re
from pathlib import Path
from datetime import datetime

# Pack 信息（必须与 PDSC 文件匹配）
VENDOR = "STM32Community"
PACK_NAME = "STM32_DRIVE_KEIL"
PDSC_FILENAME = f"{VENDOR}.{PACK_NAME}.pdsc"

# 输出目录
OUTPUT_DIR = "cmsis-pack"

def extract_version_from_pdsc():
    """从 PDSC 文件中提取当前版本号"""
    try:
        with open(PDSC_FILENAME, 'r', encoding='utf-8') as f:
            content = f.read()
            match = re.search(r'<version>(\d+\.\d+\.\d+)</version>', content)
            if match:
                return match.group(1)
    except Exception as e:
        print(f"Warning: Could not read version from PDSC: {e}")
    return "1.1.14"  # 默认版本

def increment_version(version):
    """递增版本号 (patch version)"""
    parts = version.split('.')
    if len(parts) >= 3:
        parts[2] = str(int(parts[2]) + 1)
        return '.'.join(parts)
    return version

def update_pdsc_version(new_version):
    """更新 PDSC 文件中的版本号并添加对应的 release 标签"""
    try:
        with open(PDSC_FILENAME, 'r', encoding='utf-8') as f:
            content = f.read()
        
        # 1. 更新主版本号
        updated_content = re.sub(
            r'<version>\d+\.\d+\.\d+</version>',
            f'<version>{new_version}</version>',
            content
        )
        
        # 2. 检查是否已有该版本的 release 标签
        if f'<release version="{new_version}"' not in updated_content:
            # 3. 在第一个 release 标签前插入新的 release 标签
            today = datetime.now().strftime("%Y-%m-%d")
            new_release = f'''    <release version="{new_version}" date="{today}">
      <description>Auto-Detection with Main Function Patch: Automatic STM32 device detection, linker-based main() patching (--wrap=main), default UART1, comprehensive documentation, and full IDE support.</description>
    </release>
    '''
            
            # 找到第一个 release 标签并在其前面插入
            release_pattern = r'(<releases>\s*)'
            match = re.search(release_pattern, updated_content)
            if match:
                insert_pos = match.end()
                updated_content = updated_content[:insert_pos] + '\n' + new_release + updated_content[insert_pos:]
        
        with open(PDSC_FILENAME, 'w', encoding='utf-8') as f:
            f.write(updated_content)
        
        print(f"📝 Updating version in PDSC file to {new_version}...")
        print(f"✓ Added release tag for version {new_version}")
        return True
    except Exception as e:
        print(f"Warning: Could not update PDSC version: {e}")
        return False

# 自动获取版本
CURRENT_VERSION = extract_version_from_pdsc()
VERSION = increment_version(CURRENT_VERSION)
PACK_FILENAME = f"{VENDOR}.{PACK_NAME}.{VERSION}.pack"

print(f"📌 Version auto-increment: {CURRENT_VERSION} → {VERSION}")

# 必须包含的文件/目录（相对于项目根目录）
REQUIRED_FILES = {
    # PDSC 文件（必须）
    PDSC_FILENAME,
    
    # 源代码
    "hal_printf.h",
    "hal_printf.c",
    "hal_printf_config.h",
    "hal_printf_config_auto.h",
    "board_init.h",
    "board_init.c",
    
    # Main Patch 支持
    "hal_printf_main_patch.c",
    "hal_printf_main_patch.h",
    
    # 配置向导
    "hal_printf_config_wizard.py",
    
    # 文档
    "PRINTF_README.md",
    "HAL_PRINTF_GUIDE.md",
    "PRINTF_QUICK_REFERENCE.md",
    "PRINTF_COMPILER_GUIDE.md",
    "PRINTF_AUTO_CONFIG_GUIDE.md",
    "PRINTF_AUTO_CONFIG_SUMMARY.md",
    "PRINTF_AUTO_DEVICE_DETECTION.md",
    "PRINTF_CONFIG_WIZARD_GUIDE.md",
    "PRINTF_CONFIG_WIZARD_SUMMARY.md",
    "QUICK_AUTO_CONFIG.md",
    "QUICK_AUTO_DETECTION.md",
    "AUTO_DEVICE_DETECTION_SUMMARY.md",
    "AUTO_DETECTION_MAIN_PATCH_SUMMARY.md",
    "EXPANDED_SERIES_SUPPORT.md",
    "CONFIG_FILES_UPDATE_SUMMARY.md",
    "MAIN_PATCH_AUTO_INIT_GUIDE.md",
    "hal_printf_integration_template.c",
    "README.md",
    "LICENSE",
    
    # 示例
    "Examples/printf_demo/printf_example.c",
    "Examples/printf_demo/README.md",
    "Examples/printf_auto_example.c",
    "Examples/printf_auto_device_example.c",
}

def create_clean_pack():
    """创建干净的、符合标准的 CMSIS-Pack"""
    
    # 创建输出目录
    if not os.path.exists(OUTPUT_DIR):
        os.makedirs(OUTPUT_DIR)
    
    pack_path = os.path.join(OUTPUT_DIR, PACK_FILENAME)
    
    # 删除旧的 Pack
    if os.path.exists(pack_path):
        os.remove(pack_path)
    
    # 更新 PDSC 版本
    update_pdsc_version(VERSION)
    
    print("=" * 70)
    print("STM32Community CMSIS-Pack 生成器 (自动版本管理)")
    print("=" * 70)
    print()
    print(f"Pack Information:")
    print(f"  Vendor:        {VENDOR}")
    print(f"  Pack Name:     {PACK_NAME}")
    print(f"  Version:       {VERSION}")
    print(f"  PDSC File:     {PDSC_FILENAME}")
    print(f"  Output:        {pack_path}")
    print()
    
    # 验证 PDSC 文件存在
    if not os.path.exists(PDSC_FILENAME):
        print(f"✗ ERROR: PDSC file not found: {PDSC_FILENAME}")
        return False
    
    print(f"✓ PDSC file found: {PDSC_FILENAME}")
    print("Creating Pack file...")
    print("-" * 70)
    
    try:
        with zipfile.ZipFile(pack_path, 'w', zipfile.ZIP_DEFLATED) as pack_zip:
            for file_path in REQUIRED_FILES:
                if os.path.exists(file_path):
                    if os.path.isfile(file_path):
                        # 添加文件
                        pack_zip.write(file_path, arcname=file_path)
                        print(f"  ✓ {file_path}")
                    elif os.path.isdir(file_path):
                        # 添加目录中的所有文件
                        for root, dirs, files in os.walk(file_path):
                            for file in files:
                                full_path = os.path.join(root, file)
                                arcname = full_path
                                pack_zip.write(full_path, arcname=arcname)
                                print(f"  ✓ {arcname}")
                else:
                    print(f"  ⚠ MISSING: {file_path}")
        
        file_size = os.path.getsize(pack_path) / 1024
        
        print()
        print("=" * 70)
        print("✓ Pack generation completed successfully!")
        print("=" * 70)
        print()
        print(f"Generated file: {os.path.abspath(pack_path)}")
        print(f"File size: {file_size:.1f} KB")
        print()
        
        # 验证 PDSC 文件在 Pack 中
        with zipfile.ZipFile(pack_path, 'r') as pack_zip:
            files_in_pack = pack_zip.namelist()
            if PDSC_FILENAME in files_in_pack:
                print(f"✓ PDSC file verified in pack: {PDSC_FILENAME}")
            else:
                print(f"✗ WARNING: PDSC file not found in pack!")
                print(f"  Files in pack: {files_in_pack}")
                return False
        
        print()
        print("Installation Instructions:")
        print("-" * 70)
        print()
        print("1. Copy to Keil MDK:")
        print(f"   {os.path.abspath(pack_path)}")
        print()
        print("   To:")
        print("   C:\\Keil_v5\\ARM\\PACK\\")
        print()
        print("2. Restart Keil µVision")
        print()
        print("3. Device Database → Manage Packs")
        print(f"   Search for: {VENDOR}")
        print()
        print("=" * 70)
        
        return True
        
    except Exception as e:
        print(f"✗ Error: {e}")
        import traceback
        traceback.print_exc()
        return False

if __name__ == "__main__":
    success = create_clean_pack()
    sys.exit(0 if success else 1)
