/*
 * it.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Krish
 */


#include "stm32f1xx_hal.h"
extern CAN_HandleTypeDef hcan1;

void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}

