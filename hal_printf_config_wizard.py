#!/usr/bin/env python3
"""
STM32 Printf Configuration Wizard
自动生成 hal_printf_config.h 配置文件
"""

import os
import sys
from datetime import datetime

def create_config_file(uart_num, output_file="hal_printf_config.h"):
    """生成配置文件"""
    
    if uart_num < 1 or uart_num > 8:
        print(f"ERROR: UART number must be between 1 and 8, got {uart_num}")
        return False
    
    config_content = f'''/**
  ******************************************************************************
  * @file    hal_printf_config.h (自动生成)
  * @brief   STM32 Printf 串口号配置
  * @details STM32系列将由IDE自动检测,此文件仅配置串口号
  *          与 hal_printf_config_auto.h 配合使用
  *          
  * 配置日期: {datetime.now().strftime("%Y-%m-%d")}
  * 串口选择: USART{uart_num}
  ******************************************************************************
  */

#ifndef __HAL_PRINTF_CONFIG_H
#define __HAL_PRINTF_CONFIG_H

/* ============================================================================
 * 串口选择 - 供 hal_printf_config_auto.h 使用
 * ============================================================================
 */

/**
 * @brief Select which UART/USART to use for printf output
 * Supported range: 1-8
 * 
 * Default: 1 (USART1) - 最常用的串口
 * 
 * 选择说明:
 * - UART1: 最常见的调试/printf输出端口
 * - UART2: 常用于其他通信
 * - UART3-8: 根据需要选择可用的串口
 */
#define HAL_PRINTF_AUTO_USE_UART    {uart_num}

/**
 * @brief Timeout for UART transmission (milliseconds)
 * 传输超时 (毫秒) - 通常无需修改
 */
#define HAL_PRINTF_TIMEOUT          (1000U)

/**
 * @brief Enable automatic printf initialization at startup
 * 启用自动初始化 - 在启动时自动初始化printf
 * 
 * 初始化方式:
 * 1. Main Patch: 需要链接器配置 --wrap=main
 * 2. Constructor: 编译器属性 (GCC/AC6/LLVM)
 * 3. Manual: 在main()中调用 hal_printf_init_if_needed()
 */
#define HAL_PRINTF_AUTO_INIT

/**
 * @brief Enable debug output during initialization
 * 取消注释以查看初始化调试信息
 */
// #define HAL_PRINTF_DEBUG_ENABLE

/* ============================================================================
 * 尝试链接器 main 补丁 (Optional)
 * ============================================================================
 * 
 * 如果在 Keil 中配置了 --wrap=main,取消下行注释:
 * #define USE_MAIN_PATCH
 * 
 * Keil MDK 配置步骤:
 * 1. Project → Options for Target → Linker
 * 2. Misc controls: --wrap=main
 * 3. 取消注释此宏即可启用 main patch
 */
// #define USE_MAIN_PATCH

#endif /* __HAL_PRINTF_CONFIG_H */
'''
    
    # 写入文件
    try:
        with open(output_file, 'w', encoding='utf-8') as f:
            f.write(config_content)
        return True
    except Exception as e:
        print(f"ERROR: Could not write config file: {e}")
        return False

def main():
    """主程序"""
    
    print("=" * 70)
    print("STM32 Printf 配置向导 (Configuration Wizard)")
    print("=" * 70)
    print()
    print("请选择要使用的串口号 (Select UART number):")
    print()
    print("常见选择 (Common choices):")
    print("  1 - USART1 (最常见 / Most common) ← 默认推荐")
    print("  2 - USART2")
    print("  3 - USART3")
    print("  4 - UART4")
    print("  5 - UART5")
    print("  6 - USART6")
    print("  7 - UART7")
    print("  8 - UART8")
    print()
    
    # 获取用户输入
    while True:
        try:
            user_input = input("请输入串口号 (1-8) [默认: 1]: ").strip()
            
            if user_input == "" or user_input == "1":
                uart_num = 1
            else:
                uart_num = int(user_input)
            
            if 1 <= uart_num <= 8:
                break
            else:
                print(f"错误: 请输入 1-8 之间的数字")
                continue
        except ValueError:
            print("错误: 输入必须是数字")
            continue
    
    print()
    print(f"✓ 已选择: UART{uart_num}")
    print()
    
    # 创建配置文件
    output_file = "hal_printf_config.h"
    print(f"正在生成配置文件: {output_file}...")
    
    if create_config_file(uart_num, output_file):
        print(f"✓ 配置文件已生成: {output_file}")
        print()
        print("=" * 70)
        print("配置完成! 接下来:")
        print("=" * 70)
        print()
        print("1. 在您的项目中包含:")
        print("   #include \"hal_printf_config.h\"")
        print("   #include \"hal_printf.h\"")
        print()
        print("2. 初始化UART (通过CubeMX或HAL):")
        print("   MX_USART1_UART_Init();  // 或您选择的串口")
        print()
        print("3. 现在可以使用 printf():")
        print("   printf(\"Hello STM32!\\r\\n\");")
        print()
        print("4. 如果使用 Main Patch 初始化:")
        print("   - 编辑 hal_printf_config.h")
        print("   - 取消注释: //#define USE_MAIN_PATCH")
        print("   - 在 Keil 中配置链接器: --wrap=main")
        print()
        print("=" * 70)
        return True
    else:
        print(f"✗ 生成配置文件失败")
        return False

if __name__ == "__main__":
    success = main()
    sys.exit(0 if success else 1)
