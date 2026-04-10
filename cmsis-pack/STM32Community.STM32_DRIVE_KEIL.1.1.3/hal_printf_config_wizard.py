#!/usr/bin/env python3
"""
STM32 Printf Configuration Wizard
Interactive tool to generate hal_printf_config.h with user's STM32 and UART selections
"""

import os
import sys

# Configuration options - 23 STM32 Series Support
STM32_SERIES = {
    # Low-cost Series
    "1": {
        "name": "STM32C0xx",
        "define": "HAL_PRINTF_STM32C0xx",
        "description": "STM32C0 Series (C011, C031, C041, C051, C061, C071) - Low-cost",
        "uarts": ["USART1", "USART2"],
        "hal_header": "stm32c0xx_hal.h"
    },
    "2": {
        "name": "STM32C5xx",
        "define": "HAL_PRINTF_STM32C5xx",
        "description": "STM32C5 Series (C512, C513, C514, C515, C516, C517) - Low-cost Cortex-M33",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32c5xx_hal.h"
    },
    
    # Mainstream F Series
    "3": {
        "name": "STM32F0xx",
        "define": "HAL_PRINTF_STM32F0xx",
        "description": "STM32F0 Series (F030, F042, F051, F072) - Ultra-low cost",
        "uarts": ["USART1", "USART2"],
        "hal_header": "stm32f0xx_hal.h"
    },
    "4": {
        "name": "STM32F1xx",
        "define": "HAL_PRINTF_STM32F1xx",
        "description": "STM32F1 Series (F103, F107) - Classic mainstream",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32f1xx_hal.h"
    },
    "5": {
        "name": "STM32F2xx",
        "define": "HAL_PRINTF_STM32F2xx",
        "description": "STM32F2 Series (F205, F207, F215, F217) - High-performance",
        "uarts": ["USART1", "USART2", "USART3", "UART4", "UART5", "USART6"],
        "hal_header": "stm32f2xx_hal.h"
    },
    "6": {
        "name": "STM32F3xx",
        "define": "HAL_PRINTF_STM32F3xx",
        "description": "STM32F3 Series (F301, F302, F303, F334, F373) - Mixed-signal",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32f3xx_hal.h"
    },
    "7": {
        "name": "STM32F4xx",
        "define": "HAL_PRINTF_STM32F4xx",
        "description": "STM32F4 Series (F401, F405, F407, F429, F446) - High-performance",
        "uarts": ["USART1", "USART2", "USART3", "UART4", "UART5", "USART6"],
        "hal_header": "stm32f4xx_hal.h"
    },
    "8": {
        "name": "STM32F7xx",
        "define": "HAL_PRINTF_STM32F7xx",
        "description": "STM32F7 Series (F722, F745, F746, F756, F765, F767, F777, F779) - Best-in-class",
        "uarts": ["USART1", "USART2", "USART3", "UART4", "UART5", "USART6", "UART7", "UART8"],
        "hal_header": "stm32f7xx_hal.h"
    },
    
    # G Series
    "9": {
        "name": "STM32G0xx",
        "define": "HAL_PRINTF_STM32G0xx",
        "description": "STM32G0 Series (G030, G031, G041, G050, G051, G061, G070, G071, G081) - Mainstream",
        "uarts": ["USART1", "USART2"],
        "hal_header": "stm32g0xx_hal.h"
    },
    "10": {
        "name": "STM32G4xx",
        "define": "HAL_PRINTF_STM32G4xx",
        "description": "STM32G4 Series (G431, G441, G471, G473, G474, G483, G484, G491) - Motor control",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32g4xx_hal.h"
    },
    
    # H Series
    "11": {
        "name": "STM32H5xx",
        "define": "HAL_PRINTF_STM32H5xx",
        "description": "STM32H5 Series (H503, H513, H523, H533, H543, H563, H573) - New high-perf secure",
        "uarts": ["USART1", "USART2", "USART3", "UART4", "UART5", "USART6", "UART7", "UART8"],
        "hal_header": "stm32h5xx_hal.h"
    },
    "12": {
        "name": "STM32H7xx",
        "define": "HAL_PRINTF_STM32H7xx",
        "description": "STM32H7 Series (H723, H743, H745, H747, H757, H7A3, H7B3) - Top performance",
        "uarts": ["USART1", "USART2", "USART3", "UART4", "UART5", "USART6", "UART7", "UART8"],
        "hal_header": "stm32h7xx_hal.h"
    },
    
    # L Series (Ultra-low-power)
    "13": {
        "name": "STM32L0xx",
        "define": "HAL_PRINTF_STM32L0xx",
        "description": "STM32L0 Series (L010, L011, L021, L031, L041, L051, L061, L071, L081)",
        "uarts": ["USART1", "USART2"],
        "hal_header": "stm32l0xx_hal.h"
    },
    "14": {
        "name": "STM32L1xx",
        "define": "HAL_PRINTF_STM32L1xx",
        "description": "STM32L1 Series (L100, L151, L152, L162) - Ultra-low-power",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32l1xx_hal.h"
    },
    "15": {
        "name": "STM32L4xx",
        "define": "HAL_PRINTF_STM32L4xx",
        "description": "STM32L4 Series (L412, L422, L431, L441, L451, L461, L476, L496, L4P5, L4Q5, L4R5, L4S5)",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32l4xx_hal.h"
    },
    "16": {
        "name": "STM32L5xx",
        "define": "HAL_PRINTF_STM32L5xx",
        "description": "STM32L5 Series (L552, L562) - Ultra-low-power with security",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32l5xx_hal.h"
    },
    
    # N Series (AI/ML)
    "17": {
        "name": "STM32N6xx",
        "define": "HAL_PRINTF_STM32N6xx",
        "description": "STM32N6 Series (N657) - AI/ML accelerator with Cortex-M55+NPU",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32n6xx_hal.h"
    },
    
    # U Series (Ultra-low-power advanced)
    "18": {
        "name": "STM32U0xx",
        "define": "HAL_PRINTF_STM32U0xx",
        "description": "STM32U0 Series (U011, U031, U083, U093) - New ultra-low-power",
        "uarts": ["USART1", "USART2"],
        "hal_header": "stm32u0xx_hal.h"
    },
    "19": {
        "name": "STM32U3xx",
        "define": "HAL_PRINTF_STM32U3xx",
        "description": "STM32U3 Series (U313, U323, U333, U343, U353, U373, U383, U3C3, U3D3) - Advanced low-power",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32u3xx_hal.h"
    },
    "20": {
        "name": "STM32U5xx",
        "define": "HAL_PRINTF_STM32U5xx",
        "description": "STM32U5 Series (U535, U545, U575, U585, U595, U5A5) - Ultra-low-power IoT",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32u5xx_hal.h"
    },
    
    # V Series (Security)
    "21": {
        "name": "STM32V8xx",
        "define": "HAL_PRINTF_STM32V8xx",
        "description": "STM32V8 Series (V807, V817) - Security enhanced with Cortex-M85",
        "uarts": ["USART1", "USART2", "USART3"],
        "hal_header": "stm32v8xx_hal.h"
    },
    
    # W Series (Wireless)
    "22": {
        "name": "STM32WB0xx",
        "define": "HAL_PRINTF_STM32WB0xx",
        "description": "STM32WB0 Series (WB05, WB15) - Bluetooth LE wireless",
        "uarts": ["USART1", "USART2"],
        "hal_header": "stm32wb0xx_hal.h"
    },
    "23": {
        "name": "STM32WBxx",
        "define": "HAL_PRINTF_STM32WBxx",
        "description": "STM32WB Series (WB30, WB35, WB50, WB55) - Dual-core Bluetooth LE",
        "uarts": ["USART1", "USART2"],
        "hal_header": "stm32wbxx_hal.h"
    },
    "24": {
        "name": "STM32WBAxx",
        "define": "HAL_PRINTF_STM32WBAxx",
        "description": "STM32WBA Series (WBA50, WBA52, WBA54, WBA55) - Secure Bluetooth LE",
        "uarts": ["USART1", "USART2"],
        "hal_header": "stm32wbaxx_hal.h"
    },
    "25": {
        "name": "STM32WLxx",
        "define": "HAL_PRINTF_STM32WLxx",
        "description": "STM32WL Series (WL10, WL11, WL12, WL30, WL50, WL55) - LoRa/Sub-GHz wireless",
        "uarts": ["USART1", "USART2"],
        "hal_header": "stm32wlxx_hal.h"
    },
}

UART_NUMBERS = {
    "USART1": "1",
    "USART2": "2",
    "USART3": "3",
    "UART4": "4",
    "UART5": "5",
    "USART6": "6",
    "UART7": "7",
    "UART8": "8",
}

def print_header():
    print("\n" + "="*70)
    print("╔" + "="*68 + "╗")
    print("║" + " "*68 + "║")
    print("║" + "  STM32 Printf Configuration Wizard".center(68) + "║")
    print("║" + " "*68 + "║")
    print("╚" + "="*68 + "╝")
    print("="*70)

def select_stm32_series():
    print("\n📦 Step 1: Select your STM32 Series (23 Series Support!)\n")
    
    print("  Low-cost Series:")
    for key in ["1", "2"]:
        series = STM32_SERIES[key]
        print(f"    {key}. {series['description']}")
    
    print("\n  Mainstream F Series:")
    for key in ["3", "4", "5", "6", "7", "8"]:
        series = STM32_SERIES[key]
        print(f"    {key}. {series['description']}")
    
    print("\n  G Series:")
    for key in ["9", "10"]:
        series = STM32_SERIES[key]
        print(f"    {key}. {series['description']}")
    
    print("\n  H Series:")
    for key in ["11", "12"]:
        series = STM32_SERIES[key]
        print(f"    {key}. {series['description']}")
    
    print("\n  L Series (Ultra-low-power):")
    for key in ["13", "14", "15", "16"]:
        series = STM32_SERIES[key]
        print(f"    {key}. {series['description']}")
    
    print("\n  N Series (AI/ML):")
    for key in ["17"]:
        series = STM32_SERIES[key]
        print(f"    {key}. {series['description']}")
    
    print("\n  U Series (Advanced low-power):")
    for key in ["18", "19", "20"]:
        series = STM32_SERIES[key]
        print(f"    {key}. {series['description']}")
    
    print("\n  V Series (Security):")
    for key in ["21"]:
        series = STM32_SERIES[key]
        print(f"    {key}. {series['description']}")
    
    print("\n  W Series (Wireless):")
    for key in ["22", "23", "24", "25"]:
        series = STM32_SERIES[key]
        print(f"    {key}. {series['description']}")
    
    while True:
        choice = input("\n选择 (1-25): ").strip()
        if choice in STM32_SERIES:
            return choice
        print("❌ Invalid selection. Please try again.")

def select_uart(available_uarts):
    print(f"\n🔌 Step 2: Select your UART/USART\n")
    
    for idx, uart in enumerate(available_uarts, 1):
        print(f"  {idx}. {uart}")
    
    while True:
        try:
            choice = int(input(f"\n选择 (1-{len(available_uarts)}): ").strip())
            if 1 <= choice <= len(available_uarts):
                return available_uarts[choice - 1]
            print("❌ Invalid selection. Please try again.")
        except ValueError:
            print("❌ Please enter a valid number.")

def select_options():
    print(f"\n⚙️  Step 3: Additional Options\n")
    
    options = {
        "auto_init": False,
        "debug_enable": False,
        "timeout": "1000"
    }
    
    # Auto initialization
    print("  Enable Auto-Initialization?")
    print("    Automatically calls hal_printf_init_auto() on startup")
    choice = input("  (y/n, default: n): ").strip().lower()
    if choice == 'y':
        options["auto_init"] = True
        print("  ✓ Auto-initialization enabled")
    else:
        print("  ✗ Auto-initialization disabled")
    
    # Debug enable
    print("\n  Enable Debug Output?")
    print("    Prints configuration info during initialization")
    choice = input("  (y/n, default: n): ").strip().lower()
    if choice == 'y':
        options["debug_enable"] = True
        print("  ✓ Debug output enabled")
    else:
        print("  ✗ Debug output disabled")
    
    # Timeout
    print("\n  UART Transmit Timeout (milliseconds)?")
    timeout = input("  (default: 1000): ").strip()
    if timeout and timeout.isdigit():
        options["timeout"] = timeout
    print(f"  ✓ Timeout set to {options['timeout']} ms")
    
    return options

def generate_config_header(series_key, uart_name, options):
    """Generate the hal_printf_config.h file content"""
    
    series = STM32_SERIES[series_key]
    uart_define = f"HAL_PRINTF_USE_{uart_name.upper()}"
    uart_handle = uart_name.lower()  # e.g., usart1 -> huart1
    
    content = '''/**
  ******************************************************************************
  * @file    hal_printf_config.h
  * @brief   Auto-Generated Printf Configuration for STM32
  * @details This file was generated by HAL_PRINTF_CONFIG_WIZARD
  *          
  * Device Configuration:
  *   STM32 Series: {series_name}
  *   UART Device:  {uart_name}
  *   Generated:    {timestamp}
  ******************************************************************************
  */

#ifndef __HAL_PRINTF_CONFIG_H
#define __HAL_PRINTF_CONFIG_H

/* ============================================================================
 * DEVICE CONFIGURATION (Auto-Generated)
 * ============================================================================ */

/* STM32 Series Selection */
#define {series_define}

/* UART Selection */
#define {uart_define}

/* Timeout Configuration */
#define HAL_PRINTF_TIMEOUT           ({timeout}U)

/* Optional Features */
{auto_init_line}
{debug_line}

/* ============================================================================
 * INTERNAL CONFIGURATION (Do not modify below this line)
 * ============================================================================ */

/* Determine which HAL header to include */
#if defined({series_define})
  #include "{hal_header}"

  #if defined({uart_define})
    extern UART_HandleTypeDef h{uart_handle};
    #define HAL_PRINTF_HUART          h{uart_handle}
    #define HAL_PRINTF_UART_NAME      "{uart_name}"
  #else
    #error "Invalid UART selection"
  #endif

#else
  #error "Invalid STM32 series selection"
#endif

/* ============================================================================
 * API for Automatic Initialization
 * ============================================================================ */

#ifdef __cplusplus
extern "C" {{
#endif

/**
  * @brief  Automatic Printf Initialization
  * @return 0 if successful, -1 if failed
  */
int hal_printf_init_auto(void);

/**
  * @brief  Print Configuration Information
  */
void hal_printf_print_config(void);

#ifdef __cplusplus
}}
#endif

#endif /* __HAL_PRINTF_CONFIG_H */
'''.format(
        series_name=series["name"],
        series_define=series["define"],
        uart_name=uart_name,
        uart_define=uart_define,
        uart_handle=uart_handle,
        hal_header=series["hal_header"],
        timeout=options["timeout"],
        auto_init_line="/* #define HAL_PRINTF_AUTO_INIT */" if not options["auto_init"] else "#define HAL_PRINTF_AUTO_INIT",
        debug_line="/* #define HAL_PRINTF_DEBUG_ENABLE */" if not options["debug_enable"] else "#define HAL_PRINTF_DEBUG_ENABLE",
        timestamp="2026-04-11"
    )
    
    return content

def main():
    print_header()
    
    # Step 1: Select STM32 Series
    series_key = select_stm32_series()
    series = STM32_SERIES[series_key]
    print(f"\n✓ Selected: {series['name']}")
    
    # Step 2: Select UART
    uart_name = select_uart(series["uarts"])
    print(f"✓ Selected: {uart_name}")
    
    # Step 3: Additional Options
    options = select_options()
    
    # Generate config file
    print("\n" + "="*70)
    print("📝 Generating hal_printf_config.h...\n")
    
    config_content = generate_config_header(series_key, uart_name, options)
    
    # Find project root and save file
    config_file = "hal_printf_config.h"
    
    try:
        with open(config_file, 'w', encoding='utf-8') as f:
            f.write(config_content)
        
        print(f"✓ Configuration file created: {config_file}")
        print("\n" + "="*70)
        print("📋 Configuration Summary:")
        print("="*70)
        print(f"  STM32 Series: {series['name']}")
        print(f"  UART Device:  {uart_name}")
        print(f"  Timeout:      {options['timeout']} ms")
        print(f"  Auto-Init:    {'✓ Enabled' if options['auto_init'] else '✗ Disabled'}")
        print(f"  Debug Output: {'✓ Enabled' if options['debug_enable'] else '✗ Disabled'}")
        print("="*70)
        
        print("\n📚 Next Steps:")
        print("  1. Include hal_printf_config.h in your main.c")
        print("  2. Include hal_printf.h in your main.c")
        print("  3. Initialize UART: MX_USART1_UART_Init()")
        print("  4. Call: hal_printf_init_auto()")
        print("  5. Start using printf()!")
        
        print("\n" + "="*70)
        print("✨ Configuration wizard completed successfully!")
        print("="*70 + "\n")
        
        return 0
        
    except Exception as e:
        print(f"❌ Error creating configuration file: {e}")
        return 1

if __name__ == "__main__":
    sys.exit(main())
