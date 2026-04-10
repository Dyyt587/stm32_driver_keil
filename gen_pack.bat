@echo off
REM CMSIS Pack Generator Script for STM32F4xx HAL Driver Pack (Windows)
REM Version: 1.0
REM Date: 2026-04-11

REM Check if Python is available
python --version >nul 2>&1
if errorlevel 1 (
    echo Python is not installed or not in PATH
    exit /b 1
)

REM Create output directory
if not exist "cmsis-pack" mkdir cmsis-pack

REM Run the pack generation process
echo Generating CMSIS Pack...

REM Get current directory name for version info
for %%I in (.) do set current_dir=%%~nI

REM Package information (from PDSC file)
set VENDOR=STM32Community
set PACK_NAME=STM32_DRIVE_KEIL
set VERSION=1.1.0
set DATE=%date%

REM Create the pack using Python zip module
python -c "import shutil; shutil.make_archive('cmsis-pack/%s.%s.%s', 'zip', '.', None); import os; os.rename('cmsis-pack/%s.%s.%s.zip', 'cmsis-pack/%s.%s.%s.pack')" %VENDOR%.%PACK_NAME%.%VERSION% %VENDOR%.%PACK_NAME%.%VERSION% %VENDOR%.%PACK_NAME%.%VERSION%

if %errorlevel% equ 0 (
    echo Pack generation completed successfully!
    echo.
    echo Generated pack file: cmsis-pack\%VENDOR%.%PACK_NAME%.%VERSION%.pack
    echo.
    echo To install this pack:
    echo 1. Copy the .pack file to: C:\Keil_v5\ARM\PACK\
    echo 2. Restart Keil uVision
    echo 3. The pack will appear in Device Database
) else (
    echo Pack generation failed!
    exit /b 1
)

pause
