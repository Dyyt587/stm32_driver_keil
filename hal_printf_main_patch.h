/**
  ******************************************************************************
  * @file    hal_printf_main_patch.h
  * @brief   Printf Main Function Patch - Header with Declarations and Usage Guide
  * @details Declares functions for printf auto-initialization via main() wrapping
  * @author  STM32Community
  ******************************************************************************
  */

#ifndef __HAL_PRINTF_MAIN_PATCH_H
#define __HAL_PRINTF_MAIN_PATCH_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
 * @brief Initialize printf if not already initialized
 * @details Can be called manually or used as fallback initialization method
 * @return 0 if success, -1 if failed
 * 
 * @usage:
 *   int main() {
 *       hal_printf_init_if_needed();  // Ensures printf is ready
 *       printf("Hello World\r\n");
 *       return 0;
 *   }
 */
int hal_printf_init_if_needed(void);

/* ============================================================================
 * INITIALIZATION METHODS COMPARISON TABLE
 * ============================================================================
 * 
 * Three automatic initialization methods available:
 * 
 * +------------------+----------+-----------+-------------+---------------+
 * | Method           | Compiler | Effort    | Reliability | Auto          |
 * +------------------+----------+-----------+-------------+---------------+
 * | Main Patch       | All*     | Config    | Excellent   | Full          |
 * | (--wrap=main)    |          | linker    |   99%       |               |
 * +------------------+----------+-----------+-------------+---------------+
 * | Constructor      | GCC/AC6  | Define    | Good        | Yes           |
 * | (__attribute__)  | LLVM     | macro     |   95%       |               |
 * +------------------+----------+-----------+-------------+---------------+
 * | Manual Call      | All      | 1 line    | Depends on  | No            |
 * | (hal_printf_i)   |          | of code   | programmer  |               |
 * +------------------+----------+-----------+-------------+---------------+
 * 
 * * Main Patch works with: Arm Compiler 5/6, GCC, LLVM/Clang
 *   (NOT directly with IAR - use constructor instead)
 * 
 * ============================================================================
 * QUICK START GUIDE
 * ============================================================================
 * 
 * === Method 1: Main Patch (RECOMMENDED for most projects) ===
 * 
 * Step 1: Include this file in your project
 *   - Add hal_printf_main_patch.c to your compiler sources
 *   - Add hal_printf_main_patch.h to your includes
 * 
 * Step 2: Configure linker to wrap main()
 *   
 *   For Keil MDK:
 *   - Project → Options for Target → Linker
 *   - Misc controls: --wrap=main
 *   
 *   For STM32CubeIDE / MCUXpresso:
 *   - Project Properties → C/C++ Build → Settings → MCU C Linker
 *   - Other linker flags: -Wl,--wrap=main
 * 
 * Step 3: Write your main() normally - printf will already be initialized!
 *   
 *   int main(void) {
 *       printf("Printf works automatically!\r\n");
 *       while(1);
 *       return 0;
 *   }
 * 
 * That's it! Printf is already initialized before main() runs.
 * 
 * === Method 2: Constructor (use if linker wrapping unavailable) ===
 * 
 * Step 1: Define the constructor auto-init in hal_printf_main_patch.c
 *   - Define: HAL_PRINTF_USE_CONSTRUCTOR
 *   - E.g., in project settings: -DHAL_PRINTF_USE_CONSTRUCTOR
 * 
 * Step 2: No other changes needed - printf auto-initializes at startup
 * 
 * === Method 3: Manual Initialization ===
 * 
 * Step 1: Call initialization from main()
 *   
 *   int main(void) {
 *       // Initialize UART first (via CubeMX generated code or HAL functions)
 *       MX_USART1_UART_Init();
 *       
 *       // Then initialize printf
 *       hal_printf_init_if_needed();
 *       
 *       // Now printf works
 *       printf("Hello World!\r\n");
 *       return 0;
 *   }
 * 
 * ============================================================================
 * CONFIGURATION OPTIONS
 * ============================================================================
 * 
 * The following macros can be defined to customize behavior:
 * 
 * HAL_PRINTF_USE_CONSTRUCTOR
 *   - Use constructor method instead of linker wrapping
 *   - Enables __attribute__((constructor(101)))
 *   - Supported: GCC, Arm Compiler 6, LLVM
 *   - Define in project compiler settings
 * 
 * PRINTF_MAIN_PATCH_DEBUG
 *   - Enable debug output during initialization
 *   - Prints init status to UART before printf is fully ready
 *   - Uncomment in hal_printf_main_patch.c or define in project settings
 * 
 * ============================================================================
 * TROUBLESHOOTING
 * ============================================================================
 * 
 * Problem: Printf not working after including main patch
 * Solution:
 *   1. Ensure --wrap=main is in linker settings
 *   2. Check that UART is initialized before main() by CubeMX
 *   3. Verify hal_printf_config.h or hal_printf_config_auto.h is included
 *   4. Define PRINTF_MAIN_PATCH_DEBUG to see initialization messages
 * 
 * Problem: Compilation error "undefined reference to __wrap_main"
 * Solution:
 *   1. Add hal_printf_main_patch.c to compiler source files
 *   2. Ensure --wrap=main is configured in linker settings
 *   3. Rebuild entire project (not just modified files)
 * 
 * Problem: Linker error about multiple main() definitions
 * Solution:
 *   1. Remove duplicate main() definitions
 *   2. Ensure only one hal_printf_main_patch.c is linked
 *   3. Check for lib files that also define main()
 * 
 * Problem: Printf initialized but output appears garbled
 * Solution:
 *   1. Verify UART baudrate matches terminal (usually 115200)
 *   2. Check HAL_PRINTF_AUTO_USE_UART matches physical UART connection
 *   3. Verify UART GPIO pins are correctly configured by CubeMX
 * 
 * ============================================================================
 * DETAILED IMPLEMENTATION NOTES
 * ============================================================================
 * 
 * How Linker Wrapping Works:
 * 
 * Normal flow (without wrapping):
 *   Reset Vector → Startup Code → main() → User Code
 * 
 * With --wrap=main:
 *   Reset Vector → Startup Code → __wrap_main() → {
 *     hal_printf_init_auto();  // Initialize printf
 *     return __real_main();     // Call real main()
 *   }
 * 
 * This means printf is initialized BEFORE your main() runs, even before
 * static constructors on some architectures (depending on linker script).
 * 
 * Supported Architectures:
 *   ✓ STM32F0/F1/F2/F3/F4/F7
 *   ✓ STM32H5/H7
 *   ✓ STM32L0/L1/L4/L5
 *   ✓ STM32G0/G4
 *   ✓ STM32C0/C5
 *   ✓ STM32U0/U3/U5
 *   ✓ STM32WB/WBA/WL
 * 
 * IDE Support:
 *   ✓ Keil µVision (Arm Compiler 5 & 6)
 *   ✓ STM32CubeIDE (GCC)
 *   ✓ MCUXpresso (GCC)
 *   ✓ SEGGER Embedded Studio
 *   ~ IAR Embedded Workbench (use constructor method)
 *   ~ ARM DS-5 (may need custom linker script)
 * 
 * ============================================================================
 */

#ifdef __cplusplus
}
#endif

#endif /* __HAL_PRINTF_MAIN_PATCH_H */
