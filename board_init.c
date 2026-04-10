/**
  ******************************************************************************
  * @file    board_init.c
  * @brief   STM32F4-Discovery Board Support Implementation
  ******************************************************************************
  */

#include "board_init.h"

/**
  * @brief  Initialize board
  */
void Board_Init(void)
{
  Board_LED_Init();
}

/**
  * @brief  Initialize LEDs
  */
void Board_LED_Init(void)
{
  /* Initialize LED GPIO pins */
  HAL_GPIO_Init(LED_GPIO_PORT, LED_GREEN, GPIO_MODE_OUTPUT);
  HAL_GPIO_Init(LED_GPIO_PORT, LED_ORANGE, GPIO_MODE_OUTPUT);
  HAL_GPIO_Init(LED_GPIO_PORT, LED_RED, GPIO_MODE_OUTPUT);
  HAL_GPIO_Init(LED_GPIO_PORT, LED_BLUE, GPIO_MODE_OUTPUT);
  
  /* Initialize button GPIO pin */
  HAL_GPIO_Init(BUTTON_GPIO_PORT, USER_BUTTON, GPIO_MODE_INPUT);
}

/**
  * @brief  Turn on LED
  * @param  led: LED pin
  */
void Board_LED_On(GPIO_PinDef led)
{
  HAL_GPIO_Write(LED_GPIO_PORT, led, 1);
}

/**
  * @brief  Turn off LED
  * @param  led: LED pin
  */
void Board_LED_Off(GPIO_PinDef led)
{
  HAL_GPIO_Write(LED_GPIO_PORT, led, 0);
}

/**
  * @brief  Toggle LED
  * @param  led: LED pin
  */
void Board_LED_Toggle(GPIO_PinDef led)
{
  HAL_GPIO_Toggle(LED_GPIO_PORT, led);
}

/**
  * @brief  Delay in milliseconds
  * @param  ms: Delay time in milliseconds
  */
void Board_Delay_ms(uint32_t ms)
{
  uint32_t i, j;
  for (i = 0; i < ms; i++)
    for (j = 0; j < 123; j++);
}
