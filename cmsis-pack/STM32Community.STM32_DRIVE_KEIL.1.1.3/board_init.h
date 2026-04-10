/**
  ******************************************************************************
  * @file    board_init.h
  * @brief   STM32F4-Discovery Board Support Header
  ******************************************************************************
  */

#ifndef __BOARD_INIT_H
#define __BOARD_INIT_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32f4xx.h"
#include "hal_gpio.h"

/* LED Definitions */
#define LED_GREEN       GPIO_PIN_12
#define LED_ORANGE      GPIO_PIN_13
#define LED_RED         GPIO_PIN_14
#define LED_BLUE        GPIO_PIN_15
#define LED_GPIO_PORT   GPIOD

/* Button Definition */
#define USER_BUTTON     GPIO_PIN_0
#define BUTTON_GPIO_PORT GPIOA

/* Board Functions */
void Board_Init(void);
void Board_LED_Init(void);
void Board_LED_On(GPIO_PinDef led);
void Board_LED_Off(GPIO_PinDef led);
void Board_LED_Toggle(GPIO_PinDef led);
void Board_Delay_ms(uint32_t ms);

#ifdef __cplusplus
}
#endif

#endif /* __BOARD_INIT_H */
