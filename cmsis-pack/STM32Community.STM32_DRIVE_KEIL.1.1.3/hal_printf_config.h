/**
  ******************************************************************************
  * @file    hal_printf_config.h
  * @brief   Printf Configuration for STM32 Series (23 Series Support!)
  * @details User configuration file for automatic UART selection and HAL integration
  *          Supports all major STM32 families from C0 to WL series
  *          
  * STEP 1: Select your STM32 Series (uncomment one)
  * STEP 2: Select your USART Number (uncomment one)
  * STEP 3: Optionally enable auto-initialization
  * STEP 4: #include "hal_printf.h" in your code
  * STEP 5: Call hal_printf_init_auto() and start using printf()
  ******************************************************************************
  */

#ifndef __HAL_PRINTF_CONFIG_H
#define __HAL_PRINTF_CONFIG_H

/* ============================================================================
 * STEP 1: SELECT YOUR STM32 SERIES
 * ============================================================================
 * Uncomment the series that matches your microcontroller (ONE ONLY)
 * 
 * Low-cost Series:
 */

// #define HAL_PRINTF_STM32C0xx       /* STM32C0: C011, C031, C041, C051, C061, C071 - M0+ 48MHz */
// #define HAL_PRINTF_STM32C5xx       /* STM32C5: C512, C513, C514, C515, C516, C517 - M33 144MHz */

/*
 * Mainstream F Series:
 */

#define HAL_PRINTF_STM32F4xx         /* STM32F4: F401, F405, F407, F429, F446 - M4F High-perf */
// #define HAL_PRINTF_STM32F0xx       /* STM32F0: F030, F042, F051, F072 - M0 Ultra-low cost */
// #define HAL_PRINTF_STM32F1xx       /* STM32F1: F103, F107 - M3 Classic */
// #define HAL_PRINTF_STM32F2xx       /* STM32F2: F205, F207, F215, F217 - M3 High-perf */
// #define HAL_PRINTF_STM32F3xx       /* STM32F3: F301, F302, F303, F334, F373 - M4F Mixed-signal */
// #define HAL_PRINTF_STM32F7xx       /* STM32F7: F722, F745, F746, F756, F765, F767, F777, F779 - M7F Best */

/*
 * G Series:
 */

// #define HAL_PRINTF_STM32G0xx       /* STM32G0: G030-G081, G0B1, G0C1 - M0+ 64MHz Mainstream */
// #define HAL_PRINTF_STM32G4xx       /* STM32G4: G431-G491 - M4F Motor Control */

/*
 * H Series (New/High-Performance):
 */

// #define HAL_PRINTF_STM32H5xx       /* STM32H5: H503-H573 - M33 250MHz NEW (2023) Secure */
// #define HAL_PRINTF_STM32H7xx       /* STM32H7: H723-H7B3 - M7F/M4F 600MHz Top-perf */

/*
 * L Series (Ultra-low-power):
 */

// #define HAL_PRINTF_STM32L0xx       /* STM32L0: L010, L011, L021, L031-L081 - M0+ 32MHz */
// #define HAL_PRINTF_STM32L1xx       /* STM32L1: L100, L151, L152, L162 - M3 32MHz */
// #define HAL_PRINTF_STM32L4xx       /* STM32L4: L412-L496, L4P5, L4Q5, L4R5, L4S5 - M4F 80MHz */
// #define HAL_PRINTF_STM32L5xx       /* STM32L5: L552, L562 - M33 110MHz Secure */

/*
 * N Series (AI/ML):
 */

// #define HAL_PRINTF_STM32N6xx       /* STM32N6: N657 - M55+NPU AI/ML Accelerator */

/*
 * U Series (Advanced ultra-low-power):
 */

// #define HAL_PRINTF_STM32U0xx       /* STM32U0: U011, U031, U083, U093 - M0+ 56MHz NEW (2024) */
// #define HAL_PRINTF_STM32U3xx       /* STM32U3: U313-U3D3 - M33 96MHz NEW (2025) */
// #define HAL_PRINTF_STM32U5xx       /* STM32U5: U535-U5A5 - M33 160MHz IoT */

/*
 * V Series (Security):
 */

// #define HAL_PRINTF_STM32V8xx       /* STM32V8: V807, V817 - M85F Security Enhanced */

/*
 * W Series (Wireless):
 */

// #define HAL_PRINTF_STM32WB0xx      /* STM32WB0: WB05, WB15 - M0+ Bluetooth LE */
// #define HAL_PRINTF_STM32WBxx       /* STM32WB: WB30, WB35, WB50, WB55 - Dual-core Bluetooth */
// #define HAL_PRINTF_STM32WBAxx      /* STM32WBA: WBA50-WBA55 - M33 Secure Bluetooth NEW */
// #define HAL_PRINTF_STM32WLxx       /* STM32WL: WL10-WL55 - Dual-core LoRa/Sub-GHz */

/* ============================================================================
 * STEP 2: SELECT YOUR USART NUMBER
 * ============================================================================
 * Uncomment the USART that you want to use for printf output (ONE ONLY)
 * Make sure you have initialized this USART in CubeMX FIRST!
 * 
 * Note: Not all UART numbers are available on all MCUs.
 *       Select based on your device capabilities (see datasheet)
 */

#define HAL_PRINTF_USE_USART1        /* Use USART1 (Available on all series) */
// #define HAL_PRINTF_USE_USART2      /* Use USART2 (Available on most series) */
// #define HAL_PRINTF_USE_USART3      /* Use USART3 (Available on F/G/H/L/N/U/V series) */
// #define HAL_PRINTF_USE_USART4      /* Use UART4 (Available on F2/F4/F7/H/U5 series) */
// #define HAL_PRINTF_USE_USART5      /* Use UART5 (Available on F2/F4/F7/H/U5 series) */
// #define HAL_PRINTF_USE_USART6      /* Use USART6 (Available on F2/F4/F7/H/U5 series) */
// #define HAL_PRINTF_USE_USART7      /* Use UART7 (Available on F7/H series) */
// #define HAL_PRINTF_USE_USART8      /* Use UART8 (Available on F7/H series) */

/* ============================================================================
 * STEP 3: AUTO-INITIALIZATION OPTIONS (Optional)
 * ============================================================================
 * If enabled, the library will automatically set up printf during startup
 */

/* Enable automatic initialization with default settings */
// #define HAL_PRINTF_AUTO_INIT               /* Auto call hal_printf_init_auto() */

/* Timeout value for UART transmit (in milliseconds) */
#define HAL_PRINTF_TIMEOUT           (1000U)

/* Buffer size for single character transmission (do not change) */
#define HAL_PRINTF_BUFFER_SIZE       (1U)

/* Enable debug output to verify initialization */
// #define HAL_PRINTF_DEBUG_ENABLE     /* Print debug info during init */

/* ============================================================================
 * INTERNAL CONFIGURATION (Do not modify)
 * ============================================================================
 */

/* Determine which HAL header to include */
#if defined(HAL_PRINTF_STM32C0xx)
  #define STM32C0xx_HAL
  #include "stm32c0xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32C5xx)
  #define STM32C5xx_HAL
  #include "stm32c5xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32F0xx)
  #define STM32F0xx_HAL
  #include "stm32f0xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32F1xx)
  #define STM32F1xx_HAL
  #include "stm32f1xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32F2xx)
  #define STM32F2xx_HAL
  #include "stm32f2xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #elif defined(HAL_PRINTF_USE_USART4)
    extern UART_HandleTypeDef huart4;
    #define HAL_PRINTF_HUART          huart4
    #define HAL_PRINTF_UART_NAME      "UART4"
  #elif defined(HAL_PRINTF_USE_USART5)
    extern UART_HandleTypeDef huart5;
    #define HAL_PRINTF_HUART          huart5
    #define HAL_PRINTF_UART_NAME      "UART5"
  #elif defined(HAL_PRINTF_USE_USART6)
    extern UART_HandleTypeDef huart6;
    #define HAL_PRINTF_HUART          huart6
    #define HAL_PRINTF_UART_NAME      "USART6"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32F3xx)
  #define STM32F3xx_HAL
  #include "stm32f3xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32F4xx)
  #define STM32F4xx_HAL
  #include "stm32f4xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #elif defined(HAL_PRINTF_USE_USART4)
    extern UART_HandleTypeDef huart4;
    #define HAL_PRINTF_HUART          huart4
    #define HAL_PRINTF_UART_NAME      "UART4"
  #elif defined(HAL_PRINTF_USE_USART5)
    extern UART_HandleTypeDef huart5;
    #define HAL_PRINTF_HUART          huart5
    #define HAL_PRINTF_UART_NAME      "UART5"
  #elif defined(HAL_PRINTF_USE_USART6)
    extern UART_HandleTypeDef huart6;
    #define HAL_PRINTF_HUART          huart6
    #define HAL_PRINTF_UART_NAME      "USART6"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32F7xx)
  #define STM32F7xx_HAL
  #include "stm32f7xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #elif defined(HAL_PRINTF_USE_USART4)
    extern UART_HandleTypeDef huart4;
    #define HAL_PRINTF_HUART          huart4
    #define HAL_PRINTF_UART_NAME      "UART4"
  #elif defined(HAL_PRINTF_USE_USART5)
    extern UART_HandleTypeDef huart5;
    #define HAL_PRINTF_HUART          huart5
    #define HAL_PRINTF_UART_NAME      "UART5"
  #elif defined(HAL_PRINTF_USE_USART6)
    extern UART_HandleTypeDef huart6;
    #define HAL_PRINTF_HUART          huart6
    #define HAL_PRINTF_UART_NAME      "USART6"
  #elif defined(HAL_PRINTF_USE_USART7)
    extern UART_HandleTypeDef huart7;
    #define HAL_PRINTF_HUART          huart7
    #define HAL_PRINTF_UART_NAME      "UART7"
  #elif defined(HAL_PRINTF_USE_USART8)
    extern UART_HandleTypeDef huart8;
    #define HAL_PRINTF_HUART          huart8
    #define HAL_PRINTF_UART_NAME      "UART8"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32G0xx)
  #define STM32G0xx_HAL
  #include "stm32g0xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32G4xx)
  #define STM32G4xx_HAL
  #include "stm32g4xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32H5xx)
  #define STM32H5xx_HAL
  #include "stm32h5xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #elif defined(HAL_PRINTF_USE_USART4)
    extern UART_HandleTypeDef huart4;
    #define HAL_PRINTF_HUART          huart4
    #define HAL_PRINTF_UART_NAME      "UART4"
  #elif defined(HAL_PRINTF_USE_USART5)
    extern UART_HandleTypeDef huart5;
    #define HAL_PRINTF_HUART          huart5
    #define HAL_PRINTF_UART_NAME      "UART5"
  #elif defined(HAL_PRINTF_USE_USART6)
    extern UART_HandleTypeDef huart6;
    #define HAL_PRINTF_HUART          huart6
    #define HAL_PRINTF_UART_NAME      "USART6"
  #elif defined(HAL_PRINTF_USE_USART7)
    extern UART_HandleTypeDef huart7;
    #define HAL_PRINTF_HUART          huart7
    #define HAL_PRINTF_UART_NAME      "UART7"
  #elif defined(HAL_PRINTF_USE_USART8)
    extern UART_HandleTypeDef huart8;
    #define HAL_PRINTF_HUART          huart8
    #define HAL_PRINTF_UART_NAME      "UART8"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32H7xx)
  #define STM32H7xx_HAL
  #include "stm32h7xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #elif defined(HAL_PRINTF_USE_USART4)
    extern UART_HandleTypeDef huart4;
    #define HAL_PRINTF_HUART          huart4
    #define HAL_PRINTF_UART_NAME      "UART4"
  #elif defined(HAL_PRINTF_USE_USART5)
    extern UART_HandleTypeDef huart5;
    #define HAL_PRINTF_HUART          huart5
    #define HAL_PRINTF_UART_NAME      "UART5"
  #elif defined(HAL_PRINTF_USE_USART6)
    extern UART_HandleTypeDef huart6;
    #define HAL_PRINTF_HUART          huart6
    #define HAL_PRINTF_UART_NAME      "USART6"
  #elif defined(HAL_PRINTF_USE_USART7)
    extern UART_HandleTypeDef huart7;
    #define HAL_PRINTF_HUART          huart7
    #define HAL_PRINTF_UART_NAME      "UART7"
  #elif defined(HAL_PRINTF_USE_USART8)
    extern UART_HandleTypeDef huart8;
    #define HAL_PRINTF_HUART          huart8
    #define HAL_PRINTF_UART_NAME      "UART8"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32L0xx)
  #define STM32L0xx_HAL
  #include "stm32l0xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32L1xx)
  #define STM32L1xx_HAL
  #include "stm32l1xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32L4xx)
  #define STM32L4xx_HAL
  #include "stm32l4xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32L5xx)
  #define STM32L5xx_HAL
  #include "stm32l5xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32N6xx)
  #define STM32N6xx_HAL
  #include "stm32n6xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32U0xx)
  #define STM32U0xx_HAL
  #include "stm32u0xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32U3xx)
  #define STM32U3xx_HAL
  #include "stm32u3xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32U5xx)
  #define STM32U5xx_HAL
  #include "stm32u5xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32V8xx)
  #define STM32V8xx_HAL
  #include "stm32v8xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #elif defined(HAL_PRINTF_USE_USART3)
    extern UART_HandleTypeDef huart3;
    #define HAL_PRINTF_HUART          huart3
    #define HAL_PRINTF_UART_NAME      "USART3"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32WB0xx)
  #define STM32WB0xx_HAL
  #include "stm32wb0xx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32WBxx)
  #define STM32WBxx_HAL
  #include "stm32wbxx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32WBAxx)
  #define STM32WBAxx_HAL
  #include "stm32wbaxx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#elif defined(HAL_PRINTF_STM32WLxx)
  #define STM32WLxx_HAL
  #include "stm32wlxx_hal.h"
  
  #if defined(HAL_PRINTF_USE_USART1)
    extern UART_HandleTypeDef huart1;
    #define HAL_PRINTF_HUART          huart1
    #define HAL_PRINTF_UART_NAME      "USART1"
  #elif defined(HAL_PRINTF_USE_USART2)
    extern UART_HandleTypeDef huart2;
    #define HAL_PRINTF_HUART          huart2
    #define HAL_PRINTF_UART_NAME      "USART2"
  #else
    #error "Please select a USART number (HAL_PRINTF_USE_USARTx)"
  #endif

#else
  #error "No STM32 series selected! Please define one: HAL_PRINTF_STM32Cxxx / STM32Fxxx / STM32Gxxx / STM32Hxxx / STM32Lxxx / STM32Nxxx / STM32Uxxx / STM32Vxxx / STM32WBxxx / STM32WLxxx"
#endif

/* ============================================================================
 * API for Automatic Initialization
 * ============================================================================
 */

#ifdef __cplusplus
extern "C" {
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
}
#endif

#endif /* __HAL_PRINTF_CONFIG_H */
