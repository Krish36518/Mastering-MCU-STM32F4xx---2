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
void  HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *htim)
{
	//enable clocks
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_TIM2_CLK_ENABLE();

	//GPIO CONFIGURATIONS
	//CH1- PA0
	//CH2 - PB3
	//CH4 - PB10
	//CH4 - PA3

	GPIO_InitTypeDef gpiotim;

	gpiotim.Alternate = GPIO_AF1_TIM2;
	gpiotim.Mode = GPIO_MODE_AF_PP;
	gpiotim.Pull = GPIO_PULLUP;
	gpiotim.Speed = GPIO_SPEED_FREQ_LOW;

	gpiotim.Pin = GPIO_PIN_0;
	HAL_GPIO_Init(GPIOA,&gpiotim);

	gpiotim.Pin = GPIO_PIN_3;
	HAL_GPIO_Init(GPIOA,&gpiotim);

	gpiotim.Pin = GPIO_PIN_3;
	HAL_GPIO_Init(GPIOB,&gpiotim);

	gpiotim.Pin = GPIO_PIN_10;
	HAL_GPIO_Init(GPIOB,&gpiotim);

	//NVIC SETTINGS
	HAL_NVIC_SetPriority(TIM2_IRQn,15,0);
	HAL_NVIC_EnableIRQ(TIM2_IRQn);
}
