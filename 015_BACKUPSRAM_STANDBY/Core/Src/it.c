/*
 * it.c
 *
 *  Created on: Mar 7, 2026
 *      Author: Krish
 */

#include "main.h"


void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}


