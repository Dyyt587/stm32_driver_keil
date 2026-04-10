#!/usr/bin/env python3
"""
CMSIS-Pack Generator Script
Generates a .pack file from the project structure
"""

import os
import sys
import shutil
import zipfile
from pathlib import Path
from xml.etree import ElementTree as ET

# Pack configuration
VENDOR = "STM32Community"
PACK_NAME = "STM32_DRIVE_KEIL"
VERSION = "1.1.0"
OUTPUT_DIR = "cmsis-pack"

# Ignore patterns
IGNORE_PATTERNS = {
    '.git',
    '.gitignore',
    '__pycache__',
    '*.pyc',
    '.DS_Store',
    'cmsis-pack',
    '.vscode',
    'Tools',
}

def should_include_file(file_path):
    """Check if file should be included in the pack"""
    path_str = str(file_path)
    
    # Check against ignore patterns
    for pattern in IGNORE_PATTERNS:
        if pattern.startswith('*.'):
            # Extension pattern
            if path_str.endswith(pattern[1:]):
                return False
        else:
            # Directory/file pattern
            if os.sep + pattern + os.sep in path_str or path_str.endswith(os.sep + pattern):
                return False
            if pattern + os.sep in path_str:
                return False
    
    return True

def create_pack():
    """Create CMSIS Pack file"""
    
    # Create output directory if it doesn't exist
    if not os.path.exists(OUTPUT_DIR):
        os.makedirs(OUTPUT_DIR)
    
    # Pack filename
    pack_filename = f"{VENDOR}.{PACK_NAME}.{VERSION}.pack"
    pack_path = os.path.join(OUTPUT_DIR, pack_filename)
    
    # Remove old pack if exists
    if os.path.exists(pack_path):
        os.remove(pack_path)
    
    print(f"Generating CMSIS Pack: {pack_filename}")
    print(f"Vendor: {VENDOR}")
    print(f"Pack Name: {PACK_NAME}")
    print(f"Version: {VERSION}")
    print()
    
    # Create zip archive
    try:
        with zipfile.ZipFile(pack_path, 'w', zipfile.ZIP_DEFLATED) as pack_zip:
            # Scan project directory
            root_dir = os.getcwd()
            
            for root, dirs, files in os.walk(root_dir):
                # Skip ignored directories
                dirs[:] = [d for d in dirs if should_include_file(os.path.join(root, d))]
                
                for file in files:
                    file_path = os.path.join(root, file)
                    
                    # Check if file should be included
                    if should_include_file(file_path):
                        # Calculate relative path from project root
                        rel_path = os.path.relpath(file_path, root_dir)
                        
                        # Add file to zip
                        pack_zip.write(file_path, arcname=rel_path)
                        print(f"  Added: {rel_path}")
        
        print()
        print("=" * 60)
        print(f"✓ Pack generation completed successfully!")
        print(f"  Generated file: {os.path.abspath(pack_path)}")
        print(f"  File size: {os.path.getsize(pack_path) / 1024:.1f} KB")
        print()
        print("Installation Instructions:")
        print("=" * 60)
        print()
        print("1. Copy the pack file to Keil MDK installation directory:")
        print()
        print("   C:\\Keil_v5\\ARM\\PACK\\")
        print()
        print("   or")
        print()
        print("   C:\\Program Files\\Keil\\ARM\\PACK\\")
        print()
        print("2. Restart Keil µVision")
        print()
        print("3. The pack will appear in Device Database:")
        print()
        print("   Menu → Project → Manage → Pack Installer")
        print()
        print("4. You can now create projects using STM32Community devices")
        print("   and the Printf library component")
        print()
        print("=" * 60)
        
        return True
        
    except Exception as e:
        print(f"✗ Error: {e}")
        return False

if __name__ == "__main__":
    success = create_pack()
    sys.exit(0 if success else 1)
