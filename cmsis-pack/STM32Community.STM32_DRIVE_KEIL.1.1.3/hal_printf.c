/**
  ******************************************************************************
  * @file    hal_printf.c
  * @brief   STM32 HAL Printf Redirect Support Implementation
  * @details Implements printf redirection to USART without doing USART init
  ******************************************************************************
  */

#include "hal_printf.h"
#include <stdio.h>

/* Static function pointer for USART send callback */
static usart_send_func_t g_usart_send_func = NULL;

/* Printf initialization flag */
static uint8_t g_printf_initialized = 0;

/**
  * @brief  Register USART Send Function for Printf
  * @param  send_func: Pointer to USART send function
  * @return 0 if success, -1 if invalid parameter
  */
int hal_printf_register(usart_send_func_t send_func)
{
  if (send_func == NULL) {
    return -1;
  }
  
  g_usart_send_func = send_func;
  g_printf_initialized = 1;
  
  return 0;
}

/**
  * @brief  Send Single Character to USART
  * @param  ch: Character to send
  * @return Character that was sent, or -1 on error
  */
int hal_putchar(int ch)
{
  uint8_t c = (uint8_t)ch;
  
  /* Check if printf support is initialized */
  if (g_printf_initialized == 0 || g_usart_send_func == NULL) {
    return -1;
  }
  
  /* Call user's USART send function */
  if (g_usart_send_func(c, 0xFFFFFFFF) == 0) {
    return ch;
  }
  
  return -1;
}

/**
  * @brief  Send String to USART
  * @param  str: Pointer to string
  * @return 0 if success, -1 if failed or not initialized
  */
int hal_puts(const char *str)
{
  int result = 0;
  
  if (str == NULL) {
    return -1;
  }
  
  if (g_printf_initialized == 0 || g_usart_send_func == NULL) {
    return -1;
  }
  
  /* Send string character by character */
  while (*str != '\0') {
    if (hal_putchar(*str) < 0) {
      result = -1;
      break;
    }
    str++;
  }
  
  return result;
}

/**
  * @brief  Initialize Printf Support
  * @param  send_func: USART send function pointer
  * @return 0 if success, -1 if failed
  */
int hal_printf_init(usart_send_func_t send_func)
{
  return hal_printf_register(send_func);
}

/**
  * @brief  Check if Printf is Initialized
  * @return 1 if initialized, 0 if not
  */
int hal_printf_is_initialized(void)
{
  return g_printf_initialized;
}

/* ============================================================================
 * AUTOMATIC UART INITIALIZATION (Config-based)
 * ============================================================================
 * 
 * These functions provide automatic initialization when using hal_printf_config.h
 * The user only needs to:
 * 1. Include hal_printf_config.h
 * 2. Select STM32 series and USART number in hal_printf_config.h
 * 3. Call hal_printf_init_auto() after initializing the UART
 */

#ifdef __HAL_PRINTF_CONFIG_H

/**
  * @brief  UART Send Callback for Automatic Mode
  * @details Automatically created for the selected UART
  */
static int hal_printf_uart_send_auto(uint8_t data, uint32_t timeout)
{
  /* Use HAL to transmit to the configured UART */
  HAL_StatusTypeDef status = HAL_UART_Transmit(&HAL_PRINTF_HUART, &data, 1, timeout);
  return (status == HAL_OK) ? 0 : -1;
}

/**
  * @brief  Initialize Printf with Automatic UART Support
  * @details Sets up printf for the UART specified in hal_printf_config.h
  * @return 0 if success, -1 if failed
  */
int hal_printf_init_auto(void)
{
  /* Register the automatic UART send function */
  if (hal_printf_register(hal_printf_uart_send_auto) != 0) {
    return -1;
  }
  
  #ifdef HAL_PRINTF_DEBUG_ENABLE
    /* Send initialization message */
    volatile const char *msg = "\r\n=== Printf Initialized ===\r\n";
    const uint8_t *ptr = (const uint8_t *)msg;
    while (*ptr) {
      HAL_UART_Transmit(&HAL_PRINTF_HUART, (uint8_t *)ptr, 1, HAL_PRINTF_TIMEOUT);
      ptr++;
    }
  #endif
  
  return 0;
}

/**
  * @brief  Print Configuration Information
  * @details Useful for debugging - prints which UART is configured
  */
void hal_printf_print_config(void)
{
  if (!hal_printf_is_initialized()) {
    return;
  }
  
  const char *config_msg = 
    "\r\n"
    "=== Printf Configuration ===\r\n"
    "UART: " HAL_PRINTF_UART_NAME "\r\n"
    "Baud: 115200\r\n"
    "Timeout: " STRINGIFY(HAL_PRINTF_TIMEOUT) " ms\r\n"
    "Status: Initialized\r\n"
    "============================\r\n";
  
  hal_puts(config_msg);
}

#else
/* Create stub functions when not using hal_printf_config.h */
int hal_printf_init_auto(void)
{
  /* Error: must include hal_printf_config.h to use this function */
  return -1;
}

void hal_printf_print_config(void)
{
  /* Error: must include hal_printf_config.h to use this function */
  (void)0;
}

#endif /* __HAL_PRINTF_CONFIG_H */

/* Helper macro for stringification */
#define STRINGIFY(x) #x

/* ============================================================================
 * Standard Library Integration (For Arm Compiler, GCC, IAR)
 * ============================================================================
 * 
 * These functions integrate with the C standard library's printf by
 * replacing/wrapping the low-level character output function.
 */

/**
  * @brief  Low-level Output Routine for Arm Compiler
  * @details Called by printf/putchar in Arm Compiler 5 & 6
  *          Implements the fputc replacement
  */
#if defined(__ARMCC_VERSION) || defined(__GNUC__)

/* Forward declaration */
int fputc(int ch, FILE *f);

/**
  * @brief  FPUTC Implementation - Called by printf internally
  * @param  ch: Character to output
  * @param  f:  FILE stream (typically stdout)
  * @return Character sent or EOF on error
  */
int fputc(int ch, FILE *f)
{
  /* Only output if stdout/stderr */
  if (f == stdout || f == stderr) {
    return hal_putchar(ch);
  }
  
  return EOF;
}

/**
  * @brief  GETCHAR Implementation (for scanf if needed)
  * @return Character received or EOF
  */
int fgetc(FILE *f)
{
  /* Not implemented - user would need to provide USART read function */
  (void)f;
  return EOF;
}

#endif /* __ARMCC_VERSION || __GNUC__ */

/**
  * @brief  Alternative for IAR Compiler
  * @details IAR uses __write() instead of fputc
  */
#if defined(__ICCARM__)

#include <yfuns.h>

/**
  * @brief  IAR Write Function - Called by printf internally
  */
size_t __write(int handle, const unsigned char *buffer, size_t size)
{
  /* Support stdout/stderr */
  if (handle != 1 && handle != 2) {
    return 0;
  }
  
  /* Send all bytes */
  for (size_t i = 0; i < size; i++) {
    if (hal_putchar(buffer[i]) < 0) {
      return i;
    }
  }
  
  return size;
}

#endif /* __ICCARM__ */
