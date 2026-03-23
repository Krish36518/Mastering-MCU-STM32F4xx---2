/*
 * it.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Krish
 */


#include "main.h"

extern TIM_HandleTypeDef htimer2;
extern RTC_HandleTypeDef hrtc;
void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}

void EXTI0_IRQHandler(void)
{
	HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}
void RTC_Alarm_IRQHandler(void)
{
	HAL_RTC_AlarmIRQHandler(&hrtc);
}
