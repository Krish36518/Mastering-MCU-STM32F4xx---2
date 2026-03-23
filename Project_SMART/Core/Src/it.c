/*
 * it.c
 *
 *  Created on: Mar 7, 2026
 *      Author: Krish
 */
#include "stm32f4xx_hal.h"

extern TIM_HandleTypeDef htimer2;
void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}

void TIM2_IRQHandler(void)
{
	//HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0,GPIO_PIN_SET);
	HAL_TIM_IRQHandler(&htimer2);
	//HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0,GPIO_PIN_RESET);
}

void EXTI0_IRQHandler(void)
{
	HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}
