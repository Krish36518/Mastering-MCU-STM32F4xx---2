/*
 * msp.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Krish
 */
#include "main.h"

void HAL_MspInit(void)
{
	//1.Set up the priority grouping
	HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

	//2.Enable the required system exceptions
	SCB->SHCSR |= 0X7 << 16; //USAGE FAULT,MEMORY FAULT AND BUS FAULT ENABLED
	//3.configure priority fir system exceptions
	HAL_NVIC_SetPriority(MemoryManagement_IRQn, 0, 0);
	HAL_NVIC_SetPriority(UsageFault_IRQn, 0, 0);
	HAL_NVIC_SetPriority(BusFault_IRQn, 0, 0);

}

void HAL_TIM_IC_MspInit(TIM_HandleTypeDef *htim)
{
	GPIO_InitTypeDef gpioic;

	//Enable the clocks
	__HAL_RCC_TIM2_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();

	//DO GPIO CONFIGURATION
	gpioic.Pin = GPIO_PIN_0;
	gpioic.Mode = GPIO_MODE_AF_PP;
	gpioic.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	gpioic.Alternate = GPIO_AF1_TIM2;
	HAL_GPIO_Init(GPIOA,&gpioic);

	//NVIC settings
	HAL_NVIC_EnableIRQ(TIM2_IRQn);
	HAL_NVIC_SetPriority(TIM2_IRQn,15,0);

}
void  HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htimer)
{
	//1.Enable the clock
	__HAL_RCC_TIM3_CLK_ENABLE();
	//2.Configure Nvic
	HAL_NVIC_EnableIRQ(TIM3_IRQn);
	//3.Set priority
	HAL_NVIC_SetPriority(TIM3_IRQn, 15, 0);
}

