/*
 * it.c
 *
 *  Created on: Feb 26, 2026
 *      Author: Krish
 */
#include "stm32f1xx_hal.h"
extern CAN_HandleTypeDef hcan1;
extern TIM_HandleTypeDef htimer2;
extern UART_HandleTypeDef huart2;

void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}
void USB_HP_CAN1_TX_IRQHandler(void)
{
	HAL_CAN_IRQHandler(&hcan1);
}
void USB_LP_CAN1_RX0_IRQHandler(void)
{
	HAL_CAN_IRQHandler(&hcan1);
}
void CAN1_RX1_IRQHandler(void)
{
	HAL_CAN_IRQHandler(&hcan1);
}
void CAN1_SCE_IRQHandler(void)
{
	HAL_CAN_IRQHandler(&hcan1);
}

void TIM2_IRQHandler(void)
{
	HAL_TIM_IRQHandler(&htimer2);

}

void USART2_IRQHandler(void)
{
	HAL_UART_IRQHandler(&huart2);
}
