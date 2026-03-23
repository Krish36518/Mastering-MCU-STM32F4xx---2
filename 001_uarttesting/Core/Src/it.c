/*
 * it.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Krish
 */

void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}
