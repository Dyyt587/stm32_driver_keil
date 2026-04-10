/**
  ******************************************************************************
  * @file    printf_auto_example.c
  * @brief   STM32 Printf Auto-Configuration Example
  * @details Demonstrates how to use hal_printf_config.h for automatic UART selection
  *
  * This example shows the EASIEST way to use printf on STM32:
  * 1. Configure hal_printf_config.h with your STM32 series and UART number
  * 2. Include hal_printf_config.h in your main.c
  * 3. Call hal_printf_init_auto() after UART initialization
  * 4. Use printf() normally
  ******************************************************************************
  */

/* ============================================================================
 * STEP 1: Select Configuration in hal_printf_config.h
 * ============================================================================
 * 
 * In hal_printf_config.h, you need to:
 * - Uncomment your STM32 series (e.g., #define HAL_PRINTF_STM32F4xx)
 * - Uncomment your USART number (e.g., #define HAL_PRINTF_USE_USART1)
 * 
 * Example snippet from hal_printf_config.h:
 * 
 *   #define HAL_PRINTF_STM32F4xx         // STM32F4 Series
 *   #define HAL_PRINTF_USE_USART1        // Use USART1
 *   #define HAL_PRINTF_TIMEOUT   (1000U) // 1 second timeout
 */

#include "stm32f4xx_hal.h"            /* Your chip-specific HAL header */
#include "hal_printf_config.h"         /* Configuration file */
#include "hal_printf.h"                /* Printf library */
#include <stdio.h>                     /* Standard I/O */

/* Note: If using CubeMX, these handles are generated automatically */
extern UART_HandleTypeDef huart1;     /* CubeMX generated USART1 handle */

/**
  * @brief  Main Program
  */
int main(void)
{
  /* ========================================================================
   * STEP 1: Initialize HAL and System
   * ======================================================================== */
  HAL_Init();
  SystemClock_Config();               /* Configure your clock */
  MX_GPIO_Init();                     /* Initialize GPIO (if needed) */
  
  /* ========================================================================
   * STEP 2: Initialize Your USART (CubeMX generates this function)
   * ======================================================================== */
  MX_USART1_UART_Init();              /* CRITICAL: Initialize UART FIRST! */
  
  /* ========================================================================
   * STEP 3: Auto-Setup Printf (ONE FUNCTION CALL!)
   * ======================================================================== */
  if (hal_printf_init_auto() != 0) {
    /* Error initializing printf - optional error handling */
    while (1) {
      HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);  /* Blink LED to indicate error */
      HAL_Delay(100);
    }
  }
  
  /* ========================================================================
   * STEP 4: Start Using printf() - That's It!
   * ======================================================================== */
  
  /* Clear any garbage on the serial port */
  printf("\r\n");
  printf("\r\n");
  
  /* Print welcome message */
  printf("╔════════════════════════════════════════╗\r\n");
  printf("║   STM32 Printf Auto-Config Example     ║\r\n");
  printf("║         using hal_printf_config.h      ║\r\n");
  printf("╚════════════════════════════════════════╝\r\n");
  printf("\r\n");
  
  /* Show configuration */
  hal_printf_print_config();
  printf("\r\n");
  
  /* ========================================================================
   * Testing: Various Printf Formats
   * ======================================================================== */
  printf("Testing printf format strings:\r\n");
  printf("  Decimal (%%d):     %d\r\n", 12345);
  printf("  Hex (%%04X):       0x%04X\r\n", 0xDEADBEEF);
  printf("  Octal (%%o):       %o\r\n", 511);
  printf("  Float (%%.2f):     %.2f\r\n", 3.14159);
  printf("  String (%%s):      %s\r\n", "Hello STM32");
  printf("  Char (%%c):        %c\r\n", 'A');
  printf("  Pointer (%%p):     %p\r\n", (void *)0x08000000);
  printf("\r\n");
  
  /* ========================================================================
   * Main Loop: Continuous Printf Demo
   * ======================================================================== */
  uint32_t counter = 0;
  
  while (1) {
    /*  Print counter values */
    printf("Loop %u: Decimal=%d, Hex=0x%X, Char=%c\r\n",
           counter++,
           counter * 100,
           counter * 256,
           'A' + (counter % 26)
          );
    
    /* Optional: Print every 10 iterations with more detail */
    if ((counter % 10) == 0) {
      printf("  ➜ Checkpoint at counter=%u\r\n", counter);
    }
    
    /* Delay (optional) */
    HAL_Delay(500);  /* Change as needed */
  }
  
  return 0;
}

/**
  * @brief  System Clock Configuration (CubeMX generated)
  * @note   Implement this yourself or use CubeMX generated version
  */
void SystemClock_Config(void)
{
  /* TODO: Configure your system clock here */
  /* This is typically generated by CubeMX */
}

/**
  * @brief  GPIO Initialization (CubeMX generated)
  * @note   Implement this yourself or use CubeMX generated version
  */
void MX_GPIO_Init(void)
{
  /* TODO: Configure GPIO here */
  /* This is typically generated by CubeMX */
}

/**
  * @brief  USART1 Initialization (CubeMX generated)
  * @note   This is typically auto-generated by CubeMX:
  *         - Pinout & Configuration → USART1
  *         - Mode: Asynchronous
  *         - Baud Rate: 115200
  *         - Data Bits: 8, Stop Bits: 1, Parity: None
  */
void MX_USART1_UART_Init(void)
{
  /* TODO: Implement UART initialization */
  /* This is typically generated by CubeMX */
  /*
   * Example:
   * huart1.Instance = USART1;
   * huart1.Init.BaudRate = 115200;
   * huart1.Init.WordLength = UART_WORDLENGTH_8B;
   * huart1.Init.StopBits = UART_STOPBITS_1;
   * huart1.Init.Parity = UART_PARITY_NONE;
   * huart1.Init.Mode = UART_MODE_TX_RX;
   * huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
   * huart1.Init.OverSampling = UART_OVERSAMPLING_16;
   * HAL_UART_Init(&huart1);
   */
}

/* ============================================================================
 * OPTIONAL: Retarget libc functions for full printf support
 * ============================================================================
 * 
 * If printf() outputs nothing, you may need to implement fputc/fgetc
 * depending on your compiler and C library configuration.
 * The hal_printf.c already does this automatically for most compilers.
 */

/* ============================================================================
 * DEBUGGING TIPS
 * ============================================================================
 * 
 * If printf doesn't output:
 * 
 * 1. Check hal_printf_config.h:
 *    - Is correct STM32 series selected?
 *    - Is correct USART number selected?
 *    - Match the UART handle names with CubeMX output
 * 
 * 2. Check UART Initialization:
 *    - Is MX_USART1_UART_Init() called BEFORE hal_printf_init_auto()?
 *    - Are UART pins configured in CubeMX?
 *    - Is baud rate 115200?
 * 
 * 3. Test with direct HAL function:
 *    - uint8_t test[] = "TEST\r\n";
 *    - HAL_UART_Transmit(&huart1, test, 6, 1000);
 *    - If this works, issue is with printf registration
 * 
 * 4. Enable debug output in hal_printf_config.h:
 *    - Uncomment #define HAL_PRINTF_DEBUG_ENABLE
 *    - This will print debug info during initialization
 * 
 * 5. Call hal_printf_print_config() to verify settings:
 *    - Prints which UART and timeout are configured
 */
