/**
  ******************************************************************************
  * @file    hal_printf_main_patch.c
  * @brief   Printf Main Function Patch - Automatic Initialization via Linker Wrapping
  * @details This file provides automatic printf initialization by wrapping the main()
  *          function using linker tricks. Include this file and configure the linker
  *          to use --wrap=main flag.
  * @author  STM32Community
  ******************************************************************************
  */

#include "hal_printf.h"
#include "hal_printf_config_auto.h"
#include <stdint.h>

/* ============================================================================
 * CONFIGURATION
 * ============================================================================
 */

/**
 * @brief Enable debug messages during initialization
 * Uncomment to see printf configuration details before main() starts
 */
// #define PRINTF_MAIN_PATCH_DEBUG

/* ============================================================================
 * LINKER WRAPPING IMPLEMENTATION
 * ============================================================================
 * 
 * How it works:
 * 1. Linker flag --wrap=main redirects calls to main() to __wrap_main()
 * 2. __wrap_main() initializes printf, then calls __real_main() (your real main)
 * 3. This happens BEFORE any user code runs
 * 
 * Configuration in Keil MDK:
 * Project → Options for Target → Linker → 
 * Misc controls: --wrap=main
 * 
 * In MCUXpresso or other IDEs:
 * Linker script or project settings: add -Wl,--wrap=main
 */

/* Extern declaration for the real main function (renamed by linker) */
extern int main(void);

/**
 * @brief Wrapper for main() - called before real main() starts
 * @details This function is called instead of main() due to linker wrap.
 *          It initializes printf, then calls the real main function.
 * @return Return value from real main() function
 * @note   This requires linker flag: --wrap=main
 */
int __wrap_main(void)
{
    /* ====================================================================
     * AUTOMATIC PRINTF INITIALIZATION
     * ==================================================================== */
    
    /* Initialize printf with auto-configured UART */
    int init_result = hal_printf_init_auto();
    
    #ifdef PRINTF_MAIN_PATCH_DEBUG
    if (init_result == 0) {
        /* Send debug message directly via HAL (before printf might be available) */
        static const char debug_msg[] = "\r\n>>> Printf Auto-Initialized by Main Patch <<<\r\n";
        const uint8_t *ptr = (const uint8_t *)debug_msg;
        while (*ptr != '\0') {
            HAL_UART_Transmit(&HAL_PRINTF_HUART, (uint8_t *)ptr, 1, 100);
            ptr++;
        }
    } else {
        /* Initialization failed - send error via HAL */
        static const char error_msg[] = "\r\n>>> Printf Initialization FAILED <<<\r\n";
        const uint8_t *ptr = (const uint8_t *)error_msg;
        while (*ptr != '\0') {
            HAL_UART_Transmit(&HAL_PRINTF_HUART, (uint8_t *)ptr, 1, 100);
            ptr++;
        }
    }
    #endif
    
    /* If initialization succeeded, printf is now ready to use */
    // if (init_result == 0) {
    //     printf("\r\n====================================\r\n");
    //     printf("Printf initialized successfully\r\n");
    //     printf("UART: %s (Auto-detected)\r\n", HAL_PRINTF_SERIES_NAME);
    //     printf("====================================\r\n");
    // }
    
    /* ====================================================================
     * CALL THE REAL MAIN FUNCTION
     * ==================================================================== */
    
    /* Now call the real main() function with all printf capability ready */
    return main();
}

/**
 * @brief Manual Initialization Function (for manual control)
 * @details Use this function if you don't want to use the linker wrapping method.
 *          Call this from your main() before using printf.
 * @return 0 if success, -1 if failed
 * @example:
 *    int main() {
 *        hal_printf_init_if_needs();
 *        printf("Hello World\r\n");
 *        return 0;
 *    }
 */
int hal_printf_init_if_needed(void)
{
    if (!hal_printf_is_initialized()) {
        return hal_printf_init_auto();
    }
    return 0;
}

/* ============================================================================
 * ALTERNATIVE: CONSTRUCTOR-BASED INITIALIZATION
 * ============================================================================
 * 
 * If linker wrapping is not available, you can use compiler constructors.
 * Uncomment HAL_PRINTF_USE_CONSTRUCTOR below to enable this method.
 * 
 * Supported compilers: GCC, Arm Compiler 6, LLVM/Clang
 * NOT supported: IAR Embedded Workbench, Keil C51
 */

#ifdef HAL_PRINTF_USE_CONSTRUCTOR

/**
 * @brief Constructor function - runs before main
 * @details Uses __attribute__((constructor)) to run before main()
 *          Priority 101 ensures it runs after system initialization
 */
__attribute__((constructor(101)))
static void hal_printf_constructor_init(void)
{
    /* Initialize printf automatically */
    hal_printf_init_auto();
}

#endif /* HAL_PRINTF_USE_CONSTRUCTOR */

/* ============================================================================
 * CONFIGURATION GUIDE FOR DIFFERENT IDEs
 * ============================================================================
 * 
 * === KEIL µVISION (MDK-ARM) ===
 * 1. Open Project → Options for Target
 * 2. Go to "Linker" tab
 * 3. In "Misc controls" field, add: --wrap=main
 * 4. Click OK and rebuild
 * 5. Printf will auto-initialize when program runs
 * 
 * === STM32CubeIDE ===
 * 1. Right-click project → Properties
 * 2. Go to C/C++ Build → Settings → MCU C Linker → Miscellaneous
 * 3. In "Other linker flags" add: -Wl,--wrap=main
 * 4. Save and rebuild
 * 
 * === MCUXpresso ===
 * 1. Right-click project → Properties
 * 2. Go to C/C++ Build → Settings → MCU C Linker → Miscellaneous
 * 3. In "Other linker flags" add: -Wl,--wrap=main
 * 4. Save and rebuild
 * 
 * === IAR Embedded Workbench ===
 * Not supported by linker wrapping. Use constructor method instead:
 * 1. Define HAL_PRINTF_USE_CONSTRUCTOR in project options
 * 2. Or call hal_printf_init_if_needed() manually from main()
 * 
 * === GCC Linker Script ===
 * If using custom linker script, ensure main is exported:
 *   ENTRY(main)
 * And pass --wrap=main during linking:
 *   arm-none-eabi-gcc ... -Wl,--wrap=main ...
 */

