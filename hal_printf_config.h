/**
  ******************************************************************************
  * @file    hal_printf_config.h (自动生成)
  * @brief   STM32 Printf 串口号配置
  * @details STM32系列将由IDE自动检测，此文件仅配置串口号
  *          与 hal_printf_config_auto.h 配合使用
  *          
  * 配置日期: 2026-04-11
  * 串口选择: USART1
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
 */
#define HAL_PRINTF_AUTO_USE_UART    1

/* 传输超时 (毫秒) */
#define HAL_PRINTF_TIMEOUT          (1000U)

/* Enable automatic printf initialization at startup */
#define HAL_PRINTF_AUTO_INIT

#endif /* __HAL_PRINTF_CONFIG_H */
