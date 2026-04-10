/**
  ******************************************************************************
  * @file    hal_printf_config_auto.h
  * @brief   Printf Configuration with Automatic Device Detection
  * @details Auto-detects STM32 device based on compiler-defined macros
  *          No manual configuration needed - just #include this file!
  *          
  * HOW IT WORKS:
  * 1. The IDE (Keil, CubeIDE, etc.) automatically defines STM32 device macros
  *    during compilation (e.g., STM32F405xx, STM32H743xx, etc.)
  * 2. This header detects those compiler-defined macros
  * 3. Automatically selects the correct HAL header and UART settings
  * 4. User only needs to configure: UART number and optional settings
  * 
  * USAGE:
  * Step 1: #include "hal_printf_config_auto.h"  (BEFORE hal_printf.h)
  * Step 2: Optionally set HAL_PRINTF_AUTO_USE_UART (default: 1)
  * Step 3: Include the rest of HAL and use printf() normally
  ******************************************************************************
  */

#ifndef __HAL_PRINTF_CONFIG_AUTO_H
#define __HAL_PRINTF_CONFIG_AUTO_H

/* ============================================================================
 * USER CONFIGURATION (Optional)
 * ============================================================================
 */

/**
 * @brief Select which UART/USART to use for printf output
 * Default: 1 (USART1) - Most commonly used for printf on STM32
 * 
 * Supported values by series:
 * - F4/H7: 1-6, 7-8 (depending on device)
 * - L4/G4: 1-3
 * - F1: 1-3
 * - F0: 1-2
 * 
 * Auto-detection: If MAIN_PATCH_UART is defined, it overrides this setting
 */
#ifndef HAL_PRINTF_AUTO_USE_UART
    #ifdef MAIN_PATCH_UART
        #define HAL_PRINTF_AUTO_USE_UART    MAIN_PATCH_UART
    #else
        #define HAL_PRINTF_AUTO_USE_UART    1  /* Default to UART1 */
    #endif
#endif

/**
 * @brief Timeout value for UART transmission (milliseconds)
 */
#define HAL_PRINTF_TIMEOUT          (1000U)

/**
 * @brief Enable debug output during initialization
 * Uncomment to see which device was detected
 */
// #define HAL_PRINTF_DEBUG_ENABLE

/**
 * @brief Enable automatic initialization
 * If defined, hal_printf_init_auto() is called during startup
 */
// #define HAL_PRINTF_AUTO_INIT

/* ============================================================================
 * AUTOMATIC DEVICE DETECTION
 * ============================================================================
 * The following code detects which STM32 device is being used based on
 * compiler-defined macros and sets up the corresponding HAL header and UART
 * 
 * Supported series (23 total):
 * MCU Series: C0, C5, F0, F1, F2, F3, F4, F7, G0, G4, H5, H7, L0, L1, L4, L4+, L5, N6, U0, U3, U5, V8
 * Wireless Series: WB0, WB, WBA, WL
 */

/* ---- STM32C0 Series (Low-cost, Cortex-M0+) ---- */
#if defined(STM32C011xx) || defined(STM32C031xx) || defined(STM32C041xx) || \
    defined(STM32C051xx) || defined(STM32C061xx) || defined(STM32C071xx)
    
    #define HAL_PRINTF_STM32C0xx
    #define STM32C0xx_HAL
    #include "stm32c0xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32C0xx"

/* ---- STM32C5 Series (Low-cost, Cortex-M33) ---- */
#elif defined(STM32C512xx) || defined(STM32C513xx) || defined(STM32C514xx) || \
      defined(STM32C515xx) || defined(STM32C516xx) || defined(STM32C517xx)
    
    #define HAL_PRINTF_STM32C5xx
    #define STM32C5xx_HAL
    #include "stm32c5xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32C5xx"

/* ---- STM32F0 Series (Mainstream, Cortex-M0) ---- */
#elif defined(STM32F030x6) || defined(STM32F030x8) || defined(STM32F030xC) || \
      defined(STM32F042x6) || defined(STM32F048xx) || defined(STM32F051x8) || \
      defined(STM32F070x6) || defined(STM32F070xB) || defined(STM32F072xx)
    
    #define HAL_PRINTF_STM32F0xx
    #define STM32F0xx_HAL
    #include "stm32f0xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32F0xx"

/* ---- STM32F1 Series (Mainstream, Cortex-M3) ---- */
#elif defined(STM32F103xB) || defined(STM32F103xE) || defined(STM32F103xG) || \
      defined(STM32F105xC) || defined(STM32F107xC) || defined(STM32F100xE) || \
      defined(STM32F100xG) || defined(STM32F100xB)
    
    #define HAL_PRINTF_STM32F1xx
    #define STM32F1xx_HAL
    #include "stm32f1xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32F1xx"

/* ---- STM32F2 Series (High-performance, Cortex-M3) ---- */
#elif defined(STM32F205xx) || defined(STM32F207xx) || defined(STM32F215xx) || \
      defined(STM32F217xx)
    
    #define HAL_PRINTF_STM32F2xx
    #define STM32F2xx_HAL
    #include "stm32f2xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32F2xx"

/* ---- STM32F3 Series (Mixed-signal, Cortex-M4F) ---- */
#elif defined(STM32F301x8) || defined(STM32F302x8) || defined(STM32F303xx) || \
      defined(STM32F334xx) || defined(STM32F318xx) || defined(STM32F328xx) || \
      defined(STM32F358xx) || defined(STM32F373xx) || defined(STM32F378xx)
    
    #define HAL_PRINTF_STM32F3xx
    #define STM32F3xx_HAL
    #include "stm32f3xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32F3xx"

/* ---- STM32F4 Series (High-performance, Cortex-M4F) ---- */
#elif defined(STM32F401xC) || defined(STM32F401xE) || defined(STM32F405xx) || \
      defined(STM32F407xx) || defined(STM32F410xx) || defined(STM32F411xE) || \
      defined(STM32F412xx) || defined(STM32F413xx) || defined(STM32F415xx) || \
      defined(STM32F417xx) || defined(STM32F427xx) || defined(STM32F429xx) || \
      defined(STM32F437xx) || defined(STM32F439xx) || defined(STM32F446xx)
    
    #define HAL_PRINTF_STM32F4xx
    #define STM32F4xx_HAL
    #include "stm32f4xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32F4xx"

/* ---- STM32F7 Series (High-performance, Cortex-M7F) ---- */
#elif defined(STM32F722xx) || defined(STM32F723xx) || defined(STM32F732xx) || \
      defined(STM32F733xx) || defined(STM32F745xx) || defined(STM32F746xx) || \
      defined(STM32F756xx) || defined(STM32F765xx) || defined(STM32F767xx) || \
      defined(STM32F769xx) || defined(STM32F777xx) || defined(STM32F779xx)
    
    #define HAL_PRINTF_STM32F7xx
    #define STM32F7xx_HAL
    #include "stm32f7xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32F7xx"

/* ---- STM32G0 Series (Mainstream, Low-cost, Cortex-M0+) ---- */
#elif defined(STM32G030xx) || defined(STM32G031xx) || defined(STM32G041xx) || \
      defined(STM32G050xx) || defined(STM32G051xx) || defined(STM32G061xx) || \
      defined(STM32G070xx) || defined(STM32G071xx) || defined(STM32G081xx) || \
      defined(STM32G0B1xx) || defined(STM32G0C1xx)
    
    #define HAL_PRINTF_STM32G0xx
    #define STM32G0xx_HAL
    #include "stm32g0xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32G0xx"

/* ---- STM32G4 Series (Mixed-signal, Cortex-M4F) ---- */
#elif defined(STM32G431xx) || defined(STM32G441xx) || defined(STM32G471xx) || \
      defined(STM32G473xx) || defined(STM32G474xx) || defined(STM32G483xx) || \
      defined(STM32G484xx) || defined(STM32G491xx) || defined(STM32G4A1xx)
    
    #define HAL_PRINTF_STM32G4xx
    #define STM32G4xx_HAL
    #include "stm32g4xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32G4xx"

/* ---- STM32H5 Series (High-performance, Security, Cortex-M33F) ---- */
#elif defined(STM32H503xx) || defined(STM32H513xx) || defined(STM32H523xx) || \
      defined(STM32H533xx) || defined(STM32H543xx) || defined(STM32H563xx) || \
      defined(STM32H573xx) || defined(STM32H5A3xx) || defined(STM32H5E5xx)
    
    #define HAL_PRINTF_STM32H5xx
    #define STM32H5xx_HAL
    #include "stm32h5xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32H5xx"

/* ---- STM32H7 Series (High-performance, Cortex-M7F/M4F) ---- */
#elif defined(STM32H723xx) || defined(STM32H733xx) || defined(STM32H743xx) || \
      defined(STM32H753xx) || defined(STM32H745xx) || defined(STM32H755xx) || \
      defined(STM32H747xx) || defined(STM32H757xx) || defined(STM32H7A3xx) || \
      defined(STM32H7B3xx) || defined(STM32H7S0xx) || defined(STM32H7S3xx)
    
    #define HAL_PRINTF_STM32H7xx
    #define STM32H7xx_HAL
    #include "stm32h7xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32H7xx"

/* ---- STM32L0 Series (Ultra-low-power, Cortex-M0+) ---- */
#elif defined(STM32L010xx) || defined(STM32L011xx) || defined(STM32L021xx) || \
      defined(STM32L031xx) || defined(STM32L041xx) || defined(STM32L051xx) || \
      defined(STM32L061xx) || defined(STM32L071xx) || defined(STM32L081xx)
    
    #define HAL_PRINTF_STM32L0xx
    #define STM32L0xx_HAL
    #include "stm32l0xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32L0xx"

/* ---- STM32L1 Series (Ultra-low-power, Cortex-M3) ---- */
#elif defined(STM32L100xB) || defined(STM32L100xBA) || defined(STM32L100xC) || \
      defined(STM32L151xB) || defined(STM32L151xBA) || defined(STM32L151xC) || \
      defined(STM32L151xCA) || defined(STM32L151xD) || defined(STM32L151xDX) || \
      defined(STM32L152xB) || defined(STM32L152xBA) || defined(STM32L152xC) || \
      defined(STM32L152xCA) || defined(STM32L152xD) || defined(STM32L152xDX) || \
      defined(STM32L162xC) || defined(STM32L162xCA) || defined(STM32L162xD) || \
      defined(STM32L162xDX)
    
    #define HAL_PRINTF_STM32L1xx
    #define STM32L1xx_HAL
    #include "stm32l1xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32L1xx"

/* ---- STM32L4 Series (Ultra-low-power, Cortex-M4F) ---- */
#elif defined(STM32L412xx) || defined(STM32L422xx) || defined(STM32L431xx) || \
      defined(STM32L441xx) || defined(STM32L451xx) || defined(STM32L461xx) || \
      defined(STM32L476xx) || defined(STM32L486xx) || defined(STM32L496xx) || \
      defined(STM32L4A6xx) || defined(STM32L4P5xx) || defined(STM32L4Q5xx) || \
      defined(STM32L4R5xx) || defined(STM32L4S5xx) || defined(STM32L4R7xx) || \
      defined(STM32L4S7xx) || defined(STM32L4R9xx) || defined(STM32L4S9xx)
    
    #define HAL_PRINTF_STM32L4xx
    #define STM32L4xx_HAL
    #include "stm32l4xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32L4xx"

/* ---- STM32L5 Series (Ultra-low-power, Security, Cortex-M33F) ---- */
#elif defined(STM32L552xx) || defined(STM32L562xx)
    
    #define HAL_PRINTF_STM32L5xx
    #define STM32L5xx_HAL
    #include "stm32l5xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32L5xx"

/* ---- STM32N6 Series (High-performance, AI/ML, Cortex-M55 + NPU) ---- */
#elif defined(STM32N657xx)
    
    #define HAL_PRINTF_STM32N6xx
    #define STM32N6xx_HAL
    #include "stm32n6xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32N6xx"

/* ---- STM32U0 Series (Ultra-low-power, Cortex-M0+) ---- */
#elif defined(STM32U011xx) || defined(STM32U031xx) || defined(STM32U083xx) || \
      defined(STM32U093xx)
    
    #define HAL_PRINTF_STM32U0xx
    #define STM32U0xx_HAL
    #include "stm32u0xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32U0xx"

/* ---- STM32U3 Series (Ultra-low-power, Security, Cortex-M33) ---- */
#elif defined(STM32U313xx) || defined(STM32U323xx) || defined(STM32U333xx) || \
      defined(STM32U343xx) || defined(STM32U353xx) || defined(STM32U373xx) || \
      defined(STM32U383xx) || defined(STM32U3C3xx) || defined(STM32U3D3xx)
    
    #define HAL_PRINTF_STM32U3xx
    #define STM32U3xx_HAL
    #include "stm32u3xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32U3xx"

/* ---- STM32U5 Series (Ultra-low-power, Security, Cortex-M33F) ---- */
#elif defined(STM32U535xx) || defined(STM32U545xx) || defined(STM32U575xx) || \
      defined(STM32U585xx) || defined(STM32U595xx) || defined(STM32U5A5xx)
    
    #define HAL_PRINTF_STM32U5xx
    #define STM32U5xx_HAL
    #include "stm32u5xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32U5xx"

/* ---- STM32V8 Series (High-performance, Security, Cortex-M85F) ---- */
#elif defined(STM32V807xx) || defined(STM32V817xx)
    
    #define HAL_PRINTF_STM32V8xx
    #define STM32V8xx_HAL
    #include "stm32v8xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32V8xx"

/* ---- STM32WB0 Series (Wireless, Cortex-M0+, Bluetooth LE) ---- */
#elif defined(STM32WB05xx) || defined(STM32WB15xx)
    
    #define HAL_PRINTF_STM32WB0xx
    #define STM32WB0xx_HAL
    #include "stm32wb0xx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32WB0xx"

/* ---- STM32WB Series (Wireless, Cortex-M4F + M0+, Bluetooth LE/802.15.4) ---- */
#elif defined(STM32WB30xx) || defined(STM32WB35xx) || defined(STM32WB50xx) || \
      defined(STM32WB55xx) || defined(STM32WB3Axx) || defined(STM32WB5Mxx)
    
    #define HAL_PRINTF_STM32WBxx
    #define STM32WBxx_HAL
    #include "stm32wbxx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32WBxx"

/* ---- STM32WBA Series (Wireless, Security, Cortex-M33F, Bluetooth LE/802.15.4) ---- */
#elif defined(STM32WBA50xx) || defined(STM32WBA52xx) || defined(STM32WBA54xx) || \
      defined(STM32WBA55xx)
    
    #define HAL_PRINTF_STM32WBAxx
    #define STM32WBAxx_HAL
    #include "stm32wbaxx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32WBAxx"

/* ---- STM32WL Series (Wireless, Cortex-M4 + M0+, LoRa/Sub-GHz) ---- */
#elif defined(STM32WL10xx) || defined(STM32WL11xx) || defined(STM32WL12xx) || \
      defined(STM32WL30xx) || defined(STM32WL50xx) || defined(STM32WL51xx) || \
      defined(STM32WL55xx)
    
    #define HAL_PRINTF_STM32WLxx
    #define STM32WLxx_HAL
    #include "stm32wlxx_hal.h"
    #define HAL_PRINTF_SERIES_NAME "STM32WLxx"

#else
    #error "STM32 device not detected! Please ensure your IDE has defined the STM32 device macro (e.g., STM32F405xx). This is usually done automatically by Keil, CubeIDE, etc. Supported: C0/C5, F0/F1/F2/F3/F4/F7, G0/G4, H5/H7, L0/L1/L4/L5, N6, U0/U3/U5, V8, WB0/WB/WBA/WL"
#endif

/* ============================================================================
 * UART/USART SELECTION (Based on user's HAL_PRINTF_AUTO_USE_UART)
 * ============================================================================
 */

#if (HAL_PRINTF_AUTO_USE_UART == 1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_USE_USART1
    #define HAL_PRINTF_UART_NAME      "USART1"
    
#elif (HAL_PRINTF_AUTO_USE_UART == 2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_USE_USART2
    #define HAL_PRINTF_UART_NAME      "USART2"
    
#elif (HAL_PRINTF_AUTO_USE_UART == 3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_USE_USART3
    #define HAL_PRINTF_UART_NAME      "USART3"
    
#elif (HAL_PRINTF_AUTO_USE_UART == 4)
    extern UART_HandleTypeDef huart4;
    #define HAL_PRINTF_HUART          huart4
    #define HAL_PRINTF_USE_USART4
    #define HAL_PRINTF_UART_NAME      "UART4"
    
#elif (HAL_PRINTF_AUTO_USE_UART == 5)
    extern UART_HandleTypeDef huart5;
    #define HAL_PRINTF_HUART          huart5
    #define HAL_PRINTF_USE_USART5
    #define HAL_PRINTF_UART_NAME      "UART5"
    
#elif (HAL_PRINTF_AUTO_USE_UART == 6)
    extern UART_HandleTypeDef huart6;
    #define HAL_PRINTF_HUART          huart6
    #define HAL_PRINTF_USE_USART6
    #define HAL_PRINTF_UART_NAME      "USART6"
    
#elif (HAL_PRINTF_AUTO_USE_UART == 7)
    extern UART_HandleTypeDef huart7;
    #define HAL_PRINTF_HUART          huart7
    #define HAL_PRINTF_USE_USART7
    #define HAL_PRINTF_UART_NAME      "UART7"
    
#elif (HAL_PRINTF_AUTO_USE_UART == 8)
    extern UART_HandleTypeDef huart8;
    #define HAL_PRINTF_HUART          huart8
    #define HAL_PRINTF_USE_USART8
    #define HAL_PRINTF_UART_NAME      "UART8"
    
#else
    #error "HAL_PRINTF_AUTO_USE_UART must be between 1 and 8"
#endif

/* ============================================================================
 * DEBUG INFO (Optional)
 * ============================================================================
 */

#ifdef HAL_PRINTF_DEBUG_ENABLE
    #pragma message("====================================")
    #pragma message("[HAL Printf Auto-Config]")
    #pragma message("Device Detected: STM32F405xx")
    #pragma message("UART Selected:   USART1")
    #pragma message("====================================")
#endif

/* ============================================================================
 * AUTO-INITIALIZATION SUPPORT
 * ============================================================================
 * 
 * Enable automatic printf initialization at startup.
 * This requires either:
 * 1. Main function patching (--wrap=main in linker)
 * 2. Constructor attribute (__attribute__((constructor)))
 * 3. Manual call to hal_printf_init_auto() from main()
 */

#ifndef HAL_PRINTF_AUTO_INIT
    #define HAL_PRINTF_AUTO_INIT  /* Enable automatic initialization */
#endif

/* ============================================================================
 * MAIN PATCH SUPPORT (for linker-based auto-initialization)
 * ============================================================================
 * 
 * If USE_MAIN_PATCH is defined (via PDSC selection), include main patch
 * functionality. This enables automatic printf setup via linker --wrap=main
 */

#ifdef USE_MAIN_PATCH
    #include "hal_printf_main_patch.h"
#endif

#endif /* __HAL_PRINTF_CONFIG_AUTO_H */
